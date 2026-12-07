<!-- ants-spec-format: 1 -->
# RETR-0080 — Mark the games in a playlist that have RetroAchievements

**Status:** accepted (2026-11-30).
**Kind:** implement.
**Source:** ROADMAP RETR-0080 (user request 2026-11-30; marker form and timing chosen by the user 2026-11-30).
**Target:** `local/fixes-2026-09` on the fork; offered upstream once built and used.

**Layman:** Each game in a game list that has RetroAchievements gets a small trophy beside its name, so you know before you start it; RetroArch works this out in the background and nothing about your library is sent anywhere.

## 1. Goal

When achievements are switched on and the user is logged in, opening a
playlist shows a marker beside every entry whose game has at least one
published achievement. Each content file is fingerprinted once and
remembered; the server's lists are fetched per console and refreshed
weekly. No playlist file changes.

## 2. Problem

1. Nothing in RetroArch says whether a game has achievements until it is
   loaded: the only check is `rc_client_begin_identify_and_load_game`, called
   from `rcheevos_load` (`cheevos/cheevos.c`) after the core has started.
2. `struct playlist_entry` (`playlist.h`) carries no RetroAchievements data.
   Its only content hash is `crc32`, a CRC, while RetroAchievements identifies
   games by an MD5 computed per console by `rc_hash_iterate` / `rc_hash_generate`
   (`deps/rcheevos/include/rc_hash.h`).
3. The rcheevos client exists only after a game load: `rcheevos_load` creates
   it with `rc_client_create` and logs in there, and `rcheevos_unload` may
   destroy it. Browsing playlists before any game has no client to ask.
4. RetroAchievements' hash library is not a list of games *with
   achievements*. `rc_api_init_fetch_hash_library_request` returns
   `{hash, game_id}` for every registered game. The SNES (`c=3`) hash library
   names 2818 game ids, and the SNES games list names 2848, including deprecated
   pages and subsets (measured 2026-11-30: `curl -d "r=hashlibrary&c=3"` and
   `-d "r=gameslist&c=3"` against `https://retroachievements.org/dorequest.php`,
   ids compared in Python). Whether registered games without a published set
   appear there could not be confirmed from outside; §4.2 filters on the count
   either way.

## 3. Scope decisions (agreed with the user)

- **Marker form: a small trophy icon beside the name** (user, 2026-11-30, over
  a sublabel line). Ozone and XMB use their existing achievements icon. RGUI
  cannot draw icons and shows a text marker. MaterialUI has no achievements
  icon in its asset set, so it shows the same text marker until one exists
  (§9). Author's call, flagged to the user.
- **Timing: a background check when a playlist is opened**, of the entries not
  yet checked (user, 2026-11-30, over a manual "Check for achievements"
  action).
- **Only while achievements are enabled and a login token is saved.** Author's
  call: the progress list needs the token (§4.2), and a user who has turned
  achievements off has not asked RetroArch to talk to RetroAchievements.
- **Results live in RetroArch's own cache files, never in the playlist.**
  Author's call: playlists are read by other tools and by upstream builds (§8).

## 4. Design

### 4.1 Activation

The feature runs only when all of these hold:

```c
settings->bools.cheevos_enable
&& settings->bools.cheevos_playlist_marker      /* new; default true */
&& settings->arrays.cheevos_username[0]
&& settings->arrays.cheevos_token[0]
```

