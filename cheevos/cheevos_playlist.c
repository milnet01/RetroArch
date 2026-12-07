/*  RetroArch - A frontend for libretro.
 *  Copyright (C) 2026 - The RetroArch team
 *
 *  RetroArch is free software: you can redistribute it and/or modify it under the terms
 *  of the GNU General Public License as published by the Free Software Found-
 *  ation, either version 3 of the License, or (at your option) any later version.
 *
 *  RetroArch is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY;
 *  without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
 *  PURPOSE.  See the GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License along with RetroArch.
 *  If not, see <http://www.gnu.org/licenses/>.
 */

#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <array/rhmap.h>
#include <compat/strl.h>
#include <encodings/crc32.h>
#include <file/file_path.h>
#include <formats/rjson.h>
#include <lists/string_list.h>
#include <queues/task_queue.h>
#include <retro_atomic.h>
#include <retro_miscellaneous.h>
#include <streams/file_stream.h>
#include <string/stdstring.h>
#ifdef HAVE_COMPRESSION
#include <file/archive_file.h>
#include <lists/dir_list.h>
#endif
#ifdef HAVE_THREADS
#include <rthreads/rthreads.h>
#endif

#include "../deps/rcheevos/include/rc_api_info.h"
#include "../deps/rcheevos/include/rc_api_user.h"
#include "../deps/rcheevos/include/rc_consoles.h"
#include "../deps/rcheevos/include/rc_error.h"
#include "../deps/rcheevos/include/rc_hash.h"

#include "cheevos_playlist.h"
#include "cheevos_client.h"
#include "cheevos_locals.h"

#include "../configuration.h"
#include "../core_info.h"
#include "../file_path_special.h"
#include "../msg_hash.h"
#include "../runloop.h"
#include "../verbosity.h"
#include "../tasks/tasks_internal.h"
#ifdef HAVE_MENU
#include "../gfx/gfx_display.h"
#endif

#define PL_MARKER_VERSION        1
/* A console's marked set is refetched after a week */
#define PL_MARKER_MAX_AGE        (7 * 24 * 60 * 60)
/* A failed fetch is not retried for ten minutes */
#define PL_MARKER_RETRY_DELAY    (10 * 60)
#define PL_MARKER_PUBLISH_EVERY  50
/* An archive member bigger than this is not read into memory */
#define PL_MARKER_MAX_MEMBER     (64 * 1024 * 1024)
/* Console ids are below this (rc_consoles.h tops out near 102) */
#define PL_MARKER_MAX_CONSOLE    128

/* ------------------------------------------------------------------ */
/* System name -> console                                              */
/* ------------------------------------------------------------------ */

/* Only names whose console is certain are listed: an unlisted system
 * keeps the hashes of every candidate console, which is harmless. */
static const struct
{
   const char *system;
   uint32_t    console_id;
} rcheevos_pl_systems[] = {
   { "Amstrad - CPC",                                RC_CONSOLE_AMSTRAD_PC },
   { "Arduboy Inc - Arduboy",                        RC_CONSOLE_ARDUBOY },
   { "Atari - 2600",                                 RC_CONSOLE_ATARI_2600 },
   { "Atari - 5200",                                 RC_CONSOLE_ATARI_5200 },
   { "Atari - 7800",                                 RC_CONSOLE_ATARI_7800 },
   { "Atari - Jaguar",                               RC_CONSOLE_ATARI_JAGUAR },
   { "Atari - Lynx",                                 RC_CONSOLE_ATARI_LYNX },
   { "Atari - ST",                                   RC_CONSOLE_ATARI_ST },
   { "Bandai - WonderSwan",                          RC_CONSOLE_WONDERSWAN },
   { "Bandai - WonderSwan Color",                    RC_CONSOLE_WONDERSWAN },
   { "Coleco - ColecoVision",                        RC_CONSOLE_COLECOVISION },
   { "Commodore - Amiga",                            RC_CONSOLE_AMIGA },
   { "DOS",                                          RC_CONSOLE_MS_DOS },
   { "Emerson - Arcadia 2001",                       RC_CONSOLE_ARCADIA_2001 },
   { "Fairchild - Channel F",                        RC_CONSOLE_FAIRCHILD_CHANNEL_F },
   { "FBNeo - Arcade Games",                         RC_CONSOLE_ARCADE },
   { "GCE - Vectrex",                                RC_CONSOLE_VECTREX },
   { "MAME",                                         RC_CONSOLE_ARCADE },
   { "Magnavox - Odyssey2",                          RC_CONSOLE_MAGNAVOX_ODYSSEY2 },
   { "Mattel - Intellivision",                       RC_CONSOLE_INTELLIVISION },
   { "Microsoft - MSX",                              RC_CONSOLE_MSX },
   { "Microsoft - MSX2",                             RC_CONSOLE_MSX },
   { "NEC - PC Engine - TurboGrafx 16",              RC_CONSOLE_PC_ENGINE },
   { "NEC - PC Engine CD - TurboGrafx-CD",           RC_CONSOLE_PC_ENGINE_CD },
   { "NEC - PC Engine SuperGrafx",                   RC_CONSOLE_PC_ENGINE },
   { "NEC - PC-8001 - PC-8801",                      RC_CONSOLE_PC8800 },
   { "NEC - PC-FX",                                  RC_CONSOLE_PCFX },
   { "Nintendo - Game Boy",                          RC_CONSOLE_GAMEBOY },
   { "Nintendo - Game Boy Advance",                  RC_CONSOLE_GAMEBOY_ADVANCE },
   { "Nintendo - Game Boy Color",                    RC_CONSOLE_GAMEBOY_COLOR },
   { "Nintendo - GameCube",                          RC_CONSOLE_GAMECUBE },
   { "Nintendo - Nintendo 3DS",                      RC_CONSOLE_NINTENDO_3DS },
   { "Nintendo - Nintendo 64",                       RC_CONSOLE_NINTENDO_64 },
   { "Nintendo - Nintendo DS",                       RC_CONSOLE_NINTENDO_DS },
   { "Nintendo - Nintendo DSi",                      RC_CONSOLE_NINTENDO_DSI },
   { "Nintendo - Nintendo Entertainment System",     RC_CONSOLE_NINTENDO },
   { "Nintendo - Pokemon Mini",                      RC_CONSOLE_POKEMON_MINI },
   { "Nintendo - Super Nintendo Entertainment System", RC_CONSOLE_SUPER_NINTENDO },
   { "Nintendo - Virtual Boy",                       RC_CONSOLE_VIRTUAL_BOY },
   { "Nintendo - Wii",                               RC_CONSOLE_WII },
   { "Sega - 32X",                                   RC_CONSOLE_SEGA_32X },
   { "Sega - Dreamcast",                             RC_CONSOLE_DREAMCAST },
   { "Sega - Game Gear",                             RC_CONSOLE_GAME_GEAR },
   { "Sega - Master System - Mark III",              RC_CONSOLE_MASTER_SYSTEM },
   { "Sega - Mega Drive - Genesis",                  RC_CONSOLE_MEGA_DRIVE },
   { "Sega - Mega-CD - Sega CD",                     RC_CONSOLE_SEGA_CD },
   { "Sega - PICO",                                  RC_CONSOLE_PICO },
   { "Sega - SG-1000",                               RC_CONSOLE_SG1000 },
   { "Sega - Saturn",                                RC_CONSOLE_SATURN },
   { "Sharp - X68000",                               RC_CONSOLE_X68K },
   { "SNK - Neo Geo CD",                             RC_CONSOLE_NEO_GEO_CD },
   { "SNK - Neo Geo Pocket",                         RC_CONSOLE_NEOGEO_POCKET },
   { "SNK - Neo Geo Pocket Color",                   RC_CONSOLE_NEOGEO_POCKET },
   { "Sony - PlayStation",                           RC_CONSOLE_PLAYSTATION },
   { "Sony - PlayStation 2",                         RC_CONSOLE_PLAYSTATION_2 },
   { "Sony - PlayStation Portable",                  RC_CONSOLE_PSP },
   { "The 3DO Company - 3DO",                        RC_CONSOLE_3DO },
   { "TIC-80",                                       RC_CONSOLE_TIC80 },
   { "Uzebox",                                       RC_CONSOLE_UZEBOX },
   { "WASM-4",                                       RC_CONSOLE_WASM4 },
   { "Watara - Supervision",                         RC_CONSOLE_SUPERVISION },
   { "Welback - Mega Duck",                          RC_CONSOLE_MEGADUCK }
};

uint32_t rcheevos_playlist_console_for_system(const char *system)
{
   size_t i;
   if (!system || !*system)
      return RC_CONSOLE_UNKNOWN;
   for (i = 0; i < ARRAY_SIZE(rcheevos_pl_systems); i++)
      if (string_is_equal(system, rcheevos_pl_systems[i].system))
         return rcheevos_pl_systems[i].console_id;
   return RC_CONSOLE_UNKNOWN;
}

/* ------------------------------------------------------------------ */
/* Fingerprinting                                                      */
/* ------------------------------------------------------------------ */

