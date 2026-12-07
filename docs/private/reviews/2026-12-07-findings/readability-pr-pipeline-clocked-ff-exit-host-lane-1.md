## Files read
`/mnt/Games/Scripts/Linux/ra-pr/samples/audio/pipeline_clocked/pipeline_clocked_test.c` — 1,607 lines in total. I read the subject with `Read`: lines 300–384 (`thread_cpu_wait_ns`, `thread_id`, `consumer_tid`, `consumer`) and lines 1130–1329 (the fast-forward block comment, `fixture_cpu_wait_ns`, `ff_exit_once`, `ff_exit_case`). For the candidate sites I read these as cross-references: 483–535, 573–725, 1020–1087, 1349–1475 and 1540–1606.

## What I started with
- The global `~/.claude/CLAUDE.md` (the user's own instruction file).
- A `userEmail` context block, named here by heading only.
- Two SessionStart hook notes: Ants know-how and Ants MCP connected.
- The review-lane agent instructions.
- No git snapshot and no memory index.

## Summary
This is a test program that pretends to be a sound card. It feeds RetroArch's audio pipeline the way a running game would, and times how long each frame is held up. These functions handle one case: a game coming back to normal speed after fast-forward, or after a pause. The test checks that the game is not stalled for a moment while old queued audio plays out. Time the computer spent running other programs is measured per thread and taken off, so a busy machine does not count as a failure.

## Findings

[Q1] MEDIUM `pipeline_clocked_test.c:1168-1169` — `if (!pipeline_up(64))` — Every other case prints "fixture failed" when setup fails, and most also count it as a failure (lines 495, 597, 1037, 1363). This copy returns `false` silently. In `ff_exit_case` that `false` hits a `break` and leaves `held=0, worst=0`, so a lane whose setup failed prints as clean and does not fail. A stranger would read the `break` at line 1294 as "failure handled". — Fix: on a `false` return, print the fixture failure and increment `ff_exit_failures`, as the other cases do.
Cost: one edit — Searched: whole tree (hidden folders included, `docs/reviews/**` left out) for `pipeline_clocked_test|ff_exit_once|ff_exit_case|fixture_cpu_wait_ns`. Hits were only the Makefile, `.github/workflows/Linux-samples-audio.yml` and `tools/tsan-samples.list`; no spec.

[Q1] MEDIUM `pipeline_clocked_test.c:1251-1257` — `retro_atomic_store_release_int(&consumer_run, 0);` — The thread shutdown sequence is copied five times. Each copy runs stop flags, `audio_driver_pipeline_wake`, `dev_signal`, then joins the consumer and device threads. The copies have drifted apart:
- The consumer join is conditional here and in `audio_paced_once`.
- The `usleep(50000)` "let the tail drain" step is in `run_one` and `audio_paced_once`, but not in `pass_once` or here.
- `adj_on` is reset only in `audio_paced_once`.

A stranger changing the shutdown order, or adding a fixture thread, would patch one copy and miss the rest. No comment says which differences are on purpose. — Fix: extract one start helper and one stop helper taking a `with_consumer` flag, each documenting whether it drains first.
Cost: one edit — Searched: same tree-wide search as above; no spec names these functions.
Confirms dup:85fd5082de22 (sites 526-532, 713-720, 1077-1083, 1251-1258, 1461-1470), and the thread-start half of dup:46cb3339d2c6 (1177-1184 here, 499-502, 1045-1048, 1372-1375, 615-624).

[Q5] MEDIUM `pipeline_clocked_test.c:1216-1218` — `+ (now.tv_nsec - next.tv_nsec) > period)` — This "drop the schedule when late" reset appears in only two of the frame-pacing loops. In `audio_paced_once` (lines 621-629) a comment explains it: a display does not catch up missed frames. Here it has no comment. `run_one`, `pass_once` and `stall_case_once` catch up instead. A stranger cannot tell whether this test needs the reset, which is presumably so that fast-forward's one-fifth period does not cause a burst at the phase boundary. They might delete it as noise, or copy it into the catch-up loops. — Fix: give it a one-line reason, or share the scheduling step with `audio_paced_once`.
Cost: comment only, so no search needed.
Confirms the schedule-step half of dup:46cb3339d2c6 (1219-1222, also 507-510, 1051-1054, 1381-1384, 1398-1401).

[Q5] LOW `pipeline_clocked_test.c:1189-1190` — `int  n      = phase == 0 ? 90 : phase == 1 ? (paused ? 60 : 300) : 60;` — The frame counts are literals tied to `FPS` (60.0, line 59), and 300 is also tied to the `/ 5` on the next line. The comment above ("A second and a half … one … one back") only holds while both stay as they are. A stranger changing the fast-forward ratio, or `FPS`, would edit one number and leave the phase lengths wrong. The nested ternary is also where the function becomes hard to follow. — Fix: derive the counts from `FPS` and a named fast-forward ratio.
Cost: one edit — Searched: as above.
Confirms function_sizes (ff_exit_once): this is the line where a reader loses the thread.

[Q5] LOW `pipeline_clocked_test.c:1295` — `if (held <= 6 && worst < 16.0)` — The pass threshold is written twice: here, where it stops the retry loop, and at 1300 (`held > 6 || !(worst < 16.0)`), where it decides failure. The 16.0 is explained ("under a frame"); the 6 is not. A stranger tuning it would change one copy, and the retry loop and the verdict would then disagree. — Fix: name both limits once, with the reason for 6.
Cost: one edit — Searched: as above.

[Q3] LOW `pipeline_clocked_test.c:1285` — `paced_settings_run++;` — From its uses in `main` (lines 1546-1590), this counter means "some lane matched the `PACED_ONLY` selector". `ff_exit_case` increments it, but fast-forward is not a paced setting. A stranger would read it as a count of paced runs. I saw only the declaration line (807), not any comment above it. — Fix: rename it to say what it records, such as whether a selected lane ran.
Cost: one edit — Searched: in-file search for `paced_settings_run` (all uses are in this file); the tree-wide search found no spec.

[Q4] LOW `pipeline_clocked_test.c:349-356` — `static int thread_id(void)` — Outside Linux this returns 0 for every thread. The name promises an identifier that tells threads apart, and only `thread_cpu_wait_ns`' matching `#else` makes the 0 harmless. A stranger reusing it to tell threads apart in a log would get the same 0 for every thread on macOS or Windows. — Fix: add one line saying it is the kernel id for `/proc` lookups, or 0 where there is none.
Cost: comment only.

## Candidates dismissed
None dismissed. function_sizes (ff_exit_once), dup:46cb3339d2c6 and dup:85fd5082de22 are all confirmed above.

## Correctness leads
- `pipeline_clocked_test.c:1292-1294` — When `ff_exit_once` returns `false` (setup failed), the lane is reported as passing with 0 frames held, and `ff_exit_failures` is not incremented. Searched: the other cases' fixture-failure handling at 495, 597, 1037, 1363.
- `pipeline_clocked_test.c:1224-1242` — The CPU-wait window opens before `t0` (line 1224) and closes after `audio_driver_pipeline_signal` (line 1239). The timed window is only `t0`..`t1`. Host wait outside the timed window is still subtracted from `ms`, which could hide a real hold. Searched: none.
- `pipeline_clocked_test.c:1172-1177` — Here the threaded flag is cleared before `audio_driver_publish_runloop()`. In `audio_paced_once` (lines 612-619) it is cleared after. If publishing reads that flag, the two inline runs start from different states. Searched: none; I did not open `audio_driver_publish_runloop`.

## Not checked
- What `audio_driver_publish_runloop`, `audio_driver_pause_fade` and `audio_driver_fastforward_end` do. That would settle the third correctness lead, and whether skipping `fastforward_end` on the paused path (phase 2) is intended.
- Whether `pipeline_up`/`pipeline_down` reset `AUDIO_FLAG_NONBLOCK`, `audio_sync` and `rs->flags` between runs (lines 383–482 are outside my slice).
- `git log` for this file (a synthesis job).
