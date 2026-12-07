## Files read
- `/mnt/Games/Scripts/Linux/ra-pr/input/bsv/bsvmovie.c`: I read lines 695–914 with `Read`. My subject is `bsv_movie_load_checkpoint`, lines 719–911. That range includes the comment above it and the `bsv_movie_scratch` helper, lines 697–714.
- `/mnt/Games/Scripts/Linux/ra-pr/samples/tasks/bsv_replay_init/bsv_replay_init_test.c`: I read lines 630–825 with `Read`. My subjects there are `checkpoint_handle` (644–660), `checkpoint_rebind` (662–669), `zstd_checkpoint_handle` (671–690) and `lane_checkpoint` (692–822). The file is 1894 lines long, according to the outline.
- Other passages I read to confirm findings: `bsvmovie.c` lines 296–345, 1225–1250, 2010–2032, 2116–2126 and 2408–2426; `input/input_driver.h` lines 296–316; `bsv_replay_init_test.c` lines 222–245 and 1124–1148; `bsv_checkpoint_bounds_test.c` lines 30–60.

## What I started with
- The global `~/.claude/CLAUDE.md`.
- A `userEmail` context block, named here and not quoted.
- The session-start hook notes for Ants MCP and know-how.
- The `review-lane` agent instructions, the lane brief, and the shared context file.

There was no project `CLAUDE.md` and no git snapshot.

**One disagreement between briefs, and how I settled it.** The shared context says tests are out of scope. The lane block names four test functions as lane source. I took the lane block as the subject list. I hold those four functions only to the five questions and do not judge whether they test enough.

## Summary
A replay file (`.bsv`) stores saved game states, called checkpoints, every so often. `bsv_movie_load_checkpoint` reads one of them. It first reads three sizes and checks that they agree. It then either skips the checkpoint or reads it into the replay's current-state buffer. That reading may involve decompressing it (zlib or Zstandard) and decoding it, either raw or as a "statestream" of reused blocks. When the file can hand over the raw bytes directly, the function "lends" them instead of copying them. Every failure returns false and leaves the decision to the caller. The four test functions build fake checkpoints in memory: cut short, oversized, decoding to the wrong size, skipped and intact. They feed each one to the loader and check what it leaves behind.

## Findings
[Q2] MEDIUM `input/bsv/bsvmovie.c:788-819` — `if (  compression == REPLAY_CHECKPOINT2_COMPRESSION_NONE` — The function's job is to choose where the stored bytes will sit, and that choice is split across two separate `if` chains. The first chain may point `compressed_data` at `cur_save`, or may borrow the bytes through `compressed_lent`. The second chain treats a `compressed_data` that is not NULL as meaning "already pointed at `cur_save`" (`if (!compressed_data && ...`). The guard on `compressed_encoded_size` at line 791 decides whether a borrow is even tried. This is where a stranger loses the thread. Suppose they add a fourth source, or change which combinations read straight into `cur_save`. They would have to trace three variables through both chains, and could easily leave `compressed_data` NULL, or point it at `cur_save` for a case that is later borrowed. — Fix: gather the three-way choice (read into `cur_save`, borrow from the stream, or use scratch) into one chain with a one-line comment for each branch.
Cost: pinned — the ANCHORS copy in `samples/tasks/bsv_checkpoint/bsv_checkpoint_bounds_test.c` must stay verbatim (its header comment at lines 38–42, and the workflow line), so any edit must be made twice. No spec names the function (searched `*.md`, excluding `docs/reviews/**`, for `bsv_movie_load_checkpoint`: no matches).
dup:398aa02a6da5 (the anchored copy; see Candidates dismissed)

[Q5] MEDIUM `input/bsv/bsvmovie.c:768-776` — `handle->ckpt_lent = false;` — The early `goto exit` on the borrowed ("lent") path sets `checkpoint_ready` and leaves without touching `cur_save`, `cur_save_size` or `cur_save_valid`. Nothing in this function says so. The comment at line 897 says *"cur_save now holds this checkpoint's state"*, and a stranger would take that to be true of every successful load. Suppose they add work that reads `cur_save` after a successful DESERIALIZE load, placed next to line 902. It would never run for a lent checkpoint, or would run on the previous state. The reason ("no copy in cur_save") is only in `bsv_movie_lend_checkpoint`'s comment about 450 lines above. — Fix: add a one-line comment on the lent branch saying `cur_save` is untouched and the core is handed the stream's bytes instead.
Cost: pinned — a comment-only change, but the verbatim copy in `bsv_checkpoint_bounds_test.c` must follow it.