static void rcheevos_pl_lock(void);
static void rcheevos_pl_unlock(void);

/* rc_hash_initialize_iterator copies rc_hash's global readers, which
 * rcheevos_load() rewrites on the main thread while a scan may run, so
 * both sides hold the lock. The copy is replaced by the iterator's own
 * readers before any read. */
void rcheevos_playlist_hash_globals_lock(void)
{
   rcheevos_pl_lock();
}

void rcheevos_playlist_hash_globals_unlock(void)
{
   rcheevos_pl_unlock();
}

static void rcheevos_pl_iterator_init(rc_hash_iterator_t *iterator,
      const char *path, const uint8_t *buffer, size_t size)
{
   rcheevos_pl_lock();
   rc_hash_initialize_iterator(iterator, path, buffer, size);
   rcheevos_pl_unlock();
}

typedef struct
{
   rcheevos_pl_hash_t *list;
   unsigned            count;
   unsigned            capacity;
} rcheevos_pl_hashes_t;

/* False out of memory; a pair already held is not added again */
static bool rcheevos_pl_hashes_add(rcheevos_pl_hashes_t *acc,
      uint32_t console_id, const char *hash)
{
   unsigned i;
   for (i = 0; i < acc->count; i++)
      if (     acc->list[i].console_id == console_id
            && string_is_equal(acc->list[i].hash, hash))
         return true;
   if (acc->count == acc->capacity)
   {
      unsigned capacity        = acc->capacity ? acc->capacity * 2 : 4;
      rcheevos_pl_hash_t *list = (rcheevos_pl_hash_t*)realloc(acc->list,
            capacity * sizeof(*list));
      if (!list)
         return false;
      acc->list     = list;
      acc->capacity = capacity;
   }
   acc->list[acc->count].console_id = console_id;
   strlcpy(acc->list[acc->count].hash, hash,
         sizeof(acc->list[acc->count].hash));
   acc->count++;
   return true;
}

/* Hashes what the iterator holds as rc_client_begin_identify_and_load_game
 * does: for forced_console (a disc format whose header names its
 * console, which the load passes on), that console alone; otherwise
 * each candidate console of the file's extension in turn. Keeps the
 * pairs of console_id, or of every console when it is unknown. False
 * when a hash could not be kept (out of memory). */
static bool rcheevos_pl_hash_iterator(rc_hash_iterator_t *iterator,
      uint32_t console_id, uint32_t forced_console,
      rcheevos_pl_hashes_t *acc)
{
   char hash[33];

   if (forced_console != RC_CONSOLE_UNKNOWN)
   {
      if (     (console_id == RC_CONSOLE_UNKNOWN
               || console_id == forced_console)
            && rc_hash_generate(hash, forced_console, iterator))
         return rcheevos_pl_hashes_add(acc, forced_console, hash);
      return true;
   }

   while (rc_hash_iterate(hash, iterator))
   {
      /* rc_hash_iterate has moved past the console it hashed for */
      uint32_t hashed_for = iterator->consoles[iterator->index - 1];
      if (console_id == RC_CONSOLE_UNKNOWN || console_id == hashed_for)
      {
         if (!rcheevos_pl_hashes_add(acc, hashed_for, hash))
            return false;
         if (console_id != RC_CONSOLE_UNKNOWN)
            break;
      }
   }
   return true;
}

#ifdef HAVE_COMPRESSION
/* The archive member a game load reads: the named one of a
 * "path#member" entry; else, as content_file_get_path() picks it, the
 * alphabetically first member the core's extensions allow. Hashed as a
 * buffer, with the member's name as the iterator's path. False out of
 * memory; an archive or member that cannot be read adds no hash. */
static bool rcheevos_pl_hash_archive_member(const char *path,
      uint32_t console_id, const char *core_exts, rcheevos_pl_hashes_t *acc)
{
   rc_hash_iterator_t iterator;
   uint64_t member_size     = 0;
   int64_t length           = 0;
   void *buffer             = NULL;
   char *full_path          = NULL;
   struct string_list *list = NULL;
   bool ok                  = true;
   const char *member;

   if (path_contains_compressed_file(path))
      full_path = strdup(path);
   else
   {
      size_t _len;
      if (!(list = file_archive_get_file_list(path, core_exts)))
         return true;
      if (list->size == 0)
      {
         string_list_free(list);
         return true;
      }
      if (list->size > 1)
         dir_list_sort(list, true);
      _len      = strlen(path) + strlen(list->elems[0].data) + 2;
      if ((full_path = (char*)malloc(_len)))
         snprintf(full_path, _len, "%s#%s", path, list->elems[0].data);
      string_list_free(list);
   }
   if (!full_path)
      return false;

   file_archive_get_file_crc32_and_size(full_path, &member_size);
   if (     member_size > 0
         && member_size <= PL_MARKER_MAX_MEMBER
         && file_archive_compressed_read(full_path, &buffer, NULL, &length)
         && buffer
         && length > 0)
   {
      member = path_get_archive_delim(full_path) + 1;
      rcheevos_pl_iterator_init(&iterator, member,
            (const uint8_t*)buffer, (size_t)length);
      rcheevos_hash_set_callbacks(&iterator.callbacks, NULL);
      ok = rcheevos_pl_hash_iterator(&iterator, console_id,
            RC_CONSOLE_UNKNOWN, acc);
      rc_hash_destroy_iterator(&iterator);
   }
   free(buffer);
   free(full_path);
   return ok;
}
#endif

bool rcheevos_playlist_hash_content(const char *path, uint32_t console_id,
      const char *core_exts, rcheevos_pl_hash_t **out, unsigned *count)
{
   rc_hash_iterator_t iterator;
   rcheevos_pl_hashes_t acc;
   char *archive_path;
   const char *delim;
   bool ok = true;

   *out   = NULL;
   *count = 0;
   memset(&acc, 0, sizeof(acc));
   if (!path || !*path)
      return false;

   /* A "path#member" entry is read from its archive */
   if (!(archive_path = strdup(path)))
      return false;
   if ((delim = path_get_archive_delim(path)))
      archive_path[delim - path] = '\0';
   if (!path_is_valid(archive_path))
   {
      free(archive_path);
      return false;
   }

   /* rcheevos hashes an arcade game by its file name; no file is read */
   if (console_id == RC_CONSOLE_ARCADE)
   {
      char hash[33];
      rcheevos_pl_iterator_init(&iterator, archive_path, NULL, 0);
      if (rc_hash_generate(hash, RC_CONSOLE_ARCADE, &iterator))
         ok = rcheevos_pl_hashes_add(&acc, RC_CONSOLE_ARCADE, hash);
      rc_hash_destroy_iterator(&iterator);
   }
   else
   {
      uint32_t forced_console;
      rcheevos_pl_iterator_init(&iterator, archive_path, NULL, 0);
      forced_console = rcheevos_hash_set_callbacks(&iterator.callbacks,
            archive_path);
      ok = rcheevos_pl_hash_iterator(&iterator, console_id, forced_console,
            &acc);
      rc_hash_destroy_iterator(&iterator);
#ifdef HAVE_COMPRESSION
      /* RetroArch extracts an archive's member for the core, and the
       * load hashes the member */
      if (ok && (delim || path_is_compressed_file(path)))
         ok = rcheevos_pl_hash_archive_member(path, console_id, core_exts,
               &acc);
#endif
   }
   free(archive_path);

   /* A hash lost to out of memory leaves no record, so the next scan
    * tries the entry again */
   if (!ok)
   {
      free(acc.list);
      return false;
   }
   *out   = acc.list;
   *count = acc.count;
   return true;
}

/* ------------------------------------------------------------------ */
/* Marked sets                                                         */
/* ------------------------------------------------------------------ */

static int rcheevos_pl_cmp_hash(const void *a, const void *b)
{
   return strcmp((const char*)a, (const char*)b);
}

static int rcheevos_pl_cmp_u32(const void *a, const void *b)
{
   uint32_t x = *(const uint32_t*)a;
   uint32_t y = *(const uint32_t*)b;
   return (x > y) - (x < y);
}

/* 32 hex digits; copied to out in lower case */
static bool rcheevos_pl_hash_parse(const char *s, size_t len, char out[33])
{
   size_t i;
   if (!s || len != 32)
      return false;
   for (i = 0; i < 32; i++)
   {
      char c = s[i];
      if (c >= 'A' && c <= 'F')
         c = (char)(c - 'A' + 'a');
      else if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f')))
         return false;
      out[i] = c;
   }
   out[32] = '\0';
   return true;
}

/* Sorts the set and drops repeats */
static void rcheevos_pl_set_finish(rcheevos_pl_set_t *set)
{
   size_t i, kept = 0;
   if (set->count < 2)
      return;
   qsort(set->hashes, set->count, sizeof(set->hashes[0]),
         rcheevos_pl_cmp_hash);
   for (i = 0; i < set->count; i++)
      if (kept == 0 || strcmp(set->hashes[kept - 1], set->hashes[i]))
      {
         if (kept != i)
            memmove(set->hashes[kept], set->hashes[i], sizeof(set->hashes[0]));
         kept++;
      }
   set->count = kept;
}