`cheevos_playlist_marker` is a new boolean setting ("Show Achievements in
Playlists") in the Achievements settings group: an `S_BOOL` row in
`settings/settings_def_cheevos.h` (default `true`), its `settings_t` field in
`configuration.h`, its rows in `msg_hash_lbl_str.h`, the sublabel map in
`menu/cbs/menu_cbs_sublabel.c`, the Achievements list in
`menu/menu_displaylist.c`, and `tools/settings_table.reference`.
Everything is under `#ifdef HAVE_CHEEVOS`.

A password without a token (never logged in) does not activate it: the
feature does not log in. The token appears after the first game load logs in.

### 4.2 What the server is asked

Two requests per RetroAchievements console id, both built with the vendored
rcheevos request builders and sent with `task_push_http_post_transfer_with_user_agent`
(`tasks/task_http.c`), user agent from `rcheevos_get_user_agent`, host from
`cheevos_custom_host` or the default `rcheevos_load` uses:

| Request | Builder | Sends | Returns |
|---|---|---|---|
| Hash library | `rc_api_init_fetch_hash_library_request_hosted` | console id | `{hash, game_id}` for the console |
| All progress | `rc_api_init_fetch_all_user_progress_request_hosted` | console id, username, token | `{game_id, num_achievements, ...}` for every game on the console with published achievements; other games are omitted |

The **marked set** for a console is every hash whose `game_id` has
`num_achievements > 0` in the progress response. Only the marked set is kept.
The `rc_client` and its login are not used or touched.

A console's set is fetched when an entry of that console needs it and the
stored set is missing or older than 7 days. A failed fetch is retried no
sooner than 10 minutes later, by any scan. A progress response that refuses the token
stops the feature until `cheevos_token` changes: no scan sends another
request with it, and no marker is drawn. rcheevos reads no error code
for this request, so the refusal is the server's HTTP 401.

### 4.3 The console of an entry

New table in `cheevos/cheevos_playlist.c`: libretro system name → RC console
id (e.g. `"Nintendo - Super Nintendo Entertainment System"` →
`RC_CONSOLE_SUPER_NINTENDO`). The system name is the entry's `db_name` without
`.lpl`; when that is empty, the playlist's file name without `.lpl`.

Every entry is hashed as a load hashes it: `rcheevos_load` passes
`RC_CONSOLE_UNKNOWN` (except for `.rvz`), so rcheevos picks candidate consoles
from the extension. Call `rc_hash_iterate` until it returns 0, keeping each
`(console, hash)` pair; a pair's console is `consoles[index - 1]`, as
`rc_client_begin_identify_and_load_game` reads it. For an archive, iterate
twice: on the archive path, and on the member as §4.4 reads it.

- **Mapped:** keep only the pairs for the mapped console. An entry whose
  extension does not list that console keeps none and stays unmarked.
- **Unmapped:** keep every pair.

### 4.4 Fingerprinting

The fingerprint must be the one a game load computes (INV-1).

- Each hash uses its own `rc_hash_iterator_t` with its own `callbacks`
  (file reader on `intfstream_*` except for the disc formats below, CD reader matching
  `rc_hash_handle_cd_open_track`). The global hooks
  `rc_hash_reset_cdreader_hooks` installs are not changed.
  `rc_hash_initialize_iterator` still copies them, so the task creates an
  iterator under a lock that `rcheevos_load` holds while it writes them.
- **Arcade** (console `RC_CONSOLE_ARCADE`): path only. rcheevos hashes the file
  name, so no file is read.
- **Archive on a non-arcade or unmapped console** (`.zip`, `.7z`, or a `path#member`
  entry): the member is read into memory with libretro-common's
  `file_archive_*` (the named member; else, as `content_file_get_path` in
  `tasks/task_content.c` picks, the alphabetically first member whose
  extension the entry's core supports) and hashed as a
  buffer, with the member name as the iterator's path. That is what a game
  load hashes when RetroArch extracts the content. A core whose
  `retro_system_info` sets `block_extract` is given the archive itself, which
  the load hashes as an arcade file name; the member hash does not match it
  (§6). A member larger than 64 MiB is not read; the entry stays unmarked.
- **`.rvz`, `.wia`, `.ciso`**: `rcheevos_hash_set_callbacks` (`cheevos/cheevos.c`)
  sets one iterator's readers as `rcheevos_load` sets the global ones, and
  returns the console the image's header names, which the load passes on; the
  entry is hashed for that console alone. A header naming no console is
  hashed as any other file, as the load does.
- `.m3u`, `.cue`, `.chd`: the iterator's own handling.

### 4.5 Cache files

Under `<directory_thumbnails>/cheevos/playlist/`, next to the badge cache
(`APPLICATION_SPECIAL_DIRECTORY_THUMBNAILS_CHEEVOS_BADGES`):

```text
consoles/<console_id>.json
  {"version":1, "fetched":<unix seconds>, "user":"<username>",
   "hashes":["<md5>", ...]}                 # the marked set only

entries/<playlist file name>.<CRC-32 of the playlist's full path, 8 hex digits>.json
  {"version":1, "entries":{
     "<content path>": {"size":<bytes>, "mtime":<unix seconds>,
                        "hashes":[[<console_id>,"<md5>"], ...]}}}
```

An entry's cached hashes are reused while `size` and `mtime` match the file.
An unreadable file, an unknown `version` or a different `user` (for console
files) is ignored and rebuilt. Written with `rjsonwriter`, read with `rjson`
(libretro-common), which keeps a path's bytes as they are, valid UTF-8 or
not. A pair whose console id is 0 or above 127 is not written. On each
scan, entries no longer in the playlist are dropped from its entries file.

### 4.6 The background task

`menu_displaylist_parse_playlist` (`menu/menu_displaylist.c`) calls a new
`rcheevos_playlist_marker_scan(playlist_t*)` when §4.1 holds and no content
is running (INV-6). Every playlist counts except the image, music and
video histories, whose file names end `_image_history.lpl`,
`_music_history.lpl` and `_video_history.lpl`: they hold no games (user,
2026-12-07). It pushes one
task per playlist path; a task already queued for that path is not duplicated
(finder on the handler, as `task_push_pl_thumbnail_download` does). The task
(pattern: `tasks/task_pl_thumbnail_download.c`):

1. loads the entries cache and hashes the entries that are missing or changed,
   one entry per task iteration;
2. fetches the console sets it needs (§4.2);
3. publishes results to the main thread at least every 50 entries and at the
   end.

Before each entry and each request the task checks for running content, and
cancels itself if there is any. A scan already running also stops when a
§4.1 condition turns false or the token changes (user, 2026-12-07): the main
thread cancels it on its next frame. It resumes from the
cache next time a playlist opens.

### 4.7 Drawing

The main thread owns a lookup from content path to marked / not marked,
filled only by the task's published results. New query, cheap enough to call
per visible entry per frame:

```c
/* cheevos/cheevos_playlist.h, HAVE_CHEEVOS only */
bool rcheevos_playlist_entry_has_achievements(const char *content_path);
/* for menu drivers: an entry of the cached playlist, by menu entry */
bool rcheevos_playlist_menu_entry_marked(unsigned type, size_t entry_idx);
const char *rcheevos_playlist_menu_entry_label(unsigned type,
      size_t entry_idx, const char *label, char *s, size_t len);
```

- **Ozone** (`ozone_draw_entries`) and **XMB** (`xmb_draw_items`): draw
  `OZONE_ENTRIES_ICONS_TEXTURE_ACHIEVEMENTS` / `XMB_TEXTURE_ACHIEVEMENTS`,
  text-height, right of the label, on playlist entries (`FILE_TYPE_RPL_ENTRY`).
- **RGUI** (`rgui_render`) and **MaterialUI** (`materialui_render_menu_list`):
  append a text marker to the drawn label (the string is a `msg_hash` value).

The marker appears on the next frame after results are published in Ozone,
XMB and MaterialUI. RGUI draws only on a change, so the task's completion
callback marks its framebuffer dirty: RGUI shows the markers when the scan
ends. No menu list rebuild is requested, so the cursor never moves
(RETR-0082).

## 5. Invariants

- **INV-1** — The hash recorded for an entry equals the hash
  `rc_client_begin_identify_and_load_game` computes when that entry is loaded
  with the playlist's core, unless that core blocks archive extraction (§4.4).
  *Test:* `samples/cheevos/playlist_marker/hash_test.c`: a generated Mega Drive
  image zipped as `game.zip`, in a playlist named
  `Sega - Mega Drive - Genesis`; the recorded hash must equal
  `rc_hash_generate(RC_CONSOLE_MEGA_DRIVE)` of the unzipped bytes. The fixture
  isolates §4.4's archive rule: without it, rcheevos hashes the `.zip` as an
  arcade file name and the hashes differ. Manual: load a cached entry with
  `-v` and compare the logged hash with the entries file.
  *Breaks when:* a zipped console ROM is hashed as an arcade file name, or the
  system-name table maps a playlist to the wrong console.

- **INV-2** — An entry is marked if and only if one of its hashes is in its
  console's hash library *and* that game's `num_achievements` is above 0.
  *Test:* `samples/cheevos/playlist_marker/marked_set_test.c`, fed canned hash
  library and progress responses: game A (5 achievements) in both, and game B
  in the hash library only, absent from progress as the server sends it; one
  hash each. A's hash is marked and B's is not. The fixture isolates the
  progress filter: without it, B is marked.
  *Breaks when:* the hash library alone is taken as the marked set.

- **INV-3** — No request carries a content hash, path, file name or title. The
  only requests are §4.2's two, carrying a console id and, for progress, the
  username and token.
  *Test:* `grep -o "rc_api_init_[a-z_]*request[a-z_]*" cheevos/cheevos_playlist.c | sort -u`
  lists exactly the two `_hosted` builders of §4.2.
  *Breaks when:* a per-game lookup such as `rc_api_init_resolve_hash_request`
  (which sends the hash) is added.

- **INV-4** — Reopening a playlist whose files are unchanged reads no content
  file and, within 7 days of the last fetch, sends no request.
  *Test:* headless run (memory: headless-test-runs) with a fixture playlist:
  open it twice; the verbose log's per-scan line reports 0 files hashed and 0
  requests on the second open.
  *Breaks when:* the entries cache is not consulted, or `size`/`mtime` are
  compared wrongly so every entry looks changed.

- **INV-5** — With any §4.1 condition false, no task is pushed, no file is
  read, no request is sent and no marker is drawn. A scan already running
  reads no further file and sends no further request once the main thread
  has seen the change; an entry or request already started finishes.
  *Test:* the INV-4 run with `cheevos_enable = "false"`, and again with an
  empty `cheevos_token`: the log has no marker-scan line, and
  `cheevos/playlist/` is not created.
  `samples/cheevos/playlist_marker/scan_test.c`: the marker setting turned
  off after a scan's first entry; the scan hashes no further entry and sends
  no request.
  *Breaks when:* `rcheevos_playlist_marker_scan` is called without the §4.1
  check, a running scan is not cancelled when a condition turns false, or
  the draw path shows stale results after the setting is turned off.

- **INV-6** — No entry starts hashing and no request is sent while content
  is running. An entry or request already started finishes.
  *Test:* manual: open a large playlist, start a game at once; the verbose log
  shows the scan cancelled, and no entry or request started after the core's
  first frame.
  *Breaks when:* the task ignores content start.

- **INV-7** — The draw path never reads memory the task is writing, and never
  waits on the task or the network.
  *Test:* code review of the handover in `cheevos/cheevos_playlist.c`; a
  ThreadSanitizer headless run of the INV-4 recipe reports no race.
  *Breaks when:* the task writes into the main-thread lookup directly.

- **INV-8** — No playlist (`.lpl`) file is written by this feature.
  *Test:* in the INV-4 run, playlist directory checksums are equal before and
  after.
  *Breaks when:* results are stored in `struct playlist_entry` and the
  playlist is saved.

- **INV-9** — A cache file that is truncated, malformed, of another `version`
  or of another `user` is ignored and rebuilt, without a crash.
  *Test:* `samples/cheevos/playlist_marker/cache_test.c` feeds each kind of bad
  file; each loads as empty, and the next save writes a valid file.
  *Breaks when:* the reader trusts field types or lengths from the file.

Trust boundary: server responses and cache files are untrusted input. They are
parsed only by rcheevos' `rc_api_process_*_server_response` functions and
libretro-common `rjson` (INV-9). Fetched hashes are compared, never used as
paths.

## 6. Failure modes

| Assumption broken | Result |
|---|---|
| No network, or server down | Entries are still hashed and cached; no marker for consoles without a stored set; retried after 10 minutes (§4.2) |
| Token invalid or expired | Progress request fails; feature stops until the token changes; one log line |
| Content file missing or unreadable | Entry not marked; no cache record, so it is tried on the next scan |
| Playlist of an unmapped system | Iterator candidates used (§4.3); a hash may match on more than one console, which is harmless because any match marks |
| Zipped entry whose core blocks archive extraction | Member hash recorded; the load hashes the archive as an arcade file name, so a marker can show for a game the load does not identify |
| Archive with several ROMs and no core on the entry | The pick of §4.4 has no extension list; the first member is used, which may differ from what is loaded, so the entry may stay unmarked |
| Very large playlist | One entry per task iteration; menu stays responsive; markers fill in as batches publish |
| Cache directory not writable | Results kept in memory for the session; rescan next start |
| Game started mid-scan | Task cancels (INV-6); finished entries are already cached |

## 7. Tests

- `samples/cheevos/playlist_marker/` (new): `hash_test.c` (INV-1),
  `marked_set_test.c` (INV-2), `cache_test.c` (INV-9), `scan_test.c`
  (INV-5 for a running scan, and §4.6's history lists). They compile
  `cheevos/cheevos_playlist.c` with the vendored rcheevos and libretro-common,
  stubbing the task and HTTP layers. Each must be seen failing against a copy
  with the rule it isolates removed.
- Headless runs (INV-4, INV-5, INV-8): fixture playlist of generated ROM
  images, null video, own HOME, per the project's headless recipe.
- INV-3: the grep. INV-6, INV-7: manual run and TSan run.
- The fixtures are generated files, never commercial ROMs.

## 8. Alternatives considered (and rejected)

- **Hash library alone as the marked set.** Lists registered games, not games
  with achievements (§2 item 4).
- **Resolve each hash** (`rc_api_init_resolve_hash_request`). Sends every
  game's fingerprint to the server, one request per game: thousands on first
  run, and it reveals the library (INV-3).
- **Public web API `API_GetGameList` with `f=1&h=1`.** Gives games with
  achievements and their hashes in one call, but needs the user's personal web
  API key, a credential RetroArch does not hold.
  Source: https://git.morozoff.pro/aiden/duckstation/src/branch/sio/scripts/generate_achievement_hash_database.py
- **Fetch all consoles at once** (`console_id` 0). One 2.2 MB response of
  54247 hashes (measured 2026-11-30, `curl -d "r=hashlibrary"`), mostly for
  systems the user has no playlist for; and progress is per console anyway.
- **Store the result in the playlist JSON.** Changes a format other tools and
  upstream builds read; the result is derived and disposable, so a cache fits.
- **Use the `rc_client` and its login.** The client is created and destroyed
  around game loads, with hardcore state attached (`rcheevos_load`,
  `rcheevos_unload`); driving it from the menu would change that lifecycle.
- **Mark at playlist-scan time only.** Misses existing playlists; the user
  chose checking when a list opens.

## 9. Out of scope

- Showing progress (unlocked / total) beside the name. The progress response
  already carries it. Deferred; not yet queued.
- A MaterialUI trophy icon. Needs an asset in libretro's assets repository.
  Deferred; not yet queued.
- Picking the right member of a multi-ROM archive on an entry with no core.
  Deferred; not yet queued.
- Logging in from the menu to obtain a token. Deferred; not yet queued.

## 10. What checks this

| Rule | What catches a breach |
|------|----------------------|
| INV-1 | `samples/cheevos/playlist_marker/hash_test.c` (Mega Drive zip and `.m3u` only; other consoles' rules are not exercised) |
| INV-2 | `samples/cheevos/playlist_marker/marked_set_test.c` |
| INV-3 | the §5 grep, run by hand |
| INV-4 | headless run, by hand |
| INV-5 | headless run, by hand; a running scan: `samples/cheevos/playlist_marker/scan_test.c` |
| INV-6 | **nothing** automatic — manual run only |
| INV-7 | **nothing** automatic — code review and a TSan run by hand |
| INV-8 | headless run, by hand |
| INV-9 | `samples/cheevos/playlist_marker/cache_test.c` |

The unit tests run in `.github/workflows/Linux-samples-gfx.yml`, which
`local-CI.sh` runs.

## 11. Cross-doc impact

- `CHANGES.md` under `# Future`: one line for the new setting and marker.
- `docs/private/codebase-guide.md`: none, unless the build adds a source file
  needing griffin and bundle steps, which it does (`cheevos/cheevos_playlist.c`);
  follow its § Build variants.

## 12. Cold-eyes loop log

Rows live in `../reviews/2026-11-30-playlist-achievements-marker-loop-log.md`.

## 13. Resource cost

- **Memory:** one console's marked set at most a few thousand 33-byte hashes
  (the SNES hash library holds 5230 hashes, measured as in §2 item 4, and the
  marked set is a subset); the path lookup is one flag per playlist entry
  checked this session.
- **Disk:** one small JSON file per console used and per playlist; entries
  files are pruned to the playlist's entries on each scan.
- **Network:** two requests per console per 7 days.
- **No new dependencies.**

## 14. Migration / compatibility

New files only, versioned at 1; an unknown version is discarded and rebuilt
(INV-9). An entries file named as before 2026-12-07,
`entries/<playlist file name>.json`, is read when the new one is missing. Playlists are untouched (INV-8). Builds without `HAVE_CHEEVOS` are
unchanged.

## 15. Open questions

- Default for an upstream PR: on (as here) or off. Upstream's call when
  offered.