[Q3] MEDIUM `input/bsv/bsvmovie.c:786` — `handle->cur_save_valid = false;` — A stranger would read `cur_save_valid` as "cur_save holds a whole, good state". Its real meaning, *"cur_save matching its superblock sequence"*, is written only in a test comment (`bsv_replay_init_test.c` line 1129). The field has no comment in `input/input_driver.h` (line 315). Under the wrong reading, line 785's rule makes little sense: it marks the buffer invalid just because it grew, even though a successful load fills every byte. The same goes for the exit path, which invalidates it even on failures that never touched `cur_save`. A stranger "fixing" this to set it true after a successful raw load would break the reuse check at line 2423. — Fix: rename it (for example to say "matches superblock sequence"), or at least give the field a one-line comment in `input_driver.h`.
Cost: pinned — the field also appears in the anchored copy (`bsv_checkpoint_bounds_test.c` lines 131, 184, 309 and 432) and in other `bsvmovie.c` functions (lines 282, 345, 384, 500, 575, 938, 1084, 1321, 1784, 2017, 2030, 2124, 2135, 2415, 2423, 2488). No spec names it (searched `*.md` for `cur_save_valid`: no matches). A comment-only fix in `input_driver.h` would be one edit.
Searched: `view_declines|bsv_movie_lend_checkpoint|cur_save_valid|ckpt_lent` across the tree, excluding `docs/reviews/**`.

[Q5] LOW `input/bsv/bsvmovie.c:806` — `compressed_encoded_size ? compressed_encoded_size : 1)))` — The same "ask for at least 1 byte" special case appears at lines 806, 832 and 852 with no stated reason. The reason is that `bsv_movie_scratch` with a need of 0 returns whatever the slot holds, which may be NULL, and that would be reported as out of memory. A stranger tidying these lines would drop the `: 1` as noise and turn an empty checkpoint into a false "Out of memory". — Fix: add a one-line comment at the first site, or make `bsv_movie_scratch` treat a need of 0 as 1.
Cost: pinned — the verbatim copy in `bsv_checkpoint_bounds_test.c` (line 329 has the same text).

[Q4] LOW `samples/tasks/bsv_replay_init/bsv_replay_init_test.c:757` — `/* And an intact one still loads, in place. */` — In `bsvmovie.c`, "in place" means *lent, not copied* (line 795: *"it is lent in place, not copied first"*). This test case sets `view_declines = true`, which stops the stream from lending (line 227: *"While set, the replay's streams lend nothing"*), and then checks the bytes in `cur_save`. So it tests the copy path, not the in-place one. A stranger looking for coverage of the lent raw path would think this case covers it. — Fix: reword it to "loads into cur_save, with lending refused".
Cost: one edit — a comment-only change, so no search was needed. No ANCHORS entry pins this file.

## Candidates dismissed
- **function_sizes `bsvmovie.c:719`, 193 lines:** confirmed only where readers lose the thread, which is the Q2 finding at lines 788–819. The rest is a straight sequence of checks, each followed by `goto exit`, and reads well.
- **function_sizes `bsv_replay_init_test.c:692 lane_checkpoint`, 131 lines:** dismissed. It is a series of independent cases, each opened by its own comment, and a reader does not lose the thread. Its last block (lines 799–818) drives `bsv_movie_read_next_events` rather than the loader, but its comment says what it feeds.
- **dup:398aa02a6da5:** dismissed as a Q1 finding. The two copies are identical today (ANCHORS; my searches found matching lines 242/719, 307/784 and 329/806). The pairing is deliberate and stated in the copy's header comment and in the workflow. No comment records a past fix that had to patch both. I reported the cost it adds to every fix under each finding as "pinned".
- **dup:566d80e45556 (`bsv_replay_init_test.c` 807–811 and 1674–1678):** dismissed. These are two lines of test setup that open a memory stream into a fresh handle. That is two copies, with no record of a fix that had to touch both. I did not read lines 1674–1678; the dismissal rests on the brief's two-copy rule.

## Correctness leads
- `input/bsv/bsvmovie.c:908-909` — The exit path sets `cur_save_valid = false` on every failure. That includes failures that happen before `cur_save` is touched: the cut-short size words (728), sizes that disagree (742), and a failed skip (760). The comment at line 907 justifies this only for a failure "decoding into cur_save". After such a failure a seek plays on, so the recorder's reuse check at line 2017 is turned off for no reason. — Searched: the `cur_save_valid` search above.
- `input/bsv/bsvmovie.c:768-776` — A lent DESERIALIZE load leaves `cur_save` holding the previous state, and leaves `cur_save_valid` as it was. I could not confirm whether the code at lines 2017 and 2423 then trusts an out-of-date `cur_save`, because I did not follow `bsv_movie_checkpoint_to_core` past line 345. — Searched: the same search.
- `input/bsv/bsvmovie.c:835-841`, `853-860` and `873-877` — A failed zlib or Zstandard decode, and the raw "not in cur_save" failure, return false without logging anything, while every other failure path logs `RARCH_ERR`. A failing replay therefore gives no reason. — Searched: none.

## Not checked
- I did not read `bsv_checkpoint_bounds_test.c` beyond lines 30–60, as the brief says. I relied on ANCHORS and on three matching-line hits for "identical today".
- I did not read `bsv_movie_view`, `bsv_movie_cur_save_fit`, `bsv_movie_skip_forward` or `bsv_movie_read_deduped_state`. So I could not say whether the statestream decode bounds what it writes into `cur_save` by `size`.
- I did not read the second copy of dup:566d80e45556 (lines 1674–1678).
- I did not search `.github/` for specs; the search tool skips hidden folders. The workflow line is known from the brief.
- I did not run `git log --follow`, which a Q2 file-split lead would need. I raised none.