static bool rcheevos_pl_set_push(rcheevos_pl_set_t *set, size_t *capacity,
      const char hash[33])
{
   if (set->count == *capacity)
   {
      size_t new_capacity = *capacity ? *capacity * 2 : 64;
      char (*hashes)[33]  = (char(*)[33])realloc(set->hashes,
            new_capacity * sizeof(set->hashes[0]));
      if (!hashes)
         return false;
      set->hashes = hashes;
      *capacity   = new_capacity;
   }
   memcpy(set->hashes[set->count++], hash, 33);
   return true;
}

int rcheevos_playlist_marked_set_build(
      const char *hash_library, size_t hash_library_len,
      int hash_library_status,
      const char *progress, size_t progress_len, int progress_status,
      rcheevos_pl_set_t *out)
{
   rc_api_server_response_t server_response;
   rc_api_fetch_hash_library_response_t library;
   rc_api_fetch_all_user_progress_response_t user_progress;
   size_t capacity  = 0;
   size_t game_ids  = 0;
   uint32_t *ids    = NULL;
   uint32_t i;
   int result;

   memset(out, 0, sizeof(*out));
   memset(&library, 0, sizeof(library));
   memset(&user_progress, 0, sizeof(user_progress));
   /* A request that got no body (failed, or out of memory) */
   if (!hash_library || !progress)
      return RC_API_FAILURE;

   /* Progress first: it names the games that have achievements, and it
    * is the request that reports a bad token */
   server_response.body             = progress;
   server_response.body_length      = progress_len;
   server_response.http_status_code = progress_status;
   result = rc_api_process_fetch_all_user_progress_server_response(
         &user_progress, &server_response);
   /* rcheevos reads no error code for this request; the server
    * refuses a bad token with HTTP 401 */
   if (result == RC_OK && !user_progress.response.succeeded)
      result = (progress_status == 401)
            ? RC_INVALID_CREDENTIALS : RC_API_FAILURE;
   if (result != RC_OK)
      goto done;

   if (user_progress.num_entries)
   {
      if (!(ids = (uint32_t*)malloc(user_progress.num_entries
                  * sizeof(*ids))))
      {
         result = RC_OUT_OF_MEMORY;
         goto done;
      }
      /* The server omits games without achievements; the count is
       * checked all the same */
      for (i = 0; i < user_progress.num_entries; i++)
         if (user_progress.entries[i].num_achievements > 0)
            ids[game_ids++] = user_progress.entries[i].game_id;
      qsort(ids, game_ids, sizeof(*ids), rcheevos_pl_cmp_u32);
   }

   server_response.body             = hash_library;
   server_response.body_length      = hash_library_len;
   server_response.http_status_code = hash_library_status;
   result = rc_api_process_fetch_hash_library_server_response(
         &library, &server_response);
   if (result == RC_OK && !library.response.succeeded)
      result = RC_API_FAILURE;
   if (result != RC_OK)
      goto done;

   for (i = 0; i < library.num_entries; i++)
   {
      char hash[33];
      const rc_api_hash_library_entry_t *entry = &library.entries[i];
      if (     !entry->hash
            || !rcheevos_pl_hash_parse(entry->hash, strlen(entry->hash), hash)
            || !game_ids
            || !bsearch(&entry->game_id, ids, game_ids, sizeof(*ids),
               rcheevos_pl_cmp_u32))
         continue;
      if (!rcheevos_pl_set_push(out, &capacity, hash))
      {
         result = RC_OUT_OF_MEMORY;
         goto done;
      }
   }
   rcheevos_pl_set_finish(out);
   out->fetched = (int64_t)time(NULL);

done:
   if (result != RC_OK)
      rcheevos_playlist_set_free(out);
   free(ids);
   rc_api_destroy_fetch_all_user_progress_response(&user_progress);
   rc_api_destroy_fetch_hash_library_response(&library);
   return result;
}

bool rcheevos_playlist_set_has(const rcheevos_pl_set_t *set,
      const char *hash)
{
   return set && set->count
      && bsearch(hash, set->hashes, set->count, sizeof(set->hashes[0]),
            rcheevos_pl_cmp_hash) != NULL;
}

void rcheevos_playlist_set_free(rcheevos_pl_set_t *set)
{
   free(set->hashes);
   memset(set, 0, sizeof(*set));
}

/* ------------------------------------------------------------------ */
/* Cache files                                                         */
/* ------------------------------------------------------------------ */

/* Skips the value whose first token was just read */
static bool rcheevos_pl_json_skip(rjson_t *json, enum rjson_type type)
{
   unsigned depth;
   switch (type)
   {
      case RJSON_OBJECT:
      case RJSON_ARRAY:
         break;
      case RJSON_STRING:
      case RJSON_NUMBER:
      case RJSON_TRUE:
      case RJSON_FALSE:
      case RJSON_NULL:
         return true;
      default:
         return false;
   }
   for (depth = 1; depth; )
   {
      switch (rjson_next(json))
      {
         case RJSON_OBJECT:
         case RJSON_ARRAY:
            depth++;
            break;
         case RJSON_OBJECT_END:
         case RJSON_ARRAY_END:
            depth--;
            break;
         case RJSON_DONE:
         case RJSON_ERROR:
            return false;
         default:
            break;
      }
   }
   return true;
}

/* A whole number in [min, max] */
static bool rcheevos_pl_json_int(rjson_t *json, double min, double max,
      int64_t *out)
{
   double value;
   if (rjson_next(json) != RJSON_NUMBER)
      return false;
   value = rjson_get_double(json);
   if (!(value >= min && value <= max) || value != (double)(int64_t)value)
      return false;
   *out = (int64_t)value;
   return true;
}

static rjson_t *rcheevos_pl_json_open(const char *file, void **buffer)
{
   int64_t length = 0;
   rjson_t *json;
   *buffer = NULL;
   if (     !filestream_read_file(file, buffer, &length)
         || !*buffer
         || length <= 0)
   {
      free(*buffer);
      *buffer = NULL;
      return NULL;
   }
   if (!(json = rjson_open_buffer(*buffer, (size_t)length)))
   {
      free(*buffer);
      *buffer = NULL;
      return NULL;
   }
   /* A path's bytes come back as they were written: a legacy playlist
    * can name a file in Latin-1, which is not UTF-8 */
   rjson_set_options(json, RJSON_OPTION_IGNORE_INVALID_ENCODING);
   return json;
}

/* The file ends with its top-level object, and the version was 1 */
static bool rcheevos_pl_json_close(rjson_t *json, void *buffer, bool ok)
{
   if (ok && rjson_next(json) != RJSON_DONE)
      ok = false;
   rjson_free(json);
   free(buffer);
   return ok;
}

bool rcheevos_playlist_set_load(const char *file, const char *user,
      rcheevos_pl_set_t *out)
{
   int64_t number;
   size_t capacity   = 0;
   void *buffer      = NULL;
   bool ok           = false;
   bool have_version = false;
   bool have_user    = false;
   bool have_fetched = false;
   bool have_hashes  = false;
   rjson_t *json;

   memset(out, 0, sizeof(*out));
   if (!(json = rcheevos_pl_json_open(file, &buffer)))
      return false;
   if (rjson_next(json) != RJSON_OBJECT)
      goto done;
   for (;;)
   {
      size_t _len;
      const char *key;
      enum rjson_type type = rjson_next(json);
      if (type == RJSON_OBJECT_END)
         break;
      if (type != RJSON_STRING)
         goto done;
      key = rjson_get_string(json, &_len);
      if (string_is_equal(key, "version"))
      {
         if (     !rcheevos_pl_json_int(json, 0, 1e9, &number)
               || number != PL_MARKER_VERSION)
            goto done;
         have_version = true;
      }
      else if (string_is_equal(key, "fetched"))
      {
         if (!rcheevos_pl_json_int(json, 0, 1e15, &out->fetched))
            goto done;
         have_fetched = true;
      }
      else if (string_is_equal(key, "user"))
      {
         const char *value;
         if (rjson_next(json) != RJSON_STRING)
            goto done;
         value = rjson_get_string(json, &_len);
         if (!user || !string_is_equal_noncase(value, user))
            goto done;
         have_user = true;
      }
      else if (string_is_equal(key, "hashes"))
      {
         if (rjson_next(json) != RJSON_ARRAY)
            goto done;
         for (;;)
         {
            char hash[33];
            const char *value;
            type = rjson_next(json);
            if (type == RJSON_ARRAY_END)
               break;
            if (type != RJSON_STRING)
               goto done;
            value = rjson_get_string(json, &_len);
            if (     !rcheevos_pl_hash_parse(value, _len, hash)
                  || !rcheevos_pl_set_push(out, &capacity, hash))
               goto done;
         }
         have_hashes = true;
      }
      else if (!rcheevos_pl_json_skip(json, rjson_next(json)))
         goto done;
   }
   ok = have_version && have_user && have_fetched && have_hashes;

done:
   if (!rcheevos_pl_json_close(json, buffer, ok))
   {
      rcheevos_playlist_set_free(out);
      return false;
   }
   rcheevos_pl_set_finish(out);
   return true;
}

