## Files read
- `samples/tasks/pl_thumbnail/pl_thumbnail_wait_test.c`: I read lines 360–428 of 428. My subject, `lane_batched`, is lines 370–409, including its leading comment. The view also showed the end of the previous lane, the `download_running` helper and `main`.
- Cross-references, read only to confirm a finding: `samples/tasks/pl_thumbnail/stubs.c` lines 25–50, and `tasks/task_nbio_slice.c` at the search hits (the window constants on lines 59–60).

## What I started with
- The global `~/.claude/CLAUDE.md`.
- An auto-mode rules reminder.
- A user-context block under the heading "userEmail". I am not quoting its value.
- SessionStart hook notes about the Ants MCP verbs and the know-how store.
- The shared-context brief at `/mnt/Emulators/.claude/Scratchpad/RetroArch/review-readability-thumbwait/shared-context.md`, which I read in full.

No git snapshot and no memory index were present.

**One conflict, and how I settled it.** The brief says "Do not judge tests", but this lane's subject is a test function. I took the lane block's assignment to govern, so I reviewed `lane_batched` for readability against Q1–Q5 only. I did not judge whether it is a good test. Neither document names this case, so it is also in Not checked.

## Summary
This sample test checks one behaviour of the playlist thumbnail download task. When a playlist's entries need no download, the task should clear many of them in each step, not take a separate step for each thumbnail type of each entry.

It sets up a fake playlist of 1,000 such entries and starts the download task. It then runs one task step about every 17 ms, as the main loop does once per frame. When the task finishes, it checks two things: no download was started, and the whole job took fewer than 200 steps.

## Findings
[Q3] MEDIUM `samples/tasks/pl_thumbnail/pl_thumbnail_wait_test.c:383` — `   stub_thumbnails_resolve = true;` — The comment above the function says this lane runs with "no thumbnail path resolves", yet it sets a flag called `stub_thumbnails_resolve` to `true`. A stranger would think this lane makes thumbnail paths resolve. They might "fix" it to `false`, or copy the line into a new lane meant to test real transfers. In `stubs.c`, the flag only makes `gfx_thumbnail_set_system` and `gfx_thumbnail_set_content_playlist` succeed. `gfx_thumbnail_update_path_cfg` always returns `false`, so no path ever resolves. The reader has to open `stubs.c` to find that out. — Fix: rename the flag to say what it controls (system and content lookups succeed), or state on line 370's comment that no path resolves because the stubbed `gfx_thumbnail_update_path_cfg` always fails.
Cost: one edit — Searched: `stub_thumbnails_resolve|pl_thumbnail_wait_test` in `docs/` (reviews excluded), nothing found. A search of the whole tree for the name timed out (see Not checked). The rename touches this file and `samples/tasks/pl_thumbnail/stubs.c`.

[Q4] MEDIUM `samples/tasks/pl_thumbnail/pl_thumbnail_wait_test.c:405-406` — `   /* One a step was 1 + 5 a entry */` — The comment is history and very terse: it says the old cost was one step plus five per entry, about 5,001 steps for 1,000 entries. It never says how many steps are expected now, or why the limit is 200. Lines 390–393 add that "a slow build (TSan) or a busy host then took ~200 steps", which sits right at the threshold. A stranger who sees this check fail cannot tell whether 200 has room to spare or is borderline by design. They would have to work it out from the 4 ms per 16,666 µs window in `task_nbio_slice.c`. A likely wrong edit: raising the limit to make a flaky run pass, or lowering it as "too loose". — Fix: replace both comments with the current expected step count, how it follows from the window, and how much margin 200 gives.
Cost: one edit — comment only, no search needed.

[Q5] LOW `samples/tasks/pl_thumbnail/pl_thumbnail_wait_test.c:394` — `   while (task_queue_find(&find_data) && ticks < 1000)` — The loop gives up after 1,000 steps, about 17 seconds at 17 ms per step. No comment says this is a safety cap so a hung task cannot stall the run, or why it sits above the 200 checked later. A stranger might think 1,000 is tied to the 1,000 playlist entries on line 382 and change both together. — Fix: one clause saying this is a stop for a task that never finishes, set well above the 200 limit.
Cost: one edit — comment only, no search needed.

## Candidates dismissed
None were given.

## Correctness leads
- `samples/tasks/pl_thumbnail/pl_thumbnail_wait_test.c:400` — If the loop hits its 1,000-step cap, `task_queue_deinit()` runs while the download task is still queued. Nothing checks for that before line 406, so a hung task shows up only as "took 1000 steps", and whether the deinit leaks or frees the task's playlist is untested. — Searched: none.
- `samples/tasks/pl_thumbnail/pl_thumbnail_wait_test.c:406` — The limit of 200 equals the step count that, per the comment on lines 390–393, a slow build was once seen to take. Whether the current timing reliably comes in well under 200 on TSan builds or a busy machine is not shown anywhere I read. — Searched: the window constants in `tasks/task_nbio_slice.c` (`NBIO_XFER_TICK_USEC 4000`, `NBIO_XFER_TICK_PERIOD_USEC 16666`), which match the comment's figures.

## Not checked
- **A search of the whole tree for `stub_thumbnails_resolve` did not run.** It failed three ways: `workspace_search` timed out at 5 s and at 30 s, and `Grep` timed out at 20 s. I searched only `docs/`. A spec outside `docs/` that names the flag would turn the Q3 grade from "one edit" into "pinned".
- I did not open the per-step batching code in the download handler, so I have not confirmed how many entries a step actually clears now. That is the number the Q4 finding says is missing.
- Whether "do not judge tests" was meant to exclude this lane. I read the lane assignment as governing; the orchestrator should confirm.
