<!-- ants-roadmap-format: 1 -->
<!-- Generated from the Ants Terminal roadmap store. Edit it with roadmap_log; hand edits are discarded by the next write. -->
<!-- ants-roadmap-id-high-water: RETR=97 RETR#S=160 -->

# RetroArch Fork — Roadmap

Tracking file for this downstream fork of `libretro/RetroArch`. Items here are fork-local — they drive the audit / review / spec workflow on this side. Anything ready to send upstream is rebased and PR'd separately against `libretro/RetroArch`.

Status markers:

- 🚧 in progress
- ✅ done (kept for audit-recurrence detection)
- 🚫 Dropped (closed, not done)

- 📋 pending

- 💭 deferred / waiting on upstream

- 🚫 won't-fix / verified-FP / resolved-stale (kept for audit-recurrence detection — the static analyser will re-report these every run)

Sub-points inside older entries use 🔄 for 💭 and ❌ for 🚫.

Severity: **CRITICAL** > **HIGH** > **MEDIUM** > **LOW**.

---

## 📊 Bundle progress (running summary)

Fixes land on `local/fixes-2026-04`. Each bundle is one logical theme; commits inside a bundle are the per-site changes.

| Bundle | Commit | Theme | Sites |
| --- | --- | --- | --- |
| 1 | `a9f5dcf7f4` `17cea42c5b` `9953abc994` | Wayland UAF defensive · BPS NULL deref · UPnP recursion | 3 |
| 2 | `403106af54` | Atomic save (tmp + rename) — task_save (3) + disk_index_file | 4 |
| 3 | `1f59d9d31d` | Bounds-check malicious save-state / replay file format | 3 |
| 4 | `8aedb937f1` | Local IPC + cheevos: localhost-bind, RAM bounds, chmod 0600, strcpy→memmove | 5 |
| 5 | `8eab27096d` `e54e1568ac` | Deref-before-NULL-check sweep (Linux build) + .claude/ gitignore | 8 |
| 6 | `6423760b01` | clang-analyzer security.ArrayBound: bind-order, scanline_even, mixer, options | 4 |
| 7 | `de0c6000c8` | task_http UAF cleanup at caller layer (core updater + pl thumbnail) | 3 |
| 8 | `9bf01aabdb` | Config triad cleanup: zombie settings, pool-overflow assert, default-mismatch | 3 |
| 9 | `088289d088` | Rewind compressor: bound `find_change` / `find_same` walks (incl. SSE2 path) | 1 |
| 10 | `bcb1ad483c` | Audio init buffer leaks · Menu init NULL-deref · BSV checkpoint malloc-fail | 3 |
| 11 | `9f7b59bcc1` | task_screenshot OOM NULL-deref · task_overlay calloc-OOM leak | 2 |
| 12 | `18b55ec71a` | Cloud sync manifest UB/traversal · core_option_manager OOM (×2) · webdav uninit-stack + OOM | 4 |
| 13 | `2386e898d4` | WebDAV digest-challenge: parse hardening (5 sites) + comparison typo + cnonce randomisation | 3 |
| 14 | `46855caa12` | libretro env callbacks: NULL-guard 8 SET_*/GET_* sites + GET_LANGUAGE HAVE_LANGEXTRA fallback | 9 |
| 15 | `149fdd5c1d` | Audio + gfx font init: free calloc'd struct on sub-init failure (6 sites) | 6 |
| 16 | `72b2a839f8` | gx_joypad pad bound (Wii) + webdav 404-body local-file write filter | 2 |
| 17 | `e3d7394951` | S3 SigV4 contract: path encoder + canonical query string sort | 2 |
| 18 | `349cc5644b` | Deref-before-check follow-up: command.c + video_driver.c + video_shader_parse.c | 3 |
| 19 | `5c99961ccd` | Realloc-leak class: runahead mylist_resize + bsv uint32s_bucket_expand (incl. adjacent calloc fix) | 3 |
| 20 | `d973d6cc0c` | Netplay password security: platform-CSPRNG salt + constant-time hash compare | 3 |
| 21 | `3d10605ee4` | BSV uint32s_index: double-free guard + RHMAP_PTR auto-create gate | 2 |
| 22 | `71fa88edb0` | Wayland NULL-deref + DnD leak (audit M `oi`, clang-tidy `os->output`, getline/buffer leak) | 3 |
| 23 | `89b8adf690` | Slang shader: explicit NULL-guard on four set_decoration sites | 4 |
| 24 | `92d8e97cd5` | Runahead temp-DLL: CSPRNG suffix + O_EXCL/O_NOFOLLOW atomic create | 1 |
| 25 | `e9681a0a4d` | ui_qt: NULL-guard the five SHDR_FLAG_MODIFIED writes | 5 |
| 26 | `c2818d5cfd` | Cloud sync read: verify Content-Length on response body (webdav + google_drive + s3) | 3 |
| 27 | `9ed554ae3b` | Resource caps: LAN host-discovery (256-host cap) + CUE serial-malloc (64 MiB ceiling, file_size clamp) | 2 |
| 28 | `856758e6b8` | clang-tidy MEDIUM memory-leak class: 7 sites (core_backup empty-strdup, core_info outer-struct ×2, gfx_animation delay==0, ozone node write-back, menu_setting double-strdup ×2, discord duplicate-key) | 7 |
| 29 | `ab7f4d0f6e` | clang-tidy MEDIUM branch-on-uninitialized-value: 3 stack-buffer reads on edge paths (task_screenshot, verbosity, menu_displaylist) | 3 |
| 30 | `e1d376da4c` | runahead: re-query savestate size mid-run (runahead_save_state + preempt_run) — heap-overflow guard on cores that grow state | 2 |
| 31 | `630c7294fd` | Audit S6 + S8: bind-index decomposition `_Static_assert` (menu_cbs_scan) + XInput XUSER_MAX_COUNT cap (`MAX_XINPUT_USERS = 4`, sweep xinput_joypad + xdk_joypad bound) | 3 |
| 32 | `c3ebdb11e4` | Cloud sync upload cap (Phase 1 of streaming spec): `cloud_sync_max_upload_mb` setting + cap check at `cloud_sync_update` dispatch (one site, serves s3 + webdav + google_drive) + UI under Cloud Sync (Advanced) | 1 |
| 33 | `e67532e244` | Audit S7: Wayland touch-slot index off-by-one (`<=` → `<`) at `input_wl_touch_state` + invariant comment naming `wl_touch_handle_down` slot-allocator as bound owner | 1 |
| 34 | `9ddc80cb84` `b27a516cf5` `db21ebd07e` `d6bbeeab55` `233568bfe0` `335bb31cf9` | Spec-needed cluster closure (S11 strip + S12 cppcheck suppress file + S3 wayland if/else + S1+S10 (1u<<N) UB sweep + S5 input_key_pressed bounds + S2 MENU_LIST_GET_SELECTION caller NULL-guard sweep) | 6 |
| 35 | `8c3d825be6` | Audit S4: per-line cppcheck suppressions for the three EGL-by-design context drivers (xegl_ctx + qnx_ctx + vivante_fbdev_ctx) — closes the cluster | 1 |
| 36 | `44e71ead14` | Audit S2 ext: materialui (3 sites: 3014, 10377, 10977) + rgui (4 sites: 5217, 7394, 7671, 8263) — same MENU_LIST_GET_SELECTION `->size` deref pattern Bundle 34 swept in xmb/ozone/cbs, applied to the indie-review-listed materialui/rgui sites | 2 |
| 37 | `e35479c146` | clang-tidy HIGH `vulkan_overlay_free`: gate destroy-loop on `vk->overlay.images` non-NULL (the existing `if (vk->overlay.images)` was *after* the loop's per-element read — wrong order) | 1 |
| 38 | `e1e0fd8e1d` | clang-tidy MEDIUM `bugprone-incorrect-roundings`: switch the cited cluster to `lroundf` (gfx_widgets.c:882/886/894 — same idiom three lines apart; materialui.c:8872; ozone.c:9575-9576 + 9750/9752/9753) | 9 |
| 39 | `9edf7ffa57` | clang-tidy MEDIUM `bugprone-suspicious-memory-comparison` at vulkan.c:5899 — narrow `memcmp` from the enclosing struct to the bare `float[16]` `.data` member; comment block documents the bit-exact change-detection intent | 1 |
| 40 | `2760d936c8` | clang-tidy MEDIUM `bugprone-sizeof-expression` at gfx_widgets.c:380/980/1934 — three FIFO write/read sites used `sizeof(msg_widget)` (pointer var); switched to `sizeof(disp_widget_msg_t*)` to match the init-site style at line 2126 (`MSG_QUEUE_PENDING_MAX * sizeof(disp_widget_msg_t*)`). Pointer size identical, intent now explicit at the call-site, FP no longer fires. Cluster too narrow (one file) for an AUDIT-POLICY entry. | 3 |
| 41 | `9498278d7e` | clang-tidy MEDIUM `clang-analyzer-security.FloatLoopCounter` cluster (13 sites): `menu/menu_displaylist.c:16166/16193/16243/16269/16317/16344` (DROPDOWN_LIST switch ST_INT/FLOAT/UINT, both subcases) + `menu/menu_displaylist.c:16509/16536/16585/16611/16658/16685` (DROPDOWN_LIST_SPECIAL switch, same shape) + `ui/drivers/ui_qt_widgets.cpp:518` (UIntComboBox::populate, missed by audit cite) + `ui/drivers/ui_qt_widgets.cpp:713` (UIntRadioButtons ctor). All `for (float i = min; i <= max [+ half_step]; i += step)` switched to integer index `for (int j = 0; j <= n_steps; j++)` with `n_steps = (int)((max - min) / step)` (or `+ half_step` for ST_FLOAT to match existing termination), and `i = min + (float)j * step` derived inside the loop body. Iteration count now deterministic; matches old code's intended count for non-pathological inputs. Cluster spans menu_displaylist + Qt only — too narrow for AUDIT-POLICY. | 13 |
| 42 | `e629aaaac2` | clang-tidy MEDIUM `bugprone-signed-char-misuse` cluster (5 sites). Each site fixed at the right level rather than uniformly: `menu/cbs/menu_cbs_ok.c:4151` — `int ret = false` was widening the `int8_t` return of `config_save_overrides`; declared `ret` as `int8_t` directly so the assignment matches the function signature (the switch on -1/0/1 still works). `libretro-db/rmsgpack.c:371` — `*s = (int8_t)tmp.u8` is the intentional msgpack 1-byte signed-int sign-extension; made the widening explicit `*s = (int64_t)(int8_t)tmp.u8` and added a one-line comment so the intent reads as deliberate. `menu/drivers/xmb.c:456/1921` — field `char entry_index_offset` only ever stores 0/1/2 (set at xmb.c:3502-3511); changed the field type to `unsigned char` so the read at line 1921 widens cleanly. `menu/menu_explore.c:303-305` — cast `p[0..2]` through `(unsigned char)` to match the existing pattern at line 287-288 in the same file (`return (unsigned char)a->path[0] - (unsigned char)b->path[0]`); avoids sign-extension UB if `char` is signed and the byte has the high bit set, since TOLOWER indexes a 256-entry table where a sign-extended negative would overflow. Cluster spans 4 unrelated subsystems — too narrow for AUDIT-POLICY, and the diagnostic itself already exists upstream. | 5 |
| 43 | `dbb3f030c3` | clang-tidy MEDIUM divide-by-zero cluster (4 cited / 2 fixed + 1 verified-FP, 1 covered-by-fix). Two source-level fixes rather than four per-site bandaids: `menu/drivers/materialui.c:8872` (init-time clamp) — added `if (font_data->glyph_width < 1) font_data->glyph_width = 1;` immediately after the `lroundf(font_size * 0.75f)` initial assignment in `materialui_init_font`. Reachable failure: font_size rounds to 0 AND the conditional `char_width > 0` overwrite at line 8919 doesn't run (font load failed or returned 0). The clamp covers the two cited divides (4727, 5566) plus six identical `width / glyph_width` patterns in the same file (4953, 5135, 5246, 5851, 6733, 6864) that the analyzer didn't flag but share the same denominator — fixing at the source kills the class. `menu/drivers/rgui.c:2411` (top-of-function guard) — added `if (max_width < 1 \|\| max_height < 1) return false;` to `rgui_downscale_thumbnail`. The caller at line 2556 already gates `image_src->{width,height} >= 1` but leaves `thumbnail->max_{width,height}` unchecked, so the `display_aspect_ratio = max_width / max_height` divide at line 2422 and the SCALE_POINT-branch divides at lines 2477-2478 (cited as 2473) could both hit zero. Returning false matches the existing failure mode (caller frees `image_resampled.pixels` — initialized NULL, so `free(NULL)` no-op when we early-return without allocating). `menu/menu_setting.c:5773` — verified FP. The mod-by-types at line 5785 reads `(current_idx + types - 1) % types` where `types` comes from `libretro_device_get_size`, which unconditionally seeds `devices[0]=NONE` and `devices[1]=JOYPAD` before any conditional logic, guaranteeing `types >= 2` on return. clang-analyzer doesn't trace into the helper to learn the invariant. The right-side counterpart at line 8088 has the same guarantee. No code change. Cluster too narrow (2 unrelated files post-FP) for AUDIT-POLICY. | 2 |
| 44 | `5e7692e5ce` | clang-tidy MEDIUM `bugprone-suspicious-string-compare` cluster (10 cited sites across 5 files; roadmap "~14 sites" estimate was rough). All verified correct-intent ("if differ from constant"); no inverted-logic bugs in this batch. Mechanical close-out — appended explicit `!= 0` to each call: `core_info.c:1550` (suffix is NOT `_libretro` → strip it; the `+ 1` on the size already covers null-terminator for exact match), `menu/menu_displaylist.c:2587` (menu is NOT ozone), `menu/menu_displaylist.c:2695/2697` (entry->core_{name,path} != FILE_PATH_DETECT placeholder), `menu/menu_explore.c:534` (extension is NOT `.lpl` → skip), `menu/menu_explore.c:564` (entry->db_name differs from filename → use db_name as override), `network/netplay/netplay_frontend.c:3258` (resolved input differs from client → signal resim needed), `network/netplay/netplay_frontend.c:3299` (merged input differs from previous → signal resim needed), `network/netplay/netplay_frontend.c:6953` (MITM server returned non-zero session id → proceed with handler init; we sent zeroed unique, server should fill), `retroarch.c:799` (midi driver fell back to a different ident → write fallback name back to settings). Re-ran clang-tidy: cluster cleared to zero. Build verified clean. The `if (memcmp(...))` / `if (strcmp(...))` shorthand is house style throughout the codebase — these are the specific sites the linter calls out, and `!= 0` preserves semantics exactly while making "non-zero means differ" explicit at each call site. Cluster spans 5 unrelated files but with a uniform single-character mechanical fix — too narrow for an AUDIT-POLICY style entry. | 10 |
| 45 | `794a7a04bf` | cppcheck MEDIUM `nullPointerOutOfMemory` cluster in cloud-sync HTTP request builders (60 raw deref findings: 29 in `network/cloud_sync/google_drive.c`, 31 in `network/cloud_sync/webdav.c` — collapsing to 17 distinct allocation sites once the same alloc's downstream derefs are counted only once; roadmap "23 sites in webdav" estimate was based on the 2026-04-25 snapshot which didn't include the 12 `nullPointerArithmeticOutOfMemory` sub-findings against the digest header builder's `header + _len` strlcpy chain). Pattern: every public driver entry point (`*_sync_begin`, `*_read`, `*_update`, `*_delete`) and every internal context-builder (refresh-then-retry, folder-walk, begin-with-token, oauth-device-flow, digest-auth chain) had calloc/malloc returns dereferenced unconditionally on the next line — `task_http` hardening covered the network layer, but the per-driver state allocations were untouched. Fixes by category: **8 google_drive.c sites** — `gdrive_refresh_then_retry:516` (call cb_st->cb(false), free cb_st, return — caller has already passed cb_st ownership), `gdrive_resolve_parent:873` (same pattern), `gdrive_begin_with_token:1134` (call cb(NULL,false,NULL)), `gdrive_sync_begin:1175/1194` (return false — `task_cloudsync.c:1344` "Could not begin" path), `gdrive_read/update/delete:1335/1516/1653` (return false). **9 webdav.c sites** — `webdav_create_ha1_hash:194` / `_ha1:360` / `_ha2:383` (return NULL on malloc fail; existing caller at digest-parser line 244 already handles `if (!webdav_st->ha1hash) goto parse_fail`), `webdav_create_digest_response:406` (NULL-check own malloc + propagate up if `ha1`/`ha2` is NULL — frees the surviving sibling alloc), `webdav_create_digest_auth_header:476` (NULL-check own malloc + propagate up if `response` is NULL), `webdav_sync_begin:652` (free auth_header, return false), `webdav_read:765` / `_update:931` / `_delete:1058` (return false). The webdav digest chain is the load-bearing piece — `webdav_get_auth_header` already returns NULL when no creds are configured, and `task_push_http_*` handles a NULL `headers` arg cleanly (`task_http.c:542`), so the OOM-NULL propagation hits an established edge: a 401 retry path that the existing `webdav_needs_reauth` loop will retry once and then settle to a clean failure cb if OOM persists. Pattern mirrors the `webdav_ensure_dir` malloc NULL-check at `webdav.c:841` (Bundle 12, commit `18b55ec71a`) and the `task_overlay_handler` calloc-OOM cleanup pattern (Bundle 11). Re-ran cppcheck: zero `*OutOfMemory` findings remaining in either file. Build clean. Cluster too narrow (2 files in one subsystem) for an AUDIT-POLICY entry — but the pattern itself ("dereferencing a freshly-calloc'd pointer without a NULL check") is documented in [`docs/private/AUDIT-POLICY.md`](AUDIT-POLICY.md) as a class to fix at-source rather than suppress. | 17 |
| 46 | `6f59dc0558` | indie-review Tier-3 MENU dead-vtable-slots cleanup (5 slots, 8 files, net -59 lines). Removed `set_thumbnail_content` (dispatched nowhere — ozone+xmb populated the slot but only ever called the static fn directly), `update_thumbnail_path` (dispatched at `menu_cbs_scan.c:164-170` but every driver registered NULL), `list_prepend` (no driver fills, no caller dispatches), `navigation_increment` + `navigation_decrement` (dispatched 4× in `menu_driver.c` but every driver NULL — the noisy `xmb.c:10322-10325` comment block already documented "linking these just duplicates work"). Strip ordering: header struct first → cascade of `Wincompatible-function-pointer-types` from each driver flagged exactly which entries to drop next, removed in lockstep. Static functions `ozone_set_thumbnail_content` and `xmb_set_thumbnail_content` retained — they are direct call-sites inside their own files (10 + 8 calls respectively), only the vtable entries were dead. Trimmed 2 stale function-name lines from a doc-comment in `gfx/gfx_thumbnail.h` since the wrapper functions they named (`menu_driver_set_thumbnail_content`, `menu_driver_update_thumbnail_path`) had been removed long before. The 4 nav dispatch sites in `menu_driver.c` (UP/DOWN + SCROLL_UP/SCROLL_DOWN) collapsed cleanly — no surrounding `if`-block restructuring needed; only the trailing `if (foo) foo()` paragraph deleted. Build clean. | 5 |
| 47 | `54fc62b5c5` | audit LOW `ai/game_ai.c:153 + 182-184` — strcpy/strcat → strlcpy/strlcat (4 sites, 1 file, +4/-4). `game_ai_load` strcpy(g_game_name, name) bounded at sizeof(g_game_name) (1024 bytes); `game_ai_think`'s `data_path` build-up (strcpy of game_ai_lib_path + strcat "/data/" + strcat g_game_name) — three calls into a 1024-byte stack buffer from two 1024-byte global buffers, easily over-shootable — each bounded against sizeof(data_path). File already includes `<compat/strl.h>`; mechanical migration. Module is opt-in (`HAVE_GAME_AI=0` in default Linux config), so default build unchanged; standalone compile of game_ai.c with `-DHAVE_GAME_AI=1 -D_GNU_SOURCE -Wall -Wsign-compare` clean. Bundle small + scope-bounded; cluster too narrow for AUDIT-POLICY (one opt-in file, four sites). | 4 |
| 48 | `13689e17da` | audit MEDIUM `cores/libretro-video-processor/video_processor_v4l2.c:670/683/691` — calloc + strdup OOM NULL-checks in `v4l2_frame_times` (3 guards, 1 file, +6/-0). Three sites all feed an immediate `printf("%s", ...)` or `snprintf` body-deref of the result, so OOM here is a NULL-deref, not just a missed stat sample: lazy-init calloc (line 670) → `printf("%s", ft_info)` inside the once-per-second block at line 681; rotate-buffer calloc (line 683) → same downstream; `ft_info2 = strdup(ft_info)` (line 691) → `snprintf(..., "%s", ft_info2)` at 696. Three early-returns; function is `void`, called per dequeued v4l2 buffer, so an OOM-skipped frame just leaves `ft_info` NULL (next call's `if (ft_info == NULL)` retries the lazy init) and `ft_info2` NULL (cleanup site `close_devices` at 1559-1562 already gates `if (ft_info2)`). Module is opt-in (`HAVE_VIDEOPROCESSOR=0` per Makefile.common:2259-2261), so default Linux desktop build unchanged. Same opt-in / mechanical-fix shape as Bundle 47; cluster too narrow for AUDIT-POLICY (one opt-in file, three guards). | 3 |
| 49 | `0a6c471d46` | indie-review Tier-3 MENU `materialui` ident-invariant lockdown (1 comment block, 1 file, +6/-0) + roadmap reconciliation of two stale Tier-3 cross-references. **Code change:** 6-line invariant comment above `menu_ctx_mui`'s vtable-struct definition at `menu/drivers/materialui.c:12196` calling out that the `.ident` is intentionally `"glui"` (not `"materialui"`, despite the file/struct/UI-label naming everywhere else) for backward-compat with saved `retroarch.cfg` files, and naming `"glui"` as the only valid ident-string for any future `string_is_equal(menu_ident, ...)` check on this driver. Verified-no-live-mismatch first: 11 callsites in the codebase all use `"glui"`; renaming the ident is rejected as it would break user configs. **Roadmap reconciliations:** (1) `MENU — materialui ident "glui"` (audit S11 recurrence, latent-risk class) closed by the comment lockdown above. (2) `CHEEVOS — rcheevos_filter_url_param overlapping strcpy at cheevos_client.c:169` closed as a duplicate cross-reference of the audit-section ✅ entry — fix landed in `8aedb937f1` Bundle 4 (`strcpy → memmove(start, next+1, strlen(next+1)+1)`); the indie-review tier-3 entry was a stale re-listing. No new code change needed for the cheevos closure. Cluster too narrow for AUDIT-POLICY (one comment line in one file). | 1 |
| 50 | (doc-only) | indie-review cross-cutting Tier-1 `🔥 Path traversal via attacker-supplied cloud-sync manifest` (`tasks/task_cloudsync.c:640`) closed as a duplicate cross-reference of the audit-section ✅ High entry (line ~93). Fix landed in `18b55ec71a` Bundle 12 — `task_cloud_sync_fetch_server_file` now captures `slash = strchr(key, '/')` first and treats `path = NULL`/empty/leading-slash/`..`-containing as malformed, short-circuiting with `RARCH_WARN` + manifest update + `sync_state->failures = true`. Verified in current code at `task_cloudsync.c:644-658`. Same reconciliation shape as Bundle 49's two stale closures — three independent reviewers (audit, tasks-lane, cloud-sync) flagged the same root cause from different angles; the audit-section entry was the canonical record and the cross-cutting Tier-1 listing carried the same cite forward. No new code change. | 0 |
| 51 | `220b4e07be` | audit LOW `cores/libretro-video-processor/video_processor_v4l2.c:617, 1297` — `strcpy(splitresolution, video_capture_resolution)` → `strlcpy(..., sizeof(splitresolution))` (2 sites, 1 file, +2/-2). Both buffers are `ENVVAR_BUFLEN` (1024) statics; source `video_capture_resolution` is bounded by `strlcpy` at lines 611/1236 to its sizeof, so the original `strcpy` was safe-by-construction (NUL-terminated within destination's bounds). Mechanical migration brings the calls in line with the rest of the file — the same function uses `strlcpy` for `video_capture_resolution` / `video_device` / `audio_device` / `video_capture_mode` etc.; the two `strcpy` sites were the only outliers. File already includes `<compat/strl.h>`. Module is opt-in (`HAVE_VIDEOPROCESSOR=0` per Makefile.common:2259-2261), so default Linux desktop build unchanged. Same opt-in / mechanical-fix shape as Bundle 47 (`ai/game_ai.c`) and Bundle 48 (the same file's OOM null-checks); cluster too narrow for AUDIT-POLICY (one opt-in file, two sites). | 2 |
| 52 | `b510d9d654` | indie-review Tier-1 cross-cutting `🔥 No atomic write on disk-save paths` — third bullet (`network/cloud_sync/{google_drive,webdav,s3}.c` every downloaded synced file). Bundle-2 `tmp+rename` idiom applied to the three `*_read_cb` callbacks (3 sites, 3 files, +138/-17). Each site: open `<file>.tmp` in `WRITE` mode, write the body and check the return-byte count, close; on full-write success `filestream_delete(dest); filestream_rename(tmp, dest)`; reopen `dest` in `READ` mode for the caller's MD5-then-close cycle (`task_cloud_sync_fetch_cb`); on partial-write/open/rename/reopen failure `filestream_delete(tmp_path); success=false`. Behavior change in failure paths only: a previously partial write or failed local open silently returned `success=true, file=NULL` (the "remote-doesn't-have-file" contract per `cloud_sync_driver.h:25-29`), so the next sync skipped the file; now those paths report `success=false`, causing a refetch. Local `make -j$(nproc)` clean (webdav.c + google_drive.c rebuilt); s3.c is opt-in (`HAVE_S3=0` in default config) but the change is structurally identical to the other two and uses the same set of `filestream_*` calls already present elsewhere in s3.c. Combined with the Content-Length verification already in place (line 219), this closes the cross-cutting "downloaded synced file gets silently truncated/corrupted" failure mode. Pairs with the Bundle 12 path-traversal fix (closed as duplicate in Bundle 50) — both protect the local filesystem from a hostile sync server. | 3 |
| 53 | `f980df5d63` | indie-review Tier-3 DRIVER PATTERN `*_driver_find_driver` dedup. Survey at fix-time found 9 sites with the same canonical "Couldn't find any X / available are: ... / default to first" RARCH_ERR/RARCH_LOG_OUTPUT/RARCH_WARN block (audio, microphone, input, video, menu, location, camera, bluetooth, wifi, record), not 4 — indie-review only listed the largest. Hoisted into `driver_log_unknown(label, prefix, drv, verbosity_enabled)` in `retroarch.c` (decl in `driver.h`); reuses existing `find_driver_nonempty()` registry to enumerate idents so call sites don't need to know each subsystem's concrete `driver_t` type. Cloud-sync keeps its own variant — fallback target is `"null"` not first-driver, plus extra "only log if user named one" guard. Format normalized at the same time: `menu_driver_find_driver`'s "couldn't find" went WARN→ERR to match the other 9 subsystems; `menu` and `microphone` lost a stray trailing period; `microphone` lost a redundant inner null-check inside a loop already guarded by the same expression. No control-flow change at any call site. Net +70/-124 across 10 files (driver.h + 9 .c files). Build clean, binary smoke-tests OK. | 9 |
| 55 | `3537f96a38` | Two clusters cppcheck surfaced post-Bundle 54. **S2 follow-up sweep — 5 missed sites the Bundle 34/36 sweep didn't catch:** `ozone.c:4767` `ozone_change_tab` `menu_stack->size` after `MENU_LIST_GET(menu_list, 0)` — added `if (!menu_stack) return;`; `ozone.c:8009` `ozone_set_thumbnail_content` imageviewer branch — gated `selection_buf->list[selection].userdata` deref via ternary on `selection_buf`; `ozone.c:11770` `ozone_selection_changed` — added `if (!selection_buf) return;` before the deref-using node init; `xmb.c:1626` imageviewer branch — same shape as ozone:8009, gated via ternary; `materialui.c:10050` `materialui_preswitch_tabs` — added `if (!menu_stack) return false;` between `MENU_LIST_GET(menu_list, 0)` and the `->size` read. The Bundle 34 grep keyed on the inline `MENU_LIST_GET_SELECTION(...)->size` form and the Bundle 36 sweep extended the same key to materialui/rgui — both missed sites where the assign-then-deref were spread across more lines, and both keyed only on `selection_buf` rather than `menu_stack` (the other macro the S2 contract covers). **Bundle 54 dead-clause cleanup — 4 sites in `menu_cbs_ok.c`:** `sys_info = &runloop_state_get_ptr()->system` is the address of a static struct member (cannot be NULL); Bundle 54 conservatively kept `\|\| !sys_info` clauses to match surrounding style, cppcheck correctly identified them as dead. `:7637` dropped `\|\| !sys_info` from disk_index handler; `:7648` stripped now-redundant `if (sys_info)` from same function; `:8354` dropped `\|\| !sys_info` from disk_cycle_tray_status (the now-unused `sys_info` decl was also removed); `:8390` dropped `\|\| !sys_info` from disk_image_append (decl retained, still used at `:8425`). Net +27/-11 across 4 files. Build clean. cppcheck cluster cleared on all 4 files post-fix. | 9 |
| 54 | `6dae6b6377` | Deref-before-NULL-check follow-up sweep on the larger files Bundle 5 deferred (`menu/cbs/menu_cbs_ok.c`, `menu/drivers/{ozone,xmb,materialui}.c`, `network/netplay/netplay_frontend.c`). cppcheck flagged 21 `nullPointerRedundantCheck` raw findings; triaged into 13 distinct sites — all addressed, cluster cleared to zero post-fix. **Real deref-before-check (9 sites — moved deref after guard):** `menu_cbs_ok.c:7635/8350/8384` `settings->bools.*` preceded the `if (!settings)` check by 3 lines; `ozone.c:11901` `(uintptr_t)ozone->pending_message` preceded the `if (!ozone) return;` check by 22 lines; `xmb.c:9695` `xmb->show_playlist_tabs + xmb_list_get_size(xmb,...)` preceded `if (!xmb)`; `xmb.c:9715` `selection_buf->size` outside the existing `if (selection_buf && ...)` guard at line 9710 — gated the whole `xmb_calculate_visible_range` block on `selection_buf`; `materialui.c:5916` `node->entry_width` derefed unconditionally with the `if (node)` thumbnail-draw block 88 lines later being dead — added `if (!node) return;` before deref-using layout math; `materialui.c:9659` `settings->uints.menu_remember_selection` preceded the `if (!mui \|\| !settings)` check; `materialui.c:12045` `strlen(path)` preceded the `(path && *path)` check 4 lines later — moved `strlen` inside the guarded block. **Dead defensive consistency-fixes (4 patterns):** `menu_cbs_ok.c:1413` `if (delim)` where `delim` was a stack-array address (the surrounding while-loop already derefs it) — removed dead check; `ozone.c:3646/3749` `if (ozone->theme)` for fields derefed unconditionally 8+ other places in the same function — `ozone->default_theme` is set at init (`ozone.c:9275`) and `ozone->theme` is set unconditionally by `ozone_set_color_theme`, never NULL post-init; folded conditional assignments into unconditional initializers; `ozone.c:5903` `if (node) y += node->height;` where outer `if (!node \|\| ...) goto border_iterate;` already excluded NULL — removed dead check; `ozone.c:8010` + `xmb.c:1620` bare `strcmp(s,"imageviewer")` with sibling branches NULL-checking `s` — added `s &&` for consistency (xmb has documented NULL-passing callers at `xmb.c:1952/1959/2149/2843`); `netplay_frontend.c:8656/8931` `((key && *key) && (value && *value))` where `key = buf_data` (malloc-NULL-checked at 8634/8909) and `value = delim + 1` (delim NULL-checked at 8650/8925) — both non-NULL when the check runs; simplified to `*key && *value`. Closes the "📋 Larger files (`ozone.c`, `materialui.c`, `xmb.c`, `netplay_frontend.c`, `menu_cbs_ok.c`) need per-site review" sub-bullet of the indie-review/audit Bundle 5 deref-before-check cluster (line 111). Net +48/-35 across 5 files. Build clean. | 13 |
| 56 | `78729e2ca6` | cppcheck post-55 warning-level sweep on `network/` + `tasks/` — five small unrelated findings each fixed at the right level. **Dead clause (1):** `network/cloud_sync/s3.c:380` `s3_parse_url` log line had `(!bucket \|\| !*bucket) ? "(none)" : bucket`; `bucket` is NULL-checked at the function-entry guard (line 147) so the `!bucket` clause cannot fire — reduced to `(!*bucket) ? ...`. Same dead-clause shape as Bundle 54/55 cleanups. **Format-string `%d` -> `%u` for `unsigned` args (2):** `network/netplay/netplay_frontend.c:8854-8855` `player_count`/`spectator_count` in the netplay announce body (both declared `unsigned` at lines 8747-8748 and filled by `retrieve_client_count(netplay, unsigned*, unsigned*)`); `tasks/task_autodetect.c:243` `_alt%d` for `alternative` (`unsigned` parameter at line 218, with `if (alternative > 0)` guard). Wire-format unchanged in practice since the values are always non-negative; the format now matches the actual argument type. **NULL-guard on attacker-influenced data (1):** `tasks/task_cloudsync.c:644` Bundle 12 hardened the path-traversal cases against malformed `path` (NULL/empty/leading-slash/`..`-containing) but missed the case where `key` itself is NULL — `CS_FILE_KEY(server_file)` returns `server_file->alt` which is JSON-derived (`tcs_string_handler` at line 130) and may be NULL when `tcs_object_member_handler` saw a "path" member but `tcs_string_handler` never got the value-string. `strchr(NULL, '/')` is UB. Fix: `slash = key ? strchr(key, '/') : NULL` so the existing `!path` short-circuit fires on NULL key; plus `key ? key : "(null)"` in the warning printf. Caller `task_cloud_sync_add_to_updated_manifest` already handles NULL key via string_list_append rejecting NULL strings. **OOM-NULL deref guard (1):** `tasks/task_content_disc.c:364` `task_push_cdrom_dump` derefs both `task = task_init()` (returns NULL on OOM per `task_queue.c:1117`) and `state = calloc(...)` four lines later without any NULL check, both leading to NULL writes. Added one combined `if (!task \|\| !state)` guard at function entry: free whichever succeeded, log, return. Pattern matches Bundle 11's `task_screenshot` OOM cleanup. Build: 4 buildable files compile clean (s3.c has a pre-existing fork-local breakage at lines 1880-1881 — `settings_t.arrays` is missing `access_key_id`/`secret_access_key`/`s3_url` — unrelated to my one-line edit; HAVE_S3 is opt-in default-off anyway). cppcheck cluster cleared on all 5 fixed sites; remaining `uninitvar: *list` at `netplay_frontend.c:2305` is a confirmed FP since `simulated_input[]`/`real_input[]` are members of a calloc'd `struct delta_frame` (allocated at line 7337) and cppcheck cannot trace calloc through struct-member access across function boundaries. Cluster too narrow (5 unrelated subsystems) for an AUDIT-POLICY entry. | 5 |
| 57 | `c4b1b42bf2` | cppcheck post-56 sweep on `gfx/` + `input/` + `command.c` (narrow scope, `--max-configs=1` after default-configs run timed out past 20 min on `materialui.c` per the audit-config `known_issues` note). Eleven warning/error sites across seven Linux-desktop files, batched as five unrelated sub-clusters. **invalidPrintfArgType_sint `%d` -> `%u` (11 sites, 4 files):** `gfx/display_servers/dispserv_kms.c:104,109` (×6) — `resolution_list_qsort_func` builds `"%04ux%04u (%u Hz)"` over `video_display_config_t::{width,height,refreshrate}`, all `unsigned` per `video_display_server.h:36-39`; `gfx/video_shader_parse.c:255,263,271` (×3) — `VID-USER-ROT` / `VID-FINAL-ROT` / `SCREEN-ORIENT` preset-wildcard expansions formatting `unsigned * 90` derived from `settings->uints.video_rotation`, `retroarch_get_rotation()` (returns `unsigned int` per `retroarch.h:196`), or `settings->uints.screen_orientation`; `gfx/video_crt_switch.c:218` — `super_width` is `unsigned int` per `crt_sr2_init` signature at line 164; `command.c:1841` — `del_idx` is `unsigned` (`command.c:1674`), cast to `(int)` rather than swap to `%u` because the bounded 5-byte buffer made `-Wformat-truncation=` fire on `%u` under GCC's tighter unsigned range analysis — `(int)` cast satisfies cppcheck's arg-type match while preserving the prior int-range bound (behaviour identical for the realistic savestate-slot range, `del_idx <= savestate_max_keep`). **invalidLifetime (1 site, 1 file):** `gfx/gfx_thumbnail.c:1177` — `coords.color = (const float*)thumbnail_color` reassigned over a prior `coords.color = (const float*)shadow_color` set at line 1163 inside the inner shadow-drawing block; `shadow_color[16]` was declared at the top of that inner block (was line 1129) and went out of scope at block-end three lines before the outer reassign. Strictly UB in C99 6.2.4 even without a read of the dangling pointer (cppcheck `invalidLifetime` is the same family as the prior gfx/audio shadow-callback warnings). Fix: hoisted the `shadow_color[16]` declaration to the outer scope alongside `thumbnail_color[16]` at the same brace-initializer style — array now stays in scope across the reassign. `gfx_display_set_alpha(shadow_color, shadow_alpha)` in the inner block still mutates only the alpha channels as before. **uninitvar (1 site, 1 file):** `gfx/drivers_context/xegl_ctx.c:299` — `temp.visualid = vid` read `EGLint vid` which is only initialized by `egl_get_native_visual_id(&xegl->egl, &vid)` under `#ifdef HAVE_EGL` (line 294-297). XEGL is always built with HAVE_EGL on Linux desktop but the structure leaves the read unsafe-by-default. Fix: `EGLint vid = 0` at declaration (split from the comma-decl with `num_visuals` to keep the assignment readable). **nullPointerRedundantCheck (1 site, 1 file):** `input/input_driver.c:4523` — `input_config_get_bind_string` derefs `bind->mbutton` unconditionally, but the four feeder branches at lines 4478/4482/4486/4490 all guard `bind &&`/`auto_bind &&` and the `#ifndef RARCH_CONSOLE` block at 4499 explicitly NULL-checks `bind`. Callers may legitimately pass `bind = NULL` with `auto_bind != NULL` and reach line 4523 with a NULL deref. Fix: `if (bind && bind->mbutton != NO_BTN)`. Same pattern as the upstream callers' guards. **False positives confirmed and not fixed:** `input/input_driver.c:2134` `arrayIndexOutOfBoundsCond` (cppcheck reports `idx<2` either redundant or `input_remap_ids[16][37]` accessed at index 92 — the `if (idx<2 && id<2)` IS doing real bounds work: max offset = RARCH_FIRST_CUSTOM_BIND(16) + (1*4) + (1*2) = 22, well under RARCH_CUSTOM_BIND_LIST_END(37)); `gfx/drivers_shader/shader_gl_cg.c:917` `arrayIndexOutOfBoundsCond` (Cg shaders HAVE_CG-gated, deprecated by NVIDIA, deferred). Build: 7 buildable files compile clean under `make -j4` with `-Wall -Wsign-compare`; the `command.c %u` -> `(int)` swap was specifically to keep -Wformat-truncation= silent. cppcheck cluster cleared on all 14 fixed sites post-fix. Cluster too narrow (5 unrelated rule families across 7 files in 4 subsystems) for an AUDIT-POLICY entry. | 11 |
| 58 | `6a2b703b28` | cppcheck post-57 sweep on `audio/` + `cheevos/` + top-level files (`playlist.c`, `core_info.c`) + `gfx/common/wayland_common.c` + Emscripten audio driver. Three actionable warning sites across three files plus five FPs documented in `.cppcheck-suppress.txt`. **nullPointerRedundantCheck — deref-before-check (2 sites, 2 files):** `playlist.c:1315` — `playlist_push` assigned `const char *core_name = entry->core_name;` at declaration, before the `if (!playlist \|\| !entry) goto error;` guard four lines below at 1318. Fix: defer the assignment past the guard (`core_name = NULL;` at decl, then `core_name = entry->core_name;` after the check). `audio/drivers/wasapi.c:1471,1476` — `wasapi_free` cast `(wasapi_t*)wh` then read `w->write_event` before the `if (w)` guard at line 1473, and again at the unguarded `if (w->client)` at 1476. Fix: hoist the NULL check to an early-return — `if (!w) return;` then capture `write_event` once `w` is known valid (the `WaitForSingleObject(write_event, ...)` after `free(w)` at line 1485 still works because write_event is captured before the free). Windows-only path (`HAVE_MMDEVAPI`) but the deref-before-check is genuine. **uselessAssignmentPtrArg (1 site, 1 file):** `core_info.c:2802` — `core_info_free_core_updater_info` assigns `info = NULL;` immediately after `free(info)`, where `info` is the function parameter. The caller's pointer is unchanged either way (C passes by value); the line is dead. Fix: drop the line. **FP suppressions documented in `.cppcheck-suppress.txt` (S13/S14/S15):** `cheevos/cheevos_rvz.c:1753` — `SHA1Digest(data, len, digest[20])`'s third arg is an output buffer per the signature in `libretro-common/include/lrc_hash.h`; cppcheck lacks an annotation for output-only params and reads it as uninitialised at the call site. RVZ encryption fills a per-block hash array block-by-block; each cell is written before any reader runs. `gfx/common/wayland_common.c:292,1066` — `wl_list_for_each(pos, head, link)` is a for-loop macro that assigns `pos` from the list head before the first iteration; cppcheck 2.20 doesn't trace through the macro and reports `od->output` as uninitvar inside the loop body. Both Wayland output-enumeration sites pattern-match the same FP. `audio/drivers/audioworklet.c:182,184` — Emscripten's `EM_ASM_INT({...}, ...)` embeds JavaScript inside a C macro; the `ac.state == "running"` comparison is a JS string literal that cppcheck parses as a C `char *` literal comparison and flags `literalWithCharPtrCompare`. **Out-of-scope FPs not pursued:** `audio/librsound.c:765` `#error` directive for platforms without timer (compile-time gate, not a code issue); `gfx/include/dxsdk/{d3dcommon,dxgi1_6}.h` `#error` requiring updated `<rpcndr.h>` (vendored DirectX SDK headers, MinGW-only); `ui/drivers/ui_qt.h:724` `QT_VERSION_CHECK` macro parse error (cppcheck preprocessor limitation); `libretro-common/lists/vector_list.c:56,57` (vendored, scope.txt excludes `libretro-common/`); `record/drivers/record_ffmpeg.c:317` `AV_VERSION_INT` macro parse error (FFmpeg headers); `frontend/drivers/platform_emscripten.c:1058` (Emscripten port, scope.txt excludes); `frontend/drivers/platform_orbis.c:159` (PS4 Orbis port, `TARGET=retroarch_orbis` only). Build: 3 buildable files compile clean under `make -j4` (wasapi.c is Windows-only). cppcheck cluster cleared on all 3 fixed sites post-fix; 5 FP classes now permanently suppressed at-line. Cluster too narrow (3 unrelated rule families across 3 files in 3 subsystems, with 5 documented FP classes) for an AUDIT-POLICY entry. | 3 |
| 59 | `f03558b22c` | cppcheck post-58 sweep on `network/` + `tasks/` (the two remaining never-Bundle-swept subdirs after 57's `gfx/`+`input/`+`command.c` and 58's `audio/`+`cheevos/`+top-level). Initial scan surfaced 61 raw findings; prior bundles (52 atomic-write, 56 OOM-NULL+dead-clause, plus the standalone 794a7a04bf cloud-sync OOM-NULL-check and b510d9d654 cloud-sync atomic-write commits — both pre-bundled but not folded into a numbered Bundle row) had already closed 47 of those, leaving 13 actionable sites across 10 files plus 2 FP classes. Re-running cppcheck on the fixes-branch state confirmed the post-prior-bundle delta. **uselessAssignmentPtrArg (9 sites, 9 files — same `param = NULL;` after `free(param)` shape as Bundle 58's `core_info.c:2802`):** `task_autodetect.c:93` `autoconfig_handle`, `task_core_backup.c:144` `backup_handle`, `task_core_updater.c:268/682/1180/1607/1941` `list_handle`/`download_handle`/`update_installed_handle`/`pfd_install_handle`/`pfd_switch_cores_handle` (5 sites in the same file, each in its own `free_X_handle` helper), `task_database.c:1762` `manual_scan`, `task_menu_explore.c:66` `menu_explore`, `task_pl_thumbnail_download.c:405` `pl_thumb`, `task_playlist_manager.c:89` `pl_manager`. Every site is the last statement of a `free_X(X *param)` helper whose sole caller is the task-state free-callback — the assignment touches a function-local copy of the pointer that goes out of scope at the closing brace. Fix: dropped the dead line in each. **Dead-clause / redundant-condition cleanups (3 sites, 3 files):** `tasks/task_content.c:573` `if (archive_delim && *archive_delim)` — `archive_delim` was already proven non-NULL at the surrounding `if ((archive_delim = path_get_archive_delim(path)))` at line 555, and `archive_delim++` at line 572 cannot null a non-NULL pointer. Dropped the redundant first conjunct — left `if (*archive_delim)`. `tasks/task_pl_thumbnail_download.c:830` — `if (pl_thumb)` guard inside the `case PL_THUMB_ITERATE_TYPE` arm, immediately after the same arm already dereferenced pl_thumb at line 825 in `task_set_progress(task, ((pl_thumb->type_idx - 1) * 100) / 3);`. pl_thumb is proven non-NULL at function entry (line 757-758: `if (!(pl_thumb = ...)) goto task_finished;`). Stripped the dead guard and the now-stale `/* fold into the guarded block */` comment it was trying to justify. `tasks/task_translation.c:548` `scaler->in_stride = -1 * width * 3;` where `width` is `unsigned` and `in_stride` is `int`. Without the cast `-1 * width` is unsigned-promoted to UINT_MAX and the negative-stride encoding (used to flip the image vertically in the scaler) relies on implementation-defined unsigned-to-signed truncation. Cast width to (int) so the multiplication happens in signed space — `-1 * (int)width * 3`. **FP suppressions documented in `.cppcheck-suppress.txt` (S16, S17):** `network/net_logger.c:33,37` — `#error "An IP address for the PC logging server was not set in the Makefile"` and the parallel UDP port `#error`. The file requires `PC_DEVELOPMENT_IP_ADDRESS` / `PC_DEVELOPMENT_UDP_PORT` to be defined in CFLAGS at build time. Without them the netlogger driver cannot dial the developer's logging host, so the `#error` is a deliberate hard-fail to prevent a silent no-op build. The .c file is only compiled when qb's `--enable-netlogger` picks it up, so the `#error` is a precondition gate, not a defect. `network/netplay/netplay_frontend.c:2305` — `netplay_input_state_for()` takes `netplay_input_state_t *list` where `netplay_input_state_t` is itself a pointer type, so `*list` is a pointer the function walks as a linked-list head. Every call site passes `&delta->resolved_input[i]` or similar — the head field on a delta struct that was zero-initialised at allocation, so `*list` is always defined (NULL or a node). cppcheck doesn't infer the caller-side initialisation. **Out-of-scope/already-fixed FPs not in delta:** every `nullPointerOutOfMemory` finding from the initial network/cloud_sync/{google_drive,webdav}.c scan (29 + 15 sites) was already addressed by `794a7a04bf` (pre-Bundle 51); the s3.c:376 `nullPointerRedundantCheck` was already addressed by `78729e2ca6` (Bundle 56); netplay_frontend.c %d/%u and key/buf_data redundant-checks were already addressed by Bundle 57; task_autodetect.c %u, task_cloudsync.c NULL key, task_content_disc.c OOM were already addressed by Bundle 56. Build: 9 buildable files compile clean under `make -j4` (only pre-existing `-Wstringop-overread` warnings in `slang_cache.cpp` and `video_shader_parse.c`, unrelated to this bundle). cppcheck cluster cleared on all 11 fixed files post-fix (0 error/warning over the 11-file rerun). Cluster too narrow (2 unrelated rule families across 10 files in 2 subsystems, with 2 documented FP classes) for an AUDIT-POLICY entry. | 13 |
| 60 | `3545d70cdd` | cppcheck post-59 sweep on the next batch of never-Bundle-swept Linux-buildable surface — `runahead.c`, `libretro-db/`, `frontend/`, `record/`, `midi/`, `camera/`, `location/`, `bluetooth/`, and `disk_index_file.c` + `msg_hash.c`. Initial scan surfaced 28 warning-or-higher findings; 17 sorted as out-of-scope (`platform_orbis.c:159` PS4-port-only, `libretro-common/lists/vector_list.c` vendored, `libretro-db/c_converter.c` + `libretro-db/lua/lua_common.c` build-time tools not in default OBJ — 13 OOM-NULL hits between them) plus 2 confirmed FP classes (S18 emscripten EM_ASM_INT JS optional-chaining + S19 FFmpeg AV_VERSION_INT macro inside `#if`). Leaves **8 actionable sites across 3 files** plus 2 documented FP classes. **nullPointerOutOfMemory (5 sites, 1 file):** `runahead.c:829` — `mylist_create` didn't NULL-check `malloc(sizeof(my_list))` before writing five fields on the next five lines (cppcheck cited 831-835 each independently). Fixed mylist_create with a single NULL-check + early-return; `*list_p` is already cleared so callers see NULL. Two callers had to be hardened because the consumer-side derefs don't tolerate a NULL list: `runahead_input_state_set_last:931` now rechecks `input_state_list` after the create (the loop at 937 would NULL-deref `->size`); `runahead_create:1216` adds `\|\| !runloop_st->runahead_save_state_list` to the existing size-zero bail (the unguarded `runahead_load_state` at line ~1244 derefs `data[0]` without checking the list). **varFuncNullUB (2 sites, 1 file):** `libretro-db/libretrodb.c:221, 251` — bare `NULL` terminator passed to the variadic `rmsgpack_dom_read_into(...)` is UB on platforms where `NULL` is an integer constant (`sizeof(int) != sizeof(void*)`). The reader at `rmsgpack_dom.c:515` does `va_arg(ap, const char *)`, so the terminator's intended type is `(const char *)`; both call sites now use `(const char *)NULL`. **allocaCalled (1 site, 1 file):** `libretro-db/rmsgpack_dom.c:485` — cppcheck flags alloca() as obsolete and recommends a VLA, which CLAUDE.md explicitly forbids (no-VLA C89 rule). Replaced with a fixed-size C89 array `struct rmsgpack_dom_value *stack_buf[MAX_DEPTH]` — same stack lifetime as the prior alloca, fully C89-portable, and `rmsgpack_dom_reader_state` never marks this path `growable` so realloc against the array address never runs. **FP suppressions documented in `.cppcheck-suppress.txt` (S18, S19):** `frontend/drivers/platform_emscripten.c:1058` — `Atomics?.waitAsync?.toString().includes("[native code]")` JavaScript inside `EM_ASM_INT({...}, ...)`; cppcheck parses the JS body as C and reports the optional-chaining `?.` as a syntax error. Sibling of S15 (audioworklet.c). `HAVE_EMSCRIPTEN`-only, out of Linux desktop build. `record/drivers/record_ffmpeg.c:317` — `#if HAVE_CH_LAYOUT` where `HAVE_CH_LAYOUT` is defined via `AV_VERSION_INT(...)` at line 85; cppcheck has no FFmpeg headers so `AV_VERSION_INT` is unresolvable as a function-like macro. File compiles cleanly under gcc/clang with the real ffmpeg headers installed. **Out-of-scope FPs not pursued:** `platform_orbis.c:159` (`TARGET=retroarch_orbis` only); `libretro-common/lists/vector_list.c:56,57` (vendored, scope.txt excludes `libretro-common/`); `libretro-db/c_converter.c:115-120/416-434` and `libretro-db/lua/lua_common.c:40/58/84` — build-time tools (`c_converter` is the playlist-DB-to-C-array generator; `lua_*` are the optional Lua bindings tool), not in default Linux OBJ per `Makefile.common:563-567`. Build: 3 buildable files compile clean under `make -j4`, full retroarch link OK. cppcheck postfix re-run on the three changed files: all 8 prior actionable findings cleared (only style/information remaining). Cluster too narrow (3 unrelated rule families across 3 files in 2 subsystems, with 2 documented FP classes) for an AUDIT-POLICY entry. | 8 |
| 61 | `bd9fc145d8` | clang-tidy Bundle 61 — clang-analyzer null-deref + dead-defensive sweep. The "Pending audit re-runs" item 161 unblocked once `bear` was installed locally + `compile_commands.json` regenerated; ran clang-tidy `clang-analyzer-{core.NullDereference, core.uninitialized.*, core.DivideZero, security.ArrayBound, unix.Malloc, unix.cstring.*}` against the fixes-branch source. 11 raw findings across 6 files. **Real bugs (8 sites, 6 files):** `runahead.c::mylist_create` inner-calloc NULL-check + rollback — Bundle 60 hardened the outer malloc; the inner `calloc(initial_capacity, sizeof(void*))` can still fail independently and would leave `list->data = NULL` with `list->capacity = initial_capacity > 0`, an inconsistent state that NULL-derefs in subsequent `mylist_resize` (lines 759, 781) and free-of-already-freed at the post-realloc walk (line 811). On inner OOM, free the outer struct and clear `*list_p` so callers' Bundle-60 post-create rechecks tolerate it. `runahead.c::mylist_resize` defensive `if (list->capacity < 0) return;` at function entry to close a theoretical signed-overflow path through `list->capacity * 2` that traces via mylist_destroy → mylist_resize(0) → realloc(data, 0). Practical bounds (MAX_RUNAHEAD_FRAMES=12 * MAX_USERS) keep capacity well under INT_MAX, so the guard exists to close the analyzer's path-sensitive trace, not patch a reachable bug. `gfx/video_driver.h::VIDEO_HAS_FOCUS` macro NULL-safe on `(video_st)->current_video` — real bug at `runloop.c:5735` where the immediately-preceding ternary (5732-5734) guards `video_st->current_video` while the macro derefs `current_video->focus` unconditionally on the next line; same macro called at `video_driver.c:3175` without a surrounding guard. Default "focused" matches the prior behaviour when the driver omits a focus probe. `menu/menu_driver.h::MENU_LIST_GET_STACK_SIZE` macro NULL-safe sibling of `MENU_LIST_GET_SELECTION` (audit S2 contract) — returns 0 when list or menu_stack[idx] is NULL, matching callers' `<= 1` / `> 1` "already at root" semantics. Closes menu_driver.c:1325 + an in-bounds call at :4305. `menu/menu_setting.c::setting_get_string_representation_password (:3273)` — `*setting->value.target.string = '\0'` ran after the `if (setting->value.target.string && ...)` guard at :3268; gate the fallback write on the same predicate. `menu/menu_driver.c::menu_st_iterate_info (:7339)` — S2 follow-up. `cbs = selection_buf ? ... : NULL` makes cbs NULL whenever selection_buf is NULL, but the `else (!cbs \|\| ...)` branch then deref'd `selection_buf->list[selection].type`. Bundle 55 missed this shape because the grep keyed on inline `MENU_LIST_GET_SELECTION(...)->size` and on `menu_stack` — this is a `selection_buf->list[i].type` shape derived via the cbs ternary chain. Gate the else on `selection_buf`. `menu/menu_driver.c::retroarch_menu_running_finished (:6642)` — `!settings->bools.menu_pause_libretro` deref'd unconditionally after the siblings at :6616 and :6626 already gated the same field defensively. settings (from config_get_ptr) genuinely can be NULL early in lifecycle (config_st starts at NULL until config_load_state runs). Gate. `menu/menu_setting.c::general_write_handler (:8504)` — added `if (!settings) return` after the existing `if (!setting) return` (function dispatches user-driven setting changes; settings is non-NULL by reachability in practice, but the analyzer flagged the core_info_cache_enable write at ~:9300 as NULL-derefable). `menu/menu_setting.c` populate helpers — three functions (`setting_append_list_input_{player,libretro_device,remap_port}_options`) got function-entry `if (!list \|\| !*list \|\| !list_info) return false;` defensive guards. `SETTINGS_LIST_APPEND` short-circuits on `!*list` but the per-user `(*list)[index-1].xxx` write block then derefs `*list` unconditionally — NULL-deref if `*list` was NULL on entry. The caller (`menu_setting_initialize`) populates `*list` before invoking these, so the guards are defensive but they close the analyzer's path at three sites the practical control flow never hits. **Dead-defensive (2 sites, Bundle-54 class):** `command.c::command_event_reinit (:2529)` — drop dead `video_st &&` from the snapshot-conjunction; `video_state_get_ptr()` returns `&video_driver_st` (static struct address, never NULL). Closes flagged reads at :2584/:2589. `retroarch.c::driver_init_internal (:1590)` — drop dead `if (menu_st)` guard around `MENU_ST_FLAG_DATA_OWN`; `menu_state_get_ptr()` returns `&menu_driver_state` (static struct). Closes flagged read at :1736. **FP suppressions (NOLINTNEXTLINE inline; sibling .cppcheck-suppress.txt entries named in the comment):** `retroarch.c:1177` (find_driver_nonempty) + `:2299` (STRING_LIST_LOCATION_DRIVERS) — NULL-terminated `location_drivers[]` table walks; `security.ArrayBound` doesn't model the NULL sentinel. Same FP class as audit S4 / S11 driver-table FPs in `.cppcheck-suppress.txt` (different tool, hence NOLINT inline rather than a suppress file). Other 8 driver tables in `find_driver_nonempty` follow the same pattern but only the 2-element location_drivers (Linux default: location_null + NULL) tripped the checker. `menu/menu_setting.c:5799` `[(current_idx + types - 1) % types]` divide — collapsed the multi-line statement onto one line so `NOLINTNEXTLINE(clang-analyzer-core.DivideZero)` applies to the `%` token. Bundle 43 verified `types` (libretro_device_get_size's return) is always >= 2; analyzer can't trace into the helper. **Carry-overs / out-of-scope:** the four `(*list)[list_info->index - 1].xxx` patterns in `menu_setting.c` populate helpers are the recurring class — closed for the three flagged populate functions, but ~100+ similar sites exist file-wide and would need either a macro-infrastructure refactor (SETTINGS_LIST_APPEND fail-flag through to the writer block) or per-function defensive-guard sweep. Not pursued in Bundle 61. Build: 7 changed files compile clean; full `make -j4 retroarch` links ok with the binary running. Re-ran clang-tidy on the six files post-fix: 0 clang-analyzer-{core.NullDereference, core.DivideZero, security.ArrayBound, unix.Malloc} findings remaining. Cluster spans 4 unrelated subsystems (top-level state, video macro, menu driver, menu settings) with two structural macro fixes — too narrow for an AUDIT-POLICY entry per the 3+ unrelated-files threshold. | 8 |
| 62 | `9ed75a3d51` | cppcheck post-Bundle-55 sweep on `menu/drivers/materialui.c` — closing the long-pending audit re-run "let materialui.c finish (expect +10-15 items in the S2 pattern)". Re-ran cppcheck with `--max-configs=1 --check-level=exhaustive` so the 12 231-LoC file completes in ~10s instead of timing out at default branch-budget (the audit-config `known_issues` note documents the workaround). The predicted +10-15 S2-pattern (nullPointer*) findings turned out to be ALREADY-FIXED by Bundles 54 + 55 — the only `nullPointer*` raw findings on the audit-branch snapshot at lines 5916/9659/10037/12045 were stale cite-points whose underlying derefs are already guarded on the fixes branch. Only 3 actionable sites on the fixes-branch snapshot, all unrelated to S2. **knownConditionTrueFalse — dead clause (2):** `materialui.c:2778` `if (msg && *msg)` inside `materialui_get_message`, immediately after the early-return at line 2773 already gates `!mui \|\| !msg \|\| !*msg`. The preceding unconditional `mui->msgbox[0] = '\0'` zeroisation was also dead since the strlcpy below runs unconditionally and writes the NUL terminator itself; collapsed both into a single strlcpy call. `materialui.c:10409` `if (new_selection != selection)` after the IS_PLAYLISTS_TAB random-selection while-loop at line 10403 — the loop's exit condition is `new_selection != selection && entry_new.type == PLAYLIST_COLLECTION` so the guard is guaranteed true at the deref. Stripped the dead `if` block plus its `#ifdef HAVE_AUDIOMIXER` sibling at line 10419. Added a one-line invariant comment naming the while-loop as the bound owner. The sibling branch at 10429 (menu_playlist_random_selection) left intact — that path *can* return the same selection so the guard is load-bearing there. **invalidPrintfArgType_sint (1):** `materialui.c:12047` `%d` formatting `unsigned user_value` inside the per-user `input_binds_list` label builder. Same fix shape as Bundle 56 (task_autodetect.c:243) and Bundle 57 (dispserv_kms/video_shader_parse/video_crt_switch/command.c) `%d` → `%u`. Value range 1..MAX_USERS (16) so no wire-format change in practice. **Verified FP / won't-fix:** `materialui.c:5443` (knownConditionTrueFalse — `0 && mui->flags & MUI_FLAG_USE_SMOOTH_TICKER`) is an author-marked commented-out branch introduced by upstream commit `73abaddd9c3` "GLUI: Add save state thumbnails (#17592)". The `0 &&` prefix is the standard "keep-the-code-disabled-for-now" idiom; stripping it would either delete code the upstream author wants to keep or re-enable a branch whose original disable rationale we don't know. Will surface in an upstream cleanup PR if pursued. **Pre-existing tidy noise NOT fixed in this bundle but roadmapped separately under "📋 cppcheck materialui.c style noise" + "📋 clang-tidy materialui.c integer-division" + "📋 clangd unused-includes audit" (see below):** 31× constVariablePointer, 13× shadowVariable, 13× constParameterCallback, 9× constParameterPointer, 3× variableScope (`label_x` :5102, `sys_bar_clock_width` :6496, `color_white` :8158), 1× unreadVariable (`sys_bar_clock_width` :6496 — its init-to-0 is dead since both readers sit inside the same if-guarded block); 5× `bugprone-integer-division` (materialui.c:5924/5943/7339/7340/7351 — `(int_a - int_b) / 2` feeding a float layout context; ≤1 px centring drift, not a crash); 1× `readability-misleading-indentation` (materialui.c:12086 — the `break;` after an unbraced `else stmt;` chain; likely FP since the codebase's CODING-GUIDELINES explicitly mandates no-brace single-statement blocks); 4× clangd `unused-includes` (config.h, frontend_driver.h, core_info.h, input_osk.h). Build: materialui.o compiles clean, full `make -j4 retroarch` links ok. cppcheck cluster cleared on materialui.c post-fix (0 warning/error remaining; only style noise + the one author-disabled branch + 1 unmatchedSuppression info + 1 checkersReport info). Cluster too narrow (1 file, 3 rule families) for an AUDIT-POLICY entry per the 3+ unrelated-files threshold. | 3 |
| 63 | `ff483a6362` | BUILD wire-up — closes the long-pending "📋 BUILD — `network/cloud_sync/s3.c` is half-landed" item (line 256) that had been outstanding since `218200040c`.  Five prior fork-side bundles (17 SigV4 contract, 26 Content-Length, 32 upload cap, 52 atomic write, 56 dead-clause) had touched `s3.c` without any build path defining `HAVE_S3` — none of those fixes had been compile-tested.  **qb wire-up:** `qb/config.params.sh` adds `HAVE_S3=no  # S3 cloud sync backend (experimental, requires networking)` between `HAVE_BUILTINSMBCLIENT` and `HAVE_COCOA`; defaults off, opt in with `./configure --enable-s3`.  `qb/config.libs.sh` adds `check_enabled NETWORKING S3 's3' 'Networking is' false` after the existing `NETPLAYDISCOVERY` line — gates on `HAVE_NETWORKING` and dies if the user passes `--enable-s3` with `--disable-networking`.  **Makefile gate:** inside the existing `HAVE_CLOUDSYNC` block at `Makefile.common:2390`, between the `HAVE_SSL` google_drive block and the SMB block: `ifeq ($(HAVE_S3), 1) DEFINES += -DHAVE_S3; OBJ += network/cloud_sync/s3.o endif`.  `griffin/griffin.c:1734-1736` already had the unity-build include guarded on `HAVE_S3`, so the console-target unity build is covered as a side-effect of the new `#define`.  **Compile-fix surfaced by the first real Linux build:** `s3.c:829` `char credential[256]` was undersized for `snprintf("%s/%s/%s/%s/aws4_request", access_key_id (≤127), date (8), region (NAME_MAX_LENGTH-1 = 255 on desktop), S3_SERVICE ("s3"))` whose worst-case is 409 bytes — `-Wformat-truncation=` flagged "may be truncated writing up to 255 bytes into a region of size between 112 and 254".  Bumped to `credential[512]` with a comment naming the four field widths.  Bug was latent for the full lifetime of s3.c (since `c7bf80fb72 S3 Implementation`); surfaced now because `HAVE_S3` was finally defined.  **Verification:** `./configure --enable-s3` -> `config.mk: HAVE_S3 = 1`, `config.h: #define HAVE_S3 1`.  `make obj-unix/release/network/cloud_sync/s3.o` -> CC clean (no warnings post-bump).  `make -j4 retroarch` -> LD clean, 20.8 MiB binary.  `nm retroarch \| grep s3` shows `cloud_sync_s3`, `s3_sync_begin`, `s3_read`, `s3_parse_url`, `action_bind_sublabel_cloud_sync_s3_url` all linked.  `./retroarch --version` prints normally.  `./configure` (no flag) -> `HAVE_S3 = 0`, `/* #undef HAVE_S3 */` — default path untouched (s3.o not built, no `-DHAVE_S3`).  **Out of scope, follow-ups newly enabled:** the option (a) "SigV4 round-trip smoke test against a localhost minio container" is not done — none of the prior fork-side bundles can be runtime-verified without it.  The four Bundle-62 Tier-3 tidy items (style noise / integer-division / misleading-indent / unused-includes) are unaffected; the new `clangd unused-includes` hit on `s3.c:23` (`retroarch.h` not directly used) folds into the existing Tier-3 unused-includes sweep entry at line 260.  Cluster too narrow (1 file + build system) for an AUDIT-POLICY entry. | 1 build + 1 compile-fix |
| 64 | `2137199165` | clang-tidy `bugprone-integer-division` tree-wide sweep — closes the long-pending "📋 TIDY — clang-tidy `bugprone-integer-division` in `menu/drivers/materialui.c` (5 sites)" roadmap item by widening to the full menu+gfx layout subtree as the entry recommended. Total scope: 51 sites across 8 files. **Sites:** `materialui.c` (5: 5924 thumbnail vertical, 5943 portrait thumbnail horizontal, 7339+7340 fullscreen missing-icon, 7351 no-thumbnail caption); `ozone.c` (26: sidebar entry/icon centring 3630/3631/3687/3779/3780/3832, fullscreen-thumbnail no-icon/no-caption 5510/5511/5528/5529, scroll-anchor middle 5601/5607, "no entries" overlay 6085×2/6086, entry-row icon+label centring 6280/6281/6393, message-box slice-margin 7423/7426/7460, header logo 10817/10818, header time+title vertical 10850/10913/10981); `xmb.c` (10: msg-box x-centring 1196, title-margin font math 6340, fullscreen-thumbnail 7705/7706/7724/7725, left thumb-pair 8780, power/clock margin 9047/9107, timedate 9143); `gfx_widgets.c` (2: msg-queue fade 610, msg-queue icon size 1478); `gfx_display.c` (4: osk virtual-keyboard grid 1041×2/1042/1043); `gfx/widgets/gfx_widget_leaderboard_display.c` (1: progress text 380); `gfx/widgets/gfx_widget_screenshot.c` (2: flash duration 94/131); `gfx/widgets/gfx_widget_volume.c` (1: muted caption 224). **Fix shape:** `/ 2` → `/ 2.0f` (also `/ 4`, `/ 6`, `/ 8`, `/ 12`). Integer-literal divisor → float literal so the division happens in float space. Behaviour-preserving in any int-returning context (float result rounds back to the same int for positive operands < 2^24, every pixel-coord value on real hardware), corrects the ½-px drift wherever the result feeds a float coord. **Verification:** `clang-tidy --checks='-*,bugprone-integer-division'` on the 8 files: 0 warnings (was 51 pre-Bundle). `make -j4 retroarch` -> CC clean across all 8 .o files, LD clean. `./retroarch --version` -> normal output (1.22.2). Cluster too narrow for AUDIT-POLICY (8 files, 1 rule). The roadmap line-258 style noise + line-261 unused-includes + line-260 readability FP cluster remain open under separate tidy entries. | 51 |
| 65 | `de24958242` | cppcheck post-Bundle-62 sweep on `menu/drivers/{ozone,xmb,rgui}.c` — the three Linux-buildable menu drivers Bundle 62 deferred when it closed `materialui.c`. Initial scan surfaced 222 raw findings; the four pure-style classes (constVariablePointer, constParameterPointer/Callback, shadowVariable, variableScope) account for 160 of those and are tracked separately under the ROADMAP TIDY entries — this bundle targets only the real-bug + dead-code class, same shape as Bundles 54/55/57. **Real bugs (3 sites):** `xmb.c::xmb_draw_icon` (invalidLifetime + redundantAssignment) — same fix shape as Bundle 57's gfx_thumbnail.c:1177 hoist; `shadow_color[16]` was declared inside the `if (shadows_enable)` block, the assign `coords.color = shadow_color` escaped that scope, and the outer reassign `coords.color = (const float*)color` was preceded by a brief gap during which coords.color pointed into already-out-of-scope memory. Hoisted `shadow_color[16]` to function scope (4th local alongside `draw`/`coords`/`mymat_tmp`). Inline `cppcheck-suppress redundantAssignment` added at the outer reassign since cppcheck cannot trace `draw.coords->color` reads back to `coords.color`. `xmb.c::xmb_draw_bg` (redundantAssignment) — `draw.color = &coord_black[0]` init was dead because both branches of the wallpaper / gradient split unconditionally reassign `draw.color` before any read. `ozone.c::ozone_messagebox` fade-out branch (oppositeInnerCondition) — the outer condition pinned `!(ozone->flags & OZONE_FLAG_MSGBOX_STATE)`, so the inline `if (ozone->flags & OZONE_FLAG_MSGBOX_STATE) ... else ...` that bracketed the `&= ~OZONE_FLAG_MSGBOX_STATE_OLD` clear had a dead if-side and an else-side that did exactly the same work; collapsed to the unconditional clear. **Dead-write / dead-control cleanup (5 sites):** `xmb.c:2584` `break;` after `goto end;` in the same case body (duplicateBreak — unreachable). `ozone.c:5903` `y += node->height;` inside else-if-then-break "all remaining entries below boundary"; `y` is unconditionally reassigned at the next outer block before any further read (redundantAssignment). `ozone.c:3745` same shape inside the tab-below-visible-area break block; `y` is not read after the for loop closes (unreadVariable). `ozone.c:6428` `int left_thumbnail_y_position = 0;` default-init was dead because both branches of the inner `if (show_right_thumbnail)` inside the `if (show_left_thumbnail)` block unconditionally assign it before the first read (unreadVariable). The sibling `right_thumbnail_y_position = 0` init at the line above stays — it is load-bearing for the `!show_right_thumbnail` path that copies it. `rgui.c:2138` `bool on_screen = false;` default-init was dead because rgui_draw_particle assigns on_screen at the top of every loop body before the `if (!on_screen)` check (unreadVariable). **Shadow rename (1 site):** `xmb.c::xmb_pointer_up` (shadowArgument) — inner `entry` declared inside the tab-switch sub-handler shadowed the outer function-parameter `entry` (used by 6 sibling case bodies). Renamed inner to `tab_entry` so the dual purpose is explicit. **Deferred:** 3 autoVariables in `rgui.c:4877/4879/4885` (RGUI ticker pattern; need to verify gfx_animation_ticker* fields aren't cached past the synchronous call before fixing); 3 duplicateExpressionTernary in `xmb.c:5098/5099/8981` (upstream author-marked intent placeholders `? 37 : 37` / `? 1.25f : 1.25f`, same call as Bundle 62's `0 && X`); 5 duplicateCondition (sequential if-blocks separated by per-action comments); 1 unusedStructMember (`ozone_theme::text[16]` — 16-theme initialiser-position cascade is high-risk); 21 knownConditionTrueFalse (case-by-case judgement work, ~50/50 real-vs-FP per Bundle 62 ratio); 160 pure-style findings (the "📋 TIDY — materialui.c style noise" Bundle 62 entry expanded tree-wide). **Verification:** `make -j4 retroarch` compiles the 3 changed .o files clean, full link OK (20.6 MiB binary), `./retroarch --version` boots normally. cppcheck postfix re-run on the 3 files: every Bundle 65 target finding cleared (0 invalidLifetime, 0 oppositeInnerCondition, 0 duplicateBreak, 0 unreadVariable, 0 shadowArgument; the 1 remaining redundantAssignment is the inline-suppressed FP at xmb.c:1053). Cluster too narrow (2 rule families across 3 files in 1 subsystem) for an AUDIT-POLICY entry per the 3+ unrelated-files threshold. | 9 |
| 66 | `c8996e2b58` | cppcheck FP-suppression follow-up to Bundle 65 — closes the 6 deferred sites Bundle 65 documented but couldn't action without verifying the underlying control flow.  **rgui.c autoVariables (3 sites, post-Bundle-66 lines 4870/4876/4884; cppcheck-reported lines pre-edit 4866/4868/4874):** all in `rgui_render_osk`'s input-label if-else.  Caller `rgui_render` declares `ticker` + `ticker_smooth` as function locals and passes them by address; inside `rgui_render_osk` we set `ticker_smooth->dst_str = input_label_buf` (local), `ticker_smooth->x_offset = &ticker_x_offset` (local), and (else branch) `ticker->s = input_label_buf`.  The very next statement in each branch is the synchronous `gfx_animation_ticker_smooth(ticker_smooth)` / `gfx_animation_ticker(ticker)` call, which consumes the fields and returns; neither callee (`gfx/gfx_animation.c:1073` and `:1312`) stores the struct pointer or memcpy's the struct anywhere persistent — they only `utf8cpy(ticker->s, ...)` within the same synchronous call and set `p_anim->flags \|= GFX_ANIM_FLAG_TICKER_IS_ACTIVE`.  After rgui_render_osk returns, `input_label_buf` / `ticker_x_offset` go out of scope, but no one reads ticker(_smooth)->* again until the caller overwrites them at the next callsite (rgui.c has 8+ callsites that all assign fresh locals before calling).  Textbook cppcheck FP — the auto-variable addresses are valid for the entire window they're read from.  **xmb.c duplicateExpressionTernary (3 sites, post-Bundle-66 lines 5100/5104/8988; cppcheck-reported lines pre-edit 5096/5097/8979):** all author-marked intent placeholders.  `((xmb->use_ps3_layout) ? 37 : 37) * xmb->scale_mod[0]` and the sibling `? 58 : 58` keep the ps3_layout / non-ps3_layout split visible so the two arms can diverge later without restructuring; `xmb->icon_size * (icon_thumbnails ? 1.25f : 1.25f)` inside the height_offset computation preserves the icon_thumbnails-vs-no-icon-thumbnails split for future divergence.  Same intent-placeholder shape as the `0 && X` placeholder Bundle 62 documented at materialui.c:5443.  **Suppression format follows the Bundle 65 precedent** (`/* cppcheck-suppress <id> ; <explanation> */` on its own line above the target), with one mid-statement wrinkle for the 8988 site: the cppcheck inline-suppress comment must sit on the line immediately above the warning's reported line — and the height_offset assignment is a 2-line continuation, so the suppression comment had to be inserted between the two continuation lines (anchored to the ternary's actual line, not the assignment's start line).  **Verification:** cppcheck postfix (`--enable=style --inline-suppr` on xmb.c + rgui.c) — 0 autoVariables, 0 duplicateExpressionTernary (down from 3 + 3); other style findings in the two files unchanged (143 remaining, all in the per-file tidy backlog tracked under the existing TIDY entries at lines 260/262/263).  `make -j4 obj-unix/release/menu/drivers/{rgui,xmb}.o` clean.  `make -j4 retroarch` -> LD clean, 20.8 MiB binary.  `./retroarch --version` boots normally.  Cluster too narrow for AUDIT-POLICY (2 rule families across 2 files in 1 subsystem, FP suppressions only). | 6 |
| 67 | `b68aa9b59b` | cppcheck/clang-tidy port-forward — closes 5 cppcheck findings (1 error + 4 warnings) + 10 clang-tidy `bugprone-integer-division` warnings still flagged on `menu/drivers/xmb.c` against the `local/audit-2026-04` branch state.  Same shape as Bundle 64+65 — this is the port-forward sibling that brings the audit branch's xmb.c into the same cppcheck/clang-tidy state the fixes branch already has from Bundles 64 (`2137199165`) + 65 (`de24958242`).  Audit/fixes branch drift surfaced: Bundles 60/61/62/64/65 fix commits live ONLY on `local/fixes-2026-04`, while the doc fold-in commits referencing them live on `local/audit-2026-04` — the cppcheck cache `.audit_cache/cppcheck-b66-postfix2.xml` was generated on the audit branch and showed the 5 sites as still flagged because the audit branch is missing the underlying Bundle 65 code.  Bundle 67 applies the xmb.c-only portion to close the audit-branch findings.  **cppcheck closes (5 sites):** xmb.c:1046 `invalidLifetime` (hoist `shadow_color[16]` from inner `if (shadows_enable)` block to function scope, 4th local after draw/coords/mymat_tmp — same fix shape as Bundle 57 gfx_thumbnail.c + Bundle 65 xmb.c; inline `cppcheck-suppress redundantAssignment` at the outer `coords.color = (const float*)color` reassign since cppcheck cannot trace `draw.coords->color` back through the dispctx->draw indirection); xmb.c:1620 `nullPointerRedundantCheck` on `s` (`else if (memcmp(s, "imageviewer", …))` → `else if (s && memcmp(…))`, downstream `else if (s && *s)` branch was already correctly written); xmb.c:1626 `nullPointer` on `selection_buf` (`xmb_node_t *node = (xmb_node_t*)selection_buf->list[selection].userdata` → `selection_buf ? (xmb_node_t*)... : NULL` — MENU_LIST_GET_SELECTION returns NULL when menu_list is NULL per the audit S2 contract); xmb.c:9706 `nullPointerRedundantCheck` on `!xmb` (`unsigned horizontal_list_size = (xmb->show_playlist_tabs) ? ... : 0` read xmb->show_playlist_tabs before the `if (!xmb) return;` guard 4 lines below — split declaration from assignment); xmb.c:9726 `nullPointerRedundantCheck` on `selection_buf` (`xmb_calculate_visible_range(xmb, height, selection_buf->size, ...)` derefs selection_buf without a guard while the preceding line already had `if (selection_buf && selection >= selection_buf->size)` — wrap the visible-range call + 3 follow-up arithmetic lines in `if (selection_buf) { ... }`).  **clang-tidy closes (10 sites):** `bugprone-integer-division` across `xmb_render_messagebox_internal` (line 1196 pre-edit), `xmb_layout_common` (6340), `xmb_draw_no_thumbnail_available` (7705/7706/7724/7725), `xmb_frame` (8780, 9047, 9107, 9143).  Fix shape: `/ 2` → `/ 2.0f`, also `/ 4`, `/ 6`, `/ 8` — same mechanical shape as Bundle 64's tree-wide sweep.  **Deferred / out-of-scope:** the remaining xmb.c drift from fixes-branch (Bundle 42 `entry_index_offset` type change, Bundle 46 dead vtable slots, Bundle 65 `xmb_pointer_up` shadowArgument rename, Bundle 65 `xmb.c:2584` duplicateBreak, Bundle 65 `xmb_draw_bg` coord_black redundant init) are not flagged in the b66-postfix2 cppcheck scan so left for separate audit-branch sync bundles.  The same fixes-branch drift exists for `ozone.c` (12 pre-existing warnings) and `materialui.c` (5 pre-existing warnings) but those belong to per-file follow-up bundles.  **Verification:** `make obj-unix/release/menu/drivers/xmb.o` CC clean.  `make -j4 retroarch` → LD clean, 20.8 MiB binary.  `./retroarch --version` → 1.22.2 boots normally.  cppcheck postfix on `xmb.c` (`--enable=warning,style,performance,portability --max-configs=1 --check-level=exhaustive`): 0 error/warning level findings (was 5).  clang-tidy `bugprone-integer-division` on xmb.c: 0 warnings (was 10).  Cluster too narrow for AUDIT-POLICY (1 file, 2 rule families, port-forward fix shape). | 15 |
| 68 | `2804c81347` | cppcheck/clang-tidy port-forward — sibling of Bundle 67 (`b68aa9b59b`) for the remaining two Linux-buildable menu drivers `ozone.c` + `materialui.c`.  Closes 12 + 5 cppcheck warning-level findings + 26 + 5 clang-tidy `bugprone-integer-division` warnings still flagged on `local/audit-2026-04` (the audit-branch drift Bundle 67's verification step documented as deferred).  Same scope shape as Bundle 67 — only cppcheck warning+ and clang-tidy `bugprone-integer-division` sites; pure-style + vtable-strip + signed-char-misuse drifts left to separate sync bundles.  **ozone.c cppcheck closes (12 sites across 9 hunks):** 3612×2/3722 `nullPointerRedundantCheck` on `ozone->theme` (the inner `if (ozone->theme)` checks at the sidebar text-color init and horizontal_list text-color init are redundant because the surrounding code already derefs `ozone->theme->entries_border` / `ozone->theme->text_selected` unguarded — drop the inner check and merge init into declaration, Bundle 65 shape); 4772/4774 `nullPointer` on `menu_stack` (add `if (!menu_stack) return;` guard above `menu_stack->size`, Bundle 55 S2 shape); 5898/5900 `nullPointerRedundantCheck` on `node` (drop dead `if (node) y += node->height;` after break inside the "below boundary" path — y is unconditionally reassigned at the next outer block before any further read, Bundle 65 dead-code shape); 8010 `nullPointerRedundantCheck` on `s` + 8015 `nullPointer` on `selection_buf` (`!strcmp(s, "imageviewer")` → `s && !strcmp(...)`; `selection_buf->list[selection].userdata` deref wrapped in `selection_buf ? ... : NULL` ternary per the audit S2 contract); 11776 `nullPointer` on `selection_buf` (add `if (!selection_buf) return;` guard, Bundle 55 S2 shape); 11901 `nullPointerRedundantCheck` on `!ozone` (move `messagebox_tag = (uintptr_t)ozone->pending_message;` past the `if (!ozone) return;` guard four lines below — same shape as xmb_list_cache Bundle 67 port-forward); 12256 `oppositeInnerCondition` (Bundle 65: outer condition pins `OZONE_FLAG_MSGBOX_STATE` off, so the inline `if (ozone->flags & OZONE_FLAG_MSGBOX_STATE) ... else ...` that formerly bracketed the `&= ~MSGBOX_STATE_OLD` clear had a dead if-side and identical else-side — collapsed to the unconditional clear).  **ozone.c clang-tidy closes (26 sites):** `bugprone-integer-division` `/ 2` → `/ 2.0f` (also `/ 4`, `/ 12`) across sidebar drawing (3630/3631/3687/3780/3781/3833), fullscreen-thumbnail no-icon/no-caption placement (5511/5512/5529/5530), scroll-anchor math (5602/5608), "no entries" overlay (6087×2/6088), entry-row icon + label centring (6282/6283/6395), message-box slice + line x-centring (7425/7428/7462), header logo placement (10819/10820), header time/timedate/title y-centring (10852/10915/10983) — Bundle 64 mechanical shape, ½-px centring drift gone wherever the result feeds a float coord.  **materialui.c cppcheck closes (5 sites):** 5916 `nullPointerRedundantCheck` on `node` in `materialui_render_selected_entry_aux_savestate_list` (add `if (!node) return;` guard before `node->entry_width` deref; defer `background_x` + `thumbnail_x` init to after the guard; inner `if (node) { Draw thumbnails }` block at function bottom loses its now-redundant guard, Bundle 65 reorder); 9659 `nullPointerRedundantCheck` on `!settings` in `materialui_populate_entries` (defer `remember_selection = settings->uints.menu_remember_selection;` past the `if (!mui \|\| !settings) return;` guard, Bundle 54 deref-after-check); 10037 `nullPointer` on `menu_stack` in `materialui_switch_tabs` (add `if (!menu_stack) return false;` guard above `menu_stack->size`, Bundle 55 S2); 12030 `invalidPrintfArgType_sint` on `snprintf("%d", user_value)` in input-binds-list filter (`%d` → `%u`, user_value is `unsigned`, Bundle 62 shape); 12045 `nullPointerRedundantCheck` on `path` in playlist-manager icons block (move `size_t path_size = strlen(path);` inside the `if (path && *path)` block — path was previously dereffed unguarded, Bundle 65 variableScope).  **materialui.c clang-tidy closes (5 sites):** `bugprone-integer-division` at entry-thumbnail vertical centring (5928), portrait-mode horizontal centring (5940), fullscreen-thumbnail missing-icon placement (7342/7343), fullscreen-thumbnail no-thumbnail caption x-centring (7354).  **Deferred / out-of-scope (Bundle 67-style exclusion):** Bundle 43 glyph_width div-by-zero clamp (not flagged by warning+ scan, separate clang-tidy div-by-zero check); Bundle 46 dead vtable slots in `menu_ctx_ozone` / `menu_ctx_mui` (needs coordinated `menu_driver.h` edits, separate cleanup); Bundle 49 glui invariant comment (style/doc only, not flagged); Bundle 54 ozone msgbox redundant-clause cleanup + materialui `if (new_selection != selection)` dead-cleanup in switch_tabs (not flagged); 160 menu-driver pure-style findings (constVariablePointer, constParameterPointer/Callback, shadowVariable, variableScope) — tracked under existing TIDY entries.  rgui.c port-forward not in this bundle — Bundle 67's verification step recorded "0 actionable warnings" on rgui.c for the audit branch, so no port-forward needed unless future clang-tidy passes find new sites.  **Verification:** `make obj-unix/release/menu/drivers/{ozone,materialui}.o` CC clean.  `make -j4 retroarch` → LD clean, 20 MiB binary.  `./retroarch --version` → 1.22.2 boots normally.  cppcheck postfix on both files (`--enable=warning,style,performance,portability --max-configs=1 --check-level=exhaustive --inline-suppr`): 0 error/warning level findings (was 12 + 5).  clang-tidy `bugprone-integer-division` on both files: 0 warnings (was 26 + 5).  Cluster too narrow for AUDIT-POLICY (2 files, 2 rule families, port-forward fix shape). | 48 |
| 69 | `150ace80fd` | cppcheck post-Bundle-65 sweep on the non-driver `menu/` tree — the `menu/drivers/` cluster was closed in Bundles 64+65+66+67+68; this bundle picks up `menu_displaylist.c`, `menu_setting.c`, `menu_driver.c`, `menu_explore.c`, `menu_contentless_cores.c`, and `menu/cbs/menu_cbs_ok.c` (the six top-level menu UI files cppcheck had never been run against narrowly). 29 warning-level findings across 6 files, three rule families. **invalidPrintfArgType_sint — `%d` → `%u` (15 sites; Bundle 56/57/62 shape):** `menu_displaylist.c` × 10 (1469 option_index unsigned, 5672 devices[i] unsigned[128], 8118 p over `unsigned max_users`, 8658 ×2 video_list[i].width/.height — `video_display_config_t` fields all unsigned, 8665 ×3 .width/.height/.refreshrate, 8670 i over `unsigned i, size`, 12361 i over `unsigned i = 0`); `menu_setting.c` × 4 (3258/5170/7149/7231 — all `*setting->value.target.unsigned_integer`); `menu/cbs/menu_cbs_ok.c` × 1 (4501 — `type` is the unsigned action_ok parameter; sibling %d at 4500 already has explicit `(int)` cast and stays as-is). **S2-sibling MENU_LIST_GET deref-without-NULL-check (7 sites in 3 functions; Bundle 55 fix shape — the macro at `menu/menu_driver.h:72` expands to `((list) ? ((list)->menu_stack[idx]) : NULL)`, so the return value must be NULL-checked before deref):** `menu_displaylist.c:3967-3974` "Remove 'Remove' from Explore lists" block (`menu_stack->list` / `->size` deref hoisted into a new `if (menu_stack)` body inside the existing `if (remove_entry_enabled)` block); `menu_explore.c::explore_action_ok` (910-915, NULL-guard with forward-jump to a new `explore_action_ok_end:` label that picks up the tail filebrowser_clear_type() + return — preserves the single-return shape); `menu_explore.c::explore_cancel` (956-960, early-return `action_cancel_pop_default(...)` on NULL menu_stack — same fallback the function's else-branch uses for non-EXPLORE close types); `menu_explore.c::explore_action_ok_deleteview` (1083-1086, short-circuit to `explore_cancel(...)` on NULL menu_stack before the explore_get_view_path call — also clears the cppcheck second-order finding at the inner-function line 1024 via call-path analysis); `menu_explore.c::menu_displaylist_explore` (1360-1366, early `return (unsigned)list->size;` on NULL menu_stack with local declarations split to honor C89 declaration-at-top-of-block); `menu_driver.c::menu_driver_displaylist_push` (2411-2422, `cbs` default-init to NULL above and hoisted into the existing `if (list && list->size)` block — Bundle 54 deref-before-check shape). **Deref-before-check / dead-control (6 sites; Bundle 58 shape):** `menu_cbs_ok.c::action_ok_push_dropdown_item_disk_index` (7632-7641), `menu_cbs_ok.c::action_ok_disk_cycle_tray_status` (8348-8357), `menu_cbs_ok.c::action_ok_disk_image_append` (8380-8392) — all three read `settings->bools.menu_insert_disk_resume` into a local bool *before* the `if (!settings \|\| !sys_info) return -1;` guard.  Fixed by default-initing the local bool to `false` at declaration and moving the assignment after the guard.  `menu_cbs_ok.c` ACTION_OK_DL_SUBSYSTEM_ADD_LIST path-cleanup block (line ~1410) — `if (delim)` check after a while-loop that init'd delim from a stack-array address; delim is provably non-NULL at the check.  Stripped the dead guard and added a 2-line comment naming the invariant.  `menu_contentless_cores.c::menu_contentless_cores_get_info` (lines 209-214) — *missing return* after `*info = NULL` in the bad-input branch caused the immediately-following deref of `contentless_cores_state->info_entries` to fire on the very inputs the check was meant to reject.  Real null-deref crash on NULL contentless_cores_state / NULL info_entries.  Added the missing braces + `return` after `*info = NULL`.  `menu_driver.c::generic_menu_iterate` ITERATE_TYPE_INFO else-branch (line ~7350) — `selection_buf->list[selection].type` deref inside the `else` of `if (cbs && cbs->enum_idx != MSG_UNKNOWN)`; cbs NULL ⇒ selection_buf NULL (they're co-initialised at 7237-7241), so the else-branch could reach the deref with NULL.  Converted `else` to `else if (selection_buf)` so the deref is only reached when selection_buf is known-non-NULL. **NULL-label deref fix (1 site, distinct shape):** `menu_driver.c::action_iterate_type` (line 3332) — `strcmp(label, ...)` on a `label` that the call site at line 7177 may pass as NULL (the upstream `label = NULL` default at 7164 is only conditionally overwritten by the `if (list && list->size)` block at 7173-7174).  Added an early `if (!label) return ITERATE_TYPE_DEFAULT;` guard at the top of action_iterate_type; ITERATE_TYPE_DEFAULT is the function's natural fall-through return for "no special label match", so the new path is semantically identical to "label matched nothing". **Verification:** `make -j4 obj-unix/release/menu/{menu_displaylist,menu_setting,menu_driver,menu_explore,menu_contentless_cores,cbs/menu_cbs_ok}.o` → CC clean across all 6 .o files.  `make -j4 retroarch` → LD clean, 20.8 MiB binary.  `./retroarch --version` prints normally (1.22.2).  cppcheck `--enable=warning` re-run on the 6 files: 0 warning, 0 error (was 29).  cppcheck `--enable=warning,style`: 396 style findings remain, all in the pure-style backlog tracked under the existing Tier-3 TIDY entries; no new style findings introduced.  Cluster too narrow (3 rule families across 6 files in 1 subsystem) for an AUDIT-POLICY entry — the three families are themselves siblings of existing AUDIT-POLICY entries (printf-spec %d→%u under Bundle 57's class, MENU_LIST_GET under audit S2 sibling, deref-before-check under Bundle 5/54/58's class). | 29 |
| 70 | `3a6278b94f` | test-audit on the 5-file libretro-common libcheck suite (`test/{hash,lists,queues,string,utils}/test_*.c`).  Two parallel test-audit-chunk subagents (1300-line `test_linked_list.c` standalone + 974-line cluster of queues/string/utils/hash) reviewed against all 18 dimensions; 60 raw findings filtered to 1 build break + 6 missing END_TEST + ~35 weak-assertion conversions + 4 misc quality fixes after orchestrator dedup and FP triage. **Build break (CRITICAL):** `test_stdstring.c:141::test_string_replacesubstr` called `string_replace_substring("foobaarhellowooorldtest", "oo", "ooo")` (3 args), but the SUT signature gained explicit `*_len` parameters in commit `ca7e53e3ca` on 2024-12-23 (`string_replace_substring - move out implicit strlen`).  Test has failed to compile for ~17 months; the libcheck suite was structurally orphaned.  Restored by switching the call to the 6-arg form with `strlen()` for each length, matching the SUT's current signature.  **Missing `END_TEST` macros (HIGH — libcheck UB: free-standing function definitions between START_TEST blocks get nested into the previous test's static-storage scope; 3-of-3 chunk-A and orchestrator-syntax-pass surfaced 6 sites total):** `test_linked_list.c` x3 — `test_linked_list_get_first_matching_function_null` (after line 220), `test_linked_list_get_last_matching_function_null` (after 262), `test_linked_list_foreach_valid` (after 1190); `test_generic_queue.c` x3 (orchestrator-only via shim syntax-pass, missed by chunk B) — `test_generic_queue_remove_first` (after 328), `test_generic_queue_remove_middle` (after 344), `test_generic_queue_remove_last` (after 360).  **Assertion-quality sweep (HIGH — libcheck >=0.9.10 macros, already in use elsewhere in these files):** `ck_assert(!strcmp(a,b))` → `ck_assert_str_eq(a,b)` 26 sites across `test_stdstring.c` (test_string_filter/replace/case/tokenizer/replacesubstr/trim/word_wrap/strlcpy/strlcat) + `test_hash.c` (test_sha256/test_sha1); `ck_assert(ptr != NULL)` → `ck_assert_ptr_nonnull(ptr)` 5 sites (test_stdstring tokenizer + replacesubstr; test_utils crc32; test_hash sha1); `ck_assert(ptr == NULL)` → `ck_assert_ptr_null(ptr)` 1 site; `ck_assert(p == (char*)p)` pointer cmp → `ck_assert_ptr_eq` 4 sites (test_string_trim + test_strldup); `ck_assert(tv2[0]=='f' && tv2[1]==0)` compound → split into two `ck_assert_int_eq` calls in test_strldup; `ck_assert(!memcmp(...))` on binary digests → `ck_assert_msg(!memcmp(...), "<label>")` 6 sites (MD5 x3 in test_utils, strlcpy/strlcat byte buffers x4, utf16_conv UTF-8 byte output x1) — `memcmp` has no `ck_assert_mem_eq` equivalent before libcheck 0.11.0; labeled `_msg` form is the portable middle-ground.  **Coverage/quality fixes (MEDIUM):** `test_string_comparison` was exercising raw `memcmp()` — not any `stdstring.h` contract; replaced with `string_is_equal` / `_case_insensitive` / `string_is_empty` / `string_starts_with[_size]` / `_case_insensitive` / `string_ends_with[_size]` test data (the actual SUT exports).  `test_string_num_conv` tested both `string_to_unsigned` and `string_hex_to_unsigned` in one body so a first-half failure hid second-half coverage; split into `test_string_to_unsigned` + `test_string_hex_to_unsigned` with both registered in `create_suite()`.  `test_utf8_conv_utf32` indexed `output[0..7]` without guarding the returned count (count mismatch ⇒ reads uninitialised slots before any assertion fired); added an early-return guard.  `test_utf8_util` declared `char out[64]` but never used it — pre-existing `-Wunused -Werror` trip in the Makefile.test build, dropped the dead local + rewrote the `&test1[idx] == utf8skip(...)` pointer comparison via `ck_assert_ptr_eq` with `void*` casts.  `test_utils.c` had `#define SUITE_NAME "hash"` colliding with `test_hash.c`'s suite name, ambiguous libcheck output → corrected to `"utils"`.  `_free_value()` in `test_generic_queue.c` was an unannotated no-op named like a free callback → added a 2-line intent comment + `(void)value;` cast for `-Wunused-parameter`.  **Temp-file hygiene (MEDIUM — partial CWE-377 mitigation):** `test_crc32_file` (test_utils.c) and `test_sha1` (test_hash.c) both use `tmpnam()` + `fopen()` to make a CWD-relative temp file and never `unlink`'d it; repeated runs accreted stale files in `libretro-common/`.  Added `remove(tmpfile)` cleanup after each test body.  Full `mkstemp()` (POSIX) + `GetTempFileName()` (Windows) migration deferred to a roadmap follow-up — `tmpnam` is the only portable single-call form in C89 and the test suite still has to run cross-platform.  **False positives logged (no code change):** `test_linked_list.c:1004-1066` `ck_assert_int_eq(linked_list_set_at(...) == true/false, 0)` flagged as "tautology" by chunk A — actually mathematically equivalent to `ck_assert(returned != expected)`, awkward style but correct; left as-is to avoid drive-by reformat per CLAUDE.md rule 11.  Chunk A's "tests not registered in create_suite()" claim against `test_linked_list_get_{first,last}_matching_function_null` and `test_linked_list_foreach_valid` — they ARE registered at lines 1209/1210/1285 of the post-fix file; chunk A misread the suite registration block.  **Verification:** `gcc -Iinclude -I/tmp/check_shim -Wall -Werror -Wdeclaration-after-statement -fsyntax-only` on all 5 test files (+ SUT dependencies per Makefile.test): clean across the suite.  Pre-fix, the same command on `test_stdstring.c` failed with `string_replace_substring` arg-count mismatch and on `test_generic_queue.c` with `invalid storage class for function` errors at the post-line-330/346/362 START_TEST blocks (the missing END_TEST sites).  libcheck is not installed on this host so the end-to-end `make -f Makefile.test` is not exercised here; the shim mirrors libcheck's documented `START_TEST` / `END_TEST` macro shape (`static void name(int)` wrapper) so the test-body syntax + macro-pair balance is verified.  **Deferred to roadmap (separate section below):** ~12 coverage gaps (NULL-arg variants for `linked_list_add`/`_iterator_next`/`_value`/`remove_*_matching`; `SHA1Digest` direct API not tested — only `sha1_calculate` is; `file_crc32` boundary at `CRC32_BUFFER_SIZE` not exercised), refactor candidates (`tcase_add_checked_fixture` for the 3-element queue setup; loop-table `tcase_add_loop_test` for the `remove_*` family ~35 near-identical bodies), `tmpnam` → `mkstemp` migration, and one SUT-side observation (`linked_list.c::remove_*_matching` lack the NULL-callback guards `get_*_matching` have at lines 159/175 — a real defensive-gap, not just a coverage gap).  Cluster too narrow (1 subsystem: libretro-common tests) for an AUDIT-POLICY entry, but the build-break shape (test calls SUT helper with a stale arg count, suite has not been built in ~17 months) is worth one: see the new "TEST-AUDIT — orphan-test detection" entry below. | 38 |
| 71 | `0da519a267` | docs-only fold-in of 9 cold-eyes 2026-05-18 deferred items — 7 source-doc fixes (master `README.md`, `CONTRIBUTING.md`, three platform READMEs) + 1 audit-infra doc fix (`docs/private/audit/README.md`) + 1 ROADMAP fix (bundle-table monotonicity) — audit branch only, no `local/fixes-2026-04` commit.  **Cold-eyes README cluster:** master `README.md` — added "Platform-specific build notes" subsection linking the three repo-root platform READMEs (`README-exynos.md` / `README-mali_fbdev_r4p0.md` / `README-OMAP.md`) with the "historical reference" caveat; split the Platforms list into "Actively built" (Linux / Win7-11 / macOS / Apple iOS / tvOS / Switch / 3DS / Wii / Wii U / GameCube / PS2-4 / PSP / Vita / Android / DOS / FreeBSD / Haiku / etc.) vs "Historically ported" (Blackberry / ReactOS / Redox OS / RetroFW / SerenityOS / Win NT 3.5 / Win 95-98-Me / Win 2000-XP-Vista / OG Xbox / Xbox 360 / Nintendo Classic Edition / PPC + x86-32 macOS) so abandonware targets don't shadow current-CI ones; replaced vague "OSX requires latest Xcode" with explicit Xcode-12 floor (matches `-mmacosx-version-min`) + docs.libretro.com cross-link.  `CONTRIBUTING.md` — folded the C89/no-VLA/Allman/`-Wsign-compare`/`MISSING_DECLS=1`/struct-by-alignment/128KB-stack/`HAVE_*`-gating sub-rules into the existing "non-obvious things to be aware of" list (fork-only `CLAUDE.md` was the canonical home; cold-eyes "lighter touch is a cross-link, fold-in is the right home" note settled on fold-in since `CLAUDE.md` is fork-only — upstream `CONTRIBUTING.md` is the natural canonical home).  `README-exynos.md` — stripped dead `github.com/tobiasjakobi/{linux-odroid,libdrm}` URLs (404 since ~2022); kept the repo names as inline-code text with explicit "mainline kernel + libdrm carry Exynos DRM API today" + Wayback Machine breadcrumb; reworded the libdrm-from-source section to point at the mainline `--enable-exynos-experimental-api` (or meson `-Dlibdrm-exynos=true`) options.  `README-mali_fbdev_r4p0.md` — rewrote as proper markdown (real `#` H1, fenced ```sh``` code blocks for the cross-compile incantations, blockquote-decorated banner, sub-headings for Sources / Kernel build / Userland blobs / Configuring); kept the same dead-URL caveat for `forum.odroid.com` thread / `builder.mdrjr.net/tools/r4p0-mp400-fbdev.tar` + ARM Mali developer portal redirect.  `README-OMAP.md` — cross-checked `gfx/drivers/omap_gfx.c` (9 `settings->` reads total); documented the seven standard OSD-font settings the driver honors (`video_font_enable`, `path_font`, `video_font_size`, `video_msg_color_{r,g,b}`, `video_msg_pos_{x,y}`) alongside the two OMAP-specific knobs (`video_monitor_index`, `video_vsync`); added explicit "anything else in menu Video section is not honored" boundary statement with grep hint.  `docs/private/audit/README.md` — extended "Adding a new big-file boundary" walk-through with a paragraph naming `wc -l` as the practical mechanism for re-verifying existing `indie-review-partition.md` entries against drift (per cold-eyes "verify against current banner comments before each run" → `wc -l` was the missing mechanism cite).  **Bundle-table monotonicity (cold-eyes 2026-05-18 follow-up):** resorted bundle-progress rows 59-70 ascending (they had landed in commit-order, not bundle-number order — 60 → 59 → 61 → 64 → 63 → 62 → 69 → 68 → 67 → 66 → 70 → 65 — making "newest" hard to locate per cold-eyes finding); table now reads strictly ascending 1, 2, 3, …, 71.  **Verification:** all 6 doc files re-rendered locally, markdown structure intact, no broken anchor references, link syntax preserved; bundle-progress table left column reads strictly ascending after sort; docs-only — no source-code change, no `local/fixes-2026-04` commit, no build/test verification needed. | 9 |
| 72 | _docs-only_ | docs-only fold-in of 5 cold-eyes 2026-05-18 TLS-spec cluster items into `docs/private/specs/2026-04-27-tls-verification-opt-in-design.md` — audit branch only, no `local/fixes-2026-04` commit, no build verification needed.  **BearSSL backend coverage (MEDIUM):** added a parallel `### libretro-common/net/net_socket_ssl_bear.c (vendored — BearSSL backend)` subsection with the discovered REQUIRED-by-accident behaviour (`br_ssl_client_init_full` at line 245 + system CA bundle at line 227 ⇒ bad cert ⇒ `BR_SSL_CLOSED` ⇒ `ssl_socket_connect` returns -1 today); OPTIONAL/DISABLED implemented via `br_ssl_client_init` + `br_x509_minimal_init` + permissive end_chain vtable wrapper (~30 lines, no new file); `ssl_socket_set_verify_mode` parallel mirrors the mbed atomic + snapshot pattern.  Added a four-row build matrix table covering all `HAVE_BUILTINMBEDTLS` × `HAVE_BUILTINBEARSSL` combinations including the "no TLS at all" gate.  **Vendoring-clean log surface (MEDIUM):** replaced inline `RARCH_ERR`/`RARCH_WARN` from inside the vendored mbed file (which has zero `RARCH_*` references and no `#include "verbosity.h"`) with a weak-hook contract — default `__attribute__((weak)) ssl_socket_log_verify_fail(mode_required, domain, verify_info)` no-op in libretro-common, RA-side strong override at `network/tls_log.c` (new) calls the real `RARCH_ERR/WARN`.  Pinned three log-line regex contracts (`^\[TLS\] Cert verification failed for [^:]+: .*$`, `^\[TLS\] Cert verification soft-failed for [^:]+: .*$`, `^\[TLS\] Certificate verification disabled — connections vulnerable to MITM\.`) so the libcheck conformance tests can pattern-match.  Documented the MSVC / console-SDK `#pragma weak` fallback via the existing `libretro-common/include/retro_inline.h` compat-macro pattern.  **Failure-mode enumeration (MEDIUM — dim 10):** new `## Failure modes` section with an 8-row table — expired / self-signed / hostname-mismatch / chain-broken (the obvious four) plus revocation-unavailable (CRL/OCSP — v1 ignores; vendored mbedtls is built without `MBEDTLS_X509_CRL_PARSE_C`), time-skew (consoles without RTC — indistinguishable from genuine expiry in v1; release-note guidance routes user to check device clock first), captive-portal redirect (hostname-mismatch in practice; cloud-sync UI must hint at hotel/café portals), enterprise MITM proxy refusing on REQUIRED (Zscaler/Bluecoat — *Optional* mode is the documented workaround until v2 spec adds a custom CA-bundle UI).  Each row names the expected log line regex + user-visible behaviour per verify mode.  Plus two `### Operational note` subsections — REQUIRED failure UX (cloud-sync error message must mention *Settings → Network → Advanced → TLS Verification → Optional* path) and DISABLED toast (5-second linger, dismiss tap-target, once-per-session no re-appear).  **Thread-safety race (LOW):** new `### Thread safety` subsection — `static int ssl_authmode` is now `_Atomic unsigned` under `defined(HAVE_THREADS) && !defined(__STDC_NO_ATOMICS__)` (C11 `<stdatomic.h>`), with a `volatile unsigned` + snapshot-at-entry fallback on C89-only console SDKs.  All in-function reads go through `ssl_authmode_snapshot()` so the in-flight handshake sees one consistent value even on the fallback path; mid-session toggles take effect on the next connection (documented in D3 consent-dialog UX).  Same atomic+snapshot shape used in the BearSSL parallel so both backends are uniform.  **Performance budget + automated test wiring (LOW):** new `## Performance budget` section with five rows — handshake p99 ≤ 2.0 s desktop / ≤ 5.0 s console-class (REQUIRED, good cert; 2.5× console-budget margin covers PSP @ 333 MHz + 3DS @ 268 MHz + software-only modexp), handshake p99 ≤ 1.5 s / 3.5 s (REQUIRED, bad cert — fail-closed earlier), `ssl_socket_set_verify_mode` p99 < 100 ns (single atomic store), `ssl_authmode_snapshot` p99 < 50 ns (single atomic load × 2 per handshake — negligible vs ~50 ms mbedtls handshake), 0 bytes heap inflation per handshake (stack `vrfy_buf[512]` + module-scope BSS `ssl_authmode` + const-ref weak-hook log).  Empirical anchor: Bundle 41 cheevos/HTTP test fixture clean login ~800 ms p99 desktop; REQUIRED adds one chain-validation walk (~5 ms desktop / ~50 ms console) ⇒ ~2× budget margin.  CI assertion via libcheck `EXPECT_BENCH_LE` (style — `ck_assert_int_le` macro) using the existing `libretro-common/test/include/test_bench.h` helpers from the stdstring suite.  Expanded `### Automated` test wiring under `## Test plan` — three new test files (`test_socket_ssl_mbed.c` / `test_socket_ssl_bear.c` / `test_socket_ssl_log.c`) wired into a new `HAVE_NET_TEST` block in `libretro-common/Makefile.test` (matching the existing `HAVE_STDSTRING_TEST` / `HAVE_QUEUES_TEST` blocks); per-backend tests exercise all four mode/cert combinations + `ssl_socket_set_verify_mode` race (one thread toggling, one thread connecting, ASan/TSan clean); weak-hook contract test links the vendored file standalone (no RA override) and verifies the default is a true no-op (the libretro-core standalone build contract).  In-process minimal TLS server (200-line wrapper around vendored mbedtls' `ssl_server.c` example) bound to `127.0.0.1:0` — no network egress, CI-friendly.  **Spec consequence (also updated):** implementation effort estimate revised from 2–3 days to ~2 days (one extra phase for BearSSL parallel but the BearSSL test mirror is near-zero incremental cost); Phase list bumped from 4 phases to 5 (Phase 3 BearSSL fix added between mbed fix and rollout signals); all references to `libretro-common/include/mbedtls/ssl.h` (the wrong path) corrected to `deps/mbedtls/mbedtls/ssl.h`; the dangling "or new network/tls_config.h" header-placement option resolved to "new RA-side header at `network/tls_config.h`"; External references gained the BearSSL X.509-minimal validator API entry pinned to the vendored `deps/bearssl-0.6/inc/bearssl_x509.h` + `bearssl_ssl.h` paths.  **Banner update:** the spec's cold-eyes 2026-05-18 status update banner (lines 9-24) flipped from "REQUIRES REFRESH — apply before any implementation bundle opens" + 8 numbered open issues to "Bundle 72 fold-in" + 5 ✅ folded + 3 ✅ previously-applied (items 1/4/5 were Bundle 71 one-line text fixes); the 4 deferred low/info nits (dead get_verify_result block on line 162, unsourced 99.5%/0.5% figures in §Goals, made-up `settings/tls/verification` URL in line-168 error message, undefined CHANGES.md shape) are listed at the end of the banner for next docs pass.  **Verification:** spec re-rendered locally, markdown structure intact (32 `^##` and `^###` heading lines after edit — verified ascending document order: Summary → Current behaviour → Goals → Non-goals → Architecture → **Failure modes (new)** → Decision points (D1-D4) → Data model changes (configuration.h → ssl_mbed → **Vendoring-clean log surface (new)** → **Thread safety (new)** → **ssl_bear (new)** → cloud_sync+cheevos+task_http → menu_setting → Startup wire-up) → Test plan (Manual conformance → **Automated (expanded)** → Build verification) → **Performance budget (new)** → Risks → External references → Implementation phases → Spec status), 4 cited file paths verified against current source (`qb/config.libs.sh:481/485/493/497`, `libretro-common/net/net_socket_ssl_bear.c:227/245`, `libretro-common/net/net_socket_ssl_mbed.c:199` + grep-confirmed-0 for `RARCH_` + `#include "verbosity.h"`, `deps/mbedtls/mbedtls/ssl.h` + `deps/bearssl-0.6/inc/bearssl_x509.h` exists), 5 cold-eyes bullets in `docs/private/ROADMAP.md` lines 438-442 flipped 📋 → ✅ via single `sed -i '438,442 s/^- 📋 /- ✅ /' docs/private/ROADMAP.md` (per Bundle 71 feedback re. batch flip ergonomics).  Docs-only — no source-code change, no `local/fixes-2026-04` commit, no build/test verification needed. | 5 |
| 73 | _docs-only_ | docs-only fold-in of the 5 cold-eyes 2026-05-18 cloud-sync-spec cluster items into `docs/private/specs/2026-04-27-cloud-sync-streaming-upload-design.md` — audit branch only, no `local/fixes-2026-04` commit, no build verification needed.  **Phase-1-shipped rewrite (MEDIUM):** marked Goal 1, the Data-model cap blocks, and Phase 1 as ✅ SHIPPED (Bundle 32 `c3ebdb11e4`, dispatch layer `cloud_sync_update` in `network/cloud_sync_driver.c:129-164` — supersedes the per-backend cap snippets in s3.c/webdav.c/google_drive.c, which are now flagged SUPERSEDED-but-kept-for-history); re-anchored every `s3.c` cite to function name (`s3_update` / `s3_sha256_hash` / `s3_multipart_*`) with a "cite stability" callout (the file drifts ~130 lines/audit-cycle — old 1807/1838/1860 cites are now 1941/1972/1994; key by symbol, not line); corrected the streaming SHA-256 helper from the `_ret`-suffixed API (not present in this tree) to the vendored **unsuffixed legacy** API `mbedtls_sha256_starts/_update/_finish` (`deps/mbedtls/mbedtls/sha256.h:83/92/101`); reframed the new helper as an **incremental sibling** `s3_sha256_hash_file` that extends the existing one-shot `s3_sha256_hash` (`s3.c:386`) and shares its hex tail, rather than a parallel `s3_compute_payload_sha256_streaming` (rewrote the helper code block C89-clean — decls at block top, `for` index declared separately, `int64_t` for the filestream_read return).  **Multipart Phase-4 sizing bump (MEDIUM):** confirmed `s3_multipart_state_t::file_data` holds the **whole file** for the upload duration (each part hashes/streams via `mp_st->file_data + offset`, e.g. `s3_sha256_hash(mp_st->file_data + offset, content_len)` at the part path); promoted Phase 4 from a 0.5-day "audit + maybe fix" to a definite **~1-day refactor** with known shape (mp state → `RFILE *` + per-part offset, seek per part); updated Goal 3, the Summary, Risks ("multipart refactor is in-scope, not a surprise" naming the `s3_multipart_upload_next_part` / `s3_multipart_fallback_single_put` call sites that read `file_data + offset`), Test-5 (now the Phase-4 acceptance gate, fails-by-design pre-Phase-4), the Effort-estimate header (Phases 2–4 → ~2 days), and the closing phase paragraph.  **Failure modes + numeric SLOs (LOW):** new `## Failure modes` section — 5-row table (network drop mid-upload → abort+fail-state, no partial commit; S3 5xx → exp-backoff budget ≤4 retries / base 500 ms / ×2 / cap 8 s / total ≤~15 s; Google-Drive OAuth-token expiry mid-upload → refresh+retry-once, deferred v1.1; HTTP 507 / quotaExceeded → fail-closed no-retry with a distinct sync-state; stale-remote conflict → defer to the existing `cloud_sync_destructive` setting + keep-local/keep-server resolve commands already in `cloud_sync_driver`) each with expected log line + recovery; plus a `### Numeric SLOs` block (max heap inflation 256 KB desktop / 128 KB console-class; 5xx retry/backoff wall-clock bound; two-pass disk-read cost noted, no latency SLO pinned for v1).  **TLS cross-reference (LOW):** new `## Cross-spec dependency` note — TLS verification (sibling spec) MUST be `required` or `optional` before this work hardens any privacy claim; streaming changes the data-at-risk *shape* (incremental vs one-shot across many `mbedtls_ssl_write` calls) but **not** the auth surface (same secrets, same socket).  **UI placement reconciliation (LOW):** ground-truth check against `menu/menu_setting.c` + `menu/menu_displaylist.c` — the shipped cap lives on the dedicated **Cloud Sync** page (`SETTINGS_LIST_CLOUD_SYNC` / `MENU_ENUM_LABEL_CLOUD_SYNC_MAX_UPLOAD_MB`, `menu_setting.c:12239`), reached via **Settings → Saving → Cloud Sync** (`DISPLAYLIST_SAVING_SETTINGS_LIST` parents `MENU_ENUM_LABEL_CLOUD_SYNC_SETTINGS` at `menu_displaylist.c:11144`) — not "Cloud Sync → Advanced" (no such subpage) and not under Network; corrected the `menu_setting.c` data-model subsection to the real path and added a domain-scoped reconciliation rationale in `## Cross-spec dependency` (cloud-sync cap is cloud-sync-specific → Cloud Sync page; TLS verify-mode is network-wide → Network → Advanced; neither moves — a setting goes on the page that owns its domain).  **Bonus (banner item 8, not a roadmap item):** folded the third D3 option (`x-amz-content-sha256: UNSIGNED-PAYLOAD` single-PUT + `Content-MD5` integrity — one-pass, no SigV4-chunk machinery; tagged the strongest v1.1 candidate) into the D3 decision point + External references so all 9 banner items close cleanly.  **Banner + status update:** the spec's cold-eyes 2026-05-18 banner flipped from "corrections MUST be applied before any further implementation work" + 9 numbered open issues to "Bundle 73 fold-in" + 9 ✅; the `**Status:**` line and `## Spec status` section updated (D1 2 GB / D4 one-cap / Phase-split resolved by shipped Phase 1; D2 scratch-size + D3 hash-strategy still open for Phases 2–4).  **Verification:** spec re-rendered, markdown intact, no stale `_ret` / old-line-cite / "Cloud Sync → Advanced" references remain (grep-swept); 4 source claims verified against current source (`deps/mbedtls/mbedtls/sha256.h:83/92/101` unsuffixed API; `network/cloud_sync/s3.c:386` `s3_sha256_hash` + `:1941`/`:1972`/`:1994` `s3_update`/malloc/multipart-branch + `s3_multipart_state_t::file_data` whole-file pattern; `network/cloud_sync_driver.c:129-164` dispatch-layer cap; `menu_setting.c:12239` + `menu_displaylist.c:11144` Saving-parented Cloud Sync page); 5 cold-eyes bullets in `docs/private/ROADMAP.md` flipped 📋 → ✅.  Docs-only — no source-code change, no `local/fixes-2026-04` commit, no build/test verification needed. | 5 |
| 74 | _docs-only_ | docs-only fold-in of the 5 cold-eyes 2026-05-18 menu-driver-swap-spec cluster items (8 banner sub-issues) into `docs/private/specs/2026-04-27-menu-driver-swap-design.md` — audit branch only, no `local/fixes-2026-04` commit, no build verification needed.  **API rename + D2 deletion (MEDIUM):** corrected `menu_settings_list_{new,free}` (do not exist) to the real `menu_setting_new(void)` (def `menu/menu_setting.c:25955`, decl `menu/menu_setting.h:102`) + `menu_setting_free(rarch_setting_t *)` (def `:25743`, decl `:104`) throughout architecture box + data model; **deleted D2's A-vs-B framing** — the free function already exists and is already called outside shutdown by `menu_entries_settings_deinit` (`menu/menu_driver.c:2283`, also `:3665`/`:6770`), so the original Phase-1 "lift" (0.5 day) is removed and total drops to ~1.5 days; **re-anchored the gating-site table** from drift-prone line numbers to a grep recipe (`string_is_equal(...menu_driver..., "<drv>")` × 21 + `memcmp(..., "glui", 5)` × 4 = **25 sites**, was undercounted as "20+"); the three worked examples now key on setting label not line.  **D1 precedent re-evaluation (MEDIUM):** the spec claimed a `RUNLOOP_FLAG_*_DRIVER_RECONFIGURE` deferred-flag precedent — verified **zero `RECONFIGURE` hits** in `runloop.h`/`runloop.c`/`retroarch.c`; the real precedent is the synchronous `video_driver_reinit` (`gfx/video_driver.c:4827`) inside `command_event_reinit` (`command.c:2484`) dispatched via `command_event(CMD_EVENT_REINIT, …)`.  Re-framed D1(B) + the data-model entry around a new `CMD_EVENT_MENU_REINIT` (mirror of the real reinit idiom, runs at a safe point outside the draw call) instead of the fictional runloop flag; regression note updated accordingly.  **Failure-fallback ordering (LOW):** rewrote the architecture box + D3 to **build-new-first** — `menu_setting_new()` builds the new tree (reads only the `menu_driver` string, safe while old driver live) before any teardown, so the likeliest failure (tree alloc) needs no fallback; the single-slot driver swap's fallback is **bounded non-recursive** (prev → `rgui` → give up), fixing the original deinit-old-first ordering whose "re-run `menu_driver_init(old)`" could recurse unboundedly; old tree freed only on success (step 4).  **Edge cases (LOW):** new `## Edge cases` section — swap during a context-menu popup (clear popup/overlay flags before the stack reset so no dangling pointer into the freed old tree), swap during a task-progress overlay (task-owned, no setting-pointer cache; one-frame suppression if it draws against the old surface), swap with content loaded vs unloaded (identical path; reset must pick Quick-Menu root vs main-menu root via the same selector `menu_driver_init` uses).  **`glui` aliasing (LOW):** one-line note at first mention that `glui` is the legacy ident string for the `materialui` driver (registered `menu/drivers/materialui.c:12232`).  **Banner + status update:** spec banner flipped from "REQUIRES REFRESH — corrections MUST be applied" + 8 numbered open issues to "Bundle 74 fold-in" + 8 ✅; Status/effort lines updated (~1.5 days, Phase-1 lift dropped).  **Verification:** spec re-rendered, no stale `menu_settings_list_*` / `RUNLOOP_FLAG_*_RECONFIGURE` / "20+" / old-line-cite references remain outside the banner's own descriptions (grep-swept); all 8 source claims verified against current source (`menu_setting_{new,free}` decl/def lines; zero `menu_settings_list_*`; `menu_setting_free` call at `menu_driver.c:2283`; 21+4=25 gating sites; zero `RECONFIGURE`; `video_driver_reinit` `:4827` + `command.c:2555`/`command_event_reinit` `:2484`; `glui` at `materialui.c:12232`); 5 cold-eyes bullets in `docs/private/ROADMAP.md` flipped 📋 → ✅.  Docs-only — no source-code change, no `local/fixes-2026-04` commit, no build/test verification needed. | 5 |
| 75 | _docs-only_ | docs-only fold-in of the 2 cold-eyes 2026-05-18 audit-spec-needed-cluster items into `docs/private/specs/2026-04-27-audit-spec-needed-cluster.md` — audit branch only, no `local/fixes-2026-04` commit, no build verification needed.  **Per-S closure record (LOW):** added a top-level `## Closure summary` table (the alternative the cold-eyes item offered, cleaner than per-S footers) mapping each of S1–S12 to its **chosen option + bundle + commit**, sourced from the ROADMAP "Spec-needed" closure entries — S1 `d6bbeeab55`/B34, S2 `335bb31cf9`+`382ee9f83f`+`3537f96a38`/B34+55, S3 `db21ebd07e`/B34, S4 `8c3d825be6`/B35 (option 2 per-line suppression, **not** the body's "ask upstream"), S5 `233568bfe0`/B34, S6 `630c7294fd`/B31, S7 `e67532e244`/B33, S8 `630c7294fd`/B31, S9 policy (AUDIT-POLICY.md + aggregate.py KNOWN_FP_RULES)/B34, S10 `d6bbeeab55`/B34, S11 `9ddc80cb84`/B34, S12 `b27a516cf5`/B34 — so a future maintainer reads the outcome without cross-walking the ROADMAP, resolving the "S-section bodies read in the recommending tense" concern.  **Follow-on-spec path fix (LOW):** replaced the three `<date>-*.md` placeholders in the `## Follow-on spec docs` section with the real `2026-04-27-*.md` filenames (including the two renamed since drafting — `tls-verification-opt-in-design.md`, `cloud-sync-streaming-upload-design.md`), dropped the "(proposed)" framing since all three sibling specs now exist, and refreshed each one-liner to current state (menu-driver-swap 25 gating sites; TLS title corrected Bundle 72; cloud-sync Phase-1 cap shipped Bundle 32).  **Banner + status update:** banner items 1 + 5 flipped to ✅ (Bundle 75); items 2/3/4/6 explicitly retained as reading-notes (the per-S decision-rationale body is deliberately preserved); Status line points at the new closure table.  **Verification:** spec re-rendered, no stale `<date>` / `tls-opt-in-design` / `cloud-sync-streaming-design` / "(proposed)" references remain (grep-swept); all 12 commit hashes + chosen options sourced from the ROADMAP "Spec-needed" `roadmap_query` closure entries; 2 cold-eyes bullets in `docs/private/ROADMAP.md` flipped 📋 → ✅.  This closes the cold-eyes-2026-05-18 SPEC backlog — only the LOW DOC "ROADMAP.md table cell widths too wide" item remains (a larger table-restructure deferred by its own cold-eyes note).  Docs-only — no source-code change, no `local/fixes-2026-04` commit, no build/test verification needed. | 2 |
| 76 | `00e6d85d4e` | test-audit Tier-1 + Tier-2 coverage-gap fold-in for the libretro-common libcheck suite (`local/fixes-2026-04`).  **Prerequisite finding — the suite had never run to completion in this fork** (libcheck was not installed locally), so Bundle 70's `-fsyntax-only` verification missed every link-time / runtime / `-Werror` break.  Installed `check-devel` + `lcov`, ran `make -f Makefile.test`, and repaired four latent breaks so the suite now builds + runs green end-to-end (stdstring 17, utils 4, hash 4, linked_list 96, generic_queue 16; `make` exit 0): (1) `Makefile.test` now compiles `compat/compat_strldup.c` — Bundle 70 added `test_strldup` but never wired the source → undefined-reference link error; (2) `Makefile.test` now compiles `file/file_path_io.c` for the utils + hash tests — `file_stream.c` references `path_is_directory`/`path_mkdir` defined there (latent link break); (3) added `-Wno-error=discarded-qualifiers` — GCC 15 + newer glibc made `strchr`/`strrchr` const-generic, breaking vendored `file_path.c:find_last_slash` which returns `char*` by design (mainline build doesn't enable this `-Werror` class); (4) dropped two **upstream** NULL-arg calls in `test_stdstring.c` (`string_remove_all_chars`/`string_replace_all_chars` with NULL) — both SUT docstrings declare the input "must be non-NULL, otherwise UB" and `*src` on NULL is a real segfault (ASan SEGV), so the contract-respecting fix is to drop the UB calls, not add a leaf-function guard.  **Tier-1 (SUT fix + regression tests):** `lists/linked_list.c` `remove_{first,last,all}_matching` gained the `!matches` NULL-guard their `get_*_matching` siblings already had — `remove_*_matching(non_empty, NULL)` previously derefed NULL inside the iteration callback; added `remove_{first,last,all}_matching_function_null` tests on a **non-empty** list (the empty-list path never reaches the callback, so only a non-empty list can catch the bug — verified load-bearing by reverting the guard → ASan SEGV).  **Tier-2 (test-only, no SUT change):** linked_list `add_null` / `iterator_next_null` / `iterator_value_null` / `foreach_args` (asserts index 0..N-1 + value identity); generic_queue `_empty` extended with `length(NULL)==0` / `remove(missing)==NULL` / `iterator(empty)==NULL`; hash `test_sha1_digest` covers the in-memory `SHA1Digest` path (distinct from file-based `sha1_calculate`, diverges on Apple `CC_SHA1`); stdstring char-classify now exercises `ISUALPHA`/`ISUALNUM`/`IS_XDIGIT` (incl. `_` + non-hex `g`/`G`) + `TOUPPER`/`TOLOWER`; utils `test_crc32_file_large` drives `file_crc32`'s read loop past the first `CRC32_BUFFER_SIZE` chunk via a runtime-generated >1 MiB temp file (no committed binary fixture; `nread<0` stays platform-dependent/uncovered).  Net +201/-9 across 7 files.  Strongly validates the open "TEST-AUDIT — orphan-test detection" follow-up: the suite has no CI hook so these breaks accreted silently.  `linked_list.c` is vendored libretro-common — the NULL-guard is a candidate for upstreaming. | 7 |
| 77 | `31e000b6eb` | test-audit Tier-3 refactor/cleanup fold-in for the libretro-common libcheck suite (`local/fixes-2026-04`).  Closes the 3 Test-Audit 2026-05-18 Tier-3 items; **test-only, no system-under-test behaviour altered**, with exact check-count parity to Bundle 76's green baseline (stdstring 17, utils 4, hash 4, linked_list 96, generic_queue 16; `make -f Makefile.test` exit 0) plus a negative-control table mutation proving the new loop assertions are load-bearing (1 failure at `test_linked_list_remove_at_param:3`, iteration index reported).  **`tcase_add_loop_test` parametrisation (MEDIUM):** the 7 `remove_{at,first,last,all,first_matching,last_matching,all_matching}` families collapse from ~35 near-identical bodies into 7 per-family `static const` tables (3 row structs — index-keyed, value-keyed, predicate-keyed) driven by `tcase_add_loop_test`; rows carry the full per-row input (matching families keep their position-shuffled inputs), and `remove_at` rows now also assert the previously-unchecked return value.  Adds `_build_list_arr`/`_verify_list_arr` (varargs `_verify_list` delegates to the array form); `_value_{1,2,3}` switched `char*`→`char[]` so addresses are compile-time constants usable as static initialisers (pointer-identity unchanged).  **`tcase_add_checked_fixture` (MEDIUM):** the tests that all start from a fresh `[v1,v2,v3]` collection move to a dedicated "ThreeElement" tcase with a setup/teardown fixture — 12 in `test_linked_list.c`, 6 in `test_generic_queue.c` — dropping the inline `new` + 3× `add` boilerplate.  **`tmpnam`→`mkstemp` migration (LOW):** new shared `test/test_tmpfile.h` (`mkstemp`+`fdopen` POSIX / `GetTempFileName` Win32) routes all 3 call sites (`test_crc32_file`, `test_crc32_file_large`, `test_sha1`), removing the CWE-377 create-then-open TOCTOU race and the glibc "dangerous, better use mkstemp" link-time warning.  Net +439/-986 across 5 files (1 new header).  Both refactor mechanisms are idiomatic libcheck and could be upstreamed alongside the test files. | 3 |
| 78 | `a55c5986e5` (+ global config) | test-audit follow-ups (process/tooling) — closes the **last 2 active items** of the Test Audit 2026-05-18 section, so that whole `## Test Audit` section is now fully ✅.  **Orphan-test detection (MEDIUM, `a55c5986e5` on `local/fixes-2026-04`):** the libcheck suite had no build-only gate, so a SUT signature change that orphans a test (the 17-months-stale `string_replace_substring` 3-arg call Bundle 70 surfaced) or a renamed/removed SUT helper a test still links against (`strldup` / `path_is_directory`, Bundle 76) accreted silently — `Makefile.test` only had an `all:` target that compiles **and** runs **and** lcov-covers each suite in one pass.  Added a `build` target: compile + link all five suites via the existing `$(TEST_*_SRC)` vars but **don't** execute or run lcov.  Catches both the compile-error class (stale arg count) and the undefined-reference link class without needing the test run / coverage runtime.  Verified: green on the current tree (all 5 link, exit 0); EXIT 2 with `too few arguments to function 'linked_list_add'; expected 2, have 1` when a stale-signature call is injected, then file restored.  Reuses the source-list vars so it tracks future SUT-source changes automatically; added `.PHONY: all build clean`.  Documented as the test-suite orphan gate in `docs/private/audit/README.md` (new "Quick reference — auditing the test suite").  A hosted-CI hook stays out of scope (this fork audits by hand) — the by-hand `make -f libretro-common/Makefile.test build` gate now exists and is documented.  **Chunk-agent structural-pair audit (LOW, global Claude config, user-approved 2026-06-10, no repo commit):** the `/test-audit` chunk reviewer missed 3 of 6 missing-`END_TEST` sites (the build caught them) because it relied on reading-flow.  Added a grep-based **structural-pair audit** bullet to `~/.claude/skills/test-audit/references/dimensions.md` §4 (count `START_TEST` vs `END_TEST` per file, line-walk any mismatch; also flag defined-but-unregistered tests) + a matching explicit Procedure step #5 in `~/.claude/agents/test-audit-chunk.md`.  Framework-aware (names libcheck macros + pytest collection).  Lives in global config because the test-audit subagent is shared across all projects — RetroArch's ROADMAP records it for provenance but the artefact is not in this tree.  Cluster: 1 fixes-branch build-tooling commit + 1 doc + 2 global-config edits; too narrow + cross-cutting for an AUDIT-POLICY entry. | 2 |
| 79 | `14bf6e57e2` | **Branch-drift reconciliation — ports Bundle 69 onto `local/fixes-2026-04`.**  Bundle 69 (`150ace80fd`, the menu/ top-level cppcheck sweep) was committed to `local/audit-2026-04` **only** and never landed on the source-fix branch, so a fresh full-tree cppcheck on `local/fixes-2026-04` re-flagged all 29 of its already-✅ findings as if open — the cluster looked like new work but was a mis-branched bundle.  `git cherry-pick 150ace80fd` onto the fixes branch; menu_displaylist/menu_setting/menu_driver/menu_explore/menu_contentless_cores auto-merged, 4 conflicts in `menu/cbs/menu_cbs_ok.c` (the disk-index / cycle-tray / image-append local bools + the SUBSYSTEM_ADD_LIST `delim` invariant comment) resolved to Bundle 69's init-to-`false` side — the fixes branch had **independently** moved those assignments after the `!settings` guard (Bundle 54 shape), so B69's redundant-safe init-at-declaration layers cleanly with no double-guard.  No new distinct fixes: the same 28 sites are already counted under Bundle 69 (15 `%d`→`%u`, 7 MENU_LIST_GET deref-without-NULL-check, 6 deref-before-check incl. the real `menu_contentless_cores_get_info` missing-`return` crash, 1 `action_iterate_type` NULL-label guard).  **Verification:** cppcheck `--enable=warning` on the 6 files → 0 warning/error (was 29); `make -j retroarch` → LD clean, 20.8 MiB; `./retroarch --version` → 1.22.2 boots.  Surfaced the broader audit-only-source class while triaging: B63 (HAVE_S3 build wiring) + B66 (cppcheck FP suppressions) are **intentionally** audit-only; B69 was the lone mis-targeted *primary* source fix.  Cluster: 1 cherry-pick commit on `local/fixes-2026-04`; branch-hygiene reconciliation, not a new finding class. | 0 (port) |
| 88 | `1a238db72a` `b2906491e1` | **C89 linux-c89 CI regressions + `local-CI.sh` Linux CI mirror.**  Four C89 violations earlier audit bundles left on `local/fixes-2026-04` (never CI-validated — `local/*` branches don't trigger CI) that fail `make C89_BUILD=1` (retroarch.yml linux-c89): runloop.h:129 enum `(1u<<31)` exceeds INT_MAX → out of C89 int-range, fixed as `(int)(1u<<31)` (keeps d6bbeeab55's unsigned-shift UB avoidance); + 3 declaration-after-statement introduced by NULL-guard / buffer-init insertions — runloop.c SET_MESSAGE env-cb (46855caa12), verbosity.c `rarch_log_file_init` (ab7f4d0f6e), menu_setting.c `setting_append_input_bind_list` (bd9fc145d8) — each fixed by hoisting the inserted statement below the block's declarations.  Adds `local-CI.sh` reproducing the 5 runnable Linux CI jobs (native c89 + 2 sample suites, podman xenial-gcc9 for the 2 i686 jobs); documents host-lib divergence handling (native c89 fails only on repo-source errors, reporting newer-host-lib system-header pedantic noise — pipewire/libxkbcommon — as informational; `--disable-pipewire` aligns configure to CI's apt set) and a `--disable-qt` headless alignment: the reused `xenial-gcc9` i686 image bundles a Qt5 whose moc doesn't link RA's Qt frontend (master fails the same link in it), while CI's headless job runs Qt-off on `ubuntu-latest` — so `--disable-qt` reproduces CI's effective HAVE_QT=0 (see `docs/private/DEPENDENCY-POLICY.md` §4a).  All 5 local jobs green; linux-i686 = full build+link clean in CI's exact image. | 4 |
| 89 | `16a6bafc18` | **`gfx/` cppcheck warning-level sweep — 2 real DRM/KMS video-driver bugs (normal-path, not OOM).** `gfx/drivers/drm_gfx.c`: (1) `drm_plane_setup` dereferenced `plane_resources->count_planes` after an `if (!plane_resources)` branch that only logged and fell through — added the missing early `return;` (function is void); (2) `init_drm` read `connector` in `if (!connector)` after the connector-search loop, but left it uninitialized when `count_connectors == 0` (loop body never runs) — initialized to `NULL` at declaration, matching the loop's own sentinel. Build-verified (`HAVE_PLAIN_DRM=1`, libdrm 2.4.134); cppcheck clears both sites post-fix. **Audit-tooling improvement:** added `gfx/include/` to `docs/private/audit/scope.txt` — it is entirely vendored third-party graphics headers (GL/Cg/vulkan/ANGLE/d3d/MESA/pixman) plus the Broadcom/RPi VideoCore userland blob (`gfx/include/userland/`, own LICENCE); the unpruned `gfx/` sweep produced 2780 findings of which ~1628 were from that one vendored tree. Verified-FP (logged to `.ants_review_falsepos.jsonl`): `wayland_common.c:292/1066` uninitvar (cppcheck `wl_list_for_each` container-of macro blind spot; empty-list already guarded), `dispmanx_gfx.c:160-162` nullPointerRedundantCheck (`while (!page)` guarantees non-NULL at deref). 📋 **Deferred:** `nullPointerOutOfMemory` (malloc-not-checked, OOM-only deref) cluster across RA-own gfx files — `gl2.c` (12), `fpga_gfx.c` (7), `network_gfx.c`/`vga_gfx.c`/`xshm_gfx.c`/`rsx_gfx.c` (4-5 each), `gfx_widgets.c`, `drm_ctx.c` — real but low-severity, mechanical; a future OOM-hardening bundle. Also noted (not fixed, out of lane): pre-existing `-Wsign-compare` warnings in `drm_gfx.c` loops (454/492/508/797). | 2 |

**Cumulative:** 414 distinct fixes across 113 files. ~105 ✅ closed (full spec-needed cluster S1–S12; cloud-sync OOM via Phase 1 cap; runahead state-size mid-run growth; vulkan overlay destroy-loop NULL guard; cloud-sync atomic-save via Bundle 52; DRIVER-PATTERN `*_driver_find_driver` dedup via Bundle 53; deref-before-check Bundle 5 follow-up sweep on larger files via Bundle 54; S2 cluster fully closed via Bundle 55 (5 missed sites the Bundle 34/36 grep keyed only on inline-form `MENU_LIST_GET_SELECTION(...)->size`); Bundle 57 `gfx/`+`input/`+`command.c` narrow-scope sweep (printf-spec, invalidLifetime, uninitvar, nullPointer); Bundle 58 `audio/`+`cheevos/`+top-level sweep (deref-before-check, useless-assign + 5 FP classes documented at-line); Bundle 59 `network/`+`tasks/` sweep (uselessAssign cluster + dead-clause + signConversion + 2 FP classes documented at-line); Bundle 60 `runahead.c`+`libretro-db/` sweep (mylist_create OOM-NULL cluster + varFuncNullUB + alloca→fixed-array + 2 FP classes documented at-line); Bundle 61 clang-analyzer null-deref + dead-defensive sweep (runahead.c inner-calloc + capacity guard, VIDEO_HAS_FOCUS macro NULL-safety, MENU_LIST_GET_STACK_SIZE macro NULL-safety as S2 sibling, menu_setting/menu_driver deref-after-check, 2 dead-defensive drops, 3 FP NOLINTs); Bundle 62 closes the long-pending materialui.c cppcheck re-run with 3 narrow fixes (2 dead-clause + 1 %d→%u) and roadmaps 4 pre-existing tidy items (style noise, integer-division, misleading-indent FP, unused-includes) for separate sweeps; Bundle 63 wires `HAVE_S3` into the build (qb flag + Makefile gate + 1 latent `credential[256]→[512]` truncation fix) — closes the long-pending "BUILD — s3.c half-landed" item, and 5 prior fork-side bundles (17/26/32/52/56) that had touched s3.c without compile-testing now actually build; Bundle 64 widens the long-pending materialui.c `bugprone-integer-division` Tier-3 tidy entry to a tree-wide sweep across 8 menu+gfx layout files (51 sites total) — closes the line-259 TIDY entry, fixes the ½-px centring drift in float-context layout math throughout the menu UI; Bundle 65 sweeps the other three Linux-buildable menu drivers (ozone/xmb/rgui) for the real-bug + dead-code class Bundle 62 deferred, closing 9 sites total — 1 invalidLifetime fix (xmb.c::xmb_draw_icon, same shape as Bundle 57 gfx_thumbnail.c hoist), 1 dead `draw.color` init, 1 oppositeInnerCondition collapse, 1 duplicateBreak after goto, 3 dead `y +=` / `bool = false` initialisers, 1 shadowArgument rename; Bundle 66 closes the 6 cppcheck FPs Bundle 65 deferred (3 autoVariables in rgui.c::rgui_render_osk — synchronous-call ticker pattern where caller-locals are valid for the entire window the callee reads them; 3 duplicateExpressionTernary in xmb.c — author-marked intent placeholders preserving ps3_layout / icon_thumbnails branch structure for future divergence) via inline `cppcheck-suppress` comments following the Bundle 65 precedent; the 160 pure-style findings (constParameter*, shadowVariable, variableScope) remain open as a separate tree-wide menu-driver sweep per the Bundle 62 entry; Bundle 67 port-forwards Bundle 64+65's xmb.c portions to `local/audit-2026-04` (15 sites — 5 cppcheck real-bug + 10 clang-tidy integer-division) to close the cppcheck-cache findings that surfaced because the audit branch was missing the underlying fix commits the doc fold-ins already reference; Bundle 68 is the sibling port-forward for the remaining two Linux-buildable menu drivers `ozone.c` (12 cppcheck + 26 clang-tidy = 38 sites) and `materialui.c` (5 cppcheck + 5 clang-tidy = 10 sites) — 48 sites total closing every audit-branch warning-level cppcheck finding and every `bugprone-integer-division` clang-tidy warning on the two files, leaving rgui.c (already 0 actionable per Bundle 67 verification) as the only menu driver where no port-forward sweep was required; Bundle 69 closes 29 warning-level cppcheck findings across the 6 non-driver `menu/` top-level UI files that earlier subsystem-narrow bundles had never touched (`menu_displaylist.c`, `menu_setting.c`, `menu_driver.c`, `menu_explore.c`, `menu_contentless_cores.c`, `menu/cbs/menu_cbs_ok.c`) — 15 `%d`→`%u` printf-spec fixes (Bundle 56/57/62 shape), 7 MENU_LIST_GET deref-without-NULL-check sites (audit S2 sibling shape from Bundle 55), 6 deref-before-check / dead-control sites (Bundle 58 shape, including a real null-deref crash in `menu_contentless_cores_get_info` where a missing `return;` after `*info=NULL` let the function's own bad-input branch fall through into the very deref it was meant to reject), and 1 NULL-label deref guard in `action_iterate_type`; Bundle 76 closes the test-audit 2026-05-18 Tier-1 + Tier-2 coverage-gap cluster (7 items — 1 SUT NULL-guard bug fix + 6 test-coverage gaps) and makes the libretro-common libcheck suite build + run green for the first time in this fork via 4 harness repairs (the suite had never been executed here — libcheck was uninstalled — so Bundle 70's `-fsyntax-only` verification missed two link breaks, a GCC-15 `-Werror` break, and two NULL-on-UB segfaults); Bundle 77 closes the test-audit 2026-05-18 Tier-3 refactor/cleanup cluster (3 items — `tcase_add_loop_test` parametrisation of the 7 linked_list remove_* families, `tcase_add_checked_fixture` for the 12 list + 6 queue 3-element-setup tests, and `tmpnam()`→`mkstemp`/`GetTempFileName` migration via a shared `test/test_tmpfile.h`), test-only with exact check-count parity (96/16/4/4/17) and a negative-control mutation proving the loop assertions are load-bearing; …), 3 🚧 in-progress (atomic-save 7 of 8 Linux-buildable sites — Bundle 2 closed 4 disk-save sites and Bundle 52 closed 3 cloud-sync sites; BSV-replay-checkpoint still open as different shape; `config_file.c` is 🔄 vendored. Deref-before-check now 24/30 with 6 remaining — all out-of-Linux-build (Win32 wasapi/d3d10/d3d11/d3d9hlsl + console-only vita2d/gx2/ctr/ps2/gdi/dispmanx/orbis), plaintext-credentials chmod-only), 5 🔄 deferred (libretro-common vendored items + clang-analyzer FPs needing reproducer; core_updater_list.c:928 push_entry ownership-move FP from Bundle 28 triage). Plus the `s3.c:1633-1640` heap-overflow item from indie-review C2 was verified resolved-stale (current code uses safe `%.*s` and writes the terminator to a freshly-malloc'd buffer, not `data->data`). Audit S9 closes as a project-policy suppression — see `docs/private/AUDIT-POLICY.md`. The two `gfx/video_driver.c:3633, 3745` clang-tidy HIGH items closed as verified-FP — `video_ident` is NULL-checked at line 3613 before reaching 3633's `strcmp`, and `geom = &video_st->av_info.geometry` at 3744 is the address of a static-storage struct member (cannot be NULL); clang-analyzer can't trace either path-condition.

The full per-finding history is in the audit / indie-review / clang-tidy sections below — each item carries either 📋 pending, 🚧 partial, ✅ done with commit, or 🔄 deferred with reason.

---

## 🔍 Audit 2026-04-25

Branch: `local/audit-2026-04` off `master @ 6ff3332ea2`.
Tools run: cppcheck (partial — 449/450), semgrep, gitleaks (clean), trivy (clean), ruff, bandit.
Filtered by `audit-triage` subagent: 24 actionable, 12 spec-needed, ~660 noise items dropped.
Tool gaps: clang-tidy + clazy not run (no `compile_commands.json` — install `bear` and rerun); cppcheck did not finish `menu/drivers/materialui.c`; semgrep had 332 parse errors.

### Actionable

#### Critical

- ✅ [RETR-S0001] **CRITICAL — UPnP XML parser trusts attacker-influenced router responses.**
  `network/natt.c:271-289`. Recursive `natt_parse_desc_node` walks IGD-supplied XML; subsequent `strstr`/`strlcpy` on `service_type->data` (lines 294-300) can be triggered by a malicious LAN gateway. _(Fixed `9953abc994` on `local/fixes-2026-04` — full rewrite of `natt_parse_desc_node` addressing both the NULL-deref and the inverted recursion. Confirmed open question from indie-review: NAT-PMP discovery indeed didn't work against typical IGDs before the fix.)_
  Kind: implement.

#### High

- ✅ [RETR-S0002] **HIGH — OOM null-deref in network/IPC `READ_CORE_MEMORY` handler.**
  `command.c:1187-1188`. _(Fixed `8aedb937f1` — added NULL-check on the malloc plus an upper bound on `nbytes` before the multiplication can wrap. Same fix applied to `command_read_ram`. Combined with the network-cmd localhost-only bind, the original LAN-RCE reproducer is no longer reachable.)_
  Kind: implement.

- ✅ [RETR-S0003] **HIGH — `strchr(key, '/') + 1` on attacker-supplied cloud-sync manifest.**
  `tasks/task_cloudsync.c:640`. _(Fixed `18b55ec71a` — capture `slash = strchr(key, '/')` first, treat `path = NULL`/empty/leading-slash/`..`-containing as malformed and short-circuit with `RARCH_WARN` + manifest update + `sync_state->failures = true`. Closes both the `NULL+1` UB and the path-traversal escape on `fill_pathname_join_special` covered by item 143.)_
  Kind: implement.

- ✅ [RETR-S0004] **HIGH — `strcpy` with overlapping buffers (UB).**
  `cheevos/cheevos_client.c:169`. _(Fixed `8aedb937f1` — `strcpy` → `memmove(start, next+1, strlen(next+1)+1)`.)_
  Kind: implement.

- ✅ [RETR-S0005] **HIGH — OOM null-deref on per-value-hash malloc.**
  `core_option_manager.c:721-727, 1006-1007`. _(Fixed `18b55ec71a` — `parse_variable` `goto error` on `value_hash == NULL` (function already has matching `error:` label freeing partial state); `parse_option` `return false` on `value_hash == NULL` (matches the function's existing return-false-on-failure pattern; caller `core_option_manager_new` frees the partial `opt` at its own `error:` label).)_
  Kind: implement.

- ✅ [RETR-S0006] **HIGH — Cluster sweep: ~30+ deref-before-NULL-check sites.**
  _(Bundle 5 — 8 Linux-build sites fixed in `8eab27096d`; Bundle 18 — 3 follow-up sites in `349cc5644b`; Bundle 54 — 13 sites across the deferred larger files in `6dae6b6377`, all on `local/fixes-2026-04`.)_
  - ✅ `audio/drivers/oss.c::oss_init` error label
  - ✅ `gfx/drivers/gl3.c::gl3_raster_font_render_msg` (`gl->video_width`)
  - ✅ `gfx/drivers/gl2.c::gl2_renderchain_recompute_pass_sizes` (`gl->shader`)
  - ✅ `gfx/drivers/vulkan.c::vulkan_get_message_width` (`font->font_driver->get_glyph`)
  - ✅ `input/input_driver.c::input_config_get_bind_string` (`bind->key`)
  - ✅ `input/common/wayland_common.c::data_device_handle_drop` (`offer_data->dropped`)
  - ✅ `runahead.c::mylist_add_element` (`list->size`)
  - ✅ `tasks/task_pl_thumbnail_download.c` 2 sites (`pl_thumb->type_idx`)
  - ✅ Bundle 54 — `menu/cbs/menu_cbs_ok.c` 4 sites (3 real `settings->bools.*`-before-`!settings` + 1 dead `if (delim)` on stack-array address)
  - ✅ Bundle 54 — `menu/drivers/ozone.c` 5 sites (1 real `(uintptr_t)ozone->pending_message`-before-`!ozone`; 2 dead `if (ozone->theme)` checks where theme is set unconditionally at init; 1 dead `if (node)` post-`if (!node) goto border_iterate`; 1 `s &&` consistency add on the `imageviewer` branch)
  - ✅ Bundle 54 — `menu/drivers/xmb.c` 3 sites (2 real — `xmb->show_playlist_tabs`-before-`!xmb` + `selection_buf->size` outside its existing guard; 1 `s &&` consistency add matching documented NULL-passing callers)
  - ✅ Bundle 54 — `menu/drivers/materialui.c` 3 real sites (`node->entry_width`-before-thumbnail-block-`if (node)` 88 lines later; `settings->uints.*`-before-`!settings`; `strlen(path)`-before-`(path && *path)`)
  - ✅ Bundle 54 — `network/netplay/netplay_frontend.c` 2 sites (redundant `(key && *key) && (value && *value)` collapsed to `*key && *value` since both come from already-NULL-checked allocations)
  - 📋 Win32-only sites (`wasapi.c`, `d3d10/d3d11/d3d9hlsl_gfx.c`) — not in Linux build, deferred.
  - 📋 Console-only sites (`vita2d`, `gx2`, `ctr`, `ps2`, `gdi`, `dispmanx_gfx.c`, `platform_orbis.c`) — out of personal-fork scope.
  - ❌ `gfx/gfx_thumbnail.c` — cppcheck FPs (`thumbnail_path` is a stack array). Won't fix.
  Closed 2026-09-26: every Linux-build site is fixed. What remains is
  Windows-only (wasapi.c, d3d10/d3d11/d3d9hlsl_gfx.c) and console-only
  code this machine cannot build or test; reopen if a Windows or console
  build joins the fork's scope.
  **Layman:** Many places use a value before checking it exists; the Linux ones are fixed, and Windows- and console-only ones remain.
  Kind: audit-fix.

- ✅ [RETR-S0007] **HIGH — Wii `pad_type[8]` indexed up to pad 15.**
  `input/drivers_joypad/gx_joypad.c:435`. _(Fixed `72b2a839f8` — `pad < MAX_USERS` -> `pad < DEFAULT_MAX_PADS` so the check fails before the pad_type read can OOB. Wii / GameCube only; not built in the Linux desktop build.)_
  Kind: implement.

#### Medium

- ✅ [RETR-S0008] **MEDIUM — `oi` may be NULL after empty `wl_list_for_each`.**
  `gfx/common/wayland_common.c::gfx_ctx_wl_get_video_size_common`. _(Fixed `71fa88edb0` — added `if (!oi) return;` after the fallback `wl_list_for_each` rather than overwriting the caller's width/height with NULL-deref garbage. Reproducer: hot-unplug last monitor before frame size query.)_
  Kind: implement.

- ✅ [RETR-S0009] **MEDIUM — calloc'd struct leaks on `memalign` failure.**
  _(Fixed `149fdd5c1d` — `audioworklet`: `free(audioworklet)` on memalign(WORKLET_STACK_SIZE) fail; `rwebaudio`: `free(rwebaudio)` on `RWebAudioInit` fail.)_
  Kind: implement.

- ✅ [RETR-S0010] **MEDIUM — Font-init leaks on renderer-create failure across 4 backends.**
  _(Fixed `149fdd5c1d` — caca/gdi/sixel/vga `font_renderer_create_default` fail path now `free(font)` before `return NULL`. All four sites, same shape.)_
  Kind: implement.

- ✅ [RETR-S0011] **MEDIUM — Cluster: 60 OOM null-deref findings in cloud-sync HTTP request builders.**
  `network/cloud_sync/google_drive.c` (29), `network/cloud_sync/webdav.c` (31 — roadmap "23" was the 2026-04-25 snapshot pre-`nullPointerArithmeticOutOfMemory` sub-findings against the digest header builder's strlcpy chain). _(Bundle 45 — fixed in `794a7a04bf` on `local/fixes-2026-04`. Closed by adding NULL-checks at the 17 distinct allocation sites the 60 derefs collapse to: 8 in `google_drive.c` (refresh-then-retry, folder-walk, begin-with-token, sync_begin refresh + oauth, read/update/delete public entries) + 9 in `webdav.c` (4 digest-auth helpers with chained NULL propagation, sync_begin, read/update/delete). Pattern mirrors `webdav_ensure_dir` Bundle 12 + `task_overlay_handler` Bundle 11. cppcheck cluster cleared to zero post-fix.)_
  Kind: implement.

- ✅ [RETR-S0012] **MEDIUM — calloc'd `ft_info` not NULL-checked before strdup/snprintf.**
  `cores/libretro-video-processor/video_processor_v4l2.c:670/683/691`. _(Bundle 48 — fixed in `13689e17da` on `local/fixes-2026-04`. Three early-return guards on the two `calloc(5000, sizeof(char))` sites and the `strdup(ft_info)`. Function is `void` and the cleanup site (`close_devices`) already gates `if (ft_info2)`, so OOM-skipped frames just leave the lazy-init pointer NULL for the next call to retry. Opt-in core (`HAVE_VIDEOPROCESSOR=0` default), so default Linux desktop build unchanged.)_
  Kind: implement.

#### Low

- ✅ [RETR-S0013] **LOW — Unbounded `strcpy`/`strcat` on 1024-byte buffers.**
  `ai/game_ai.c:153, 182-184`. _(Bundle 47 — fixed in `54fc62b5c5` on `local/fixes-2026-04`. Mechanical migration: strcpy → strlcpy(dst, src, sizeof(dst)) at the `game_ai_load` site; strcpy + 2× strcat → strlcpy + 2× strlcat at `game_ai_think`'s data_path build-up, each bounded against the 1024-byte stack buffer. File already includes `<compat/strl.h>`. Module is opt-in (`HAVE_GAME_AI=0` in default config); standalone compile clean with `-Wall -Wsign-compare`.)_
  Kind: implement.

- 🚫 [RETR-S0150] **LOW — `backend->compressed_file_read` derefs NULL backend.**
  `libretro-common/file/archive_file.c:555-557`. Vendored — patch upstream and re-vendor.
  2026-12-03 review: fixed upstream by c2d74487dd (2026-08-26,
  archive_file: fail compressed reads with no backend behind them),
  already on upstream/master and our branches.
  **Layman:** A possible crash in borrowed archive-reading code; it has to be fixed in the original project, not here.
  Kind: audit-fix.

- ✅ [RETR-S0151] **LOW — `(json + 1)` arithmetic before NULL check.**
  `libretro-common/formats/json/rjson.c:971-975`. Vendored.
  2026-12-03 review: still live on ra-fixes and upstream/master
  (rjson_open_buffer computes json + 1 before the NULL check). Fix: move
  the ud line after the check; libretro-common, so carry as an upstream
  PR.
  2026-12-03: fixed as 2095dffd91 on local/fixes-2026-09: the ud
  address is taken after the NULL check. New test
  test/formats/rjson_oom_test fails the malloc; red before the fix under
  clang's UBSan ("applying non-zero offset 1376 to null pointer"), green
  after under gcc and clang. gcc's UBSan misses it, so Makefile.test also
  runs the test under clang when present. Gated push queued (cc-job
  ra-push-s0151). Upstream PR next.
  2026-12-03: opened upstream PR #20237 (pr/rjson-open-buffer-null,
  58d50d20ac). Its readability lane's two LOW findings (a layout comment,
  one Makefile source list, plus a separate clang output name) are in the
  PR only; carry them to local/fixes-2026-09 once ra-push-s0151 ends.
  2026-12-03: gated push of 2095dffd91 FAILED twice on one job only,
  joypad-bridge-web (node Permission denied in the act container), filed
  as RETR-0086. 2095dffd91 is committed on local/fixes-2026-09 but NOT
  pushed. Do not add the PR's tidy-ups to the fork until it is pushed: a
  new commit makes the whole gate (about an hour) run again.
  2026-12-04: 2095dffd91 pushed, with #20237's tidy-ups carried as
  c945810eb2 (layout comment, RJSON_OOM_TEST_SRC, rjson_oom_test_clang,
  .gitignore). Gate all PASS after one rerun of linux-tsan-samples
  (RETR-0072).
  **Layman:** A small unsafe step in borrowed JSON-reading code; it has to be fixed in the original project, not here.
  Kind: audit-fix.

- ✅ [RETR-0072] **pipeline_clocked_test fails the TSan gate intermittently under host load; failing lane not yet named.**
  The push of ff002ee15a (2026-11-15, load ~10) failed only on Linux-tsan-samples: pipeline_clocked_test exited 1. The stall case is not the cause: its log tail shows six host stalls, then "ok: the pipe primed again after the stall", and an all-stall run is already inconclusive, not a failure. The failing FAIL: line came earlier and was cut off, because tools/tsan-samples.sh prints only the last 8 lines of a non-TSan failure. A rerun under TSan at the same load passed (rc=0), so the failure is intermittent; the paced or ff-exit lanes are the candidates.
  tools/tsan-samples.sh exists upstream, so it stays unchanged. Next: on the next failure, rerun the test from the gate's kept log directory, or run it under TSan in a loop and grep "FAIL:", to name the lane.
  Meanwhile the push job waits until the 1- and 5-minute load are both under 5.
  2026-12-04: again on the push of c945810eb2, at load ~20:
  pipeline_clocked_test showed seven host stalls, then "inconclusive",
  and the suite reported FAIL. The rerun alone passed.
  2026-12-07: lane named. Pinned to CPUs 2-3 with two busy loops, six
  full TSan runs all failed in ff_exit (threaded frame limiter, fast-
  forward and pause; 15-36 publishes over 1 ms, longest 4-14 ms); once
  also sync_off shallow (filed separately). The consumer, slowed by TSan
  and short of CPU, fell behind; the core's publish waited on it.
  A wake-lateness canary did not see it (a sleeper is scheduled first).
  Fix c2d130f8f0 (pr/pipeline-clocked-ff-exit-host, upstream file),
  carried to local/fixes-2026-09 as 4fa141e9a5: each measured publish
  has the core's and consumer's schedstat run-queue wait taken off.
  Loaded: 0 frames held in every lane. audio_driver_fastforward_end()
  made a no-op: the three fast-forward lanes still fail (up to 157 ms),
  quiet and loaded. Next: readability review, upstream PR on approval.
  2026-12-07, later: final commits a0c1704f4c (upstream branch
  pr/pipeline-clocked-ff-exit-host, replaces c2d130f8f0) and aa1a118019
  (local/fixes-2026-09, replaces 4fa141e9a5; gated push started).
  review-readability (1 lane): fixed the wait window (read right after
  t1, not after pipeline_signal), a silent setup failure in
  ff_exit_once (now prints and counts), and thread_id's comment. Left:
  four older upstream findings (teardown copies, schedule-reset comment,
  literal phase lengths, paced_settings_run name). Proof rerun: loaded
  0 held; no-op fastforward_end fails all three fast-forward lanes.
  Next: upstream PR on the user's approval.
  2026-12-07: opened upstream as #20266
  (pr/pipeline-clocked-ff-exit-host, a0c1704f4c, user-approved).
  2026-12-11: #20266 merged upstream as e854039e95. In the fork by the
  2026-12-16 upstream merge (1f7fb5812e).
  **Layman:** An audio timing test fails the push check when the computer is busy, even though nothing is wrong with the code.
  Kind: test.
  Source: gate-failure-2026-11-15.

- ✅ [RETR-0073] **Make ccache hit inside the gate's act containers.**
  Measured on the 2026-11-15 gate of ff002ee15a (93 min wall): the act jobs' ccache statistics show 0% hits for libretro-common-tests (850 misses), samples-gfx (382) and samples-settings (17), and 4% for menu-harness (496 of 516). The workflows restore and save ~/.ccache through actions/cache, but the restore misses or the restored cache does not match.
  Compile-heavy act steps that day: libretro-common unit suites 5m18s, Compile matrix 3m48s, menu-media's shipping-frontend builds (1m44s twice, 2m14s), menu-harness headless build 1m14s.
  Fix in local-CI.sh only (the workflows are upstream files): find why the act cache misses (key, path or compiler-check differences), or give each act container a persistent ccache directory under the Scratchpad, as the native jobs already have, with CCACHE_BASEDIR and NOHASHDIR.
  Not flaky: a ccache hit gives the same object a fresh compile would. It also lowers the gate's CPU load.
  Check: two gate runs on the same commit; the second shows the hit rate and the wall time of each compile step.
  2026-11-15, 9b310c368c on local/fixes-2026-09 (push queued until load
  is under 5). Cause: every workflow's "Save ccache" step runs only on a
  push to master, and act's checkout is on a branch named local-ci, so
  nothing was saved. A restored old cache also missed, because each
  run's checkout path differs. Fix: each act container mounts one
  persistent folder, local-ci/act-ccache, at /root/.ccache (:z for
  SELinux), with CCACHE_MAXSIZE=8G, CCACHE_BASEDIR and CCACHE_NOHASHDIR.
  Measured: act:Linux-samples-settings.yml second run hit 14 of 17
  compiles (82%), against 0 of 17 before. Still to check: the next full
  gate's per-step wall times against the 93-min run.
  2026-11-16, measured. The push gate of 9b310c368c (passed, pushed)
  selected no compile-heavy act job, since only local-CI.sh changed. So
  the seven compile-heavy workflows ran twice by name on 9b310c368c
  (cold cache, then warm), with a scratch copy of local-CI.sh that keeps
  its logs. Compile steps, 2026-11-15 / cold / warm:
  - menu-harness "Build RetroArch headless": 1m14s / 1m34s / 8s
    (516 of 516 hits).
  - menu-media "Build shipping frontend" x3: 5m46s / 6m56s / 4m32s.
  - libretro-common "Build and run the unit test suites": 5m19s /
    6m06s / 4m04s. Its 195-object part hits 98%; its 850-object coverage
    build still hits 0% (RETR-0076).
  - samples-gfx: most jobs 100% on the warm run; samples-gfx-display
    80 of 382 (21%), cause not found.
  - Compile matrix: 3m48s / 4m49s / 4m00s; prints no ccache statistics.
  Whole runs: cold 2h29m, warm 1h25m, both naming every samples-gfx job
  (the gate selects a few). The warm run saves about 6 min of compile
  steps per gate that selects these jobs. Both runs failed samples-gfx
  in jobs the gate does not select: the vulkan-upscaler lavapipe leak
  known from RETR-0061, and D3D11/D3D12 hw-ring cases under Wine. No
  compile step failed.
  **Layman:** The push check recompiles the same code from scratch in every container; reusing earlier compiles would cut the most time and use less CPU.
  Kind: perf.
  Source: user-request-2026-11-15.

- ✅ [RETR-0074] **Re-run only the failed jobs when the gate re-checks a tree it already checked.**
  Today's retry re-ran the whole 93-minute gate for one failed TSan job on an unchanged commit.
  Proposal: local-CI.sh records each passing job against the tree hash, the act image tag and the job's workflow file hash. A later run on the same tree hash, image and workflow reuses those passes and runs only the rest. Any change to the tree, image or workflow re-runs everything.
  Not flaky: a reused pass covers byte-identical inputs. It never turns a failure into a pass.
  Waiting-on: user (this lets the gate skip jobs it already passed on the identical tree; the global rules say a skip is the hook's to take, so it needs your OK and probably claude-config's standards/local-gate.md, 2026-11-15). Recommendation: yes, limited to the identical tree hash.
  Decided 2026-11-21: the user deferred to the recommendation ("On all
  technical questions I defer to you"); build it, identical tree hash
  only. It would not have helped on 2026-11-21: each of three gate runs
  followed a fix, so the tree changed each time. Tell claude-config
  before building (a skip is the hook's to take,
  standards/local-gate.md).
  2026-11-23: unblocked. claude-config (session_message 2450) answered
  2432: per-job pass reuse is allowed under local-gate.md § 7.1 and
  counts as a full run. Do not list reused jobs in ANTS_GATE_SKIPPED;
  let the hook write its ants-gate-passed record; print each reused job
  with the run it came from. Key on the act image digest (`{{.Id}}`),
  not its tag, plus anything a job reads from outside the tree (act
  version). Never reuse a failure. No change to § 7.1.
  2026-11-23: built in df52933153 on local/fixes-2026-09, not yet
  pushed. Checked with LOCAL_CI_REUSE=1 over config-fuzz and
  act:Overlap-Copy-Check.yml: run 1 recorded both, run 2 reused both,
  LOCAL_CI_REUSE=0 and LC_TIME=C each ran it. The first gated push was
  stopped partway (Wine load on the desktop); its passes so far are
  recorded for reuse. The push waits on RETR-0077 by the user's choice.
  Pushed 2026-11-23 with RETR-0077 (982799c8cf..de6ea6cd9d), gate all
  PASS.
  **Layman:** After one check fails, the next push re-runs all 30-odd checks even though the code is identical; it could re-run only the one that failed.
  Kind: perf.
  Source: user-request-2026-11-15.

- ✅ [RETR-0075] **Run the gate's compile-only act jobs two at a time, inside the same -j4 budget.**
  The gate runs every job one after another. Its own CPU averaged about half a core over 93 minutes (2675 s CPU; container CPU is counted under podman-service).
  Proposal: an explicit allow-list of compile-only and tree-scan act jobs (Compile-Matrix, msvc6/qnx stand-ins, Overlap-Copy, Removed-Member, Extern-C-Prototype, Ctx-Presentable, Samples-Objdir, Msg-Hash-Packed) runs in two lanes at -j2 each, so the total stays at 4 compile jobs. Every job with a timing step (TIMING_STEPS), TSan, menu-media, samples-gfx and the menu harness still runs alone on a quiet machine, so nothing timing-sensitive changes.
  Memory: peak RSS per job was about 1.1 GB; two lanes stay well inside the free RAM.
  Waiting-on: user (two lanes at once still keeps to -j4 in total, but more containers are up together; OK? 2026-11-15). Recommendation: yes, allow-list only, after the ccache item, which may make it unnecessary.
  Decided 2026-11-21: the user approved ("if you can speed it up, then
  please do so"). Build after the weekly-merge push
  (7ded07d8c7..b59b2186b9) lands. That push's gate added the full 20
  changed-file act jobs, run one after another; the merge is the case
  this item targets.
  Shipped 2026-11-21 in 982799c8cf (local/fixes-2026-09, pushed).
  LANE_WORKFLOWS: Compile-Matrix, Linux-qnx-standin, Overlap-Copy,
  Removed-Member, Extern-C-Prototype, Ctx-Presentable, Samples-Objdir,
  Msg-Hash-Packed, Win-Macro-Names. Linux-msvc6-standin left out: it
  runs programs under Wine, so it is not compile-only. Each lane's steps
  get LOCAL_CI_NPROC=2 (a throwaway act step printed NPROC=2 GETCONF=2;
  4/4 without it). The first test found a hang: a bare wait also waited
  on act's podman service; the lanes are now waited on by pid. The push
  gate for 982799c8cf ran 8 lane jobs two at a time, all passing; 23
  jobs in 37m40s. No like-for-like baseline, so no speed-up figure.
  **Layman:** Some checks only compile code or scan files; two of them could run side by side without using more of the computer than now.
  Kind: perf.
  Source: user-request-2026-11-15.

- ✅ [RETR-0076] **Make the gate's coverage builds hit the act ccache.**
  Linux-libretro-common-tests builds 850 objects with
  -ftest-coverage -fprofile-arcs (libretro-common/Makefile.test,
  COVERAGE_CFLAGS). ccache 4.14 hashes the working directory for
  -ftest-coverage regardless of CCACHE_NOHASHDIR (man ccache, sloppiness
  gcno_cwd), and each gate checks out under a new LOGDIR, so every
  compile misses. sloppiness=gcno_cwd would make it hit but leave .gcno
  files naming an old checkout, which may break the job's lcov step.
  Likelier fix: check the act source out at a fixed path per lane. Also
  look at samples-gfx-display (80 of 382 hits on a warm run, cause not
  found).
  Check: two runs of act:Linux-libretro-common-tests.yml on one commit;
  the second shows over 90% hits and lcov still passes.
  Shipped 2026-11-21 in 982799c8cf. Cause confirmed: act copies the
  checkout into the job at its host path, which was under each run's
  LOGDIR. The checkout now sits at a fixed path under the gate's tmpdir,
  held by a flock; a second run at once falls back to its LOGDIR and
  says so. Check: Linux-libretro-common-tests twice on one tree, both
  passing (lcov included); the second run's own ccache counters (the
  workflow zeroes them) read 191 hits and 4 misses, 98%, 638 s. The
  850-object figure above was wrong: ccache sees about 195 compiles a
  run. samples-gfx-display's low hit rate was not looked at; file it if
  it shows again.
  **Layman:** The biggest unit-test build in the push check still recompiles from scratch every time, because the cache treats each run's folder as different.
  Kind: perf.
  Source: retr-0073-measurement-2026-11-16.
  Lanes: local-CI.sh.
  Splits-from: RETR-0073.

- ✅ [RETR-0077] **The push gate runs its Windows test programs on the Windows machine, not under Wine here.**
  local-CI.sh's native samples-tasks job runs Linux-samples-tasks.yml's
  Wine steps here (`wine ./cloudsync_commit_test.exe`, bsv_replay_init_test,
  the `RUNNER="timeout 600 wine"` checks, each sourcing
  .github/workflows/scripts/wine-server.sh). The user saw it load the desktop
  on 2026-11-23 and chose the Windows machine (`ssh wintest`) over dropping
  the steps or pushing only when idle.
  Plan: keep building the .exe files here with MinGW; run each Wine step's
  programs on wintest instead, copying in what they read, and fail the job
  on their failure. Other native jobs: check them for `wine` too.
  Blocks the push of df52933153 (RETR-0074), held at the user's choice
  until this lands.
  Built 2026-11-23, de6ea6cd9d on local/fixes-2026-09 (not yet pushed).
  For native workflow steps, `wine`/`wine64` on PATH copy the working
  directory to wintest, run the .exe there with its arguments and the
  step's variables, and return its output and status; `wineserver -p`
  fails, so wine-server.sh starts nothing here. LOCAL_CI_WINE=local
  restores real Wine. Proved: `--worktree samples-tasks` PASS, its nine
  Windows programs in wintest's Prefetch at the run's times. No other
  native job runs Wine. The act workflows using Wine still run it in
  their containers; none of the 13 act jobs the pending push selects
  uses it.
  Pushed 2026-11-23 (982799c8cf..de6ea6cd9d) through the full gate:
  every native and selected act job PASS, no Wine run here.
  **Layman:** The pre-push checks stop running Windows programs under Wine on the desktop, which slows it; they run on the Windows 10 box instead.
  Kind: perf.
  Source: user-request-2026-11-23.

- 📋 [RETR-0091] **pipeline_clocked_test's sync_off shallow lane can fail under host load.**
  Seen once in six full TSan runs of pipeline_clocked_test pinned to
  two CPUs with two busy loops (2026-12-07, RETR-0072's loop): at 32 ms
  shallow, three runs each had short pulls and schedule slips, giving
  "FAIL: shallow did not keep the display schedule in every run" and
  "FAIL: the shallow pipe let a late frame through in every run".
  Likely the same host CPU shortage as RETR-0072; check whether the
  schedstat allowance from c2d130f8f0 applies to this lane.
  **Layman:** Another part of the same audio timing test can fail when the computer is busy.
  Kind: test.
  Source: retr0072-loop-2026-12-07.

- ✅ [RETR-0092] **Upstream PR #20251's fix is already in upstream's code; reduce it to its tests or close it.**
  Upstream's 47f1068b00 clears cur_save_valid on every raw checkpoint
  load, the fix #20251 (e96fe95940) carries; the 2026-12-16 merge took
  upstream's version. #20251's test lane statestream_cur_save is not
  upstream. Rebase #20251 to the tests alone, or close it. With it, reword
  lane_checkpoint's "And an intact one still loads, in place." comment
  (held back from RETR-0087).
  2026-12-22: PR #20251 is reduced to its tests (7cdc68ccde), rebased
  and retitled; it is open upstream. The lane_checkpoint comment is
  reworded in it.
  **Layman:** Upstream fixed the same replay bug its own way, so our pending fix for it needs trimming to just its tests.
  Kind: chore.
  Source: upstream-merge-2026-12-16.
  Lanes: replay.

- 📋 [RETR-0093] **Download marker: take upstream's one-folder read into menu_content_downloads_mark, and rebase PR #19992.**
  Upstream's bf38143786 marks downloaded Content Downloader files from
  one read of the folder (menu_displaylist_mark_downloaded). The
  2026-12-16 merge (1f7fb5812e) kept the fork's
  menu_content_downloads_mark (archives recorded in .downloaded) and
  removed upstream's marker, now unused. Port the one-folder read into
  menu_content_downloads_mark, then rebase #19992, which now conflicts.
  **Layman:** The [#] marker for downloaded files should use upstream's faster check while keeping our fix for extracted archives.
  Kind: chore.
  Source: upstream-merge-2026-12-16.
  Lanes: menu.

- 📋 [RETR-0094] **Gate: reuse a job's pass while the files it reads are unchanged, not only on an identical tree.**
  Measured 2026-12-16 (weekly-merge gate, 1f7fb5812e): 9 jobs in 41 min;
  samples-tasks 4.5, samples-tasks-http 8.5, common-samples codecs 7.7,
  formats 6.2, core 6.9; c89 3, config-fuzz 1.1, linux-i686 1.6,
  headless-i686 1. Every fix commit after a failure reruns all 9.
  Proposal: key a workflow job's pass on its workflow's generated
  on.push.paths list (tools/ci_paths.py), the workflow file and
  local-CI.sh; whole-tree jobs keep the exact-tree key. Never reuse a
  failure. Waiting-on: claude-config (local-gate.md 7.1; asked
  2026-12-16, message 3193).
  2026-12-16: unblocked. claude-config (CFG-0998): the user approved it;
  local-gate.md 7.1 now allows a job to reuse its pass when no file it
  reads changed (c533f12). Key: generated paths list + workflow file +
  local-CI.sh + host facts; whole-tree jobs keep the exact-tree key;
  never reuse a failure; print each reused job's run and commit; counts
  as a full run, no ANTS_GATE_SKIPPED. A release push runs every job on
  its exact tree. Build after the 5011f12391 push lands.
  **Layman:** After a small fix, the pre-push check would re-run only the checks that read the changed files, not all of them.
  Kind: perf.
  Source: user-request-2026-12-16.
  Lanes: local-CI.

- 📋 [RETR-0095] **Gate: a retry runs the jobs that failed last time first, and stops at the first failure.**
  A gate after a failed one on the same branch runs the previously
  failed jobs before the rest and stops at the first failure; a clean
  run still runs everything. On 2026-12-16 a samples-tasks failure was
  reported only after 41 minutes. Independent of the reuse item above.
  **Layman:** When a fix doesn't work, the pre-push check would say so in minutes rather than after the whole run.
  Kind: perf.
  Source: user-request-2026-12-16.
  Lanes: local-CI.

- ✅ [RETR-0096] **Upstream PR: pl_thumbnail_wait_test lane batched fails under TSan or host load.**
  Upstream test (d96bd1e12f) steps task_queue_check() back to back; the
  shared window grants 4 ms per 16.7 ms of wall time, so once a step
  spends it, the rest of the period goes one entry a step: 202-394 steps
  against a bound of 200. Fixed on local/fixes-2026-09 in 41b8f19537
  (a frame apart; TSan 2/6 red before, 10/10 green after). Cut pr/* from
  upstream master, readability review, then ask the user before opening.
  2026-12-16: opened upstream as #20337 (pr/thumbnail-wait-frame-steps,
  45a1736739). Pre-PR readability lane: two findings on the PR's lines
  (what step count to expect, why the 1000-step cap) fixed in the PR's
  comment; one on upstream's existing name stub_thumbnails_resolve left
  out of scope. Lane record in
  docs/private/reviews/2026-12-16-findings/. The fork's 41b8f19537 has
  the older comment; the next upstream merge brings the PR's.
  2026-12-22: #20337 merged upstream on 2026-12-18; the review
  lane record is removed (git history keeps it).
  **Layman:** A new upstream test fails at random on busy or slow builds; our fix makes it reliable for libretro's CI too.
  Kind: fix.
  Source: user-request-2026-12-16.
  Lanes: tasks, upstream.

- ✅ [RETR-0097] **Upstream link failure: video_processor_v4l2 with libv4l-dev in Linux-menu-media's C89 build.**
  With libv4l-dev installed, Linux-menu-media.yml's audio-track-menus
  'Build shipping frontend' (./configure ... then make C89_BUILD=1) fails to
  link: video_processor_v4l2.o, undefined retro_eventcount_commit_wait and
  cancel_wait (522f0e632f, 2026-12-13, made the core wait on an
  eventcount). Seen on upstream a926566e09 and on 5be8fc9195. GitHub's run
  installs no libv4l-dev, so it never builds this. The act image now
  leaves libv4l-dev out (c72d424559). Find which retro_eventcount.c
  branch drops the two functions in this build; if upstream's, open a PR.
  2026-12-22: fixed upstream by 18f986cfcb (2026-12-16), so no PR.
  Makefile.common linked retro_eventcount.o only with HAVE_THREADS; it
  now links it for the video processor's ALSA capture without threads
  too. The merge 9441507438 brings it, and audio-track-menus, which now
  configures ALSA and V4L2 itself, passes on that merge.
  **Layman:** Upstream's video-capture core fails to build in one configuration; find why, and offer libretro a fix if it is theirs.
  Kind: investigate.
  Source: gate-2026-12-16.
  Lanes: build, upstream.

### Spec-needed

These look intentional but lack a documented contract. Each was a candidate for a reactive spec under `docs/private/specs/` before the cluster closed.

✅ **Cluster closed 2026-04-27** — all twelve spec-needed items have either a code fix (S1, S2, S3, S5, S6, S7, S8, S10, S11, S12), a per-file static-analyser suppression (S4, S12), or a project-policy class suppression (S9 — canonical free-on-fail-label pattern, suppressed in `aggregate.py` and documented in `docs/private/AUDIT-POLICY.md`). Spec at [`docs/private/specs/2026-04-27-audit-spec-needed-cluster.md`](specs/2026-04-27-audit-spec-needed-cluster.md). External research verified Wayland `wl_touch` `id` is uncapped (per `wayland.xml` v10) and XInput `XUSER_MAX_COUNT = 4` is fixed across all XInput versions (per Microsoft Win32 docs).

- ✅ [RETR-S0014] **S5 — `input_key_pressed()` public-API-or-delete decision.**
  `input/input_driver.c:5433-5476`. _(Fixed `233568bfe0` Bundle 34 — option A: declared public API in `input_driver.h:1097` with Doxygen comment, hardened entry with `if (key < 0 || key >= RARCH_BIND_LIST_END) return false`, simplified inner branch. The unbounded `input_config_binds[0][key]` joypad-fallback read at line 5443 is now unreachable for OOB key.)_
  User decision 2026-10-22: the public-API claim is dropped from
  input_key_pressed's comments (local/fixes-2026-09 4fb8369668);
  nothing in the tree or upstream calls it. The function and its
  range check stay. Readability review 2026-10-21, L5.
  Kind: implement.

- ✅ [RETR-S0015] **S2 — `MENU_LIST_GET` / `MENU_LIST_GET_SELECTION` macro contract.**
  `menu/menu_driver.h:72-78` plus 26 unguarded callers (16 caught by the initial sweep + 5 caught by `/debt-sweep` follow-up + 5 caught by Bundle 55 cppcheck re-run) across `menu/cbs/menu_cbs_right.c:223`, `menu_cbs_sublabel.c:1946`, ozone (11 sites), xmb (12 sites), materialui (1 site). _(Fixed `335bb31cf9` (initial sweep) + `382ee9f83f` (debt-sweep follow-up) + `3537f96a38` (Bundle 55 cppcheck re-run) — option A: macro stays NULL-safe (returns NULL when `list` is NULL), all unguarded `->size`/`->list[]` derefs swept to use a NULL guard. Where the site also assigned `selection_buf = MENU_LIST_GET_SELECTION(...)`, lifted that assignment above the size deref and used the local pointer for the guard. Plus a contract comment near the macro definition naming the audit/indie-review evidence (clang-analyzer C1 path-sensitive proof) so future maintainers don't re-introduce the unguarded pattern. The Bundle 55 catches were sites that also extend the contract to `menu_stack` (the other macro the contract covers — `ozone.c:4767` `ozone_change_tab`, `materialui.c:10050` `materialui_preswitch_tabs`) plus three `selection_buf->list[idx].userdata` derefs (`ozone.c:8009/11770`, `xmb.c:1626`) that the Bundle 34/36 grep didn't key on (it keyed on `->size`). Cluster cleared to zero post-fix on cppcheck.)_
  Kind: implement.

- ✅ [RETR-S0016] **S11 — `identicalInnerCondition` policy.**
  `audio/audio_driver.c:447`, `audio/drivers/dsound.c:452`, `audio/drivers/openal.c:129`, `cheat_manager.c:1820+1873`, `tasks/task_content.c:609`, `menu/menu_driver.c:4647`, `camera/camera_driver.c:155`. _(Fixed `9ddc80cb84` Bundle 34 — option B: copy-paste residue, strip. Driver tables (`audio_drivers[]`, `menu_ctx_drivers[]`, `camera_drivers[]`) are const-qualified static arrays; the inner NULL re-check inside their enumeration loops is dead code. Same for the dsound/openal `if (list->elems)` inside an outer `if (list && list->elems)`. cheat_manager's two CHEAT_MATCH_ACTION_TYPE_DELETE arms had redundant inner `if (bits < 8) / else` where the outer branch already pinned `bits` — kept only the live branch in each arm. task_content.c:609 is a confirmed FP, not a strip — the trailing-slash strip can null `*dir` if dir == "/", so the second `if (*dir)` is load-bearing; marked with inline `cppcheck-suppress` and a comment naming the side effect.)_
  Kind: implement.

- ✅ [RETR-S0017] **S1 — `(1 << 31)` signed-overflow flag enums.**
  `runloop.h:96-130` (32 enum sites), `input/input_driver.c:1922-2061` (turbo + hold sweep), `menu/cbs/menu_cbs_sublabel.c:1880`, `network/netplay/netplay_frontend.c` (35+ sites). _(Fixed `d6bbeeab55` Bundle 34 — mechanical rewrite to `1u << N`. Plus `input/input_types.h` `turbo_pressed[MAX_USERS]` and `hold_pressed[MAX_USERS]` switched from `int32_t` to `uint32_t` since the sign bit was used as the "turbo active" sentinel — UB once `(1 << 31)` was computed on a signed operand. The `>= 0` test for "bit 31 clear" became `!(... & (1u << 31))`. The OR-into-field is now well-defined.)_
  Kind: implement.

- ✅ [RETR-S0018] **S10 — `(1 << pad)` runtime shifts.**
  _(Coupled with S1 in commit `d6bbeeab55` Bundle 34. The xdk_joypad / xinput_joypad sites called out by the spec were already addressed by Bundle 31 (the S6+S8 close swept them); Bundle 34 covered the remaining variable-shift sweep across input_driver.c and netplay_frontend.c.)_
  Kind: implement.

- ✅ [RETR-S0019] **S3 — `wayland_common.c` `#ifdef HAVE_LIBDECOR_H` if/else pairing.**
  `gfx/common/wayland_common.c:1031-1090`. _(Fixed `db21ebd07e` Bundle 34 — option A: hoisted the `if (video_monitor_index <= 0)` (auto) vs. `else` (walk-and-pick) split out of the `#ifdef` so the `else` binding is unambiguous regardless of which `if` survives the preprocessor. Libdecor-only logging stays inside an inner `#ifdef` on the auto arm. Behaviour preserved in both build configs — `output_i` starts at 1, so the original non-libdecor `else` walking when `video_monitor_index <= 0` could never have matched anyway.)_
  Kind: implement.

- ✅ [RETR-S0020] **S4 — Build-matrix question for qnx/vivante/xegl context drivers.**
  `gfx/drivers_context/qnx_ctx.c`, `vivante_fbdev_ctx.c`, `xegl_ctx.c:299`. _(Closed `8c3d825be6` Bundle 35 — option 2 from the spec: file-pattern review verified all three are EGL-by-design context drivers (xegl by name; qnx_ctx + vivante_fbdev_ctx use EGL for GLES rendering), and `Makefile.common:1598-1602` confirms `xegl_ctx.o` only links when `HAVE_X11=1 && HAVE_EGL=1` (the other two have no purpose without EGL either). cppcheck flags `vid`/`new_width`/`new_height` as uninitialised because it analyses the source with HAVE_EGL undefined — a configuration the build system never compiles. 10 line-anchored entries added to `.cppcheck-suppress.txt` (xegl: 2, qnx: 4, vivante: 4). `--suppressions-list=.cppcheck-suppress.txt` was already wired into `audit-config.json` from the S12 close. No upstream maintainer answer was needed; the file content + Makefile gating made the call clear.)_
  Kind: implement.

- ✅ [RETR-S0021] **S6 — Bind-index arithmetic invariant unasserted.**
  `menu/cbs/menu_cbs_scan.c:185-188`. _(Fixed `630c7294fd` Bundle 31 — two `_Static_assert`s at file scope above `action_scan_input_desc` pin (1) `MENU_SETTINGS_INPUT_DESC_END − BEGIN == RARCH_ANALOG_BIND_LIST_END * MAX_USERS` (so user_idx stays in [0, MAX_USERS-1]) and (2) `RARCH_ANALOG_BIND_LIST_END <= RARCH_CUSTOM_BIND_LIST_END` (so key stays inside `input_remap_ids`'s inner dim). Spec rationale at `docs/private/specs/2026-04-27-audit-spec-needed-cluster.md`.)_
  Kind: implement.

- ✅ [RETR-S0022] **S7 — Wayland touch-index policy.**
  `input/drivers/wayland_input.c:117`. _(Fixed `e67532e244` Bundle 33 — tightened the `idx <= MAX_TOUCHES` guard at `input_wl_touch_state` to `idx < MAX_TOUCHES`. The shipping caller at line 316 already bounds idx with the correct `<`, and the upstream slot allocator in `wl_touch_handle_down` (`input/common/wayland_common.c:338`) caps the slot below MAX_TOUCHES — so the OOB on the local guard was unreachable through the production call path. Static analysis flagged it anyway because in isolation `<=` permits `wl->touches[MAX_TOUCHES]`. Added a multi-line invariant comment at the call site naming the upstream `wl_touch_handle_down` slot-allocator as the bound owner so a future caller refactor can't silently reintroduce the off-by-one. Spec rationale at `docs/private/specs/2026-04-27-audit-spec-needed-cluster.md`.)_
  Kind: implement.

- ✅ [RETR-S0023] **S8 — XInput controller-port-count invariant.**
  `input/drivers_joypad/xinput_joypad.c:289` + `xdk_joypad.c:300`. _(Fixed `630c7294fd` Bundle 31 — introduced `#define MAX_XINPUT_USERS 4` (matches `XUSER_MAX_COUNT` per Microsoft Win32 XInput docs; fixed across XInput 1.3, 1.4, 9.1.0, UWP) plus `_Static_assert(MAX_XINPUT_USERS <= DEFAULT_MAX_PADS, ...)` so a future `DEFAULT_MAX_PADS` shrink below 4 is a build break. Swept the file: array dims (rumble_states, states, active_port), init/destroy loop bounds, the xuser-mapping range check at line 420 — all `MAX_XINPUT_USERS`. xdk_joypad's `pad < MAX_USERS` against `g_xinput_states[DEFAULT_MAX_PADS]` tightened to `pad < DEFAULT_MAX_PADS`. Spec rationale at `docs/private/specs/2026-04-27-audit-spec-needed-cluster.md`.)_
  Kind: implement.

- ✅ [RETR-S0024] **S9 — semgrep `double-free` cluster (29 sites) is a confirmed FP class.**
  Pattern: success-then-return / fail-label-cleanup. Files: `network/cloud_sync/s3.c`, `tasks/task_database_cue.c`, `gfx/drivers/d3d9cg.c`, `gfx/drivers_font/bitmapfont_*.c`, `tasks/task_save.c`, plus stb / video_shader_parse. _(Closed as project-policy suppression — the canonical pattern is documented in [`docs/private/AUDIT-POLICY.md`](AUDIT-POLICY.md), and `aggregate.py` (KNOWN_FP_RULES) drops the matching findings before triage. The 29 sites are correct as written; refactoring them to a single-cleanup-block idiom would touch well-tested code paths for no behavioural change. The drop rule is permanent — a regression introducing a real double-free in one of the listed files would surface elsewhere (cppcheck / clang-analyzer flow analysis catches the easy cases).)_
  Kind: implement.

- ✅ [RETR-S0025] **S12 — JNI-callback `missingReturn` FPs.**
  `play_feature_delivery/play_feature_delivery.c:117, 187`. _(Fixed `b27a516cf5` Bundle 34 — anchored `.cppcheck-suppress.txt` at repo root with the two `missingReturn:play_feature_delivery/play_feature_delivery.c:117/187` entries plus a comment naming cppcheck 2.20's mis-classification of `JNIEXPORT void JNICALL` functions. Wire-up via `--suppressions-list=.cppcheck-suppress.txt` — added to `audit-config.json` cppcheck flags.)_
  Kind: implement.

### Pending audit re-runs

- ✅ Install `bear` (via your distro package manager), regenerate `compile_commands.json` via `bear -- make -j$(nproc)`, then run clang-tidy + clazy. _(Bundle 61 — `bear` installed; `compile_commands.json` regenerated; first clang-tidy `clang-analyzer-*` pass against the fixes-branch source surfaced 11 findings across 6 files. 8 real bug sites + 2 dead-defensive cleanups + 3 FP NOLINTs landed in `bd9fc145d8`. clazy still pending (Qt frontend opt-in; can rerun against the existing compile_commands.json on demand). The S1 signed-integer-overflow surface was already closed by Bundle 34 — no new sites surfaced by this pass.)_

- ✅ Re-run cppcheck letting `menu/drivers/materialui.c` finish (expect +10-15 items in the S2 pattern). _(Bundle 62 — `9ed75a3d51`. Re-ran with `--max-configs=1 --check-level=exhaustive` per the audit-config `known_issues` workaround; the file completes in ~10 s instead of timing out at default branch-budget. Predicted +10-15 S2-pattern hits did not materialise: the 4 `nullPointer*` raw findings on the audit-branch snapshot (lines 5916, 9659, 10037, 12045) were stale cite-points whose underlying derefs had already been guarded by Bundles 54 + 55 on the fixes branch. Only 3 unrelated actionable sites on the fixes-branch snapshot — fixed in Bundle 62. Pre-existing style/tidy noise surfaced by this run (style fields, integer-division, misleading-indent, unused-includes) tracked under the new ROADMAP entries below.)_

- ✅ [RETR-S0149] **Re-run semgrep with pinned parser.**
  332 parse errors → expect FP-rate reduction on the double-free cluster.
  2026-11-15: re-ran semgrep 1.161.0 (p/security-audit, scope.txt
  excludes) over local/fixes-2026-09 at ff002ee15a. 2450 files scanned,
  74 findings, 641 files with parse errors (114 syntax, the rest partial
  parses), so the newer parser did not cut the parse errors. double-free
  is still the largest cluster (37). Three spot-checked
  (mediacodec_hevc_decoder.c fail label, glsl_rect.h, shader_gl3.c error
  label) are false positives: the rule pairs the frees on the success
  return with the frees under the fail label. The re-run is done; it
  found nothing new to fix. A further pass is only worth it with a
  C-aware double-free rule.
  **Layman:** One code scanner failed to read hundreds of files; re-running it with a fixed version should remove many false alarms.
  Kind: chore.

---

## 🔬 Indie-Review 2026-04-25

8-lane independent multi-agent review of master @ `6ff3332ea2`. Each agent reviewed one subsystem cold (no session context, no test files) against `libretro.h` / inline contract docs / external standards (HTTP/1.1, RFC 7616 digest auth, RFC 8628 device flow, AWS SigV4, RFC 4918 WebDAV).

Lanes: libretro env-callback boundary, configuration triad, driver-pattern meta, task queue, network commands/IPC, cloud sync + cheevos, menu core + 4 drivers, save state + replay + runahead.

Threat model applied to severity calibration: this is a personal fork running on a single-user desktop, but RetroArch ingests untrusted data from many sources — downloaded save states/replays, malicious LAN routers (UPnP), MITM-able HTTPS endpoints (cloud sync, cheevos), and netplay opponents. Items that depend ONLY on the local machine being trustworthy are downgraded; items that depend on remote data being well-formed are kept at raw severity.

**Cross-references** with the audit run above are noted as `(audit Cn/Hn/Sn)`.

### 🔥 Cross-cutting themes (caught by ≥2 independent reviewers)

These are the highest-confidence findings — multiple reviewers coming at the code from different angles all flagged the same root cause.

- ✅ [RETR-S0026] **🔥 No atomic write on disk-save paths.**
  Every "save user data to disk" path opens the destination directly with truncating-write mode. Power loss / OOM kill / `kill -9` mid-save = file corrupt and previous save gone. _(Bundle 2 — partially fixed in `403106af54` on `local/fixes-2026-04`.)_
  - ✅ `tasks/task_save.c::task_save_handler` (save state)
  - ✅ `tasks/task_save.c::content_auto_save_state` (auto save at unload)
  - ✅ `tasks/task_save.c::content_ram_state_to_file` (RAM-state-to-file)
  - ✅ `disk_index_file.c::disk_index_file_save` (disc index — multi-disc games revert to disc 1)
  - 📋 `input/bsv/bsvmovie.c:759-797` (BSV replay checkpoint — different shape: writes in-place to active replay stream rather than producing a complete-file destination, so tmp+rename idiom doesn't apply; needs per-event framing/checksumming instead)
  - 🔄 `libretro-common/file/config_file.c:1410-1432` (every cfg save) — vendored upstream, can't patch locally
  - ✅ `network/cloud_sync/{google_drive,webdav,s3}.c` (every downloaded synced file). _(Bundle 52 — fixed `b510d9d654` on `local/fixes-2026-04`. Same tmp+rename idiom as Bundle 2 applied to all three cloud-sync `read_cb` paths: open `<file>.tmp` in WRITE mode, write the body, close, then `filestream_delete(dest); filestream_rename(tmp, dest)`; on partial-write/open/rename failure `filestream_delete(tmp_path); success=false`. Reopen `dest` in READ mode for the caller's MD5-and-close cycle. Behavior change in failure paths: previously a partial write or failed local open silently returned `success=true, file=NULL` (the "remote-doesn't-have-file" contract), so the manifest skipped the file next sync; now those paths report `success=false`, causing a refetch on the next sync. Combined with the Content-Length verification already in place (line 219), this closes the cross-cutting "downloaded synced file gets silently truncated/corrupted" failure mode.)_
  - **The pattern applied:** open at `<path>.tmp`; on success `filestream_delete(dest); filestream_rename(tmp, dest)`; on failure `filestream_delete(tmp)`. POSIX `rename(2)` is atomic over an existing file on the same filesystem.
  2026-09-26 (d605dc0148, local/fixes-2026-09): save.c
  content_save_ram_file (SRAM, which this list never named) now writes via
  <path>.tmp. The three task_save.c sites share content_replace_file, which
  renames first and keeps the .tmp if the fallback rename fails; the old
  delete-then-rename could lose both copies. Still open: bsvmovie.c replay
  checkpoints and the vendored config_file.c save.
  2026-10-20, closed. config_file.c is done: upstream config_file_write
  (now in libretro-common/file/config_file_io.c) dumps to <path>.tmp and
  renames over the target only after a clean write (b867454de3 and
  d20c1a344e), and the fork's copy on local/fixes-2026-09 carries it.
  bsvmovie.c is not taken: the replay is a live stream, seeked, rewritten
  and truncated in place by rewind and state loads, so tmp+rename does not
  fit. A crash leaves a torn tail, and bsv_movie_read_next_events ends
  playback on every short read, so the frames before the tear still play
  (read in code, not run). Framing or checksums would change the replay
  format and break compatibility with upstream replays; not a fork-only
  change.
  **Layman:** Saving to disk can leave a half-written, corrupt file if the app crashes mid-save; writes should go to a temporary file and swap in.
  Kind: fix.

- ✅ [RETR-S0027] **🔥 Buffer-overflow class in malicious save-state / replay parsing.**
  _(Bundle 3 — fixed in `1f59d9d31d` on `local/fixes-2026-04`.)_
  - ✅ `tasks/task_save.c::content_load_rastate1` — added bounds check on `block_size` against remaining buffer (rejects truncated headers, oversize blocks, and alignment-arithmetic overflow); switched the byte-shift assembly to `((uint32_t)input[N]) << shift` to remove signed-int promotion UB.
  - ✅ `input/bsv/bsvmovie.c::bsv_movie_read_next_events` — capacity-check `key_event_count` against `ARRAY_SIZE(key_events)` and `input_event_count` against `ARRAY_SIZE(input_events)` before each read loop.
  - ✅ `input/bsv/bsvmovie.c::replay_set_serialized_data` — reject `loaded_len < REPLAY_HEADER_LEN_BYTES` before any `intfstream_seek` / `intfstream_write` picks it up. Negative values were the worst case (cast to huge `size_t`).
  - **Threat is real** — RetroArch users routinely load save states and replays shared online. The corresponding clang-tidy CRITICALs (security.ArrayBound on driver-array iteration, runahead heap OOB) remain on the roadmap.
  Kind: implement.

- ✅ [RETR-S0028] **🔥 `task_http`-class UAF pattern at the caller layer.**
  _(Bundle 7 — fixed in `de0c6000c8` on `local/fixes-2026-04`.)_
  - ✅ `tasks/task_core_updater.c::cb_http_task_core_updater_get_list` and `::cb_http_task_core_updater_download` — these were the real ASan-detectable UAFs: the outer handlers call `task_get_flags` / `task_get_progress` on the inner `http_task` pointer after the queue has freed it. Fix: NULL the pointer in the cb before flipping the COMPLETE flag the outer handler waits on.
  - ✅ `tasks/task_pl_thumbnail_download.c::cb_http_task_download_pl_thumbnail` — same pattern, no actual deref in shipping code (only NULL-test of stale pointer, strictly UB but practically harmless), plugged for consistency.
  Kind: implement.

- ✅ [RETR-S0029] **🔥 Path traversal via attacker-supplied cloud-sync manifest.**
  `tasks/task_cloudsync.c:640` `strchr(key, '/') + 1` flagged by audit, tasks-lane reviewer, and cloud-sync reviewer. Compromised or hostile sync server can write `../../../home/user/.bashrc` into the user's machine. _(Bundle 50 — duplicate cross-reference of the audit-section ✅ entry above (line ~93). Fix landed in `18b55ec71a` Bundle 12 — `task_cloudsync.c::task_cloud_sync_fetch_server_file` now (1) captures `slash = strchr(key, '/')` first and treats `path = NULL` (no slash), empty, leading-slash, or `..`-containing as malformed; (2) short-circuits with `RARCH_WARN`, manifest-update via `task_cloud_sync_add_to_updated_manifest`, and `sync_state->failures = true`. Verified in current code at `task_cloudsync.c:644-658`. Closes both the original NULL+1 UB and the path-traversal escape via `fill_pathname_join_special`. The cross-cutting cluster entry was the indie-review listing of the audit-section finding from a different reviewer angle; reconciled here for index hygiene — same shape as the Bundle 49 `cheevos` reconciliation.)_
  Kind: implement.

### 🔒 Tier 1 — ship-this-week security/data-loss blockers

These are exploitable now and have concrete reproducers.

- ✅ [RETR-S0030] **CRITICAL — TLS certificate verification effectively disabled.**
  `libretro-common/net/net_socket_ssl_mbed.c:199` uses `MBEDTLS_SSL_VERIFY_OPTIONAL`; the verify result is logged into a buffer and discarded — connection proceeds against any cert including self-signed. **Every** HTTPS request in cloud sync (Google Drive OAuth + Drive API, S3 SigV4 signing, WebDAVS), cheevos (RetroAchievements API), and online updater is un-authenticated. On hostile WiFi, an MITM captures Google OAuth refresh tokens, AWS secret access keys, and RA credentials. Vendored — fix must go upstream first; a temporary RA-side opt-out with a giant warning would be acceptable. (Not in audit; indie-review only.) _(Spec drafted 2026-04-27 → [`docs/private/specs/2026-04-27-tls-verification-opt-in-design.md`](specs/2026-04-27-tls-verification-opt-in-design.md). Three-mode design (REQUIRED default / OPTIONAL bridging / DISABLED with consent dialog), advanced-tier UI, vendored fix paired with upstream PR. ~2-3 days RA-side; phase 1 alone closes the indie-review concern.)_
  Progress (2026-07-01, Bundle 87 / fixes `436928da68`): secure core landed
  on `local/fixes-2026-04`. The indie-review CRITICAL is closed for the
  mbedtls backend this fork builds — `net_socket_ssl_mbed.c` now defaults to
  `MBEDTLS_SSL_VERIFY_REQUIRED` and fails closed (handshake returns
  non-zero, `ssl_socket_connect` returns -1) with a logged reason; OPTIONAL
  soft-fails + warns and proceeds; DISABLED skips verification + warns on
  every connect. New `tls_verify_mode` setting (RA enum
  `network/tls_config.h`; persisted `uints.tls_verify_mode`; Settings →
  Network → Advanced, `SD_FLAG_ADVANCED`), applied live via
  `general_write_handler` and once at startup in `retroarch_main_init`.
  Vendoring-clean log surface: weak `ssl_socket_log_verify_fail/_disabled`
  no-op hooks in the backend, RA-side `RARCH_ERR/WARN` overrides in new
  `network/tls_log.c` (griffin-wired). BearSSL already fails closed (its
  native behaviour) — given a minimal `set_verify_mode` so it links; its
  OPTIONAL/DISABLED opt-out (permissive vtable) is deferred and it keeps
  verifying regardless (fail-safe). 16 files, +212/-3; `make -j retroarch`
  clean, boots 1.22.2, config key + UI strings verified. Deviations from
  spec (documented inline): `volatile unsigned` instead of C11 atomics
  (single aligned word, next-connection semantics; keeps the vendored file
  C89-clean); REQUIRED-failure logging moved to the reachable
  handshake-failure path (the spec's line-220 REQUIRED branch is dead code —
  its own cold-eyes nit #1). Still open, deferred as non-security-core:
  one-time consent dialog on selecting Disabled (D3), on-screen toast +
  upgrade release-note popup (Phase 4), BearSSL permissive-vtable opt-out,
  libcheck suites under `libretro-common/test/net/`, and the upstream
  libretro-common PR (Phase 5). Bullet stays 🚧 until those land; the
  exploitable MITM hole itself is closed on this build.
  Resolved (2026-10-01): the hole is closed. mbedtls verifies by default
  and fails closed (436928da68); upstream merged it as #19626 and the
  reload fix as #19648, kept by the fork in 4019de3b24. BearSSL always
  verifies. The remaining extras moved to RETR-0014.
  **Layman:** Secure web connections don't properly check the server's identity, so a network attacker could impersonate a download server.
  Kind: security.

- ✅ [RETR-S0031] **CRITICAL — Network command socket binds 0.0.0.0 unauthenticated.**
  `command.c:257-258`. _(Fixed `8aedb937f1` — bind hardcoded to `127.0.0.1`. Cross-host IPC users should prefer SSH local-forward; a setting-driven opt-out is roadmapped but intentionally unwired so the safe default ships universally.)_
  Kind: implement.

- ✅ [RETR-S0032] **CRITICAL — `command_write_ram` heap-write OOB driven from the wire.**
  `command.c:970-990`. _(Fixed `8aedb937f1` — capped the write loop at 4096 bytes via `COMMAND_WRITE_RAM_MAX_BYTES`. Threading the actual descriptor length through `rcheevos_patch_address` is a deeper API change; this cap is generous for cheat-poke use and prevents arbitrary heap-write past the descriptor.)_
  Kind: implement.

- ✅ [RETR-S0033] **CRITICAL — `natt_parse_desc_node` NULL-deref + inverted recursion on hostile UPnP response.**
  `network/natt.c:268-318`. _(Fixed `9953abc994` — same fix as the audit C1 entry above.)_
  Kind: implement.

- ✅ [RETR-S0034] **CRITICAL — Use of uninitialized stack memory in `webdav_ensure_dir`.**
  `webdav.c:700-713`. _(Fixed `18b55ec71a` — `memset(&data, 0, sizeof(data))` before `data.status = 200`. Same commit also NULL-checks the `webdav_mkdir_state_t` malloc and calls `cb(false, ...)` on OOM rather than dereffing NULL on the next line.)_
  Kind: implement.

- ✅ [RETR-S0035] **HIGH — Netplay password salt is `time(NULL)`-seeded LCG; password compare is non-constant-time.**
  `network/netplay/netplay_frontend.c`. _(Fixed `d973d6cc0c` — `netplay_secure_random_bytes()` helper added next to the existing `simple_rand` block: BCryptGenRandom on Windows (`#pragma comment(lib, "bcrypt")` + `<bcrypt.h>`), `arc4random_buf` on macOS/BSD, glibc-2.25+ `getrandom(2)` (looped on EINTR) on Linux, `/dev/urandom` POSIX fallback. Salt path now reads 4 bytes from CSPRNG; LCG remains as a deeper fallback for platforms with none of the above sources, but its seed is now `cpu_features_get_time_usec() ^ (uintptr_t)connection` instead of bare `time(NULL)`. `netplay_constant_time_eq()` (XOR-accumulate then zero-test, `volatile` read cues) replaces `memcmp` at both verify sites.)_
  Kind: implement.

- ✅ [RETR-S0036] **HIGH — WebDAV digest parser unbounded walks + hardcoded cnonce.**
  `webdav.c:174-280`. _(Fixed `2386e898d4` — factored the `field=<terminator>` pattern into `webdav_parse_quoted_value` which checks `strchr` first, NULL-checks the malloc, and advances ptr only on success (used by realm/nonce/opaque/algo-with-comma; algo-no-comma branch NULL-checks `strdup`). Fixed the `while (*ptr != ',' && *ptr != ',')` typo to `*ptr != ',' && *ptr != '\0'`; guarded the surrounding `ptr++`-past-NUL sites with `if (*ptr) ptr++;`. Replaced the hardcoded cnonce with `webdav_create_cnonce` mixing `time(NULL) | clock() | (uintptr_t)&local | nc` through MD5 to 32 hex chars (not a CSPRNG — libretro-common doesn't wrap one yet — but stops the wire-only replay attack the digest scheme is meant to defend). Added a `parse_fail:` label that calls `webdav_cleanup_digest()` so any partially-populated state is freed on early failure. cnonce is now malloc'd; `webdav_cleanup_digest` frees it.)_
  Kind: implement.

- ✅ [RETR-S0037] **HIGH — Plaintext credentials in world-readable `retroarch.cfg`.**
  `configuration.c:1629, 1634, 1637-1639, 1649, 1722, 1749-1750`: WebDAV password, AWS secret access key, YouTube/Twitch/Facebook stream keys, SMB password, kiosk-mode password, netplay password. Saved as `key = "value"` to a file with default umask (0644). Plus the Google Drive **refresh token** is stored plaintext per `google_drive.c`. _(Bundle 4 — `chmod 0600` mitigation landed in `8aedb937f1`. Secrets-file split + OS-keyring integration still open.)_ Mitigation tier:
  1. `chmod 0600` after `config_file_write` succeeds (one-line, ships immediately)
  2. Move secrets to a separate `retroarch.secrets` file in `~/.local/share/retroarch/secrets/` (longer)
  3. OS-keyring integration via libsecret/Win32 DPAPI/Keychain (longest)
  Resolved (2026-10-01): tiers 1 and 2 are done. retroarch.cfg is chmod
  0600 (8aedb937f1), and since the upstream sync every key the item
  listed, Google Drive's refresh token included, is written to
  retroarch-keychain.cfg and stripped from retroarch.cfg
  (config_sensitive_keys, config_save_credentials). Read from the code,
  not run live. Tier 3, the OS password store, moved to RETR-0015.
  **Layman:** Account passwords are saved in plain text in a settings file other users on the machine can read.
  Kind: security.

- ✅ [RETR-S0038] **HIGH — `command_read_ram` / `command_read_memory` integer-overflow + missing NULL-check on malloc.**
  `command.c:929-968` and `:1187-1195`. _(Fixed `8aedb937f1` — capped `nbytes <= COMMAND_READ_NBYTES_MAX` (16 KiB) before the multiplication can wrap, plus NULL-check on each malloc.)_
  Kind: implement.

- 🚫 [RETR-S0152] **HIGH — Heap-buffer-overflow class in HTTP failure loggers.**
  _(Verified resolved-stale 2026-04-25 while triaging Bundle 16. Current `s3_log_http_failure` (s3.c:788-799) uses the safe `%.*s` length-bounded printf form, with an explicit comment documenting why `data->data[data->len]=0` is a one-byte heap overflow. The reviewer's reference to s3.c:1633-1640 is also safe in current code: the multipart-initiate path malloc's `data->len + 1`, memcpy's `data->len` bytes, and writes the terminator on the **newly-allocated** buffer (`response_xml[data->len] = '\0'`), not on `data->data`. A `net_http_data_to_cstring` helper would still be valuable defence-in-depth (the antipattern is easy to re-introduce) but no concrete site to fix today.)_
  Kind: implement.

- ✅ [RETR-0014] **TLS — finish RETR-S0030's extras: warning on Disabled, BearSSL opt-out, tests.**
  Split from RETR-S0030 on 2026-10-01, whose security hole is closed.
  What its spec (docs/private/specs/2026-04-27-tls-verification-opt-in-design.md)
  still lists:
  - A one-time consent dialog when the user picks Disabled (spec D3).
  - An on-screen notice and an upgrade note (spec Phase 4).
  - BearSSL ignores Optional and Disabled and always verifies
    (net_socket_ssl_bear.c). Safe, but the setting does nothing there.
  - libcheck tests under libretro-common/test/net/.
  libretro-common is vendored, so the BearSSL change and the tests go
  upstream (docs/private/upstream-prs/README.md, Candidates).
  Resolved 2026-10-05, re-scoped with the user. Upstream had moved on:
  the default TLS client is now upstream's built-in one, which honours
  all three modes; BearSSL is an opt-in system library, no longer
  bundled; and samples/network/tls_retro/local_server_test.sh tests
  Required and Optional. So the BearSSL opt-out, the libcheck tests and
  the upgrade popup are dropped as covered or no longer worth it, and
  the consent dialog is dropped because RetroArch has no Yes/No modal.
  Built: a once-per-session on-screen notice for a refused certificate
  and for Disabled mode, in network/tls_log.c. Fork dd9de469f0;
  upstream PR #19712 (pr/tls-verify-notices, 5f8d278ce4). Tested
  headless against a local self-signed server: Required shows the
  notice once over four failures, Disabled once, Optional none.
  **Layman:** Small extras for the secure-connection setting: a warning before turning checks off, and tests.
  Kind: enhancement.
  Source: split from RETR-S0030 2026-10-01.
  Lanes: network.

- 💭 [RETR-0015] **CREDENTIALS — keep passwords in the OS password store instead of a file.**
  Split from RETR-S0037 on 2026-10-01 (its tier 3). Secrets now live in
  retroarch-keychain.cfg, made owner-only by path_set_private
  (configuration.c, config_save_credentials). An OS store (libsecret,
  Windows DPAPI, macOS Keychain) would also keep them from other programs
  running as the same user. Needs a design: three platform backends and a
  fallback for consoles. Upstream's choice; best raised there first.
  **Layman:** Passwords could go in the computer's own password vault rather than a private settings file.
  Kind: security.
  Source: split from RETR-S0037 2026-10-01.
  Lanes: config, security.

### 🛡 Tier 2 — hardening sweep (correctness, not exploitability)

- ✅ [RETR-S0039] **HIGH — `find_change` / `find_same` unbounded walk in rewind compressor.**
  _(Fixed `088289d088` — added `max` parameter to both helpers; SSE2 path checks `a128 + 1 <= a_end` per chunk and falls through to a scalar tail; scalar / `NO_UNALIGNED_MEM` paths gain `a < a_end` guards on every walk loop. Caller passes `num16s` (the remaining unconsumed u16 count). Outer-caller's `if (skip >= num16s) break` still works correctly since the bounded helpers return at most `num16s`.)_
  Kind: implement.

- ✅ [RETR-S0040] **HIGH — `bsv_movie_load_checkpoint` malloc-fail invariant break.**
  _(Fixed `bcb1ad483c` — reordered to malloc first, commit `cur_save_size` only on success. OOM now aborts the checkpoint cleanly via the existing `exit:` label and sets `BSV_FLAG_MOVIE_END`.)_
  Kind: implement.

- ✅ [RETR-S0041] **HIGH — Configuration zombie settings.**
  `game_ai_override_p1`, `game_ai_override_p2`, `game_ai_show_debug`. _(Fixed `9bf01aabdb` — added three `SETTING_BOOL` lines under the existing `#ifdef HAVE_GAME_AI` block. Toggling in the menu now persists across restart.)_
  Kind: implement.

- 🚫 [RETR-S0153] **HIGH — Configuration save: no lock on settings_t while iterating.**
  _(Verified non-bug — investigated 2026-04-25 while preparing Bundle 12. The autoconfig worker thread (`input_autoconfigure_connect_handler`) only mutates the per-task `autoconfig_handle`; all settings_t writes (including `input_joypad_index[]`, `input_config_set_device_*`, and the `input_autoconf_binds` table) happen in `cb_input_autoconfigure_connect` — the **callback**, dispatched from `retro_task_internal_gather` on the main thread. `config_save_file` is also main-thread (called from menu/CLI). Both paths are serialized by the main loop; no race is possible. Roadmap entry stayed open from a previous static-analysis pattern match that didn't track callback-vs-handler dispatch.)_
  Kind: implement.

- ✅ [RETR-S0042] **HIGH — `rgui_show_start_screen` triad mismatch.**
  _(Fixed `9bf01aabdb` — `SETTING_BOOL` line now uses `default_enable=true, default=DEFAULT_MENU_SHOW_START_SCREEN`. The bespoke "force-write in minimal mode" workaround at the saver site was deleted -- both load and save paths now agree without needing the override.)_
  Kind: implement.

- 🚫 [RETR-S0043] **HIGH — Menu drivers gate setting registration by current driver and never refresh on driver swap.**
  `menu/menu_setting.c:18806, 19016, 19308, 19552, 19833, 20330, 20533, 20804, 20857, 20990` all use `string_is_equal(menu_ident, "xmb")` style gating. After the user changes menu driver mid-session, the setting tree stays from the original driver until restart — XMB-only, ozone-only, materialui-only settings vanish from the UI. Either rebuild the tree on swap or move the gating to a display-time predicate. _(Spec drafted 2026-04-27 → [`docs/private/specs/2026-04-27-menu-driver-swap-design.md`](specs/2026-04-27-menu-driver-swap-design.md). Defers to runloop flag + tree rebuild + snapshot-based fallback on init failure; v1 leaves the 20+ gating sites in place and rebuilds the tree against new `menu_driver` value. ~1-2 days.)_
  Dropped (2026-10-01): no longer reproducible since the upstream sync.
  The Menu Driver option only writes the name ("Menu driver to use.
  (Restart required)", msg_hash_us.h); nothing swaps the menu
  mid-session. Every menu init, including a driver reinit, runs
  menu_entries_settings_deinit then menu_entries_init, which rebuilds
  the settings list with menu_setting_new() from the current
  menu_driver string (rarch_menu_init, menu_driver.c). That is the same
  init that picks the driver, so the tree and the driver always match.
  The 2026-04-27 design (live swap via CMD_EVENT_MENU_REINIT) was never
  approved; a live swap would be a new feature, not this fix. Read from
  the code, not run.
  **Layman:** Switching the menu style mid-session leaves some settings missing or stale until the app restarts.
  Kind: fix.

- ✅ [RETR-S0044] **HIGH — Menu init NULL-deref on driver_data.**
  _(Fixed `bcb1ad483c` — wrapped the post-init field writes in an `if (driver_data)` guard. The line 4543 NULL-check now actually does its job.)_
  Kind: implement.

- ✅ [RETR-S0045] **HIGH — Audio init early-return paths leak buffers.**
  _(Fixed `bcb1ad483c` — replaced each of the four `return false` paths with `goto error` so the existing `error:` label calls `audio_driver_deinit()` and reclaims the rewind / out_conv / audio_buf allocations.)_
  Kind: implement.

- ✅ [RETR-S0046] **HIGH — `task_screenshot` task_init NULL-deref.**
  _(Fixed `9f7b59bcc1` — added NULL-guard that frees the state buffer + state struct before returning false on OOM, matching the existing fail-path cleanup pattern.)_
  Kind: implement.

- ✅ [RETR-S0047] **HIGH — `task_overlay_handler` leaks loader allocations on `data` calloc OOM.**
  _(Fixed `9f7b59bcc1` — promoted the OOM failure to `RETRO_TASK_FLG_CANCELLED` before returning. `task_overlay_free` then reclaims `overlay_path` / `image_list` / `overlays` via the existing CANCELLED branch.)_
  Kind: implement.

- ✅ [RETR-S0048] **HIGH — libretro env callbacks deref `data` without NULL guard.**
  `runloop.c`. _(Fixed `46855caa12` — added `if (!data) return false;` to all eight cases that dereferenced data: `SET_SUBSYSTEM_INFO` in both dispatchers (system-info probe + main runloop), `SET_VARIABLES`, `SET_MESSAGE`, `SET_MESSAGE_EXT` (caught while in the file — same class), `SET_INPUT_DESCRIPTORS`, `SET_FRAME_TIME_CALLBACK`, `SET_CONTROLLER_INFO`, `GET_LANGUAGE`. Pure NULL guard; no behavioural change on the well-formed-data path.)_
  Kind: implement.

- ✅ [RETR-S0049] **HIGH — `RETRO_ENVIRONMENT_GET_LANGUAGE` returns true with `*data` unwritten when `HAVE_LANGEXTRA` is undefined.**
  `runloop.c:1977-1985`. _(Fixed `46855caa12` — `#else *(unsigned*)data = RETRO_LANGUAGE_ENGLISH;` so cores get a defined value rather than reading uninitialised stack. Bundled with the NULL-guard sweep above since same case body.)_
  Kind: implement.

- ✅ [RETR-S0050] **MEDIUM — Cloud sync no Content-Length verification.**
  `webdav.c::webdav_read_cb`, `google_drive.c::gdrive_read_download_cb`, `s3.c::s3_read_cb`. _(Fixed `c2818d5cfd` — added a per-driver `*_verify_content_length` helper that walks `data->headers`, parses `Content-Length`, and compares against `data->len`; `Transfer-Encoding: chunked` is accepted because net_http.c already requires a complete zero-length chunk to clear `P_BODY_CHUNKLEN`. Anything else is rejected (T_FULL responses are silently truncated by net_http.c on connection close, so a mid-stream drop would otherwise look like a "successful" 200 with a partial body and corrupt the local save when combined with the no-atomic-rename pattern in cross-cutting #1). Failed verification flips `success` to false so the caller sees "remote error" rather than the success=true,file=NULL "remote-doesn't-have-file" 404 contract.)_
  Kind: implement.

- ✅ [RETR-S0051] **MEDIUM — WebDAV 404 response body written to local file.**
  `webdav.c::webdav_read_cb`. _(Fixed `72b2a839f8` — added `data->status != 404` guard around the `filestream_write` block. 404 still completes the cb with `success=true` per the cloud-sync contract (remote-doesn't-have-this-file means "nothing to sync"), but no longer overwrites the local save with the server's HTML error body.)_
  Kind: implement.

- ✅ [RETR-S0052] **MEDIUM — `s3_url_encode` doesn't encode `?` `&` `=` for path components.**
  `s3.c:419-441`. _(Fixed `e3d7394951` — removed `?`/`&`/`=` from the unreserved set; only `/` (path-segment delimiter) plus the RFC 3986 unreserved chars stay literal. The function is path-only — query strings go through `s3_url_encode_query_value`. Stops object keys with literal `?` from being mis-parsed as path/query boundary by `s3_build_canonical_uri_from_url`.)_
  Kind: implement.

- ✅ [RETR-S0053] **MEDIUM — `s3_canonicalize_query_string` returns input verbatim.**
  `s3.c:445-459`. _(Fixed `e3d7394951` — implemented per AWS SigV4 spec: tokenise on `&`, `qsort` by `strcmp` (the '=' / value acts as natural tiebreaker since callers pre-encode names and values), re-join with `&`. The previous TODO worked by accident because every existing caller passed already-alphabetical parameters; the next caller to pass two parameters out of order would have produced silent SigV4 mismatch / HTTP 403.)_
  Kind: implement.

- ✅ [RETR-S0054] **MEDIUM — `s3_update` reads entire file into RAM.**
  `s3.c:1838`. 5GB save state on a console with 256MB → OOM. Even on desktop: GB-scale uploads block the loop. _(Phase 1 fixed `c3ebdb11e4` Bundle 32 — `cloud_sync_max_upload_mb` setting (default 2048 MiB matches AWS S3 single-PUT ceiling, 0 = unlimited) with cap check at the `cloud_sync_update` dispatch layer (one site, serves s3 + webdav + google_drive). Closes the OOM reachability; an unbounded `malloc(file_size)` is no longer reachable from the cloud_sync entry. Phases 2-4 (streaming SHA-256, pull-callback HTTP body, multipart audit) per [the spec](specs/2026-04-27-cloud-sync-streaming-upload-design.md) remain pending — they're throughput optimisations, not correctness fixes, and are independently shippable.)_
  Kind: implement.

- ✅ [RETR-S0055] **MEDIUM — Netplay LAN-discovery memory exhaustion.**
  `network/netplay/netplay_frontend.c:386-402`. _(Fixed `9ed554ae3b` — `DISCOVERY_HOSTS_MAX = 256` defined next to the discovery magics; the size-equals-allocated grow branch now `continue`s past the cap rather than realloc'ing further. 256 chosen as well above any realistic LAN-game roster and well below the realloc-failure cliff on memory-constrained targets. Hostile shared-WiFi peer can no longer drive `discovered_hosts.allocated` unbounded with forged RANS responses.)_
  Kind: implement.

- ✅ [RETR-S0056] **MEDIUM — `task_database_cue` allocates from attacker-controlled CUE size.**
  `tasks/task_database_cue.c:1518-1523`. _(Fixed `9ed554ae3b` — three guards added in the in-memory branch of `intfstream_file_get_serial`: reject `size <= 0` (was producing a `(size_t)`-cast wrap to huge alloc on negative CUE values), reject `offset > file_size` up front (would have silently short-read), and clamp `size = MIN(file_size - offset, 64 MiB)`. The 64 MiB ceiling is well above what `intfstream_get_serial` actually inspects (volume descriptor at 32 KiB plus magic-byte windows in the first MB) and well below the OOM-killer threshold on 256 MB-class consoles.)_
  Kind: implement.

- ✅ [RETR-S0057] **MEDIUM — Heap overflow waiting in `configuration.c` static pools.**
  _(Fixed `9bf01aabdb` — added `assert(count <= SETTINGS_*_COUNT_MAX)` at the exit of every `populate_settings_*` function (bool/int/uint/float/size/array/path). The 514th `SETTING_BOOL` now produces an immediate assert in debug builds; release builds compile out the check but the invariant is documented in code.)_
  2026-10-22: the asserts this item added checked the count only after
  the rows were written, and were compiled out under NDEBUG
  (review-code 2026-10-21 lane 5, F1). Replaced in 4fb733fb48:
  GENERAL_SETTING writes only the rows that fit, and
  config_settings_fit() logs the overflow and keeps them. Measured fill
  on the non-Qt build: bool 413/512, uint 188/320.
  Kind: implement.

- ✅ [RETR-0012] **Run the Vulkan driver under Khronos synchronization validation.**
  Run retroarch with the Vulkan video driver (gfx/drivers/vulkan.c and
  gfx/common/vulkan_common.c) under the Khronos validation layer with
  VK_VALIDATION_VALIDATE_SYNC=true, across menu, core run, shaders and
  fast-forward. Measured on UT_Ants 2026-09-26: sync validation turned
  50 of 52 device tests red on a real clear/layout race that default
  validation never reported. It did NOT catch every barrier gap; that
  project's missing compute barriers were found only by a cold read.
  File each reported hazard as its own fix item.
  Done 2026-10-10 on lavapipe (Mesa 26.2.4), Khronos layer 1.4.363,
  Xvfb :97 with a stripped environment; the layer's own startup report
  lists Synchronization enabled. Upstream master 2cc7f3a037 found two:
  - gfx_display_vk_draw's viewport y computed unsigned and wrapped to 2^32
    for an element past the top (VUID-VkViewport-y-01776, XMB). PR #19788,
    fork 5213c670fc.
  - the streamed texture's PREINITIALIZED to GENERAL barrier covered only
    fragment reads, while the slang frame-history copy reads it by
    transfer (SYNC-HAZARD-READ-AFTER-WRITE). PR #19789, fork ef1f69d7a2.
  With both, clean: XMB, Ozone, RGUI and MaterialUI menus (each frame
  captured to prove the menu ran), and the 2048 core with a two-pass
  preset reading OriginalHistory1 and PassFeedback0. Not covered:
  fast-forward (the stdin FAST_FORWARD was sent; nothing logged shows it
  took effect), a hardware-rendered Vulkan core (none installed), and
  any hardware GPU. Harness: /mnt/Games/claude-scratch/retr-0012/run.sh.
  Seen in passing: input_joypad_driver = "null" falls back to udev. Not
  a bug: upstream issue #10794 settled it as intended (closed
  2026-06-25).
  **Layman:** A free switch in the graphics debugging tools finds timing bugs in the Vulkan video code that normal checks miss.
  Kind: test.
  Source: peer-tip ut-ants-c5 2026-09-26.

### 🏗 Tier 3 — structural / cleanup

- ✅ [RETR-S0058] **MENU — ~30 unguarded `MENU_LIST_GET_SELECTION(...)->size` derefs.**
  Already in audit roadmap as **S2 (cheap-to-spec)**. Indie-review confirmed and expanded across `menu/cbs/menu_cbs_sublabel.c:1946`, `menu/cbs/menu_cbs_right.c:223`, `menu/menu_driver.c:7561`, ozone.c (5 sites), xmb.c (9 sites), materialui.c (4 listed sites), rgui.c (4 listed sites). _(Closed across Bundle 34 (`335bb31cf9` + `382ee9f83f` debt-sweep follow-up: cbs + ozone + xmb), Bundle 36 (`44e71ead14`: materialui + rgui — 7 unguarded sites; the remaining 2 `materialui.c:3349, 12135` were verified-already-guarded — the deref site already had `if (!list) return` after the assignment), and Bundle 55 (`3537f96a38`: 5 sites cppcheck flagged on the post-Bundle-54 re-run that the original grep missed — `ozone.c:4767/8009/11770`, `xmb.c:1626`, `materialui.c:10050` — the Bundle 34/36 grep keyed on inline `MENU_LIST_GET_SELECTION(...)->size` and on `selection_buf` only; the missed sites either spread the assign-then-deref across more lines or used `menu_stack` (the other macro the contract covers) or `->list[idx].userdata` (the deref shape the grep didn't key on)). The `menu_driver.c:7561` line was also verified-already-guarded — the same `menu_list ?` predicate gates the deref and the surrounding code already checks `selection_buf_size > 0` before any `selection_buf` access. Macro contract comment + path-sensitive proof reference live at `menu/menu_driver.h:72-78`. cppcheck cluster cleared to zero on the four large menu files post-fix.)_
  Kind: implement.

- ✅ [RETR-S0059] **MENU — Dead vtable slots.**
  `set_thumbnail_content` (declared at `menu_driver.h:411` pre-strip, dispatched nowhere — every call used the local static), `update_thumbnail_path` (dispatched at `menu_cbs_scan.c:164-170`, every driver registered NULL → dispatch was dead), `list_prepend` (no driver filled, no caller dispatched), `navigation_increment` / `navigation_decrement` (dispatched 4× in `menu_driver.c`, every driver NULL). _(Bundle 46 — fixed in `6f59dc0558` on `local/fixes-2026-04`. Stripped 5 slot declarations from `menu_ctx_driver_t` (header) + 25 entries from the 5 driver vtable initialisers (ozone/xmb/rgui/materialui/null) + the 5 dead dispatch sites (4 nav in `menu_driver.c`, 1 update_thumbnail_path block in `menu_cbs_scan.c`). Static functions `ozone_set_thumbnail_content` and `xmb_set_thumbnail_content` retained — they are called directly inside their own files. Trimmed 2 stale function-name lines from a doc-comment in `gfx/gfx_thumbnail.h` since the wrapper functions they named (`menu_driver_set_thumbnail_content`, `menu_driver_update_thumbnail_path`) had been removed long ago. Net -59 lines across 8 files. Build clean.)_
  Kind: implement.

- 🚫 [RETR-S0060] **MENU — `materialui.c` is 12 231 lines with author-marked module boundaries.**
  Themes (~1200 lines), 5 view-types' compute/render triples, navigation, gestures. Author already drew the boundaries with banner comments. Same applies to `xmb.c` and `ozone.c`.
  User decision 2026-10-20: dropped. A fork-only rewrite of a large
  upstream file conflicts on every re-sync, against RETR-S0115's drift
  goal. May return as an upstream proposal.
  **Layman:** The touch-style menu's code is one huge file that would be easier to maintain split along the sections its author already marked.
  Kind: refactor.

- 🚫 [RETR-S0061] **MENU — Per-driver gating in `menu_displaylist.c` is the coupling smell.**
  ~30 `string_is_equal(menu_ident, "...")` branches across menu_displaylist/menu_setting/menu_cbs_*. A capability-flag set on `menu_ctx_driver_t` (`flags & MENU_DRV_HAS_SIDEBAR_TABS`) would let each driver self-describe.
  User decision 2026-10-20: dropped. A fork-only rewrite of a large
  upstream file conflicts on every re-sync, against RETR-S0115's drift
  goal. May return as an upstream proposal.
  **Layman:** Shared menu code checks which menu style is active by name instead of letting each style describe itself, which makes changes fragile.
  Kind: refactor.

- ✅ [RETR-S0062] **MENU — `materialui` ident is `"glui"` but file/struct is `materialui_*`.**
  UI labels say "MaterialUI". Three-way naming inconsistency means a `string_is_equal(menu_ident, "materialui")` check anywhere is a silent bug. (Recurrence from audit S11 — same class.) _(Bundle 49 — closed `0a6c471d46` on `local/fixes-2026-04`. Verified-no-live-mismatch: all 11 `string_is_equal(menu_ident, ...)` callsites in the codebase use `"glui"`, none use `"materialui"` (`menu/cbs/menu_cbs_title.c:199, 232`; `menu/menu_displaylist.c:4160`; `menu/cbs/menu_cbs_sublabel.c:157, 3730, 3759, 5320, 5350`; `menu/menu_setting.c:20356, 20886, 20901`). Renaming the ident is rejected — saved `retroarch.cfg` files reference the driver by `"glui"` and a rename would break existing user setups. Locked in with a 6-line invariant comment block above `menu_ctx_mui`'s definition at `menu/drivers/materialui.c:12196` calling out the intentional inconsistency and naming `"glui"` as the only valid ident-string for any future check on this driver.)_
  Kind: implement.

- ✅ [RETR-S0063] **DRIVER PATTERN — Four near-identical `*_driver_find_driver` implementations.**
  Audio:429-461, input:5044-5077, menu:4620-4648, video:3012-3034. ~120 lines of duplication that boils down to one `static bool generic_driver_select(label, prefix, &state_field, drivers[], verbosity)`. The shared helper already exists (`driver_find_index` in `retroarch.c:1262`); the wrappers are the duplication. _(Bundle 53 — closed `f980df5d63` on `local/fixes-2026-04`. Survey at fix-time found nine sites with the same canonical "Couldn't find any X / available are: ... / default to first" RARCH_ERR/RARCH_LOG_OUTPUT/RARCH_WARN block, not four — the indie-review note had only listed the four largest. Hoisted the failure-path log block into `driver_log_unknown(label, prefix, drv, verbosity_enabled)` in `retroarch.c` (declaration in `driver.h`) and reused the existing `find_driver_nonempty()` registry to enumerate idents — no need for each call site to know the concrete `driver_t` type. Updated all nine callers: audio, microphone, input, video, menu, location, camera, bluetooth, wifi, record (the `*_driver_find_driver` pattern minus cloud_sync, which keeps its own variant since its fallback target is `"null"` rather than first-driver, plus an extra "only log if user named one" guard). Format normalized at the same time: `menu_driver_find_driver`'s "couldn't find" went from RARCH_WARN to RARCH_ERR (intentional severity bump to match the other 9 subsystems); `menu` and `microphone` lost a stray trailing period; `microphone` lost a redundant inner null-check inside a loop already guarded by the same expression. No control-flow change at any call site — assignment, fallback, and return-value behavior preserved verbatim. Net diff +70/-124 across 10 files (audio_driver, bluetooth_driver, camera_driver, driver.h, video_driver, input_driver, menu_driver, wifi_driver, record_driver, retroarch). Build clean, binary smoke-tests OK. Single source of truth for the format if it needs to change again.)_
  Kind: implement.

- 🚫 [RETR-S0064] **DRIVER PATTERN — Three different "null driver" philosophies in one repo.**
  `audio_null` is all-NULL (relies on every callsite NULL-checking); `input_null`/`video_null`/`menu_ctx_null` stub everything (removes that whole bug class). Pick one — preferably stub-everything — and apply it. Removes a class of "did the caller remember to NULL-check?" bugs by construction.
  User decision 2026-10-20: dropped. A fork-only rewrite across upstream
  drivers conflicts on every re-sync, against RETR-S0115's drift goal.
  May return as an upstream proposal.
  **Layman:** The do-nothing fallback drivers are written three different ways; one consistent approach would prevent crashes and confusion.
  Kind: refactor.

- 🚫 [RETR-S0065] **CONFIG — Boilerplate sprawl: 26 030 lines `menu_setting.c` + 7 725 lines `configuration.c` for a 4-touchpoint contract.**
  A table-driven approach (already partially used at `menu_setting.c:11608-11671` for bool entries) would let `populate_settings_*`, the menu list, and the load/save paths share one declarative table per type. ~3000 lines of duplication and the entire H1/H4 zombie/drift class go away by construction.
  User decision 2026-10-20: dropped. A fork-only rewrite of large
  upstream files conflicts on every re-sync, against RETR-S0115's drift
  goal. May return as an upstream proposal.
  **Layman:** Adding one setting means editing several huge files by hand; a table-driven approach would cut that repetition.
  Kind: refactor.

- ✅ [RETR-S0066] **TASKS — `task_queue.c` lock-naming inconsistency.**
  `title`/`error`/`progress`/`flags` use `property_lock`; `task_data` uses `running_lock`. Asymmetric and undocumented. Pick one. _(Bundle 80 — closed `5729e8a83c` on `local/fixes-2026-04`. Documentation, not rename. Verified the asymmetry is by design: `task_data` is guarded by `running_lock` because its validity is tied to the task's membership in the running set — the worker publishes it via `task_set_data`, the gather/callback path at `task_queue.c:199` consumes it directly — whereas `title`/`error`/`progress`/`flags` are display properties touched by the UI/render thread and so use `property_lock`. Added a lock-contract block at the lock declarations (`task_queue.c:75`) naming what each of the four locks guards plus the `running_lock → queue_lock` / `running_lock → property_lock` nesting order (verified against `retro_task_threaded_push_running:410` and `retro_task_threaded_gather:440`). Renaming `running_lock`→`property_lock` at the two `task_data` sites was rejected — it would alter lock-ordering with zero test coverage to catch a resulting deadlock. Comment-only; `task_queue.o` rebuilds clean.)_
  Kind: implement.

- ✅ [RETR-S0067] **TASKS — `task_queue_push_progress` invokes `msg_push` callback while holding `property_lock`.**
  `task_queue.c:106-141`. Re-entrancy hazard if the callback ever calls `task_get_title` etc. — no current implementation does, but the API contract isn't documented. _(Bundle 80 — closed `5729e8a83c` on `local/fixes-2026-04`. Documented the contract inline at the `slock_lock(property_lock)` site: `property_lock` is held across BOTH the `msg_push` callback and the `task->progress_cb` call; slocks are non-recursive, so neither callback may invoke any `task_get_`/`task_set_` accessor (they re-acquire `property_lock` → self-deadlock). Confirmed no current callback does. Comment-only; no behaviour change.)_
  Kind: implement.

- ✅ [RETR-S0068] **TASKS — `task_http_iterate_transfer` busy-spins with `retro_sleep(1)`.**
  `tasks/task_http.c:113-114`. Acknowledged FIXME. Switch to event-driven `select`/`poll` on the underlying socket.
  Resolved (2026-10-01) upstream: libretro 4ee4e9ebc4 (2026-09-14) replaced
  the retro_sleep(1) with net_http_wait() on the socket when the task queue
  is threaded; 55a729d44a (2026-09-15) does the same during DNS resolution.
  Both are in local/fixes-2026-09. No fork change; not an upstream-PR
  candidate.
  **Layman:** Downloads wake up every millisecond to check for data instead of waiting properly, wasting CPU.
  Kind: perf.

- ✅ [RETR-S0069] **BUILD — `make <path>.o` (without OBJDIR prefix) misses `-DHAVE_CONFIG_H`, causing per-file builds to fail on HAVE_*-gated struct members.**
  Discovered during Bundle 66 verification.  Invoking `make menu/drivers/xmb.o` from the repo root falls through to GNU make's implicit `.c → .o` pattern rule because the explicit Makefile rule at line 254 keys on `$(OBJDIR)/%.o: %.c config.h config.mk` — only the OBJDIR-prefixed path matches.  The implicit rule doesn't include `$(DEFINES)`, so `-DHAVE_CONFIG_H` is missing, the `#ifdef HAVE_CONFIG_H #include "../../config.h"` block in each source file is dead, every `HAVE_*` symbol evaluates undefined, and references to gated struct fields like `settings->ints.menu_xmb_title_margin` (declared in `configuration.h:154` inside `#ifdef HAVE_XMB`) and `menu_st->input_dialog_kb_label` surface as `'struct <anonymous>' has no member named '...'` compile errors that look like real source bugs.  Workaround: always use the OBJDIR-prefixed path, e.g. `make obj-unix/release/menu/drivers/xmb.o`.  **Fix options:** (a) add a thin shim rule `%.o: $(OBJDIR)/%.o ; @true` so the non-prefixed path delegates to the explicit rule; (b) globally export `CPPFLAGS += -DHAVE_CONFIG_H` so even the implicit rule picks it up; (c) drop the `#ifdef HAVE_CONFIG_H` guard from sources and unconditionally include `config.h` (configure always generates it).  Recommend (a) — smallest blast radius, makes the common developer mistake just work without changing the macro-gating contract anywhere else.  Surfaced when a Bundle-66 sanity build using the wrong path emitted confusing pre-existing-looking errors that took ~20 minutes to diagnose as a build-invocation problem rather than a source bug — the failure mode is hostile to new contributors.  Cluster too narrow for AUDIT-POLICY (one Makefile rule).
  Resolved (2026-09-26): ec19787ee1 on local/fixes-2026-09. Option (a) as
  written does not work: make prefers its built-in %.o: %.c (whose source
  exists) over a rule needing a second step, and a slash-less pattern
  turns menu/drivers/xmb.o into menu/drivers/obj-unix/release/xmb.o.
  Option (b) is not enough either: HAVE_CLOUDSYNC and HAVE_S3 come from
  Makefile.common's DEFINES, not config.h. Shipped instead: a static
  pattern rule, $(OBJ): %.o: $(OBJDIR)/%.o. Checked in a configured
  scratch tree: save.o and menu/drivers/xmb.o build under obj-unix/release
  with -DHAVE_CONFIG_H; an unknown name still says "No rule"; make -n all
  lists the same commands. Local gate green.
  **Layman:** Building a single file by its short name skips the project's settings header, so that build fails where the full build works.
  Kind: fix.

- ✅ [RETR-S0070] **BUILD — `network/cloud_sync/s3.c` is half-landed: source + struct fields + UI present, but never wired into the build.**
  _(Bundle 63 — wired in `ff483a6362` on `local/audit-2026-04`: `--enable-s3` qb flag in `config.params.sh` + `check_enabled NETWORKING S3` in `config.libs.sh` + `ifeq ($(HAVE_S3),1)` block in `Makefile.common` HAVE_CLOUDSYNC section.  `s3.c` compiles + links + binary boots; one undersized `credential[256]` buffer bumped to `[512]` during first real build.  Option (a) "SigV4 round-trip smoke test against a localhost minio container" remains a follow-up.)_ Discovered while verifying Bundle 56 — `make obj-unix/release/network/cloud_sync/s3.o` fails with `'struct <anonymous>' has no member named 'access_key_id'` at `s3.c:1834-1836`. Root cause: the source code references `settings->arrays.{s3_url,access_key_id,secret_access_key}` (declared in `configuration.h:554-558` only when `HAVE_S3` is defined) but **no build path defines `HAVE_S3`** — `qb/` has no `--enable-s3` / `check_lib HAVE_S3` invocation, `Makefile.common:2390-2401` never appends `network/cloud_sync/s3.o` to `OBJ` under any condition, and `config.h`/`config.mk` never set `HAVE_S3=1`. The plumbing on the consumer side IS correctly gated — `configuration.c:1642-1646` load/save block sits inside `#ifdef HAVE_S3`, `menu/menu_setting.c:12395-...` UI block sits inside `#ifdef HAVE_S3`, the struct fields sit inside nested `HAVE_NETWORKING / HAVE_CLOUDSYNC / HAVE_S3` blocks. So the feature compiles cleanly with HAVE_S3 undefined (default) because every consumer of those fields is gated. The only thing missing is the last mile: declare an `--enable-s3` qb option, add `ifeq ($(HAVE_S3), 1) OBJ += network/cloud_sync/s3.o` inside the existing `HAVE_CLOUDSYNC` block at `Makefile.common:2390`, set `HAVE_S3` to `auto`-detect a libcrypto/openssl dependency (or just gate behind `HAVE_SSL` since SigV4 needs SHA-256). Upstream provenance: `c7bf80fb72 S3 Implementation` introduced the file; subsequent upstream commits refined parsing/multipart/sigV4 but never wired in the build. Fork-side this file has been touched by Bundle 17 (`e3d7394951` SigV4 contract), Bundle 26 (`c2818d5cfd` Content-Length), Bundle 32 (`c3ebdb11e4` upload cap), Bundle 52 (`b510d9d654` atomic write), Bundle 56 (`78729e2ca6` dead-clause) — none of those fixes have actually been compile-tested against a real build. Two options for resolution: **(a) wire it in** — three lines in `Makefile.common`, one stanza in `qb/qb.libs.sh`, write a short SigV4-roundtrip smoke test against a localhost minio container; **(b) move it out** — relocate `s3.c` under `pkg/` or delete it and pull from `git log` when an integrator wants it. Recommend (a) — the file has accreted 5 bundles of fork-side fixes; the work to compile-verify them is smaller than the work to keep applying analyzer findings to source nobody links. Cluster too narrow for AUDIT-POLICY (one file, build-system change).
  Kind: implement.

- ✅ [RETR-S0071] **TIDY — `menu/drivers/materialui.c` style noise (67 sites, surfaced by Bundle 62 cppcheck re-run).**
  Cluster of pre-existing style-level findings on the 12 231-LoC menu driver that came in alongside the 3 actionable warnings Bundle 62 closed. None are bugs; all would be one mechanical sweep through the file. **Breakdown:** 31× `constVariablePointer` (pointer locals that never reassign — should be `const`); 13× `shadowVariable` (inner-scope decl shadows an outer one — rename inner); 13× `constParameterCallback` (callback fn params that don't write the pointee — should be `const T*`); 9× `constParameterPointer` (non-callback fn params, same shape); 3× `variableScope` (`label_x` at :5102, `sys_bar_clock_width` at :6496, `color_white` at :8158 — declared at outer function scope, only read inside an inner `if`-block); 1× `unreadVariable` (`sys_bar_clock_width` at :6496 — its `= 0` initialiser is dead since both readers sit inside the same if-guarded block that unconditionally re-assigns it on entry). Why deferred from Bundle 62: each fix touches code the bundle didn't otherwise need to read, and the same shapes are likely strewn across `ozone.c` / `xmb.c` / `rgui.c` too — a per-file tidy sweep is the wrong granularity. Right approach: cppcheck full-tree run with `--enable=style` only, aggregate the four `constParameter*` IDs and the `shadowVariable` ID across all menu drivers, fix as one cluster. Cluster too narrow at present (one file, style-only) for an AUDIT-POLICY entry. _(Partial — Bundle 81, `8f7145637e` on `local/fixes-2026-04`: cleared the **48 caller-safe findings on `materialui.c`** — 31× constVariablePointer, 13× shadowVariable (12 were redundant inner re-fetches of a singleton already held by an outer var → inner decl removed; the 13th, loop counter `i` in `materialui_list_insert`, renamed `i`→`user_idx`), 3× variableScope (`label_x` / `color_white` / `sys_bar_clock_width` moved into the inner block that uses them — `color_white`'s host `if` gains braces), 1× unreadVariable (`sys_bar_clock_width`'s dead `= 0` init drops out with the scope move). Verified: clean `obj-unix/release/menu/drivers/materialui.o` build + style cppcheck re-run = 0 of the 48 cleared findings remain, only the deferred classes left. **Still open on `materialui.c`:** 10× constParameterCallback (deferred by design — these params feed menu-vtable function-pointer tables; const-qualifying the param changes the function type and breaks the table assignment unless the typedef also gains const — high blast radius, low value) + 9× constParameterPointer. **Still open tree-wide:** the same cluster across `ozone.c` (~59), `xmb.c` (~48), `rgui.c` (~47) — the "aggregate across all menu drivers" arm. Note: cppcheck 2.20 now reports 10× constParameterCallback here, not the 13 logged from the Bundle 62 run.)_
  Resolved (Bundle 82, `6f318c19e3` on `local/fixes-2026-04`): materialui.c portion complete. 20 const additions (12× constParameterPointer + 8× constVariablePointer surfaced by the const-propagation cascade, run to convergence over 4 rounds — each round recompiled clean, exit 0) + 14× constParameterCallback confirmed FPs suppressed in `.cppcheck-suppress.txt` (S20 — shared-fnptr/vtable signature constraint; const-ifying one impl would diverge it from siblings on the same function pointer). `cppcheck --enable=style --suppressions-list=.cppcheck-suppress.txt` now reports zero constParameter*/constVariablePointer/shadowVariable/variableScope/unreadVariable findings on the file. NOTE: the body's cross-driver suggestion (ozone/xmb/rgui constParameter* arm) was a forward-looking note, not part of this item's materialui.c-scoped 67 sites — run a tree-wide `--enable=style` pass to scope it as a separate bundle if wanted.
  Progress (2026-06-30, Bundle 84 / fixes 55f0df054e): the caller-safe
  tree-wide arm advanced to `ozone.c` — 45 sites cleared (27
  constVariablePointer, 12 shadowVariable, 6 variableScope), same shape
  as Bundle 81's materialui.c pass. shadowVariable detail: 3× _len
  word-wrap accumulators reuse the function-scope _len (dead after last
  read); the IS_PLAYLISTS_TAB random-selection block's menu_st/selection/
  selection_total/new_selection reuse the identical function-scope vars
  (its inner selection_total already assumed entries.list non-null ⇒
  selection list present, matching the outer); IS_PLAYLIST/EXPLORE
  new_selection reuses outer scratch; MENU_ACTION_DOWN/UP sidebar
  selection (a category index, not the entry selection) renamed
  sidebar_selection; messagebox per-line width renamed line_width; OSK
  menu_st redundant re-fetch removed. variableScope: left_thumbnail_
  alignment/_y_position moved into if (show_left_thumbnail); ozone_
  selection_changed's selection into the FILE_LIST branch; ozone_context_
  reset's two static texture tables + i into if (ozone). Verified: clean
  ozone.o build (no -Wdiscarded-qualifiers), style cppcheck re-run = 0
  constVariablePointer/shadowVariable/variableScope on ozone.c, full
  make -j retroarch LD clean (20.8 MiB), ./retroarch --version boots
  (1.22.2). Still open on `ozone.c`: 13× constParameterPointer + 3×
  constParameterCallback (ozone_list_push vtable) — the signature-
  touching arm deferred as on materialui per Bundle 81/82 — plus the
  pre-existing Bundle-65 deferred set (knownConditionTrueFalse,
  unusedStructMember, duplicateCondition). Still open tree-wide: `xmb.c`
  (~48), `rgui.c` (~47).
  Progress (2026-07-01, Bundle 85 / fixes f710e8c6be): the caller-safe
  tree-wide arm advanced to `xmb.c` — 37 sites cleared (16
  constVariablePointer, 18 shadowVariable, 3 variableScope), same shape
  as Bundle 81/84. shadowVariable detail: the `xmb_render` touch/drag
  path re-caches the function-scope pointers — menu_st (process
  singleton), menu_list / selection_buf (provably equal to the outer at
  the decl point, no list swap before them in their branch) — so those
  inner decls were removed; current_menu_icon in both thumbnail blocks
  and the pending-load config reads (playlist / upscale-threshold /
  network-on-demand) likewise reuse the outer. Renamed where the value
  genuinely differs: the drag handlers write `menu_st->selection_ptr`
  mid-frame (vertical-drag path), so xmb_render's inner `selection`
  re-fetches are necessary — renamed pointer_selection (pointer block)
  and pending_selection (pending-thumbnail block); the xmb_frame battery
  powerstate buffer renamed battery_msg. Two more pure removals:
  xmb_parse_menu_entry_action's MENU_ACTION_SCAN menu_st re-fetch, and
  xmb_frame's show_icon_thumbnail selection (selection_ptr unwritten
  between the outer assign and the inner use). variableScope: messagebox
  per-line width into the `if (*start)` block; xmb_init_scale_mod's
  counter i into its inner block; xmb_init_ribbon's col into the inner
  for-loop body. Deferred (documented): the 4 thumbnail-float
  variableScope findings (scaled_thumb_height / thumb_x in both
  left/right thumbnail blocks) — an interdependent float group whose
  partial scope-split would have to drag in the unflagged sibling
  thumb_y and would read less idiomatically than its mirror block.
  Verified: clean xmb.o build (no -Wdiscarded-qualifiers), style
  cppcheck re-run = 0 constVariablePointer/shadowVariable on xmb.c (only
  the 4 deferred thumbnail variableScope remain), full make -j retroarch
  LD clean (20.8 MiB), ./retroarch --version boots (1.22.2). Still open
  on `xmb.c`: 9× constParameterPointer (signature-touching arm, deferred
  as on materialui/ozone per Bundle 81/82) + the pre-existing deferred
  set (knownConditionTrueFalse, duplicateExpressionTernary,
  duplicateCondition). Still open tree-wide: `rgui.c` (~47).
  Progress (2026-07-01, Bundle 86 / fixes dc2e9d2dfc): the caller-safe
  tree-wide arm reached its last file, `rgui.c` — 32 sites cleared, 12
  deferred, closing the "aggregate across all menu drivers" arm
  (materialui/ozone/xmb/rgui all done). constVariablePointer (15) +
  constVariable (2): pointer/array locals never written-through marked
  const — src, background_buf, rgui (×3), p_disp (×2), menu_st,
  custom_vp, runloop_st, and the two rain `weights[]` lookup tables. The
  scanline-fill thickness block flagged only src_d; consted its src_a/
  src_b/src_c siblings too for group consistency (all four are read-only
  memcpy sources) — noted in the commit. Every const compiler-verified
  (zero -Wdiscarded-qualifiers), no false positives. shadowVariable (2):
  removed the redundant inner `menu_st` re-fetch in rgui_render's
  fs-thumbnail title block and rgui_pointer_up's select block — both
  reuse the outer menu_state_get_ptr() singleton (pointer never
  reassigned; the select-block write to `menu_st->selection_ptr` now
  binds to the outer). variableScope (13 of 25): a4 into `if (a3 > 0)`;
  fs- and mini-thumbnail `src`/`dst` declared inside their memcpy loops
  (one move clears both the scope and const findings); blit-line-regular
  and -shadow glyph counters `i`/`j` into the `symbol != ' '` block; osk
  `title_x`/`title_width` into the inner label `if`; upscale `x_src`/
  `y_src` into their nearest for-body. Deferred (12): the particle-effect
  render cluster (snow/rain/vortex/starfield, ~2073-2239) — loop
  temporaries the file deliberately hoists to case-block top, and
  `on_screen` already carries a prior-pass rationale comment for keeping
  block scope; left as a coherent group, mirroring xmb.c's
  interdependent-group deferral. Verified: clean rgui.o build (no
  warnings), style cppcheck re-run = 0 constVariablePointer/constVariable/
  shadowVariable on rgui.c (only the 12 deferred particle-cluster
  variableScope remain), full make -j retroarch LD clean (20 MiB),
  ./retroarch --version boots (1.22.2). Still open on `rgui.c`: 10×
  constParameterPointer + 1× constParameterCallback (signature-touching
  arm, deferred as on materialui/ozone/xmb) + the pre-existing deferred
  set (knownConditionTrueFalse, autoVariables). Tree-wide caller-safe
  arm now complete across all four menu drivers.
  Kind: implement.

- ✅ [RETR-S0072] **TIDY — clang-tidy `bugprone-integer-division` in `menu/drivers/materialui.c` (5 sites, surfaced by Bundle 62).**
  _(Bundle 64 — widened tree-wide to 51 sites across 8 files (materialui 5, ozone 26, xmb 10, gfx_widgets 2, gfx_display 4, gfx/widgets/leaderboard 1, gfx/widgets/screenshot 2, gfx/widgets/volume 1) and closed in `2137199165` on `local/fixes-2026-04`. Fix shape: integer-literal divisor → float literal (`/ 2` → `/ 2.0f`, also `/ 4`, `/ 6`, `/ 8`, `/ 12`) — division happens in float space, ½-px centring drift gone wherever result feeds a float coord. Behaviour-preserving in int-returning contexts. clang-tidy on the 8 files: 0 warnings post-Bundle. `make -j4 retroarch` clean, binary runs.)_
  Kind: implement.

- 🚫 [RETR-S0073] **TIDY — clang-tidy `readability-misleading-indentation` at `menu/drivers/materialui.c:12086`.**
  The `break;` at the end of a switch-case body whose preceding statement is an unbraced `else materialui_set_node_playlist_icon(...);` (line 12082-12083). clang-tidy reads the `break;`'s indent against the unbraced `else` body and flags as misleading. **Likely FP per project style** — `CODING-GUIDELINES` (referenced from CLAUDE.md) explicitly mandates "No braces for single-statement blocks", and the `break;` is correctly indented relative to its enclosing `case`, not its preceding `else`. Right resolution is either an inline `// NOLINTNEXTLINE(readability-misleading-indentation)` with a one-line comment naming the no-brace style, OR a project-level `.clang-tidy` disabling the check (since the style guide makes it unactionable codebase-wide). Defer until clang-tidy `readability-*` is brought into the audit checks list — currently the audit-config only enables `bugprone-*` + `clang-analyzer-*`, so this never lights up under the audit pipeline (only under interactive clangd).
  Note (2026-06-30, Bundle 83): site line drifted — the unbraced-else-then-break pattern is now at materialui.c:12071-12075, not :12086 (:12086 is now an unrelated `size_t _len` decl in materialui_list_clear). Resolution constraint clarified: the suggested inline NOLINTNEXTLINE is NOT usable here — it is a //-style line comment, which this codebase's C89 rule (no //-only comments) forbids, and clang-tidy honours only //-style NOLINT. The sole clean fix is a repo-root .clang-tidy disabling readability-misleading-indentation tree-wide — a broad change for a check not in the audit pipeline (only bugprone-* + clang-analyzer-* run). Kept deferred per the bullet's own precondition (until readability-* enters the audit checks list).
  2026-10-20: dropped as a false positive. The break; is indented to its
  case, as CODING-GUIDELINES' no-braces style requires. readability-* is
  not in the audit's check list, so nothing reports it, and the only
  clean silencer, a repo-root .clang-tidy, is a fork-only file in
  upstream's tree. Reopen if readability-* joins the audit checks.
  **Layman:** One spot in the touch-style menu code is indented in a way that makes it look like it does something it doesn't.
  Kind: refactor.

- 📋 [RETR-S0074] **TIDY — clangd `unused-includes` sweep (initial seed: 4 sites in `menu/drivers/materialui.c`).**
  Surfaced opportunistically by Bundle 62 — `config.h`, `frontend_driver.h`, `core_info.h`, `input_osk.h` all `#include`d at the top of `materialui.c` (lines 37/40/50/54) but no symbol from any of them is referenced in the file. Risk class: every `#include` is a build-time tax (header tree walk, dep-rebuild fanout) plus a hidden coupling (renaming a header forces a touch on every file that includes it). Same pattern is almost certainly present across the menu/ subtree and the wider codebase — RetroArch's headers tend to be transitively pulled in by `runloop.h` and similar so individual `.c` files accumulate over-broad includes. Right approach: run clangd's `unused-includes` check tree-wide (the new `compile_commands.json` from Bundle 61 makes this trivially scriptable), aggregate per-directory, fix as one chore commit per subsystem. Defer until an interested party has the appetite; not a correctness item, but a build-time + readability win. Out of audit-pipeline scope today (the `check-code` skill doesn't surface clangd diagnostics).
  Progress (2026-06-30, Bundle 83 / fixes 25bdb0c4ca): the 4-site materialui.c seed is resolved. 3 unused includes removed — frontend_driver.h, core_info.h, input_osk.h (zero symbol refs each, verified by grep + confirmed by clean recompile). The 4th flagged include, config.h, is KEPT as a verified clangd false positive: HAVE_CONFIG_H-guarded, it supplies the HAVE_* macros gating #ifdef HAVE_AUDIOMIXER / HAVE_CHEEVOS / ... in this file; clangd include-cleaner does not track preprocessor-macro usage, so it misflags config.h (removing it would silently compile out features). Tree-wide unused-includes sweep across menu/ + wider codebase remains deferred — that is the bulk of this item.
  **Layman:** Some files pull in other files they never use; removing those speeds up builds slightly and reduces clutter.
  Kind: chore.

- ✅ [RETR-S0075] **STATE — `runahead_save_state_size` cached at create time, never re-queried.**
  `runahead.c:1216` (runahead_save_state) + `runahead.c:1774` (preempt_run). _(Fixed `e1d376da4c` Bundle 30 — re-query each save call, tear down via existing `runahead_err` / preempt `error:` label if the core's required size has grown beyond the cached buffer. Both paths previously called `retro_serialize(buf, cached_size)` where the core could expect a buffer larger than `cached_size` after mid-run growth (memory-map changes, dynamic cheats, RAM expansion). Reallocation rejected as too expensive in the runahead/preempt hot path; teardown forces clean re-init through the existing `runahead_create`/`preempt_init` paths which is the canonical "size changed" flow.)_
  Kind: implement.

- ✅ [RETR-S0076] **STATE — `runahead` temp-DLL filename is predictable LCG seeded from `time(NULL)`.**
  `runahead.c::write_file_with_random_name` + `::copy_core_to_temp_file`. _(Fixed `92d8e97cd5` — added `runahead_secure_random_bytes` (BCryptGenRandom / arc4random_buf / glibc-2.25+ getrandom / POSIX /dev/urandom) and `runahead_atomic_write_excl` (O_WRONLY|O_CREAT|O_EXCL|O_NOFOLLOW on POSIX; _O_EXCL|_O_BINARY on Windows). Random-name loop now draws fresh CSPRNG entropy per iteration (the original LCG never advanced its state -- the loop generated the SAME filename 30 times) and hex-encodes 8 bytes -> 16 chars. `copy_core_to_temp_file`'s primary deterministic-name path also switched to the atomic helper, so a hostile pre-plant at `<tmp>/<core_name>` rejects with EEXIST/ELOOP rather than silently following a symlink. The TOCTOU between atomic write and dylib_load is left as a separate item -- closing it requires fd-based dylib loading.)_
  Kind: implement.

- ✅ [RETR-S0077] **CHEEVOS — `rcheevos_filter_url_param` overlapping `strcpy`.**
  `cheevos_client.c:169`. Already in audit (#4). Confirmed by cloud-sync reviewer. _(Bundle 49 — duplicate of audit High `cheevos/cheevos_client.c:169` already-✅ at the same line above; fix landed in `8aedb937f1` on `local/fixes-2026-04` (Bundle 4 — same commit that hardened the localhost-attacker trust boundary): `strcpy(start, next + 1)` → `memmove(start, next + 1, strlen(next + 1) + 1)`. Indie-review tier-3 entry was a stale cross-reference re-listing the audit-section finding; reconciled here.)_
  Kind: implement.

### 📝 Open questions (where intent is genuinely ambiguous)

These are things the agents flagged where they couldn't tell from the code alone whether the behavior is intentional. Worth asking in libretro discussions or filing as upstream issues:

- Is the network command socket *intended* to bind 0.0.0.0, or is "localhost-only" the assumed default and the AI_PASSIVE bind is an oversight? The setting name `network_cmd_enable` doesn't suggest LAN exposure.
- Is the netplay password feature considered real authentication or a casual gate? If real, the salt + memcmp issues are blockers; if casual, document loudly.
- Is the cloud-sync server expected to be authenticated and trusted, so path traversal is "by design"? README doesn't say.
- Why does `command_write_ram` not take a length bound when `command_write_memory` does?
- The `natt_parse_desc_node` recursion structure is broken — does NAT-PMP discovery actually work today against typical IGDs, or is this code path effectively dead?
- `RETRO_ENVIRONMENT_SET_PROC_ADDRESS_CALLBACK` (cmd 33) is unimplemented — silently returns false via the default case. Is this deliberate (RetroArch chooses not to expose extension hooks)? If so, an explicit case + comment would close the search.
- v0/v1 BSV replay format support — load-and-warn vs reject? Currently silently produces garbage emulation on size mismatch.

### 🧮 Tally

- **8 Critical** (TLS off, network-cmd RCE, write_ram OOB, natt NULL, webdav uninit, plus 3 cross-cutting clusters)
- **23 High**
- **18 Medium**
- **15 Tier-3 structural**
- **7 Open questions** — candidates for upstream issues

---

## 🔬 clang-tidy 2026-04-25

Re-run with `compile_commands.json` (generated via `bear -- make -j$(nproc)` after `./configure`). Checks: `bugprone-*`, `clang-analyzer-core.*`, `clang-analyzer-security.*`, `clang-analyzer-unix.*`. 200 files in audit scope. **125 clang-analyzer findings + ~30 high-signal bugprone**, vs cppcheck's 549 (after filtering). The path-sensitive analyzer caught classes cppcheck missed — particularly array-bound violations and UAF traces.

### 🔥 NEW Critical (not in prior audit/indie-review)

- ✅ [RETR-S0078] **CRITICAL — `tasks/task_patch.c:207, 216, 238, 247` four sites: array access on NULL `target_data`.**
  IPS/UPS/BPS patch parser. Trust boundary: `.ips`/`.ups`/`.bps` patch files (downloaded from ROM-hack sites). _(Fixed `17cea42c5b` — root cause was a malicious `.bps` declaring `modify_target_size == 0` would skip the realloc branch and leave `bps.target_data` NULL; reject 0-size up front and force fresh malloc when caller passed NULL.)_
  Kind: implement.

- ✅ [RETR-S0079] **CRITICAL — `audio/audio_driver.c:1507` Out-of-bound write past `audio_driver_st.mixer_streams`.**
  _(Fixed `6423760b01` — bounded `params->slot_selection_idx` to `< AUDIO_MIXER_MAX_SYSTEM_STREAMS` in the manual-slot path. Caller-supplied index from libretro mixer-add env callback was previously unchecked.)_
  Kind: implement.

- ✅ [RETR-S0080] **CRITICAL — `core_option_manager.c:1164` Out-of-bound heap access.**
  _(Fixed `6423760b01` — the categories array was sized by `_len` (options count) but indexed by `cats_size` (categories count). Allocate by `cats_size` instead. Cores declaring more categories than options previously heap-wrote past the allocation.)_
  Kind: implement.

- 🚫 [RETR-S0154] **CRITICAL — `runahead.c:640, 662` Out-of-bound access preceding heap area.**
  Two sites in the input-state-list walk. clang-analyzer's preceding-heap warnings need a concrete reproducer to confirm vs FP — the loop iterates `i = 0` upward against `input_state_list->size` and the deref `data[i]` is bounded. Possible FP from path-sensitive analysis on platform-conditional branches. **Deferred** pending reproducer or deeper inter-procedural look.
  2026-12-03 review: the cited input-state-list walk no longer exists;
  runahead.c now uses runahead_input_list with bounded realloc growth
  and runahead_dense_slot. Nothing left to reproduce.
  **Layman:** A scanner warns of a memory overrun in run-ahead, but the code looks safe; parked until someone can reproduce it.
  Kind: investigate.

- 🚫 [RETR-S0155] **CRITICAL — `retroarch.c:435, 1186, 2270` three sites Out-of-bound past `location_drivers[]`.**
  Likely **clang-analyzer FPs** — the array is NULL-terminated at definition (`{ ..., &location_null, NULL }`), the iteration `for (d = 0; location_drivers[d]; d++)` is correctly NULL-guarded, and `find_driver_nonempty` only returns indices 0..N-1. **Deferred** unless a reproducer surfaces.
  2026-12-03 review: false positive. All location_drivers reads are
  sentinel-guarded; the one site the checker still flags carries a
  reasoned NOLINT (468b6d4ec2, reworded 5cd709a0a0).
  **Layman:** A scanner warns of reading past a list of location drivers, but the list is properly ended; likely a false alarm.
  Kind: investigate.

- 🚫 [RETR-S0156] **CRITICAL — `tasks/task_translation.c:177` Out-of-bound past `translation_drivers[]`.**
  Same FP class as the location-drivers item above.
  2026-12-03 review: false positive. driver lookup in
  tasks/task_translation.c loops `translation_drivers[i]` until the NULL
  sentinel; no out-of-bounds read.
  **Layman:** Same likely false alarm as the location-driver warning, in the translation feature.
  Kind: investigate.

- ✅ [RETR-S0081] **CRITICAL — `menu/menu_setting.c:2784` Out-of-bound access preceding `input_config_bind_order[]`.**
  _(Fixed `6423760b01` — the walk-and-shift loop in `setting_action_left_retropad_bind` and its right-hand twin did `[i ± step]` reads when the user was on the first/last entry, OOB-reading before/after the 24-entry array. Guard with `if (i ± step in range)`; the existing wraparound block below the loop handles the wrap case correctly.)_
  Kind: implement.

- ✅ [RETR-S0082] **CRITICAL — `menu/drivers/rgui.c:1695, 1784` Out-of-bound access preceding `scanline_even`.**
  _(Fixed `6423760b01` — `scanline_even`/`scanline_odd` are stack arrays sized `[RGUI_MAX_FB_WIDTH]`, but loop bounds were derived from runtime `fb_width`. A `fb_width > RGUI_MAX_FB_WIDTH` configuration walked off the stack array. Capped working width to `MIN(fb_width, RGUI_MAX_FB_WIDTH)` up front.)_
  Kind: implement.

### 🔥 NEW High (UAFs, leaks, NULL-derefs not in prior reports)

- ✅ [RETR-S0083] **HIGH — `gfx/common/wayland_common.c:380, 385` UAF / double-free.**
  _(Defensive fix `a9f5dcf7f4` on `local/fixes-2026-04` — restructured `all_outputs` cleanup loop to unlink before deref and added NULL-guards on `oi` and `oi->output`. clang-analyzer's path-sensitive trace persists despite the fix; appears to be macro-expansion noise from `wl_container_of` since the loop is correct after the restructure. Will revisit if a real reproducer surfaces.)_
  Kind: implement.

- ✅ [RETR-S0084] **HIGH — `input/bsv/uint32s_index.c::uint32s_bucket_free` + `uint32s_index_pop` UAF/double-free.**
  _(Fixed `3d10605ee4` — `uint32s_bucket_free` now NULLs the freed `vec.idxs` and resets `len=0` so a subsequent `RHMAP_PTR` (which has add-on-miss semantics) on the cleared slot can't double-free via stale `len > 3`. `uint32s_index_pop` now guards `RBUF_LEN(...)-1` against UINT32_MAX wrap and gates `RHMAP_PTR` behind `RHMAP_HAS` so corrupted `hashes[]` entries can't auto-create a stale-content bucket. Closes the BSV-replay-file trust-boundary UAF class.)_
  Kind: implement.

- ✅ [RETR-S0085] **HIGH — `input/common/wayland_common.c::wl_update_scale` UAF + `::wl_data_device_handle_drop` memory leak.**
  _(Fixed `71fa88edb0` — `wl_update_scale` now `continue`s on NULL `os->output` (output_info_t can be asymmetrically NULL'd by hot-unplug). DnD handler now `free(buffer)` on the fmemopen-fails early-return, and `free(line)` after the getline read loop regardless of how it ended.)_
  Kind: implement.

- ✅ [RETR-S0086] **HIGH — `gfx/drivers/vulkan.c:7976` Dereference of NULL pointer.**
  Vulkan render path. _(Fixed `e35479c146` Bundle 37 — the destroy-loop at lines 7979-7983 reads `vk->overlay.images[i]` *before* the post-loop `if (vk->overlay.images)` free-guard. If `count > 0` but `images == NULL` (resource init partially completed and then bailed), the loop crashes before reaching the existing NULL-check. Moved the NULL check to gate both the loop and the free; `memset` still runs unconditionally so `count`/`images` end consistent regardless. `vk->context->device` left unchecked — every other deref of `vk->context` in this file (1028, 1248, 1386, …) trusts the struct invariant that `context` is non-NULL once `vk` is initialised, and adding a check only here would be inconsistent.)_
  Kind: implement.

- 🚫 [RETR-S0157] **HIGH — `gfx/video_driver.c:3633, 3745` NULL passed to nonnull-attributed param + NULL deref.**
  _(Verified-FP 2026-04-27 — both are clang-analyzer path-sensitivity false positives. At line 3633, `strcmp(video_ident, "glcore")` is unreachable for `video_ident == NULL` because line 3613 has `if (!video_ident) return GFX_CTX_NONE`. At line 3744, `video_driver_set_viewport_square_pixel(geom, rotation)` passes `geom = &video_st->av_info.geometry` where `video_st = &video_driver_st` (static-storage); the analyzer doesn't trace static-storage addresses as definitely-non-NULL. No code action.)_
  Kind: implement.

- ✅ [RETR-S0087] **HIGH — `gfx/video_shader_parse.c::video_shader_apply_shader` `current_video->set_shader` deref-without-NULL-check.**
  _(Fixed `349cc5644b` — added `video_st->current_video &&` guard before the `set_shader` field check on the synchronous fallback path. The deferred path eight lines above already used the explicit current_video NULL-check, but the sync path had drifted — same author-aware pattern as Bundle 5.)_
  Kind: implement.

- ✅ [RETR-S0088] **HIGH — `command.c::command_event_video_apply` `current_video->set_nonblock_state` deref-without-NULL-check.**
  _(Fixed `349cc5644b` — added `&& video_st->current_video` to the existing `&&`-chain on the menu-alive branch. The neighbouring `video_st->poke && video_st->poke->show_mouse` block was already correct.)_
  Kind: implement.

- 🚫 [RETR-S0158] **HIGH — `runloop.c:5701` `current_video->focus` NULL deref.**
  _(Verified resolved-stale 2026-04-25 — current code at the corresponding site uses the ternary `video_st->current_video ? video_st->current_video->alive(video_st->data) : true;` which is correctly check-before-deref. clang-tidy's reported line drifted; no equivalent unguarded `current_video->focus` deref found by grep.)_
  Kind: implement.

- 🚫 [RETR-S0159] **HIGH — `input/input_driver.c:4501` `bind->key` NULL deref.**
  _(Verified resolved-stale 2026-04-25 — current code at `input_config_get_bind_string` derefs `bind->key` only inside `if (bind)` at the outer guard, and the prior `bind->joykey` / `bind->joyaxis` derefs all use `bind && ...` short-circuit. No unguarded `bind->key` site reachable.)_
  Kind: implement.

- ✅ [RETR-S0089] **HIGH — `slang_process.cpp:967, 970, 974, 977` four sites: NULL C++ object pointer call.**
  _(Fixed `89b8adf690` — combined NULL-guard with the existing `!empty()` check on `vs/ps_resources.{uniform,push_constant}_buffers` at all four `set_decoration` sites. The function happened to be safe today because `dst_type==RARCH_SHADER_HLSL`-without-`HAVE_HLSL` leaves `vs/ps_resources` default-constructed (empty) and the `!empty()` short-circuits the call -- but that's a brittle coincidence; made the guard explicit so a future ShaderResources default-ctor change can't reintroduce the NULL-method-call.)_
  Kind: implement.

- ✅ [RETR-S0090] **HIGH — `ui/drivers/ui_qt_widgets.cpp` ShaderParamsDialog: five sites where `*_shader->flags` was written outside its `if (*_shader)` guard.**
  _(Fixed `e9681a0a4d` — wrapped each of the trailing `*_shader->flags |= SHDR_FLAG_MODIFIED;` lines (onShaderPassFilterChanged, onShaderPassScaleChanged, onShaderPassMoveDownClicked, onShaderPassMoveUpClicked, onShaderParamCheckBoxClicked) in a one-line NULL guard. The earlier `pass[]` writes were already guarded -- only the trailing flag write had landed outside the brace.)_
  Kind: implement.

- ✅ [RETR-S0091] **HIGH — Realloc-leak class (`bugprone-suspicious-realloc-usage`).**
  `runahead.c::mylist_resize` and `input/bsv/uint32s_index.c::uint32s_bucket_expand`. _(Fixed `5c99961ccd` — `tmp = realloc(p, …); if (!tmp) return; p = tmp;` pattern at both sites; both functions are `void` so resize/expand fail silently rather than corrupt heap state. The `uint32s_bucket_expand` realloc fix had a sibling bug: `bucket->contents.vec.cap` was being mutated *before* the realloc attempt, leaving the cap doubled even on OOM — moved the mutation into the success branch. Also closed the adjacent calloc-fail at the `bucket->len == 3` transition (memcpy(NULL, …) crash on OOM).)_
  Kind: implement.

### 🔥 NEW Medium (divides-by-zero, leaks, uninit, format-mismatch)

- ✅ [RETR-S0092] **MEDIUM — Division-by-zero in 4 cited sites.**
  `menu/drivers/materialui.c:4727, 5566`, `menu/drivers/rgui.c:2473`, `menu/menu_setting.c:5773`. _(Bundle 43 — fixed in `dbb3f030c3` on `local/fixes-2026-04`. Triaged per-site rather than uniformly: materialui sites root-caused to `glyph_width` potentially rounding to 0 in `materialui_init_font` → added a `< 1` clamp immediately after the lroundf assignment, killing the class for 8+ similar `width / glyph_width` ticker divides in the same file (only 2 flagged, the rest are unflagged twins). rgui:2473 root-caused to `rgui_downscale_thumbnail` not guarding `max_width`/`max_height` (caller checks `image_src` dims but not the thumbnail size box) → top-of-function early-return matches the caller's existing failure path. menu_setting.c:5773 verified FP — `libretro_device_get_size` always seeds 2 entries (NONE + JOYPAD) before any conditional, so the mod-by-types at line 5785 cannot hit zero; clang-analyzer doesn't trace into the helper to learn the invariant.)_
  Kind: implement.

- ✅ [RETR-S0093] **MEDIUM — Memory-leak class (8 sites).**
  _(Bundle 28 — 7 of 8 fixed in `856758e6b8` on `local/fixes-2026-04`. Independent fix shapes per site, only theme is "the existing cleanup discipline missed one entry." Sites:)_
  - ✅ `core_backup.c:383` `backup_filename` — empty-string `strdup("")` returned non-NULL pointer; the early-out treated it as failure-without-cleanup.
  - ✅ `core_info.c:825/855` `core_info_cache_list` — `core_info_cache_list_free` only frees inner contents; outer struct needs separate `free()` (caller's responsibility, see canonical pairing in `core_info_cache_list_new`'s failure path). Both branches now match.
  - 🔄 `core_updater_list.c:928` `entry.local_info_path` — clang-tidy false positive. Walked the full ownership chain (set_paths/set_core_info allocate fields, push_entry transfers all six pointers on success, error label frees on failure); no leak path. Path-sensitive analyzer loses the field-by-field move in push_entry. Left for the next reproducer-driven pass.
  - ✅ `gfx/gfx_animation.c:783` — `gfx_animation_push_delayed` malloced a `gfx_delayed_animation_t` and handed it off as timer-callback userdata; `gfx_animation_push` silently rejected the tween as born-dead when `duration == 0`, leaking the userdata. Top-of-function guard now forwards `delay == 0` to `gfx_animation_push` directly (no malloc, no timer round-trip).
  - ✅ `menu/drivers/ozone.c:5170` `node` — `ozone_context_reset_horizontal_list` read `userdata` and allocated a fresh node when NULL. Only the `.lpl` branch later stored the node anywhere (RHMAP_SET_STR); the no-path early-continue and the `.lvw` branch leaked the freshly-allocated node. Hand ownership to the list immediately after `ozone_alloc_node` returns -- matches the canonical pattern at `ozone.c:13050-13064`.
  - ✅ `menu/menu_setting.c:2257-2258 + 2436-2437` — `config_uint_alt` and `config_string_alt` called `setting_*_setting` with `dont_use_enum_idx=true`; the constructor strdups internally on that path. Callers were ALSO strdup'ing each string before passing it in, so every alt-flavour setting allocated and immediately leaked one strdup of name and one of short_description (~16 calls each at startup, leak proportional to MAX_USERS). Stack-local snprintf buffers remain valid through the macro expansion; removing the caller-side strdup is safe.
  - ✅ `network/discord.c:851-859` `discord_json_next_strdup` — did `*out = strdup(s)` without freeing previous `*out`. A Discord IPC payload that repeats a key in the same object (well-formed JSON allows it) silently leaked the previous strdup. Helper now `free(*out)` before assigning. Callers pass `&local_var` initialised to NULL so the typical single-key path costs nothing (`free(NULL)` is a no-op).
  Closed 2026-09-26: 7 of 8 fixed; the eighth
  (core_updater_list.c entry.local_info_path) was traced as a clang-tidy
  false positive. Reopen only with a reproducer showing the leak.
  **Layman:** A handful of places forget to release memory when something fails; most are fixed and one remains.
  Kind: audit-fix.

- ✅ [RETR-S0094] **MEDIUM — Branch-on-uninitialized-value (3 sites).**
  _(Fixed `ab7f4d0f6e` on `local/fixes-2026-04`. All three sites the same shape: stack `char` buffer declared without initialiser, written only on some incoming paths, then read by the if-condition that decides what to do next.)_
  - ✅ `tasks/task_screenshot.c:444` `new_screenshot_dir` — written only inside `if (screenshot_dir && *screenshot_dir)`. Empty/NULL screenshot_dir + auto_screenshot_filename branch fell through to `!*new_screenshot_dir` reading garbage. Worst case: silent `path_mkdir` against arbitrary stack-leaked filename.
  - ✅ `verbosity.c:608` `log_directory` — written in two paths (override-active-with-slash branch + log_dir-non-empty branch). The override-active-WITHOUT-slash path leaves it unwritten but sets `log_file_path`, gating into the `if (log_directory[0])` test which then `path_mkdir`s an arbitrary stack content.
  - ✅ `menu/menu_displaylist.c:6848` `rom_buff` — filled by a for-loop bounded by `content_get_subsystem_rom_id()`. When zero ROMs are loaded the loop body never runs and the `if (*rom_buff)` test branches on garbage, occasionally appending a gibberish "[ROMs]" suffix to the subsystem-load menu entry.
  Kind: implement.

- ✅ [RETR-S0095] **MEDIUM — Float used as loop counter, 13 sites (12 cited + 1 missed):**
  `menu/menu_displaylist.c:16166/16193/16243/16269/16317/16344` (DROPDOWN_LIST), `menu/menu_displaylist.c:16509/16536/16585/16611/16658/16685` (DROPDOWN_LIST_SPECIAL), `ui/drivers/ui_qt_widgets.cpp:518` (UIntComboBox::populate — missed by audit), `ui/drivers/ui_qt_widgets.cpp:713` (UIntRadioButtons). _(Bundle 41 — fixed in `9498278d7e` on `local/fixes-2026-04`. All sites convert `for (float i = min; i <= max; i += step)` → `for (int j = 0; j <= n_steps; j++)` with `n_steps = (int)((max - min) / step)` computed up front, then `i = min + (float)j * step` derived inside the loop body. Same iteration count as before in non-pathological cases, but loop control no longer depends on float-add drift. ST_FLOAT variants use `(max + half_step - min) / step` to preserve the original termination intent. Step==0 guard collapses to a single iteration. Cluster too narrow for AUDIT-POLICY.)_
  Kind: implement.

- 🚫 [RETR-S0160] **MEDIUM — `bugprone-not-null-terminated-result` (5 sites) — verified FP.**
  `tasks/task_save.c:435`, `network/netplay/netplay_frontend.c:5097, 7773`, `gfx/drivers_shader/slang_cache.cpp:152, 154`. Triaged Bundle 40 (2026-04-27): all five clang-tidy false positives. `task_save.c` writes are binary headers (`"RASTATE"` magic, 4-byte block tags) into a serialization buffer that is never C-string-walked. `netplay_frontend.c` `memcpy(payload.nick, src, sizeof(payload.nick))` always copies a `strlcpy`-NUL-terminated source into a fixed-size NUL-padded wire field. `slang_cache.cpp:152, 154` build a binary hash input fed to `sha256_hash` — NUL termination would corrupt the hash. No code change.
  Kind: implement.

- ✅ [RETR-S0096] **MEDIUM — `bugprone-suspicious-string-compare` (10 cited sites).**
  _(Bundle 44 — fixed in `5e7692e5ce` on `local/fixes-2026-04`. Re-ran clang-tidy on the cited files post-compaction; authoritative current-snapshot lines are `core_info.c:1550`, `menu/menu_displaylist.c:2587/2695/2697`, `menu/menu_explore.c:534/564`, `network/netplay/netplay_frontend.c:3258/3299/6953`, `retroarch.c:799` — roadmap's earlier "3157, 3198, 6852" netplay cites and "1539" core_info cite were stale snapshots; the in-source `memcmp`/`strcmp`/`strcasecmp` calls without explicit zero comparison live at the listed lines today. All 10 verified correct-intent ("if differ from constant"): `_libretro` suffix detection, `ozone` driver name compare, `FILE_PATH_DETECT` placeholder, `.lpl` extension filter, db_name vs filename override, two netplay resim-needed signals, MITM session-id non-zero check, midi driver fallback writeback. No inverted-logic bugs found in this batch — the `if (memcmp(...))` shorthand is house style throughout the codebase, but the cited sites are the ones the linter calls out specifically. Mechanical close-out: append `!= 0` to each call. Re-ran clang-tidy: cluster cleared to zero. Build verified clean.)_
  Kind: implement.

- ✅ [RETR-S0097] **MEDIUM — `gfx/drivers/vulkan.c:5899` `bugprone-suspicious-memory-comparison` on `math_matrix_4x4`.**
  _(Bundle 39 — fixed in `9edf7ffa57` on `local/fixes-2026-04`. Switched compare from `memcmp(*quad->mvp, ...)` to `memcmp(quad->mvp->data, ..., sizeof(quad->mvp->data))` — narrows the compare to the bare `float[16]` and documents intent: bit-exact change-detection for descriptor-refresh skip, never a rendering bug if a false-positive "changed" verdict triggers an extra UBO upload.)_
  Kind: implement.

- ✅ [RETR-S0098] **MEDIUM — Sizeof-pointer-not-array, 3 sites in `gfx/gfx_widgets.c:380, 980, 1934`.**
  `bugprone-sizeof-expression`. _(Bundle 40 — fixed in `2760d936c8` on `local/fixes-2026-04`. Triaged as FP class: the FIFO is initialised at line 2126 as `MSG_QUEUE_PENDING_MAX * sizeof(disp_widget_msg_t*)` — entries are pointer-typed by design, so `sizeof(pointer)` is correct, not a buffer-size mistake. Three call-sites had drifted from the init-site style to the shorter `sizeof(msg_widget)` form, hiding intent from the reader and the linter. Switched all three to `sizeof(disp_widget_msg_t*)` so intent is explicit at the call-site. No behavioural change — pointer size identical either way; only textual form differs. Cluster too narrow (one file, two functions) for an AUDIT-POLICY entry per the 3-unrelated-files threshold.)_
  Kind: implement.

- ✅ [RETR-S0099] **MEDIUM — `bugprone-incorrect-roundings` (4 sites + 3 obvious neighbours).**
  _(Bundle 38 — fixed in `e1e0fd8e1d` on `local/fixes-2026-04`. Switched the cited sites from `(int)(x + 0.5f)` to `(int)lroundf(x)`. The idiom is wrong for negatives (truncates-toward-zero before adding 0.5) — current callers feed non-negative font sizes / scale factors so no behaviour-visible bug today, but the idiom is the wrong tool. Sites swept: `gfx/gfx_widgets.c:882, 886, 894` (cited 882; 886 + 894 are the same idiom three lines apart in the same function), `menu/drivers/materialui.c:8872`, `menu/drivers/ozone.c:9575-9576` (cited as 9566 in pre-drift ROADMAP), `menu/drivers/ozone.c:9750, 9752, 9753` (cited as 9742-9743). Other rounding-idiom sites in `materialui.c` (~12 occurrences) and `ozone.c` not flagged in the cited cluster — left for a separate sweep if clang-tidy re-flags them.)_
  Kind: implement.

- ✅ [RETR-S0100] **MEDIUM — `bugprone-signed-char-misuse` (5 sites).**
  `menu/cbs/menu_cbs_ok.c:4151`, `libretro-db/rmsgpack.c:371`, `menu/drivers/xmb.c:1921`, `menu/menu_explore.c:303-305`. _(Bundle 42 — fixed in `e629aaaac2` on `local/fixes-2026-04`. Each addressed at the right level: `menu_cbs_ok.c` declared `ret` as `int8_t` to match `config_save_overrides`'s return type instead of widening; `rmsgpack.c` made the intentional msgpack sign-extension explicit via `(int64_t)(int8_t)tmp.u8` plus a one-line comment so intent reads as deliberate; `xmb.c` changed the field type `char entry_index_offset` → `unsigned char` (the field stores 0/1/2 only, set at xmb.c:3502-3511); `menu_explore.c` cast through `(unsigned char)` to match the existing pattern at line 287-288 in the same file. Build verified clean. Cluster spans 4 unrelated subsystems (menu cbs, msgpack reader, xmb, menu explore) — too narrow for an AUDIT-POLICY rule entry, and the diagnostic itself already exists upstream.)_
  Kind: implement.

### ✅ Confirmations of prior items

clang-analyzer's path-sensitive trace confirmed these prior findings — not new, but elevated confidence (3rd independent signal in some cases):

- `gfx/common/wayland_common.c:296` `oi->width` NULL deref → matches **audit M8** (already roadmapped).
- `network/natt.c:314` `child->next` NULL deref → matches **audit C1** + **indie-review C-3** (cross-confirmed third time).
- `tasks/task_cloudsync.c:847, 849, 881, 1286` NULL derefs → matches **audit H3** + **indie-review C-3** path-traversal cluster.
- `tasks/task_overlay.c:647` `desc->next_index` NULL deref → matches **indie-review H3** (loader allocations leak class).
- `tasks/task_core_updater.c:633, 639` `download_handle` NULL deref → matches **indie-review H-2** (same UAF cluster as task_http).
- `menu/cbs/menu_cbs_right.c:223`, `menu_cbs_sublabel.c:1946`, `menu_driver.c:7349, 1330`, ozone.c (5 sites), xmb.c (6 sites), materialui.c (1 site) → all match the **indie-review C1 / audit S2** `MENU_LIST_GET_SELECTION(...)->size` cluster. clang-analyzer traced path-sensitive proof of NULL.
- `menu/menu_setting.c:9273, 9858, 10163, 10229, 3261` NULL derefs in setting handlers → adjacent to the audit H1 zombie-settings class.
- `menu/menu_displaylist.c:5176, 6789, 6870, 15317` NULL derefs → consistent with the menu coupling-and-NULL-handling pattern flagged in indie-review.

### 🛠 Tool gaps now closed / remaining

- ✅ [RETR-S0101] **`compile_commands.json` generated**
  (via `bear -- make`). clang-tidy + clazy now runnable.
  Kind: implement.

- ⏳ **clazy not yet run.** RetroArch's Qt UI is small (`ui_qt_widgets.cpp` only); clazy yield expected to be modest. Defer until needed.
- ⏳ **cppcheck `materialui.c` macro-config exhaustion** still not finished — clang-analyzer caught the materialui.c findings the cppcheck pass would have hit.
- ⏳ **Platform-conditional builds** (`HAVE_EGL=0`, console targets) still not verified — would resolve audit S3/S4/S7/S8.

### 🧮 Updated tally (cumulative across audit + indie-review + clang-tidy)

- **15+ Critical** (TLS off, network-cmd RCE, write_ram OOB, natt, webdav uninit, no-atomic-save cluster, malicious-savestate-overflow cluster, IPS/UPS patch NULL, audio mixer OOB, runahead OOB, location_drivers OOB ×3, translation_drivers OOB, input_config_bind_order OOB, scanline_even OOB ×2, core_option_manager OOB, plus the cross-cutting cluster items)
- **40+ High** (NULL derefs, UAFs, OOM null-checks, plaintext credentials, netplay weak-RNG and timing leaks, WebDAV digest parser issues, deref-before-check sweep ~30 sites, env-callback NULL hardening, 5+ Qt UI shader NULL derefs)
- **30+ Medium** (divides-by-zero, leaks, uninit branches, float-loop-counters, string-compare misuse, etc.)
- **15+ Tier-3 structural** (driver-pattern dedup, materialui split, dead vtable slots, configuration table-drive, etc.)

---

## 🧪 Test Audit 2026-05-18

Branch: `local/audit-2026-04` (doc fold-in) / `local/fixes-2026-04` @ `3a6278b94f` (Bundle 70 source).
Scope: 5 libcheck unit-test files (`libretro-common/test/{hash,lists,queues,string,utils}/test_*.c`, 2274 lines total).
Tools run: 2 parallel `test-audit-chunk` subagents (all 18 dimensions); pre-pass grep; orchestrator syntax-pass via libcheck shim.
Filtered by orchestrator: 1 build-break + 6 missing-`END_TEST` + ~35 weak-assertion + 4 misc actioned in Bundle 70; ~12 coverage gaps + 2 refactor candidates + 1 SUT-side gap deferred below; 2 chunk-A false positives logged.

Status markers per top-of-file legend (📋 / 🚧 / ✅ / 🔄 / ❌).

### 🧪 Tier-1 — coverage gaps in libretro-common SUT (real defensive gaps)

- ✅ [RETR-S0102] **HIGH — `lists/linked_list.c::linked_list_remove_*_matching` (3 functions) lack the NULL-callback guard that `get_*_matching` has.**
  `linked_list.c:159, 175` guards `if (!matches) return NULL;` in `linked_list_get_first_matching` / `linked_list_get_last_matching`; the three remove variants at lines 297, 322, 347 have no such guard, so `remove_first_matching(non_empty_list, NULL, NULL)` derefs NULL inside the iteration callback. No test currently exercises this path because the existing `*_function_null` tests only cover the empty-list case. **Fix shape:** add `if (!matches) return NULL;` early-return at the top of each of the three functions, mirroring the get variants. **Test sibling:** add three `test_linked_list_remove_*_matching_function_null` cases that build a non-empty list and call with NULL callback (asserting the function returns NULL and the list state is unchanged). Both fixes land on `local/fixes-2026-04`. _(Bundle 76 — `00e6d85d4e`: added the `!matches` guard to all three remove variants + non-empty-list `remove_{first,last,all}_matching_function_null` regression tests; verified load-bearing by reverting the guard → ASan SEGV. `linked_list.c` is vendored — guard is a candidate for upstreaming.)_
  Kind: implement.

### 🧪 Tier-2 — test-coverage gaps (no SUT change needed)

- ✅ [RETR-S0103] **MEDIUM — `linked_list.c` NULL-arg coverage gaps.**
  Missing tests for: `linked_list_add(NULL, value)` (early-return path), `linked_list_iterator_next(NULL)` (returns NULL per header), `linked_list_iterator_value(NULL)` (returns NULL per header). The codebase pattern is to have one `*_null` test per mutating function — these three are the gaps in the otherwise-complete coverage. Cheap to add (~6 lines each). _(Bundle 76 — `00e6d85d4e`: added `test_linked_list_add_null`, `_iterator_next_null`, `_iterator_value_null`.)_
  Kind: implement.

- ✅ [RETR-S0104] **MEDIUM — `linked_list.c::linked_list_foreach` callback args untested.**
  `_foreach_fn` in `test_linked_list.c:1153` ignores both the `index` and `value` arguments and only increments a counter. The contract that index runs 0..N-1 and value matches the inserted pointer is unverified. **Fix:** extend the callback to push (index, value) into a fixture array, assert the array contents after the call. _(Bundle 76 — `00e6d85d4e`: added `test_linked_list_foreach_args` with a dedicated capture callback asserting index 0..N-1 + value identity, leaving the existing `_foreach_fn` tests untouched.)_
  Kind: implement.

- ✅ [RETR-S0105] **MEDIUM — `lrc_hash.c::SHA1Digest` (in-memory SHA1) untested.**
  `test_hash.c::test_sha1` only exercises `sha1_calculate()` (the file-hashing path). The in-memory `SHA1Digest()` API diverges on Apple (uses `CC_SHA1`) vs other platforms (own implementation) — a broken non-Apple `SHA1Digest` would be invisible. **Fix:** add `test_sha1_digest` that calls `SHA1Digest((uint8_t*)"abc", 3, ...)` and verifies the canonical `A9993E36...` digest bytes. _(Bundle 76 — `00e6d85d4e`: added `test_sha1_digest` asserting the 20 raw digest bytes via `ck_assert_mem_eq`.)_
  Kind: implement.

- ✅ [RETR-S0106] **MEDIUM — `test_utils.c::file_crc32` boundary cases.**
  The `i < CRC32_MAX_MB` loop and the `nread < 0` error branch are never exercised — the 8-byte test fixture exits at the first `filestream_eof`. **Fix:** for the loop boundary, a `CRC32_BUFFER_SIZE`-sized (1 MiB) committed fixture under `test/data/` exercises one full iteration; for `nread < 0`, document as platform-dependent and leave with a comment naming the uncovered path. _(Bundle 76 — `00e6d85d4e`: added `test_crc32_file_large` covering the loop boundary via a runtime-generated >1 MiB temp file (no committed binary fixture, cross-checked against a one-shot `encoding_crc32`); the `nread<0` branch is left documented/uncovered as planned.)_
  Kind: implement.

- ✅ [RETR-S0107] **MEDIUM — `test_generic_queue.c` NULL-arg gaps.**
  `generic_queue_length(NULL)` is documented to return 0 (SUT line 197) but never tested with NULL; `generic_queue_remove(queue, missing_value)` "value not in queue → returns NULL" contract is unverified; `generic_queue_iterator(empty_queue, true)` "returns NULL" path also not tested. Cheap additions to `test_generic_queue_empty` (just append the three asserts). _(Bundle 76 — `00e6d85d4e`: appended `length(NULL)==0`, `remove(missing)==NULL`, `iterator(empty)==NULL` to `test_generic_queue_empty`.)_
  Kind: implement.

- ✅ [RETR-S0108] **LOW — `test_stdstring.c::test_string_char_classify` does not exercise `ISUALPHA` / `ISUALNUM` / `IS_XDIGIT` / `TOUPPER` / `TOLOWER`.**
  These macros are exported from `stdstring.h` but only `ISSPACE` / `ISALPHA` / `ISALNUM` get coverage. Spot-checks (`ck_assert(IS_XDIGIT('a')); ck_assert(!IS_XDIGIT('g'));`) extend the test from ~14 lines to ~25. _(Bundle 76 — `00e6d85d4e`: extended `test_string_char_classify` to cover ISUALPHA/ISUALNUM (incl. `_`), IS_XDIGIT (incl. non-hex `g`/`G`), and TOUPPER/TOLOWER.)_
  Kind: implement.

### 🧪 Tier-3 — refactor / cleanup

- ✅ [RETR-S0109] **MEDIUM — `tcase_add_checked_fixture` for the 3-element-list/queue setup.**
  `test_linked_list.c` has ~40 test bodies inline-constructing `linked_list_new()` + three `linked_list_add(list, _value_*)` calls; `test_generic_queue.c` has ~6 doing the equivalent for `generic_queue_*`. Extract to a per-tcase `setup_three_element_list` / `teardown_list` fixture pair registered via `tcase_add_checked_fixture`; individual tests needing different initial state still set up locally. Tests get shorter, intent gets clearer, run cost unchanged. _(Bundle 77 — `31e000b6eb`: added a `setup/teardown_three_element_{list,queue}` checked fixture in a dedicated "ThreeElement" tcase for the tests that all start from a fresh `[v1,v2,v3]` collection — 12 in `test_linked_list.c` (read-only reads, in-place set, iterator removal, foreach), 6 in `test_generic_queue.c`. The remove-family construction is handled instead by the `_build_list_arr` helper introduced for the loop-test sibling item below — those families need heterogeneous per-row inputs that a single fixed fixture cannot serve.)_
  Kind: implement.

- ✅ [RETR-S0110] **MEDIUM — `tcase_add_loop_test` parametrisation for `linked_list.c::remove_{at,first,last,all}*` families.**
  Seven families (remove_at, remove_first, remove_last, remove_all, remove_first_matching, remove_last_matching, remove_all_matching) each repeat the "build 3-element list / call remove(index_or_value) / verify remaining" pattern ~5 times for first/middle/last/only/not-found. ~35 near-identical bodies across the file. `tcase_add_loop_test` with a `{remove_arg, expected_size, expected_values[]}` table per family collapses each to ~10 lines. Big readability win; same coverage. _(Bundle 77 — `31e000b6eb`: all 7 families now drive a `tcase_add_loop_test` over a per-family `static const` table (3 row structs: index-keyed, value-keyed, predicate-keyed). The table rows carry the full input arrangement per row — so the matching families keep their original position-shuffled inputs — plus, for `remove_at`, the previously-unchecked return value (strictly stronger). Each row's list is built by `_build_list_arr` and checked by `_verify_list_arr` (the varargs `_verify_list` now delegates to the array form). `_value_{1,2,3}` switched `char*`→`char[]` so their addresses are compile-time constants usable in the static tables; pointer-identity semantics unchanged. Exact 96-check parity; a negative-control row mutation confirmed the loop assertions fire with the iteration index reported. Net ~600 fewer lines in the file.)_
  Kind: implement.

- ✅ [RETR-S0111] **LOW — `tmpnam()` → `mkstemp()` (POSIX) / `GetTempFileName()` (Windows) migration in `test_utils.c::test_crc32_file` + `test_hash.c::test_sha1`.**
  Bundle 70 added `remove()` cleanup but left `tmpnam` itself in place (CWE-377 TOCTOU race + glibc `-Wdeprecated-declarations` warning under `-Werror`). The full migration needs an `#ifdef _WIN32` shim because `mkstemp` is POSIX-only and the test suite has to build on both. Defer until the warning materialises as a build break, or fold into a "C89 portability shim" if one accumulates. _(Bundle 77 — `31e000b6eb`: extracted a shared `test/test_tmpfile.h` helper (`test_tmpfile_open` → `mkstemp`+`fdopen` on POSIX, `GetTempPathA`+`GetTempFileNameA`+`fopen` under `#ifdef _WIN32`) and routed all **three** call sites through it — `test_crc32_file`, `test_crc32_file_large` (added in Bundle 76), and `test_sha1`. Verified the glibc "the use of tmpnam is dangerous" link-time warning is gone. New shared header is fork-local test scaffolding; `mkstemp` compiled clean under the default GCC dialect with no feature-test macro needed.)_
  Kind: implement.

### 📝 Test-audit follow-ups (process/tooling)

- ✅ [RETR-S0112] **MEDIUM — TEST-AUDIT — orphan-test detection.**
  The `string_replace_substring` build break (test called 3-arg SUT signature 17 months after the SUT moved to 6 args) only surfaced via the test-audit shim syntax-pass. The libcheck suite has no CI hook in this fork's build matrix — Makefile.test is run by hand. **Fix shape:** wire `make -f libretro-common/Makefile.test` (or at minimum `-fsyntax-only`) into a `make audit-tests` target so a future SUT signature change that orphans a test is caught at the next audit pass instead of accreting silently. Could be one ROADMAP-level audit lane (`/audit --tests`) or a `Makefile.audit` recipe. _(Bundle 76 strongly corroborates this: the suite had never run to completion in this fork — libcheck was uninstalled, so Bundle 70's `-fsyntax-only` pass missed two undefined-reference link breaks (`strldup`, `path_is_directory`/`path_mkdir`), a GCC-15 `-Werror=discarded-qualifiers` break, and two latent NULL-on-UB segfaults. Bundle 76 installed `check-devel`+`lcov` and got the suite green end-to-end, but did NOT wire a `make audit-tests` CI hook — this item stays open for that.)_ _(Bundle 78 — `a55c5986e5` on `local/fixes-2026-04`: added a `build` target to `libretro-common/Makefile.test` that compiles + links all five suites via the existing `$(TEST_*_SRC)` vars but does **not** run them or lcov-cover — the cheap orphan-detector. Run `make -f libretro-common/Makefile.test build` each audit pass. Verified green on the current tree (all 5 link) and EXIT 2 with "too few arguments to function `linked_list_add`" when a stale-signature call is injected — i.e. it catches exactly the Bundle-70 compile-drift class and the Bundle-76 undefined-reference link class. Documented as the test-suite audit step in [`audit/README.md`](audit/README.md) "Quick reference — auditing the test suite". A standing CI hook in a hosted runner is still out of scope (this fork runs the audit by hand), but the by-hand orphan gate now exists and is documented.)_
  Kind: implement.

- ✅ [RETR-S0113] **LOW — TEST-AUDIT — chunk-agent missed 3 of 6 missing-`END_TEST` sites.**
  Chunk B reviewed `test_generic_queue.c` and did not flag the 3 missing `END_TEST` macros after the `remove_first` / `remove_middle` / `remove_last` test bodies. The orchestrator's shim-based syntax pass caught them. This suggests the chunk-review checklist should explicitly cite "verify START_TEST → END_TEST pairing via grep + line-walk" rather than rely on reading-flow detection — the missing macros don't break compilation in real libcheck (because libcheck's `START_TEST` macro emits a `static void name(...) {` opener and `END_TEST` emits `}`; without END_TEST, the next START_TEST's `static void` is nested into the current scope, which IS a UB compile error). Update the test-audit-chunk subagent prompt: add an explicit "structural-pair audit" item to the dimension 4 (Naming/AAA) section. _(Bundle 78 — global Claude config, no repo commit (user-approved self-modification 2026-06-10): added a grep-based **structural-pair audit** bullet to `~/.claude/skills/test-audit/references/dimensions.md` §4 (Naming & AAA) — count `START_TEST` vs `END_TEST` per file and line-walk any mismatch, plus flag defined-but-unregistered tests — and a matching explicit Procedure step (#5) in `~/.claude/agents/test-audit-chunk.md` telling the chunk agent to do the count with grep rather than reading-flow. Framework-aware (names the libcheck macros + pytest collection as the two instances). Closes the "reading-flow missed 3 of 6" gap by making the count a mechanical step. Lives in global config because the test-audit subagent is shared across all projects, not RetroArch-local.)_
  Kind: implement.

---

### 🧭 Strategic follow-ups (2026-07-04)

Forward-looking workstreams surfaced while reviewing the 88-bundle audit history — the backlog of *known* bugs is largely worked down, so these are the higher-leverage structural moves. Recorded as suggestions; none block current work.

- ✅ [RETR-S0114] **HIGH — Regression coverage for the shipped security-critical fixes.**
  The CRITICAL/HIGH security fixes in RA's own source shipped with **no regression test**, so an upstream re-sync or a refactor near the site can silently revert one and nothing catches it. Highest-value protection, in rough priority: `network/natt.c::natt_parse_desc_node` (hostile UPnP XML → NULL-deref / inverted recursion, `9953abc994`); `command.c` wire-driven OOB caps (`command_write_ram` 4096-byte cap; `command_read_ram`/`command_read_memory` `nbytes` overflow guard; `8aedb937f1`); `tasks/task_cloudsync.c` path-traversal reject (`..` / leading-slash manifest keys, `18b55ec71a`); save-state / replay parsers (`tasks/task_save.c::content_load_rastate1` block-size bounds + `input/bsv/bsvmovie.c` capacity checks, `1f59d9d31d`). **Shape:** one test per fix that feeds the malicious input and asserts the reject/cap path (would fail on pre-fix code). libretro-common-side fixes (rjson/archive) → a libcheck case under `libretro-common/test/`; RA-side parser fixes (save/BSV) → a `.ratst` replay or a small RA-side harness. Distinct from the TLS spec's own `test/net/` wiring (Phase 5) and the libcheck-utility suite (Bundles 70/76/77) — neither covers these fixes. Use `write-test`; land on `local/fixes-2026-04`.
  Progress (2026-07-04): First fix covered — cloud-sync manifest-key path-traversal (18b55ec71a). Extracted the inline guard in task_cloud_sync_fetch_server_file into a pure, dependency-free predicate cloud_sync_manifest_key_path() (tasks/task_cloudsync_path.{c,h}; wired into Makefile.common + griffin.c), and added samples/tasks/cloudsync/cloudsync_path_safety_test.c. Unlike the sibling archive_name_safety_test copy-oracle, the new test #includes the REAL predicate source, so a revert fails it (verified: pre-fix strchr(key,'/')+1 segfaults on NULL/'/'-less key; 20/20 cases pass on fixed code). Wired into local-CI.sh job_samples_tasks + Linux-samples-tasks.yml. Commit 89ae09c85d on local/fixes-2026-04. Remaining: command.c wire OOB caps (8aedb937f1), natt.c hostile UPnP XML (9953abc994), save/BSV parsers (1f59d9d31d).
  Progress (2026-07-04b): Second fix covered — save-state rastate block-size bounds (1f59d9d31d, tasks/task_save.c::content_load_rastate1). Same extraction shape as the cloudsync work: pulled the little-endian decode + align-and-bounds check into a dependency-free TU (tasks/task_save_rastate.{c,h}; wired into Makefile.common + griffin.c), had content_load_rastate1 call them (behaviour-preserving, verified by full build+link), and added samples/tasks/save_rastate/rastate_bounds_test.c which #includes the REAL predicate. Verified: 20/20 assertions pass on fixed code; a reverted always-accept predicate fails 5 reject cases; predicate is C89-clean under -Wextra; local-CI samples-tasks green. Wired into local-CI.sh + Linux-samples-tasks.yml. Commit d1f64ca1c8 on local/fixes-2026-04.
    Scoping decision (Simplicity-First): the OTHER guards in 1f59d9d31d and 8aedb937f1 were deliberately NOT given extracted predicate-tests. bsvmovie.c key/input_event_count caps and replay_set_serialized_data loaded_len are one-line `count <= capacity` / `len >= header` comparisons; a pure predicate for `x <= cap` is a tautology and a copy-oracle for it catches nothing a re-sync merge-conflict would not already surface (the real risk there is the capacity CONSTANT drifting from the array, which a value-predicate cannot see). command.c nbytes cap is borderline (only the 40+nbytes*3 overflow threshold is interesting) — deferred, low marginal value. natt.c::natt_parse_desc_node is a structural parser rewrite over an rxml tree, not a pure value predicate — it needs a mock-XML harness, a different pattern from samples/tasks; left as a separate future item. Extraction-tests are reserved for the fixes whose logic is subtle enough that a wrong edit is plausible and un-eyeballable (bounds/overflow arithmetic), which is where they earn their keep.
    Remaining: natt.c hostile UPnP XML (9953abc994, needs mock-rxml harness); command.c wire OOB caps (8aedb937f1, low marginal value). bsvmovie/loaded_len intentionally closed as not-worth-extracting per the scoping note above.
  Progress (2026-07-04c): Third fix covered — UPnP IGD description parser (9953abc994, network/natt.c::natt_parse_desc_node). This one is not a pure value-predicate (it walks an rxml tree, has side effects, calls a static helper), so instead of a predicate-TU the self-contained walk (natt_parse_desc_node + its only caller-helper natt_build_control_url) was split out of natt.c into network/natt_desc.{c,h} — a pure refactor (natt.c +1/-98, calls the extern; full build+link verified). samples/tasks/natt_desc/natt_desc_parse_test.c #includes the REAL parser and drives it with hand-built hostile rxml trees (NULL node, empty-root leaf, childless <service>, NULL serviceType/controlURL data) plus valid deeply-nested WANIPConnection/WANPPPConnection cases (full-http and relative controlURL). Verified: 13/13 pass on fixed code; the pre-fix parser segfaults the hostile-tree cases (exit 139 — confirms both the child->next-on-NULL crash and, had it survived, the inverted-recursion miss). Standalone build links compat_strl.c for strlcpy_retro__; string helpers are header-only INLINE. Wired into local-CI.sh + Linux-samples-tasks.yml. Commit 31d115cc93 on local/fixes-2026-04.
    Status of the backlog: the three subtle/high-value fixes are now locked (cloudsync path-traversal 89ae09c85d, rastate block-bounds d1f64ca1c8, natt UPnP parser 31d115cc93). Remaining: ONLY command.c wire OOB caps (8aedb937f1) — deliberately deferred as low marginal value (the interesting bit is a single 40+nbytes*3 overflow threshold; the rest is a bind-to-loopback default + straight <= caps). bsvmovie capacity checks + replay loaded_len stay closed-as-not-worth-extracting per the 07-04b scoping note (trivial <=/>= comparisons; a copy-oracle catches nothing a re-sync merge-conflict would not). This item is effectively complete for its stated "highest-value protection" goal; leaving it 📋 pending a call on whether the command.c cap warrants a small overflow-threshold test.
  Closed 2026-09-26 after checking local/fixes-2026-09, the branch
  re-synced from upstream on 2026-09-25:
  - cloud-sync path-traversal and UPnP parser tests survived and run in
    local-CI.sh's samples-tasks job, which passed today.
  - The rastate test and tasks/task_save_rastate.{c,h} did NOT survive.
    Upstream fixed content_load_rastate1 itself in 43d6fe0caf4
    (2026-07-31), bounds check before alignment, and the sync took
    upstream's version. The protection is in place; its test is gone.
    Not re-extracted: that would fork upstream's code again, against
    RETR-S0115's drift goal.
  - command.c caps survived (COMMAND_READ_NBYTES_MAX, COMMAND_WRITE_RAM_
    MAX_BYTES). With nbytes capped, 40 + nbytes * 3 cannot overflow, so
    a test would only restate the cap. Decided: no test.
  **Layman:** The most serious security fixes have no automated tests, so a future change could quietly undo them.
  Kind: test.

- 🚧 [RETR-S0115] **MEDIUM — Upstreaming backlog for the clear-cut fork fixes (branch-drift reduction).**
  Many shipped fixes are plain `libretro/RetroArch` bugs, not fork-specific, yet they live only on `local/fixes-2026-04` — so they (a) help no other libretro user and (b) accrue merge debt as the fixes branch drifts from upstream `master` (already ~76/24 commits diverged at Bundle 67). The vendored-blocked items (`libretro-common/file/config_file.c` atomic write, `formats/json/rjson.c` `(json+1)`, `file/archive_file.c` NULL backend) are *only* fixable by upstreaming — they sit 🔄 today for exactly this reason. **Shape:** keep a tracked list of upstream-PR candidates (seed: the security fixes above + the `linked_list.c` NULL-guard flagged in Bundles 76/77 + the three vendored-common items) and PR them against upstream on a cadence; each merged PR lets the next re-vendor drop a local edit instead of clobbering it. Pairs with a periodic `local/fixes-2026-04` rebase-onto-`master` to bound drift. (Upstreaming is stated as policy in the header + per-item asides today, but there is no single tracked backlog — this is that tracker.)
  User request 2026-09-25: share worthwhile fixes with the RetroArch
  team. Sequenced after RETR-0003 (upstream sync). Replaying the 94 fork
  fixes onto current upstream shows which ones upstream still lacks, and
  a PR must target current `master`. The candidate list goes to the user
  before any PR is opened, since PRs are public under `milnet01`.
  User decisions 2026-09-26: send A–F as separate upstream PRs and file the G issue reports.
  - Each PR body says it is AI-assisted (Claude Code), reviewed and build-tested on the fork.
  - The user reviews each PR's title and body before it is opened.
  - PRs: A `pr/tls-verify-by-default`, B `pr/netcmd-local-hardening`, C `pr/untrusted-file-checks`, D `pr/crash-safe-saving`, E `pr/crash-and-leak-fixes` (may split E1/E2), F `pr/cloud-sync-robustness`.
  - Issues G: run-ahead predictable temp name (RETR-0006), core-updater worker race (RETR-0005), and two for libretro-common, linked_list NULL callback (RETR-0007) and atomic-write loss (RETR-0009).
  - Branches are prepared from upstream/master in the worktree /mnt/Games/Scripts/Linux/ra-pr. Drafts are in /mnt/Games/Scripts/Linux/ra-pr-drafts/.
  - Nothing is pushed or opened until the user approves the drafts.
  User update 2026-09-26: the user will NOT review the PR and issue
  drafts ("I will go with your recommendations regardless"). The session
  reviews each branch and draft itself, records the final drafts in
  `docs/private/upstream-prs/`, then pushes the pr/* branches and opens
  the PRs and issues. This supersedes the earlier review-first decision.
  Paused 2026-09-26 at the user's request. Record only; nothing is pushed or opened yet.
  State: a background agent was preparing the local branches pr/* in worktree /mnt/Games/Scripts/Linux/ra-pr, with drafts in /mnt/Games/Scripts/Linux/ra-pr-drafts/. Its result was not yet reviewed.
  Next session:
  1. Check which branches and drafts exist and are complete; redo any missing ones.
  2. Review each branch (topic-only diff, `make -j4`, C89 build of touched files) and each draft.
  3. Record the final drafts in `docs/private/upstream-prs/`.
  4. Push the branches and open the PRs and issues. The user has pre-approved this and will not review.
  2026-09-26: the six PR branches are built (all pass a full `make -j4`) and the drafts are recorded in `docs/private/upstream-prs/`. README.md there has the branch/commit table, the pre-open checklist, and what the drafting found. NOT opened, per the user.
  Next session:
  1. Run the checklist, then push and open.
  2. Port three drafting improvements back to `local/fixes-2026-09`: the save.c SRAM atomic write, `content_replace_file`, and the cloud-sync framing helper.
  3. Decide on a netcmd remote-access setting before opening B.
  User decisions 2026-09-26 (later): open the six PRs and four issues
  now, after the pre-open checklist. PR B goes as drafted; its body
  already offers a LAN-access setting if maintainers prefer one.
  Opened 2026-09-26, after the checklist: each branch is one commit and
  merges cleanly into upstream/master ffa4ec336a; every changed .c file
  builds with C89_BUILD=1, except files whose headers this machine lacks
  (caca, sixel, DOS vga, emscripten audioworklet, mbedtls under C89_BUILD)
  or whose generated Wayland headers are not C89; the mbedtls backend
  builds normally and its diff was read for C89. PRs: A #19626, B #19627,
  C #19628, D #19629, E #19630, F #19631 (libretro/RetroArch). Issues:
  RetroArch #19632 (RETR-0006), #19633 (RETR-0005); libretro-common #232
  (RETR-0007), #233 (RETR-0009). Still owed: port the three drafting
  improvements back to local/fixes-2026-09, and follow up on review.
  2026-09-26: the three drafting improvements are ported to
  local/fixes-2026-09 in d605dc0148: SRAM atomic write (save.c), shared
  content_replace_file (task_save.c), and one cloud_sync_http_body_is_framed
  for WebDAV, S3 and Google Drive. The fork keeps its stricter check (body
  length must equal Content-Length), where PR F only checks the header is
  present. Local gate: all five Linux jobs pass. The C89 build with
  --enable-s3 found three older C89 errors in s3.c, fixed in 3656dc8510.
  Still owed: follow up on upstream review of #19626-#19631.
  Upstream status 2026-09-26 (checked with gh): merged into master by
  LibretroAdmin, no review comments: E #19630 (67c857e163, 14:18 UTC),
  F #19631 (891d09385c, 15:18), C #19628 (4ee62a575f, 15:22).
  B #19627 was closed unmerged. The maintainer re-implemented it as
  separate commits: b5172edaa1 adds network_cmd_bind_address, default
  empty (still all interfaces), so the loopback-by-default part was not
  taken; fa49a43dc2 bounds READ/WRITE_CORE_RAM to the memory region with
  a 16 KiB read cap; 788be8dbae is the rcheevos memmove fix. The config
  chmod 0600 landed as e4ed924601 and was reverted in 6de51c466c, since
  credentials now go to retroarch-keychain.cfg, which is already private.
  A #19626 is open; CI PSVita and CI 3DS fail building network/tls_log.c:
  net_socket_ssl.h uses ssize_t without a header that defines it there.
  Needs a fix pushed to pr/tls-verify-by-default.
  D #19629 is open; its one failure is msys2 UCRT64, which died
  downloading packages (mirror timeout), not a code error. A re-run is
  needed; only a maintainer can trigger it.
  Issues #19632, #19633 and libretro-common #233 have no replies.
  libretro-common #232 has a first-time contributor offering a PR.
  Still owed: fix A's ssize_t build error; decide whether the fork keeps
  its loopback bind or adopts upstream's setting at the next sync.
  Update 2026-09-26: A #19626 was merged at 16:36 UTC (ba4c8b0798) by
  LibretroAdmin, despite the PSVita/3DS build failures on the PR. The
  maintainer followed up with 8251314c43 (system-clock hint on certificate
  date failures). On master, net_socket_ssl.h still includes only stdlib.h,
  boolean.h and retro_common_api.h before declaring ssize_t, so the console
  builds may now be broken upstream. The PSVita/3DS CI on master was pending
  when checked. If it fails, the fix is a small follow-up PR adding the
  ssize_t header, and it needs the user's go-ahead.
  Cold read of D #19629 (head c08c575b2c), 2026-09-26, done by the
  ants-projects-hub-website session. #1-#4 below were re-checked here
  against the PR code.
  - HIGH: task_save_handler_finished ignores intfstream_close's result,
    then renames the .tmp over the good state. A close-time failure
    (rzip's last chunk, a full disk) leaves a truncated state reported as
    saved. content_auto_save_state has the same defect.
  - MEDIUM: content_replace_file deletes the destination after ANY first
    rename failure, on every platform. On POSIX, a rename that fails for
    another reason deletes the good save and leaves only the .tmp, which
    RetroArch never loads. Gate the delete on _WIN32.
  - MEDIUM (pre-existing, libretro-common #233 / RETR-0009):
    filestream_write_file_atomic deletes both files when the retry fails,
    and #19629 moves uncompressed SRAM onto it.
  - LOW, unverified: the unload auto-save and a manual Auto-slot save may
    share the .auto.tmp path.
  - LOW: the ".tmp" append is silently dropped at PATH_MAX_LENGTH-1.
  Fix: push commits to pr/crash-safe-saving. That is public, so it needs
  the user's go-ahead.
  Decisions 2026-09-26 (user deferred items 2 and 3 to the session):
  - A #19626 needs nothing from us. The maintainer fixed the console
    build himself in b9119c03ff "net_socket_ssl.h: include net_compat.h
    for ssize_t".
  - D #19629: the cold-read fixes are pushed to pr/crash-safe-saving as
    1c344c0def. A failed close now fails the save. The destination is
    deleted before a retry only when the .tmp exists, and
    filestream_write_file_atomic keeps the .tmp when the destination is
    gone. A path too long for ".tmp" is refused (content_tmp_path).
    Tested: full build, C89 for the touched files, and two SAVE_STATE
    commands with the 2048 core. The same fix is cherry-picked onto
    local/fixes-2026-09, whose d605dc0148 carried the same code.
    Not addressed: the unverified shared-.auto.tmp race.
  - Network command bind: at the next upstream sync, take upstream's
    network_cmd_bind_address (b5172edaa1) in place of the fork's
    hard-coded loopback bind, and set the fork's default to "127.0.0.1".
    That keeps the fork's local-only behaviour through upstream's own
    setting, so the only fork diff left is the default value.
  2026-09-28, user-approved second batch, opened on upstream/master
  41caa78885: #19648 re-applies tls_verify_mode on every settings load
  (fork 9552e7e2f0, RETR-0008); #19649 takes the netplay salt from the
  OS CSPRNG and compares the password hash in constant time (fork
  c6d9f37dc7, adapted: CryptGenRandom for XP-era Windows toolchains,
  BCryptGenRandom only on UWP, /dev/urandom on macOS). Both built with
  make -j4 and C89; the salt helper also ran on the Windows test machine
  (ssh wintest). #19629 is still open with no activity since 2026-09-26.
  Owed: port the adapted netplay helper back to local/fixes-2026-09.
  2026-09-28, #19629 Windows check: filestream_write_file_atomic from
  pr/crash-safe-saving (1c344c0def), cross-compiled with mingw-w64 and
  run on the Windows 10 22H2 test machine (ssh wintest). All four cases
  pass: a new file is written; an existing file is replaced through the
  delete-and-retry path with no .tmp left; a destination held open by
  another handle, and a read-only one, both fail with the old contents
  kept and no .tmp left. content_replace_file (task_save.c) was not
  exercised. Posting the result on #19629 waits on the user.
  Progress (2026-10-01): #19648 merged upstream as 61b0a7eb28, with a
  maintainer follow-up (3d5e4b5): hand the TLS mode to the backend only
  for the live settings, because config_save_overrides() loads the base
  config into a scratch copy. The fork had that bug too; fixed on
  local/fixes-2026-09 as 4019de3b24 (gate passed, pushed; not run live).
  #19649 closed: the maintainer landed their own version as 280094a,
  built on libretro-common's new crypto library and crediting the PR.
  The planned port of the PR code into the fork is cancelled; the fork
  keeps c6d9f37dc7 until the next upstream sync brings 280094a. #19629
  still open, no reviewer reply yet. Website session told.
  2026-10-01: RETR-0006's fix opened as #19660 (branch
  pr/runahead-private-tmpdir, 75e4782b78), fixing issue #19632. The
  user pushed with --no-verify: the pre-push secret scan flagged only
  upstream's own public commits, reported to the claude-config session.
  A running list of next candidates is now in
  docs/private/upstream-prs/README.md, Candidates.
  2026-10-01: #19661 opened, gl GL_STREAM_DRAW (RETR-0016), the first
  performance PR.
  2026-10-01: RETR-0017's fix opened upstream as #19664
  (pr/sighandler-safe-exit, 4d77bf497d).
  2026-10-01: upstream PRs checked: #19629, #19660, #19661, #19664 and
  libretro-common #234 all open, no new activity. The upstream merge
  (3df84da461) brought in network_cmd_bind_address, and the fork's
  default is now "127.0.0.1" through it, as decided 2026-09-26; it also
  brought 280094a, so the fork now runs upstream's netplay salt instead
  of c6d9f37dc7. New candidate: upstream WebDAV still sends a fixed
  cnonce "1a2b3c4f"; the fork's per-login cnonce could go upstream,
  ideally on upstream's new crypto_random_bytes.
  2026-10-01: the WebDAV fixed-cnonce fix opened upstream as #19666
  (pr/webdav-random-cnonce, c76212a34d), on upstream's
  crypto_random_bytes. Tested against a local server that checks the
  digest: master sends cnonce 1a2b3c4f, the branch a new one per run, and
  both logins are accepted.
  2026-10-01: a survey of all fork-only commits against upstream found
  two clear candidates, both opened after a valgrind red/green run:
  #19667 pr/screenshot-dir-init (bfa74954e6; uninitialised
  new_screenshot_dir, master wrote the PNG into a garbage-named
  directory, 55 valgrind errors to 0) and #19668 pr/core-option-cats-size
  (c5bb0425b1; categories array sized by option count, 35 invalid writes
  to 0 with a four-category one-option test core). The rest of the
  survey is RETR-0019 and RETR-0020. Open upstream PRs now: #19629,
  #19660, #19661, #19664, #19666, #19667, #19668; libretro-common #234.
  Checked 2026-10-01 (later): #19629, #19660, #19661, #19664, #19666,
  #19667, #19668 and libretro-common #234 all open, no maintainer
  comments or reviews. CI: #19660 and #19661 green; #19666-#19668
  still running. #19664's one failure is CI webOS, a GitHub HTTP 500
  downloading the webOS SDK, not the change.
  Progress (2026-10-02): LibretroAdmin merged #19668, #19667,
  #19661 and #19666 on 2026-10-01, with no review comments. #19629,
  #19660, #19664 and libretro-common #234 still open, no maintainer
  reply. #19678 opened (pr/scan-core-match, RETR-0016).
  Progress (2026-10-02): #19678 (scan core-match) merged the
  same day it opened. Opened #19679 (Turbo Bind bounds), #19680 (S3 key
  encoding), #19681 (unchecked allocations) and #19682 (GET_LANGUAGE
  without HAVE_LANGEXTRA), each one commit on upstream/master
  861bd6a089, built with make -j4 and cold-read clean before opening.
  2026-10-02: opened #19683, replay checkpoint double free and
  overrun (RETR-0019, fork aab917b1d2). Merges cleanly with #19681.
  2026-10-02: the failed "CI Linux samples/tasks" run on #19678
  (run 36973077387, f79e1bf804) is not ours: a ThreadSanitizer data race
  in task_update_installed_cores_handler (tasks/task_core_updater.c,
  update_installed_scan_test). Master failed the same way before it
  (runs 36971932804, 36969136139), and one master run in between
  passed. The maintainer was reworking the core updater that day (e.g.
  fa36171d92, completion flags atomic). No action. If #19683's run
  fails on the same race, comment that on the PR; no fix from us.
  Progress (2026-10-02): #19685 opened (pr/replay-checkpoint-dedup,
  5d702ed87d), six more damaged-checkpoint fixes, stacked on #19683
  (RETR-0019). Draft: docs/private/upstream-prs/pr-replay-checkpoint-dedup.md.
  2026-10-02: #19689 opened, AppStream metainfo releases 1.20.0 to
  1.22.2 (RETR-0020). #19683 and #19685 CI still running at the time.
  2026-10-02: #19685 CI "samples/tasks" failed: its ASan step lacked
  allocator_may_return_null=1, so the unallocatable legacy-checkpoint
  case aborted. Fixed in f99ba62444 (fork 04868b553f), reproduced red
  and checked green locally. Its "samples/gfx" failure was upstream code
  mid-change (retro_atomic_exchange_int); master's later run passed.
  #19683 is fully green.
  2026-10-02: #19691 opened (menu selection bounds, RETR-0019). #19689's
  "CI Linux TSan [sample suites]" failure is upstream's: that workflow
  was added in bfb6bb0a58 and its own master run failed the same way
  (rh264/rh265 lossless tests).
  2026-10-02: CI checked on #19683, #19685, #19689 and #19691. All
  pass except "TSan, the threaded sample suites" on #19685, #19689 and
  #19691; that workflow's own master run (bfb6bb0a58) and another
  contributor's PR fail it too, so it is not ours. #19683's run predates
  the workflow. None merged yet.
  2026-10-02: two more candidates logged in
  docs/private/upstream-prs/README.md, both live on upstream master
  20df49def8, both awaiting the user's pick. (1) Replay file parsing
  hardening, fork 30ef35574d; recommended as one PR with
  pr/replay-index-gc, stacked on #19685. (2) Menu selection bounds,
  fork 33eef2765b; recommended as a second commit on #19691. The
  replay-index-gc PR was approved but its gh pr create was refused by
  this session's auto-mode classifier; the branch is pushed.
  2026-10-03 check (gh): merged 2026-10-02 by LibretroAdmin: #19679
  (Turbo Bind bounds), #19681 (unchecked allocations). #19680 (S3 key
  encoding) closed but landed as 5c34f32 with our authorship. #19682
  closed: bug confirmed, fixed differently on master (reports the
  stored language, English, instead of returning false). Still open,
  no maintainer comments: #19629, #19660, #19664, #19683, #19685,
  #19689, #19691. CI: #19664's failure is a webOS SDK download HTTP
  500. #19689 and #19691 fail TSan only on upstream's rh264/rh265
  tests. Correction to 2026-10-02: #19685 also fails TSan in our own
  bsv_replay_init_test, the unallocatable legacy-checkpoint lane.
  tools/tsan-samples.sh (new upstream, bfb6bb0a58) runs it without
  allocator_may_return_null=1, so TSan aborts on the 1<<62 malloc
  instead of returning NULL. Needs a fix pushed to
  pr/replay-checkpoint-dedup; waits on the user. The replay-index-gc
  PR is still not opened.
  2026-10-03 (user-approved): #19685's TSan fix pushed to
  pr/replay-checkpoint-dedup as 27d2ba37f9. bsv_replay_init_test sets
  allocator_may_return_null=1 via __tsan_default_options. Run as
  tools/tsan-samples.sh runs it: fails without the change, passes with
  it; plain and ASan+UBSan builds pass. CI had not started on the new
  head when checked. pr/replay-index-gc is stacked on the old head
  f99ba62444 and needs a rebase onto 27d2ba37f9 before it is opened.
  2026-10-03 (user-approved): pr/replay-index-gc rebased onto
  27d2ba37f9 (index fix now 8651a11c1e), plus the replay parsing
  hardening (fork 30ef35574d, without local-CI.sh) as 0f89f8be55.
  Force-pushed with a lease and opened as #19694, stacked on #19685.
  Replay test passes plain, ASan+UBSan, STATESTREAM ASan and TSan;
  make -j4 clean. Menu bounds (fork 33eef2765b) added to #19691 as
  45d7548f2b, PR body updated. On a --disable-qt build,
  menu_playlist_nav_test passes, and fails lane_entry_past_end with the
  menu_driver.c change reverted. Open upstream: #19629, #19660, #19664,
  #19683, #19685, #19689, #19691, #19694.
  2026-10-03: #19683, #19685 and #19694 now conflict with upstream
  master in input/bsv/bsvmovie.c (and uint32s_index.c for #19694), so
  GitHub runs no CI on #19685 or #19694. On 2026-10-02 LibretroAdmin landed five replay
  commits of their own: d7c14a0ac8 (checkpoint sizes held to the
  header, #19683's subject), c6f3adb51a (undefined index refused,
  superblock_seq_len, no-layout replay refused, and the additions[len-1]
  lookup that is #19694's first fix), b12ae7c1ee (statestream
  allocation failures, uint32s_index_new NULL), 82d728d59e, 35080c9ffc.
  None cites our PRs, and none of our PRs has a comment. Much of #19683,
  #19685 and #19694 is likely now redundant; which fixes are still live
  on master is not yet checked. Awaiting the user's decision.
  2026-10-03 (user-approved): what is still live of the replay work
  is rebuilt on upstream master a1dfb374d1 as one commit, 65f7674a8b on
  pr/replay-parsing, opened as #19695 (mergeable, CI started). It keeps
  the parsing hardening and three #19685 fixes (last_save_size, legacy
  frame allocation, failed-decode cur_save_valid). It drops what the
  maintainer's d7c14a0ac8 / c6f3adb51a already fixed, and updates the
  verbatim copy in bsv_checkpoint_bounds_test. All replay suites pass
  (plain, ASan, STATESTREAM, TSan). Reverting each hunk alone turns a
  lane red for 14; seven are not caught by any lane, and the PR body
  lists them. #19683, #19685 and #19694 closed with a note pointing at
  #19695.
  Checked 2026-10-05: #19691 (menu selection bounds) and #19689
  (metainfo releases) merged. #19695 (replay parsing) and #19696
  (net_http https-to-http redirect) were closed by LibretroAdmin after
  landing our commits on master under our authorship (ee8a24a447,
  217c50838e); the maintainer added follow-up 73dde88f91. Still open:
  #19629 (now conflicts with master in file_stream.c and task_save.c,
  needs a rebase), #19660 and #19664 (both merge cleanly; #19664's one
  failed check is a webOS SDK download HTTP 500 in upstream CI, not our
  code). Issues #19632, libretro-common #232 and #233 open, no replies.
  2026-10-05: #19629 rebased onto master (fc668d5f04, user-approved).
  task_save.c keeps our temp-file block over master's new hand-over of
  the state to the callback. file_stream.c takes master's version:
  c24fd90825 fixed libretro-common #233 upstream, so the PR no longer
  changes it. Full -j4 build clean; headless 2048 run replaced the state
  by rename twice and saved .srm on quit, no .tmp left. PR body updated.
  Mergeable; upstream CI running.
  2026-10-05: closed libretro-common #233 with a comment (user-approved):
  fixed for the built-in VFS by c24fd90825, resynced to libretro-common
  2026-10-03. Residual named in the comment: under a frontend VFS
  (filestream_rename_cb), a failed retry after the delete still loses
  both files; offered a patch if the maintainer wants it.
  2026-10-05: opened RetroArch PR #19711 (user-approved), fixing upstream
  issue #19642: the quit controller combo skipped Confirm Quit because
  it counts on every held frame. Branch pr/quit-combo-confirm,
  796ebb9518, on master e6ba0e6e2f. Red then green with the test joypad
  driver (headless); C89_BUILD=1 clean. Draft:
  docs/private/upstream-prs/pr-quit-combo-confirm.md.
  2026-10-05: #19711's commit amended to fc7f0d2f49 (was 796ebb9518)
  to carry the Co-Authored-By line; code unchanged. User force-pushed.
  2026-10-08: opened seven RetroArch PRs from RETR-0028's fixes, one
  defect each, on upstream master 38d7bdf492: #19737 pipewire mic NULL,
  #19738 content info NULL path, #19739 gl3 empty link log, #19740
  glslang scratch leak, #19741 savestate thumbnail strdup leak, #19742
  playlist push thumbnail flags (lane red on master, green fixed),
  #19743 translation BMP bounds (body explains the stride and frame-size
  changes). Each built with make -j4, no warnings in its file. Turbo
  skipped: upstream already guards -1. Rows in
  docs/private/upstream-prs/README.md.
  Checked 2026-10-08: #19711 (quit combo) merged 2026-10-07. #19737
  (pipewire mic NULL), #19740 (glslang scratch leak) and #19741
  (savestate thumbnail strdup leak) merged 2026-10-08. Still open:
  #19738, #19739, #19742, #19743, #19712, #19713, #19714.
  2026-10-08: opened eight RetroArch PRs from RETR-0029's out-of-memory
  fixes, one defect each, on upstream master 5d6fbbee8f: #19744 gl3 chain
  passes, #19745 vulkan chain passes, #19746 realloc_checked, #19747
  vulkan unmapped buffer node, #19748 keysym table calloc, #19749 gl2/gl3
  init NULL check, #19750 win32 Add Files realloc (mingw syntax check
  only), #19751 rsx rsxMemalign (not compiled). Linux branches built with
  make -j4, no warnings in their files. The ninth, config_string_options,
  was not sent: upstream's new static-buffer callers make the fix wrong
  there. Rows in docs/private/upstream-prs/README.md.
  Checked 2026-10-08, later: #19738 (content info NULL path), #19739
  (glcore empty link log), #19742 (playlist thumbnail flags) and #19743
  (translation BMP bounds) merged, so all seven RETR-0028 PRs are in.
  No maintainer comments on any open PR. Still open: #19629, #19660,
  #19664, #19712, #19713, #19714 and #19744-#19751.
  Checked 2026-10-09: all eight RETR-0029 PRs merged, #19747 on
  2026-10-08 and #19744-#19746, #19748-#19751 on 2026-10-09. #19713 and
  #19714 (replay) merged 2026-10-09. No reviews or maintainer comments.
  CI failures on them all trace to upstream master, not our changes:
  record_driver.c thread_wrapper_active compile error (DOS, Emscripten),
  video_thread_state_check on recording_dump_frame, a TSan race in
  vulkan_get_flags, thread_elevation sample, and gl3_shader_status
  failing on a missing GL/gl.h (also red on master 5d6fbbee8f). Windows
  ARM64 failed at git checkout. So #19744's gl3_chain_alloc test never
  ran in upstream CI. #19714 merged with its CI still queued. Still
  open: #19629, #19660, #19664 (webOS fail is the NDK download), #19712.
  2026-10-09 (user-approved): opened five RetroArch PRs from RETR-0030's
  fixes, one defect each, on upstream master 9312a11000: #19757 3DS
  ctr_load_texture NULL image, #19758 PS2 font allocations, #19759
  Network RetroPad test-file shift (red/green under UBSan), #19760
  save.c recovery struct tm, #19761 Vita shader log. #19759 and #19760
  built with make -j4, no warnings in their files; the console three
  were not compiled. Not sent: the ps3py crypt.c fix, since that module
  builds only against Python 2. Rows in docs/private/upstream-prs/README.md.
  2026-10-09: user approved opening all seven RETR-0034 fixes upstream,
  one defect per PR. Branches cut in ra-pr from upstream master
  cfbc895b78 with the fork commit cherry-picked, all clean:
  pr/screenshot-rotate-bpp, pr/modeline-zero-total,
  pr/ntsc-left-edge-taps, pr/winmm-midi-unwind,
  pr/xmb-animation-default, pr/acpi-battery-parse,
  pr/qt-floatslider-compare. Not yet reworded, built or pushed.
  2026-10-09: the seven RETR-0034 fixes opened upstream, one defect
  each, on upstream master cfbc895b78, commits reworded to upstream
  style: #19763 screenshot rotation, #19764 modeline zero total, #19765
  ntsc left-edge taps, #19766 winmm MIDI unwind, #19767 xmb animation
  default, #19768 /proc/acpi battery parse, #19769 Qt FloatSlider
  compare. Each built: make -j4 for five (Qt 6 on for #19769), the
  filter Makefile for ntsc, mingw for winmm; no warnings in the changed
  files. Found while building: upstream winmm_midi.c includes
  "../midi_driver.h", which fa876218d1 moved to the root; it compiles
  only with an extra include path. Not raised upstream. Rows in
  docs/private/upstream-prs/README.md.
  2026-10-09: user approved sending RETR-0035's drm_gfx fix upstream.
  Opened as #19770 (pr/drm-dumbfb-failure, 7d56d84c5b) on upstream master
  cfbc895b78; the harness is red on master's file and green on the
  branch. Row in docs/private/upstream-prs/README.md.
  Checked 2026-10-09 (later): merged by LibretroAdmin on 2026-10-09:
  #19629 (crash-safe saving, open since 2026-09-26), #19757-#19761,
  #19763-#19769 and #19770. Still open: #19660, #19664, #19712, no
  comments or reviews. The failed checks on these PRs are not ours:
  Windows ARM64 (MSVC) on #19629, #19758 and #19759 failed at checkout
  because the PR had merged and its merge ref was gone; Compile Matrix
  (vulkan.c atomic error) and Linux samples (gl3_shader_status_test
  missing GL/gl.h) on #19757 and #19760 fail on upstream master itself
  (9312a11000, b4109477cb) and on other contributors' branches; webOS
  on #19664 is GitHub's HTTP 500 downloading the SDK (2026-10-01). Logs:
  gh api --allow-escape-sequences
  repos/libretro/RetroArch/actions/jobs/<id>/logs (gh run view has no
  such flag in gh 2.100.0).
  Checked 2026-10-09 (later still): merged by LibretroAdmin on
  2026-10-09: #19660 (run-ahead private temp dir) and #19664 (_exit on
  the second quit signal) at 09:18 UTC, and #19712 (TLS notices) at
  09:35. No PR of ours is open upstream now.
  Checked 2026-10-09 (evening): no reply on any PR or issue is newer
  than 2026-10-03. The README now records the outcome of every opened PR;
  thirteen rows and the first-batch table had none. Failed checks on
  the three PRs merged today are not ours: msvc ARM64 on #19660 and
  #19712 could not fetch the merge ref after the merge, and webOS on
  #19664 is GitHub's HTTP 500. Upstream master has no finished CI run
  since 09:08 UTC: every run was cancelled by the next push, none
  failed. RETR-0033's vita_pib fix is pushed as pr/vita-shader-log-bound
  (84b20a1dda) and approved by the user; gh pr create was refused by
  this session's permission check, so the user opens it.
  2026-10-10: RETR-0033's vita_pib fix opened as #19786
  (pr/vita-shader-log-bound, 84b20a1dda); checks queued at opening.
  Upstream master CI has finished runs again since 09:07 UTC on
  2026-10-10, through 2cc7f3a037, and none failed.
  2026-10-10: RETR-0037's compile-output leak opened as #19787
  (pr/vita-shader-compile-leak, 50057b8d35). Correction to the 2026-10-09
  note: fa876218d1 did not move midi_driver.h. It has been at the tree
  root since 2021, and every real build finds the drivers'
  "../midi_driver.h" through a one-level -I path. Not a bug; nothing to
  send.
  2026-10-10: RETR-0012's two Vulkan findings opened as #19788
  (pr/vulkan-viewport-signed-y, viewport y) and #19789
  (pr/vulkan-streamed-copy-sync, streamed texture barrier), user approved.
  Open now: #19786, #19787, #19788, #19789.
  Progress (2026-10-10): CI finished on #19786, #19787 and #19788, all
  green. #19789 is green except one check: the threaded-video harness
  on Vulkan under TSan failed its "x11 grabbed mouse" input lane (a
  poll sent 4 X requests). That lane does not touch texture creation,
  and the same lane failed on an upstream master push (run
  38032280421), so it is a flaky upstream test, not this change.
  Checked 2026-10-11: all four merged by LibretroAdmin on 2026-10-10:
  #19788 at 13:10 UTC (3eab59f633), #19789 at 16:50 (614248a1c4),
  #19786 at 20:26 (907804283f) and #19787 at 20:27 (b0dc5c2624). No
  review comments. No PR of ours is open upstream now. Website session
  told the same day.
  2026-10-11: RETR-0007 opened as #19806 (pr/linked-list-null-matches).
  Open now: #19806.
  Candidate, found 2026-10-11, not yet the user's pick: on upstream
  master f5fba98599, `make -f libretro-common/Makefile.test unit-tests`
  stops at test/formats/test_rwebm_audio, which fails to link here:
  "undefined reference to symbol 'exp@@GLIBC_2.29'", libm "DSO missing
  from command line". Its link line lacks -lm. A one-line Makefile.test
  fix; every test program before it passes.
  2026-10-15: #19806 (RETR-0007, linked_list NULL matches) merged
  2026-10-11. CI: 115 pass; the one failure, "Build and run
  libretro-common/Makefile.test", is upstream's tools/stack_budget.py
  flagging raac_huff_build in raac.c (2160 bytes), a file the PR does
  not touch; our Linked List suite in that job passed 92/92. Website
  session told. No upstream PR of ours is open.
  2026-10-15 (user-approved): the test_rwebm_audio -lm fix opened as
  #19835 (pr/makefile-test-rwebm-lm, 9f9b423ac1, on upstream master
  b2538f1249). Red on master here: undefined reference to exp; green
  with the fix: unit-tests exits 0. #19835 is our only open upstream PR.
  2026-10-15: opened #19836, #19837 and #19838 (RETR-0019,
  user-approved). Open now: #19835 to #19838.
  2026-10-21 upstream PR candidates from close-findings (fixed on
  local/fixes-2026-09, upstream still has the bug): webdav digest header
  from a rejected challenge (59e5bdd42a); s3 signs an empty query when
  out of memory and does not sort query parameters (27b5c8d2fd);
  net_http accepts a Content-Length with trailing garbage (ac53297f08,
  vendored); r7z reset comment with the 99919acb78 dictionary fix
  (db663de23b, vendored); r7z quadratic folder walk (RETR-0044). Not
  candidates: the save-file fix (upstream already has it, c24fd90825).
  2026-10-22 upstream PR candidates from close-findings, menu group (fixed on
  local/fixes-2026-09, upstream still has the bug): Playlists-tab Scan
  freezes with no other playlist, all four drivers (473cd744ec, with the
  samples/menu/playlists_scan harness and its Linux-menu-harness.yml step,
  3aa9c12827); Ozone sidebar Scan freezes or opens a nonexistent tab
  (3e54bd23ad); empty cloud-sync password shown as set with a
  RetroAchievements token (7d8e85f900, settings_display harness);
  config_file_write temporary created world-readable, and
  config_save_credentials first save (e93352a139, vendored half in
  libretro-common); cheat search 8/16/32-bit message categories
  (6d9a85d2cc); GENERAL_SETTING writes past its pool unbounded (4fb733fb48,
  without the fork's asserts, which upstream never had); Scan inside a
  playlist past the end (RETR-0049, not yet fixed).
  2026-10-22 upstream PR candidate from close-findings, replay/input
  group: the block-length error in bsv_movie_read_deduped_state prints
  size_t values with %d (fixed on the fork in 4fb8369668). Small;
  send with another bsv change. The group's other fixes came from
  upstream.
  2026-10-23: RetroDB relayed a user decision (retrodb-9d): submit the
  remaining fork fixes upstream, each checked against upstream/master
  first. Awaiting the user's direct go-ahead before any PR opens. Not a
  candidate: the save-file fix, already upstream (c24fd90825, #19629).
  New candidate from close-findings, rest group: dispserv_win32.c
  resolution sort keys use unsigned format codes (4aa86abc37; upstream
  still has %d). The translation reply fixes are upstream's own
  a1bba98b1d, carried into the fork as 25b47aa239.
  2026-10-23, user decision (asked directly): go ahead and open the
  remaining candidate PRs one at a time, each checked against
  upstream/master before it opens. First: the Playlists-tab Scan freeze
  (473cd744ec).
  2026-10-23: opened #19904 (pr/playlists-scan, on upstream 5333a7c5a5):
  the Playlists-tab Scan freeze (fork 473cd744ec) and Ozone's sidebar
  Scan freeze (fork 3e54bd23ad), with samples/menu/playlists_scan.
  Non-Qt build in a temporary worktree: red on upstream (all four
  drivers froze; sidebar 0 and 1 tabs failed), green after (seven
  cases). review-readability ran first (one lane; return in
  docs/private/reviews/2026-10-23-findings/): F1 was the sidebar loop,
  now the second commit; F3, F4 and the random_range comment fixed in
  the PR; F2 (copied build.sh) kept, as six upstream samples share it.
  Those three comment fixes are in the PR only, not yet in the fork.
  Checked 2026-10-31: no upstream PR of ours is open. #19904 was closed
  on 2026-10-24 by LibretroAdmin, who landed it under our authorship as
  bfb1a09ac4 and 83776d8403. Their additions: random_range() fixed in
  retro_math.h in place of the two local workarounds, with
  samples/menu/random_range, and the sidebar scroll sound now checks
  tab_selection. Neither commit is in local/fixes-2026-09 yet; the fork
  gets them at the next upstream merge, and its merge base with
  upstream/master is still 2026-10-01.
  The 2026-10-15 set also ended: #19835 merged (92d9c02637); #19836,
  #19837 and #19838 closed after landing under our authorship as
  8eb1f844e0, 6dd959ea8d and c88fc9b66e. Website session told all five
  on 2026-10-31. The remaining candidates stay unopened.
  Checked 2026-10-31 against upstream 92b11d965b, by reading upstream's
  code; the red/green run still comes with each PR.
  Still live, can go: webdav rejected digest challenge (59e5bdd42a);
  s3 query sort and out-of-memory signing (27b5c8d2fd, upstream's
  s3_canonicalize_query_string does not sort at all); net_http
  Content-Length garbage (ac53297f08); empty cloud-sync password shown
  as set (7d8e85f900); config temporary and first credentials save
  permissions (e93352a139); r7z folder walk (RETR-0044); bsv %d format
  (in 4fb8369668); dispserv_win32 sort keys (4aa86abc37).
  New candidate: game_ai_override_p1, _p2 and game_ai_show_debug are
  never saved (fork fix in 87a23a5646); upstream has no code that
  persists them. Not built here: HAVE_GAME_AI is off.
  No longer candidates, upstream fixed them: r7z reset comment
  (e51ea57c3f); cheat search message categories; GENERAL_SETTING's
  bound (9033b5ef9d); Scan inside a playlist, RETR-0049 (bfb1a09ac4).
  2026-10-31: opened #19954 (pr/webdav-rejected-digest, cbbf8b3225, on
  upstream 92b11d965b): the WebDAV rejected-digest crash. Not a straight
  port of fork 59e5bdd42a: upstream's cnonce is an array written only on
  acceptance, so clearing it in webdav_cleanup_digest and refusing an
  empty one covers every case; the fork's parse_fail routing and fuller
  guard were left out. Red on upstream, each of five challenges alone:
  four SEGVs, and qop="auth-int" answered with the old cnonce. Green under
  ASan+UBSan; three mutations red. Full build not run. Trap: the sample
  #includes webdav.c and its Makefile does not depend on it, so a rebuild
  after editing webdav.c alone reruns the old binary; touch the test.
  review-readability ran first (one lane; return in
  docs/private/reviews/2026-10-31-findings/): nothing on the PR's lines,
  every finding is existing upstream code, so none changed here.
  New leads from that review, read but not compiled or run; each needs
  its upstream check and red run before it is a candidate:
  webdav.c webdav_sync_begin passes size 7 for "http://" (8 bytes), so a
  URL typed without a scheme looks broken; webdav_create_basic_auth can
  overrun userpass[512] with long credentials, as strlcpy returns the full
  length.
  2026-10-31: opened #19956 (pr/s3-query-order, on upstream 92b11d965b), two commits so either can land alone. First: the signer returns no signature when out of memory, for the canonical query (fork 27b5c8d2fd) and the canonical headers (new, found by the readability review, not yet in the fork). Second: s3_canonicalize_query_string sorts, which fixes nothing reachable today: every signed query is already in order; the PR says so. The fork's comparator is used; its canonicalizer was shortened, and the fork's copy still differs. Red on upstream for each; green under ASan+UBSan and TSan; mutations red (whole-string compare; leak on the out-of-memory exit). Full build and a real server not run. review-readability ran first (one lane; return in docs/private/reviews/2026-10-31-findings/): s3.c comment and name findings and the test's header comment fixed in the PR.
  #19954 at the same check: open, 75 passed, 76 pending, one failure: libsmb2 in Linux-library-net-backends ("seek/read/tell" in samples/network/smb_retro). The PR touches only webdav.c and its sample; the same job failed on another contributor's PR, gl2-views-init, on 2026-10-30 at a different stage, so it is not ours; it is not intermittent either (corrected below, 2026-11-02). Not rerun: we have no rights there.
  2026-10-31 evening: #19954 and #19956 are both open, no comments, 150
  passed, one skipped, one failed: libsmb2, with the same message on
  both ("SMB 2.0.2, HMAC-SHA256 signing (rc=5)", "seek/read/tell"). This
  corrects the earlier note on #19954: the failure is not the PRs' and
  does not look intermittent. retroarch-49 traced it to libsmb2
  565460de50, which made smb2_context_active() return 0 for client
  contexts (reported 6/6 fail with it, 6/6 pass on its parent; not rerun
  here). Upstream fixed it in 2855f460d8, on upstream/master since
  2026-10-31 13:12 and not in the PRs' base 92b11d965b. Neither PR was
  rebased: CI on a rebase or re-run should clear the job, but that is
  not yet shown.
  2026-11-02: the libsmb2 failure was never intermittent. libsmb2
  565460de50 made smb2_context_active() return 0 for client contexts:
  6/6 runs fail with it, 6/6 pass on its parent. Upstream RetroArch
  fixed it in 2855f460d8, carried in the fork as 6b5142c763.
  2026-11-04: opened #19992 (download [#] marker, RETR-0041/0066) and
  #19993 (Core Downloader System Name, RETR-0038), both user-approved,
  readability review run first.
  2026-11-05: #19992 and #19993 CI red, not ours: runner DNS failures and a
  runner image without qemu-user-static; upstream master's runs are
  queued/cancelled and another contributor's PR fails the same i686 job.
  We cannot re-run libretro jobs (read-only). Waiting for upstream CI.
  2026-11-05 (user-approved): deleted the 70 pr/* branches of merged and
  closed PRs from origin and locally; kept pr/download-marker and
  pr/core-system-name. Every deleted tip was checked first: each is held
  by libretro's refs/pull/N/head or by a fork branch (f5d9c36634, an
  unheld copy of #19627, has the same tree as 96251986fd).
  Waiting-on: user (send f6179447ff, RETR-0048, upstream as a PR? Five
  of upstream's samples/network Makefiles miss the driver dependency
  that s3_backup's has. Recommendation: yes - three lines per file, no
  runtime effect, and it removes a fork-vs-upstream difference.
  2026-11-05)
  2026-11-11: opened #20069 (pr/cloud-sync-test-stubs, cf99f9c395;
  user-approved). Upstream 66376b18c5 left the five cloud-sync driver
  tests under samples/network/ unable to link (no stub for
  task_push_http_download_file_with_headers); the PR adds one to each.
  Readability review ran first: one MEDIUM (webdav_reauth's sink_path
  never cleared per request) fixed before opening; the LOW and two
  unused-include notes need no change in this PR. Lane return:
  docs/private/reviews/2026-11-11-findings/. Upstream fixed the same
  five tests itself in 5ab2152e6a (2026-11-11 21:20 +0100, an hour after
  our merge point), so #20069 is redundant; the fork dropped its own
  2dfccb2899 (kept as branch backup/stubs-2dfccb2899) and merged
  5ab2152e6a instead (fa92738e16). New candidates from that merge:
  35fd631b25 (translation_reply_test still expects the old point picks;
  fails on upstream/master) and 332224ddc1 (MPEG-2 step's "-top 1" is
  refused by FFmpeg 9; "-vf setfield=tff" instead).
  2026-11-12 (user-approved): closed #20069 as superseded by
  5ab2152e6a. The translation_reply_test PR was not opened: upstream
  fixed it the same way in 2a688d8f43. Opened #20074
  (pr/mpeg2-setfield-tff, 53a4bbac48): the MPEG-2 step's "-top 1" is
  refused by FFmpeg 9; "-vf setfield=tff" instead (fork 332224ddc1).
  Readability review not run: a one-option CI change, no source code.
  2026-11-15: #20074 merged 2026-11-13 08:12 UTC, squashed as upstream
  1df4ab0fcf (same change as fork 332224ddc1). Open: #19992, #19993.
  Branches pr/mpeg2-setfield-tff and pr/cloud-sync-test-stubs (local and
  origin) are now redundant; not deleted (each is held by libretro's
  refs/pull/N/head), left for a branch tidy.
  2026-11-23: opened libretro/RetroArch #20166 (pr/strftime-am-pm-24h,
  d91e5487bf; user approved 2026-11-23), carrying the fork's 9e89dd8caf:
  strftime_am_pm_test passes in a 24-hour locale. Red under
  LC_ALL=en_ZA.UTF-8 on upstream master, green under en_ZA and C.
  Readability lane: three LOW findings; two on upstream's own lines
  (header comment, repeat count) left out of the PR, one on the changed
  line declined (the format sits two lines above); return in
  docs/private/reviews/2026-11-23-findings/.
  2026-11-23: the Waiting-on above was answered 2026-11-11 (#20069
  opened, user-approved); nothing waits on the user here.
  2026-11-30: #20166 (strftime_am_pm_test in a 24-hour locale) merged
  upstream 2026-11-23T18:35Z (gh pr view). The website's stats server
  reported it; no message to send.
  2026-12-02 (user asked for PRs that help libretro): opened #20228
  (pr/multichannel-test-wait, 4f1800b175; fork 3f02c44e7a; on master
  58f700e57e: 9 of 10 failed before, 0 of 10 after) and #20229
  (pr/menu-refresh-cursor, 2629e297c6; RETR-0065, -0079 and -0082 as one
  commit with comment fixes from review-readability; red on master,
  green on the branch). Not sent: the ui_companion_driver_log_active
  TSan race (needs a companion-lifecycle redesign, not a small fix).
  2026-12-03: opened #20231 (RETR-0040, Set Core Association by system)
  and #20232 (RETR-0052, replay checkpoint failures), user-approved.
  #20228 merged 2026-12-03. Open: #19992, #19993, #20229, #20231,
  #20232; issue #20208.
  2026-12-03: opened #20237 (RETR-S0151). Checked #19992, #19993, #20229,
  #20231, #20232, #20234 and issue #20208: all open, no comments or
  reviews. #19992/#19993 still show the red runner checks noted 2026-11-05.
  2026-12-05: #20237 merged (a788205e3c). #20229 and #20232 closed after
  the maintainer landed them by hand under our authorship (0d82b50e37 +
  follow-up ae159fe0ae; c31d95df46 + follow-up ce626a9e75). Website
  session told. Upstream also reworked bsv_movie_load_checkpoint the
  same day; RETR-0085's skip-forward fix is now upstream, but two of its
  fixes are still live there (statestream decode reads the old
  cur_save_size; a raw load leaves cur_save_valid set). Open: #19992,
  #19993, #20231, #20234; issue #20208.
  2026-12-05: opened #20251 (pr/replay-checkpoint-state, 6a280678fe;
  RETR-0085's two fixes still live upstream). Red on master, make sweep
  clean after. Readability lane: nothing on the PR's lines;
  upstream-line findings filed as a new item.
  2026-12-07: opened #20265, RETR-0087's test and comment fixes in
  bsv_movie_load_checkpoint (pr/replay-loader-comments; merges clean
  with #20251).
  2026-12-07: opened #20266, RETR-0072's ff_exit host-wait fix in
  pipeline_clocked_test (pr/pipeline-clocked-ff-exit-host).
  **Layman:** Many fork fixes would help the official project too; sending them upstream shrinks the gap we have to maintain.
  Kind: chore.

- ℹ️ **Already roadmapped (no new entry needed):** the go/no-go on the two big Tier-1 items — TLS remaining phases (consent dialog / BearSSL opt-out / upstream PR) and plaintext-credentials tiers 2–3 (secrets-file split / OS-keyring) — is tracked under Tier-1 above; both are 🚧 awaiting a decision to proceed or explicitly close. The libcheck CI-hook suggestion is ✅ closed (Bundle 78 orphan-gate).

---

- ✅ [RETR-0001] **CI — wire `local-CI.sh` as the push gate on the fixes branch.**
  `local-CI.sh` exists at the root of `local/fixes-2026-04`. It mirrors the
  Linux jobs only and prints the console and other platform jobs as an explicit skip
  list. No hook runs it: `ants.gate.command` is unset, so the machine-wide
  pre-push hook never finds it (`~/.claude/standards/local-gate.md` §2 and
  §6.2). Set `ants.gate.command` and `ants.gate.docsGlob` for this repo so
  the hook runs it on source pushes. Leave upstream's console workflows
  untouched (§3's inversion does not apply to a cross-build matrix).
  The `/tmp/ra-fixes` worktree is gone; git lists it as prunable.
  Peer note (claude-72, 2026-09-25): have the script answer
  `--docs-glob` and set `ants.gate.docsGlob` from it, so the docs
  definition has one home. Do not justify the gate as optional on
  "local/* pushes start no CI": the last 200 runs are all on master, but
  `Linux.yml` has no branch filter, so an unrecorded setting is what
  suppresses them. ci-gate now detects this branch's script by itself.
  Resolved 2026-09-25 (`1c26bcaa56` on `local/fixes-2026-04`). The
  machine-wide pre-push hook already auto-discovers `local-CI.sh` at the
  repo root, so no `ants.gate.command` was needed. What made the gate
  unsafe was the script: it built under `/tmp` (tmpfs, RAM) with every
  core. It now builds under `~/.cache/local-ci` with `LOCAL_CI_JOBS`
  (default 4), inside the i686 containers too. `ants.gate.docsGlob` is
  set to `docs/*|*.md|COPYING`. Verified end to end: the push of
  `1c26bcaa56` ran all five Linux jobs through the hook (c89,
  samples-tasks, common-samples, linux-i686, headless-i686), all PASS.
  On `local/audit-2026-04` the hook correctly finds no gate, since that
  branch carries no source.
  2026-09-26: GitHub Actions is DISABLED on milnet01/RetroArch at the
  user's request. From about 19:00 on 2026-09-25, pushes to
  `local/audit-2026-04` began triggering upstream's roughly 20 workflows
  (96 runs, 18 failures, email flood); 32 queued runs were cancelled.
  The fork relies on the local pre-push gate (`local-CI.sh`). PRs to
  libretro are tested by libretro's own CI. Re-enable with `gh api -X
  PUT repos/milnet01/RetroArch/actions/permissions -F enabled=true`.
  **Layman:** A script that repeats the Linux build checks locally already exists, but nothing runs it automatically before a push.
  Kind: chore.
  Source: peer-session claude-72 ci-gate sweep 2026-09-25.

- ✅ [RETR-0016] **PERF — measured performance pass, for upstream PRs.**
  User request 2026-10-01: a performance pass, then PRs upstream for the
  gains, done as token-cheaply as possible. Method:
  1. Measure, don't read: run retroarch on real content (gambatte, a
     heavier core, menu open and closed; null and real video) under
     `perf record`, and rank functions by frontend self time. Cores'
     own time is out of scope.
  2. Read only the top frontend hot spots, with read_region on the
     function, not whole files.
  3. Change one hot spot at a time; keep it only if a repeat measurement
     shows the gain.
  4. Each kept gain becomes a candidate in
     docs/private/upstream-prs/README.md; the user decides on opening.
  Existing perf item RETR-S0068 (HTTP task busy-spin) is folded in.
  Progress (2026-10-01), perf record on upstream/master 6bf58823c6
  (ra-pr build), null video unless stated:
  - Gambatte in-game: the core is ~70% of CPU. The frontend's biggest
    cost is the frame limiter's spin to the deadline (runloop_iterate,
    clock_gettime, ~16%). That is a deliberate precision trade, and it
    engages here only because null video has no vsync. Not a target.
    Input polling is ~3%, spread thin.
  - Mega Drive (genesis_plus_gx) with rewind and run-ahead: rewind's
    find_change_avx2 is 5.6%. A standalone bench of a 2x-unrolled scan
    gave equal results and 0-25% faster, but a 512 KB scan costs ~0.01 ms
    of a 16.7 ms frame. Not worth a PR.
  - Ozone menu, gl driver on the real GPU (ran visibly by mistake):
    RetroArch plus libc are ~37%. gl_glsl_set_vbo (shader_glsl.c)
    uploads changed font coords with glBufferData(..., GL_STATIC_DRAW),
    2.7% of menu time via gl2_raster_font_flush_block. Candidate:
    GL_STREAM_DRAW. Unmeasured, because measuring needs real video, and no
    run with a display is proven hidden yet (see project memory
    headless-test-runs). gl is the default driver on Linux.
  Progress (2026-10-01): GL_STREAM_DRAW measured and landed as
  734682a8f6 (gl_glsl_set_vbo). A windowless EGL bench on the RX 6600
  of the font path's pattern gives STREAM 228-236 us/frame against
  STATIC's 278, and 84-87 us CPU against 99. The menu ran headless on
  gl with no GL errors. Upstream branch pr/gl-stream-draw, draft
  pr-gl-stream-draw.md. Rewind scan, plain-C path (what ARM and Pi
  builds run): 4x unrolled is 37% faster on long unchanged runs but
  5-10% slower on dense changes, measured on x86 only. Not shipped;
  retest on ARM if a Pi is available. The AVX2 unroll stays unshipped
  too (0-25%, pattern-dependent).
  2026-10-01: GL_STREAM_DRAW opened upstream as #19661
  (pr/gl-stream-draw).
  Progress (2026-10-01): XMB on vulkan and on gl, and Ozone on vulkan,
  profiled under hidden Xvfb with software rendering (lavapipe/llvmpipe),
  upstream build a89e65076e. The renderer is 98-99% of CPU; RetroArch's
  own code is 0.3-0.4%, and no frontend function reaches 0.1% (top:
  vulkan_font_render_msg, font_cache_get_glyph). No menu target found.
  Two of the runs hung at shutdown, which became RETR-0017 (fixed).
  Progress (2026-10-01): content scan profiled. `--scan` of 1522 zips
  (NES, SNES, GBA, Mega Drive copies) against 145 rdbs with 301 core
  infos, null drivers. core_info_database_supports_content_path ran
  per file x database x core: string_list_find_elem 35%, and the
  per-core path_get_extension (strrchr, strchr, path_basename) ~30%.
  Fix: extension computed once, database list checked first. CPU time
  1.66-2.17 s before, 0.87-1.01 s after (four alternating runs, machine
  busy); playlists byte-identical. Branch pr/scan-core-match
  (f79e1bf804; cold-read by the pressless session, nothing found), not opened; draft pr-scan-core-match.md. What remains
  is string_list_find_elem on databases_list, once per core; a cache
  would remove it but is a larger change. Playlist loading not yet
  profiled.
  Progress (2026-10-02): scan fix opened upstream as #19678 and
  cherry-picked onto local/fixes-2026-09 as 15602156a1; make -j4
  clean, local-CI.sh five jobs PASS. Next: profile playlist loading.
  Progress (2026-10-02): playlist loading profiled, no target.
  Harness: playlist_init + playlist_free in a loop, linked against the
  fixes-branch release objects (15602156a1). Scan playlists, 1-598
  entries: 0.005-0.352 ms CPU per load. Synthetic 5000 / 20000 / 80000
  entries: 2.8 / 10.0 / 47.6 ms, linear at about 0.5-0.6 us per entry.
  perf at 80000: rjson_next 32%, playlist_parse_step 11%, strcmp 7%,
  malloc/free about 14% combined; no single hotspot worth a patch.
  User decision 2026-10-20: closed. Every main area measured; #19661
  (GL_STREAM_DRAW) and #19678 (scan core match) sent upstream. The
  plain-C rewind unroll waits on an ARM board; retest only if a Pi turns
  up.
  **Layman:** Find where RetroArch actually spends its time, speed those parts up, and offer the gains to the official project.
  Kind: perf.
  Source: user-request-2026-10-01.
  Lanes: perf.

- 🚧 [RETR-0021] **FEATURE — Self-updater for Windows and the Linux AppImage (stable releases, asks before updating).**
  Checked 2026-10-02 at the user's request. The Online Updater fetches
  cores, core info, assets, autoconfig profiles, cheats, databases,
  overlays and shaders from the buildbot (DEFAULT_BUILDBOT_SERVER_URL in
  config.def.h); nothing replaces the RetroArch binary and nothing checks
  for a newer version. A Windows-only Qt "update RetroArch" option was
  added in 4baecf84ca (2018) and removed in b1f6fa4a2a (2021, "remove
  updateretroarch.cpp"); its three MENU_ENUM_LABEL_VALUE_QT_UPDATE_RETROARCH_*
  strings remain in msg_hash.h unused. Updating is left to the package
  manager, Flatpak, Steam or store. No action unless the user asks.
  User decision 2026-10-03: build a self-updater, fully worked out
  on the fork first, then send it upstream as one PR. Scope: Windows
  (installer and portable) and the Linux AppImage only; never Flathub,
  Snap, Steam, app stores or distro packages. Behaviour: a "check for
  RetroArch update" item in the Online Updater plus an optional
  start-up check, off by default; it updates only when the user says
  yes. Stable releases only. Needs a spec (docs/private/specs/) before
  code: it spans the menu, network tasks, install detection and
  platform file replacement. Sequenced after the replay PR cleanup.
  2026-10-03 research (buildbot, GitHub API, repo): newest stable 1.22.2
  at buildbot /stable/<ver>/; Windows ships RetroArch-Win64-setup.exe
  (NSIS, unsigned) and portable RetroArch.7z; the AppImage is inside
  linux/x86_64/RetroArch.7z. No checksums, no signatures, no stable
  RetroArch_update.7z (nightly only), no latest-version file; GitHub
  releases/latest gives tag v1.22.2. HTTP is served unredirected.
  User decisions 2026-10-03: (1) HTTPS with certificate checking
  forced, refuse if the user disabled it; use upstream checksums if
  ever published, and ask upstream for them. (2) An installer install
  updates by running the new official installer silently. (3) A
  portable Windows update replaces program files only (exe, DLLs,
  filters, platforms), never config, saves or assets. (4) Accept the
  full-size download, show its size before asking; ask upstream for a
  small stable update pack and a bare AppImage, used when present.
  Version comes from GitHub releases/latest, files from the buildbot.
  2026-10-03 Windows 10 test (wintest, stable 1.22.2 Win64 setup,
  cleaned up after): silent /S installs to C:\RetroArch-Win64 and
  ignores /D= (checked twice); uninstall key is
  HKLM\SOFTWARE\WOW6432Node\...\Uninstall\RetroArch with
  UninstallString <dir>\uninstall.exe and DisplayVersion 1.22.2.0.
  The installer does not restart RetroArch. A silent re-install kept
  retroarch.cfg and user files in shaders\ and assets\; it replaces a
  file only when its copy is newer (old-dated stand-ins replaced, a
  file edited today kept). If retroarch.exe is in use when reached,
  it is skipped and the installer still exits 0. Windows allows
  renaming a running exe and writing a new file under its name, but
  not deleting it. User decision 2026-10-03: an installer install
  outside the silent target folder opens the installer visibly, with
  a note naming the folder to pick. Releases since 2023 come 2-6
  months apart; versions can have four parts (1.16.0.3).
  2026-10-03 spec: docs/private/specs/2026-10-03-self-updater.md
  (write-spec; loop log docs/private/reviews/2026-10-03-self-updater-loop-log.md).
  review-contract loop 1 done (b8d98cf93a): 8 fixed, 2 dismissed.
  Loop 2 of 2 owed: rebuild the packet from disk (code windows from
  the ra-fixes worktree; last packet and fix ledger saved in
  ~/.local/share/claude-handoff/retroarch-self-updater-*-2026-10-03.*),
  two cold lanes via ~/.claude/tools/neutral-lane, then fix, log row 2,
  commit, and set the spec Status to accepted. Measured too: renaming a
  loaded DLL works on Windows; a running AppImage survives its file
  being replaced; the stable 7z layouts match the spec. Upstream CI
  2026-10-03: #19695 queued; #19691's one failure is a threaded-video
  d3d12 WARP timing check, not ours (PR touches menu files only).
  Progress (2026-10-03): spec review loop 2 done, spec cap reached; spec
  accepted. Four findings fixed: HAVE_SSL in the build gate, AppImage
  staging cleaned at start-up, file operations behind an injected table
  so the sample can test them, Accept header dropped. Measured on
  wintest: `start "" /wait` waits for the silent installer. Next: build
  on local/fixes-2026-09.
  Progress (2026-10-03): build started. The net_http.c redirect guard
  (spec §4.8, INV-5) is ec4d20f509 on local/fixes-2026-09: an https
  request redirected to http:// now fails; its lane in
  samples/tasks/http/http_limits_test.c was red first, then green, with
  ASan+UBSan clean. Release signing proposal drafted for upstream in
  docs/private/upstream-prs/issue-signed-releases.md (not posted): a
  signed <file>.sha256 per stable file, ECDSA P-256, checked with
  libretro-common/crypto's existing x509_verify_ecdsa_digest. Round trip
  tested 2026-10-03: an openssl signature is accepted; an edited
  checksum or a different key is rejected.
  Progress (2026-10-03): the redirect guard went upstream on its own as
  RetroArch PR #19696 (branch pr/net-http-redirect-tls, 6ede9a842b),
  approved by the user. User decisions the same day: signature checking
  is added only once upstream publishes a key; the signing proposal is
  posted with the self-updater PR.
  Progress (2026-10-03): policy core and build gate on
  local/fixes-2026-09. 8995c20769: self_update.c/.h (kind, version,
  release offer, TLS gate, URLs, Windows program set, replace and
  rollback, marker, AppImage swap, start-up cleanup; file work through
  an injected table) and samples/tasks/self_update (nine lanes, 114
  checks; red first; 22 deliberate rule breakages each fail their lane;
  ASan+UBSan clean; C89 and C++98 clean). Spec folded back in 1ca13830d8 (impl row
  in the loop log). f1bfbdb7f0: HAVE_SELF_UPDATER in
  qb/config.params.sh and qb/config.libs.sh plus Makefile.common; INV-2
  recipe checked in a scratch tree (on for plain Linux x86_64 and MinGW
  x64; off for steam, no 7z, no SSL, no networking, no online updater).
  RetroArch itself not yet built with the feature. Next: the
  start-up-check setting. This fork generates setting registrations:
  read tools/settings_migrate_group.py and tools/gen_lbl_str.py and
  mirror settings/settings_def_updater_extract.h (included from
  configuration.c, msg_hash.h, intl/msg_hash_us.h, intl/msg_hash_us.c,
  menu/menu_setting.c) before editing by hand. Then
  tasks/task_self_update.c and the startup and checksum lanes (spec §7).
  2026-10-20: the check half is built: dab9d538f8 (task, menu entry,
  start-up setting, network lanes), and c97721716a wires the network
  lanes into local-CI.sh. Spec amended for D10 (5dc5df0296). Loop 3 of
  review-contract (docs 9721f77217) fixed 3 findings and surfaced 2. The
  real 7z peak is about 770 MB (Linux) and 0.75-0.9 GB (Win64), not 600
  MB, because r7z also holds the packed block. r7z_archive.h exposes no
  block size. User decisions the same day: D10 stands at the real size;
  take block sizes from the entry list, counting the whole archive as
  the packed size (no r7z API change). Next: amend spec 4.5/INV-14/13
  with that counting rule (one block at a time; reopen the archive
  between blocks; twice the unpacked size for a BCJ2 block; on Windows
  the smaller of physical and process-virtual memory). Gate it with
  review-contract (fresh orchestrator), then build the apply step.
  User decision 2026-10-20 (later the same day, replacing "estimate
  block sizes from the entry list; no r7z API change"): no estimates.
  r7z_archive.h's entry list gives each entry's block but not how the
  block was packed, so a BCJ2 block cannot be known from it. The 7z
  reader gains one read-only function reporting each block's unpacked
  size, packed size and coder count; the memory check uses those real
  numbers. The function goes upstream with the self-updater PR.
  Progress (2026-10-20): spec amended for the real-figure memory
  check (cbd4a3ca55): r7z_archive_folder_info (unpacked size, packed
  size, coder count), a check before each block, blocks decoded one at a
  time with the archive reopened between them, INV-14 rewritten, INV-15
  added. review-contract loop 4 (186b9655c6): 3 fixed, 0 surfaced; the
  gate is clear. For the upstream PR: r7z_archive.h's comment on
  r7z_archive_extract_slice says BCJ2 folders decode whole, but
  decode_folder_slice slices them; fix it in the PR that adds
  r7z_archive_folder_info. Next: build the apply step on ra-fixes
  (spec 4.5-4.7), starting with r7z_archive_folder_info and its test.
  Progress (2026-10-20, later): the apply step is built on
  local/fixes-2026-09. e2f9518fdd r7z_archive_folder_info and its
  INV-15 test (also fixes the stale BCJ2 comment); d616eb91b6
  self_update_memory_ok and lane memory (INV-14); 70bf505274 start-up
  cleanup and marker report, real file operations, net lane realfs;
  3aeb3bdcf2 the apply task (sha256, download, per-block memory check,
  blocks one at a time with a reopen, AppImage swap, Windows replace),
  net lanes checksum and archive; c3a152c28e installer route (run.cmd,
  lane runcmd) and the AppImage restart into $APPIMAGE; 4257087ede the
  Update RetroArch page with Update Now and Restart RetroArch. One
  difference from spec 4.9: the page opens at once and fills in when
  the check answers, so "up to date" shows on the page too. Not yet
  run: the page in a live menu; an update end to end against the real
  buildbot; the Windows routes on wintest (INV-10, a portable update,
  a DLL held open); a real AppImage restart (INV-12). Gap: the
  libretro-common samples CI job runs an allowlist, and neither r7z
  test is on it. Next: the manual recipes, then the upstream PR.
  Progress (2026-10-21): e51606824d puts r7z_folder_info_test on the
  libretro-common samples CI run list (it was built but listed in neither
  list, so CI would fail it as "Target not classified") and adds a CI step
  for self_update_net_test. First real portable update on wintest, from a
  fork build labelled 1.22.1 against the live buildbot: "unreadable
  archive". Cause, reproduced on Linux: rlzma_stream_reset_parts() set
  dic_pos to 0 on an LZMA2 dictionary reset, so any folder crossing a
  7-Zip block boundary (every 256 MiB at a 64 MiB dictionary) failed; the
  stable RetroArch.7z's first folder is 380 MB. Fixed in 99919acb78 (the
  reset keeps the write position; position bits and literal context come
  from total_pos, as in the reference), test r7z_dict_reset_test red then
  green, all 14808 files of the real archive extract with every stored
  CRC matching. Affects 7z content loading too, so it goes upstream on
  its own. Retest on wintest passed (user clicked through over VNC):
  1.22.2 runs, only program files replaced, the config and a planted save
  untouched; a second start of a fork build removed all 185
  *.retroarch-old leftovers. Scripted menu driving over netcmd and
  injected clicks proved unreliable on wintest; the user drives the menu
  over VNC (ssh tunnel 5901 -> wintest 5900). Still to run: the installer
  routes (INV-10), a portable update with a DLL held open, the Linux
  AppImage restart (INV-12), and the Update RetroArch page in a live
  menu on Linux.
  Progress (2026-10-21, later): the Windows manual recipes all pass on
  wintest, user clicking over VNC. Portable update with Qt5Core.dll held
  open (no FILE_SHARE_DELETE): refused, every file back, no leftovers
  (INV-9). Silent installer route into C:\RetroArch-Win64 (INV-10): the
  installer ran after RetroArch exited, 1.22.2 installed and restarted,
  config and a planted save kept. Visible route (install in C:\RA-Other):
  the installer opened with the folder named, user picked it, 1.22.2
  installed and restarted. Not checkable until upstream ships the
  updater: the "updated" marker report and the cleanup of
  %TEMP%\retroarch-update after an installer run, because the restarted
  program is the official 1.22.2 without the updater. 1e0eb0b134: the
  failure line now opens "Update not installed:" and the file-in-use
  reason says to close other programs (the old wording was misread as a
  success). Suggestion, not built: a notice while the silent installer
  runs, since RetroArch is gone for a minute or more with nothing on
  screen. wintest cleaned up. Still to run: the Linux AppImage restart
  (INV-12) and the Update RetroArch page in a live Linux menu.
  2026-10-21 review-readability on the self-updater (fixes branch @
  1e0eb0b134): no HIGH, 7 MEDIUM, 18 LOW findings; lane returns in
  ~/.local/share/claude-scratch/review-readability-2026-10-21/. User
  rulings 2026-10-21: (1) code comments citing the private spec (spec
  §4.5, §4.6, D5, "Windows portable step 3 and 4") are rewritten to
  state the reason inline, since libretro never sees the spec; (2) the
  four unrelated defines dab9d538f8 added to msg_hash_lbl_str.h
  (KEYCHAIN_PASSPHRASE_STR, three MCP_SERVER_*_STR; upstream already has
  them) stay out of any upstream PR. Findings to be closed via
  close-findings once the fork-wide readability run also lands.
  2026-10-21 review-code on the readability runs' correctness leads
  (~/.local/share/claude-scratch/review-code-2026-10-21-leads/): 27 of
  50 leads real, 22 new defects; top items are the save-replace
  delete-then-retry data loss (task_save.c content_replace_file,
  file_stream.c filestream_write_file_atomic) and su_undo ignoring
  rename results. User rulings 2026-10-21: (1) the start-up update check
  stays silent when tls_verify_mode is not REQUIRED (spec 4.9
  "quietly"); (2) local-CI.sh's samples-tasks and common-samples jobs
  become declared quick checks, false "verbatim/bit-exact" comments
  fixed; (3) fix order: save-file loss first, then self-updater, cloud
  sync, menu, replay/input, local-CI.sh, rest; (4) upstream-only bugs
  are fixed in the fork and listed as PR candidates. close-findings
  files the fork-wide findings.
  2026-10-21 close-findings, save-file group: review-code leads P1
  (task_save.c content_replace_file) and P2 (file_stream.c
  filestream_write_file_atomic) fixed in 948fbe8f20 on
  local/fixes-2026-09 (local CI passed, pushed); see RETR-0009. The
  self-updater readability returns were lost from scratch before
  closing; they were re-run (fa0f067b80) and every surviving return is
  now in docs/private/reviews/2026-10-21-findings/. Open: the
  self-updater, cloud sync, menu, replay/input, local-CI.sh and the
  remaining groups, in the ruled order.
  2026-10-21 close-findings, later: cloud sync closed
  (51f2d28b3d..ac53297f08) and the self-updater closed
  (4a8a64a797..08b5a539a8), both pushed with local CI passing. Open:
  RETR-0042, whose fix needs the spec amendment drafted as INV-16 in
  2026-10-03-self-updater.md (user approved 2026-10-21). review-contract
  has not run on it yet, and nothing may be built under it first. Then
  the menu, replay/input, local-CI.sh and remaining groups. Ledger and
  per-group sources:
  docs/private/reviews/2026-10-21-findings/close-findings-ledger.md.
  2026-10-22: close-findings menu group closed (ledger
  docs/private/reviews/2026-10-21-findings/ledger-menu.json): 21 fixed,
  4 dismissed, none queued; a defect found next door is RETR-0049. Next by the ruled order: replay /
  input, then local-CI.sh, then the rest.
  2026-10-22: close-findings replay/input group closed (ledger
  docs/private/reviews/2026-10-21-findings/ledger-replay-input.json),
  fixes 1d009c440c..87d183c902 on local/fixes-2026-09. Most crash
  fixes were carried from upstream, which had already fixed them
  (turbo clamp d5bf86d935, replay out-of-memory b12ae7c1ee, private
  temp dir cf77d2553f). Queued RETR-0052, RETR-0053, RETR-0054; next
  door RETR-0051 (upstream replay fixes the fork still lacks). One
  question to the user: 4fb8369668 drops input_key_pressed's
  public-API claim, which RETR-S0014 recorded as option A. Next by the
  ruled order: local-CI.sh (with RETR-0050), then the rest.
  2026-10-22: close-findings local-CI.sh group closed (ledger
  docs/private/reviews/2026-10-21-findings/ledger-local-ci.json): 17
  fixed, 1 dismissed, RETR-0050 closed. Fixes 834e916357..d18ec22158 on
  local/fixes-2026-09. User decision 2026-10-22, replacing ruling (2)
  of 2026-10-21 ("samples-tasks and common-samples become declared quick
  checks"): every push runs the workflows' real steps. local-CI.sh reads
  each job's run: blocks from the workflow and runs them; measured, the
  three sample jobs take 15 minutes. That first real run found a test
  that does not compile with gcc 14+ (834e916357, carried from upstream
  a7dac33f35). Queued next door: RETR-0055. Next by the ruled order: the
  rest (lane-08 T1-T3, V1; return-L4, L7, L8).
  2026-10-23: close-findings, rest group closed, the last of the ruled
  order: 21 fixed, 5 dismissed (ledger-rest.json). Lane-08 T1, the short
  reply read and the RGB565 stride were already fixed upstream by our own
  #19743 (a1bba98b1d), carried as 25b47aa239 with its harness, now run
  in Linux-samples-tasks.yml. T3 ddbc4b489b; dispserv_win32 4aa86abc37;
  comment fixes 82aecc53e7, 5cd709a0a0, cce9c3c187, 7c20dcb545.
  Dismissed: T2 (no combo box steps below 1), V2, V3 (not defects),
  L4 cheat_manager merge and wasapi dead checks (upstream lines, changed
  only for a fix). Local CI passed on the push of 7c20dcb545. All
  2026-10-21 review groups are now closed.
  **Layman:** RetroArch will be able to update itself on Windows and as a Linux AppImage, asking first, and never where a store or package manager already handles updates.
  Kind: feature.
  Source: user-request-2026-10-02.

- ✅ [RETR-0026] **FEATURE — Cheats: offer the exact-match cheat file for the running game and open it directly.**
  User request 2026-10-03. Today the user must download cheats from the
  Online Updater, start the game, open the Quick Menu, open Cheats, pick
  the system from a long list, then the game from a longer one, before
  toggling cheats. Wanted: RetroArch detects a cheat file that exactly
  matches the loaded ROM, tells the user, and opens the enable/disable
  view for it directly. Build and test it fully on the fork first, then
  send it upstream as one PR. Design questions (how "exact match" is
  decided, and whether the notice is automatic) go to the user when
  work starts.
  Design answers 2026-10-20. Notice: a "Cheats for this game" entry at
  the top of the Quick Menu, no pop-up (user's choice). Match: by name,
  the way the cheat packs are named (user deferred to me): the cheat
  file's name equals the game's name, looked up in the cheat folder for
  the running system.
  2026-11-15: built as ff002ee15a on local/fixes-2026-09 (push queued
  with the weekly merge in cc-job push-fixes-1115). Quick Menu shows
  "Cheats for This Game" below Close Content when
  <cheat folder>/<core database name>/<game>.cht exists; it loads that
  file into an empty cheat list and opens Cheats. It is not first in the
  list, as agreed, but below Resume, so confirming on a freshly opened
  Quick Menu still resumes. With cheats already loaded (your own, kept
  per game) it only opens Cheats, so your on/off choices are never
  replaced. 243 of 306 games in /mnt/Games/ROMS/snes have such a file.
  Checked headless with snes9x: entry shown for ActRaiser (USA), 116
  cheats loaded, choices kept; no entry for Addams Family Values (USA).
  Next: install with the weekly build; then the upstream PR the item
  asks for.
  Waiting-on: user (try Quick Menu > Cheats for This Game in a game
  with downloaded cheats, and say whether it should also match files
  like "<game> (Action Replay).cht"; recommendation: keep the exact
  match, which is the agreed design and covers most games, 2026-11-15)
  2026-11-15: pushed and installed in RetroArch/retroarch (built from
  ff002ee15a). The Waiting-on above still stands: try it in play.
  Decided 2026-11-23: the user chose exact match only (the agreed
  design). Shipped as built.
  **Layman:** When a cheat file exists for the game you are playing, RetroArch should say so and take you straight to switching cheats on and off, instead of making you dig through long lists.
  Kind: feature.
  Source: user-request-2026-10-03.

- 🚧 [RETR-0038] **FEATURE — Core Downloader: show which system each core is for.**
  User request 2026-10-20, with a screenshot of the Core Downloader
  (Ozone). Each entry shows the core's name and a "License:" line only.
  Some names carry the system ("Watara - Supervision (Potator)"); others
  do not ("Vircon32", "VirtualXT", "WASM-4"). Some show a bare file name
  ("vita3k_libretro.so.zip", "xenia_edge_libretro.so.zip"), so no core
  info was found for them. Wanted: each entry names the system it runs.
  Unchecked: where the list gets its labels (core_updater_list.c, from
  the core info files) and whether the info files carry a system field
  for all of these. The bare-file-name entries may need the info files
  fixed upstream (libretro-core-info). Build on the fork, then one
  upstream PR, as with RETR-0026.
  Checked 2026-10-20. core_updater_list.c fills each entry from
  core_info_get_core_updater_info (core_info.c), which reads only
  display_name, description, license and is_experimental. The info
  files on the user's install carry manufacturer and systemname
  (virtualxt: IBM / PC/XT; potator: Watara / Supervision; vircon32 and
  wasm4: systemname only). Fix: read those two keys and show
  "System: <manufacturer> <systemname>" in the entry's sublabel, beside
  the licence (menu_cbs_sublabel.c). vita3k and xenia_edge have no .info
  file at all in the user's info directory, so they show the file name;
  that part needs the info files added upstream (libretro-core-info).
  2026-11-04: built on the fork, 625d5e3417 (local/fixes-2026-09,
  committed, not yet pushed). Sublabel shows "System Name:
  <manufacturer> <systemname>" above the licence; manufacturer left out
  for N/A, Various, several makers, or a system name already starting
  with it. Test core_updater_info_test: 6/9 red before, 9/9 green after,
  ASan+UBSan. Not yet run: the full retroarch build and the user's look
  at the real menu. vita3k and xenia_edge still need .info files
  upstream. Next: full build, push, install for the user (RETR-0064),
  user checks the menu; then one upstream PR with approval.
  2026-11-04: pushed (625d5e3417), local CI 24/24 PASS. Still open: full
  retroarch build for the user's install (RETR-0064) and the user's look
  at the real menu.
  2026-11-04: the user saw System Name lines in the Core Downloader on
  the installed 625d5e3417 build. One entry showed none; which core is
  not yet known (the second screenshot did not come through).
  2026-11-04: upstream PR #19993 (pr/core-system-name), user-approved;
  readability review comment fix carried to the fork as 3c853184e1. The
  'maker starts the system name' rule has no word break on purpose:
  gearcoleco's Coleco / ColecoVision shows as ColecoVision.
  **Layman:** The list of cores to download should say which console or computer each one emulates, not just its name and licence.
  Kind: feature.
  Source: user-request-2026-10-20.

- ✅ [RETR-0039] **FEATURE — Core System Files and Content Downloaders: mark what is already downloaded.**
  User request 2026-10-20, with a screenshot of Online Updater > Core
  System Files Downloader (Ozone): entries such as Dolphin.zip and
  PPSSPP.zip show no marker, while the Core Downloader marks installed
  cores with [#]. Wanted: the same marker here for files already in the
  system folder. Unchecked: how "already downloaded" can be known, since
  a zip unpacks into files and folders under the system directory and
  leaves no record of itself. Pairs with RETR-0038. Build on the fork,
  then one upstream PR.
  2026-10-20, widened at the user's request, with a second screenshot:
  Online Updater > Content Downloader (Ozone) has the same gap. Its
  top level lists folders (Arcade, Atari - 2600, Cave Story, DOOM, ...)
  with no marker. The user reports that some entries show they were
  downloaded and the rest do not; which ones, and why, is unchecked.
  Find what each page already knows about a finished download, and
  whether the partial marking is a bug in the existing code.
  2026-11-05: delivered by RETR-0041 (Content Downloader, [#] survives
  auto-extract) and RETR-0066 ([#] in Core System Files and every other
  downloader), both user-confirmed 2026-11-04 and in upstream PR #19992.
  Closed.
  **Layman:** The list of core support files should show which ones you already have, the way the core list does.
  Kind: feature.
  Source: user-request-2026-10-20.

- ✅ [RETR-0040] **FEATURE — Core choice for a game lists only the cores for that game's system.**
  User request 2026-10-20. When choosing a core for a game, every
  installed core should not be offered; only the relevant ones. The user
  accepts that this relies on cores declaring their systems properly.
  Checked 2026-10-20 in local/fixes-2026-09: the "load with core" list
  already filters by file extension
  (core_info_list_get_supported_cores, menu_displaylist.c), but an
  extension is weak evidence: .zip, .bin, .cue and .chd are claimed by
  cores for many systems. A playlist entry knows its system (db_name,
  e.g. "Nintendo - Super Nintendo Entertainment System.lpl"), and each
  core's .info lists its databases. Matching those two would narrow the
  list to the system. Unchecked: which screen the user was on (Set Core
  Association, reached through action_ok_set_core_association, or Load
  Content's core list), and what to show when no core declares the
  system (probably fall back to today's list with a note). Pairs with
  RETR-0038. Build on the fork, then one upstream PR.
  Waiting-on: user (which screen shows the too-long core list: Set Core
  Association, or Load Content's "load with core" list? And with no core
  declaring the game's system, show today's full list with a note?
  Recommendation: build it for both screens, from the playlist's
  db_name against each core's .info databases, falling back to today's
  extension-filtered list with a one-line note. 2026-11-05)
  Decided 2026-11-23: the user chose both screens, as recommended:
  Set Core Association and Load Content's load-with-core list,
  filtered by the playlist db_name against each core's .info
  databases, with today's list plus a one-line note as fallback.
  Built 2026-12-03 in 437c77203d (local/fixes-2026-09; gated push
  running). Set Core Association filters by the entry's db_name
  against each core's .info databases, with today's list plus a note
  row as fallback. Load Content's "load with core" list is unchanged:
  checked, its two callers (file_load_with_detect_core_wrapper,
  action_ok_load_archive_detect_core) are the file browser, where no
  playlist names the system, so the 2026-11-23 "both screens" choice
  covers the playlist screen only. Headless proof in the commit body.
  Not yet: install, and an upstream PR.
  2026-12-03: NOT YET PUSHED. local/fixes-2026-09 is 3 commits ahead
  of origin: 437c77203d (this feature), 88e3370875 (cheat_user_dir_test
  stand-in for core_info_get_current_core, broken since ff002ee15a /
  RETR-0026), 4079b8a0ec (local-CI.sh skips act:mdns.yml:freebsd in the
  default run, user's choice 2026-12-03). Second gate run of 88e3370875:
  28 PASS, only mdns freebsd FAIL (FreeBSD VM, impossible under act).
  Third push (with the skip) stopped by the user for a shutdown. Next:
  wake wintest, push again, then install the build and open the
  upstream PR.
  Shipped 2026-12-03: pushed 437c77203d, 88e3370875 and 4079b8a0ec
  (local/fixes-2026-09 at 4079b8a0ec). Gate: all PASS, mdns freebsd
  SKIP; the first attempt failed only samples-tasks' mingw step on
  core_signature_test's MoveFileExA under Wine (second time seen; our
  commits do not touch it), and the retry passed. Installed as
  RetroArch/retroarch; previous kept as retroarch.2026-12-02-4d50031a3d.
  Upstream PR: offered, not yet opened.
  2026-12-03: offered upstream as RetroArch PR #20231 (branch
  pr/core-assoc-system, 50ad4a8748, on upstream master 9fdac149b1).
  Pre-PR readability lane: no findings; its two leads checked and
  refuted. ra-pr build clean.
  **Layman:** When you pick a core to run a game, RetroArch should only offer cores that emulate that game's console, not every core you have installed.
  Kind: feature.
  Source: user-request-2026-10-20.

- ✅ [RETR-0041] **FIX — Content Downloader never marks a downloaded archive, because auto-extract deletes it.**
  User report 2026-10-20 with a screenshot: in DOOM, prboom.wad shows
  [#] and "Doom (Shareware).zip" does not, though both were downloaded.
  Root cause, checked on the user's install: the [#] marker
  (DISPLAYLIST_CORE_CONTENT in menu_displaylist.c, upstream #19113,
  067bb2ee17) tests <core_assets_directory>/<category>/<entry name>.
  With core_updater_auto_extract_archive on (default), the zip is
  extracted and deleted. Its members are Doom/doom1.wad and
  Doom/prboom.wad, so the result is downloads/DOOM/Doom/, and nothing
  on disk carries the entry's name. Upstream bug, present on master.
  Fix direction: record each finished download in its category folder
  and let the marker read that record; the folder name cannot be
  predicted from the entry name. Downloads made before the fix are not
  in the record. Pairs with RETR-0039, which needs the same record for
  Core System Files. Upstream PR after the fork.
  2026-10-20: fixed on the fork, df271733a8 (local/fixes-2026-09,
  pushed; local CI five jobs PASS). cb_generic_download records each
  finished Content Downloader file in <category>/.downloaded; the list
  marks an entry on disk or recorded (menu/menu_content_downloads.c).
  Lane samples/menu/content_downloads: 12 checks, 4 red against a stub
  of the old rule, all green with the fix, also under ASan+UBSan; wired
  into local-CI.sh samples-tasks. Not verified in a real menu download.
  Downloads made before the fix stay unmarked until downloaded again.
  Next: the user re-downloads Doom (Shareware).zip in the fork's menu to
  confirm [#]; then an upstream PR (user approval per PR).
  2026-11-04: the user re-downloaded "Doom (Shareware).zip" on the
  installed 625d5e3417 build and it now shows as downloaded.
  2026-11-04: upstream PR #19992 (pr/download-marker), user-approved,
  with RETR-0066. The pre-PR readability review found an uninitialised
  output_path read in cb_generic_download (two early exits with no err);
  fixed in the PR (39d0130c9c) and the fork (80fc994926).
  **Layman:** The Content Downloader says a zip you already downloaded is missing, because RetroArch unpacks the zip and throws it away, and then looks for the zip.
  Kind: fix.
  Source: user-report-2026-10-20.

- ✅ [RETR-0042] **MEDIUM — Self-updater: a failed rollback can lose a program file at the next start.**
  su_undo (self_update.c) ignores both rename results, so
  self_update_replace returns -1 whether the rollback worked or not. If
  putting p.retroarch-old back to p fails, the caller reports "file in
  use", and the next start's self_update_cleanup deletes every
  *.retroarch-old, which is then the only copy of p. Queued, not fixed:
  the fix changes behaviour the spec states (2026-10-03-self-updater.md
  § Windows portable: *.retroarch-old files "are deleted at start-up";
  INV-13), so it needs a spec amendment through review-contract first.
  Proposed: cleanup renames a .retroarch-old back when its original is
  missing instead of deleting it; replace reports an incomplete rollback
  separately and the message says so. User approved 2026-10-21; the
  amendment is drafted as INV-16 in the spec, and review-contract is owed
  before the code.
  2026-10-21: review-contract loop 5 on the INV-16 amendment
  (5171eb6fbd): 3 fixed, 1 surfaced. Do not build INV-16 yet. When the
  undo of the placed new file fails, p keeps the new file and
  p.retroarch-old the old; p exists, so start-up cleanup deletes the
  only old copy. Awaiting the user's decision.
  2026-10-21: INV-16 gate loop 6 (cdf462b48f) — §4.6 repair now removes
  a stale p.retroarch-new first (fixed). One finding awaits the user: if
  the rollback record cannot be made, p is present and start-up or a
  retry still deletes the only old copy. INV-16 waits on that answer.
  2026-10-21 INV-16 gate loop 7 (review-contract, 2 lanes, cap 1): 2
  verified, both surfaced for a user choice, none fixed. (1) A failed
  undo, or a half-done repair, can leave retroarch.exe missing, so there
  is nothing to restart. (2) The start-up repair restores a stale
  .retroarch-old from an earlier update over a file this replace never
  touched. INV-16 is not ready to build until both are decided.
  2026-10-22: INV-16 gate loop 8 (last pass, user ruling 2026-10-21)
  ran, commit 0d69e9f480. 4 findings fixed in the spec; 1 awaits the
  user: files a release adds have no .retroarch-old, so a start-up
  repair leaves them beside the restored old build. Recommended: narrow
  the spec's "not a mixed install" claim to replaced files. Build INV-16
  once that is answered.
  2026-10-22: fixed in ra-fixes 0a5adc7473 to the INV-16 the user
  settled across four gate loops (5-8). The rollback record
  (.retroarch-rollback folder) is made before the first rename; replace
  refuses while it exists and clears leftover *.retroarch-old first;
  su_undo never leaves a name empty; replace returns DONE / UNDONE /
  PARTLY_UNDONE and the task words the third; start-up cleanup puts old
  files back under the record and shows MSG_SELF_UPDATE_ROLLED_BACK. Red
  first (replace 8 checks, cleanup 4), then green: self_update_test
  plain/ASan/UBSan, self_update_net_test 79 checks, make -j4 retroarch,
  local CI 5/5 on push. Not run: the Windows start-up notice, manual on
  wintest (INV-16 Partial in §10).
  **Layman:** If a Windows update fails and putting the old files back also fails, the next start can delete the only copy of a RetroArch file.
  Kind: fix.
  Source: review-code 2026-10-21 lane 1 (su_undo).
  Lanes: self_update.

- ✅ [RETR-0043] **LOW — Self-updater: expand a REG_EXPAND_SZ UninstallString before matching it.**
  The registry read accepts REG_EXPAND_SZ but matches the value
  unexpanded, so a value holding %ProgramFiles% would class an installed
  copy as portable. Fix: ExpandEnvironmentStringsW in
  task_self_update.c before the match. Queued because it needs a Windows
  build and run (ssh wintest) to test. The quoted-arguments half was
  fixed in 4a8a64a797.
  2026-11-05: fixed in a60d6e7daa (local/fixes-2026-09; fork-only code,
  nothing upstream). ExpandEnvironmentStringsW on a REG_EXPAND_SZ value
  before the match. Red then green on the Windows 10 test machine with a
  mingw build of the real task_self_update.c and a temporary key:
  REG_EXPAND_SZ "%TEMP%\retr0043\uninstall.exe" gave WIN_PORTABLE before,
  WIN_INSTALLER_VISIBLE after; plain REG_SZ unchanged. Key and folder
  removed. Pushes with the pending local-CI run.
  **Layman:** An installed RetroArch whose uninstall entry uses a Windows path variable could be treated as a portable copy.
  Kind: fix.
  Source: review-code 2026-10-21 lane 1 lead A2.
  Lanes: self_update.

- 📋 [RETR-0044] **LOW — r7z: locating a block's first pack stream walks every earlier folder.**
  r7z_archive.c sums num_pack over all earlier folders each time a block
  is entered, so the self-updater's per-block entry is quadratic in the
  folder count. Reaching it with a hostile archive needs a compromised
  build server: the download is HTTPS with certificate checking and is
  checked against a published .sha256. Fix: store each folder's first
  pack index in the parse loop. Upstream code in vendored
  libretro-common: upstream PR candidate.
  2026-10-31: still live on upstream 92b11d965b, now in four functions of
  r7z_archive.c rather than one, so the fix is to store each folder's
  first pack index once and use it at all four.
  **Layman:** Unpacking an archive with a huge number of tiny blocks gets slower and slower; only a tampered download could do this.
  Kind: perf.
  Source: review-code 2026-10-21 lane 3.
  Lanes: r7z.

- ✅ [RETR-0045] **LOW — Self-updater: rename preferred to say it means the smaller download.**
  preferred (self_update_file_url's parameter, the check state, the
  offer) reads as a user preference; it means "the smaller download".
  Queued: the rename crosses self_update.h's API, both test files and the
  spec's wording, and a partial rename is worse than none.
  2026-11-05: renamed to small_file in 07b5bce8ab (API, check state,
  offer, harness entry, both test files) and in the spec's §4.5 table
  header. No preferred left in the self-updater; builds and both
  self_update checks pass. Pushes with the pending local-CI run.
  **Layman:** A name in the updater's code is misleading; renaming it makes the code easier to change safely.
  Kind: refactor.
  Source: review-readability 2026-10-21 self-updater re-run, L2 finding 7.
  Lanes: self_update.

- ✅ [RETR-0046] **INVESTIGATE — Self-updater correctness leads from the readability re-run.**
  Ungraded leads for review-code, none yet verified as defects:
  (1) self_update.c memory sum may not count BCJ2's extra inputs;
  (2) the marker's kind line is written but never read;
  (3) self_update_replace's fail path tests i < count, always true there;
  (4) an empty config_dir puts the marker in the current folder;
  (5) the download accepts any 2xx, the checksum only 200;
  (6) su_fs_read truncates silently. Records:
  docs/private/reviews/2026-10-21-findings/review-readability-self-updater/.
  2026-11-05, each lead checked against local/fixes-2026-09:
  (1) true in part: the memory sum counts BCJ2's main input (unpack_size)
  but not its three side streams; r7z_archive_folder_info gives only the
  final size, and the 64 MiB margin covers them. Comment corrected
  (52ee65d7b5); no code change.
  (2) not a defect: the spec (§4.7) defines the marker as version + kind;
  start-up needs only the version.
  (3) true, harmless: every goto fail is inside the loop, so i < count
  always holds there.
  (4) defect, fixed in 2c2b15ba7d: an empty config_dir wrote the marker
  into the current folder, which nothing reads. Regression check in
  self_update_net_test lane checksum, red then green.
  (5) not a defect: a non-200 2xx checksum reply stops the update, and a
  wrong download body fails the archive or checksum check.
  (6) not a defect: the only caller reads the marker into 128 bytes; the
  writer's limit is 64.
  **Layman:** Six possible small bugs in the updater that a reviewer noticed in passing and nobody has checked yet.
  Kind: investigate.
  Source: review-readability 2026-10-21 self-updater re-run, message2.md part 3.
  Lanes: self_update.

- 📋 [RETR-0047] **LOW — Cloud sync: write-then-reopen of a download is copied in three backends.**
  google_drive.c, s3.c and webdav.c each write the download with
  filestream_write_file_atomic and reopen it read-only, with the same
  comment; their failure messages already differ. Queued because the
  obvious home, cloud_sync_driver.c, is not linked by the backend
  samples: putting a helper there is the link break 51f2d28b3d just
  fixed. It needs a home every backend sample links.
  **Layman:** The same few lines are repeated in three cloud services' code, so a future fix could reach only one of them.
  Kind: refactor.
  Source: review-readability 2026-10-21 fork, L3 Q1.
  Lanes: cloud_sync.

- ✅ [RETR-0048] **LOW — Network samples do not rebuild when the driver they include changes.**
  Six samples under samples/network (webdav_reauth, webdav_options,
  webdav_backup, gdrive_backup, s3_backup, smb_backup) #include a
  network/cloud_sync/*.c file, and their Makefiles do not list it as a
  dependency. A local rerun after editing the driver tests a stale
  binary: measured on webdav_reauth, which passed against unfixed code
  until make clean. CI builds clean, so only local reruns are hit. Fix:
  add the included .c to each test object's prerequisites.
  2026-11-05: fixed in f6179447ff for webdav_reauth, webdav_options,
  webdav_backup, gdrive_backup and smb_backup. s3_backup already had the
  rule upstream, so five, not six. Red then green: after touching each
  driver, make -n recompiled none of the five tests before, all after.
  All five checks pass. Upstream PR question filed on RETR-S0115.
  **Layman:** Some cloud-sync tests can pass against old code when re-run locally, because they are not rebuilt after a change.
  Kind: test.
  Source: close-findings 2026-10-21 (found while fixing cloud sync).
  Lanes: samples/network.

- ✅ [RETR-0049] **LOW — Scan inside a playlist can, rarely, select one past the last entry.**
  menu_playlist_random_selection() (menu_driver.c) draws with
  random_range(start, total - 1), which returns total when rand() is
  within 64 of RAND_MAX: the float rounds the ratio to exactly 1.0,
  about 3 in 10^8 per draw.  The loop then exits, as the draw differs
  from the selection, and Scan sets selection_ptr one past the end.
  The same overshoot froze the Playlists-tab Scan until 473cd744ec,
  whose loop drew millions of times per press; this one draws once or
  twice, so it is rare.  Fix: treat a draw equal to total as total - 1,
  or pick an index as menu_playlists_tab_random_selection() does.
  Unverified: whether an empty list (total 0) can reach it; a playlist
  view normally carries a placeholder row.  Upstream code: PR
  candidate.
  Fixed by upstream's random_range() in retro_math.h (bfb1a09ac4, which
  landed our PR #19904 with the maintainer's change): the draw can no
  longer pass max. In the fork since the 2026-10-31 merge, 6a44252e53.
  **Layman:** Very rarely, picking a random game in a playlist could point the menu one row past the end of the list.
  Kind: fix.
  Source: close-findings 2026-10-22 (found next door while fixing the menu group).
  Lanes: menu.

- ✅ [RETR-0050] **MEDIUM — local-CI.sh act runs fail at actions/cache before any step runs.**
  `./local-CI.sh act:Linux-menu-harness.yml` at 3aa9c12827 failed in
  its "Restore ccache" step: act copying actions-cache@v4 into the
  container got "statat var/run/act: path escapes from parent" from the
  podman daemon.  Checkout had succeeded; no build or test step ran.
  Every ACT_WORKFLOWS file that uses actions/cache is likely hit the
  same way; only this one was run.  Until fixed, the menu harnesses
  (playlist_nav, network_settings, playlists_scan, settings_display)
  run only by hand in a non-Qt tree.  Take with the local-CI.sh group
  (RETR-0021 ruled order).
  2026-10-22: fixed in a72b6a3d98 and 40fa0294e0 on local/fixes-2026-09.
  Cause, reproduced on a toy workflow: plain run: steps worked; act
  copying an action into /var/run/act failed because the act image's
  /var/run links to /run and podman refuses to copy through it.
  local-CI.sh now runs act on a local image built from it with a real
  /var/run, the package lists filled and ccache installed (the
  workflows' "Enable ccache" step installs it with no apt-get update),
  and nproc/getconf reporting LOCAL_CI_JOBS. act:Linux-menu-harness.yml
  then passed 16 steps, all four menu harnesses included, and failed on
  content_load_test's own assertion (RETR-0055).
  **Layman:** The on-request local copy of the project's menu tests stops before testing anything, so those tests cannot be run locally that way.
  Kind: fix.
  Source: close-findings 2026-10-22 (menu group, running act:Linux-menu-harness.yml).
  Lanes: local-CI.sh.

- ✅ [RETR-0051] **MEDIUM — Upstream replay fixes the fork still lacks.**
  Found while closing the replay/input group: upstream/master has
  replay commits since the fork's last merge (6bf58823c6) that the
  fork does not carry. The close-findings run carried only the parts
  its findings needed (e6f2b99db4, 2b330e14d0, 1d009c440c). Still
  missing, each checked against upstream/master on 2026-10-22:
  - 73dde88f91 a header with no block layout plays without an index.
    Upstream says a recorder built without statestream writes block
    sizes of 0; the fork's header check refuses them, so such a
    replay would not play on a statestream build (unverified on the
    fork). Until this lands, samples/tasks/bsv_statestream's
    no_layout lane fails on the fork; run its other lanes by name.
  - 52841a2258 a compressed checkpoint decodes to exactly its
    header's size.
  - 35080c9ffc a bucket that cannot grow fails the insert.
  The fork's bsvmovie.c and upstream's have diverged; each pick
  conflicts, and upstream's text should win where it covers the same
  case. The fork's branch is far behind upstream/master overall, so
  a full upstream merge (RETR-S0115) would bring these too.
  2026-11-05: all three are in local/fixes-2026-09 (ancestors of
  84987f7a92, through the upstream merges), and every added code line of
  each is present in the fork's files. samples/tasks/bsv_statestream:
  the no_layout lane ("layout") passes and all lanes pass. Closed.
  **Layman:** The official project has fixed more replay bugs since our last merge; we should bring those fixes over.
  Kind: fix.
  Source: close-findings 2026-10-22 (replay/input group).
  Lanes: replay.

- ✅ [RETR-0052] **LOW — Which replay checkpoint failures end playback is unstated.**
  Readability finding L5 Q5 (MEDIUM), review 2026-10-21
  (docs/private/reviews/2026-10-21-findings/review-readability-fork/return-L5-input-replay.md).
  bsv_movie_load_checkpoint sets BSV_FLAG_MOVIE_END itself on an
  allocation failure, a truncated read and the size checks, but not on
  a zlib or zstd failure, an unknown compression or encoding, or a
  statestream decode failure. Its callers already end the movie on any
  failure when asked (end_movie in bsv_movie_read_next_events), and
  bsv_movie_reset_playback deliberately does not. Not fixed now: it
  needs a decision on whether a failure inside the function may end
  playback when the caller did not ask, then one rule and one comment.
  Upstream has the same split (bsv_movie_set_end), so decide with
  RETR-0051.
  2026-11-05: RETR-0051 is closed (upstream's replay fixes are in), so
  this no longer waits on it.
  Waiting-on: user (should a damaged checkpoint end replay playback by
  itself, or only when the caller asks? Recommendation: only when the
  caller asks - drop the function's own BSV_FLAG_MOVIE_END sets, since
  every caller that wants an end already asks, and state that rule in
  one comment; then offer it upstream, which has the same split.
  2026-11-05)
  Decided 2026-11-23 by me under the user's 2026-11-21 delegation
  of technical questions: take the recommendation (end playback only
  when the caller asks).
  Shipped 2026-12-02 in 30726f381e (local/fixes-2026-09, pushed, gate
  all PASS). bsv_movie_load_checkpoint no longer raises MOVIE_END on
  its three own failures (sizes disagree, out of memory, truncated
  read); one comment above it states the rule: the caller decides.
  Playback (end_movie true) still ends the movie on any failure; a
  seek (end_movie false) now reports "seek failed" and plays on for
  every kind of damage, where before only some kinds ended it.
  Red/green: bsv_checkpoint_bounds_test and bsv_replay_init_test
  (new damage_end_rule lane) failed 3 checks before, pass after in
  the four Linux-samples-tasks.yml configurations; bsv_statestream_test
  passes. Upstream has the same split: an upstream PR candidate.
  2026-12-03: offered upstream as RetroArch PR #20232 (branch
  pr/replay-checkpoint-end, d7113f985b, on upstream master 9fdac149b1).
  Pre-PR readability lane found the new comment's "a seek reports the
  failure" untrue (bsv_movie_scan_to stops silently on a failed
  checkpoint); comment fixed on the PR and in the fork (4b8e93845d).
  Replay sample tests pass on the PR branch, plain and ASan+UBSan.
  **Layman:** When a replay file is damaged, some kinds of damage stop playback at once and others leave it to the caller, and nothing says why.
  Kind: review-fix.
  Source: close-findings 2026-10-22 (replay/input group).
  Lanes: replay.

- 📋 [RETR-0053] **LOW — content_replace_file repeats filestream_write_file_atomic's rename step.**
  Readability finding L6 Q1 (MEDIUM), review 2026-10-21
  (return-L6-runloop-save-netplay.md). content_replace_file and
  content_tmp_path (tasks/task_save.c) repeat the rename step and the
  ".tmp" naming of filestream_write_file_atomic
  (libretro-common/streams/file_stream.c). They already differ: the
  libretro-common copy also handles a VFS rename callback that refuses
  an existing destination. Not fixed now: one shared helper belongs in
  vendored libretro-common, so it has to go upstream first (CLAUDE.md:
  patch upstream and re-vendor).
  **Layman:** Two copies of the code that swaps a finished save into place could drift apart.
  Kind: refactor.
  Source: close-findings 2026-10-22 (replay/input group).
  Lanes: save.

- ✅ [RETR-0054] **INVESTIGATE — Recording after a replay state load may read a superblock the load removed.**
  Open question 3 of review-code lane 7, review 2026-10-21
  (review-code-leads/lane-07-replay-runahead.result). In
  bsv_movie_write_deduped_state, a block that matches last_save takes
  its index from uint32s_index_get(movie->superblocks,
  movie->superblock_seq[superblock])[block] without a NULL check.
  The state-load path that clears the indexes with
  uint32s_index_remove_after(..., 0) and then
  bsv_movie_scan_from_start does not itself clear cur_save_valid; the
  frame-rewind path does. Whether the rescan leaves superblock_seq
  naming only superblocks it re-created is not settled. Upstream has
  the same line. Check: record with statestream, load a state on the
  same timeline, keep recording, under ASan.
  2026-11-05: not a defect, by code reading on local/fixes-2026-09
  (84987f7a92); not run under ASan. The lookup in
  bsv_movie_write_deduped_state is reached only when can_compare_saves,
  which needs cur_save_valid. bsv_movie_scan_from_start, called by both
  state-load branches after uint32s_index_remove_after(..., 0), sets
  cur_save_valid = false. The only site setting it true is the end of
  the checkpoint writer, after a write that rebuilt superblock_seq. So
  the first checkpoint after a load writes without the last_save
  comparison, and later ones look up the sequence that write made. The
  premise "the state-load path does not clear cur_save_valid" no longer
  holds. Reopen if an ASan record-load-record run says otherwise.
  **Layman:** Loading a save state while recording a replay might, in one path, make the recorder read memory that was already freed. Unconfirmed.
  Kind: investigate.
  Source: close-findings 2026-10-22 (replay/input group).
  Lanes: replay.

- ✅ [RETR-0055] **MEDIUM — content_load_test's screenshot lane fails in Linux-menu-harness.yml under act.**
  `./local-CI.sh act:Linux-menu-harness.yml` (local/fixes-2026-09,
  40fa0294e0) passed every step before "Build and run
  content_load_test", whose screenshot lane failed with "the
  screenshot finished in 57 checks for 240 rows: encoded in one go".
  The lane expects the PNG encode to take at least one queue check per
  row. Not yet known: whether it fails natively (the step needs the
  workflow's earlier build steps, so it cannot run alone), whether
  upstream's test or task_screenshot.c differ, or whether the act
  container's CPU count changes the path. Found while closing RETR-0050;
  not fixed then because it is outside that group's subject.
  2026-11-02, fixed by upstream's 3193e338f3, which came in with merge
  6a44252e53; no fork change. That commit makes the lane survive a
  descheduled check: the screenshot then finished its remaining rows at
  once, failing about one run in six, the symptom seen here. The match
  is by symptom; the old failure was not replayed. At ccec8a6e2b the
  workflow passed on GitHub (run 41475707851, screenshot lane 242 checks
  for 240 rows) and under act (`./local-CI.sh
  act:Linux-menu-harness.yml`), one run each.
  **Layman:** One of the menu tests fails when run locally: it expects a screenshot to be saved a piece at a time, and here it was saved all at once.
  Kind: fix.
  Source: close-findings 2026-10-22 (local-CI.sh group, next door: act:Linux-menu-harness.yml at 40fa0294e0).
  Lanes: samples/tasks/content_load, tasks/task_screenshot.c.

- ✅ [RETR-0057] **SYNC — merge upstream master (92b11d965b) into local/fixes-2026-09.**
  Merge commit 6a44252e53 on local/fixes-2026-09; its body lists how
  the clashing files were settled and what the fork gave up. Follow-ups:
  local-CI.sh rework (23ab0fe2af), self_update network
  test link fix (1f6c129fb7). Pushed through the local gate, every job
  PASS: c89, samples-tasks, samples-tasks-http, common-samples-codecs,
  -formats and -core, config-fuzz, linux-i686, headless-i686.
  Given up to upstream's versions: the fork's saving helpers, its
  settings pool check, bsvmovie.c's checkpoint guards, and its copies
  of samples upstream also added. No fork lane now covers a failed
  rename keeping the old save; upstream's c24fd90825 made that fix.
  Not checked: HAVE_GAME_AI builds (off here), and the act workflows,
  which run on request. Upstream's new tools/ci_local.py also reads and
  runs workflows; local-CI.sh was not compared against it.
  **Layman:** Bring in the official project's month of changes without losing the fork's own features and fixes.
  Kind: chore.
  Source: user-request-2026-10-31.

- ✅ [RETR-0058] **local-CI.sh: act jobs run closer to a GitHub runner.**
  Shipped as ff45c49ca9, on local/fixes-2026-09, pushed through the gate at dbcfefdade on
  2026-11-02: all 24 selected jobs passed.

  Causes found, each with its fix in the commit body: process 1 does not reap, so a killed
  Xvfb's zombie blocks the next (--init); act drops empty directories, so a detached clone
  is "Not a git repository" (the clone is on a branch); act ignores --concurrent-jobs for
  matrix legs, which race on its copy of an action (--action-offline-mode); and packages,
  capabilities and history the runner has and act's container lacked.

  A default run no longer selects Windows-wine-*, at the user's request (2026-11-02): they
  slow the desktop. Windows checks go to the Windows machine.

  Correction to the handoff: "act leaves .git out" was wrong, and so were the leads that
  linux-modules-extra broke the vkms lane and that Xvfb lanes clash on the host network.
  **Layman:** The local test system failed for reasons unrelated to the code; those causes are fixed, so a failure now usually means a real problem.
  Kind: chore.
  Source: user-request-2026-11-02.
  Lanes: local-CI.sh.

- ✅ [RETR-0059] **Two fork defects the gate found: a leftover DRM framebuffer call and misordered self-update sublabels.**
  dbcfefdade: the merge at 6a44252e53 left DRM_IOCTL_MODE_ADDFB beside upstream's ADDFB2 in
  modeset_create_dumbfb, on a drm_mode_fb_cmd2. Red: drm_surface_lifetime_test, and
  drm_vkms_live_test's exit 77 under a real vkms kernel in qemu. Green: both, in the gate.
  drm_gfx.c is identical to upstream again.

  069e720b32: dab9d538f8 put three self-update rows out of enum order in the binary-searched
  sublabel_map[]. Red and green: tools/sublabel_map_check.py. The menu was not run to see the
  sublabels.
  **Layman:** The plain DRM video driver could fail to create its screen buffers, and three self-update menu entries could lose their help text. Both are fixed.
  Kind: fix.
  Source: user-request-2026-11-02.
  Lanes: gfx/drivers/drm_gfx.c, menu/cbs/menu_cbs_sublabel.c.

- ✅ [RETR-0060] **HIGH: the push gate picks its act workflows from the last commit only.**
  The hook runs local-CI.sh in a fresh detached worktree (the log says "branch: HEAD"), where
  @{upstream} does not resolve, so changed_jobs falls back to HEAD~1. Seen at dbcfefdade: 15
  workflows, those for drm_gfx.c and the tree-wide checks. `--list-changed` in the worktree
  named 34 for the same eight commits. The nine default jobs cover the whole tree regardless.

  For this push, these ran by hand on nearly the same tree and passed: Linux-network-clients,
  Linux-overlay-on-screen, Linux-menu-media's rgui-media and window-toggle-media, Windows-wine-menu.
  Not rerun since their earlier failure or at all at this tree: the rest of that list.

  The hook's stdin names the remote ref's old value, a likely source for the base. Not yet tried.
  Fixed in ccec8a6e2b on 2026-11-02. changed_jobs now reads the old remote value from the hook's ANTS_PUSH_REFS; a new branch or a detached run by hand counts everything on no remote. Commits upstream already has no longer count: merge 6a44252e53 named 10,993 files before and none after. ANTS_PUSH_CHANGED was not used, because it lists a merge's files.

  Proof: at dbcfefdade, detached, with the push's refs given, 15 workflow jobs before and 34 after, none lost. The real hook ran it on the one-commit push of ccec8a6e2b and passed, with 12 changed-file act jobs. A one-commit push cannot tell the old base from the new one, so the first real multi-commit push is the hook's own proof of the wider selection.
  2026-11-04, first real multi-commit push (964cb8d1ac, 625d5e3417): the
  gate chose act jobs from both commits, adding compile-matrix,
  menu-harness and samples-unclaimed for the second; 24/24 PASS. GitHub
  then refused with a 500 during its incident, so the push went with
  SKIP_LOCAL_CI=1 on the user's OK, the same SHA already gated.
  **Layman:** When several commits are pushed together, the extra tests are chosen from only the newest one, so the others can miss tests made for them.
  Kind: fix.
  Source: user-request-2026-11-02.
  Lanes: local-CI.sh.

- ✅ [RETR-0061] **Local CI failures left unfixed on 2026-11-02.**
  Windows-wine-views: d3d9_hlsl without Direct3D9Ex, 13 cases failed and then "Xvfb did not
  become ready on :90". The six main driver runs passed, 337 cases, 0 failed. It ran before
  --init, whose zombie fix fits that error; not rerun, as the user asked for no Wine load.

  Linux-vulkan-validation: before --init and --action-offline-mode, the SDL views lanes failed
  on Xvfb and the threaded-video matrix on act's action race. No full run since. The push gate
  ran wait-checkers only.

  Linux-samples-gfx vulkan-upscaler: a 128-byte leak inside libLLVM. Suppressed in act's image,
  not yet seen passing.

  Linux-menu-media subtitle-sidecars: subtitle_load_test.c asserts a request is unfinished right
  after queueing it, which a threaded queue can break. Failed once, passed once. Upstream's file,
  unchanged here; a candidate for an upstream fix.

  Skipped under act, GitHub only: Samba AD DC Kerberos lane (IDs from 3000000, /etc/subuid maps
  65536) and NFSv4 against nfs-ganesha (no file handles on overlayfs, creates refused on tmpfs).
  A larger /etc/subuid range may open the first; not tried, as it changes the whole machine.

  GitHub Actions: the setting reads enabled since 2026-11-02, but a by-hand run is refused with
  "Actions has been disabled for this repository". Probably the fork's confirmation button on
  the Actions page; unconfirmed.
  2026-11-02, GitHub. The user pressed the button on the fork's Actions page and by-hand runs now start, so that was the cause. At dbcfefdade: Linux-vulkan-validation (run 41453246447) passed all 16 jobs, Linux-samples-gfx (run 41453251927) passed all 12. That settles the Vulkan and vulkan-upscaler entries above: both failures were local to act.

  Linux-network-clients, which holds the Samba and NFS lanes, cannot start by hand: 404, because the workflow is not on the fork's default branch, whose master dates from 2026-09-25. Those two lanes stay unrun on the fork.

  The user's rule, 2026-11-02: only what is ours must be green; a failure from code that is not ours is libretro's to fix. So subtitle-sidecars is not ours to fix, and it stays only a possible upstream PR. Windows-wine-views' d3d9_hlsl failure is not yet attributed.
  2026-11-02, Windows-wine-views d3d9_hlsl without Direct3D9Ex, tested
  on wintest (GTX 1050), not under Wine: no sign it is ours; no fix
  made. run.py's own cases, in a window, one at a time, pointer and
  memory cases left out. Fork ccec8a6e2b and upstream merge base
  92b11d965b gave the same results: 57 pass, 5 fail. The fork with
  Direct3D9Ex gave the same again. The fork changes no D3D9 driver file
  since that base. The five are exact-3ds-rgb565 through a preset, "no
  marker found"; upstream's as well, cause not looked into, and
  upstream's Wine runs pass them, so they may be this GPU's or the
  window's. Limits: the original log is gone, so the 13 Wine cases are
  not named, and a failure only under Wine is not ruled out. Not rerun
  under Wine, at the user's request.
  2026-11-02, closed: every entry is settled and none needs a fork fix.
  Vulkan and vulkan-upscaler were local to act. subtitle-sidecars is
  upstream's file and only a possible upstream PR, which needs the
  user's say. d3d9_hlsl shows no sign of being ours. Known gap, not closed by this: the Samba and NFS lanes still run neither
  under act nor on the fork, because Linux-network-clients is not on the
  fork's default branch.
  **Layman:** A few local test runs still fail or are skipped; each is listed here with what is known.
  Kind: investigate.
  Source: user-request-2026-11-02.
  Lanes: local-CI.sh.

- ✅ [RETR-0062] **LOW — task_screenshot.c carries two fork guards that upstream now has too.**
  screenshot_dump, on local/fixes-2026-09: the `if (!task)` block and the
  `new_screenshot_dir[0] = '\0'` line each appear twice, ours beside upstream's since merge 6a44252e53. The guard is ours from
  a8dfea395a. Harmless: the second check never fires. Fix: drop ours. Fetch
  upstream first, as this function has moved.
  Fixed 2026-11-04 in 964cb8d1ac on local/fixes-2026-09: our copy of
  each guard dropped; screenshot_dump matches upstream/master at both
  sites. The file compiles clean; no test covers it.
  **Layman:** A screenshot safety check is written twice since a merge; it does no harm but should be tidied.
  Kind: fix.
  Source: local-CI session 2026-11-02 (diff of tasks/task_screenshot.c against merge base 92b11d965b).
  Lanes: tasks/task_screenshot.c.

- ✅ [RETR-0063] **INVESTIGATE — Starting many downloads at once crashed RetroArch; check the fork.**
  User report 2026-11-04: in the past, starting too many downloads at
  once made RetroArch crash and close. Seen on the official build; which
  version and which downloader are unrecorded. Since 1.22.2 the fork and
  upstream carry several fixes to download and task lifetimes: task_http
  state kept alive until retired (7890b0aa87), task_core_updater
  use-after-free fixes (4e29789925, 74f6867163), task_decompress
  (44a041cf96), task_queue retirement (36e214f562). Any of these may be
  the cause. Unverified: no repro yet. Next: the user queues many
  downloads in the fork build; on a crash, read the coredump backtrace.
  2026-11-04: on the 625d5e3417 build the user queued four downloads at
  once with no crash. More were hard to queue because the cursor kept
  jumping to the top while a download ran (RETR-0065).
  2026-11-04: the user queued many downloads with no crash and saw at
  most four running at once. No fixed limit of four was found in
  tasks/task_http.c or libretro-common/net/net_http.c, so this cap is
  not explained yet.
  2026-11-05: the "at most four" is the on-screen notification cap,
  MSG_QUEUE_ONSCREEN_MAX (4) in gfx/gfx_widgets.h; further task messages
  wait in task_pending until a slot frees. It limits what is shown, not
  how many downloads run. With the user's 2026-11-04 many-download run on
  the fork showing no crash, the fork does not reproduce the old crash;
  closed. Reopen on any new crash, with the coredump backtrace.
  **Layman:** Queuing lots of downloads used to crash RetroArch; check whether our version still does.
  Kind: investigate.
  Source: user-report-2026-11-04.

- 🚧 [RETR-0064] **CHORE — Make the fork the user's everyday RetroArch: install a fresh build, switch the app menu, sync weekly.**
  User decision 2026-11-04. (1) Build local/fixes-2026-09 after its
  pushes land, and install it as /mnt/Games/Scripts/Linux/RetroArch/
  retroarch, the binary retroarch-fork.sh runs; keep the old one as
  retroarch.OLD. The current one, built 2026-10-22, cannot be shown to
  carry df271733a8 (RETR-0041): its version stamp names a docs commit.
  (2) ~/.local/share/applications/retroarch.desktop: "RetroArch" runs
  /mnt/Emulators/Multi-System/RetroArch/retroarch-fork.sh; add
  "RetroArch (official)" running retroarch-portable.sh. Both share the
  AppImage's .home, so settings and saves carry over. (3) Weekly: merge
  upstream/master into the fixes branch, pass local CI, rebuild, install.
  Last merge 2026-10-31 (6a44252e53); 130 upstream commits behind on
  2026-11-04. Then the user tests RETR-0041 (Doom [#]), RETR-0038
  (System Name line) and RETR-0063 (many downloads at once).
  2026-11-04: steps (1) and (2) done. Built 625d5e3417 with make -j4
  ("Version: 1.22.2 Nov  4 2026"); df271733a8 and 964cb8d1ac are its
  ancestors. Installed as retroarch (sha256 6d0bd4fa...), the
  2026-10-22 binary kept as retroarch.OLD. retroarch.desktop now runs
  retroarch-fork.sh; new retroarch-official.desktop runs
  retroarch-portable.sh; both pass desktop-file-validate. Open: the
  user's menu tests (RETR-0041, RETR-0038, RETR-0063) and the weekly
  merge, due about 2026-11-07.
  2026-11-05: weekly merge done early as 84987f7a92 (upstream 24457eef48,
  176 commits), so one local-CI run gates it with 80fc994926 and
  3c853184e1. Those two had not pushed: the 2026-11-04 push stopped when
  a CI job lost DNS, and a 2026-11-05 retry failed under load average 24
  from other sessions (vp9 build killed, two speed floors missed), none
  in code the commits touch. The push now waits for load below 6. Five
  conflicts, all upstream's own forms of our fixes (#19954, #19956);
  resolved in the merge body. Sample checks pass; make -j4 builds.
  Next: once the push gates green, install the build (keep
  retroarch.OLD).
  2026-11-05 08:00: the 04:20 gate failed on stale ci_paths filters, an
  unclassified PS2-runtime.yml and one menu timing flake; fixed in
  b1aefee5f6 (filters regenerated by tools/ci_paths.py, PS2-runtime.yml
  GitHub-only), and the two failed jobs re-ran green apart from act's
  container teardown. The push of b1aefee5f6 is queued as cc-job
  push-fixes (detached, survives a session restart): it waits for load
  below 6 (load 11 at 08:00), then runs the full gate. Next: when it
  lands, make -j4 in ra-fixes, save the installed binary (built
  2026-11-04 16:33) as retroarch.2026-11-04, never touching
  retroarch.OLD, install, and tell retrodb-0d.
  2026-11-05: the push of b1aefee5f6 landed (ab629a497e..eebfac1c1a, all
  gate jobs green), after the 09:00 attempt failed on
  samples-gfx-display's 20 min install limit under load. Next per this
  item: make -j4 in ra-fixes, save the installed binary, install.
  2026-11-08: built eebfac1c1a with make -j4 in ra-fixes and installed
  it as retroarch (sha256 9c64ebbb...; --version stamp "Nov  5 2026",
  from an object make did not rebuild). The 2026-11-04 binary is kept
  as retroarch.2026-11-04 (sha256 f7de75c7..., not the 6d0bd4fa...
  recorded above: unexplained); retroarch.OLD untouched. Open: the
  user's menu tests (RETR-0041, RETR-0038, RETR-0063) and the next
  weekly merge, due about 2026-11-12.
  2026-11-12: weekly merge done. Three upstream merges on
  local/fixes-2026-09: 29493715aa (679e334c72, 507 commits, ten conflicts
  resolved in its body), fa92738e16 (5ab2152e6a, upstream's follow-up
  fixes) and 5ba8a4d0fb (2a688d8f43). Gate fixes: 332224ddc1 (MPEG-2
  step, -vf setfield=tff; upstream PR #20074) and ef89f26fe3 (two
  FFmpeg-9 mismatch steps left out, RETR-0071, user decisions). The push
  5eb10b1ffe..ef89f26fe3 landed with every gate job passing. Built
  ef89f26fe3 with make -j4 and installed as retroarch (sha256
  f8ed1eeb..., --version "Nov 12 2026"); the 2026-11-08 binary (sha256
  9c64ebbb...) kept as retroarch.2026-11-08; retroarch.OLD and
  retroarch.2026-11-04 untouched. Next weekly merge due about 2026-11-19.
  Open: the user's menu tests (RETR-0041, RETR-0038, RETR-0063).
  2026-11-15: weekly merge done early as aff65adc09 (upstream
  84ed6780ee, 155 commits). One conflict (task_core_updater.c, took
  upstream's handle_drop line; reason in the merge body). make -j4
  builds with no warnings. Push queued as cc-job push-fixes-1115: it
  waits for load below 6 (load 19 from other sessions at 07:36), then
  runs the full gate. Next: when it lands, install the build, keeping
  the 2026-11-12 binary as retroarch.2026-11-12.
  2026-11-15: merge aff65adc09 and ff002ee15a pushed (gate green on the
  second run; the first failed on RETR-0072). Built with make -j4 and
  installed as RetroArch/retroarch (sha256 81f4b34c089bf2ed...,
  "Version: 1.22.2 Nov 15 2026"). The previous binary is kept as
  retroarch.2026-11-12 (sha256 f8ed1eeb46719700...).
  2026-11-21 weekly merge: upstream 360044e27e merged as 7ded07d8c7; six
  conflicts resolved (qb/config.libs.sh, runahead.c,
  input/bsv/bsvmovie.c, menu/drivers materialui/ozone/xmb; commit body
  lists each). The gate failed twice before passing: 9e89dd8caf
  (upstream strftime_am_pm_test failed under LC_TIME=en_ZA.UTF-8, a
  24-hour locale), d67fe897e2 (eight new upstream workflows classified),
  b59b2186b9 (cheat samples lacked stubs for two calls ff002ee15a
  added). Pushed 9b310c368c..b59b2186b9, 24/24 jobs PASS. Installed
  RetroArch/retroarch from 7ded07d8c7 (sha256 d4a26c2f34...); previous
  binary kept as retroarch.2026-11-15. Build note: three stale obj-unix
  .d files named sources upstream moved and had to be deleted. Candidate
  upstream PR: the strftime test fix (needs the user).
  **Layman:** Our version of RetroArch becomes the one the menu starts, kept up to date with libretro every week.
  Kind: chore.
  Source: user-decision-2026-11-04.

- ✅ [RETR-0065] **FIX — While a download runs, the downloader list's cursor keeps jumping back to the first entry.**
  Reported 2026-11-04 on the installed 625d5e3417 build, with a
  screenshot of Core System Files Downloader showing "Updating core:
  Commodore - Amiga (PUAE 2021)" at 22%. Scrolling works again once the
  download ends. Not yet located. Ruled out: df271733a8 (RETR-0041; it
  adds no refresh) and 33eef2765b (the Ozone change runs on tab switch
  only). Next: does the official AppImage do the same? That decides
  ours or upstream's. Separately, the Core System Files list never
  marks a downloaded file: cb_generic_download's "[#]" covers only
  MENU_ENUM_LABEL_CB_CORE_CONTENT_DOWNLOAD.
  2026-11-04: upstream's bug: the user saw it on the official AppImage
  too. Where the cursor goes to 0: menu_displaylist_process applies
  MD_FLAG_NEED_CLEAR, which the DISPLAYLIST_CORE_SYSTEM_FILES case sets,
  on every rebuild. The trigger is unknown. A gdb run (break
  menu_displaylist_ctl, log $edi and bt) while the user downloaded
  content and system files did not jump: every list build came from the
  user opening a list. The morning jump came during "Updating core", so
  the next try needs a core update in progress. Candidates:
  cb_task_core_backup's ENTRIES_NEED_REFRESH, or the
  CMD_EVENT_CORE_INFO_INIT reload. Waiting for a real core update (user,
  2026-11-04). The gdb script is kept at
  ~/.local/share/claude-scratch/ra-cursor/ (cmds.gdb, run.sh). The
  release build has no line info, so it breaks on function names only.
  Separate: going back to Main Menu also lands on the first entry; not
  yet looked at.
  2026-11-05: the 2026-11-04..05 upstream commits carry no fix for this.
  Code reading: cb_task_core_backup sets ENTRIES_NEED_REFRESH once per
  backup, and task_core_updater.c only clears refresh flags; neither
  repeats during one download, so the repeating trigger is still unknown.
  Waiting-on: user (say when a core update is next run, so the gdb
  script in ra-cursor/ can watch it; recommendation: run "Update
  Installed Cores" once with me attached, 2026-11-05)
  2026-11-23: reproduced headless, no user run needed. User approved (2026-11-23)
  the test; then asked me to run such tests myself. Harness:
  Scratchpad/RetroArch/ra-cursor/ (headless.sh runs the installed
  binary under gdb with its own HOME, null video, Ozone, network
  commands on port 55399; down.py presses MENU down and reads
  SELECTED). Recipe: copy cores into the scratch cores folder,
  append a byte to each so Update Installed Cores re-downloads them,
  include a large one (puae2021), start the update, enter Core
  System Files Downloader, press down. Result: the cursor went
  10 -> 0 and 1 -> 0 with no input while cores finished.
  Cause: each finished core runs cb_task_core_backup, which sets
  MENU_ST_FLAG_ENTRIES_NEED_REFRESH; the refresh rebuilds
  DISPLAYLIST_CORE_SYSTEM_FILES (deferred_push_core_system_files_list),
  which always sets MD_FLAG_NEED_CLEAR, so the selection goes to 0.
  DISPLAYLIST_CORES_UPDATER sets NEED_CLEAR only conditionally, so
  Core Downloader keeps its cursor (checked: no jump there).
  Next: check upstream/master, then drop the unconditional
  NEED_CLEAR on the fixes branch and prove it with the same run.
  The Waiting-on above is answered.
  Shipped 2026-11-23 in 96975ec899 (local/fixes-2026-09, pushed, gate
  all PASS) and installed in RetroArch/retroarch (previous build kept as
  retroarch.2026-11-21). DISPLAYLIST_CORE_SYSTEM_FILES now clears the
  cursor only when opened (the selection buffer does not hold its own
  entries) or when the cursor is past the new end. Red/green headless
  (ra-cursor/cursor-test.sh, 24 cores updated, 113 down presses):
  7ded07d8c7 jumped 4 times; the fix 0 times in three runs, the last on
  the installed copy with 17 refresh rebuilds. Upstream has the same
  code: an upstream PR candidate. The separate Main Menu observation
  moved to its own item.
  **Layman:** While something downloads, you can't scroll down the download lists: the cursor keeps going back to the top.
  Kind: fix.
  Source: user-report-2026-11-04.

- ✅ [RETR-0066] **FEATURE — Mark downloaded files with [#] in Core System Files Downloader too.**
  User request 2026-11-04: the download mark everywhere zip files are
  downloaded. Core Downloader already marks installed cores ([#], [#!]
  for locked ones), and Content Downloader got the mark in RETR-0041.
  Core System Files Downloader and Thumbnails Updater show none: the
  "[#]" in cb_generic_download covers only
  MENU_ENUM_LABEL_CB_CORE_CONTENT_DOWNLOAD. Reuse RETR-0041's record
  (menu/menu_content_downloads.c), since a system-files zip is
  extracted and deleted the same way.
  2026-11-04: ab629a497e on local/fixes-2026-09. Core System Files
  Downloader records a finished download in <system>/.downloaded and
  marks it [#], through menu_content_downloads_mark(), which the
  Content Downloader now shares. Thumbnails Updater left out: the
  zipped thumbnail-pack list no longer exists, and the Playlist
  Thumbnails Updater fetches single images. samples/menu/
  content_downloads: red (undefined reference), then 17/17 green, also
  under ASan+UBSan. make -j4 clean; installed as RetroArch/retroarch
  (sha256 f7de75c7...). Push gating. Open: the user's check in the
  menu. Files downloaded before this change stay unmarked until
  downloaded again.
  2026-11-04: the user downloaded a system file on the installed build
  and confirmed the [#] mark.
  2026-11-04: ab629a497e pushed; local CI 29/29 PASS.
  2026-11-04: upstream PR #19992 with RETR-0041 (see there); fork fix
  80fc994926.
  **Layman:** Every download list shows which files you already have, not just the Content Downloader.
  Kind: feature.
  Source: user-request-2026-11-04.

- ✅ [RETR-0067] **CHORE — Local CI: move timing floors out of the push gate; check why the vp9 build was terminated under load.**
  2026-11-05: with load near 24 on 12 cores, local-CI.sh failed with no
  code cause: samples-tasks (scan throughput factor 0.98 vs limit 0.80),
  samples-tasks-http (246724 bytes per net_http_update vs floor 262144),
  common-samples-codecs (formats/vp9 build ended "make: *** Terminated").
  ~/.claude/standards/local-gate.md § 9's lever "Timing, performance and
  end-to-end tests outside the push gate" fits the two floors: run them
  on a schedule, not per push. The vp9 build: SIGTERM, not the OOM
  killer's SIGKILL, with 15 GiB available, so first find who terminated
  it (a local-CI job timeout?) before applying § 9's "Build parallelism"
  lever (size jobs by memory). Stopgap meanwhile: hold the push until
  load falls (know_how timed-gates-under-machine-load). Reported to
  claude-config; annotated on CFG-0724.
  2026-11-05: the vp9 "Terminated" is a wall-clock limit, not memory:
  .github/workflows/Linux-libretro-common-samples.yml builds each sample
  under `timeout 300 make -j2 all`, which local-CI.sh mirrors; the ASan
  vp9 build passed 300 s at load 24. So § 9's memory-sized parallelism
  lever does not apply. That workflow line is upstream's.
  2026-11-05, user: CI must pass consistently on our code, speed-ups
  on both sides, none flaky; GitHub builds only our code. Done on
  local/fixes-2026-09: 912eba9b56 (the gate runs the two timing steps
  only when the push changes a file their test builds, after waiting for
  load below 6), 92b387b147 (act jobs reach act's cache server; every
  restore had failed under pasta). The 300 s vp9 build limit stays
  upstream's.
  2026-11-05: eebfac1c1a adds ccache to the native workflow steps (own
  cache, /mnt/Emulators): warm runs 13 to 22% faster on three jobs, 1323
  of 1324 compiles hit. All four landed with b1aefee5f6's merge in the
  push ab629a497e..eebfac1c1a: 29 of 29 gate jobs passed in about 1 h 50
  min. On that push both timing steps ran (the push touched their
  sources); the scan step waited at load 7, then passed. Closing: the
  push gate no longer fails on load from these two floors; RETR-0069
  holds the remaining install-time flake.
  **Layman:** The checks that run before every push fail when the computer is busy, even when nothing is wrong; the speed tests should run on a schedule instead.
  Kind: chore.
  Source: claude-config-advice-2026-11-05.

- ✅ [RETR-0068] **CHORE — Stop the docs branch building a stale source copy on GitHub (failure-email flood).**
  local/audit-2026-04 carried April 2026 workflow files that build on a
  push to any branch, over an April source copy. Since 2026-11-02:
  397 runs, 142 failures (Windows MSVC/MXE/MSYS2/ARM64, DOS, PS4,
  Emscripten, iOS, macOS), none from our code: upstream's current code
  passes the same builds. Removed in 399040bf14; that push started no
  run. The docs branch is never merged into the fixes branch.
  User 2026-11-05: GitHub runs CI for our code only; libretro's CI
  checks our code when a PR merges.
  **Layman:** Every documentation update started about 24 GitHub builds of an old copy of the code, and 8 failed every time, each emailing the user; those builds no longer run.
  Kind: chore.
  Source: user-request-2026-11-05.

- ✅ [RETR-0069] **PERF — Local CI: pre-install the act jobs' apt packages in the act image.**
  After 92b387b147 the apt cache restores (1 to 10 s), but "Install
  dependencies" still takes 2 to 6.5 min per act job: unpacking Wine
  and the rest, not downloading. Under load samples-gfx-display hit its
  20 min limit and failed the push of b1aefee5f6. local-gate.md section
  9's warm-container lever: build the image from the workflows' own
  APT_PKGS lists, its tag keyed on them, so apt-install.sh finds them
  installed. Measure before and after; one lever per change.
  Shipped 2026-11-08 in 5eb10b1ffe on local/fixes-2026-09 (push
  landed, local gate 21/21 green in 31 min). tools/ci_local.py
  apt-pkgs lists every APT_PKGS package of the ubuntu-latest and
  ubuntu-24.04 jobs; local-CI.sh's act image installs them, so the
  image tag follows the list. Left out: the 32-bit MinGW compiler,
  which made win32_nvda run an x86 leg this Wine cannot run; the
  image build fails if it gets in.
  "Install dependencies", before (2026-11-05) -> after (2026-11-08):
  samples-unclaimed 6m05s -> 1.0s; linux-tsan-samples 4m17s -> 4.9s;
  samples-gfx-display 20m limit hit -> 1.8s. Image 2 GB -> 6.2 GB.
  Also e7e63746ee: a failed act setup no longer retries into a second
  podman service and a misleading "branch already exists".
  Open: each change to the list re-downloads about 1.5 GB to rebuild
  the image; old local-ci-act tags are never pruned.
  **Layman:** Each local container test spends 2 to 6 minutes installing the same packages; building them into the container once would save that on every run.
  Kind: perf.
  Source: user-request-2026-11-05.

- ✅ [RETR-0070] **local-CI.sh act image: prune superseded image tags and cache apt downloads for rebuilds.**
  Each change to the act image inputs builds a new localhost/local-ci-act
  tag and leaves the old ones. On 2026-11-11 eight old tags were removed by
  hand (user approved), plus a leftover image-build container and two
  stopped act containers that held one of them. Ideas, not yet measured: (1) after a successful build, remove
  local-ci-act tags other than the current one; (2) keep an apt download
  cache on /mnt for image rebuilds. Measure rebuild time before and after,
  one lever per change, as RETR-0069 did.
  2026-12-03 review: our own tooling, no hardware or upstream
  dependency; implementable here.
  2026-12-05: lever (1) done as 6364fb08da on local/fixes-2026-09
  (gated push queued): act_image calls act_image_prune after a
  successful build, removing every other local-ci-act tag. Its first
  run removed six superseded tags (podman images 50.11 GB -> 37.93 GB).
  Lever (2), the apt download cache, is next: time a rebuild before and
  after.
  2026-12-05: shipped. 6364fb08da pushed, gate all PASS. Lever (2)
  measured and dropped: three no-cache builds of the image, the old
  recipe 240 s, an apt download cache on /mnt 278 s empty and 353 s
  warm (load rose to 17 during the warm run, so noisy). The time is in
  unpacking, not downloading, and the cache recipe made the image
  240 MB larger, so it was not committed.
  **Layman:** Stop old copies of the local test image piling up on disk, and make rebuilding it faster.
  Kind: chore.
  Source: RETR-0069 follow-up, 2026-11-11.

- 📋 [RETR-0071] **INVESTIGATE — Gapless WMA and ATRAC checks fail against FFmpeg 9; left out of the local push gate until settled.**
  2026-11-12: upstream a2cd6efcb4 (WMA1 and WMA2 played gapless) added a
  step to Linux-libretro-common-samples.yml, "Sniff and fold FFmpeg's
  files with audio_transfer". Run here with FFmpeg 9.0.2 it fails:
  "g.wma: 0 frames from the source, 32722 frames to its 32193". On
  libretro's GitHub runner (run 43150503138, upstream 2a688d8f43) the
  same step passes ("32149 frames, the source's timing"). Not fork code.
  User decision 2026-11-12: leave the step out of local-CI.sh
  (HOST_SKIP_STEPS) and report it. Open: find whether FFmpeg 9's WMA
  encoder writes different priming or length data, and raise it with
  libretro (issue or PR). When settled, remove the HOST_SKIP_STEPS
  entry. The skip drops the whole step, so its MP3, AAC, FLAC, Vorbis,
  Opus, WAV and AC3 sniff checks are not run locally either.
  2026-11-12, user decision: a second step, "Decode audio_transfer's
  ATRAC files with FFmpeg" (upstream ba979c1110), fails the same way
  (FFmpeg 9 decodes at3_stereo.wav apart; libretro's runner agrees within
  6e-08) and is left out too. Both are in local-CI.sh HOST_SKIP_STEPS on
  local/fixes-2026-09; with both out, common-samples-formats passes.
  2026-11-15, both causes found (FFmpeg 6.1.1 from the local-ci-act image,
  the runner's version, against host 9.0.2; scratch wma-0071):
  WMA: the encoder, not the ASF muxer or rwma. Encoding the step's 0.73 s
  sine at 8000 Hz, 6.1.1 gives the last packet a duration of 208, 9.0.2
  a full 512. The muxer's play duration is the sum of packet durations,
  so 9.0.2 files state the length padded to a whole block (6144 frames
  for 5840; 32722 for 32193 at 44100), beyond the test's 2 ms limit.
  rwma reads the header correctly. FFmpeg 9 files carry no exact end,
  so this check cannot pass with them.
  ATRAC: FFmpeg's ATRAC3 decoder output changed. On at3_joint and
  at3_stereo, RetroArch matches 6.1.1 within 4.5e-08 (pass); 9.0.2
  differs from 6.1.1 by up to 0.033, in most samples. ATRAC3plus files
  pass on both. Which FFmpeg is right is not settled here.
  Neither is fork code; the HOST_SKIP_STEPS entries stay.
  Waiting-on: user (raise this with libretro? Recommendation: one
  libretro issue giving both findings and no code, since the test's
  answer (accept a padded WMA end, pin FFmpeg, or skip on FFmpeg 9) is
  the test author's choice; their runners use 6.1.1, so nothing fails
  for them yet. 2026-11-15)
  Decided 2026-11-23: the user approved one libretro issue giving
  both findings and no code. Show the user the text before posting.
  2026-11-23: filed libretro/RetroArch#20171 (both findings, no code;
  user approved the text). The HOST_SKIP_STEPS entries stay until
  libretro answers.
  **Layman:** One of libretro's new music-file checks disagrees with the newer FFmpeg on this computer, so our push check skips it for now.
  Kind: investigate.
  Source: user-decision-2026-11-12.

- ✅ [RETR-0078] **INVESTIGATE — Going back to Main Menu lands on its first entry, not the one you left from.**
  Split from RETR-0065 (noted there 2026-11-04, not yet looked at).
  Reproduce headless first with the ra-cursor harness (MENU a / b,
  then MENU show's SELECTED), and check upstream behaviour before
  treating it as a defect.
  2026-12-02: not reproduced on the installed build (4d50031a3d),
  headless with the ra-cursor harness (Ozone, null video). Back from
  Main Menu > Playlists / Information lands on the row left from (2,
  4); back two levels (Information > System Information) lands on 4;
  four forced Main Menu rebuilds (refresh.gdb, flags offset rechecked
  at 10088; rebuild type 34 = DISPLAYLIST_MAIN_MENU) kept the cursor
  at 4 and then 6. DISPLAYLIST_MAIN_MENU never sets MD_FLAG_NEED_CLEAR.
  The 2026-11-04 sighting came during a core update, before the
  cursor-on-rebuild fixes RETR-0065, RETR-0079 and RETR-0082 shipped;
  those most likely cover it. Closed as investigated, no change.
  **Layman:** When you back out to the Main Menu, the cursor starts at the top instead of on the item you came from.
  Kind: investigate.
  Source: user-report-2026-11-04.

- ✅ [RETR-0079] **FIX — Cursor still jumps to the top on Content Downloader and Contentless Cores while cores update.**
  Reported 2026-11-30 on the installed 96975ec899 build (cores updated
  07:40 that morning). RETR-0065's screen still holds: cursor-test.sh
  on the installed binary, 113 presses, 0 jumps.
  Code: DISPLAYLIST_CORE_CONTENT and _CORE_CONTENT_DIRS set
  MD_FLAG_NEED_CLEAR on every build (RETR-0065's pattern);
  DISPLAYLIST_CONTENTLESS_CORES re-applies menu_st->contentless_core_ptr
  (0 unless a core was run from the list) on every build.
  Not reproduced headless yet (ra-cursor/cursor-test2.sh <bin>
  content|contentless): 0 jumps during Update Installed Cores on both
  screens, and 0 on Content Downloader during five content downloads.
  The content-dirs list did rebuild during the update without moving
  the cursor; the contentless tab was not rebuilt at all. A run with the
  user's own retroarch.cfg merged in failed to navigate (their menu rows
  differ). Next: make the harness navigate by entry name, rerun with
  the user's config. Contentless fix caution: the cached index exists
  for the return from Quick Menu (comment in action_ok_contentless_core_run);
  keep that working.
  2026-11-30: reproduced and built (f1a3bc2c23 on local/fixes-2026-09).
  The earlier 0-jump runs were void: the 24-core update ended before
  the presses began. ra-cursor/cursor-test3.sh navigates by entry name
  (nav.py), logs downloads per press, and updates 76 cores. Installed
  96975ec899: 14 jumps on Content Downloader, 34 in a category, 13 on
  Contentless Cores. Fixed build: 0 on each. Cause: Content Downloader
  and its categories set MD_FLAG_NEED_CLEAR on every build; Contentless
  Cores re-applied its cached index on every build. Fix: RETR-0065's
  refresh test, shared as menu_displaylist_is_refresh(); the cached
  index applies only when the buffer holds other entries (the Quick
  Menu's, on the return from it). Back from a core's Quick Menu still
  lands on that core (regress.sh). Push gating.
  2026-11-30: pushed (f1a3bc2c23) with the pre-push gate skipped,
  user-authorised: 23 of 24 jobs PASS; the one FAIL is upstream's
  rmp3_gapless_test mpeg2_22k case, broken by the ffmpeg 9.1 update (see
  RETR-0081), not by this change. Installed; previous build kept as
  retroarch.2026-11-23.
  **Layman:** The download-screen fix from last week holds, but two other screens still throw the cursor back to the top during core updates.
  Kind: fix.
  Source: user-report-2026-11-30.

- ✅ [RETR-0080] **FEATURE — Show in the game list which games have RetroAchievements.**
  User choice 2026-11-30: a marker beside the game's name in the
  playlist (recommended option, chosen over the info screen only).
  Needs: an rcheevos hash per playlist entry (the same hash a game load
  computes), a lookup against RetroAchievements while logged in, and a
  saved result so each game is checked once. Spans cheevos, playlist and
  the menu drivers: run write-spec before building.
  User choices 2026-11-30: check runs in the background when a
  playlist opens (entries not yet checked); marker is a small trophy
  icon beside the name in Ozone/XMB/MaterialUI, a text symbol in RGUI.
  Research: rcheevos rc_api_init_fetch_hash_library_request fetches a
  console's hash->game_id list in one request, no credentials; local
  match only, nothing about the library is sent. Spec in progress:
  docs/private/specs/2026-11-30-playlist-achievements-marker.md.
  Spec gated 2026-11-30 (review-contract, 2 loops x 2 lanes, cap
  reached calmly): 10 verified findings, 10 fixed, none deferred.
  Spec Status: accepted. Loop log:
  docs/private/reviews/2026-11-30-playlist-achievements-marker-loop-log.md.
  The last loop's 3 fixes (allprogress omits games without sets; every
  entry hashed by rc_hash_iterate as a load does; INV-6 restated) were
  read by no lane: the build is their reader.
  Built 2026-11-30 as 8b03a43cb4 (local/fixes-2026-09) from the accepted
  spec; push running the gate. Unit tests
  hash_test/marked_set_test/cache_test (INV-1/2/9) pass under
  ASan+UBSan, each seen red with its rule removed; headless runs show
  INV-4, INV-5, INV-6 (cancelled at 32/300 when a game started), INV-8,
  and INV-1 against a real load; Xvfb screenshots show the trophy in
  Ozone and XMB and "[RA]" in RGUI and MaterialUI (MaterialUI has no
  trophy asset, so text, not the icon this bullet first named). Not run:
  INV-7 TSan. Spec corrected where the tree differed (loop-log row
  "impl").
  Shipped 2026-11-30: 8b03a43cb4 pushed with the gate skipped (user OK):
  its 6 failing jobs fail identically on cfdae8e296
  (rgui-media/audio-track-menus pad icon, qt-companion and autoconf
  QDockWidget, samples-audio discrete_multichannel, pyrowave Xvfb
  start), see the new CI bullet. Installed as RetroArch/retroarch
  (previous kept as retroarch.2026-11-30-56d45bd161).
  INV-7 TSan run 2026-12-03 (TSan build of ca2e02c994, --disable-qt):
  the INV-4 recipe reported one race, the scan task reading runloop
  flags (CORE_RUNNING) while runloop_check_state wrote FOCUSED. Fixed as
  8033e86241 on local/fixes-2026-09: the main loop sets an atomic
  (rcheevos_playlist_core_ran) on each core frame and the task reads
  that. After: 0 reports on INV-4 (with and without a cached console
  set) and on INV-6 (cancelled at 7/300 when the game started).
  Pushed 2026-12-03 with the gate all PASS (incl. linux-tsan-samples).
  Installed 2026-12-03 with RETR-0052 and RETR-0084 (previous kept as
  retroarch.2026-12-02-4079b8a0ec).
  **Layman:** A trophy marker next to each game that has achievements, so you know before you start it.
  Kind: feature.
  Source: user-request-2026-11-30.

- 📋 [RETR-0081] **INVESTIGATE — rmp3_gapless_test's MPEG-2 case fails the local gate since the ffmpeg 9.1 update.**
  Upstream's libretro-common/samples/formats/mp3/rmp3_gapless_test
  (vendored), case mpeg2_22k: "the length is known up front" and
  "33333 samples in, 33862 out" FAIL; the other two cases pass.
  Reproduced with ffmpeg 9.1 alone (installed 2026-11-25): atrim gives
  33333 samples, but ffmpeg's own decode of its libmp3lame MPEG-2
  22 kHz 32k encode gives 33862; a 44.1 kHz encode round-trips exact.
  So the encoder's tag no longer trims MPEG-2 streams; our decoder
  agrees with ffmpeg. Last green gate 2026-11-23. Next: confirm the
  Info/LAME tag bytes, then tell upstream (test owner) or adapt the
  test there; no local-only change to libretro-common. Blocks every
  gated push from ra-fixes until resolved.
  2026-11-30, tag bytes confirmed: ffmpeg 9.1 (libavcodec63 9.1, installed
  2026-11-25; libmp3lame0 4.0 since 2026-10-27, gate green after it)
  writes the wrong encoder delay into the LAME tag of the MPEG-2 stream.
  22050 Hz stereo 32k: 60 frames x 576, tag delay 47, padding 651, so
  34560-47-651 = 33862. Cross-correlating ffmpeg's decode with the
  source sine: it lags by 529 samples, so the real delay is 576 and the
  tag should say 576 (576+651 trims to exactly 33333). 44.1 kHz control:
  tag delay 576, lag 0. Fault is ffmpeg's tag; rmp3 and the test are
  right. Fixture scripts in scratch r0081/.
  2026-11-30, user OK: reported upstream as libretro/RetroArch#20208.
  Gate unblocked in cfdae8e296 (ra-fixes): local-CI.sh's new
  HOST_KNOWN_FAILS accepts exactly rmp3_gapless_test's three mpeg2_22k
  checks and nothing else; the gate names the test if it passes again.
  common-samples-formats FAIL before, PASS after. Close this item and
  drop the entry once a fixed FFmpeg or upstream test change lands.
  **Layman:** A sound-file test started failing after a system update to the ffmpeg tool, so every push is blocked until it's sorted.
  Kind: investigate.
  Source: gate-failure-2026-11-30.

- ✅ [RETR-0082] **FIX — A background menu rebuild still moves the cursor on History, Delete Backup and dropdown lists.**
  User asked (2026-11-30) that no menu have RETR-0065/0079's jump.
  Sweep on the merged tree (7d9dcdbd37): ra-cursor/refresh-walk.py
  walks every "..." submenu four levels deep from each tab, forces a
  rebuild (refresh.gdb: a breakpoint on command_version sets
  ENTRIES_NEED_REFRESH, so a VERSION command forces one) and compares
  the cursor. 93 lists: 0 jumps. A code survey named the rest; tested
  by hand (ra-cursor/refresh-cases.sh): History jumps to 0 (with or
  without a game running: history_needs_navigation_clear), Delete
  Backup jumps to 0 (unconditional NEED_NAVIGATION_CLEAR; a core backup
  finishing rebuilds it, so Update Installed Cores triggers it), a
  dropdown returns to its ticked entry. Not reached (empty in the
  harness): Music, Playlist Thumbnails Updater, disc and CPU lists.
  Fix, one place for every list: generic_menu_entry_action's refresh
  consumer, on a frame with no key (MENU_ACTION_NOOP), puts the cursor
  back when the rebuilt list has the same count and the same entry
  (path) at that row; otherwise the list's own choice stands.
  2026-11-30: built as 56d45bd161 on local/fixes-2026-09, on top of
  the weekly upstream merge 7d9dcdbd37 (f21d76e5af, 334 commits; level
  with upstream). Red/green: 7d9dcdbd37 fails Delete Backup 2->0,
  dropdown 3->1, History 2->0; 56d45bd161 passes all three and both
  controls; walk 93 lists 0 jumps; regress.sh 4/4. Push gating.
  Shipped 2026-11-30: pushed f1a3bc2c23..f91d8bb8a6 with the pre-push
  gate skipped, user-authorised: 24 of 26 jobs PASS; the gate's
  ci-local-selftest failed on the merge's unsorted Linux-samples-tasks
  paths filter, fixed in f91d8bb8a6 (job re-run PASS); the other FAIL
  is RETR-0081's rmp3_gapless_test mpeg2_22k case. Installed in
  RetroArch/retroarch (previous build kept as retroarch.2026-11-30);
  refresh-cases.sh on the installed copy: 5/5 PASS.
  2026-12-02: sent upstream with RETR-0065 and -0079 as #20229 (comments
  clarified in the PR copy; fork code otherwise the same).
  **Layman:** Some menus still threw the cursor back to the top (or to the ticked option) when something finished in the background; now every menu keeps its place.
  Kind: fix.
  Source: user-request-2026-11-30.

- ✅ [RETR-0083] **CI — Four gate jobs fail on cfdae8e296 without any change of ours.**
  Found 2026-11-30 when RETR-0080 touched menu/msg_hash files and the
  gate selected these jobs; re-run on cfdae8e296, all fail the same:
  - menu-media rgui-media and audio-track-menus: MaterialUI "Port N
    Controls' Controllers row has the pad icon" (texture_media_test.h;
    likely upstream f21d76e5af "Menu: Input icon adjustments").
  - qt-companion-persist and autoconf-tests: Qt6 qmetatype.h, sizeof
    incomplete QDockWidget in moc_ui_qt.
  - samples-audio: discrete_multichannel_test "the main thread ended
    frames beside it".
  - pyrowave-frontend-source: "xvfb-run: Xvfb failed to start" under act.
  Check each against upstream master first; fix only what is ours.
  2026-12-02, on local/fixes-2026-09 (not yet pushed):
  - Pad icon and Qt6 QDockWidget: upstream's, fixed by upstream
    a3a4053527 and 85eb739470; weekly merge 9a9c1e7be3 brings both.
  - discrete_multichannel_test: upstream's test, too fast for this CPU
    (plain build failed 9 of 10). 3f02c44e7a: core thread waits 1 ms
    per submit; 0 of 10 failed. Upstream PR candidate.
  - pyrowave Xvfb: xvfb-run kills Xvfb without waiting; the next
    `-n 99` finds the display held. 4d50031a3d: local-CI xvfb-run shim
    waits for it. All PyroWave steps then passed.
  - autoconf TSan (seen once Qt compiled): upstream race,
    ui_companion_driver_init_first vs ui_companion_driver_log_active.
    GitHub's runner has no Qt; our act image does. 4d50031a3d
    suppresses that one function; suite ALL PASS. Upstream PR
    candidate.
  All six jobs pass. Push gate 4d50031a3d: all pass but samples-tasks'
  mingw half, as wintest (192.168.0.102) was unreachable.
  Shipped 2026-12-02: pushed 4d50031a3d through the gate (all PASS;
  samples-tasks' mingw step failed once on core_signature_test's
  MoveFileExA right after wintest woke, passed on the retry with no
  change). Installed as RetroArch/retroarch; previous kept as
  retroarch.2026-11-30-8b03a43cb4. Upstream PR candidates, not yet
  offered: the discrete_multichannel_test 1 ms wait (3f02c44e7a) and
  the ui_companion_driver_log_active race.
  2026-12-02: the 1 ms wait went upstream as #20228. The companion log
  race was not sent: upstream's relaxed-atomic design accepts stale
  reads of wimp/wimp_data, and a fix covering desktop menu on needs a
  lifecycle change. The TSan suppression in local-CI.sh stays.
  **Layman:** Some automatic checks fail even without our changes, so pushes have to skip them until they are fixed.
  Kind: fix.
  Source: gate-2026-11-30.

- ✅ [RETR-0084] **LOW — bsv_movie_load_checkpoint records cur_save_size before its malloc succeeds.**
  Readability lane before upstream PR #20232 (2026-12-03), Q1 HIGH
  on code the PR does not touch. bsv_movie_load_checkpoint sets
  handle->cur_save_size = size before malloc; on failure the size stays
  with a NULL buffer. The other grow-cur_save sites set the size only
  once a buffer exists, and one of them says "as
  bsv_movie_load_checkpoint does", which is false. Fix: record the size
  from the malloc result, and mirror it in
  samples/tasks/bsv_checkpoint/bsv_checkpoint_bounds_test.c's verbatim
  copy. Same on upstream master; an upstream PR candidate.
  Shipped 2026-12-03: ca2e02c994 on local/fixes-2026-09 (gate all PASS,
  pushed). The size is recorded from the malloc result; the test copy
  follows, with a new lane that fails the copy's malloc (red before, green
  after, ASan+UBSan clean). Not installed: the player build is unchanged
  until the next refresh. Upstream PR awaits the user's pick.
  Opened upstream 2026-12-03 as RetroArch PR #20234
  (pr/replay-checkpoint-size, f109a7814c) with the user's OK; pre-PR
  readability lane: no findings on its lines, the rest filed as
  RETR-0085.
  **Layman:** A replay-file loader writes down a buffer size before it knows the buffer exists; harmless today, but a nearby comment wrongly copies it as the model.
  Kind: review-fix.
  Source: review-readability-2026-12-03.

- ✅ [RETR-0085] **MEDIUM — bsv_movie_load_checkpoint: cur_save_size means both buffer room and state length; three LOW readability items and four leads.**
  Readability lane before upstream PR for RETR-0084 (2026-12-03), on
  bsv_movie_load_checkpoint and its bounds-test copy (upstream master).
  Not on the PR's lines; all premises checked by reading.
  MEDIUM Q3: cur_save_size is compared as the buffer's room (the grow
  test) but set to the loaded state's length after decoding; the
  statestream decoder reads it as the state length before that. Split
  capacity from length, or say which meaning holds where.
  LOW Q5: CPBEHAVIOR_UPDATE skips a raw checkpoint but decodes a
  statestream one; no comment says why.
  LOW Q4: the bounds test's replay_checkpoint_behavior stand-in is in
  reverse order under a "Production values" comment.
  LOW Q4: compressed_data = NULL and encoded_data = NULL in the decode
  switch hand over nothing (exit frees neither).
  Leads for review-code (unchecked): statestream decode uses the old
  cur_save_size before the new size is recorded; a raw load leaves
  cur_save_valid as it was; the skip seek's result is ignored; a failed
  scratch allocation for decoded data logs nothing. (Lead "loader ends
  the movie itself" is fixed by our open #20232.)
  Lane return: /mnt/Emulators/.claude/Scratchpad/RetroArch/review-readability-0084/lane-1.return.md (scratch).
  2026-12-03: fixed as 2d7c66550e on local/fixes-2026-09. Three leads
  were real: statestream decoder read the old cur_save_size (size now
  recorded before decoding), raw load left cur_save_valid set, skip
  ignored its seek (now bsv_movie_skip_forward). Scratch-alloc and
  decode failures log; dead NULL assignments gone; Q5 comment added;
  bounds-test copy synced, enum in production order. 4 new assertions
  red then green. Gated push queued (cc-job ra-push-0085). Upstream PR
  waits on #20232 (same function).
  2026-12-03: 2d7c66550e pushed, gate all PASS. Upstream PR after #20232
  merges; installed player not yet refreshed.
  2026-12-05: upstream reworked the loader; its skip-forward part landed
  as ce626a9e75. The other two fixes went up as #20251. The weekly merge
  (due 2026-12-09) must keep upstream's rework plus these two.
  **Layman:** The replay loader uses one number for two different things, which makes the next change to it easy to get wrong; plus small tidy-ups.
  Kind: review-fix.
  Source: review-readability-2026-12-03.

- ✅ [RETR-0086] **act:Linux-samples-input.yml:joypad-bridge-web fails in the local gate: "make: node: Permission denied".**
  Blocks the push of 2095dffd91 (RETR-S0151), twice on 2026-12-03
  (runs local-ci.rEABLd and local-ci.q703tP under
  /mnt/Emulators/.claude/Scratchpad/RetroArch/local-ci/). Every other job
  passed. emcc builds rwebpad_checked_test.js, then "node
  ./rwebpad_checked_test.js" exits 127 with Permission denied. No local
  log of this job passing was found; it likely ran in the gate for the
  first time because the push touched libretro-common. Leads: the PATH
  set by setup-emsdk (::set-env PATH and ::add-path name different emsdk
  directories, one under /tmp), and EMSDK_NODE points at a node emsdk
  may not have unpacked. Read the job log's "Set up Emscripten" step
  first. Fix in local-CI.sh or the act image only (the workflow is
  upstream's). Then retry the push: passed jobs are reused, so only this
  job reruns.
  2026-12-04: cause found. GitHub's ubuntu-latest is now 26.04 (make
  4.4); the act image is 24.04 with make 4.3, which tries emsdk's node/
  directory (first on PATH) as the command. Fixed in local-CI.sh as
  926042f1fd: the image builds GNU make 4.4.1 (sha256 checked). Red in
  local-ci-act:7f4aefcaac7a, green in 4f58f306be49; the job passes
  alone. Gated push of 2095dffd91..c945810eb2 running (full gate: the
  script hash changed).
  2026-12-04: shipped as 926042f1fd, pushed with c945810eb2;
  joypad-bridge-web passed in the gate (run local-ci.4NMvXC).
  **Layman:** A web-controller test cannot start its JavaScript runner inside the local test container, so it blocks pushes that have nothing to do with it.
  Kind: fix.
  Source: gate-failure-2026-12-03.

- ✅ [RETR-0087] **LOW — Upstream replay loader: a test case never reaches the decoder it claims to test, and three comments are out of date.**
  Readability lane before #20251 (2026-12-05), on upstream master's lines, not the PR's. Lane return: docs/private/reviews/2026-12-05-findings/readability-pr-replay-checkpoint-state-lane-1.md.
  HIGH Q4 (confirmed by reading): bsv_replay_init_test lane_checkpoint, "A 16-byte state whose stored data really does decode to 4096": raw encoding with size 16 and encoded 4096 is refused by the size check, so the over-long zstd decode path it names is never run.
  MEDIUM Q4: the exit comment "Every buffer here is cur_save or a scratch buffer" misses bytes lent by the stream; the in-place-decompression TODO predates lent buffers.
  MEDIUM Q5: UPDATE skips a raw checkpoint but decodes a statestream one, with no comment (the fork had one; upstream's rework dropped it).
  LOW: dead stores (encoded_data/compressed_data = NULL, size = encoded_size); a repeated stream swap in the test.
  HIGH Q1 (cur_save_size set before malloc; the writer's comment says the loader records it after) is what open #20234 fixes.
  **Layman:** One replay test checks less than its comment says, and a few comments in the replay loader are out of date.
  2026-12-07: fixed on pr/replay-loader-comments (ra-pr, 6636998b7a,
  not pushed; merges clean with #20251). The zstd case now declares
  16/16 and reaches the decoder: with the decoder's bound raised to 4096
  by hand, ASan reports the overflow in it, and the old case passed.
  Comments: exit (lent bytes), TODO dropped, UPDATE skip, lent branch;
  cur_save_valid field comment; dead store dropped. ASan+UBSan with and
  without STATESTREAM, bounds test, copies identical, 0 warnings.
  review-readability (1 lane): 2 of 5 fixed (lent comment, field
  comment). Kept out: the two-chain restructure (rewrites upstream
  code), need?need:1 comment (three sites). The "in place" comment
  reword conflicts with #20251's lines: do it after #20251 merges.
  Leads: exit clears cur_save_valid on failures before cur_save is
  touched; decode failures log no RARCH_ERR. Lent load keeping
  cur_save_valid checked: correct (cur_save untouched).
  Next: open the upstream PR once the user approves.
  2026-12-07: opened upstream as #20265 (pr/replay-loader-comments,
  6636998b7a, user-approved).
  2026-12-07: #20265 merged upstream as 2e652d0cde, with the
  maintainer's follow-up 77048c5b1d (the fixture helper returns NULL on
  failure; the cur_save_valid comment covers recording). In the fork by
  the 2026-12-16 upstream merge (1f7fb5812e). The held-back
  lane_checkpoint comment reword moves to RETR-0092.
  Kind: review-fix.
  Source: review-readability-2026-12-05.

- ✅ [RETR-0088] **MEDIUM — Trophy marker (RETR-0080) review: 9 medium and 7 low findings, none high.**
  Scoped review-code, 3 lanes, on ra-fixes 6364fb08da. Lane files kept until closed: /mnt/Emulators/.claude/Scratchpad/RetroArch/reviews/review-code-2026-12-07/ (message-1.md has every row; not committed: public fork).
  MEDIUM: archive_path and hash_entry file[] NUL write past the buffer on a path over PATH_MAX_LENGTH; scan runs on image/music/video history lists and sends the token; a running scan ignores the setting, cheevos or login being switched off (INV-5); .m3u hashed with the stale CISO/RVZ reader after such a load, empty record cached (INV-1); non-UTF-8 path makes the entries cache unloadable (legacy playlists); PATH_MAX_LENGTH stack buffers in marker_scan; solid-7z memory under the 64 MiB cap (unverified).
  LOW: console id 128+ saved but rejected on load; OOM caches an incomplete record; same-named playlists share an entries file; rc_hash global reader race against rcheevos_load; running scan ignores another's bad_token/fail_time; try_lock in the callback can leave RGUI results untaken; markers drawn after the token is rejected.
  Decided 2026-12-07: INV-5 binds a running scan; media history lists are excluded (spec §4.6 to say so).
  2026-12-07: fixed in 7ec2c5edf2 (local/fixes-2026-09, pushed, gate
  PASS; spec 33fb723414 and 0c37491ff1): M1, M2, M3, M6, M7, M8 and
  L1-L7, each red first under ASan+UBSan except L6 (no contention in the
  harness) and L4 (scratch TSan program). M4 queued as RETR-0090 (needs
  a libretro-common API). M5 dismissed: rc_hash_initialize_iterator runs
  no extension handler; rc_hash_iterate reads the .m3u after the scan
  sets its own readers (hash.c), locked by hash_test.
  **Layman:** The new trophy marker has a few edge-case bugs: very long paths, scanning photo/music/video lists, and not stopping at once when switched off.
  Kind: review-fix.
  Source: review-code-2026-12-07.

- ✅ [RETR-0089] **LOW — Gate runs tools/stack_budget.py with one compiler per core.**
  Linux-libretro-common-tests.yml runs tools/stack_budget.py under local-CI's act; its ThreadPoolExecutor takes max_workers=os.cpu_count(), which the nproc shim does not reach, so every core compiles at once. Breaks coding.md § 6 "Share the machine" (cap 4). The script is upstream-owned, as are settings_migrate_group.py, mingw-audit-build.sh and thread_read_audit_configs.sh (make -j nproc / cpu_count), which we do not run. Options: cap from local-CI (cpuset on the act container) or an upstream PR honouring an env cap.
  2026-12-07: PYTHON_CPU_COUNT / -X cpu_count (claude-config's tip)
  needs Python 3.13+; the gate image (ubuntu-24.04 act image) has
  3.12.3, so it is ignored there.
  2026-12-07: fixed in 40531d40f2 (pushed): job_act bind-mounts a file
  naming 0-(JOBS-1) over /sys/devices/system/cpu/online. podman in the
  act image: os.cpu_count() 12 before, 4 after.
  act:Linux-libretro-common-tests.yml PASS with the mount; the count
  inside that run was not logged.
  **Layman:** One of upstream's check scripts uses every processor core during our test gate; it should use at most four.
  Kind: chore.
  Source: claude-config-share-the-machine-2026-12-07.

- 📋 [RETR-0090] **LOW — Trophy marker: hashing a 7z member is not memory-bounded where r7z cannot stream its coder chain.**
  From RETR-0088 M4, verified 2026-12-07: the 64 MiB cap bounds the hash input, but a solid 7z member whose chain r7z cannot stream is decoded whole first. Not fixed in the RETR-0088 batch: the fix needs a libretro-common API (folder unpacked size, or a decode cap), and libretro-common is vendored, so it goes upstream first. Ledger: /mnt/Emulators/.claude/Scratchpad/RetroArch/close-findings-2026-12-07-3TUP/close-findings-ledger.json.
  **Layman:** A very large compressed 7z game file could use a lot of memory while the trophy marker checks it.
  Kind: review-fix.
  Source: review-code-2026-12-07 (RETR-0088 M4).

### 📝 Cold-eyes 2026-07-04

Docs reviewed: 5 (new `docs/private/standards/` set — README index + coding /
file-naming / documentation / security standards, 436 lines). Loops to
clean: 4 (HIGH→HIGH→0-HIGH/2-MED→0-MED). Findings fixed: ~25 across the
loops (all verified against source). The standards **consolidate and
reference** the existing authorities (`CLAUDE.md`, `CODING-GUIDELINES`,
`CONTRIBUTING.md`, root `SECURITY.md`, `AUDIT-POLICY.md`,
`DEPENDENCY-POLICY.md`) rather than duplicating them; the upstream root
`SECURITY.md` (vuln-reporting policy) is left untouched.

Notable catches the loop fixed: a security-rule that miscited the WebDAV
`cnonce` (`2386e898d4`) as CSPRNG-sourced when the ROADMAP explicitly says it
is **not** (overstated a crypto property); TLS listed under "Closed" without
a "secure core only" qualifier; a broken `local-CI.sh (repo root)` pointer
that ignored the fixes-worktree split; a reproduce-before-fix cross-ref
aimed at docs that don't cover it (repointed to `CLAUDE.md` §Tests); the
audit-cache filename grammar tightened to match the real tree. Residual
LOW/INFO were the fork's two-branch drift (cited fixes live on
`local/fixes-2026-04`, not the audit branch) — now documented in the
security standard's §3 verification note.

---

### 📝 Cold-eyes 2026-05-18

Docs reviewed: 17 (across 8 lanes — contracts, fork-ops, audit-infra, 4 spec docs, platform READMEs). Loops to clean: 1 (single-pass; substantial rewrites surfaced as banners + deferred items rather than re-looped — user RAM pressure at 19% avail). Findings verified: ~100. Findings fixed in-place this session: 31. Findings deferred to ROADMAP follow-ups (below): 27 — substantive spec rewrites and design-decision items.

Fixes already landed this session (not roadmap items, listed for the audit trail):

- ✅ `CLAUDE.md`: replaced bogus `frontend/frontend.c:main_entry` cite with `frontend/frontend.h:39 (decl) → retroarch.c:6117 (def)`; renamed `Makefile.common:2750` flag from `test_input` to `HAVE_TEST_DRIVERS`; corrected version-lockstep list (snapcraft.yaml doesn't exist; metainfo.xml `<release>` block added); appended a new `## Fork workflow (private)` section documenting the `local/audit-2026-04` / `local/fixes-2026-04` two-branch model and pointing at `docs/private/ROADMAP.md` / `AUDIT-POLICY.md` / `audit/aggregate.py` / `.cppcheck-suppress.txt`.

- ✅ `CONTRIBUTING.md:101`: `AUTHORS` → `AUTHORS.h` (the actual filename).

- ✅ `README.md`: dropped dead `travis-ci.org` badge, dropped dead `posts.google.com` link, dropped dead `bountysource.com` link, fixed `$XDG\_CONFIG\_HOME` → `` `$XDG_CONFIG_HOME` `` markdown escape.

- ✅ `docs/private/audit/README.md`: added `--suppressions-list=.cppcheck-suppress.txt` to the cppcheck quick-ref; corrected `/indie-review --quick` 3rd lane name from "cloud sync" to "network commands / IPC" (per `indie-review-partition.md:262` — lanes 1+3+5, not 1+3+6); corrected "Adding a new tool" step 2 (parser registers in `PARSERS` dict; `--from-<tool>` arg is derived); replaced stale "Through Bundle 49: 187 fixes" snapshot with a "see top of ROADMAP" pointer to stop the 21-bundle-drift recurrence.

- ✅ `docs/private/audit/indie-review-partition.md`: refreshed big-file LoC table (17 rows × LoC drift +9 to +43 lines, against current source); fixed `cores/libretro-common/libretro.h` → `libretro-common/include/libretro.h` (the actual path; Lane 1 dispatch would hard-fail before); fixed Lane 6 `cheevos/{cheevos_client,rcheevos}.c` brace expansion (`rcheevos.c` doesn't exist — listed `cheevos.c,cheevos_client.c,cheevos_menu.c,cheevos_rvz.c` explicitly, noted vendored rcheevos under `deps/`); refreshed Lane 3 `*_driver_find_driver` line cites with re-grep instructions.

- ✅ `docs/private/audit/suppressions.md`: S12 self-contradiction (gfx_thumbnail FP entry said ".cppcheck-suppress.txt not yet introduced"; S12 has landed — clarified that `.cppcheck-suppress.txt` is for project-wide per-rule, inline-suppress stays for per-line FPs); enriched the `task_content.c:609` rationale to match ROADMAP's S11 narrative.

- ✅ `docs/private/ROADMAP.md`: added `❌ won't-fix / verified-FP / resolved-stale` to the legend (7 in-body uses were undefined); deleted the orphaned `💸 cheap-to-spec` tag paragraph (spec-cluster cluster closed Bundle 35); pointed the Test Audit duplicate-legend at the top-of-file legend.

- ✅ `docs/private/specs/2026-04-27-audit-spec-needed-cluster.md`: added cold-eyes status banner (5 corrections: active-voice reads, `retro_static_assert` shim does not exist (use `_Static_assert`), `menu_driver.h:255` → `:260`, S4 recommendation contradicts shipped option (2), follow-on spec `<date>` placeholders).

- ✅ `docs/private/specs/2026-04-27-menu-driver-swap-design.md`: added cold-eyes status banner (8 corrections: gating-site line numbers stale ~26 lines, API names `menu_settings_list_{new,free}` do not exist (real: `menu_setting_{new,free}`), D2 is moot (function already exists at `menu_driver.c:2283`), gating count is 25 not "20+", D1 precedent appeal unverified, glui-vs-materialui aliasing, failure-fallback ordering, missing edge cases).

- ✅ `docs/private/specs/2026-04-27-tls-verification-opt-in-design.md`: title renamed "Opt-In" → "Default-On with Documented Opt-Out" (was at odds with Goal 1's "mandatory by default"); added cold-eyes status banner (8 corrections: `RARCH_*` in vendored file creates merge debt, BearSSL backend silently uncovered, vendored mbedtls path is `deps/mbedtls/mbedtls/ssl.h` not `libretro-common/include/`, `network/net_compat.h` doesn't exist at root, incomplete failure-mode enumeration, static `ssl_authmode` thread-safety, missing numeric SLOs + automated test wiring, plus low/info nits).

- ✅ `docs/private/specs/2026-04-27-cloud-sync-streaming-upload-design.md`: added cold-eyes status banner (9 corrections: Phase 1 shipped Bundle 32 `c3ebdb11e4` at dispatch layer (per-backend in spec is SUPERSEDED), s3.c line cites drifted ~130 lines, mbedtls SHA-256 API is unsuffixed legacy not `_ret`, multipart carries full file (Phase 4 is definite refactor not "audit"), missing `## Failure modes` section, missing numeric SLOs, TLS-spec dependency unmentioned, third D3 option (`UNSIGNED-PAYLOAD` + `Content-MD5`), cross-spec settings-UI placement disagreement).

- ✅ `README-exynos.md`: added historical-reference banner (driver wired but targets EOL hardware); dropped invalid `README-ODROID` cross-reference; noted upstream libdrm has Exynos API today; fixed backslash-underscore escape artefacts.

- ✅ `README-mali_fbdev_r4p0.md`: added historical-reference banner with genre note (`mali_fbdev` is a *context* driver feeding gl/glcore, not a top-level video driver; users should set `video_driver = gl`, not `mali_fbdev`); flagged the r4p0 blob source and ARM developer URLs as dead.

- ✅ `README-OMAP.md`: added historical-reference banner (omapfb-era sysfs; omapdrm is the modern path); fixed escape artefacts.

Follow-up items (the items the cold-eyes pass surfaced that need decisions, not edits):

- ✅ [RETR-S0116] **MEDIUM — SPEC — TLS spec needs BearSSL backend coverage or scope-narrowing.**
  `qb/config.libs.sh:485-498` shows `HAVE_BUILTINBEARSSL` as a peer of `HAVE_BUILTINMBEDTLS`; the spec at `docs/private/specs/2026-04-27-tls-verification-opt-in-design.md` is mbedtls-only. A user on a BearSSL build gets zero behavioural change. Either extend the spec with a parallel `## BearSSL backend` section keyed to `br_x509_minimal_set_*` knobs, or narrow the spec title/goals to "mbedtls-backed builds" and roadmap a sibling BearSSL spec.
  Kind: implement.

- ✅ [RETR-S0117] **MEDIUM — SPEC — TLS spec's RARCH_*-from-vendored-file shape needs a vendoring-clean replacement.**
  `libretro-common/net/net_socket_ssl_mbed.c` has zero `RARCH_*` references today and no `#include "verbosity.h"`; the spec proposes adding both, which creates exactly the merge debt §4 says it's avoiding. Replace with a weak-hook pattern (RA-side override) or have `ssl_socket_connect` return a distinct error code and let the RA caller log.
  Kind: implement.

- ✅ [RETR-S0118] **MEDIUM — SPEC — TLS spec failure-mode enumeration is incomplete.**
  Add a `## Failure modes` section covering revocation-unavailable (CRL/OCSP), time-skew (consoles without RTC), captive-portal redirect, enterprise MITM proxy refusing on REQUIRED. Each row should name the expected log line + user-visible behaviour per mode.
  Kind: implement.

- ✅ [RETR-S0119] **LOW — SPEC — TLS spec static `ssl_authmode` thread-safety race.**
  Settings-change writes vs. connect-time reads from the task-queue thread. Either `_Atomic unsigned` (C11, under HAVE_THREADS) or snapshot-at-entry with "mid-session toggle takes effect next connection" documented.
  Kind: implement.

- ✅ [RETR-S0120] **LOW — SPEC — TLS spec performance budget + automated test wiring.**
  Numeric handshake SLO (e.g. 2 s p99 desktop / 5 s p99 console-class) + a libcheck test under `libretro-common/test/net/` exercising `ssl_socket_set_verify_mode` against stub mbedtls; commit to exact log-line regex contracts so the conformance tests can match them.
  Kind: implement.

- ✅ [RETR-S0121] **MEDIUM — SPEC — Cloud-sync spec needs Phase 1-shipped rewrite.**
  _(Bundle 73.)_ Bundle 32 (`c3ebdb11e4`) landed the cap at the `network/cloud_sync_driver.c:129-164` dispatch layer (better than the per-backend layout in the spec). Rewrite Phase 1 / Data-model sections to "shipped" + "Phases 2-4 only" framing; re-anchor all `s3.c` line cites to function names (`s3_update`, `s3_sha256_hash`) — they drift ~130 lines per audit cycle; correct the mbedtls SHA-256 API to the unsuffixed legacy names (`mbedtls_sha256_starts/_update/_finish` — no `_ret` in the vendored copy at `deps/mbedtls/mbedtls/sha256.h:83,92,101`); extend the existing `s3.c:386 s3_sha256_hash` helper to offer an incremental variant rather than introducing a parallel helper.
  Kind: implement.

- ✅ [RETR-S0122] **MEDIUM — SPEC — Cloud-sync spec multipart sizing bump.**
  _(Bundle 73.)_ `mp_st->file_data` (s3.c near `:2014`) carries the entire file buffer for the duration of every part. Phase 4 was estimated at 0.5 day as "audit + maybe fix"; promote to a definite refactor with known shape (mp state needs `RFILE *` + offset, seek per part). Bump to ~1 day.
  Kind: implement.

- ✅ [RETR-S0123] **LOW — SPEC — Cloud-sync spec missing `## Failure modes`.**
  _(Bundle 73.)_ Network drop mid-upload; 5xx retry budget + backoff bound; OAuth-token expiry mid-upload (v1.1); HTTP 507 quota exhaustion; conflict resolution when remote is ahead of local. Numeric SLO: max heap inflation per concurrent upload (256 KB desktop / 128 KB console-class).
  Kind: implement.

- ✅ [RETR-S0124] **LOW — SPEC — Cloud-sync ↔ TLS spec cross-reference.**
  _(Bundle 73.)_ Cloud-sync upload streams credentials over a TLS pipe — a `## Cross-spec dependency` note in the cloud-sync spec should state "TLS verification (sibling spec) MUST be `required` or `optional` before this work hardens privacy claims; streaming changes data-at-risk shape (incremental vs one-shot) but not the auth surface."
  Kind: implement.

- ✅ [RETR-S0125] **LOW — SPEC — Cloud-sync UI placement reconciliation with TLS spec.**
  _(Bundle 73.)_ This spec puts the upload cap under *Settings → Cloud Sync → Advanced*; sibling TLS spec uses *Settings → Network → Advanced*. Existing menu UI in `menu/menu_setting.c` uses a flat *Network* page with section dividers — neither spec verified. Pick one convention and align both specs before implementation.
  Kind: implement.

- ✅ [RETR-S0126] **MEDIUM — SPEC — Menu-driver-swap spec needs API rename + gating-site refresh + D2 deletion.**
  _(Bundle 74.)_ Body cites `menu_settings_list_{new,free}` which do not exist; real names are `menu_setting_{new,free}` (decl `menu/menu_setting.h:102,104`; def `menu/menu_setting.c:25955,25743`). Decision D2 ("lift `menu_settings_list_free` from shutdown") is moot — `menu_setting_free` is already callable and already invoked from `menu_entries_settings_deinit` at `menu/menu_driver.c:2283`. Drop Phase 1 (the 0.5-day "lift"), reduce total to ~1.5 days. Refresh the §"Current behaviour" gating-site table from a current grep (all 13 line numbers drifted ~26 lines).
  Kind: implement.

- ✅ [RETR-S0127] **MEDIUM — SPEC — Menu-driver-swap D1 precedent appeal needs verification.**
  _(Bundle 74.)_ Spec claims `RUNLOOP_FLAG_*_DRIVER_RECONFIGURE` exists for audio/video driver swaps; `grep -rn RECONFIGURE runloop.h runloop.c retroarch.c` returns zero hits. The actually-existing precedent is synchronous `video_driver_reinit` (`gfx/video_driver.c:4827`) called from `command.c`. Re-evaluate D1(A) vs (B) against the real pattern, not the imagined deferred-flag pattern.
  Kind: implement.

- ✅ [RETR-S0128] **LOW — SPEC — Menu-driver-swap failure-fallback ordering.**
  _(Bundle 74.)_ Architecture box deinit-frees-old before init-new; if init-new fails the "fall back to old" requires re-running `menu_driver_init(old)` which can itself fail (unbounded recursion). Tighten to build-new-first / tear-down-old-only-on-success, or commit to a recursive-fallback termination (e.g. final fallback to `rgui`).
  Kind: implement.

- ✅ [RETR-S0129] **LOW — SPEC — Menu-driver-swap missing edge cases.**
  _(Bundle 74.)_ Swap during context-menu popup; swap with content loaded vs unloaded; swap during a task progress overlay. Lane brief explicitly flagged these as dim-10 gaps; none covered today.
  Kind: implement.

- ✅ [RETR-S0130] **LOW — SPEC — Menu-driver-swap `glui` vs `materialui` aliasing.**
  _(Bundle 74.)_ Spec uses `glui` exclusively. Add one sentence at first mention noting `glui` is the legacy ident string for the `materialui` driver (set at `menu/drivers/materialui.c:12232` — the ROADMAP S11-followup invariant comment is the canonical reference).
  Kind: implement.

- ✅ [RETR-S0131] **LOW — SPEC — Audit-spec-needed cluster: per-S Chosen/Bundle/Commit footers.**
  _(Bundle 75 — done as a top-level `## Closure summary` table.)_ Cluster is closed but the body voice reads "open recommendation." Add a `Chosen: (option), Bundle NN, commit <hash>` footer per S-section so a future maintainer can tell which option shipped without cross-walking ROADMAP. (Alternative: a top-level closure table mirroring the implementation-order table.)
  Kind: implement.

- ✅ [RETR-S0132] **LOW — SPEC — Audit-spec-needed cluster: dispose `<date>` placeholders.**
  _(Bundle 75.)_ §"Follow-on spec docs (proposed)" cites three `<date>-*.md` paths; all three exist as `2026-04-27-*.md` today. Replace `<date>` → `2026-04-27`, drop the "(proposed)" framing.
  Kind: implement.

- ✅ [RETR-S0133] **MEDIUM — DOC — Master `README.md` has no references to the three platform sub-READMEs.**
  `grep -n "exynos\|omap\|mali" README.md` returns zero. Either add a "Platform-specific build notes" section linking to `README-exynos.md` / `README-mali_fbdev_r4p0.md` / `README-OMAP.md` (with the "historical reference" caveat the banners now carry), or explicitly state in `README.md` that legacy platform docs sit at repo root and are discoverable by filename. Five-line edit. Defer to a session deciding whether to split the README's "Platforms" list into "Actively built" vs "Historically ported" sub-lists at the same time.
  Kind: implement.

- ✅ [RETR-S0134] **LOW — DOC — Master `README.md` "Platforms" list mixes maintained + abandonware targets.**
  `Blackberry`, `Windows NT 3.5`, `Windows 95-Millennium`, `ReactOS`, `RetroFW`, `SerenityOS` etc. sit next to Android/iOS/macOS/Linux/Windows-current with no distinguisher. A reader can't tell which platforms have working CI. Split into "Actively built" + "Historically ported" subsections, or drop the long tail. Pair with the platform-sub-README discoverability fix above.
  Kind: implement.

- ✅ [RETR-S0135] **LOW — DOC — Master `README.md` line 128 "OSX requires latest Xcode" is vague.**
  No numeric Xcode version pin. Either pin (best — current minimum is Xcode 12-ish to match `-mmacosx-version-min`) or move the build-step prose entirely to the Documentation Center link two lines down.
  Kind: implement.

- ✅ [RETR-S0136] **LOW — DOC — `CONTRIBUTING.md` coding-style § terser than CLAUDE.md.**
  `CLAUDE.md` "Coding rules (non-obvious)" enumerates C89 / no-VLA / Allman / `-Wsign-compare` / `MISSING_DECLS=1` / sort-struct-by-alignment / 128KB-stack rules; `CONTRIBUTING.md:91-95` mentions only "C89 + ISO C++ + `-Wall`." A contributor reading only `CONTRIBUTING.md` misses the stricter sub-rules. Either cross-link `CONTRIBUTING.md` → `CLAUDE.md`-non-obvious section or fold the sub-rules into `CONTRIBUTING.md`. (Note that `CLAUDE.md` is fork-only so upstream `CONTRIBUTING.md` is the natural canonical home for the sub-rules; cross-link is the lighter touch.)
  Kind: implement.

- ✅ [RETR-S0137] **LOW — DOC — `README-exynos.md` body still contains dead `tobiasjakobi/*` URLs.**
  Two GitHub fork URLs (`linux-odroid` and `libdrm`) are 404 as of 2026; the new banner now signals "historical reference," but a body-cleanup pass would replace those URLs with archive.org pointers or just-link-text. Same shape for `README-mali_fbdev_r4p0.md` (`forum.odroid.com` thread, `builder.mdrjr.net/tools/r4p0-mp400-fbdev.tar`, `malideveloper.arm.com`).
  Kind: implement.

- ✅ [RETR-S0138] **LOW — DOC — `README-mali_fbdev_r4p0.md` is plain text with `.md` extension.**
  Setext H1 at top but no further markdown structure — no fenced code blocks, no link syntax. Convert to real markdown (or rename to `.txt`). Lower priority than the dead-URL cleanup above.
  Kind: implement.

- ✅ [RETR-S0139] **LOW — DOC — `README-OMAP.md` content boundary is unclear.**
  File ends mid-section at line 39 with only `video_monitor_index` + `video_vsync` documented — `gfx/drivers/omap_gfx.c` likely reads more settings than that. Cross-check the source and document the full set or add an explicit "only these are honored" boundary statement.
  Kind: implement.

- ✅ [RETR-S0140] **LOW — DOC — Audit/README.md "Adding a new big-file boundary" should also note the `indie-review-partition.md` LoC-drift expectation.**
  Big-file LoCs cited in `indie-review-partition.md` drifted +9 to +43 lines since the last refresh; the doc already says "verify against current banner comments before each run" but the practical mechanism is `wc -l`. Add one line to the README walk-through naming the `wc -l` step.
  Kind: implement.

- ✅ [RETR-S0141] **LOW — DOC — ROADMAP.md bundle-table monotonicity.**
  Bundle 70 appears mid-table (rows are not chronologically ordered: 55→54, 60→59, 64→63→62, 69→68→67→66→**70**→65). A reader scanning for "newest bundle" hits Bundle 70 at row position 13 instead of last. Resort ascending by bundle number when the next bundle lands, or add a chronological column.
  Kind: implement.

- 📋 [RETR-S0142] **LOW — DOC — ROADMAP.md table cell widths (lines 65, 75-90) too wide.**
  Cells run 2.7-6.4 KB of inline prose; editing risks pipe-corruption. Restructure long-term to `Bundle | Commit | Theme (1-line)` with multi-paragraph narrative in per-bundle `### Bundle N — theme` subsections. Larger edit; deferred. Pair with the "Cumulative line is one 11k-character sentence" finding — split the cumulative into bullet form when the table restructure happens.
  **Layman:** The bundle table packs whole paragraphs into single cells, making it hard to read and easy to break when edited.
  Kind: doc.

### 📝 Contract-gate 2026-09-21 (review-contract, global-skill rename fallout)

Triggered by retiring six dead global skill names across the fork's docs
(`84d5339a93`). Rule 14 armed the gate on the three standards whose edits
changed what a conformer would do. Review history for this directory lives
in the commit bodies, not in the documents — see each loop's commit.

- ✅ [RETR-S0143] **`docs/private/standards/README.md` — gate ran to cap (3 loops, 3 cold lanes each).**
  13 verified findings, 13 fixed, 1 dismissed. Commits
  `797bb1a175` (loop 1), `6dcff40686` (loop 2), `27f509a1fb` (loop 3 +
  cap report). Largest class: the precedence rule contradicted itself in
  three different ways across the loops, and the file kept restating rule
  14 and `review-contract` mechanics — every restatement drifted. Loop 3
  deleted that surface rather than repairing it a fourth time.
  Kind: implement.

- ✅ [RETR-S0144] **Fork override of global rule 14a declared**
  (`5a551008ed`). Specs
  stay at `docs/private/specs/YYYY-MM-DD-<slug>.md`: `docs/private/` exists
  so fork docs never collide with upstream on a re-vendor, and this fork's
  ROADMAP is id-less so there is no `<ID>` to name a spec with. Scoped to
  spec locations and filenames only. Recorded in the repo-root `CLAUDE.md`
  § Fork document locations, per the mechanism global § The foundation
  grants a per-project `CLAUDE.md`.
  Kind: implement.

- ✅ [RETR-S0145] **`docs/private/standards/documentation-standard.md` — gate in progress.**
  Loop 1 complete and committed (`329f4b3cc0`): 4 verified, 4
  fixed — a feedback path that did not exist, a test-contract exemption
  keyed to a `tests/features/` directory this fork has never had, a record
  obligation that fired on only one of rule 14's two branches, and section
  6 presupposing line-number citations. **Loop 2 also complete and
  committed** (`77c6b39867`): all three lanes returned late, after the
  handoff above was written — 4 verified, 4 fixed, including a section 2
  that misdescribed this ROADMAP's own status legend (omitting `🔄` and
  `❌`, which have live uses and exist to keep a suppressed false positive
  distinguishable from a regression). **Loop 3 is owed** — the cap is 3 for
  a standard, so it is the last one. Two of loop 2's four findings landed
  on text loop 1 wrote, both of them new absolutes asserted beyond what a
  finding established.
  Resolved 2026-09-25: a fresh run, armed by `4ba330bc59` + `38fb249c0a`
  (roadmap store migration), replaced the owed loop 3. Three loops, 9
  verified findings, all fixed, capped and shipped at `f046ef3e03`. The
  log is `docs/private/reviews/documentation-standard-loop-log.md`.
  **Layman:** The fork's documentation rulebook is part-way through an independent review and needs its final round.
  Kind: doc.

- ✅ [RETR-S0146] **`docs/private/standards/file-naming-standard.md` — gate not yet run.**
  Armed by `84d5339a93`, which replaced `/bump` with `cut-release`
  in section 3. Packet pre-check found its claims sound: the three
  version-bearing files exist, `.claude/bump.json` is genuinely absent as
  the file states, and `pkg/snap/snapcraft.yaml` is genuinely absent as the
  file states.
  Resolved 2026-09-25: first gate on the file-naming standard. Three
  loops, 11 verified findings: 10 fixed, 1 filed as RETR-0002. Capped
  and shipped. The log is
  `docs/private/reviews/file-naming-standard-loop-log.md`.
  **Layman:** The fork's file-naming rulebook changed and still needs its independent review.
  Kind: doc.

- ✅ [RETR-S0147] **Repo-root `CLAUDE.md` — gate not yet run.**
  Armed by `5a551008ed`:
  declaring the 14a override changed where a conformer writes a spec, and
  rule 14's scope covers a project `CLAUDE.md`.
  Resolved 2026-09-25: first gate on the repo-root `CLAUDE.md`. Three
  loops, 14 verified findings, all fixed, capped and shipped at
  `d3ff645a92`. The log is `docs/private/reviews/claude-md-loop-log.md`.
  It also closed `write-spec`'s location-override gap at its source
  (`~/.claude` `d24fce9`).
  **Layman:** The repo's instruction file for Claude changed where specs go and still needs its independent review.
  Kind: doc.

- ✅ [RETR-S0148] **MEDIUM — DOC — line-number citations across the fork's docs.**
  `/mnt/Games/CLAUDE.md` binds inside this repo (nothing here contradicts
  it) and forbids counts, line numbers and sizes in documents — name the
  section, heading, filename or symbol instead.
  `documentation-standard.md` §6 now states this, but the existing
  citations were not swept: a few sit in the repo-root `CLAUDE.md` and many
  more in this ROADMAP. The ROADMAP's are a dated append-only record and
  were true when written, so they are not simply wrong and a blanket
  rewrite would damage the record. Needs its own decision: sweep the live
  documents only, or adopt a carve-out for dated records. One stale
  instance was already found and fixed this session
  (`Makefile.common:2750`, actually 2751).
  Decision (user, 2026-09-25): sweep the live documents only. Dated
  records keep their line numbers: closed roadmap entries, commit
  bodies, loop logs. The carve-out is recorded as an override in the
  repo-root `CLAUDE.md` § Citation form (`aeb43c313d`). Still owed: the
  sweep of the live docs, meaning the standards, the policies and the
  repo-root `CLAUDE.md`.
  Resolved 2026-09-25 (`c07532ed27`): the repo-root `CLAUDE.md` and
  `DEPENDENCY-POLICY.md` now cite names, not line numbers. The CLAUDE.md
  gate also removed sizes and corrected three stale claims. The
  standards held no live line cites. Left as written by design:
  `docs/private/audit/suppressions.md`, which mirrors the line-keyed
  cppcheck suppression list, and `indie-review-partition.md`, which is a
  size table. Dated records keep theirs, per the repo-root `CLAUDE.md` §
  Citation form.
  **Layman:** The docs cite line numbers that go stale as code changes; we need to decide which docs to clean up.
  Kind: doc-fix.

- ✅ [RETR-0002] **DOC — file-naming §6 "no new global state" does not say what counts.**
  `docs/private/standards/file-naming-standard.md` §6 says "No new global
  state without a subsystem `*_state_get_ptr()` accessor". It does not say
  whether a file-scope `static` counts, or whether adding a field to an
  existing `*_st` struct satisfies the rule. Two conformers could differ.
  Pre-existing text outside the change that armed the gate, so it was filed
  rather than fixed in the run (review-contract's blast-radius exit).
  Resolved (2026-10-01): §6 now defines global state as any non-`const`
  object with static storage duration (extern, file-scope static,
  function-local static). A new field on the subsystem's state struct
  reached through `*_state_get_ptr()` satisfies the rule; driver-private
  state follows sibling drivers. `fb8c078b43`, `d0905ebf8a`.
  review-contract converged on loop 1 (loop-log row 4).
  **Layman:** The naming rulebook bans new "global state" without saying whether an ordinary file-level variable counts.
  Kind: doc-fix.
  Source: review-contract 2026-09-25 file-naming-standard loop 2 (lane B).

## RetroDB player mode (2026-09-25)

The user's new direction for the fork: RetroDB launches this fork's RetroArch in
a player mode that goes straight into the game, with the in-game Quick Menu for
settings, cheats and saves, and no desktop GUI. RetroDB owns choosing and
downloading the best core, from a ranked list per system. The fork is synced to
current upstream first, so the player is built on current code.

- ✅ [RETR-0003] **SYNC — rebase the fork's fixes onto current upstream on a new branch.**
  The fork split from upstream at `6ff3332ea2` (2026-04-25). Upstream has since
  added 5,351 commits; `local/fixes-2026-04` carries 94 fork-only commits. A
  dry-run `git merge-tree` of the two shows 62 conflicting files. Plan (user's
  choice): create `local/fixes-2026-09` from `upstream/master`, re-apply the 94
  commits one at a time, and drop any upstream already made. Keep
  `local/fixes-2026-04` and `local/audit-2026-04` untouched as backups.
  Done when all five `local-CI.sh` jobs pass on the new branch.
  Resolved 2026-09-25. `local/fixes-2026-09` is today's upstream plus 82 fork commits, pushed through the five-job local gate (all PASS). The 94 fixes-branch commits and 6 audit-only commits were replayed one at a time. Per-commit outcomes are in `docs/private/audit/upstream-sync-2026-09-decisions.md`: PARTIAL 29, PORTED 20, UPSTREAM-KEPT 9, UPSTREAM-FIXED 8, STYLE-DROPPED 5, REVERTED 1. The CRITICAL TLS fix (RETR-S0030) was ported onto upstream's settings_def system.

  Three cold reviewers found six merge defects: C11 asserts, a thumbnail race, a const free, a griffin weak-symbol clash, a bsvmovie invariant and an unused variable. All six were fixed in `150ab86211`.

  The local gate's c89 job now disables SDL3, matching retroarch.yml. The i686 failures were upstream's own (2141cd1676 failed on GitHub too), fixed upstream by 57da4697cc; the branch was rebased onto it. Fork `master` is merged up to upstream (its two FUNDING.yml commits net to nothing). `local/fixes-2026-04` and `local/audit-2026-04` are untouched backups.

  Follow-ups: RETR-0005 to RETR-0009.
  **Layman:** Bring in five months of official RetroArch updates without losing any of the fork's own fixes.
  Kind: chore.
  Source: user-request-2026-09-25.

- 🚫 [RETR-0004] **PLAYER — RetroDB launches the fork's RetroArch in a player mode.**
  User's choices (2026-09-25): no new app, and no slim build for now. The
  fork provides a player profile: its own config directory, fullscreen, launch
  straight into the content, the in-game Quick Menu for settings, cheats and
  save states, and saves kept apart from the user's normal RetroArch setup.
  RetroDB owns core choice from a ranked list per system (a per-system and
  per-game override, auto-download when missing) and the launch call. The
  launch contract is agreed with the RetroDB session (retrodb-10) before
  building. It binds code in both projects, so it needs a spec. Starts after
  the SYNC item.
  Contract agreed in outline with retrodb-10 (2026-09-25), and the user answered its questions:
  - Platforms: all three, Linux, Windows and macOS. Only Linux is testable here.
  - BIOS: the player uses the user's existing RetroArch system dir.
  - Specs: two. The shared launch contract lives in RetroDB `docs/specs/launcher.md` (Pass 59.64). A separate RetroDB-only spec covers core ranking and download.
  Player-side clauses:
  - argv `--config <player-cfg> -L <abs core> <abs content>`
  - quiet stderr, with one plain fatal line
  - exit 0 = OK
  - closing content quits the process
  - SIGTERM flushes SRAM within 5 s. The Windows equivalent is still to be designed.
  - RetroDB owns the cores dir. The player owns config, saves, states, options, remaps and the RA login.
  2026-09-26: retrodb-10 is drafting two specs.
  - (a) RetroDB `docs/specs/launcher.md` (Pass 59.64) is the shared launch contract, covering all three platforms. Windows and macOS clauses are marked unverified. Shutdown is SIGTERM on POSIX; on Windows it is a graceful quit over RetroArch's network command interface, falling back to TerminateProcess.
  - (b) A RetroDB-only spec for core ranking, per-game override and the downloader.
  - RetroDB will send the path to (a) before gating it. This fork's job then is to check every player-side clause against `local/fixes-2026-09` behaviour: `--config`, `-L`, quit_on_close_content, SIGTERM SRAM flush, quiet stderr, exit codes, and the network-command quit.
  - Player work starts only after (a) converges.
  Distribution research (2026-09-26), to hand the RetroDB session: bundling
  is fine under GPLv3 as an aggregate (the command-line launch keeps the
  programs separate). Conditions: ship the GPL text; link the exact fork tag
  from the download page and About box, and keep that tag forever; mark the
  build modified and dated. "RetroArch" is a registered trademark (US/EU), so
  ship under our own name, "based on RetroArch", without the logo. The FBNeo
  licence forbids asking for donations on any project using it, so drop FBNeo
  from RetroDB's core list or keep donations separate from the cores. Snes9x,
  Genesis Plus GX, PicoDrive and old MAME are non-commercial only: no ads, no
  paid features. Downloading cores at runtime is not shown to shift
  responsibility. Not legal advice.
  User decisions 2026-09-26: the bundled player ships under its own name,
  "based on RetroArch", no RetroArch logo; exact name still open. RetroDB
  never offers the FBNeo core; the Patreon link stays. Snes9x and Genesis
  Plus GX stay as RetroDB defaults (no donation clause), with no ads or paid
  features. Agreed with retrodb-e7: RetroDB does the packaging, About box,
  download page and donation wording; this fork supplies the bundle kit
  (GPL text, modified-build notice, source tag link) once a release tag
  exists. The PASS-59-64 launcher spec follows RetroDB's backend fixes.
  2026-09-26 (later): the user confirmed the normal fork build for now.
  RetroDB's session relays that a slim build is the eventual goal, so the
  normal build is step 1 and the slim build is later, unscoped work. Every
  RetroDB release is free (Patreon is a tip jar), so Snes9x and Genesis
  Plus GX stay as defaults; RetroDB's donation wording was checked and
  approved. New user requirement via RetroDB: RetroDB applies the best
  settings per system and game, and the user can override them. Mechanism
  checked in local/fixes-2026-09: --appendconfig with a '|' list, plus
  core_options_path with game_specific_options and global_core_options
  both false (runloop_init_core_options_path). Sent to retrodb-e7 for the
  PASS-59-64 spec.
  Write-back check (2026-09-26), sent to retrodb-e7: config_save_on_exit
  bakes appended values into the base cfg, because --appendconfig
  (RARCH_PATH_CONFIG_APPEND) never sets RUNLOOP_FLAG_OVERRIDES_ACTIVE.
  With auto_overrides_enable on, RetroArch's own override files layer over
  RetroDB's settings. The player's base cfg sets both false, plus
  game_specific_options and global_core_options false. Menu edits to core
  options persist to RetroDB's core_options_path; other menu edits go to
  config/<core>/ override files. Open for the slim build: hide or
  redirect those saves.
  Launch answers sent to retrodb-e7 (2026-09-26), from local/fixes-2026-09
  source: quit_on_close_content = 2 (CLI), which covers -L launches.
  Override files live in D/<library_name>/ as <game>.cfg,
  <content dir>.cfg and <core>.cfg; D is rgui_config_directory, else the
  --config file's folder. RetroDB absorbs and then deletes them; a missing
  file means nothing to absorb. SIGTERM on Linux: send it once only, since
  a second one exits without saving. macOS has no handler (RETR-0010), so
  it uses network QUIT. network_cmd is loopback-only on the fork; enable
  it only in the player's cfg. Unverified: whether QUIT honours
  confirm_quit (set it false). Player base cfg sets config_save_on_exit,
  auto_overrides_enable, game_specific_options and global_core_options
  false. Next: when retrodb-e7 sends docs/specs/PASS-59-64-launcher.md,
  check its player-side clauses against these findings.
  2026-09-26: retrodb-e7 sent the draft for the player-side check,
  /mnt/Games/Scripts/Linux/RetroDB/docs/specs/PASS-59-64-launcher.md at
  RetroDB commit d986fd9. Asked: §4.4 base cfg keys, argv shape, and
  whether a missing file in the --appendconfig '|' list errors or is
  skipped; §4.5 override paths and the core, folder, game merge order;
  §4.6 SIGTERM once, UDP QUIT, and whether network_cmd_port is honoured
  from --appendconfig; §3 decision 11 and §8 (slim build deferred); §15
  unverified items. Reply to retrodb-e7 with findings by § number.
  PASS-59-64 player-side check sent to retrodb-9b (2026-09-26), from
  local/fixes-2026-09 source. A missing file in the --appendconfig list
  is skipped, not fatal (config_append_file returns false; the loop in
  config_load_file continues). Appended keys merge into the same conf
  before the settings loops read it, so network_cmd_port and every
  other key are honoured from --appendconfig; §8's stated reason is
  wrong, the decision stands. RTC is written on quit with SRAM
  (path_init_savefile_rtc, event_save_files). Network QUIT is the quit
  hotkey, so confirm_quit must be false. Q2 answer: scan every
  subdirectory of the profile's config dir instead of predicting
  library_name. Unverified: QUIT while the menu is open or paused; the
  macOS Xcode project's HAVE_NETWORK_CMD.
  retrodb-9b folded the findings in (RetroDB a9a93ac); the spec goes to
  review-contract next. Follow-ups answered from source: Q5, the macOS
  Xcode build defines HAVE_NETWORK_CMD (pkg/apple/BaseConfig.xcconfig).
  Q4, QUIT is acted on with the menu open and while paused, except in the
  few frames of input flushing after the menu opens or closes, when it is
  dropped silently. Advised: resend QUIT once if the player is still
  alive about a second later. Runtime-unverified.
  2026-10-20, from retrodb-f2: RetroDB launches the fork today through
  /mnt/Emulators/Multi-System/RetroArch/retroarch-fork.sh with
  -L "{retroarch_core}" "{rom}" and no --config; the wrapper sets HOME to
  the AppImage's .home, so the AppImage's retroarch.cfg is used. Still
  unverified in RetroDB's runs: the SIGTERM SRAM flush and
  quit_on_close_content=2. No release tag needed yet for the bundle kit.
  Nothing is owed from the fork until then.
  2026-10-20: retrodb-f2 reported a SIGSEGV in
  x11_display_server_get_screen_orientation when XOpenDisplay fails. The
  wrapper's binary, /mnt/Games/Scripts/Linux/RetroArch/retroarch (an
  untracked build in this checkout), dated from 2026-05-18 (6570277331),
  before the NULL-Display guard (294a51d1f4, upstream #19294). Red: old
  binary exit 139. Green: local/fixes-2026-09 5405079571 exits 1 with
  "Cannot open video driver". That build replaced it; the old one is kept
  as retroarch.2026-05-18-6570277331.OLD.
  2026-10-22, from RetroDB (retrodb-ac, PASS-59-155): RetroDB plans
  per-game cheats through cheat_database_path, a .cht copy under
  <dir>/<core library_name>/<rom base>.cht, and
  apply_cheats_after_load. The slim player build must keep
  HAVE_CHEATS. Unverified: the layout inside the buildbot cheats.zip.
  2026-10-23, user decision relayed by RetroDB (retrodb-9d, its message 838
  and reply): RetroDB's player is official stable RetroArch 1.22.2,
  pinned, moving to each next stable; no fork release for RetroDB. So
  this item's premise, that RetroDB launches the fork, no longer holds;
  RetroDB sets the player profile through --config/--appendconfig. Kept
  open until the user says whether to drop it. Follow-up: RETR-0056.
  2026-10-23, user decision: dropped. RetroDB plays official stable
  RetroArch and sets its player profile through its own config files;
  RETR-0056 carries the one follow-up.
  **Layman:** RetroDB starts a game straight away, fullscreen, with RetroArch's in-game menu for settings and cheats and no desktop menus.
  Kind: feature.
  Source: user-request-2026-09-25.

- 🚫 [RETR-0005] **INVESTIGATE — core-updater worker may touch http_task after it is freed.**
  The fork fix de0c6000c8 NULLed `http_task` in the completion callback to
  close a use-after-free window. Upstream has since redesigned the
  core-updater threading (70b606ea85, 2f9703049c). Callbacks now run on the
  main thread and publish results with atomic release stores, and only the
  worker writes status. Re-applying the fork fix there would race the worker,
  so the sync kept upstream's code. The worker still calls
  `task_get_flags(http_task)` before it checks `http_task_complete`, so the
  window may remain. Confirm against the new ownership model, then fix with an
  atomic pointer or a reorder. A candidate to report upstream.
  Progress (2026-09-26): confirmed. The core updater polled its child
  tasks (HTTP, backup, decompress) by stored pointer from the worker,
  while the main thread frees a finished child after its callback; the
  backup poll had no completion flag at all. Fixed in 1bfadd67e2 on
  local/fixes-2026-09, committed but NOT yet pushed: task_core_updater_poll
  reads flags and progress inside a task_queue_find finder, and a child
  no longer listed counts as finished. Verified: the object builds clean,
  normally and with C89_BUILD=1; no runtime reproduction (race too
  narrow). Remaining: push from ra-fixes (runs the gate), then close. A
  candidate for the RETR-S0115 upstreaming batch.
  2026-09-28: the unpushed fork fix 1bfadd67e2 is dropped at the user's
  choice, because upstream fixed the same race with a test (74f6867163,
  b1365e86cd, f5503fb604; issue #19633 closed 2026-09-26). The commit is
  kept locally as tag dropped/RETR-0005-1bfadd67e2 in ra-fixes. Take
  upstream's fix at the next sync, then close this item.
  Dropped (2026-10-01): upstream fixed the same bug (issue #19633), so
  the fork's own fix was never pushed. It is kept in ra-fixes as tag
  dropped/RETR-0005-1bfadd67e2. Upstream's fix reaches the fork at the
  next upstream sync.
  2026-10-01: upstream's fix (74f6867163) is now in the fork through
  the merge 3df84da461.
  **Layman:** A download helper might use a finished download's data after it has been cleaned up; check whether upstream's new design still allows it.
  Kind: investigate.
  Source: upstream-sync 2026-09-25 (RETR-0003), fork commit de0c6000c8.

- ✅ [RETR-0006] **SECURITY — run-ahead's temporary core copy still uses a predictable name.**
  The fork's 92d8e97cd5 gave run-ahead's temp DLL a CSPRNG name and created
  it with O_EXCL/O_NOFOLLOW. Upstream has replaced the read-then-write copy
  with an async VFS copy task (`filestream_copy_begin`,
  `RETRO_VFS_COPY_OVERWRITE`). Its fallback name still comes from a
  time-seeded LCG, and the primary path overwrites a predictable
  `<tmp>/<core_name>`. The fix belongs in libretro-common's VFS copy, which is
  vendored, so it goes upstream (libretro-common or RetroArch) rather than into
  a local patch. The sync kept upstream's code. A candidate for the RETR-S0115
  upstreaming batch.
  Resolved (2026-10-01): fixed in runahead.c, not libretro-common, as
  30b7dc942f on local/fixes-2026-09 (gate passed, pushed). The temp dir
  is used only if it is a real directory owned by this user, tightened
  to 0700 when others can reach it; otherwise run-ahead falls back to
  one instance. Proven red then green in samples/runahead, against real
  directories, and live with gambatte. Upstream PR branch
  pr/runahead-private-tmpdir is built and tested (draft in
  docs/private/upstream-prs/); the user approved opening it, and opening
  waits on the user running it, since the session may not publish.
  **Layman:** A feature that copies the emulator core to a temporary file picks a guessable name, which another program on the machine could exploit.
  Kind: security.
  Source: upstream-sync 2026-09-25 (RETR-0003), fork commit 92d8e97cd5.

- ✅ [RETR-0007] **UPSTREAM — libretro-common linked_list_remove_*_matching crashes on a NULL callback.**
  The fork's 00e6d85 guarded `linked_list_remove_first_matching` and
  `linked_list_remove_all_matching` against a NULL `matches` callback. The
  upstream sync kept upstream's vendored libretro-common unchanged, and
  upstream still dereferences the NULL callback. It goes to libretro-common
  upstream, with the fork's regression test (also dropped in the sync:
  `3a6278b` END_TEST macros and `31e000b` tmpnam in the tests are the same
  class). A candidate for the RETR-S0115 upstreaming batch.
  Resolved 2026-10-11: the guard is back in the fork as 5405079571 on
  local/fixes-2026-09 (local-CI 5/5 PASS), with three regression tests,
  remove_{first,last,all}_matching_function_null, and the header
  comments. Sent upstream as RetroArch PR #19806
  (pr/linked-list-null-matches, a61a24625b, on master f5fba98599). The new tests are an
  ASan SEGV on master (89 of 92 pass) and pass with the fix (92 of 92).
  **Layman:** A shared helper library crashes if it is asked to remove list items without being told how to match them; the fix belongs in the original project.
  Kind: fix.
  Source: upstream-sync 2026-09-25 (RETR-0003), fork commit 00e6d85.

- ✅ [RETR-0008] **TLS — re-apply the verification mode after a config reload or override.**
  `ssl_socket_set_verify_mode` has two callers: startup in `retroarch.c` and
  the menu write handler in `menu/menu_setting.c`. A per-core or per-game
  override, or a config reload that changes `tls_verify_mode`, updates the
  setting without pushing it to the SSL backend. The backend keeps the
  previous mode, which may be looser than the new one. Fix: push the mode
  after `config_load_override` and `config_load`. Part of the TLS fix
  (RETR-S0030), fork branch `local/fixes-2026-09`.
  Resolved (2026-09-26): 9552e7e2f0 on local/fixes-2026-09.
  config_load_file now pushes tls_verify_mode to the SSL backend at its
  end; startup, override load, override unload and the post-save reload
  all go through it. The startup call in retroarch.c stays for the
  no-config-file (defaults) start. Built by the local gate (normal, C89,
  i686); not exercised at runtime, which would need a core, content, an
  override file and a live HTTPS connect.
  **Layman:** If a game-specific settings file changes the secure-connection setting, the change is not applied until RetroArch restarts.
  Kind: security.
  Source: sync review 2026-09-25 (network lane).

- ✅ [RETR-0009] **UPSTREAM — filestream_write_file_atomic can lose both copies when the rename fails.**
  In libretro-common `streams/file_stream.c`, when the first rename of the
  temp file fails, the helper deletes the destination and retries. If the
  retry also fails, it deletes the temp file too, so neither the old nor the
  new contents remain. The fork now relies on the helper for disk-index
  saves. The helper is vendored, so the fix goes upstream: keep the temp
  file, or restore the destination, when the retry fails. A candidate for
  the RETR-S0115 upstreaming batch.
  Resolved (2026-09-26): fork 02e196e1e7, upstream PR #19629
  (1c344c0def on pr/crash-safe-saving). The destination is deleted before
  the retry only when the temp file exists, and a failed retry keeps the
  temp file whenever the destination is gone, so one complete copy always
  survives. Checked against filestream_write_file_atomic on
  local/fixes-2026-09. The upstream merge is tracked on RETR-S0115.
  2026-10-09: #19629, which carries this fix, merged upstream.
  2026-10-21: review-code (lane 8, lead P2) found the 02e196e1e7 shape
  still lost the good file: a failed rename deleted the destination and
  retried a rename that already replaces, so a sharing violation left
  the data only in a .tmp nothing loads. Fixed on local/fixes-2026-09 in
  948fbe8f20 by taking upstream's c24fd90825 shape: delete and retry
  only under a frontend VFS rename; otherwise drop the temporary and
  keep the old file. save_state_io_test covers it (rename wrapped to
  fail with EBUSY; red before, green after). Upstream already has this
  fix, so nothing is owed upstream.
  **Layman:** A shared save helper meant to prevent half-written files can, in a rare failure, delete both the old file and the new one.
  Kind: fix.
  Source: sync review 2026-09-25 (core lane).

- 📋 [RETR-0010] **PLAYER — macOS build ignores SIGTERM's graceful path, so a closed game loses unsaved SRAM.**
  platform_darwin.m leaves install_signal_handler and the sighandler
  state hooks NULL, so SIGTERM takes the default action and ends the
  process without the shutdown that saves SRAM. The Linux frontend
  (frontend_unix_install_signal_handlers in platform_unix.c) turns the
  first SIGTERM into a normal quit. Unverified at runtime. RetroDB's
  launch spec uses the network QUIT command on macOS meanwhile. Fix: give
  the Darwin frontend the same one-shot handler, and test on macOS.
  Checked 2026-10-10 against upstream master 2cc7f3a037: still live.
  The quit flag the Unix handler sets is read only by each video
  driver's window check (x11_common.c, wayland_common.c, drm_ctx.c and
  others), so a fix spans platform_darwin.m and every Mac video context
  (Cocoa GL, Metal, Vulkan). None of that compiles here, and nothing
  here can run it. Blocked until a Mac is available.
  **Layman:** On a Mac, when RetroDB closes a game the normal way, in-game saves may not be written first.
  Kind: fix.
  Source: in-session-2026-09-26 retrodb-e7 launch-spec question.

- ✅ [RETR-0011] **GATE — local-CI.sh runs five Linux jobs and names neither run nor skip for most of the fork's Linux workflows.**
  Found 2026-09-26. After the 2026-09-25 upstream sync, local-CI.sh on
  local/fixes-2026-09 runs c89, samples-tasks, common-samples, linux-i686
  and headless-i686, and --list names the platform-only workflows as
  skipped. Most of the Linux workflows are in neither list, among them
  Linux-libretro-common-tests (the libcheck suite), Linux-asan-ubsan,
  Linux-tsan-harness, Linux-vulkan-validation, Linux-driver-vtables and
  the Linux-samples-* set. GitHub Actions is disabled on the fork, so
  none of them runs anywhere, and every "local gate green" since the sync
  covered the named jobs only.
  To see the gap: compare `ls .github/workflows` with the workflow file
  names local-CI.sh mentions.
  This is local-gate.md § 3's drifted mirror and a § 4 breach (uncovered
  jobs not named). The workflows are upstream's, so § 3's inversion is
  not available; its fallback is act, which is installed and lists these
  jobs with -P ubuntu-latest=<image>.
  Fix: run the Linux workflows through act from local-CI.sh, or at least
  add every workflow to --list's skipped set so the gap is named, and
  re-derive the list after each upstream sync.
  Resolved (2026-09-26): bdc7811fd4 on local/fixes-2026-09. Every
  workflow now sits in one of three lists: run natively on every push,
  run on request through act (--all, or act:<file>), or GitHub-only.
  --list names any workflow in none of them and exits 1, and every run
  warns about it, so a workflow added by an upstream sync is named
  rather than silently uncovered. On request rather than per push was
  the user's choice (2026-09-26): the sanitizer and Vulkan builds are
  too slow and RAM-hungry for every push. Failures found by the first
  full act run are filed as their own items.
  **Layman:** The pre-push check only runs a few of the fork's own Linux test jobs, so most of them never run anywhere, and nothing says so.
  Kind: test.
  Source: in-session-2026-09-26 (local-gate.md conformer pass for claude-fd).
  Lanes: build, ci.

- ✅ [RETR-0013] **GATE — local-CI.sh's act runner can report PASS having run nothing, and misses .yaml workflows.**
  Cold read of bdc7811fd4 (RETR-0011) by claude-2a, 2026-09-26. Fix in
  local-CI.sh on local/fixes-2026-09, only when no local-CI.sh run is in
  progress (bash reads a script as it runs, so an edit corrupts a live run).
  - D1: act exits 0 when every job is skipped or if-gated off, and job_act
    reports that as PASS. Fail, naming it, when act's log shows no
    "Job succeeded" line.
  - D2: unclassified_workflows globs *.yml only; a .yaml workflow is in no
    list and never reported. Glob both.
  - D3: the EXIT trap stops the podman service but leaves the act-src clone
    and the socket in a kept log directory. Remove both in the trap.
  - D4: an ACT_WORKFLOWS entry upstream deleted reports FAIL. Report SKIP
    naming the stale entry (check with git cat-file at ARCHIVE_REF).
  - D5: without nullglob an empty workflows directory lists a literal
    *.yml as unclassified. Skip a non-existent glob result.
  - D6: "$fn" $arg and the printf/echo of unclassified names are unquoted.
    Quote the call as "$fn" ${arg:+"$arg"}.
  - D7 (no fix planned): under --worktree the clone checks out a dangling
    stash commit reached through alternates. git gc keeps unreachable
    objects for two weeks by default, so a run cannot lose it.
  Resolved (2026-10-01): 795a631e77 on local/fixes-2026-09 fixes D1-D6.
  An act run with no "Job succeeded" line fails; .yaml workflows are
  classified; the EXIT trap removes the clone and socket; a stale
  ACT_WORKFLOWS entry reports SKIP; an empty workflows directory lists
  nothing; the call and name output are quoted. Each was checked in a
  scratch repo; the pre-push gate passed all five jobs. D7 needs no fix.
  **Layman:** The new option that runs the extra test jobs could say "passed" when it actually ran nothing, and it overlooks one spelling of workflow file names.
  Kind: review-fix.
  Source: peer-review claude-2a 2026-09-26 (bdc7811fd4).
  Lanes: build, ci.

- ✅ [RETR-0017] **UNIX — a second quit signal during shutdown can hang RetroArch instead of forcing it to quit.**
  `frontend_unix_sighandler` (frontend/drivers/platform_unix.c) calls
  exit(1) on the second signal. exit() frees memory, so a signal that
  lands inside free() deadlocks on the allocator's lock. Found when two
  menu profiles under perf hung at shutdown; core dumps showed
  frontend_unix_sighandler -> exit -> _int_free over core_info_free.
  Fix: _exit(1). Repro (null video, second SIGINT on "Unloading core..."):
  8 hangs in 20 before, 0 in 20 after. Same code in upstream master; no
  upstream issue or PR found 2026-10-01. Fix c2a527778c.
  Shipped (2026-10-01): c2a527778c pushed to local/fixes-2026-09; all
  five local gate jobs passed. Listed as an upstream-PR candidate in
  docs/private/upstream-prs/README.md.
  **Layman:** Pressing Ctrl+C twice, or a launcher stopping RetroArch twice, could freeze it while closing instead of making it quit at once.
  Kind: fix.
  Source: in-session-2026-10-01 (RETR-0016 perf runs).
  Lanes: frontend.

- ✅ [RETR-0018] **SYNC — merge upstream master (6bf58823c6) into local/fixes-2026-09.**
  The fork was 94 commits ahead and 403 behind upstream. User choice
  2026-10-01: merge rather than replay, so nothing published is
  rewritten. Merge commit 3df84da461 on local/fixes-2026-09; its body
  lists how each of the 23 clashing files was settled.
  - Upstream's own versions kept where it re-implemented a fork fix:
    netplay salt (280094a), core RAM bounds (fa49a43dc2), mbedtls verify
    mode (atomic), WebDAV digest parser, vulkan font measure.
  - Kept from the fork: the stricter cloud-sync body check (length must
    equal Content-Length), ported to upstream's header block
    (dba5458fb5); the fresh per-login WebDAV cnonce (upstream still sends
    a fixed "1a2b3c4f"); the HAVE_S3 build switch.
  - Network commands now use upstream's network_cmd_bind_address with
    the fork default "127.0.0.1" (user decision 2026-09-26, reconfirmed).
  Verified: configure + make -j4, exit 0. Headless run: the command
  socket binds 127.0.0.1. Pushed through the five-job local gate (all
  PASS). The secret scan flagged 7 test fixtures in upstream's own
  commits; ants.gate.publishedRemotes=upstream now skips commits already
  public upstream (the hook's documented key).
  Not done: fork master was not merged up; nothing depends on it.
  **Layman:** Bring in the official project's latest week of changes without losing the fork's own fixes.
  Kind: chore.
  Source: user-request-2026-10-01.

- 📋 [RETR-0019] **INVESTIGATE — which smaller fork fixes are worth sending upstream.**
  A survey on 2026-10-01 compared every fork-only commit with upstream
  master 6bf58823c6 and found these still present upstream. Each needs
  its reach confirmed before a PR:
  - Wii and Xbox controller query bounded by MAX_USERS (16) where the
    arrays are DEFAULT_MAX_PADS long (0e42361291, xdk half of
    da97007b66). Console only; nothing here can run it.
  - GET_LANGUAGE returns true without writing on builds without
    HAVE_LANGEXTRA, and eight environment callbacks crash on a NULL
    data pointer (704c6f60ed, runloop.c).
  - Out-of-memory crash and leak paths (66b353f259, a8dfea395a, uint32s
    half of 6a28eab352).
  - Run-ahead buffers sized once while a core's savestate can grow
    (a9a75afb23); adds a per-frame retro_serialize_size call.
  - Float loop counter in ST_FLOAT dropdowns (64d851f30f): hangs on a
    zero step.
  - S3 SigV4 path escaping, query sorting and credential length
    (4504dbdeb1, credential[512] from 0ee5762767).
  - Vulkan overlay free reads images[i] before its NULL check
    (2a9bfe9462).
  - The retropad-bind ends of b351c83c4d (menu_setting.c bind_order
    reads at i-1 / i+1).
  - Analyzer-requested NULL checks with no reported crash (7e37085a4b,
    79a41cbd23, 31d62a9002, 74d33ccfa5, 42becd5278, b0b83caa43,
    468b6d4ec2, 64865cf5a7, 105401e6cd, f980eb31db).
  The same survey found fork commits upstream has made moot (165c000dc6
  BPS, d375562255's gfx_animation part); those can go at a sync.
  Progress (2026-10-02): reach checked against upstream/master
  861bd6a089. Real and reachable in upstream:
  - S3 path encoder leaves & = ? unencoded (s3.c), built on Apple
    (pkg/apple/BaseConfig.xcconfig HAVE_S3); a key with & likely fails
    SigV4 (not tested against a server).
  - Turbo Bind right-press reads input_config_bind_order[24]
    (setting_action_right_retropad_bind; range max is
    RARCH_ANALOG_BIND_LIST_END-1). Left side not reachable from the menu;
    a hand-edited input_turbo_bind of 24+ still over-reads on Left (not
    fixed in the fork either).
  - GET_LANGUAGE writes nothing without HAVE_LANGEXTRA (DOS, PPC Mac).
  - NULL deref on OOM: menu_driver.c driver_data writes before the
    check; task_screenshot.c task_init unchecked; bsvmovie.c save buffer
    malloc unchecked; uint32s_index.c calloc/realloc unchecked.
  Not worth sending (unreachable or spec-defensive): vulkan_overlay_free,
  float dropdown loops (no zero step reaches a dropdown; drift below
  half_step), gx/xdk query_pad (no caller), S3 query sort (all queries
  already canonical), S3 credential size, run-ahead size re-query
  (libretro.h forbids growth; adds a per-frame call), env-callback NULL
  guards other than SET_VARIABLES. task_overlay leak already fixed
  upstream; Qt UIntRadioButtons already fixed upstream.
  Fork regression found: 704c6f60ed returns false from SET_VARIABLES on
  NULL data; libretro.h says it returns true even if data is NULL, and
  upstream already handles NULL safely. Remove the guard.
  Progress (2026-10-02): the four real bugs are opened upstream
  as #19679-#19682; the fork SET_VARIABLES regression is fixed on
  local/fixes-2026-09 as bed516aaf6. GET_LANGUAGE reach is wider than
  first noted: Makefile.ctr, .psp1, .ps2, .ngc, .psl1ght and .emscripten
  never set HAVE_LANGEXTRA. New finding, not sent: in
  bsv_movie_load_checkpoint on the zero-copy path compressed_data is
  handle->cur_save, so a truncated read frees cur_save at exit: and
  leaves it dangling (use-after-free / double free on a damaged replay
  file). Present upstream and in the fork.
  Progress (2026-10-02): replay checkpoint bug fixed on
  local/fixes-2026-09 as aab917b1d2 (local-CI.sh 5/5 PASS). Three
  defects in bsv_movie_load_checkpoint, all from a damaged replay: the
  zero-copy truncated read double-freed cur_save; a stored or decoded
  length above the state size overran cur_save; a skipped checkpoint set
  cur_save_size above the buffer. New "checkpoint" lane in
  samples/tasks/bsv_replay_init failed each way under ASan before the
  fix and passes after; each fix hunk reverted alone fails it. Not
  covered by a test: the RAW memcpy overrun reached through zlib/zstd.
  Same code upstream; not yet sent.
  Progress (2026-10-02): the replay checkpoint fix is opened
  upstream as #19683 (pr/replay-checkpoint-bounds, e99abce20f), user
  approved. A cold read of it found no defect. It raised older issues
  near it, not yet checked: with NONE compression and STATESTREAM
  encoding, bsv_movie_read_deduped_state reads encoded_size bytes from a
  buffer of compressed_encoded_size (over-read on a damaged file);
  superblock_seq is calloc'd with the first length and written up to
  later ones; the legacy REPLAY_TOKEN_CHECKPOINT_FRAME branch frees
  cur_save and leaves cur_save_size stale; last_save_size is not tied to
  last_save's real size, and the write path swaps it into cur_save_size.
  Progress (2026-10-02): the four older replay weak spots checked
  against the code; all real, plus a fifth. Fixed on
  local/fixes-2026-09 as 5faedc02c4 (local-CI.sh 5/5 PASS):
  NONE+STATESTREAM over-read; superblock_seq overflow (now tracked
  by superblock_seq_len); a sequence or superblock naming an index
  the file never defined (NULL read); load set last_save_size from
  cur_save; legacy CHECKPOINT_FRAME read into a failed allocation.
  samples/tasks/bsv_replay_init gains a STATESTREAM=1 build in `make
  sweep` and a "statestream" lane; each fix reverted alone fails it.
  Not fixed, unverified: after a load while recording,
  superblock_seq describes cur_save but the writer compares against
  last_save, so dedup could reuse wrong blocks (corrupt output, not
  a memory error); uint32s_index_get's garbage-collected log loop
  starts at additions[RBUF_LEN] (one past the end). Same code
  upstream; not yet sent.
  Progress (2026-10-02): a cold read of 5faedc02c4 found a sixth: a
  checkpoint header cut short left size unread (or half-read) and the
  exit block used it. Fixed on local/fixes-2026-09 as 2d368a11a3
  (valgrind red before, clean after; local-CI.sh 5/5 PASS). All six
  opened upstream as #19685 (pr/replay-checkpoint-dedup, 5d702ed87d),
  stacked on #19683, user approved.
  Progress (2026-10-02): the analyzer NULL-check tail (7e37085a4b,
  79a41cbd23, 31d62a9002, 74d33ccfa5, 42becd5278, b0b83caa43,
  468b6d4ec2, 64865cf5a7, 105401e6cd, f980eb31db) checked against
  upstream/master bfb6bb0a58: nothing to send. Every hunk is defensive
  (the state cannot occur: menu_list_new allocates menu_stack[0] and
  selection_buf[0] or frees the list; oss_init returns before error:;
  the thumbnail task checks task->state on entry), a suppression, or
  already fixed upstream (vulkan font width, wayland drop). Five commit
  messages overstate their case. OOM-only: if rarch_menu_init fails
  after driver init, driver_data stays set with a NULL list.
  Fixed instead: uint32s_index_get's garbage-collected log loop read
  additions[RBUF_LEN] (heap over-read when the log is full) and printed
  a uint64_t with %ld; ecd66eb3c7 with an index_gc lane, ASan red
  before, green after.
  New finding, not fixed, not reproduced (needs the Ozone GUI, and
  RetroArch runs headless only): ozone_selection_changed indexes
  selection_buf->list[selection_ptr] unchecked. ozone_tab_set_selection
  restores a saved per-tab selection, so a playlist that shrank (the
  #18797 refresh-from-sidebar case) can index past the list. Upstream's
  #18797 fixes (8cbd0f1eac, b2610c8264) guarded two other reads. Same
  unchecked read in xmb_set_thumbnail_content's imageviewer branch, the
  twin of b2610c8264's ozone fix.
  Progress (2026-10-02): the ozone/xmb selection finding is fixed on
  local/fixes-2026-09 as 73c7a9c0e3 (local-CI.sh 5/5 PASS; build only,
  not reproduced) and opened upstream as #19691
  (pr/menu-selection-bounds, df07c52ced), user approved. Open from this
  item: the replay index fix ecd66eb3c7 is not yet offered upstream; the
  unverified dedup-after-load question stands.
  Progress (2026-10-02): the replay index fix is ready to offer
  upstream, not pushed or opened (awaiting the user's pick). Branch
  pr/replay-index-gc (28d8ecbc23) in ra-pr, stacked on #19685 because
  the test needs its STATESTREAM=1 build. On that branch the index_gc
  lane is ASan red with upstream's code and make sweep is green with the
  fix. Draft: docs/private/upstream-prs/pr-replay-index-gc.md.
  Recommendation: open it as a separate PR stacked on #19685.
  Progress (2026-10-02): the dedup-after-load question is closed, not
  a bug, by reading the code (no test). The writer compares against
  last_save only when cur_save_valid is true at entry, and the only
  assignments of true are in the writer (bsv_movie_write_deduped_state's
  end, and bsv_movie_write_checkpoint's swap). Loading a state while
  recording goes through bsv_movie_scan_from_start, which sets it false;
  the decoder never sets it true. So the first checkpoint after a load
  hashes every block and rebuilds superblock_seq. Same on upstream/master.
  Side effect, perf only: the decoder's skip for an unchanged superblock
  also needs cur_save_valid, so it never fires during playback.
  Progress (2026-10-02): audit since 3df84da461 (check-code --tree,
  review-code two lanes, review-tests, verify-delivery). Fixed on
  local/fixes-2026-09: 30ef35574d, replay file parsing (commit interval
  1, header sizes, missing indexes, timeline input count, savestate
  replay length, event capacity, pop leak, checkpoint-before result,
  backwards seeks, failed decode ends playback) with ten new harness
  lanes, valgrind in the sweep, STATESTREAM in CI and the sweep in
  local-CI; 33eef2765b, menu_entry_get bound for every caller plus
  Ozone's restored tab selection. Each replay lane red first, sweep
  4/4 green. Queued: RETR-0022 to RETR-0025. All of these exist
  upstream too; offering them is the user's pick.
  Progress (2026-10-15): every fork-only source commit on
  local/fixes-2026-09 not named in docs/private/upstream-prs/README.md
  was checked against upstream master b2538f1249. Nearly all are already
  upstream, tooling, or not defects. Still live upstream and worth
  sending, checked by reading upstream: (1) gx_joypad_query_pad tests
  pad < MAX_USERS (16) but pad_type has DEFAULT_MAX_PADS (4 on GEKKO)
  entries, so pads 4-15 read past it (fork 0e42361291); (2) 1 << 31 on
  int: the netplay input-share resolve loops (bit < 32) and the turbo
  sign-bit flag in input_driver.c, turbo_pressed being int32_t (fork
  7d4c1a008d); (3) small unchecked allocations: core_option_manager
  value_hash in parse_variable and parse_option, runahead
  input_state_list after mylist_create (fork 1d8ea8b7d8, 0b68c2dc6f).
  Low value, not recommended: ps3py manipulate shift, task_overlay OOM
  leak, v4l2 sample core calloc, retroarch.cfg chmod 0600 (a policy
  change). Sending any is the user's pick.
  Progress (2026-10-15, user-approved): all three opened upstream on
  master b2538f1249. #19836 gx query_pad bound (pr/gx-query-pad-bound,
  c3d63acc5d): UBSan index 4 out of bounds before, clean after, x86 with
  libogc v3.1.0 headers. #19837 unsigned shifts
  (pr/shift-bit31-unsigned, 88830c6693): turbo_pressed now uint32_t;
  three -Wshift-overflow=2 warnings before, none after; netplay by
  reading. #19838 allocation checks (pr/core-option-runahead-oom,
  4300e8d302): not reproduced. Each passed a full make -j4. Nothing else
  from the 2026-10-15 survey is worth sending.
  **Layman:** Some of the fork's smaller fixes might help the official project too; check which are worth sending.
  Kind: investigate.
  Source: user-request-2026-10-01.

- ✅ [RETR-0020] **INVESTIGATE — upstream's AppStream metainfo stops at release 1.9.11.**
  Upstream's com.libretro.RetroArch.metainfo.xml lists releases only up
  to 1.9.11 (2021). Fork commit cfb745a736 backfilled later entries.
  Before offering it upstream, check each backfilled version and date
  against upstream's tags (git tag --list 'v1.*' with dates).
  Progress (2026-10-02): checked the five backfilled entries. Every date
  matches its upstream tag and GitHub release; each item appears in
  upstream CHANGES.md. One error fixed in 13602e0689: 1.20.0 claimed
  Vulkan adaptive vsync, which was reverted (#15004) before v1.20.0 and
  shipped in 1.21.0. Note for an upstream PR: CHANGES.md files the 1.22.0
  feature list under a "1.22.1" heading, but the code is in the v1.22.0
  tag, so the metainfo keeps it under 1.22.0. appstreamcli validate
  passes. Upstream PR not opened; the user decides.
  Resolved (2026-10-02): offered upstream as libretro/RetroArch#19689
  (branch pr/metainfo-releases, 8d88874b47), with the user's go-ahead.
  **Layman:** The official project's software-store listing still shows its 2021 release; the fork has a fuller list that could be offered.
  Kind: investigate.
  Source: user-request-2026-10-01.

- ✅ [RETR-0022] **REPLAY — statestream decoder leaks and unchecked reads left from the 2026-10-02 review.**
  Not fixed in 30ef35574d (each needs its own read of the rmsgpack API):
  - bsv_movie_reset_playback leaks buf on a short read of a v0/v1 state.
  - bsv_movie_read_deduped_state leaks the rmsgpack item on each wrong
    type or length, leaves item uninitialised before the first read, and
    never checks rmsgpack_dom_read_with's return; whether a failed read
    leaves freed pointers in item is unverified.
  - The write path (write_deduped_state, write_checkpoint's encode
    buffer) never checks its allocations.
  Progress 2026-10-05, checked against upstream master 5b04bb6729.
  Already fixed upstream: rmsgpack_dom_read_with now sets the item to
  RDT_NULL and frees it on failure, so the uninitialised-item and
  freed-pointer worries are gone; b12ae7c1ee checks the write path's
  buffers. The zstd/zlib encode callocs are unchecked but not a bug: a
  zstd lane with every allocation failing in turn passed before any fix.
  Still real, now fixed with tests on branch pr/replay-decoder-leaks
  (bccfa40615, cut from upstream master, pushed to the fork): the v0/v1
  short-state leak in bsv_movie_reset_playback, and the item leaked on
  each wrong-type refusal in bsv_movie_read_deduped_state. New lanes
  v1_short_state (bsv_replay_init) and wrong_type (bsv_statestream) leak
  under ASan before the fix and pass after; all other lanes pass.
  Left: open the upstream PR (needs the user's yes), and cherry-pick onto
  local/fixes-2026-09 (not yet tried; the fork's bsvmovie.c may differ).
  Resolved 2026-10-05: upstream PR #19713 (pr/replay-decoder-leaks,
  bccfa40615). Fork efecb54cc8 on local/fixes-2026-09: source change
  applied unchanged; the fork has no samples/tasks/bsv_statestream, so
  the wrong_type lane rides only in the PR. In the fork v1_short_state
  leaks 64 bytes under ASan without the fix and passes with it; the
  bsv_replay_init sweep is clean; local-CI.sh: all Linux jobs PASS.
  **Layman:** A few rarely-hit error paths in replay loading leak memory or trust a failed read; tidy them so a broken replay file cannot cause odd behaviour.
  Kind: fix.
  Source: review-code-2026-10-02 lane-01 R14 R16.

- ✅ [RETR-0023] **REPLAY — two behaviour decisions from the 2026-10-02 review: short replay copy, header byte order.**
  1. replay_get_serialized_data logs a short copy of the replay into a
     savestate and still returns true, so the savestate is saved with a
     truncated replay. Recommendation: return false so the save fails
     visibly; the cost is a failed save where today a damaged one is
     written.
  2. The header's checkpoint-config word is written and read in native
     byte order (task_movie.c, bsvmovie.c reset_playback), unlike every
     other header field. Recommendation: leave it; changing it changes
     the file format, and with the defaults a mismatch reads as interval
     0, which is harmless.
  Decided 2026-10-05 (user), both still live on upstream master
  1e9dec8d32. 1: return false on a short copy. Both callers in
  task_save.c already drop the replay block on false and keep the save,
  as for the existing frame-counter refusal, so the cost is a savestate
  without its replay, not a failed save as stated above. 2: swap the
  checkpoint-config word like every other header field. Only the Unix
  Makefile and emscripten enable HAVE_STATESTREAM, and the swap is a
  no-op on little-endian, so only a big-endian Linux recording changes.
  Both go to one upstream PR, then the fork.
  Resolved 2026-10-05: upstream PR #19714
  (pr/replay-serialize-byteorder, 8d3298ba21), fork 740ff95143 on
  local/fixes-2026-09. Lane serialize_short fails without the fix
  (128 / 256 bytes copied, copy accepted) and passes with it in both
  trees. The byte-order lanes pass on little-endian with or without the
  fix and were not run on a big-endian machine. local-CI.sh: all Linux
  jobs PASS.
  **Layman:** Two choices about replay files need the owner's call: whether a savestate with a cut-short replay should be refused, and whether to fix how one header field is stored.
  Kind: investigate.
  Source: review-code-2026-10-02 lane-01 R17 R18.

- ✅ [RETR-0024] **CORE OPTIONS / SCAN — two open questions from the 2026-10-02 review.**
  1. runloop.c RETRO_ENVIRONMENT_SET_VARIABLES frees the existing core
     options before building new ones, so NULL data (or an init failure)
     leaves the core with none. libretro.h says the call returns true
     with NULL data and does not say what NULL means. Needs the intended
     meaning settled; reordering is cheap once it is.
  2. task_database.c runs the core-info gate before the zip main-entry
     block, so a top-level .zip skips any database whose cores do not list
     zip. Unverified whether the gate's position (not only its order
     against the size walk) is new; database_scan_test's zip member
     passes because its fixture core lists zip.
  Resolved 2026-10-05, checked against upstream master 1e9dec8d32, no
  code change. (1) Holds upstream: SET_VARIABLES deinits the old
  options first, and core_option_manager_new_vars returns NULL for NULL
  vars, so NULL data clears them. A build failure with non-NULL data
  needs out-of-memory or an empty options path (no config path at all).
  libretro.h says only that the call returns true when data is NULL.
  User decision 2026-10-05: treat NULL as "clear", leave it. (2) Not
  new: the gate dates from fc1f2cdcf4 (2016, scan only databases whose
  cores support the extension). fbe3d2b246 (2026-09-10) moved it ahead
  of the size walk only, playlist output byte-identical; 8acbe4ab8c
  (2026-10-02) cached the claims. A top-level zip skipping databases
  whose cores do not list zip is the intended behaviour.
  **Layman:** Check whether a core can lose its options by sending an empty list, and whether zipped games skip a database they should match.
  Kind: investigate.
  Source: review-code-2026-10-02 lane-02 M3 M4.

- ✅ [RETR-0025] **AUDIT — triage the 2026-10-02 whole-tree check-code findings by class.**
  Measured 2026-10-02 on local/fixes-2026-09 at 73c7a9c0e3, default
  preset, scope.txt applied: clang-tidy 36,228 (signed-bitwise 24,885,
  narrowing 3,188, reserved-identifier 2,765, swappable-params 2,456,
  macro-parentheses 2,025, ...; clang-analyzer 138, NullDereference 96 of
  them); cppcheck 7,369 (const* and variableScope classes lead;
  nullPointerOutOfMemory 137, uninitvar 27, arrayIndexOutOfBoundsCond 8);
  semgrep 26 after aggregate.py (use-after-free 4: dispserv_x11.c,
  webdav.c, mcp_server.c, task_save.c). None was spot-checked. The
  hits on lines changed since 3df84da461 are style only (signed-bitwise,
  assignment-in-if, constVariablePointer).
  Recommendation: read the clang-analyzer and semgrep classes first,
  then record one suppressions.md line per misread class; treat the big
  style classes as one decision, not a fix list.
  Config drift seen: audit-config.json pins clang-tidy --quiet (hides
  findings) and semgrep p/c (errors on C++ headers), and names
  local/fixes-2026-04 as the fixes branch.
  Resolved 2026-10-05: triage done against 740ff95143, every finding
  given a disposition in
  docs/private/reviews/close-findings-2026-10-05-retr-0025.md.
  semgrep 26: all noise. clang-analyzer 138 and the five rare cppcheck
  classes: eight defects normal use reaches (RETR-0028, fixing now),
  out-of-memory paths (RETR-0029), console-only and low-impact
  (RETR-0030); the rest read and dismissed, new noise classes in
  suppressions.md. Mid-frequency classes not read: RETR-0031. Style
  classes dropped from audit-config.json by user decision 2026-10-05;
  the config drift (--quiet, p/c, fixes branch, -j) fixed in the same
  commit.
  **Layman:** The automatic code scanners flagged many thousands of spots, almost all style; sort them by kind, record the false alarms once, and fix any real bugs among the rare kinds.
  Kind: audit-fix.
  Source: check-code-tree-2026-10-02.

- ✅ [RETR-0027] **GATE — local-CI.sh's samples-tasks job could fail only on its last step.**
  Found 2026-10-03 while adding the self-updater lanes (RETR-0021). The
  driver ran each job as `if "$fn"; then`, and bash ignores set -e inside
  an if condition, so job_samples_tasks's `( set -e ...)` stopped on
  nothing; its `./test && echo pass` lines also never stop under set -e.
  Only the last step (the replay sweep) could fail the job. The other jobs
  judge their own result or run in a separate shell, so they were sound.
  Fixed in 953464cab8 on local/fixes-2026-09: the job is called outside
  an if, and the tasks job runs one command per line; it also runs
  http_limits_test and self_update_test now. Proof: with self_update.c's
  TLS gate broken on purpose, the job passed before and fails after. A
  full run with the fix passed all five jobs, so no test had been failing
  unseen. User approved the fix 2026-10-03.
  **Layman:** The fork's push checks ran several tests that could never actually block a push; now any failing test does.
  Kind: fix.
  Source: in-session-2026-10-03.

- ✅ [RETR-0028] **FIX — eight defects from the RETR-0025 triage that normal use reaches.**
  Verified 2026-10-05 on local/fixes-2026-09 at 740ff95143.
  1. input/input_driver.c turbo clear: input_remap_ids[port][turbo_bind]
     with the default turbo_bind -1 (two sites; upstream has it too).
  2. playlist.c playlist_push_new_entry: entries[0].attr thumbnail bits
     19-23 never reset, so a new entry inherits or gets garbage flags.
  3. gfx/drivers_shader/glslang_util.c: scratch leaks on both include
     cache-hit returns.
  4. gfx/gfx_thumbnail.c gfx_savestate_thumbnail_get_path: strdup'd
     state_name never freed.
  5. tasks/task_translation.c BMP branch: unchecked malloc, and width x
     height from the server reply never checked against its length.
  6. menu/menu_displaylist.c content info: content_path NULL-checked a
     few lines up, then dereferenced unguarded.
  7. audio/drivers/pipewire.c mic open: error path dereferences NULL mic.
  8. gfx/drivers_shader/shader_gl3.c gl3_cross_compile_program: link
     failure with an empty info log returns the unlinked program.
  Ledger: docs/private/reviews/close-findings-2026-10-05-retr-0025.md.
  Resolved 2026-10-05: all eight fixed on local/fixes-2026-09 in
  a3424c3d6e; make -j4 rc 0; local-CI all five jobs PASS (c89 included).
  Item 5 also fixed the scaler stepping through the server's image by
  the frame width and handing on the frame with the image's size, the
  same trust in the reply's dimensions. Red-first for item 2 only:
  samples/playlist lane_push_starts_without_thumbnail_flags failed
  unfixed (inherited flags 0xf) and passes fixed. The other seven had
  no red run: no harness here links their files. Sweep: no rename or
  constant changed; no doc names the changed behaviour; CHANGES.md not
  touched (fork work). Upstream master 1e9dec8d32: item 1 already
  guarded there for -1, the other seven are still present there, so
  they are upstream PR candidates (RETR-S0115).
  2026-10-08: the seven still live upstream sent as RetroArch PRs
  #19737-#19743 (RETR-S0115).
  **Layman:** Fix eight real bugs the code scanners found that a normal user can run into, from a turbo-button misread to a translation-service image the app trusts too much.
  Kind: audit-fix.
  Source: check-code-tree-2026-10-02 via RETR-0025.

- ✅ [RETR-0029] **FIX — out-of-memory paths that crash or corrupt instead of failing, from RETR-0025.**
  Verified 2026-10-05; reached only when an allocation fails.
  shader_gl3.c gl3_chain_new and shader_vulkan.c slang_chain_new return
  a chain whose passes were never allocated; video_driver.c
  realloc_checked returns true when malloc fails; vulkan.c keeps a
  buffer node whose vkMapMemory failed; uint32s_index.c RBUF_PUSH drops
  copy and desyncs objects from counts; menu_setting.c
  config_string_options leaks owned values; input_keymaps.c rlut calloc
  unchecked before an indexed write; gl2.c/gl3.c get_context before the
  NULL check; ui_win32_companion.c realloc straight into paths;
  rsx_gfx.c rsxMemalign unchecked. The other ~94 cppcheck
  nullPointerOutOfMemory rows are plain crash-on-OOM and are not queued.
  Not fixed now: user chose the normal-use defects first (2026-10-05).
  Ledger: docs/private/reviews/close-findings-2026-10-05-retr-0025.md.
  Resolved 2026-10-08: nine sites fixed on local/fixes-2026-09 in
  1e6aa76481. make -j4 rc 0, the eight Linux files with no warnings;
  ui_win32_companion.c syntax-checked clean with mingw; rsx_gfx.c not
  compiled (no PS3 toolchain). Local CI all five jobs PASS (c89
  included). No red run: no harness here links these files or can force
  the allocation failures. uint32s_index.c not touched: upstream fixed
  it in b12ae7c1ee and 35080c9ffc, so it arrives with the next sync.
  Upstream master 0e741ea810 still has the other nine, so they are
  upstream PR candidates (RETR-S0115).
  Left alone, outside this item: after config_string_options fails,
  its callers still apply SETTINGS_ACTION_SET to list index - 1, the
  previous entry; rsx_gfx.c's other rsxMemalign caller near the menu
  texture upload is unchecked too.
  2026-10-08: config_string_options fix taken back out in 03ecd6a73a.
  Upstream master 5d6fbbee8f now has callers passing static buffers
  (settings_build_input_hotkey), which clear SD_FREE_FLAG_VALUES after
  the call, so the free would hit a static buffer once a sync brings them
  in. The leak on that out-of-memory path stays; a fix needs the caller to
  say whether it hands over ownership. The other eight sent upstream as
  RetroArch PRs #19744-#19751 (RETR-S0115).
  **Layman:** Make a dozen places fail cleanly when the machine runs out of memory instead of crashing or writing to the wrong place.
  Kind: audit-fix.
  Source: check-code-tree-2026-10-02 via RETR-0025.

- ✅ [RETR-0030] **FIX — console-only and low-impact defects from RETR-0025.**
  Verified 2026-10-05. ctr_gfx.c ctr_load_texture dereferences a NULL
  image from a failed 3DS wallpaper load (better: NULL guard in
  video_driver_texture_load); vita_pib shacccgpatch.c strlen of an
  uninitialised log, plus pointer arithmetic on &shader writing the
  caller's stack; ps2_gfx.c font allocs unchecked; save.c struct tm
  uninitialised when localtime fails; net_retropad_core.c shift by an
  unchecked JSON value; tools/ps3 crypt.c uint8 shifted past 31.
  Unsure: input_driver.c input_key_pressed NULL joypad, no in-tree caller.
  Hazard: the console ones cannot be built or run here.
  Ledger: docs/private/reviews/close-findings-2026-10-05-retr-0025.md.
  Resolved 2026-10-09 on local/fixes-2026-09, one commit each; local CI
  passed all five jobs. Fixed: ctr_load_texture sizes the image after its
  own NULL check (d166a27b52; the ledger's guard in
  video_driver_texture_load was rejected, it passes NULL on to every
  driver by design); vita_pib logShaccCg starts the log empty
  (f32cb76d73); ps2_font_init checks its three allocations (31d46752e0);
  save.c zeroes the recovery file's struct tm (2c95d6a70e); net_retropad
  refuses a test-file button past bit 31 (e407c237f4, red/green headless
  under UBSan with button 40); ps3py manipulate widens before shifting
  (e2918feb97, red/green harness). Not compiled: 3DS, Vita, PS2, no
  toolchains here. Queued: the &shader stack writes, RETR-0032.
  Dismissed: input_key_pressed has no caller on fork or upstream master.
  Neighbouring defects the sweep found: RETR-0033.
  **Layman:** Fix smaller bugs the scanners found that only show up on game consoles or in rare test and tool cases.
  Kind: audit-fix.
  Source: check-code-tree-2026-10-02 via RETR-0025.

- ✅ [RETR-0031] **AUDIT — triage the mid-frequency scanner classes RETR-0025 did not read.**
  RETR-0025 read clang-analyzer, semgrep and five rare cppcheck classes
  only. Unread: cppcheck objectIndex, duplicateCondition,
  unsignedLessThanZero, invalidPointerCast, invalidPrintfArgType_*,
  arithOperationsOnVoidPointer, knownConditionTrueFalse; clang-tidy
  bugprone unhandled-code-paths, unchecked-string-to-number-conversion,
  assignment-in-selection-statement, integer-division,
  suspicious-string-compare, branch-clone and the single-digit bugprone
  classes. Results in /mnt/Games/claude-scratch/audit-1002/ (scratch,
  may be gone; re-run with docs/private/audit/audit-config.json).
  Resolved 2026-10-09. All 1,129 de-duplicated rows read on
  local/fixes-2026-09 at e2918feb97; every real verdict re-read by hand
  on the fork and upstream master. Eight defects queued as RETR-0034,
  two needing a decision as RETR-0035; the rest dismissed as tool noise
  (suppressions.md, RETR-0031 section). One class shortcut: 146
  knownConditionTrueFalse rows of a pointer to a global tested for NULL
  were judged by message pattern, about 15 read.
  Ledger: docs/private/reviews/close-findings-2026-10-09-retr-0031.md.
  **Layman:** Read the scanner warnings of the middle-sized kinds that nobody has looked at yet, since a few of them can hide real bugs.
  Kind: audit-fix.
  Source: check-code-tree-2026-10-02 via RETR-0025.

- 💭 [RETR-0032] **FIX — Vita shader patch writes its compile flags into the caller's stack.**
  gfx/drivers_context/vita_pib/src/shacccgpatch.c,
  pglPlatformShaderCompiler_CustomPatch: *(int*)(&shader + 0x30) and
  (&shader + 0x1d) index from the address of the parameter, so they
  write 0xC0 and 0x74 bytes up the caller's stack on 32-bit Vita.
  Same lines in SonicMastr/Pigs-In-A-Blanket master (343459751a).
  Hazard: the obvious repair, shader + 0x30 / shader + 0x1d, is wrong:
  the 0x1d int write is unaligned and overlaps the shader type at 0x1c
  and the data pointer at 0x20. Needs the PIB record layout and a Vita
  run before any change; deleting the writes is the other candidate.
  Deferred from RETR-0030 (its logShaccCg half was fixed).
  Parked 2026-10-09 (user agreed): no Vita to test on, and an emulator
  would not settle it, since the PIB path needs system files dumped from
  a real Vita. The default Makefile.vita build uses GXM (HAVE_GXM := 1);
  this file is built only with HAVE_VITAGLES=1. Pick up if someone with
  a Vita can test it.
  **Layman:** A Vita graphics helper writes two status values to the wrong memory; fixing it safely needs a real Vita to test on.
  Kind: audit-fix.
  Source: RETR-0030 close-findings 2026-10-09.
  Lanes: gfx/vita.

- ✅ [RETR-0033] **FIX — neighbouring defects found while closing RETR-0030.**
  Found by the sweep, not by the scanner; none fixed here.
  - net_retropad_core.c: 1 << 31 on signed int, undefined in C. It
    fires on every frame the pad screen is drawn (retropad_buttons up
    to 31, and input_state bits 16 + i*8 + 7). 1U fixes each; UBSan
    shift-base shows it on any headless run.
  - ps2_gfx.c ps2_font_free: reads font->texture->Clut and ->Mem before
    testing font->texture, and never frees font itself.
  - vita_pib shacccgpatch.c logShaccCg: sprintf of an unbounded compiler
    message into a 0x1024 stack buffer, and each diagnostic overwrites
    the one before.
  All three are still on upstream master as of 2026-10-09.
  Shipped 2026-10-09 on local/fixes-2026-09, one commit each; local
  CI passed all five jobs. Correction to the line above: two of the
  three were already fixed on upstream master by later commits on our
  own merged PRs, so the fork ports upstream's code.
  - net_retropad c2775fbb8b: 1U shifts, as upstream 206144523a (#19759).
    Red/green under UBSan with a minimal frontend holding the right
    stick down: "left shift of 1 by 31 places" before, clean after.
  - ps2 26285695ba: ps2_font_free, as upstream ab0732b895 (#19758),
    plus the gsKit_TexManager_free stub line. ASan on x86 against the
    PS2 stubs: SEGV before, clean and leak-free after.
  - vita_pib 014773125c: logShaccCg takes the buffer size and appends
    each diagnostic. ASan: stack-buffer-overflow and one diagnostic
    kept before; both kept, bounded, after. Still live upstream
    (df16ef193c), so this one is an upstream PR candidate.
  ps2 and vita were not built with their toolchains or run on hardware.
  Harnesses: /mnt/Games/claude-scratch/retr-0033/. A further vita_pib
  defect found here is RETR-0037.
  **Layman:** Three small bugs spotted next to the RETR-0030 fixes, left for their own pass.
  Kind: audit-fix.
  Source: RETR-0030 close-findings 2026-10-09 sweep.
  Lanes: cores/net_retropad, gfx/ps2, gfx/vita.

- ✅ [RETR-0034] **FIX — defects found reading the RETR-0031 scanner classes.**
  Verified 2026-10-09 on the fork and upstream master; all eight are
  still on upstream.
  - task_screenshot.c screenshot_rotate: indexes a uint32_t buffer by
    pixel number. A 2-byte-per-pixel frame overruns its calloc by up to
    2N bytes; a 4-byte frame writes element N. Raw path with a rotating
    core.
  - ntsc.c: x + t < 0 on an unsigned; left-edge taps read the last pixel.
  - modeline_core.c modeline_parse: a user modeline with htotal 0
    divides by zero.
  - shader_gl3.c: push constant buffer calloc'd at its std430 size, the
    flattened glUniform4fv reads it rounded up to 16.
  - winmm_midi.c: unwind loop while (--i <= 0) on an unsigned.
  - xmb.c: two animation switches with no default leave the entry's
    duration and easing uninitialised.
  - platform_unix.c: /proc/acpi battery parse tests endptr before strtol
    sets it, so the percentage is never read.
  - ui_qt_widgets.cpp FloatSlider::paintEvent: integer division compared
    with a float, re-setting the slider on every paint.
  Hazard: winmm is Windows-only and the Qt slider needs a Qt build.
  Ledger: docs/private/reviews/close-findings-2026-10-09-retr-0031.md.
  Resolved 2026-10-09 on local/fixes-2026-09, one commit each,
  15d5ca8a58..1e3936617a; local CI passed all five jobs. Fixed:
  screenshot_rotate copies bpp bytes per pixel (15d5ca8a58, ASan
  red/green at bpp 2 and 4, every rotation checked exact); modeline_parse
  refuses a zero htotal or vtotal (8572c6a744, red FPE); ntsc signed
  left-edge taps and phase (e60f563268, red colour bleed); winmm unwind
  counts down with i-- > 0 (47ec6f33db, red/green under wine); xmb
  animation switches default to case 0 (ab2df8784a); /proc/acpi battery
  parses before testing endptr, maximum > 0 (0d566bece7, red -1, green
  75); Qt FloatSlider float comparison (1e3936617a). No red run for xmb
  or Qt. Withdrawn: the shader_gl3 push constant over-read; filter-chain
  passes compile with flatten false, so the flattened upload never runs
  (ledger correction).
  **Layman:** Fix eight bugs the scanner warnings led to, the worst a screenshot of a rotated game writing past its memory.
  Kind: audit-fix.
  Source: check-code-tree-2026-10-02 via RETR-0031.
  Lanes: tasks, gfx, menu, frontend, midi, ui/qt.

- ✅ [RETR-0035] **FIX — two RETR-0031 defects that need a decision before the edit.**
  - drm_gfx.c modeset_create_dumbfb returns 0 when mmap fails and
    ignores its three ioctls. Both callers only log, so the driver then
    writes into MAP_FAILED. The fix must carry the failure out of
    drm_surface_setup, which returns void.
  - modeline_core.c GTF sync width: integer division truncates before
    modeline_round_near, giving a sync up to 8 px narrower than GTF's
    round-to-nearest. The fix changes every generated modeline; check it
    on a CRT or against Switchres first.
  Both are on upstream master as of 2026-10-09.
  Ledger: docs/private/reviews/close-findings-2026-10-09-retr-0031.md.
  User decision 2026-10-09: fix the drm_gfx item (carry the
  modeset_create_dumbfb failure out so the driver fails to start rather
  than writing into MAP_FAILED). The GTF rounding item is split out and
  parked as RETR-0036.
  Shipped 2026-10-09 on local/fixes-2026-09 as 5f0dae0253 (drm_gfx
  item; the GTF item is RETR-0036). modeset_create_dumbfb checks its
  three ioctls and mmap, undoes what it made, and returns -1;
  drm_surface_setup returns bool and frees the surface on failure;
  drm_frame returns false, the menu path skips the frame, and init_drm
  fails so the driver does not start. Red/green with an ASan+UBSan
  harness that fakes drmIoctl and wraps mmap (in
  /mnt/Games/claude-scratch/retr-0035/). drm_gfx.o built with
  HAVE_PLAIN_DRM=1 MISSING_DECLS=1, no new warnings. Local CI: all five
  jobs pass. Not run on DRM hardware. Not yet offered upstream.
  2026-10-09: opened upstream as RetroArch PR #19770 with the user's
  approval (see RETR-S0115).
  2026-10-09: #19770 merged upstream by LibretroAdmin.
  **Layman:** Two scanner-found bugs whose fix changes behaviour, so each needs a choice or a hardware check first.
  Kind: audit-fix.
  Source: check-code-tree-2026-10-02 via RETR-0031.
  Lanes: gfx/drm, gfx/modeline.

- 💭 [RETR-0036] **MODELINE — GTF sync width truncates before rounding.**
  modeline_core.c: h_sync_width_percent * h_total_pixels / 100 / 8 is
  integer division before modeline_round_near, so the sync is up to 8 px
  narrower than GTF's round-to-nearest. Still on upstream master.
  Parked by the user 2026-10-09: the fix changes every generated
  modeline and no CRT is here to check it on.
  Ledger: docs/private/reviews/close-findings-2026-10-09-retr-0031.md.
  **Layman:** CRT video modes get a slightly narrower sync pulse than the standard says; parked until it can be checked on a CRT.
  Kind: audit-fix.
  Source: RETR-0035 split, user decision 2026-10-09.
  Lanes: gfx/modeline.

- 📋 [RETR-0037] **FIX — vita_pib shader patch writes its success flags onto the stack, not into the shader.**
  gfx/drivers_context/vita_pib/src/shacccgpatch.c,
  pglPlatformShaderCompiler_CustomPatch: `*(int*)(&shader + 0x30)` and
  `*(int*)(&shader + 0x1d)` offset the address of the `shader`
  parameter, in pointer-sized steps, so they write past it on the stack.
  Every neighbouring write uses `shader + 0x..` instead. Also: a compile
  with no program data never calls sceShaccCgDestroyCompileOutput, and
  an unknown diagnostic level prints an uninitialised diagnosticLevel.
  Same code on upstream master df16ef193c. Not fixed; the right offsets
  need checking against the PIB source or a Vita, which we do not have.
  Progress 2026-10-10: the failed-compile leak is fixed. Fork 5a02c4d5be
  on local/fixes-2026-09; upstream PR #19787 (pr/vita-shader-compile-leak,
  50057b8d35), user approved. Red then green under LeakSanitizer on
  master's file and the branch (/mnt/Games/claude-scratch/retr-0037/).
  The unknown diagnostic level is left: the compiler reports only the
  three levels the switch handles. The &shader offsets are still open.
  The original PIB repository (SonicMastr/Pigs-In-A-Blanket) is archived
  and carries the same writes, so it does not settle them; that needs a
  Vita.
  **Layman:** The Vita shader compiler patch writes two status values to the wrong memory, next to where it meant to.
  Kind: audit-fix.
  Source: RETR-0033 fix pass 2026-10-09.
  Lanes: gfx/vita.

- 📋 [RETR-0056] **Tell RetroDB when a stable RetroArch release carries network_cmd_bind_address.**
  RetroDB pins official stable 1.22.2 (user decision 2026-10-23, see
  RETR-0004). Upstream's network_cmd_bind_address (b5172edaa1) is in no
  release tag yet. When a stable tag contains it (git tag --contains
  b5172edaa1 after fetching upstream), send RetroDB (session_message to
  "retrodb") the tag name, so it sets the address to 127.0.0.1 and bumps
  its pin. Network commands are off by default in 1.22.2
  (DEFAULT_NETWORK_CMD_ENABLE false), so nothing is exposed meanwhile.
  **Layman:** When the next official RetroArch release includes the setting that keeps remote commands on this machine only, tell RetroDB so it can switch it on and update.
  Kind: chore.
  Source: retrodb-request-2026-10-23.