static bool rcheevos_pl_write(const char *file, rjsonwriter_t *writer)
{
   int _len;
   bool ok      = false;
   char *buffer = rjsonwriter_get_memory_buffer(writer, &_len);
   char *dir    = strdup(file);

   if (buffer && _len > 0 && dir)
   {
      path_basedir(dir);
      if (path_is_directory(dir) || path_mkdir(dir))
         ok = filestream_write_file_atomic(file, buffer, _len);
   }
   free(dir);
   rjsonwriter_free(writer);
   return ok;
}

bool rcheevos_playlist_set_save(const char *file, const char *user,
      const rcheevos_pl_set_t *set)
{
   size_t i;
   rjsonwriter_t *writer = rjsonwriter_open_memory();
   if (!writer)
      return false;
   rjsonwriter_rawf(writer, "{\"version\":%d,\"fetched\":%lld,\"user\":",
         PL_MARKER_VERSION, (long long)set->fetched);
   rjsonwriter_add_string(writer, user);
   rjsonwriter_raw(writer, ",\"hashes\":[", 11);
   for (i = 0; i < set->count; i++)
   {
      if (i)
         rjsonwriter_raw(writer, ",", 1);
      rjsonwriter_add_string(writer, set->hashes[i]);
   }
   rjsonwriter_raw(writer, "]}\n", 3);
   return rcheevos_pl_write(file, writer);
}

rcheevos_pl_record_t *rcheevos_playlist_records_find(
      const rcheevos_pl_records_t *records, const char *path)
{
   size_t position = RHMAP_GET_STR(records->index, path);
   return position ? &records->list[position - 1] : NULL;
}

rcheevos_pl_record_t *rcheevos_playlist_records_add(
      rcheevos_pl_records_t *records, const char *path,
      int64_t size, int64_t mtime,
      rcheevos_pl_hash_t *hashes, unsigned count)
{
   rcheevos_pl_record_t *record;
   if (rcheevos_playlist_records_find(records, path))
   {
      free(hashes);
      return NULL;
   }
   if (records->count == records->capacity)
   {
      size_t capacity = records->capacity ? records->capacity * 2 : 64;
      rcheevos_pl_record_t *list = (rcheevos_pl_record_t*)realloc(
            records->list, capacity * sizeof(*list));
      if (!list)
      {
         free(hashes);
         return NULL;
      }
      records->list     = list;
      records->capacity = capacity;
   }
   record         = &records->list[records->count];
   if (!(record->path = strdup(path)))
   {
      free(hashes);
      return NULL;
   }
   record->size   = size;
   record->mtime  = mtime;
   record->hashes = hashes;
   record->count  = count;
   records->count++;
   RHMAP_SET_STR(records->index, path, records->count);
   return record;
}

void rcheevos_playlist_records_free(rcheevos_pl_records_t *records)
{
   size_t i;
   for (i = 0; i < records->count; i++)
   {
      free(records->list[i].path);
      free(records->list[i].hashes);
   }
   free(records->list);
   RHMAP_FREE(records->index);
   memset(records, 0, sizeof(*records));
}

/* One entry's value: {"size":N,"mtime":N,"hashes":[[console,"md5"],...]} */
static bool rcheevos_pl_record_read(rjson_t *json, const char *path,
      rcheevos_pl_records_t *out)
{
   int64_t size              = 0;
   int64_t mtime             = 0;
   bool have_size            = false;
   bool have_mtime           = false;
   bool have_hashes          = false;
   rcheevos_pl_hashes_t acc;

   memset(&acc, 0, sizeof(acc));
   if (rjson_next(json) != RJSON_OBJECT)
      return false;
   for (;;)
   {
      size_t _len;
      const char *key;
      enum rjson_type type = rjson_next(json);
      if (type == RJSON_OBJECT_END)
         break;
      if (type != RJSON_STRING)
         goto error;
      key = rjson_get_string(json, &_len);
      if (string_is_equal(key, "size"))
      {
         if (!rcheevos_pl_json_int(json, 0, 9e15, &size))
            goto error;
         have_size = true;
      }
      else if (string_is_equal(key, "mtime"))
      {
         if (!rcheevos_pl_json_int(json, -9e15, 9e15, &mtime))
            goto error;
         have_mtime = true;
      }
      else if (string_is_equal(key, "hashes"))
      {
         if (rjson_next(json) != RJSON_ARRAY)
            goto error;
         for (;;)
         {
            int64_t console_id;
            char hash[33];
            const char *value;
            type = rjson_next(json);
            if (type == RJSON_ARRAY_END)
               break;
            if (     type != RJSON_ARRAY
                  || !rcheevos_pl_json_int(json, 1,
                     PL_MARKER_MAX_CONSOLE - 1, &console_id)
                  || rjson_next(json) != RJSON_STRING)
               goto error;
            value = rjson_get_string(json, &_len);
            if (     !rcheevos_pl_hash_parse(value, _len, hash)
                  || rjson_next(json) != RJSON_ARRAY_END
                  || !rcheevos_pl_hashes_add(&acc, (uint32_t)console_id, hash))
               goto error;
         }
         have_hashes = true;
      }
      else if (!rcheevos_pl_json_skip(json, rjson_next(json)))
         goto error;
   }
   if (!have_size || !have_mtime || !have_hashes)
      goto error;
   /* A repeated path keeps its first record */
   rcheevos_playlist_records_add(out, path, size, mtime, acc.list, acc.count);
   return true;

error:
   free(acc.list);
   return false;
}

bool rcheevos_playlist_records_load(const char *file,
      rcheevos_pl_records_t *out)
{
   int64_t number;
   void *buffer      = NULL;
   bool ok           = false;
   bool have_version = false;
   bool have_entries = false;
   rjson_t *json;

   memset(out, 0, sizeof(*out));
   if (!(json = rcheevos_pl_json_open(file, &buffer)))
      return false;
   if (rjson_next(json) != RJSON_OBJECT)
      goto done;
   for (;;)
   {
      size_t _len;
      const char *key;
      enum rjson_type type = rjson_next(json);
      if (type == RJSON_OBJECT_END)
         break;
      if (type != RJSON_STRING)
         goto done;
      key = rjson_get_string(json, &_len);
      if (string_is_equal(key, "version"))
      {
         if (     !rcheevos_pl_json_int(json, 0, 1e9, &number)
               || number != PL_MARKER_VERSION)
            goto done;
         have_version = true;
      }
      else if (string_is_equal(key, "entries"))
      {
         if (rjson_next(json) != RJSON_OBJECT)
            goto done;
         for (;;)
         {
            char *path;
            bool read;
            type = rjson_next(json);
            if (type == RJSON_OBJECT_END)
               break;
            if (type != RJSON_STRING)
               goto done;
            /* The string is only valid until the next token */
            key = rjson_get_string(json, &_len);
            if (!(path = strdup(key)))
               goto done;
            read = rcheevos_pl_record_read(json, path, out);
            free(path);
            if (!read)
               goto done;
         }
         have_entries = true;
      }
      else if (!rcheevos_pl_json_skip(json, rjson_next(json)))
         goto done;
   }
   ok = have_version && have_entries;

done:
   if (!rcheevos_pl_json_close(json, buffer, ok))
   {
      rcheevos_playlist_records_free(out);
      return false;
   }
   return true;
}

bool rcheevos_playlist_records_save(const char *file,
      const rcheevos_pl_records_t *records)
{
   size_t i;
   rjsonwriter_t *writer = rjsonwriter_open_memory();
   if (!writer)
      return false;
   rjsonwriter_rawf(writer, "{\"version\":%d,\"entries\":{",
         PL_MARKER_VERSION);
   for (i = 0; i < records->count; i++)
   {
      unsigned j, written = 0;
      const rcheevos_pl_record_t *record = &records->list[i];
      if (i)
         rjsonwriter_raw(writer, ",\n", 2);
      rjsonwriter_add_string(writer, record->path);
      rjsonwriter_rawf(writer, ":{\"size\":%lld,\"mtime\":%lld,\"hashes\":[",
            (long long)record->size, (long long)record->mtime);
      for (j = 0; j < record->count; j++)
      {
         /* The reader refuses the whole file over one such id; it could
          * never be marked anyway (rcheevos_pl_set_state) */
         if (     record->hashes[j].console_id == 0
               || record->hashes[j].console_id >= PL_MARKER_MAX_CONSOLE)
            continue;
         if (written++)
            rjsonwriter_raw(writer, ",", 1);
         rjsonwriter_rawf(writer, "[%u,",
               (unsigned)record->hashes[j].console_id);
         rjsonwriter_add_string(writer, record->hashes[j].hash);
         rjsonwriter_raw(writer, "]", 1);
      }
      rjsonwriter_raw(writer, "]}", 2);
   }
   rjsonwriter_raw(writer, "}}\n", 3);
   return rcheevos_pl_write(file, writer);
}

/* ------------------------------------------------------------------ */
/* Results handed to the main thread                                   */
/* ------------------------------------------------------------------ */

