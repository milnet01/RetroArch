/* The scan task, driven by hand: INV-5 for a scan already running,
 * §4.6's history lists, and the rules one scan's results set for the
 * others (entries file per playlist path, fail time, a refused token).
 * The task queue, the playlist, the settings and HTTP are faked here and
 * run on one thread; the fingerprinting and cache code is the real one. */
#include <stdarg.h>
#include <stdint.h>

#include <file/file_path.h>
#include <queues/task_queue.h>
#include <rc_consoles.h>
#include <rc_hash.h>

#include "../../../cheevos/cheevos_client.h"
#include "../../../cheevos/cheevos_locals.h"
#include "../../../cheevos/cheevos_playlist.h"
#include "../../../configuration.h"
#include "../../../core_info.h"
#include "../../../msg_hash.h"
#include "../../../playlist.h"
#include "../../../runloop.h"
#include "../../../tasks/tasks_internal.h"
#include "test_common.h"

#define ROM_SIZE     4096
#define MAX_TASKS    8
#define MAX_REQUESTS 32

/* ---- Fakes of the frontend surface the scan reaches ---------------- */

static settings_t      test_settings;
static runloop_state_t test_runloop;
static char            test_log[2048];

struct content_playlist
{
   const char            *path;
   struct playlist_entry *entries;
   uint32_t               size;
};

typedef struct
{
   retro_task_callback_t cb;
   void                 *user_data;
   bool                  progress; /* else the hash library */
   bool                  answered;
} test_request_t;

static retro_task_t  *test_tasks[MAX_TASKS];
static unsigned       test_tasks_pushed;
static test_request_t test_requests[MAX_REQUESTS];
static unsigned       test_request_count;
static retro_task_t   test_http_task;

void RARCH_LOG(const char *fmt, ...)
{
   va_list ap;
   va_start(ap, fmt);
   vsnprintf(test_log, sizeof(test_log), fmt, ap);
   va_end(ap);
   fputs(test_log, stdout);
}

settings_t *config_get_ptr(void) { return &test_settings; }
runloop_state_t *runloop_state_get_ptr(void) { return &test_runloop; }
rcheevos_locals_t *get_rcheevos_locals(void) { return NULL; }
void rcheevos_get_user_agent(rcheevos_locals_t *locals, char *buffer, size_t len)
{
   (void)locals;
   snprintf(buffer, len, "scan_test");
}
const char *msg_hash_to_str(enum msg_hash_enums msg) { (void)msg; return "[RA]"; }
bool core_info_find(const char *core_path, core_info_t **core_info)
{
   (void)core_path;
   (void)core_info;
   return false;
}

/* The fixtures are plain files, which rc_hash's own readers read */
uint32_t rcheevos_hash_set_callbacks(struct rc_hash_callbacks *callbacks,
      const char *path)
{
   (void)callbacks;
   (void)path;
   return RC_CONSOLE_UNKNOWN;
}

playlist_t *playlist_get_cached(void) { return NULL; }
void playlist_get_index(playlist_t *playlist, size_t idx,
      const struct playlist_entry **entry)
{
   *entry = (idx < playlist->size) ? &playlist->entries[idx] : NULL;
}
char *playlist_get_conf_path(playlist_t *playlist) { return (char*)playlist->path; }
uint32_t playlist_get_size(playlist_t *playlist) { return playlist->size; }
const char *playlist_get_default_core_path(playlist_t *playlist)
{
   (void)playlist;
   return NULL;
}

retro_task_t *task_init(void)
{
   return (retro_task_t*)calloc(1, sizeof(retro_task_t));
}

bool task_queue_push(retro_task_t *task)
{
   unsigned i;
   for (i = 0; i < MAX_TASKS; i++)
      if (!test_tasks[i])
      {
         test_tasks[i] = task;
         test_tasks_pushed++;
         return true;
      }
   printf("[FAIL] the fake queue is full\n");
   exit(2);
   return false;
}

