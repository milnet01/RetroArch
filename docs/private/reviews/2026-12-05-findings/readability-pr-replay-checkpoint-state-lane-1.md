## Files read
- `input/bsv/bsvmovie.c`: lines 636–841 (`bsv_movie_load_checkpoint`), read in full with `Read`. File total not counted.
- `samples/tasks/bsv_replay_init/bsv_replay_init_test.c`: `lane_checkpoint` (647–818) and `lane_statestream_cur_save` (1154–1205), read with `Read` as part of ranges 600–824 and 1120–1209. File total not counted.
- Outside the subject, to confirm findings: other passages of `bsvmovie.c`, the function copy in `bsv_checkpoint_bounds_test.c`, the test file's header comment, part of its `Makefile`, and part of `input/input_driver.h`.

## What I started with
- The global `~/.claude/CLAUDE.md`.
- A `userEmail` block.
- An environment description and today's date.
- Session-start notes about the Ants MCP tools and the know-how store.
- The `review-lane` instructions.

There was no git snapshot.

I used the brief's output order, which matches the lane file's: line ranges, then what I started with, then findings. I added no separate resolution beyond giving ranges instead of file totals.

## Summary
A replay file stores occasional snapshots of the game's state. This function reads one snapshot, checks that its stated sizes agree, then either skips it or unpacks it into the replay's "current state" memory, and can mark it ready to be restored. The first test function feeds it damaged, skipped and intact snapshots. The second checks that loading several snapshots one after another leaves no old data behind.

## Findings

[Q1] HIGH `input/bsv/bsvmovie.c:689` `handle->cur_save_size  = size;` — This grow-the-buffer step records the size before `malloc`, so a failed allocation leaves `cur_save` NULL with a non-zero size. The writer's copy (879–891) records the size only after a buffer exists, and its comment at 886–887 says it does so "as bsv_movie_load_checkpoint does", which is false. The legacy-frame copy (1180–1197) also sets 0 on failure. A stranger would trust that comment and assume "size non-zero means buffer present" holds here. — Fix: make this site set the size from the allocation result, as the other two do, or share one grow helper.
Cost: pinned: ANCHORS, the verbatim copy in `bsv_checkpoint_bounds_test.c` (it holds the same lines). No spec found; searched `*.md`, `*.txt` and `*.rst` for the function name.
Searched: `cur_save_size` across the tree.

[Q4] HIGH `samples/tasks/bsv_replay_init/bsv_replay_init_test.c:676-677` `/* A 16-byte state whose stored data really does decode to 4096:` — The case passes `size` 16, `encoded_size` 4096 and RAW encoding. The function rejects that at `bsvmovie.c:661-666` ("sizes do not agree") before any zstd decoding. The comment's "the decoded copy into cur_save is not in place" describes a path that is never reached. A stranger changing the decode step would believe an over-long decode is covered. The file's header comment ("one whose zstd-decoded length does") repeats the claim. — Fix: say this case is rejected by the size check, or change the fixture so it reaches the decoder.
Cost: unsure: rewording the comment is one edit, but whether any fixture can reach the intended path needs a test decision.

[Q4] MEDIUM `input/bsv/bsvmovie.c:835-836` `/* Every buffer here is cur_save or a scratch buffer, which the` — This is not true. At 724 `compressed_data` can be memory lent by the stream (`compressed_lent`, with `const` cast away), and in the uncompressed case `encoded_data` takes that same pointer. A stranger relying on this comment could write into or keep these pointers as if the handle owned them, and the memory may be a mapped file. — Fix: add "or bytes lent by the stream (read-only)" to the comment.
Cost: pinned: ANCHORS, the verbatim copy includes this comment.

[Q4] MEDIUM `input/bsv/bsvmovie.c:773-774` `/* TODO: figure out how to support in-place decompression to` — The TODO proposes decompressing in place inside the `compressed_data` buffer, to avoid "allocating a second buffer". That buffer can now be lent read-only stream memory (711–724), the second buffer is a reused scratch buffer, and a raw state already decodes straight into `cur_save`. A stranger acting on the TODO could write into the lent bytes. — Fix: delete the TODO, or restate it with the lent-buffer and reused-scratch constraints.
Cost: pinned: ANCHORS, the verbatim copy includes this comment.

[Q5] MEDIUM `input/bsv/bsvmovie.c:669-670` `|| ((checkpoint_behavior == REPLAY_CPBEHAVIOR_UPDATE)` — UPDATE skips a RAW checkpoint but decodes a statestream one, and no comment says why. The enum (`input_driver.h:313-316`) has no comments either. The reason appears to be that only statestream decoding changes the block indexes later checkpoints depend on. A stranger adding an encoding, or simplifying the condition, would not know which side it belongs on. — Fix: add a one-line comment saying what UPDATE must keep current and why RAW can be skipped.
Cost: pinned: ANCHORS, the verbatim copy holds these lines.
Searched: `REPLAY_CPBEHAVIOR_` in `*.c` and `*.h`, excluding `samples/`.

[Q3] LOW `input/bsv/bsvmovie.c:708` `compressed_data = handle->cur_save;` — In this branch `compressed_data` holds an uncompressed raw state, in the output buffer. With no compression it is then handed to `encoded_data` (746). A stranger would assume it is always a temporary compressed input that is safe to treat as such. — Fix: rename it to something like `stored_data` (the bytes as stored in the file).
Cost: pinned: ANCHORS, the verbatim copy.

[Q4] LOW `input/bsv/bsvmovie.c:808` `encoded_data = NULL;` — Neither this nor `compressed_data = NULL;` (747) has any later effect, since nothing at `exit` frees or reads them. `size = encoded_size;` (802) also reassigns a value already checked equal at 661–662. A stranger would look for cleanup that depends on these. [tool?: dead store] — Fix: remove the leftover assignments.
Cost: pinned: ANCHORS, the verbatim copy.

[Q1] LOW `samples/tasks/bsv_replay_init/bsv_replay_init_test.c:691-694` `intfstream_close(h->file);` — The same close, free and reopen-memory-stream sequence appears at 691, 717, 769, 841 and 1175. A change to how a handle's stream must be released would have to be made at each one. — Fix: extract one "point this handle at a new buffer" helper.
Cost: one edit. Searched: `intfstream_close(h->file);` in `samples/tasks/bsv_replay_init`, and the doc search above for the lane function names.

## Candidates dismissed
None were supplied.

## Correctness leads
- `input/bsv/bsvmovie.c:687-699`: after a failed `malloc`, `cur_save_size` stays at `size` with `cur_save` NULL. The bounds test's header says it checks that the size never claims more than the buffer holds. Searched: `cur_save_size`.
- `samples/tasks/bsv_replay_init/bsv_replay_init_test.c:690-699`: the "decodes past its state" case fails at the size check, so its assertions pass without running the decoder. Searched: none; read against `bsvmovie.c:659-667`.

## Not checked
- I did not build or run anything.
- I did not compare the bounds-test copy with the original line by line by tool. I read both and noticed no difference in the function body.
- I did not read what `intfstream_view` does, so I made no finding on the seek-back at 720–721.
- I did not read `bsv_movie_read_deduped_state` beyond its opening lines, or the test helpers `statestream_handle` and `load_statestream`.
- The spec search covered `*.md`, `*.txt` and `*.rst` only, and skipped hidden folders.