typedef struct
{
   char *path;
   bool  marked;
} rcheevos_pl_result_t;

/* The task appends results under the lock and raises has_results; the
 * draw path moves them into its lookup only when it gets the lock at
 * once, so it never waits on the task. fail_time and bad_token are
 * read and written under the lock by the tasks and by scan requests;
 * the main thread takes its copy of bad_token, bad_token_seen, with
 * the results. */
static struct
{
#ifdef HAVE_THREADS
   slock_t              *lock;
#endif
   int64_t               fail_time[PL_MARKER_MAX_CONSOLE];
   rcheevos_pl_result_t *results;
   uint8_t              *lookup; /* RHMAP path -> 1 marked, 2 not; main thread only */
   size_t                results_count;
   size_t                results_capacity;
   unsigned              scans_running;       /* main thread only */
   retro_atomic_int_t    has_results;
   char                  bad_token[256];
   char                  bad_token_seen[256]; /* main thread only */
   char                  scan_token[256];     /* the running scans'; main thread only */
} rcheevos_pl_shared;

static void rcheevos_pl_lock(void)
{
#ifdef HAVE_THREADS
   slock_lock(rcheevos_pl_shared.lock);
#endif
}

static void rcheevos_pl_unlock(void)
{
#ifdef HAVE_THREADS
   slock_unlock(rcheevos_pl_shared.lock);
#endif
}

static bool rcheevos_pl_marker_active(const settings_t *settings)
{
   return settings
      && settings->bools.cheevos_enable
      && settings->bools.cheevos_playlist_marker
      && settings->arrays.cheevos_username[0]
      && settings->arrays.cheevos_token[0];
}

/* Main thread: §4.1 holds and the server has not refused the token as
 * far as the last results taken say (§4.2) */
static bool rcheevos_pl_marker_on(const settings_t *settings)
{
   return rcheevos_pl_marker_active(settings)
      && !(    rcheevos_pl_shared.bad_token_seen[0]
            && string_is_equal(rcheevos_pl_shared.bad_token_seen,
               settings->arrays.cheevos_token));
}

/* Moves published results into the lookup. Unless wait is set, only
 * when the lock is free right now, so drawing never waits on a task. */
static void rcheevos_pl_take_results(bool wait)
{
   size_t i;
#ifdef HAVE_THREADS
   if (!rcheevos_pl_shared.lock)
      return;
   if (wait)
      slock_lock(rcheevos_pl_shared.lock);
   else if (!slock_try_lock(rcheevos_pl_shared.lock))
      return;
#endif
   for (i = 0; i < rcheevos_pl_shared.results_count; i++)
   {
      rcheevos_pl_result_t *result = &rcheevos_pl_shared.results[i];
      RHMAP_SET_STR(rcheevos_pl_shared.lookup, result->path,
            result->marked ? 1 : 2);
      free(result->path);
   }
   rcheevos_pl_shared.results_count = 0;
   strlcpy(rcheevos_pl_shared.bad_token_seen, rcheevos_pl_shared.bad_token,
         sizeof(rcheevos_pl_shared.bad_token_seen));
   retro_atomic_store_release_int(&rcheevos_pl_shared.has_results, 0);
   rcheevos_pl_unlock();
}

bool rcheevos_playlist_entry_has_achievements(const char *content_path)
{
   const settings_t *settings = config_get_ptr();
   if (     !content_path
         || !*content_path
         || !rcheevos_pl_marker_active(settings))
      return false;
   if (retro_atomic_load_acquire_int(&rcheevos_pl_shared.has_results))
      rcheevos_pl_take_results(false);
   return     rcheevos_pl_marker_on(settings)
          && RHMAP_GET_STR(rcheevos_pl_shared.lookup, content_path) == 1;
}

bool rcheevos_playlist_menu_entry_marked(unsigned type, size_t entry_idx)
{
   const struct playlist_entry *entry = NULL;
   playlist_t *playlist;
   if (     type != FILE_TYPE_RPL_ENTRY
         || !(playlist = playlist_get_cached()))
      return false;
   playlist_get_index(playlist, entry_idx, &entry);
   return entry && rcheevos_playlist_entry_has_achievements(entry->path);
}

const char *rcheevos_playlist_menu_entry_label(unsigned type,
      size_t entry_idx, const char *label, char *s, size_t len)
{
   if (!label || !rcheevos_playlist_menu_entry_marked(type, entry_idx))
      return label;
   snprintf(s, len, "%s %s", label,
         msg_hash_to_str(MENU_ENUM_LABEL_VALUE_CHEEVOS_PLAYLIST_MARKER_TEXT));
   return s;
}

/* ------------------------------------------------------------------ */
/* The background task                                                 */
/* ------------------------------------------------------------------ */

/* An entry as the task needs it, copied from the playlist */
typedef struct
{
   char    *path;
   char    *core_exts;  /* the entry core's extensions; archives only */
   uint32_t console_id; /* the playlist's console, or RC_CONSOLE_UNKNOWN */
} rcheevos_pl_entry_t;

enum rcheevos_pl_set_state
{
   PL_SET_UNKNOWN = 0,
   PL_SET_FRESH,       /* loaded, and younger than PL_MARKER_MAX_AGE */
   PL_SET_STALE,       /* loaded, but due a refetch */
   PL_SET_MISSING,     /* no usable cache file */
   PL_SET_UNAVAILABLE  /* fetch failed or not allowed now */
};

enum rcheevos_pl_step
{
   PL_STEP_HASH = 0,
   PL_STEP_FETCH,
   PL_STEP_MARK,
   PL_STEP_END
};

typedef struct
{
   rcheevos_pl_records_t old_records;
   rcheevos_pl_records_t records;
   rcheevos_pl_set_t     sets[PL_MARKER_MAX_CONSOLE];
   rcheevos_pl_result_t  batch[PL_MARKER_PUBLISH_EVERY];
   char                 *response[2];
   rcheevos_pl_entry_t  *entries;
   uint8_t              *decided;  /* per record: its result is published */
   char                 *playlist_path;
   char                 *entries_file;
   char                 *legacy_entries_file; /* the name before 2026-12-07 */
   char                 *consoles_dir;
   char                 *host;
   char                 *username;
   char                 *token;
   retro_task_t         *http_task;
   size_t                response_len[2];
   size_t                count;
   size_t                index;
   size_t                batch_count;
   int                   response_status[2];
   retro_atomic_int_t    http_done;
   retro_atomic_int_t    stop;     /* set by the main thread (INV-5) */
   unsigned              files_hashed;
   unsigned              requests;
   unsigned              marked;
   uint32_t              fetch_console;
   int                   fetch_request; /* 0 hash library, 1 progress */
   enum rcheevos_pl_step step;
   uint8_t               set_state[PL_MARKER_MAX_CONSOLE];
   char                  user_agent[256];
   bool                  cancelled;
   bool                  token_rejected;
   bool                  legacy_loaded; /* old_records came from legacy_entries_file */
} rcheevos_pl_scan_t;

retro_atomic_int_t rcheevos_playlist_core_ran;

/* Main thread only */
static bool rcheevos_pl_content_running(void)
{
   return (runloop_state_get_ptr()->flags & RUNLOOP_FLAG_CORE_RUNNING)
      ? true : false;
}

/* For the task: whether the core has run since the scan started */
static bool rcheevos_pl_core_ran(void)
{
   return retro_atomic_load_acquire_int(&rcheevos_playlist_core_ran) != 0;
}

static void rcheevos_pl_publish(rcheevos_pl_scan_t *scan)
{
   size_t i;
   if (!scan->batch_count)
      return;
   rcheevos_pl_lock();
   for (i = 0; i < scan->batch_count; i++)
   {
      rcheevos_pl_result_t *result = &scan->batch[i];
      if (rcheevos_pl_shared.results_count
            == rcheevos_pl_shared.results_capacity)
      {
         size_t capacity = rcheevos_pl_shared.results_capacity
            ? rcheevos_pl_shared.results_capacity * 2 : 64;
         rcheevos_pl_result_t *results = (rcheevos_pl_result_t*)realloc(
               rcheevos_pl_shared.results, capacity * sizeof(*results));
         if (!results)
         {
            free(result->path);
            continue;
         }
         rcheevos_pl_shared.results          = results;
         rcheevos_pl_shared.results_capacity = capacity;
      }
      rcheevos_pl_shared.results[rcheevos_pl_shared.results_count++] =
            *result;
   }
   scan->batch_count = 0;
   retro_atomic_store_release_int(&rcheevos_pl_shared.has_results, 1);
   rcheevos_pl_unlock();
}

/* The console's cache file, or NULL out of memory; free() it */
static char *rcheevos_pl_console_file(const rcheevos_pl_scan_t *scan,
      uint32_t console_id)
{
   char name[32];
   size_t _len = strlen(scan->consoles_dir) + sizeof(name) + 2;
   char *s     = (char*)malloc(_len);
   if (s)
   {
      snprintf(name, sizeof(name), "%u.json", (unsigned)console_id);
      fill_pathname_join_special(s, scan->consoles_dir, name, _len);
   }
   return s;
}