bool task_queue_find(task_finder_data_t *find_data)
{
   unsigned i;
   for (i = 0; i < MAX_TASKS; i++)
      if (test_tasks[i] && find_data->func(test_tasks[i], find_data->userdata))
         return true;
   return false;
}

uint8_t task_get_flags(retro_task_t *task)
{
   return (uint8_t)retro_atomic_load_acquire_int(&task->flags);
}

void task_set_flags(retro_task_t *task, uint8_t flags, bool set)
{
   int value = retro_atomic_load_acquire_int(&task->flags);
   retro_atomic_store_release_int(&task->flags,
         set ? (value | flags) : (value & ~flags));
}

void task_set_progress(retro_task_t *task, int8_t progress)
{
   (void)task;
   (void)progress;
}

void *task_push_http_post_transfer_with_user_agent(const char *url,
      const char *post_data, bool mute, const char *type,
      const char *user_agent, retro_task_callback_t cb, void *user_data)
{
   test_request_t *request;
   (void)url;
   (void)mute;
   (void)type;
   (void)user_agent;
   if (test_request_count == MAX_REQUESTS)
   {
      printf("[FAIL] too many requests\n");
      exit(2);
   }
   request            = &test_requests[test_request_count++];
   request->cb        = cb;
   request->user_data = user_data;
   request->progress  = post_data && strstr(post_data, "r=allprogress");
   request->answered  = false;
   return &test_http_task;
}

/* ---- Driving the queue -------------------------------------------- */

static retro_task_t *last_pushed(void)
{
   unsigned i;
   retro_task_t *task = NULL;
   for (i = 0; i < MAX_TASKS; i++)
      if (test_tasks[i])
         task = test_tasks[i];
   return task;
}

/* Runs the handler up to steps times; once the task has finished, its
 * callback and cleanup, as the queue's gather does. True if it ended. */
static bool run_task(retro_task_t *task, unsigned steps)
{
   unsigned i;
   while (steps-- && !(task_get_flags(task) & RETRO_TASK_FLG_FINISHED))
      task->handler(task);
   if (!(task_get_flags(task) & RETRO_TASK_FLG_FINISHED))
      return false;
   if (task->callback)
      task->callback(task, task->task_data, task->user_data, task->error);
   if (task->cleanup)
      task->cleanup(task);
   for (i = 0; i < MAX_TASKS; i++)
      if (test_tasks[i] == task)
         test_tasks[i] = NULL;
   free(task);
   return true;
}

/* Answers a request; a NULL body is a failed transfer */
static void answer(unsigned index, int status, const char *body)
{
   http_transfer_data_t data;
   test_request_t *request = &test_requests[index];
   memset(&data, 0, sizeof(data));
   data.data   = (char*)body;
   data.len    = body ? strlen(body) : 0;
   data.status = body ? status : -1;
   request->answered = true;
   request->cb(NULL, &data, request->user_data, NULL);
}

/* Requests sent by the scan whose state this is */
static unsigned requests_of(const void *state)
{
   unsigned i, n = 0;
   for (i = 0; i < test_request_count; i++)
      if (test_requests[i].user_data == state)
         n++;
   return n;
}

/* The counts of the last scan's log line */
static bool last_scan(unsigned *hashed, unsigned *requests)
{
   unsigned entries, marked;
   const char *p = strstr(test_log, " entries, ");
   if (!strstr(test_log, "Playlist marker scan") || !p)
      return false;
   while (p > test_log && p[-1] != ' ')
      p--;
   return sscanf(p, "%u entries, %u files hashed, %u requests, %u marked",
         &entries, hashed, requests, &marked) == 4;
}

/* ---- Fixtures ----------------------------------------------------- */

static char scratch[1024];

