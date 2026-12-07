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

#ifndef __RARCH_CHEEVOS_PLAYLIST_H
#define __RARCH_CHEEVOS_PLAYLIST_H

#include <stddef.h>
#include <stdint.h>

#include <boolean.h>
#include <retro_atomic.h>
#include <retro_common_api.h>

#include "../playlist.h"

RETRO_BEGIN_DECLS

/* Marks the games in a playlist that have RetroAchievements: each
 * content file is fingerprinted in a background task, and the
 * fingerprints are compared with the lists RetroAchievements publishes
 * per console. Results live in cache files under
 * <thumbnails>/cheevos/playlist/, never in the playlist. */

/* Starts a background check of the playlist's entries, when achievements
 * are on, a login token is saved, the marker setting is on and no
 * content is running. Main thread only. */
void rcheevos_playlist_marker_scan(playlist_t *playlist);

/* Called by the main loop once per frame. Cancels a running scan once
 * a condition rcheevos_playlist_marker_scan() checks has turned false,
 * or the login token has changed. Main thread only. */
void rcheevos_playlist_marker_poll(void);

/* Held by rcheevos_load() while it writes rc_hash's global readers,
 * which rc_hash_initialize_iterator copies; a scan creates its
 * iterators under it. Main thread or scan task. */
void rcheevos_playlist_hash_globals_lock(void);
void rcheevos_playlist_hash_globals_unlock(void);

/* Set to 1 by the main loop on each frame the core runs; a scan clears
 * it when it starts. The scan task stops when it sees it set, and reads
 * it instead of the runloop's flags, which the main thread writes. */
extern retro_atomic_int_t rcheevos_playlist_core_ran;

/* Whether the entry with this content path is known to have
 * achievements. Main thread only; never waits on the background task,
 * so it is cheap enough to call per visible entry per frame. */
bool rcheevos_playlist_entry_has_achievements(const char *content_path);

/* For menu drivers: whether a menu entry of this type and entry_idx is
 * a playlist entry, of the cached playlist, that has achievements */
bool rcheevos_playlist_menu_entry_marked(unsigned type, size_t entry_idx);

/* For menus that cannot draw the trophy: label, or label followed by
 * the text marker, written to s, when the entry is marked */
const char *rcheevos_playlist_menu_entry_label(unsigned type,
      size_t entry_idx, const char *label, char *s, size_t len);

/* ---- Internals, exposed for samples/cheevos/playlist_marker ---- */

/* One fingerprint of a content file: the console it was computed for,
 * and the MD5 as 32 lower-case hex digits. */
typedef struct rcheevos_pl_hash
{
   uint32_t console_id;
   char     hash[33];
} rcheevos_pl_hash_t;

/* A console's marked set: the hashes of its games with at least one
 * published achievement, sorted for bsearch. */
typedef struct rcheevos_pl_set
{
   int64_t fetched;     /* unix seconds of the fetch */
   char  (*hashes)[33];
   size_t  count;
} rcheevos_pl_set_t;

/* A content file's cached fingerprints, valid while size and mtime
 * still match the file. */
typedef struct rcheevos_pl_record
{
   int64_t             size;
   int64_t             mtime;
   char               *path;
   rcheevos_pl_hash_t *hashes;
   unsigned            count;
} rcheevos_pl_record_t;

/* A playlist's entries cache: records, and a path index into them. */
typedef struct rcheevos_pl_records
{
   rcheevos_pl_record_t *list;
   size_t               *index; /* RHMAP: path -> position in list + 1 */
   size_t                count;
   size_t                capacity;
} rcheevos_pl_records_t;

/* The RetroAchievements console of a libretro system name (a playlist
 * or database name without ".lpl"), or RC_CONSOLE_UNKNOWN. */
uint32_t rcheevos_playlist_console_for_system(const char *system);

/* Fingerprints a content file as a game load would (see the spec,
 * § 4.3 and § 4.4). console_id is the playlist's console, or
 * RC_CONSOLE_UNKNOWN to keep the hashes of every candidate console.
 * core_exts is the entry core's extension list, used to pick the member
 * of an archive; may be NULL. Returns false when the file cannot be
 * read; on true, *out holds *count hashes (free() it). */
bool rcheevos_playlist_hash_content(const char *path, uint32_t console_id,
      const char *core_exts, rcheevos_pl_hash_t **out, unsigned *count);

/* Builds a console's marked set from the server's hash library and
 * all-progress responses. Returns RC_OK, or the rcheevos error of the
 * response that failed (RC_INVALID_CREDENTIALS or RC_EXPIRED_TOKEN for
 * a bad token). */
int rcheevos_playlist_marked_set_build(
      const char *hash_library, size_t hash_library_len,
      int hash_library_status,
      const char *progress, size_t progress_len, int progress_status,
      rcheevos_pl_set_t *out);

bool rcheevos_playlist_set_has(const rcheevos_pl_set_t *set,
      const char *hash);
void rcheevos_playlist_set_free(rcheevos_pl_set_t *set);
/* A console cache file; false (and *out empty) unless it is whole,
 * of this version and of this user. */
bool rcheevos_playlist_set_load(const char *file, const char *user,
      rcheevos_pl_set_t *out);
bool rcheevos_playlist_set_save(const char *file, const char *user,
      const rcheevos_pl_set_t *set);

rcheevos_pl_record_t *rcheevos_playlist_records_find(
      const rcheevos_pl_records_t *records, const char *path);
/* Adds a record for path, taking ownership of hashes; NULL on failure,
 * when hashes is freed. */
rcheevos_pl_record_t *rcheevos_playlist_records_add(
      rcheevos_pl_records_t *records, const char *path,
      int64_t size, int64_t mtime,
      rcheevos_pl_hash_t *hashes, unsigned count);
void rcheevos_playlist_records_free(rcheevos_pl_records_t *records);
/* An entries cache file; false (and *out empty) unless it is whole and
 * of this version. */
bool rcheevos_playlist_records_load(const char *file,
      rcheevos_pl_records_t *out);
bool rcheevos_playlist_records_save(const char *file,
      const rcheevos_pl_records_t *records);

RETRO_END_DECLS

#endif /* __RARCH_CHEEVOS_PLAYLIST_H */