/* Loads a console's set from its cache file the first time an entry
 * needs it */
static enum rcheevos_pl_set_state rcheevos_pl_set_state(
      rcheevos_pl_scan_t *scan, uint32_t console_id)
{
   int64_t now, fail_time;
   char *file;

   if (console_id >= PL_MARKER_MAX_CONSOLE)
      return PL_SET_UNAVAILABLE;
   if (scan->set_state[console_id] != PL_SET_UNKNOWN)
      return (enum rcheevos_pl_set_state)scan->set_state[console_id];

   now  = (int64_t)time(NULL);
   file = rcheevos_pl_console_file(scan, console_id);
   if (     file
         && rcheevos_playlist_set_load(file, scan->username,
            &scan->sets[console_id]))
      scan->set_state[console_id] =
            (now - scan->sets[console_id].fetched < PL_MARKER_MAX_AGE
             && scan->sets[console_id].fetched <= now)
            ? PL_SET_FRESH : PL_SET_STALE;
   else
      scan->set_state[console_id] = PL_SET_MISSING;
   free(file);

   if (scan->set_state[console_id] != PL_SET_FRESH)
   {
      rcheevos_pl_lock();
      fail_time = rcheevos_pl_shared.fail_time[console_id];
      rcheevos_pl_unlock();
      if (fail_time && now - fail_time < PL_MARKER_RETRY_DELAY)
         scan->set_state[console_id] =
               (scan->set_state[console_id] == PL_SET_STALE)
               ? PL_SET_FRESH : PL_SET_UNAVAILABLE;
   }
   return (enum rcheevos_pl_set_state)scan->set_state[console_id];
}

/* Whether every console the record names has a set (or never will);
 * if so, *marked says whether any of its hashes is in one */
static bool rcheevos_pl_decide(rcheevos_pl_scan_t *scan,
      const rcheevos_pl_record_t *record, bool *marked)
{
   unsigned i;
   bool decided = true;
   *marked      = false;
   for (i = 0; i < record->count; i++)
   {
      uint32_t console_id = record->hashes[i].console_id;
      switch (rcheevos_pl_set_state(scan, console_id))
      {
         case PL_SET_FRESH:
            break;
         case PL_SET_STALE:
         case PL_SET_MISSING:
            if (scan->step == PL_STEP_HASH)
               decided = false;
            break;
         default:
            continue;
      }
      if (rcheevos_playlist_set_has(&scan->sets[console_id],
               record->hashes[i].hash))
         *marked = true;
   }
   return decided || *marked;
}

static void rcheevos_pl_result(rcheevos_pl_scan_t *scan, const char *path,
      bool marked)
{
   rcheevos_pl_result_t *result = &scan->batch[scan->batch_count];
   if (!(result->path = strdup(path)))
      return;
   result->marked = marked;
   if (marked)
      scan->marked++;
   if (++scan->batch_count == PL_MARKER_PUBLISH_EVERY)
      rcheevos_pl_publish(scan);
}

/* Reuses the entry's cached record while the file is unchanged, or
 * fingerprints it */
static void rcheevos_pl_hash_entry(rcheevos_pl_scan_t *scan,
      const rcheevos_pl_entry_t *entry)
{
   int64_t size, mtime;
   bool marked;
   unsigned count;
   rcheevos_pl_hash_t *hashes;
   rcheevos_pl_record_t *record;
   const char *delim;
   char *file;
   bool found;

   if (rcheevos_playlist_records_find(&scan->records, entry->path))
      return; /* listed twice */

   /* A "path#member" entry's size and time are its archive's */
   if (!(file = strdup(entry->path)))
      return;
   if ((delim = path_get_archive_delim(entry->path)))
      file[delim - entry->path] = '\0';
   found = (size = path_get_size(file)) >= 0 && path_get_mtime(file, &mtime);
   free(file);
   if (!found)
      return; /* missing: no record, so it is tried again next scan */

   record = rcheevos_playlist_records_find(&scan->old_records, entry->path);
   if (record && record->size == size && record->mtime == mtime)
   {
      if (!(hashes = (rcheevos_pl_hash_t*)malloc(
                  (record->count ? record->count : 1) * sizeof(*hashes))))
         return;
      if (record->count)
         memcpy(hashes, record->hashes, record->count * sizeof(*hashes));
      count = record->count;
   }
   else
   {
      if (!rcheevos_playlist_hash_content(entry->path, entry->console_id,
               entry->core_exts, &hashes, &count))
         return;
      scan->files_hashed++;
   }

   if (     (record = rcheevos_playlist_records_add(&scan->records,
               entry->path, size, mtime, hashes, count))
         && rcheevos_pl_decide(scan, record, &marked))
   {
      scan->decided[scan->records.count - 1] = 1;
      rcheevos_pl_result(scan, entry->path, marked);
   }
}

/* The next console whose set must be fetched, or RC_CONSOLE_UNKNOWN */
static uint32_t rcheevos_pl_next_fetch(const rcheevos_pl_scan_t *scan)
{
   uint32_t console_id;
   for (console_id = 1; console_id < PL_MARKER_MAX_CONSOLE; console_id++)
      if (     scan->set_state[console_id] == PL_SET_STALE
            || scan->set_state[console_id] == PL_SET_MISSING)
         return console_id;
   return RC_CONSOLE_UNKNOWN;
}

static void rcheevos_pl_http_cb(retro_task_t *task, void *task_data,
      void *user_data, const char *error)
{
   rcheevos_pl_scan_t *scan    = (rcheevos_pl_scan_t*)user_data;
   http_transfer_data_t *data  = (http_transfer_data_t*)task_data;
   int request                 = scan->fetch_request;

   if (data && data->data && data->len && data->status > 0)
   {
      if ((scan->response[request] = (char*)malloc(data->len + 1)))
      {
         memcpy(scan->response[request], data->data, data->len);
         scan->response[request][data->len] = '\0';
         scan->response_len[request]        = data->len;
      }
      scan->response_status[request] = data->status;
   }
   else
      scan->response_status[request] = -1;
   retro_atomic_store_release_int(&scan->http_done, 1);
}

/* Sends the current request of the current console. The two requests
 * carry the console id and, for progress, the username and token;
 * nothing about the user's games (INV-3). */
static bool rcheevos_pl_send(rcheevos_pl_scan_t *scan)
{
   rc_api_request_t request;
   rc_api_host_t host;
   int result;

   memset(&host, 0, sizeof(host));
   host.host = scan->host;
   if (scan->fetch_request == 0)
   {
      rc_api_fetch_hash_library_request_t params;
      memset(&params, 0, sizeof(params));
      params.console_id = scan->fetch_console;
      result = rc_api_init_fetch_hash_library_request_hosted(&request,
            &params, &host);
   }
   else
   {
      rc_api_fetch_all_user_progress_request_t params;
      memset(&params, 0, sizeof(params));
      params.username   = scan->username;
      params.api_token  = scan->token;
      params.console_id = scan->fetch_console;
      result = rc_api_init_fetch_all_user_progress_request_hosted(&request,
            &params, &host);
   }
   if (result != RC_OK)
      return false;

   retro_atomic_store_release_int(&scan->http_done, 0);
   scan->http_task = (retro_task_t*)task_push_http_post_transfer_with_user_agent(
         request.url, request.post_data, true, "POST", scan->user_agent,
         rcheevos_pl_http_cb, scan);
   rc_api_destroy_request(&request);
   if (!scan->http_task)
      return false;
   scan->requests++;
   return true;
}

/* No set is fetched for the current console this scan */
static void rcheevos_pl_fetch_skipped(rcheevos_pl_scan_t *scan)
{
   uint32_t console_id = scan->fetch_console;
   /* A stale set still marks this scan's entries */
   scan->set_state[console_id] =
         (scan->set_state[console_id] == PL_SET_STALE)
         ? PL_SET_FRESH : PL_SET_UNAVAILABLE;
}

static void rcheevos_pl_fetch_failed(rcheevos_pl_scan_t *scan)
{
   rcheevos_pl_lock();
   rcheevos_pl_shared.fail_time[scan->fetch_console] = (int64_t)time(NULL);
   rcheevos_pl_unlock();
   rcheevos_pl_fetch_skipped(scan);
}

/* Whether what other scans found still allows the next request (§4.2):
 * the token not refused, and no fetch of this console failed within
 * PL_MARKER_RETRY_DELAY. Read before each request, as another scan may
 * have learnt either since this one started. */
static bool rcheevos_pl_may_send(rcheevos_pl_scan_t *scan)
{
   bool refused;
   int64_t fail_time;
   int64_t now = (int64_t)time(NULL);

   rcheevos_pl_lock();
   refused   = string_is_equal(rcheevos_pl_shared.bad_token, scan->token);
   fail_time = rcheevos_pl_shared.fail_time[scan->fetch_console];
   rcheevos_pl_unlock();
   if (refused)
   {
      scan->token_rejected = true;
      return false;
   }
   if (fail_time && now - fail_time < PL_MARKER_RETRY_DELAY)
   {
      rcheevos_pl_fetch_skipped(scan);
      return false;
   }
   return true;
}