static void settings_on(const char *thumbs, const char *token)
{
   memset(&test_settings, 0, sizeof(test_settings));
   test_settings.bools.cheevos_enable          = true;
   test_settings.bools.cheevos_playlist_marker = true;
   snprintf(test_settings.arrays.cheevos_username,
         sizeof(test_settings.arrays.cheevos_username), "Player");
   snprintf(test_settings.arrays.cheevos_token,
         sizeof(test_settings.arrays.cheevos_token), "%s", token);
   snprintf(test_settings.paths.directory_thumbnails,
         sizeof(test_settings.paths.directory_thumbnails), "%s", thumbs);
}

/* A generated image, never a commercial ROM; seed makes each differ */
static void write_rom(const char *path, unsigned seed, char hash[33],
      uint32_t console_id)
{
   unsigned i;
   uint8_t rom[ROM_SIZE];
   for (i = 0; i < ROM_SIZE; i++)
      rom[i] = (uint8_t)(((i + seed * 7919u) * 2654435761u) >> 24);
   test_write(path, rom, ROM_SIZE);
   if (hash)
      rc_hash_generate_from_buffer(hash, console_id, rom, ROM_SIZE);
}

static void dir_path(char *s, size_t len, const char *name)
{
   snprintf(s, len, "%s/%s", scratch, name);
   path_mkdir(s);
}

/* A fresh console set for the user, so no fetch is needed */
static void write_console_set(const char *thumbs, uint32_t console_id,
      const char *hash)
{
   char file[1200];
   char hashes[1][33];
   rcheevos_pl_set_t set;
   set.hashes  = hashes;
   set.count   = hash ? 1 : 0;
   set.fetched = (int64_t)time(NULL);
   if (hash)
      memcpy(hashes[0], hash, 33);
   snprintf(file, sizeof(file), "%s/cheevos/playlist/consoles/%u.json",
         thumbs, (unsigned)console_id);
   rcheevos_playlist_set_save(file, "Player", &set);
}

/* ---- Tests -------------------------------------------------------- */

/* §4.6: the image, music and video histories hold no games */
static void test_media_histories(void)
{
   static const char *names[] = {
      "content_image_history.lpl", "content_music_history.lpl",
      "content_video_history.lpl" };
   char dir[1100], rom[1200], list[1200];
   struct playlist_entry entry;
   struct content_playlist playlist;
   unsigned i, before;
   retro_task_t *task;

   dir_path(dir, sizeof(dir), "media");
   settings_on(dir, "tok_media");
   snprintf(rom, sizeof(rom), "%s/song.md", dir);
   write_rom(rom, 1, NULL, 0);
   memset(&entry, 0, sizeof(entry));
   entry.path       = rom;
   playlist.entries = &entry;
   playlist.size    = 1;
   playlist.path    = list;

   for (i = 0; i < 3; i++)
   {
      snprintf(list, sizeof(list), "%s/%s", dir, names[i]);
      before = test_tasks_pushed;
      rcheevos_playlist_marker_scan(&playlist);
      CHECK(test_tasks_pushed == before, names[i]);
   }

   /* Control: the same entry in a game list is scanned */
   snprintf(list, sizeof(list), "%s/Sega - Mega Drive - Genesis.lpl", dir);
   before = test_tasks_pushed;
   rcheevos_playlist_marker_scan(&playlist);
   CHECK(test_tasks_pushed == before + 1, "control: a game list is scanned");
   if ((task = last_pushed()))
   {
      task_set_flags(task, RETRO_TASK_FLG_CANCELLED, true);
      run_task(task, 4);
   }
}

enum inv5_change
{
   CHANGE_NONE, CHANGE_MARKER, CHANGE_CHEEVOS, CHANGE_LOGOUT, CHANGE_TOKEN
};

/* INV-5: a §4.1 condition turned false, or a new token, while a scan
 * runs stops it after the entry it is on: no further file is read and
 * no request is sent */
