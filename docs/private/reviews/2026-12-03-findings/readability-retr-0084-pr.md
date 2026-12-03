## Files read
- `input/bsv/bsvmovie.c`: lines 480–839 with `Read`, which covers `bsv_movie_scratch` (612–629) and `bsv_movie_load_checkpoint` (631–815) whole. I did not count the file's total lines. I also read slices outside the subject to confirm findings.
- `samples/tasks/bsv_checkpoint/bsv_checkpoint_bounds_test.c`: 453 of 453 lines, as `Read` numbered them (the last is blank).

## What I started with
- The global `~/.claude/CLAUDE.md`.
- The user's email address.
- Session-start notes about the Ants MCP tools and the know-how store.
- Environment details (working directory, platform, date).
- I had no memory index, git snapshot or prior reasoning about this code.

## Summary
A replay file holds saved snapshots of the emulated machine, called checkpoints. This code reads one from the file, checks that its stated sizes agree, unpacks it if it was compressed or stored as changes only, and keeps it ready to be restored. It reuses memory buffers so the game does not stutter. The test feeds damaged checkpoints to a copy of the same code to check that memory is not overrun or leaked.

## Findings

[Q3] MEDIUM `input/bsv/bsvmovie.c:683` — `if (handle->cur_save_size < size)` — Here `cur_save_size` is treated as the buffer's room, but line 804 sets it to the length of the state now held. Between the two, the statestream decoder reads it as the state length (line 2160) while it may still hold the previous, larger value. A stranger changing the allocation or the decoder would take one meaning and break the other. Fix: keep capacity and state length separate, or set the length before decoding and say which meaning applies at each point.
Cost: one edit — Searched: `cur_save_size` across the tree including hidden folders; it appears in code and tests, and I saw no spec among the matching files. The test copy and its `bsv_movie_t` stand-in must follow.

[Q5] MEDIUM `input/bsv/bsvmovie.c:671` — `bsv_movie_set_end();` — Some failures here end the movie (sizes disagree, out of memory, short payload). Others only return false: short size fields, failed decompression, unknown scheme, failed statestream decode, and a failed scratch allocation for the decoded data at 729/755. No comment gives the rule. The caller also has its own `end_movie` switch (line 1192), which these direct calls bypass. A stranger adding a failure path cannot tell whether to call it. Fix: state the rule in a comment, or leave ending the movie to the caller.
Cost: one edit for a comment. If the calls are moved to the caller, unsure: I did not search specs for `bsv_movie_set_end`, and the test checks `BSV_FLAG_MOVIE_END` at line 400.
Searched: read the callers at lines 379 and 1187, and `bsv_movie_scan_to`, which passes `end_movie` false.

[Q5] LOW `input/bsv/bsvmovie.c:676` — `|| ((checkpoint_behavior == REPLAY_CPBEHAVIOR_UPDATE)` — `UPDATE` skips a raw checkpoint but decodes a statestream one. The likely reason is that only statestream checkpoints add to the block indexes later ones depend on, but neither this code nor the enum (`input/input_driver.h:313`) says so. A stranger adding an encoding would not know whether it may be skipped. Fix: add a one-line comment giving that reason, once confirmed.
Cost: one edit (comment only; the test copy follows).

[Q4] LOW `samples/tasks/bsv_checkpoint/bsv_checkpoint_bounds_test.c:52` — `/* Production values from input/input_driver.h. */` — The comment sits over three enums. The behaviour enum is in the reverse order of production: the test has `DESERIALIZE=0, UPDATE, SKIP`, while `input_driver.h:313-316` has `SKIP, UPDATE, DESERIALIZE`. A stranger would trust the numbers when adding a case that depends on them, such as passing a raw integer or comparing order. Fix: put the stand-in enum in production order.
Cost: one edit (test-local; no ANCHORS entry).

[Q4] LOW `input/bsv/bsvmovie.c:720` — `compressed_data = NULL;` — This line, and `encoded_data = NULL` at 781, look like they hand over ownership to prevent a double free. Nothing at `exit` frees either pointer, and neither is read afterwards. A stranger would preserve or imitate a safeguard that does nothing. Fix: remove both assignments (and the `else` at 780).
Cost: one edit — Searched: `compressed_data` across the tree; I saw no spec among the matching files. The test copy must follow.

## Candidates dismissed
- `dup:3f3d73a77120`: I compared lines 612–815 with test lines 136–339 by eye and found no difference, so the copies have not diverged. The copy is deliberate; the test header (lines 36–39) and the CI workflow (around line 560) say it must follow. It is one production function plus one test copy.
- `function_sizes bsvmovie.c:631`: the function runs in a clear order (read sizes, check, skip, allocate, read, decompress, decode). Length alone is not a finding. The confusing part is `cur_save_size`, reported above.
- `function_sizes bounds_test.c:155`: this is the verbatim copy of the same function.

## Correctness leads
- `input/bsv/bsvmovie.c:788` — the statestream decode takes `state_size = cur_save_size` (line 2160) before line 804 updates it. After a larger checkpoint, a smaller one is decoded against the old, larger size; the checkpoint's own `size` is never compared. — Searched: `cur_save_size` in non-sample `.c`/`.h` files.
- `input/bsv/bsvmovie.c:804` — a successful raw load overwrites `cur_save` but leaves `cur_save_valid` as it was. If it was true, a later statestream decode (line 2316) may skip superblocks that `cur_save` no longer matches. — Searched: `cur_save_valid` in non-sample `.c`/`.h` files.
- `input/bsv/bsvmovie.c:671` — `bsv_movie_set_end()` fires even during a scan that passed `end_movie` false (`bsv_movie_scan_to`, line 90). — Searched: read that caller.
- `input/bsv/bsvmovie.c:729` — if the scratch allocation for decoded data fails, nothing is logged and the movie is not ended, unlike the out-of-memory path at 701. Decompression failures also log nothing here. — Searched: none.
- `input/bsv/bsvmovie.c:679` — the result of the skip seek is ignored, so a truncated skipped checkpoint returns success. A bounded `bsv_movie_skip_forward` exists and is used at line 1135. — Searched: read that call site.

## Not checked
- I did not build or run the test.
- I did not check whether real replay files can mix raw and statestream checkpoints, or change state size, which decides whether the first two leads can happen.
- I did not read the other test stand-ins (`bsv_statestream`, `bsv_replay_init`).
- I did not check `git log`.