/* Both responses are in: builds and stores the console's set */
static void rcheevos_pl_fetched(rcheevos_pl_scan_t *scan)
{
   rcheevos_pl_set_t set;
   char *file;
   uint32_t console_id = scan->fetch_console;
   int result          = rcheevos_playlist_marked_set_build(
         scan->response[0], scan->response_len[0], scan->response_status[0],
         scan->response[1], scan->response_len[1], scan->response_status[1],
         &set);

   if (result == RC_OK)
   {
      rcheevos_playlist_set_free(&scan->sets[console_id]);
      scan->sets[console_id]      = set;
      scan->set_state[console_id] = PL_SET_FRESH;
      if ((file = rcheevos_pl_console_file(scan, console_id)))
         rcheevos_playlist_set_save(file, scan->username, &set);
      free(file);
   }
   else if (result == RC_INVALID_CREDENTIALS || result == RC_EXPIRED_TOKEN)
   {
      CHEEVOS_LOG(RCHEEVOS_TAG "Playlist marker: the server refused the "
            "login token; stopped until it changes\n");
      rcheevos_pl_lock();
      strlcpy(rcheevos_pl_shared.bad_token, scan->token,
            sizeof(rcheevos_pl_shared.bad_token));
      rcheevos_pl_unlock();
      scan->token_rejected = true;
      rcheevos_pl_fetch_failed(scan);
   }
   else
      rcheevos_pl_fetch_failed(scan);
}

static void rcheevos_pl_free_responses(rcheevos_pl_scan_t *scan)
{
   int i;
   for (i = 0; i < 2; i++)
   {
      free(scan->response[i]);
      scan->response[i]        = NULL;
      scan->response_len[i]    = 0;
      scan->response_status[i] = 0;
   }
}

/* One request per call: send, wait for it, then the next */
static void rcheevos_pl_fetch_step(rcheevos_pl_scan_t *scan)
{
   if (scan->http_task)
   {
      if (!retro_atomic_load_acquire_int(&scan->http_done))
         return;
      scan->http_task = NULL;
      if (scan->response_status[scan->fetch_request] < 0)
      {
         rcheevos_pl_fetch_failed(scan);
         rcheevos_pl_free_responses(scan);
         return;
      }
      if (scan->fetch_request == 0)
         scan->fetch_request = 1;
      else
      {
         rcheevos_pl_fetched(scan);
         rcheevos_pl_free_responses(scan);
         return;
      }
   }
   else
   {
      if (     scan->token_rejected
            || (scan->fetch_console = rcheevos_pl_next_fetch(scan))
               == RC_CONSOLE_UNKNOWN)
      {
         scan->step = PL_STEP_MARK;
         return;
      }
      scan->fetch_request = 0;
   }

   if (rcheevos_pl_core_ran())
   {
      scan->cancelled = true;
      return;
   }
   if (!rcheevos_pl_may_send(scan))
   {
      rcheevos_pl_free_responses(scan);
      return;
   }
   if (!rcheevos_pl_send(scan))
   {
      rcheevos_pl_fetch_failed(scan);
      rcheevos_pl_free_responses(scan);
   }
}

static void rcheevos_pl_scan_free(rcheevos_pl_scan_t *scan)
{
   size_t i;
   if (!scan)
      return;
   for (i = 0; i < scan->count; i++)
   {
      free(scan->entries[i].path);
      free(scan->entries[i].core_exts);
   }
   for (i = 0; i < PL_MARKER_MAX_CONSOLE; i++)
      rcheevos_playlist_set_free(&scan->sets[i]);
   for (i = 0; i < scan->batch_count; i++)
      free(scan->batch[i].path);
   rcheevos_pl_free_responses(scan);
   rcheevos_playlist_records_free(&scan->old_records);
   rcheevos_playlist_records_free(&scan->records);
   free(scan->entries);
   free(scan->decided);
   free(scan->playlist_path);
   free(scan->entries_file);
   free(scan->legacy_entries_file);
   free(scan->consoles_dir);
   free(scan->host);
   free(scan->username);
   free(scan->token);
   free(scan);
}

/* Main thread, once the scan has ended: takes its last results and
 * asks for a redraw, for menus (RGUI) that draw only on a change */
static void rcheevos_pl_task_done(retro_task_t *task, void *task_data,
      void *user_data, const char *error)
{
   if (rcheevos_pl_shared.scans_running)
      rcheevos_pl_shared.scans_running--;
   /* Waits for another scan's publish rather than leave these results
    * for a redraw RGUI may never make; drawing is not waiting here */
   if (retro_atomic_load_acquire_int(&rcheevos_pl_shared.has_results))
      rcheevos_pl_take_results(true);
#ifdef HAVE_MENU
   disp_get_ptr()->flags |= GFX_DISP_FLAG_FB_DIRTY;
#endif
}

static void rcheevos_pl_task_free(retro_task_t *task)
{
   rcheevos_pl_scan_free((rcheevos_pl_scan_t*)task->state);
   task->state = NULL;
}

/* Saves the entries cache and logs the scan. Records of entries not
 * reached (a cancelled scan) are carried over, so only entries gone
 * from the playlist are dropped. */
static void rcheevos_pl_finish(retro_task_t *task, rcheevos_pl_scan_t *scan)
{
   size_t i;
   for (i = scan->index; i < scan->count; i++)
   {
      const rcheevos_pl_record_t *old = rcheevos_playlist_records_find(
            &scan->old_records, scan->entries[i].path);
      rcheevos_pl_hash_t *hashes;
      if (     !old
            || rcheevos_playlist_records_find(&scan->records, old->path)
            || !(hashes = (rcheevos_pl_hash_t*)malloc(
                  (old->count ? old->count : 1) * sizeof(*hashes))))
         continue;
      memcpy(hashes, old->hashes, old->count * sizeof(*hashes));
      rcheevos_playlist_records_add(&scan->records, old->path, old->size,
            old->mtime, hashes, old->count);
   }
   /* A changed file is rehashed and a removed entry shrinks the list:
    * otherwise the file on disk already says this */
   if (     scan->files_hashed
         || scan->legacy_loaded
         || scan->records.count != scan->old_records.count)
      rcheevos_playlist_records_save(scan->entries_file, &scan->records);
   rcheevos_pl_publish(scan);

   CHEEVOS_LOG(RCHEEVOS_TAG "Playlist marker scan of \"%s\"%s: "
         "%u entries, %u files hashed, %u requests, %u marked\n",
         path_basename(scan->playlist_path),
         scan->cancelled ? " cancelled" : "",
         (unsigned)scan->count, scan->files_hashed, scan->requests,
         scan->marked);
   task_set_progress(task, 100);
   task_set_flags(task, RETRO_TASK_FLG_FINISHED, true);
}

static void rcheevos_pl_task_handler(retro_task_t *task)
{
   rcheevos_pl_scan_t *scan = (rcheevos_pl_scan_t*)task->state;

   if (!scan)
   {
      task_set_flags(task, RETRO_TASK_FLG_FINISHED, true);
      return;
   }
   if (     (task_get_flags(task) & RETRO_TASK_FLG_CANCELLED)
         || retro_atomic_load_acquire_int(&scan->stop))
      scan->cancelled = true;

   /* A request already sent finishes: its callback writes to the scan */
   if (scan->cancelled)
   {
      if (     scan->http_task
            && !retro_atomic_load_acquire_int(&scan->http_done))
         return;
      scan->http_task = NULL;
      rcheevos_pl_finish(task, scan);
      return;
   }

   switch (scan->step)
   {
      case PL_STEP_HASH:
         if (     scan->index == 0
               && !rcheevos_playlist_records_load(scan->entries_file,
                  &scan->old_records))
            scan->legacy_loaded = rcheevos_playlist_records_load(
                  scan->legacy_entries_file, &scan->old_records);
         if (scan->index >= scan->count)
         {
            scan->step = PL_STEP_FETCH;
            break;
         }
         if (rcheevos_pl_core_ran())
         {
            scan->cancelled = true;
            break;
         }
         rcheevos_pl_hash_entry(scan, &scan->entries[scan->index]);
         scan->index++;
         task_set_progress(task, (int8_t)((scan->index * 90) / scan->count));
         break;
      case PL_STEP_FETCH:
         rcheevos_pl_fetch_step(scan);
         break;
      case PL_STEP_MARK:
         {
            size_t i;
            for (i = 0; i < scan->records.count; i++)
            {
               bool marked;
               const rcheevos_pl_record_t *record = &scan->records.list[i];
               if (     !scan->decided[i]
                     && rcheevos_pl_decide(scan, record, &marked))
               {
                  scan->decided[i] = 1;
                  rcheevos_pl_result(scan, record->path, marked);
               }
            }
            scan->step = PL_STEP_END;
         }
         break;
      default:
         rcheevos_pl_finish(task, scan);
         break;
   }
}

/* Stops every scan whose token is not user_data, or every scan when
 * user_data is NULL. Finds nothing, so it visits every task. */