static void test_running_scan_stops(enum inv5_change change, const char *what)
{
   char dir[1100], roms[3][1200], list[1200];
   struct playlist_entry entries[3];
   struct content_playlist playlist;
   unsigned i, hashed = 0, requests = 0;
   retro_task_t *task;
   bool ended;

   snprintf(list, sizeof(list), "inv5_%d", (int)change);
   dir_path(dir, sizeof(dir), list);
   settings_on(dir, "tok_inv5");
   memset(entries, 0, sizeof(entries));
   for (i = 0; i < 3; i++)
   {
      snprintf(roms[i], sizeof(roms[i]), "%s/game%u.md", dir, i);
      write_rom(roms[i], 10 + i, NULL, 0);
      entries[i].path = roms[i];
   }
   snprintf(list, sizeof(list), "%s/Sega - Mega Drive - Genesis.lpl", dir);
   playlist.path    = list;
   playlist.entries = entries;
   playlist.size    = 3;

   rcheevos_playlist_marker_scan(&playlist);
   if (!(task = last_pushed()))
   {
      CHECK(0, "the scan was pushed");
      return;
   }
   task->handler(task); /* reads the cache and hashes the first entry */

   switch (change)
   {
      case CHANGE_MARKER:  test_settings.bools.cheevos_playlist_marker = false; break;
      case CHANGE_CHEEVOS: test_settings.bools.cheevos_enable = false; break;
      case CHANGE_LOGOUT:  test_settings.arrays.cheevos_token[0] = '\0'; break;
      case CHANGE_TOKEN:
         strlcpy(test_settings.arrays.cheevos_token, "tok_inv5_new",
               sizeof(test_settings.arrays.cheevos_token));
         break;
      default: break;
   }
   rcheevos_playlist_marker_poll(); /* the main thread's next frame */

   ended = run_task(task, 20);
   if (!ended)
   {
      /* Waiting on its request (the control): end it */
      task_set_flags(task, RETRO_TASK_FLG_CANCELLED, true);
      for (i = 0; i < test_request_count; i++)
         if (!test_requests[i].answered && test_requests[i].user_data == task->state)
            answer(i, 0, NULL);
      run_task(task, 4);
   }
   CHECK(last_scan(&hashed, &requests), "the scan logged its counts");
   if (change == CHANGE_NONE)
      CHECK(!ended && hashed == 3 && requests == 1,
            "control: left alone, the scan hashes all three and asks the server");
   else
      CHECK(ended && hashed == 1 && requests == 0, what);
}

/* A path longer than PATH_MAX_LENGTH whose archive delimiter lies just
 * past it (the '#' at offset PATH_MAX_LENGTH); free() it */
static char *long_archive_path(const char *dir)
{
   size_t len  = strlen(dir) + 1;
   size_t pad  = (PATH_MAX_LENGTH > len + 4) ? PATH_MAX_LENGTH - len - 4 : 1;
   char  *path = (char*)malloc(len + pad + 32);
   snprintf(path, len + 1, "%s/", dir);
   memset(path + len, 'a', pad);
   strcpy(path + len + pad, ".zip#game.md");
   return path;
}

/* Such a path is unreadable, and nothing is written past a buffer
 * (AddressSanitizer reports it if it is) */
static void test_long_path_hash_content(void)
{
   char dir[1100];
   char *path;
   rcheevos_pl_hash_t *hashes = NULL;
   unsigned count             = 1;

   dir_path(dir, sizeof(dir), "long");
   path = long_archive_path(dir);
   CHECK(!rcheevos_playlist_hash_content(path, RC_CONSOLE_MEGA_DRIVE, NULL,
            &hashes, &count) && count == 0 && !hashes,
         "a too-long archive path is unreadable (hash_content)");
   free(path);
}

/* The scan skips such an entry, writing nothing past a buffer */
static void test_long_path_scan(void)
{
   char dir[1100], list[1200];
   char *path;
   struct playlist_entry entry;
   struct content_playlist playlist;
   unsigned hashed = 1, requests = 1;
   retro_task_t *task;

   dir_path(dir, sizeof(dir), "long_scan");
   settings_on(dir, "tok_long");
   path = long_archive_path(dir);
   memset(&entry, 0, sizeof(entry));
   entry.path = path;
   snprintf(list, sizeof(list), "%s/Sega - Mega Drive - Genesis.lpl", dir);
   playlist.path    = list;
   playlist.entries = &entry;
   playlist.size    = 1;
   rcheevos_playlist_marker_scan(&playlist);
   if ((task = last_pushed()))
      CHECK(run_task(task, 10) && last_scan(&hashed, &requests)
            && hashed == 0 && requests == 0,
            "a too-long archive path is skipped by the scan");
   free(path);
}

