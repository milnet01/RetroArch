# CLAUDE.md

RetroArch-specific guidance on top of `~/.claude/CLAUDE.md`. Two deliberate overrides: global rule 14a (under "Fork document locations") and `/mnt/Games/CLAUDE.md` (under "Citation form").

RetroArch is the libretro reference frontend: mostly C, ported to dozens of platforms (consoles, handhelds, mobile, web). Portability drives the coding rules below.

## Build

`./configure` (hand-rolled `qb/` scripts → `config.h`, `config.mk`; no autoconf or CMake), then `make -j4` (never `-j$(nproc)`: RAM is short). `make V=1 DEBUG=1` for a verbose `-O0 -g` build. Platform Makefiles are `Makefile.<platform>`; most include `Makefile.common`, whose `HAVE_*` conditionals form the source list. `Makefile.local` is a personal override; never commit it.

Adding or renaming a source file needs a griffin step, and the macOS bundle, ANGLE and Qt builds have their own switches: read `docs/private/codebase-guide.md` § Build variants first.

## Tests

No integration test runner. What exists:

- **libretro-common unit tests**: `cd libretro-common && make -f Makefile.test` (needs `libcheck`; ASan+UBSan+gcov). New tests go under `libretro-common/test/<area>/`, wired into `libretro-common/Makefile.test`.
- **Replay input tests**: `tests-other/*.ratst`, replayed by RetroArch itself; build flag in the `HAVE_TEST_DRIVERS` block of `Makefile.common`. Not wired into CI here.
- **Manual**: run with `-v` and reproduce.

Test first (`testing.md` §1) here means: a failing libcheck test for a libretro-common bug; for a runtime or input bug, try a `.ratst` replay before patching.

## Architecture

Driver pattern, singleton state, main loop, the file set a new setting needs, menu and tasks: `docs/private/codebase-guide.md` § Architecture. Read it before adding a driver, setting or task, or touching shared state.

`libretro-common/` and `deps/` are **vendored**: no local-only changes. Patch upstream and re-vendor, or the next sync clobbers it. The libretro API: `libretro-common/include/libretro.h`.

## Coding rules (non-obvious)

From `CODING-GUIDELINES`, `CONTRIBUTING.md` and console constraints; compilers don't catch all of them.

- **C89 + ISO C++ compatible**: no declaration after a statement, no `for (int i = ...)`, no VLAs, no `//`-only comments (they break Xbox 360 / old MSVC). Declare at the top of a block. A deliberate exception to `coding.md` §1.5's current-idioms rule.
- **Allman braces**; no braces around a single statement unless it is a multi-line macro. `for (;;)`, not `while (true)`.
- **No one-line getters/setters**: use the field. Call overhead matters on PSP/3DS/Wii.
- **Sort struct members by alignment** (`long double`, `double`, `int64_t`, pointer, `size_t`, `int`, `int16_t`, `char`, `bool`); keep a pointer next to its `_len`.
- **Small stacks** (down to 128 KB): no `char path[PATH_MAX_LENGTH]` locals deep in call chains; use the caller's buffer or one allocation.
- `-Wall -Wsign-compare` clean; `MISSING_DECLS=1` gives `-Werror=missing-declarations`.
- Gate each new feature behind a `HAVE_*` macro from `config.h`.
- Update copyright headers in a file you substantially modify; add yourself to `AUTHORS.h` for significant work.

## Versioning & release notes

- Version bumps and their lockstep files: `docs/private/codebase-guide.md` § Versioning & release notes.
- User-visible changes: `CHANGES.md` under `# Future`.
- Fork-only audit/refactor work: `docs/private/ROADMAP.md`, never `CHANGES.md`.

## Fork document locations (override of global rule 14a)

- Specs, design documents and ADRs: `docs/private/specs/YYYY-MM-DD-<slug>.md`.
- Build plans, including `write-spec --plan` output: `docs/private/plans/YYYY-MM-DD-<slug>.md`.
- Review loop logs: `docs/private/reviews/YYYY-MM-DD-<slug>-loop-log.md` (`…-plan-loop-log.md` for a plan). The roadmap id goes in the title line.

Not `docs/specs/`, `docs/plans/`, `docs/reviews/` or `docs/design.md`. Why: this fork re-syncs a tree we don't own, so every fork document lives under `docs/private/` to avoid upstream collisions; and existing citations use the date names. `write-spec` reads this override and is still how specs and plans are written. It changes locations and filenames only: rule 14's gate, trigger, cap and records are untouched, and `docs/private/standards/README.md` § Precedence says nothing here displaces a global rule. A session following it says so.

## Citation form (override of `/mnt/Games/CLAUDE.md`)

New text uses names, not counts, line numbers or sizes, with two exceptions:

- A structured datum in a table cell, such as the `Sites` count in the ROADMAP's bundle table.
- A dated record written once (a closed roadmap entry, a commit body, a review loop log) keeps its line numbers: they stay true of its date.

## Fork workflow

Two local branches, plus upstream-PR branches:

- **`local/audit-2026-04`** (this checkout): roadmap and docs — `docs/private/ROADMAP.md`, `AUDIT-POLICY.md`, `specs/`, `plans/`, `audit/`. Review and audit fold-in commits land here.
- **`local/fixes-2026-09`**: source fixes, worktree `/mnt/Games/Scripts/Linux/ra-fixes` (recreate with `git worktree add /mnt/Games/Scripts/Linux/ra-fixes local/fixes-2026-09`, never under `/tmp`). Fix bundles commit here; builds run here.
- **`pr/*`**: cut from upstream `master`, worktree `/mnt/Games/Scripts/Linux/ra-pr`, pushed only to open upstream PRs; libretro's CI checks them.

**Push gate.** `local-CI.sh` runs from the ra-fixes pre-push hook on every push from that worktree. Pushes from the docs branch or `ra-pr` report "NO LOCAL GATE"; that is expected. Fork GitHub workflows mostly trigger on `master` only; run one on a `local/*` branch with `gh workflow run <file> --ref <branch>` (a workflow missing from the default branch returns HTTP 404). The worktrees share one git config: never set `ants.gate.command` repo-wide.

**Never commit to a branch while its push is gating**: the hook aborts if the branch moved, wasting the whole run.

**Website dashboard** watches `local/fixes-2026-09` by name (`pushBranch` in the ants-projects-hub-website repo's `src/projects.json`). If that branch is renamed or replaced, tell the `ants-projects-hub-website` session.

**Roadmap.** "Fold in" or "log a bundle" means `roadmap_log` on the audit branch: the store is the source of truth and the file is rendered from it. Bundle commits cross-reference each other by SHA there. Fixing a finding means the ra-fixes worktree.

**Before fixing a finding**, fetch `upstream` and look for the same fix on `upstream/master` (some are our merged PRs). Carry it with `git cherry-pick -x` and name the upstream commit in the body.

**Audit tooling.** `docs/private/audit/aggregate.py` drives `last_audit_summary` / `audit_run`; `.cppcheck-suppress.txt` holds the suppressions it respects; the false-positive contract is in `docs/private/AUDIT-POLICY.md`.