static bool rcheevos_pl_stop_finder(retro_task_t *task, void *user_data)
{
   rcheevos_pl_scan_t *scan;
   const char *token = (const char*)user_data;
   if (     task
         && task->handler == rcheevos_pl_task_handler
         && (scan = (rcheevos_pl_scan_t*)task->state)
         && (!token || !string_is_equal(scan->token, token)))
      retro_atomic_store_release_int(&scan->stop, 1);
   return false;
}

void rcheevos_playlist_marker_poll(void)
{
   task_finder_data_t find_data;
   settings_t *settings;
   bool on;

   if (!rcheevos_pl_shared.scans_running)
      return;
   settings = config_get_ptr();
   on       = rcheevos_pl_marker_on(settings);
   if (on && string_is_equal(rcheevos_pl_shared.scan_token,
            settings->arrays.cheevos_token))
      return;
   /* A §4.1 condition turned false, or the token changed or was
    * refused: a running scan reads no further file and sends no
    * further request (INV-5) */
   find_data.func     = rcheevos_pl_stop_finder;
   find_data.userdata = on ? settings->arrays.cheevos_token : NULL;
   task_queue_find(&find_data);
   if (on)
      strlcpy(rcheevos_pl_shared.scan_token, settings->arrays.cheevos_token,
            sizeof(rcheevos_pl_shared.scan_token));
}

/* ------------------------------------------------------------------ */
/* Starting a scan                                                     */
/* ------------------------------------------------------------------ */

static bool rcheevos_pl_finder(retro_task_t *task, void *user_data)
{
   rcheevos_pl_scan_t *scan;
   if (     !task
         || task->handler != rcheevos_pl_task_handler
         || !(scan = (rcheevos_pl_scan_t*)task->state))
      return false;
   return string_is_equal(scan->playlist_path, (const char*)user_data);
}

/* The console of a system name such as a db_name, ".lpl" or not */
static uint32_t rcheevos_pl_console_of(const char *name)
{
   char system[NAME_MAX_LENGTH];
   strlcpy(system, name, sizeof(system));
   if (string_is_equal_noncase(path_get_extension(system), "lpl"))
      path_remove_extension(system);
   return rcheevos_playlist_console_for_system(system);
}

/* The extensions of the core that loads the entry, for picking an
 * archive's member */
static char *rcheevos_pl_core_exts(playlist_t *playlist,
      const struct playlist_entry *entry)
{
   core_info_t *core_info = NULL;
   const char *core_path  = entry->core_path;
   if (     !core_path
         || !*core_path
         || string_is_equal(core_path, FILE_PATH_DETECT))
      core_path = playlist_get_default_core_path(playlist);
   if (     core_path
         && *core_path
         && !string_is_equal(core_path, FILE_PATH_DETECT)
         && core_info_find(core_path, &core_info)
         && core_info
         && core_info->supported_extensions)
      return strdup(core_info->supported_extensions);
   return NULL;
}

/* §4.6: the image, music and video histories hold no games. The same
 * test as menu_displaylist.c's is_media_history. */
static bool rcheevos_pl_is_media_history(const char *path)
{
   static const char *suffixes[] = {
      "_image_history.lpl", "_music_history.lpl", "_video_history.lpl" };
   size_t i;
   size_t _len = strlen(path);
   for (i = 0; i < ARRAY_SIZE(suffixes); i++)
      if (string_ends_with_size(path, suffixes[i], _len, strlen(suffixes[i])))
         return true;
   return false;
}

void rcheevos_playlist_marker_scan(playlist_t *playlist)
{
   size_t i, size, _len;
   task_finder_data_t find_data;
   uint32_t playlist_console, path_crc;
   bool token_rejected;
   const char *playlist_path;
   const char *host;
   char *dir;
   char *file;
   char *paths              = NULL; /* dir and file, off the stack */
   rcheevos_pl_scan_t *scan = NULL;
   retro_task_t *task       = NULL;
   settings_t *settings     = config_get_ptr();

   /* Nothing is read, created or sent unless the feature is on (INV-5),
    * nor while content runs (INV-6) */
   if (     !playlist
         || !rcheevos_pl_marker_active(settings)
         || rcheevos_pl_content_running()
         || !(playlist_path = playlist_get_conf_path(playlist))
         || !*playlist_path
         || rcheevos_pl_is_media_history(playlist_path)
         || !(size = playlist_get_size(playlist)))
      return;

#ifdef HAVE_THREADS
   if (!rcheevos_pl_shared.lock && !(rcheevos_pl_shared.lock = slock_new()))
      return;
#endif
   rcheevos_pl_lock();
   token_rejected = string_is_equal(rcheevos_pl_shared.bad_token,
         settings->arrays.cheevos_token);
   rcheevos_pl_unlock();
   if (token_rejected)
      return;

   find_data.func     = rcheevos_pl_finder;
   find_data.userdata = (void*)playlist_path;
   if (task_queue_find(&find_data))
      return;

   if (     !(scan = (rcheevos_pl_scan_t*)calloc(1, sizeof(*scan)))
         || !(scan->entries = (rcheevos_pl_entry_t*)calloc(size,
               sizeof(*scan->entries)))
         || !(scan->decided = (uint8_t*)calloc(size, sizeof(uint8_t)))
         || !(paths = (char*)malloc(2 * PATH_MAX_LENGTH))
         || !(task = task_init()))
      goto error;
   dir  = paths;
   file = paths + PATH_MAX_LENGTH;

   playlist_console = rcheevos_pl_console_of(path_basename(playlist_path));
   for (i = 0; i < size; i++)
   {
      rcheevos_pl_entry_t *e             = &scan->entries[scan->count];
      const struct playlist_entry *entry = NULL;
      playlist_get_index(playlist, i, &entry);
      if (     !entry
            || !entry->path
            || !*entry->path
            || (entry->subsystem_ident && *entry->subsystem_ident))
         continue;
      if (!(e->path = strdup(entry->path)))
         goto error;
      e->console_id = (entry->db_name && *entry->db_name)
            ? rcheevos_pl_console_of(entry->db_name) : playlist_console;
      if (     path_is_compressed_file(entry->path)
            && !path_contains_compressed_file(entry->path))
         e->core_exts = rcheevos_pl_core_exts(playlist, entry);
      scan->count++;
   }

   /* <thumbnails>/cheevos/playlist/{consoles,entries}/, beside the badges */
   fill_pathname_join_special(file, settings->paths.directory_thumbnails,
         "cheevos", PATH_MAX_LENGTH);
   fill_pathname_join_special(dir, file, "playlist", PATH_MAX_LENGTH);
   fill_pathname_join_special(file, dir, "consoles", PATH_MAX_LENGTH);
   scan->consoles_dir = strdup(file);
   fill_pathname_join_special(file, dir, "entries", PATH_MAX_LENGTH);
   fill_pathname_join_special(dir, file, path_basename(playlist_path),
         PATH_MAX_LENGTH);
   /* <playlist file name>.<CRC-32 of its full path>.json, so playlists
    * of one name in different folders keep their own records (§4.5) */
   path_crc = encoding_crc32(0, (const uint8_t*)playlist_path,
         strlen(playlist_path));
   _len     = strlen(dir);
   snprintf(dir + _len, PATH_MAX_LENGTH - _len, ".%08x.json",
         (unsigned)path_crc);
   scan->entries_file  = strdup(dir);
   strlcpy(dir + _len, ".json", PATH_MAX_LENGTH - _len);
   scan->legacy_entries_file = strdup(dir);
   free(paths);
   paths               = NULL;
   scan->playlist_path = strdup(playlist_path);

   host = settings->arrays.cheevos_custom_host;
   if (!host[0])
#ifdef HAVE_SSL
      host = "https://retroachievements.org";
#else
      host = "http://retroachievements.org";
#endif
   scan->host     = strdup(host);
   scan->username = strdup(settings->arrays.cheevos_username);
   scan->token    = strdup(settings->arrays.cheevos_token);
   rcheevos_get_user_agent(get_rcheevos_locals(), scan->user_agent,
         sizeof(scan->user_agent));
   retro_atomic_int_init(&scan->http_done, 0);
   retro_atomic_int_init(&scan->stop, 0);
   if (     !scan->consoles_dir || !scan->entries_file
         || !scan->legacy_entries_file || !scan->playlist_path
         || !scan->host || !scan->username || !scan->token)
      goto error;

   task->handler  = rcheevos_pl_task_handler;
   task->state    = scan;
   task->cleanup  = rcheevos_pl_task_free;
   task->callback = rcheevos_pl_task_done;
   task->flags   |= RETRO_TASK_FLG_MUTE;
   /* No content runs now (checked above): a set flag is from before */
   retro_atomic_store_release_int(&rcheevos_playlist_core_ran, 0);
   /* Scans of an older token stop before this one records its own */
   rcheevos_playlist_marker_poll();
   strlcpy(rcheevos_pl_shared.scan_token, settings->arrays.cheevos_token,
         sizeof(rcheevos_pl_shared.scan_token));
   rcheevos_pl_shared.scans_running++;
   task_queue_push(task);
   return;

error:
   free(paths);
   free(task);
   rcheevos_pl_scan_free(scan);
}