/* §4.5: two playlists of one file name in different folders keep their
 * own entries files, so neither prunes the other's records (INV-4) */
static void test_same_named_playlists(void)
{
   char thumbs[1100], dir_a[1100], dir_b[1100], rom_a[1200], rom_b[1200];
   char list_a[1200], list_b[1200], legacy[1400];
   struct playlist_entry entry_a, entry_b;
   struct content_playlist playlist_a, playlist_b;
   rcheevos_pl_records_t records;
   rcheevos_pl_hash_t *hashes;
   unsigned count, hashed = 9, requests = 9;
   int64_t mtime = 0;

   dir_path(thumbs, sizeof(thumbs), "same_thumbs");
   dir_path(dir_a, sizeof(dir_a), "same_a");
   dir_path(dir_b, sizeof(dir_b), "same_b");
   settings_on(thumbs, "tok_same");
   write_console_set(thumbs, RC_CONSOLE_MEGA_DRIVE, NULL);
   snprintf(rom_a, sizeof(rom_a), "%s/a.md", dir_a);
   snprintf(rom_b, sizeof(rom_b), "%s/b.md", dir_b);
   write_rom(rom_a, 20, NULL, 0);
   write_rom(rom_b, 21, NULL, 0);
   memset(&entry_a, 0, sizeof(entry_a));
   memset(&entry_b, 0, sizeof(entry_b));
   entry_a.path = rom_a;
   entry_b.path = rom_b;
   snprintf(list_a, sizeof(list_a), "%s/Sega - Mega Drive - Genesis.lpl", dir_a);
   snprintf(list_b, sizeof(list_b), "%s/Sega - Mega Drive - Genesis.lpl", dir_b);
   playlist_a.path = list_a; playlist_a.entries = &entry_a; playlist_a.size = 1;
   playlist_b.path = list_b; playlist_b.entries = &entry_b; playlist_b.size = 1;

   rcheevos_playlist_marker_scan(&playlist_a);
   run_task(last_pushed(), 10);
   rcheevos_playlist_marker_scan(&playlist_b);
   run_task(last_pushed(), 10);
   rcheevos_playlist_marker_scan(&playlist_a);
   CHECK(run_task(last_pushed(), 10) && last_scan(&hashed, &requests)
         && hashed == 0,
         "§4.5: a same-named playlist elsewhere leaves this one's cache alone");

   /* An entries file under the name used before 2026-12-07 is read
    * once, when the new one is missing */
   dir_path(thumbs, sizeof(thumbs), "legacy_thumbs");
   settings_on(thumbs, "tok_same");
   write_console_set(thumbs, RC_CONSOLE_MEGA_DRIVE, NULL);
   memset(&records, 0, sizeof(records));
   hashes = (rcheevos_pl_hash_t*)calloc(1, sizeof(*hashes));
   count  = 0;
   path_get_mtime(rom_a, &mtime);
   rcheevos_playlist_records_add(&records, rom_a, ROM_SIZE, mtime, hashes, count);
   snprintf(legacy, sizeof(legacy),
         "%s/cheevos/playlist/entries/Sega - Mega Drive - Genesis.lpl.json", thumbs);
   rcheevos_playlist_records_save(legacy, &records);
   rcheevos_playlist_records_free(&records);
   hashed = 9;
   rcheevos_playlist_marker_scan(&playlist_a);
   CHECK(run_task(last_pushed(), 10) && last_scan(&hashed, &requests)
         && hashed == 0,
         "§14: the entries file of the old name is read when the new one is missing");
}

/* One single-entry playlist per call, in a folder of its own */
static retro_task_t *push_scan(const char *name, const char *system,
      const char *ext, unsigned seed, char *rom, size_t rom_len,
      struct playlist_entry *entry, struct content_playlist *playlist,
      char *list, size_t list_len)
{
   char dir[1100];
   dir_path(dir, sizeof(dir), name);
   snprintf(rom, rom_len, "%s/game.%s", dir, ext);
   write_rom(rom, seed, NULL, 0);
   memset(entry, 0, sizeof(*entry));
   entry->path = rom;
   snprintf(list, list_len, "%s/%s.lpl", dir, system);
   playlist->path    = list;
   playlist->entries = entry;
   playlist->size    = 1;
   rcheevos_playlist_marker_scan(playlist);
   return last_pushed();
}

/* §4.2: a fetch that failed is not retried within ten minutes, by any
 * scan, even one that had already looked at the console */
static void test_fail_time_binds_running_scans(void)
{
   char thumbs[1100], rom_a[1200], rom_b[1200], list_a[1200], list_b[1200];
   struct playlist_entry entry_a, entry_b;
   struct content_playlist playlist_a, playlist_b;
   retro_task_t *task_a, *task_b;
   unsigned first;

   dir_path(thumbs, sizeof(thumbs), "fail_thumbs");
   settings_on(thumbs, "tok_fail");
   task_a = push_scan("fail_a", "Sega - Mega Drive - Genesis", "md", 30,
         rom_a, sizeof(rom_a), &entry_a, &playlist_a, list_a, sizeof(list_a));
   task_b = push_scan("fail_b", "Sega - Mega Drive - Genesis", "md", 31,
         rom_b, sizeof(rom_b), &entry_b, &playlist_b, list_b, sizeof(list_b));
   if (!task_a || !task_b || task_a == task_b)
   {
      CHECK(0, "both scans were pushed");
      return;
   }
   task_b->handler(task_b); /* B hashes its entry; the set is missing */

   first = test_request_count;
   run_task(task_a, 3);     /* A hashes, then sends the hash library request */
   CHECK(test_request_count == first + 1, "A asks for the hash library");
   answer(first, 0, NULL);  /* which fails */
   CHECK(run_task(task_a, 10), "A ends");

   if (!run_task(task_b, 10))
   {
      task_set_flags(task_b, RETRO_TASK_FLG_CANCELLED, true);
      answer(test_request_count - 1, 0, NULL);
      run_task(task_b, 4);
      CHECK(0, "§4.2: B sends no request within ten minutes of A's failed fetch");
   }
   else
      CHECK(test_request_count == first + 1,
            "§4.2: B sends no request within ten minutes of A's failed fetch");
}

/* §4.2: a refused token stops every scan's requests, and markers already
 * drawn are drawn no more, until the token changes */
static void test_refused_token(void)
{
   char thumbs[1100], rom_m[1200], rom_a[1200], rom_b[1200];
   char list_m[1200], list_a[1200], list_b[1200], md_hash[33], dir[1100];
   struct playlist_entry entry_m, entry_a, entry_b;
   struct content_playlist playlist_m, playlist_a, playlist_b;
   retro_task_t *task_a, *task_b;
   void *state_b;
   unsigned first;
   static const char *library = "{\"Success\":true,\"MD5List\":{}}";
   static const char *refused =
      "{\"Success\":false,\"Error\":\"Invalid user/token combination.\","
      "\"Code\":\"invalid_credentials\",\"Status\":401}";

   dir_path(thumbs, sizeof(thumbs), "token_thumbs");
   settings_on(thumbs, "tok_bad");

   /* A marked Mega Drive entry, from a fresh set holding its hash */
   dir_path(dir, sizeof(dir), "token_m");
   snprintf(rom_m, sizeof(rom_m), "%s/game.md", dir);
   write_rom(rom_m, 40, md_hash, RC_CONSOLE_MEGA_DRIVE);
   write_console_set(thumbs, RC_CONSOLE_MEGA_DRIVE, md_hash);
   memset(&entry_m, 0, sizeof(entry_m));
   entry_m.path = rom_m;
   snprintf(list_m, sizeof(list_m), "%s/Sega - Mega Drive - Genesis.lpl", dir);
   playlist_m.path = list_m; playlist_m.entries = &entry_m; playlist_m.size = 1;
   rcheevos_playlist_marker_scan(&playlist_m);
   run_task(last_pushed(), 10);
   CHECK(rcheevos_playlist_entry_has_achievements(rom_m),
         "control: the entry is marked while the token is good");

   /* A's progress request is refused. B is of another console, so only
    * the refused token, not A's failed fetch, can hold it back. */
   task_a = push_scan("token_a", "Nintendo - Game Boy", "gb", 41,
         rom_a, sizeof(rom_a), &entry_a, &playlist_a, list_a, sizeof(list_a));
   task_b = push_scan("token_b", "Nintendo - Game Boy Color", "gbc", 42,
         rom_b, sizeof(rom_b), &entry_b, &playlist_b, list_b, sizeof(list_b));
   if (!task_a || !task_b || task_a == task_b)
   {
      CHECK(0, "both scans were pushed");
      return;
   }
   state_b = task_b->state;
   task_b->handler(task_b);
   first = test_request_count;
   run_task(task_a, 3);
   answer(first, 200, library);
   run_task(task_a, 1);
   CHECK(test_request_count == first + 2 && test_requests[first + 1].progress,
         "A asks for progress");
   answer(first + 1, 401, refused);
   CHECK(run_task(task_a, 10), "A ends");

   if (!run_task(task_b, 10))
   {
      task_set_flags(task_b, RETRO_TASK_FLG_CANCELLED, true);
      answer(test_request_count - 1, 0, NULL);
      run_task(task_b, 4);
   }
   CHECK(requests_of(state_b) == 0 && test_request_count == first + 2,
         "§4.2: B sends no request once A's token was refused");
   CHECK(!rcheevos_playlist_entry_has_achievements(rom_m),
         "§4.2: no marker is drawn with a refused token");

   snprintf(test_settings.arrays.cheevos_token,
         sizeof(test_settings.arrays.cheevos_token), "tok_new");
   CHECK(rcheevos_playlist_entry_has_achievements(rom_m),
         "a new token draws the marker again");
}

/* argv[2], if given, runs only the tests whose name holds it */
static const char *only;
#define RUN(name, call) do { if (!only || strstr(name, only)) { call; } } while (0)

int main(int argc, char **argv)
{
   if (argc < 2)
   {
      printf("usage: %s <scratch dir> [test name]\n", argv[0]);
      return 2;
   }
   only = (argc > 2) ? argv[2] : NULL;
   snprintf(scratch, sizeof(scratch), "%s/scan", argv[1]);
   path_mkdir(scratch);

   RUN("media", test_media_histories());
   RUN("inv5", test_running_scan_stops(CHANGE_NONE, "control"));
   RUN("inv5", test_running_scan_stops(CHANGE_MARKER,
         "INV-5: marker setting off mid-scan: no further entry, no request"));
   RUN("inv5", test_running_scan_stops(CHANGE_CHEEVOS,
         "INV-5: achievements off mid-scan: no further entry, no request"));
   RUN("inv5", test_running_scan_stops(CHANGE_LOGOUT,
         "INV-5: token cleared mid-scan: no further entry, no request"));
   RUN("inv5", test_running_scan_stops(CHANGE_TOKEN,
         "INV-5: token changed mid-scan: no further entry, no request"));
   RUN("long_hash", test_long_path_hash_content());
   RUN("long_scan", test_long_path_scan());
   RUN("same_name", test_same_named_playlists());
   RUN("fail_time", test_fail_time_binds_running_scans());
   RUN("token", test_refused_token());
   return test_end("scan_test");
}
