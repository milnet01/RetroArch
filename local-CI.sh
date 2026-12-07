#!/usr/bin/env bash
#
# local-CI.sh — reproduce the project's Linux GitHub-Actions CI jobs locally,
#               before pushing, so a red X is caught on this machine first.
#
# WHY THIS EXISTS
#   Most of the fork's workflow files target platforms (3DS, PS2, PSP, Android,
#   MSVC, Wii, webOS, …) whose SDKs/cross-toolchains are not present on a
#   desktop Linux host, so they cannot be reproduced here. This script runs the
#   Linux jobs that gate this fork's Linux-desktop source work on every push,
#   and through act the jobs tools/ci_local.py says cover the commits not yet
#   pushed: those naming a changed file, and the tree-wide checks. The other
#   Linux workflows run on request through act (--all). --list names every
#   workflow, and every job of a workflow run here, in one of those sets or the
#   GitHub-only skip list; one in none fails the run.
#
# FIDELITY (what "matches the GitHub CI run" means here)
#   Most jobs run the workflow's own steps: the job's `run:` blocks are read
#   from the workflow file at the ref under test and run in order, each in its
#   own shell, stopping at the first that fails (run_workflow_job). Nothing is
#   copied, so a step added to the workflow runs here too. Left out: `uses:`
#   steps (checkout, cache) and the steps that install packages with sudo —
#   this host's packages stand in for the runner's. A default run also leaves
#   out the wall-clock steps in TIMING_STEPS unless the push changes a file
#   their test builds, and runs them after waiting for a quiet machine. Every
#   run leaves out the steps in HOST_SKIP_STEPS, each with its reason, and
#   passes a step whose only failures are the checks HOST_KNOWN_FAILS names,
#   saying so. The
#   steps get ccache, as the workflows' "Enable ccache" step gives them on
#   GitHub, from a cache of their own under the trees' directory (below). A
#   job using a workflow feature the runner does not honour (a template
#   expression, GITHUB_ENV, an `if:` or matrix outside the forms
#   workflow_tool names) is refused rather than run differently. A step's
#   `wine` runs its Windows program on the Windows machine over ssh, not
#   under Wine here (WINE_MODE, below).
#
#   linux-i686 runs Linux.yml's steps in the same container image CI uses.
#   The rest run natively with this host's toolchain, so `./configure` can
#   detect a different HAVE_* feature set from CI's ubuntu runner. Two jobs
#   are hand-written, each for a stated reason at its body: c89 (host headers
#   newer than CI's) and headless-i686 (borrows the i686 image).
#
#   Each job builds from `git archive` of the target ref into a throwaway directory
#   (or, for container jobs, piped straight into the container). Your working tree
#   and its incremental build are never touched — no `make clean` runs in-place.
#
#   Jobs run one at a time. Inside a job, make runs $LOCAL_CI_JOBS jobs at
#   once (default 4, to bound RAM on this machine): `nproc` and `getconf
#   _NPROCESSORS_ONLN` report that number to every step, native, container
#   or act, so a workflow's `make -j$(nproc)` keeps to it. The exception is
#   LANE_WORKFLOWS, compile-only act jobs: $LOCAL_CI_LANES of them (default
#   2) run at once, each told its share of that number.
#
#   Build trees and logs go under $LOCAL_CI_TMPDIR, else the git config
#   ants.localci.tmpdir, else ~/.cache/local-ci; on disk, since /tmp is tmpfs
#   here and a build tree there is held in RAM. Prefer the git config: cc-job
#   starts a job with a clean environment, so the variable set on its command
#   line does not arrive. The build trees are removed when the run ends; a
#   failed run keeps its logs. Container images and act's volumes stay in
#   podman's own storage, wherever this points.
#
#   A job that already passed with the same inputs is not run again: the
#   tree, this script, the host's packages and the container images are
#   among them (pass_key). Its pass is reused, and the summary says when it
#   passed. A default run reuses; LOCAL_CI_REUSE=1 makes a run naming its
#   jobs reuse too, and LOCAL_CI_REUSE=0 or --pull runs every job. A
#   failure is never reused.
#
# USAGE
#   ./local-CI.sh                 # run every runnable Linux job against HEAD,
#                                 # and the act jobs covering unpushed commits
#   ./local-CI.sh --list-changed  # print those act jobs, without running them
#   ./local-CI.sh c89 linux-i686  # run only the named jobs
#   ./local-CI.sh --worktree      # validate uncommitted (tracked) changes, not HEAD
#   ./local-CI.sh --all           # also run every on-request Linux workflow via act
#   ./local-CI.sh act:Linux-asan-ubsan.yml  # run one workflow file via act
#   ./local-CI.sh --list          # list jobs, the act set, the GitHub-only set, and
#                                 # any workflow in none of them (exits 1 if so)
#   ./local-CI.sh --pull          # force-refresh the i686 container image first
#   ./local-CI.sh --no-container  # skip the podman jobs (native jobs only)
#
# Exit status is non-zero if any run job fails.

set -uo pipefail

# ---- config ---------------------------------------------------------------

# The image CI's Linux.yml (CI Linux (i686)) job runs in via container.image.
# Only that ONE workflow uses it; the headless job runs natively on ubuntu-latest
# (we reuse this image for headless locally — see job_headless_i686). Docker Hub,
# addressed for podman.
IMG_I686="docker.io/reallibretroretroarch/libretro-build-i386-ubuntu:xenial-gcc9"

# Environment alignment for the NATIVE c89 job.
#   CI's retroarch.yml runner installs a FIXED apt set; a lib this host has but
#   that set lacks would make ./configure enable a feature CI never compiles,
#   producing errors CI never sees (false failures). Each flag here forces the
#   same effective feature set as CI's runner, so the c89 job reproduces CI —
#   not this host's superset. Revisit when CI's apt list changes.
#     --disable-pipewire : retroarch.yml installs no libpipewire-0.3-dev, so CI
#                          builds with HAVE_PIPEWIRE=0. (openSUSE ships it, and
#                          the pipewire/spa system headers are not C89-clean.)
#     --disable-sdl3     : retroarch.yml installs libsdl2-dev, not SDL3, so CI
#                          never compiles input/drivers_joypad/sdl3_joypad.c.
#                          (openSUSE ships SDL3, and that upstream file is not
#                          C89-clean.)
C89_ALIGN=(--disable-pipewire --disable-sdl3)

ROOT="$(git rev-parse --show-toplevel 2>/dev/null)" || {
    echo "local-CI.sh: not inside a git repository" >&2; exit 2; }

# Jobs that exist on CI but need an SDK/toolchain not installable on a Linux
# desktop — printed by --list so their absence is explicit, never silent.
GITHUB_ONLY=(
    "CI 3DS (3DS.yml)"                         "CI Android (Android.yml)"
    "CI DOS/DJGPP (DOS-DJGPP.yml)"             "CI Emscripten (Emscripten.yml)"
    "CI GameCube (GameCube.yml)"               "CI iOS (iOS.yml)"
    "CI macOS (MacOS.yml)"                     "CI Miyoo (Miyoo.yml)"
    "CI Windows (MSVC) (MSVC.yml)"             "CI MSYS2 (MSYS2.yml)"
    "CI PS2 (PS2.yml)"                         "CI PS3/PSL1GHT (PS3-PSL1GHT.yml)"
    "CI PS2 runtime, Play! AutoTest (PS2-runtime.yml)"
    "CI PS4/ORBIS (PS4-ORBIS.yml)"             "CI PSP (PSP.yml)"
    "CI PSVita (PSVita.yml)"                   "CI RetroFW MIPS32 (RetroFW.yml)"
    "CI RS90 (RS90.yml)"                       "CI Switch/libnx (Switch-libnx.yml)"
    "CI webOS (webOS.yml)"                     "CI WiiU (WiiU.yml)"
    "CI Wii (Wii.yml)"                         "CI Windows ARM64 (MSVC) (Windows-ARM64.yml)"
    "CI Windows i686 (MXE) (Windows-i686-MXE.yml)" "CI Windows x64 (MXE) (Windows-x64-MXE.yml)"
    "Source Release (SourceRelease.yml)"       "Crowdin sync (crowdin*.yml)"
    "CI Apple (Apple.yml)"                     "CI macOS PPC cross (MacOS-PPC-Cross.yml)"
    "CI Windows memmap area (Windows-memmap-area.yml)"
    "CI FreeBSD (FreeBSD.yml)"
    "CI iOS legacy (iOS-Legacy.yml)"            "CI Linux aarch64, Arm runner (Linux-aarch64.yml)"
    "CI macOS task queue (MacOS-task-queue-samples.yml)"
    "CI macOS VideoToolbox (MacOS-videotoolbox-encode.yml)"
    "CI macOS VideoToolbox HEVC (MacOS-videotoolbox-hevc.yml)"
    "Actions cache upkeep (Prune-caches.yml)"
    "CI macOS core signatures (MacOS-core-signatures.yml)"
    "CI Switch 2/libounce (Switch2-libounce.yml)"
)

# Every runnable Linux job, in CI-cost order (native first, containers last).
ALL_JOBS=(c89 samples-tasks samples-tasks-http common-samples-codecs
          common-samples-formats common-samples-core config-fuzz
          linux-i686 headless-i686)

# The workflow job each of ALL_JOBS runs, as <workflow>:<job>.
declare -A JOB_SOURCE=(
    [c89]=retroarch.yml:linux-c89
    [samples-tasks]=Linux-samples-tasks.yml:samples-tasks
    [samples-tasks-http]=Linux-samples-tasks.yml:samples-tasks-http
    [common-samples-codecs]=Linux-libretro-common-samples.yml:samples
    [common-samples-formats]=Linux-libretro-common-samples.yml:samples
    [common-samples-core]=Linux-libretro-common-samples.yml:samples
    [config-fuzz]=Linux-libretro-common-samples.yml:config-file-fuzz-smoke
    [linux-i686]=Linux.yml:build
    [headless-i686]=Linux-Headless.yml:linux-nomenu
)

# The matrix value a job of ALL_JOBS runs its workflow job with.
declare -A JOB_MATRIX=(
    [common-samples-codecs]=group=codecs
    [common-samples-formats]=group=formats
    [common-samples-core]=group=core
)

# Jobs in those same workflows that need a toolchain this host lacks.
GITHUB_ONLY_JOBS=(
    "Linux-libretro-common-samples.yml:emscripten-memmap (emsdk)"
    "Linux-libretro-common-samples.yml:retro-atomic-cross (cross compilers, qemu-user)"
    "Linux-libretro-common-samples.yml:crc32-cross (cross compilers, qemu-user)"
    "Linux-libretro-common-samples.yml:task-queue-mingw (mingw, wine)"
)

# Linux workflows run through act, whole, in a container. Too slow and
# RAM-hungry for every push (the sanitizer builds, the Vulkan checks), so
# they run on request: `--all`, or by name as act:<file>. A workflow with a
# Windows or macOS job as well runs its ubuntu jobs only; act skips the
# other platforms.
ACT_WORKFLOWS=(
    Compile-Matrix.yml Cross-libc-vfs-samples.yml Ctx-Presentable-Check.yml
    Extern-C-Prototype-Check.yml
    Linux-asan-ubsan.yml Linux-audio-transport.yml Linux-autoconf-tests.yml
    Linux-driver-vtables.yml Linux-filter-plugins.yml Linux-frontend-overhead.yml
    Linux-gl1-upload.yml Linux-library-net-backends.yml
    Linux-libretro-common-tests.yml Linux-libretro-db-samples.yml
    Linux-menu-harness.yml Linux-network-clients.yml Linux-no-pkg-config.yml
    Linux-overlay-on-screen.yml Linux-pace-shadow.yml Linux-qt-companion.yml
    Linux-samples-audio.yml Linux-samples-cores.yml Linux-samples-formats.yml
    Linux-samples-gfx.yml Linux-samples-input.yml Linux-samples-network.yml
    Linux-samples-record.yml Linux-samples-settings.yml Linux-samples-unclaimed.yml
    Linux-state-runahead-tests.yml Linux-tsan-harness.yml Linux-tsan-threaded-video.yml
    Linux-vulkan-validation.yml Msg-Hash-Packed-Check.yml Overlap-Copy-Check.yml
    procbarrier-tiers.yml Removed-Member-Check.yml RGUI-Pixel-Format-Check.yml
    Auto-state-load.yml CI-Local-Runner.yml Linux-cdfs-io.yml Linux-dvd-blocks.yml
    Linux-egl-hw-core.yml Linux-griffin.yml Linux-mcp-stdio.yml Linux-menu-media.yml
    Linux-msvc6-standin.yml Linux-netplay-e2e.yml Linux-openxr-input.yml
    Linux-qnx-standin.yml Linux-tsan-samples.yml Linux-vulkan-resize.yml
    Linux-wayland-input.yml Linux-webm-player.yml Samples-Objdir-Check.yml
    Windows-wine-input.yml Windows-wine-menu.yml Windows-wine-views.yml
    Linux-core-signatures.yml Linux-glcore-glsl.yml Linux-shader-validation.yml
    mdns.yml Savestate-lifetime.yml Win-Macro-Names-Check.yml
)
# Most act jobs a default run adds for unpushed commits, Windows-wine-* never
# among them (see the selection loop). A common source can
# select dozens, about 10 minutes each at worst; those over the limit show as
# SKIP in the summary. 0 means no limit. The figure is a judgement.
CHANGED_MAX="${LOCAL_CI_CHANGED_MAX:-20}"
ACT_BIN="${ACT_BIN:-$HOME/.local/bin/act}"
# act's own picker offers this image for ubuntu-latest. GitHub's ubuntu-latest
# is now 26.04; see GNU make below for the one gap that has failed a job.
ACT_IMAGE="catthehacker/ubuntu:act-24.04"
JOBS="${LOCAL_CI_JOBS:-4}"
# act runs ACT_IMAGE with these changes, built once as a local image whose
# tag is a hash of its recipe (act_image), so a changed recipe rebuilds it:
#   /var/run is a real directory. In ACT_IMAGE it links to /run, and podman
#   refuses to copy an action into /var/run/act through the link ("statat
#   var/run/act: path escapes from parent"), so every `uses:` step failed.
#   nproc and getconf are the CPU shims below, so steps build at -j$JOBS.
#   git trusts the checkout, whose owner differs inside the container, as
#   actions/checkout arranges on GitHub; a step's `git diff` needs it.
#   The package lists are filled and ccache installed, as on GitHub's
#   runner image: the workflows' "Enable ccache" step installs it with no
#   `apt-get update` first. libjson-perl too: vkd3d's configure needs it in
#   the Windows-wine workflows, which do not install it and rely on the runner.
#   GNU make is 4.4.1, built from source into /usr/local, as on GitHub's
#   26.04 runner. 24.04's make 4.3 tries a directory on PATH as a command,
#   and setup-emsdk puts emsdk's folder, holding a node/ directory, first:
#   every recipe running node failed with "node: Permission denied" (RETR-0086).
#   dpkg never unpacks samba-tool, so local_ad_dc_test.sh takes its own "skip: no
#   samba AD DC". Samba gives domain files IDs from 3000000 and a rootless
#   container maps 65536 (/etc/subuid), so the chown fails and provisioning
#   panics. That Kerberos lane is covered on GitHub only. dpkg never unpacks
#   ganesha.nfsd either, so local_ganesha_test.sh takes its "skip: nfs-ganesha
#   not installed": overlayfs gives it no file handles ("Could not get handle
#   ... Operation not supported"), and on a tmpfs, even with SYS_ADMIN and
#   DAC_READ_SEARCH, a client's create is refused. NFSv4 is GitHub only too.
#   clang and its sanitizer libraries, which GitHub's runner image has and
#   some steps call by name.
#   dpkg skips its syncs: on this overlay a workflow's 10-minute install step
#   otherwise runs out of time. libLLVM's own leak, reached through the Vulkan
#   validation layer, is suppressed (see LSAN_OPTIONS in job_act).
#   Every package the act-run jobs name in APT_PKGS is installed, after the
#   dpkg rules above, so apt-install.sh finds them present and each job skips
#   minutes of unpacking (`tools/ci_local.py apt-pkgs`, read from the commit
#   under test). The list is in the recipe, so a changed list rebuilds it.
#   That step refreshes the package lists itself: the earlier step's layer is
#   cached, and its lists name versions the archive may since have dropped.
#   ACT_IMAGE_LEAVE_OUT is not pre-installed: a job that does not ask for a
#   package must not find it. The 32-bit MinGW compiler is the case met: with
#   it present, samples/frontend/win32_nvda runs its x86 leg instead of
#   skipping it, and this Wine runs no 32-bit program. The jobs asking for
#   these install them as before; the build fails if the compiler gets in.
ACT_IMAGE_LEAVE_OUT="gcc-mingw-w64-i686 g++-mingw-w64-i686 mingw-w64"
ACT_RUN_IMAGE=""

# workflow_tool jobs <workflow>
#   Print the workflow's job ids, one per line.
# workflow_tool steps <workflow> <job> <outdir> [<container image>]
#   Write the job's runnable steps to <outdir> as NN.sh, in order: each
#   enters the step's working directory, exports its env and runs its `run:`
#   block (NN.body) in the shell a runner would use. `uses:` steps are left
#   out; so are steps that install packages with sudo, and "Enable ccache",
#   whose `ccache -M` would set this machine's real cache size; both named on
#   stdout. WF_MATRIX=<key>=<value> picks one value of a job's matrix.
#   WF_SKIP_STEPS lists step names to leave out, one per line, each named on
#   stdout; the push gate fills it (timing_skips). WF_HOST_SKIPS lists
#   "<step name><TAB><reason>" lines (HOST_SKIP_STEPS), left out the same
#   way with the reason printed. A job
#   or step using a feature this does not honour is refused with a reason,
#   so the job fails instead of running something other than the workflow. A
#   job with a container is refused unless its image is the one passed.
workflow_tool() {
    python3 -I - "$@" <<'PY'
import os, re, shlex, sys, yaml

cmd, wf = sys.argv[1], sys.argv[2]
with open(wf) as f:
    d = yaml.safe_load(f)
if cmd == "jobs":
    print("\n".join(d["jobs"]))
    sys.exit(0)

job, out = sys.argv[3], sys.argv[4]
image = sys.argv[5] if len(sys.argv) > 5 else None
j = d["jobs"][job]

def refuse(why):
    sys.exit("%s:%s: %s, which the step runner does not honour"
             % (os.path.basename(wf), job, why))

for k in ("defaults", "if", "services", "continue-on-error"):
    if j.get(k) or (k == "defaults" and d.get(k)):
        refuse("it uses " + k)
matrix = {}
if j.get("strategy"):
    m = os.environ.get("WF_MATRIX", "").partition("=")
    if m[2] not in (j["strategy"].get("matrix") or {}).get(m[0], []):
        refuse("it uses strategy with no matching WF_MATRIX")
    matrix[m[0]] = m[2]
def expand(v):                       # ${{ matrix.<key> }} in a job's env
    return re.sub(r"\$\{\{ *matrix\.(\w+) *\}\}",
                  lambda g: matrix.get(g.group(1), g.group(0)), str(v))
def runs(cond):                      # a step's if:, in the forms workflows use
    if re.fullmatch(r"\$\{\{ *!cancelled\(\) *\}\}", cond):
        return True                  # nothing here cancels a job
    g = re.fullmatch(r"matrix\.(\w+) == '([^']*)'", cond)
    if not g or g.group(1) not in matrix:
        refuse("a step uses if: " + cond)
    return matrix[g.group(1)] == g.group(2)
def hub(i):                          # Docker Hub's name with or without docker.io/
    return i[len("docker.io/"):] if i and i.startswith("docker.io/") else i
c = j.get("container")
c = c.get("image") if isinstance(c, dict) else c
if hub(c) != hub(image):
    refuse("its container is %s where the caller expects %s"
           % (c or "none", image or "none"))

env0 = dict(d.get("env") or {})
env0.update({k: expand(v) for k, v in (j.get("env") or {}).items()})
known = {"name", "id", "if", "run", "shell", "working-directory", "env", "timeout-minutes"}
os.makedirs(out)
n = 0
for s in j["steps"]:
    if "uses" in s:
        continue
    if "if" in s and not runs(str(s["if"])):
        continue
    name = s.get("name") or s["run"].splitlines()[0]
    if name == "Enable ccache":
        print("skipped, sets the machine's ccache size:", name)
        continue
    # CI's own upkeep: Ubuntu packages, its linker and cache statistics
    if name in ("Apt cache key", "Install dependencies", "Link with lld",
                "ccache statistics"):
        continue
    if "sudo " in s["run"]:
        print("skipped, installs packages:", name)
        continue
    host = dict(l.split("\t", 1) for l in
                os.environ.get("WF_HOST_SKIPS", "").split("\n") if "\t" in l)
    if name in host:
        print("SKIPPED, host mismatch (" + host[name] + "):", name)
        continue
    if name in os.environ.get("WF_SKIP_STEPS", "").split("\n"):
        print("SKIPPED, wall-clock check, the push changes nothing it builds:", name)
        continue
    env = dict(env0)
    env.update(s.get("env") or {})
    wd = s.get("working-directory", ".")
    if set(s) - known:
        refuse("step '%s' uses %s" % (name, ", ".join(sorted(set(s) - known))))
    if s.get("shell", "bash") != "bash":
        refuse("step '%s' uses shell %s" % (name, s["shell"]))
    if "${{" in s["run"] + wd + str(env):
        refuse("step '%s' uses a template expression" % name)
    for v in ("GITHUB_ENV", "GITHUB_PATH", "GITHUB_OUTPUT"):
        if v in s["run"]:
            refuse("step '%s' writes %s" % (name, v))
    shell = ("bash --noprofile --norc -eo pipefail" if s.get("shell") == "bash"
             else "bash -e")
    if s.get("timeout-minutes"):
        shell = "timeout %sm %s" % (s["timeout-minutes"], shell)
    n += 1
    with open(os.path.join(out, "%02d.body" % n), "w") as f:
        f.write(s["run"])
    with open(os.path.join(out, "%02d.sh" % n), "w") as f:
        f.write("# %s\n" % name)
        f.write("cd %s || exit 1\n" % shlex.quote(wd))
        for k, v in env.items():
            f.write("export %s=%s\n" % (k, shlex.quote(str(v))))
        f.write('exec %s "${0%%/*}/%02d.body"\n' % (shell, n))
if n == 0:
    refuse("it has no runnable step")
PY
}

# unclassified_workflows : print every workflow file in none of the lists
# above, and every job of a workflow JOB_SOURCE runs from that is neither
# run nor in GITHUB_ONLY_JOBS. An upstream sync that adds a workflow or a
# job shows up here instead of being silently uncovered.
unclassified_workflows() {
    local f b g known jobs j src
    for f in "$ROOT"/.github/workflows/*.yml "$ROOT"/.github/workflows/*.yaml; do
        [ -e "$f" ] || continue          # an unmatched glob stays literal
        b="${f##*/}"; known=0
        for src in "${JOB_SOURCE[@]}"; do
            [ "$b" = "${src%%:*}" ] && { known=2; break; }
        done
        if [ "$known" -eq 0 ]; then
            for g in "${ACT_WORKFLOWS[@]}"; do
                [ "$b" = "$g" ] && { known=1; break; }
            done
        fi
        if [ "$known" -eq 0 ]; then
            for g in "${GITHUB_ONLY[@]}"; do
                g="${g##*(}"; g="${g%)}"
                # shellcheck disable=SC2053  # $g may be a glob (crowdin*.yml)
                [[ "$b" == $g ]] && { known=1; break; }
            done
        fi
        [ "$known" -eq 0 ] && echo "$b"
        [ "$known" -eq 2 ] || continue
        jobs="$(workflow_tool jobs "$f")" || { echo "$b (jobs unreadable)"; continue; }
        for j in $jobs; do
            for src in "${JOB_SOURCE[@]}" "${GITHUB_ONLY_JOBS[@]%% *}"; do
                [ "$src" = "$b:$j" ] && continue 2
            done
            echo "$b:$j"
        done
    done
}

# push_base : print the git log exclusion marking what is already pushed.
# The pre-push hook gates in a detached worktree, where @{upstream} does not
# resolve, so its ANTS_PUSH_REFS line for this commit comes first. A new branch
# has an all-zero old value there, and that or a by-hand detached run falls
# through to --remotes: everything on no remote is unpushed.
push_base() {
    local head sha old
    head="$(git -C "$ROOT" rev-parse HEAD)"
    while read -r _ sha _ old; do
        [ "$(git -C "$ROOT" rev-parse -q --verify "$sha^{commit}")" = "$head" ] || continue
        git -C "$ROOT" cat-file -e "$old^{commit}" 2>/dev/null && { echo "$old"; return; }
    done <<<"${ANTS_PUSH_REFS:-}"
    git -C "$ROOT" rev-parse -q --verify '@{upstream}' || echo "--remotes"
}

# unpushed_files : print each file the commits not yet pushed change, and
# under --worktree the uncommitted edits too, one per line. Commits upstream
# already has do not count: what a merge brings has had upstream's CI, and
# ANTS_PUSH_CHANGED is not used because it lists those files.
unpushed_files() {
    { git -C "$ROOT" log --no-merges --format= --name-only HEAD --not "$(push_base)" --remotes=upstream
      [ "$REF" = worktree ] && git -C "$ROOT" diff --name-only HEAD "$ARCHIVE_REF"
    } | sort -u | sed '/^$/d'
}

# changed_jobs : print act:<workflow>:<job> for each job tools/ci_local.py
# says covers the commits not yet pushed, naming a changed file first, then
# the tree-wide checks; its full-tree builds are not taken, as the default jobs
# stand in for them. A job not runnable here goes to stderr.
changed_jobs() {
    local files out wf job j
    files="$(unpushed_files)"
    [ -n "$files" ] || return 0
    # shellcheck disable=SC2086  # one path per word; none holds a space that
    # matters here, since a path ci_local.py cannot match selects nothing
    out="$(python3 "$ROOT/tools/ci_local.py" which $files)" || {
        echo "tools/ci_local.py which failed" >&2; return 1; }
    while read -r wf job; do
        for j in "${JOB_SOURCE[@]}"; do
            [ "$j" = "$wf:$job" ] && continue 2      # a default job already
        done
        for j in "${ACT_WORKFLOWS[@]}"; do
            [ "$j" = "$wf" ] && { echo "act:$wf:$job"; continue 2; }
        done
        echo "not runnable here: $wf:$job" >&2
    done < <(printf '%s\n' "$out" | awk '
        /^Jobs that name|^Tree-wide/ { take = 1; next }
        /^Full-tree|^Run one with/   { take = 0; next }
        take && $2 == "--job" && $NF == "Linux" { print $1, $3 }' | awk '!seen[$0]++')
}

# ---- arg parsing ----------------------------------------------------------

REF="HEAD"
DO_PULL=0
NO_CONTAINER=0
LIST_CHANGED=0
declare -a SELECTED=()

while [ $# -gt 0 ]; do
    case "$1" in
        --list)
            echo "Runnable Linux jobs (this host), and the workflow job each runs:"
            for j in "${ALL_JOBS[@]}"; do printf '  %-20s %s\n' "$j" "${JOB_SOURCE[$j]}"; done
            echo
            echo "On-request Linux workflows (act; --all, or by name — not run by default):"
            for a in "${ACT_WORKFLOWS[@]}"; do echo "  act:$a"; done
            echo
            echo "GitHub-only (SDK/toolchain not available locally — not run):"
            for g in "${GITHUB_ONLY[@]}" "${GITHUB_ONLY_JOBS[@]}"; do echo "  $g"; done
            u="$(unclassified_workflows)"
            if [ -n "$u" ]; then
                echo
                echo "UNCLASSIFIED workflows and jobs (in no list above — classify them in local-CI.sh):"
                printf '%s\n' "$u" | sed 's/^/  /'
                exit 1
            fi
            exit 0 ;;
        --list-changed) LIST_CHANGED=1; shift ;;
        --all)        SELECTED+=("${ALL_JOBS[@]}"); for a in "${ACT_WORKFLOWS[@]}"; do SELECTED+=("act:$a"); done; shift ;;
        --worktree)   REF="worktree"; shift ;;
        --pull)       DO_PULL=1; shift ;;
        --no-container) NO_CONTAINER=1; shift ;;
        -h|--help)
            sed -n '2,/^set -uo/p' "$0" | sed '$d'; exit 0 ;;
        --*) echo "local-CI.sh: unknown flag $1" >&2; exit 2 ;;
        *)   SELECTED+=("$1"); shift ;;
    esac
done

DEFAULT_RUN=0
if [ ${#SELECTED[@]} -eq 0 ]; then
    DEFAULT_RUN=1
    SELECTED=("${ALL_JOBS[@]}")
fi

# Resolve the ref to archive. --worktree captures uncommitted *tracked* edits
# (untracked files are excluded, exactly like CI's checkout of a pushed commit).
ARCHIVE_REF="$REF"
if [ "$REF" = "worktree" ]; then
    ARCHIVE_REF="$(git -C "$ROOT" stash create)"
    [ -z "$ARCHIVE_REF" ] && ARCHIVE_REF="HEAD"   # tree clean -> HEAD is identical
fi

if [ "$LIST_CHANGED" -eq 1 ]; then
    changed_jobs
    exit $?
fi

# Default run: add the act jobs covering the unpushed commits, up to CHANGED_MAX.
declare -a CHANGED_RESULTS=()
if [ "$DEFAULT_RUN" -eq 1 ]; then
    if changed="$(changed_jobs)"; then
        n=0
        while read -r j; do
            [ -n "$j" ] || continue
            # Half an hour each under Wine, and this desktop slows meanwhile;
            # the user tests Windows on a real Windows machine instead.
            case "$j" in act:Windows-wine-*)
                CHANGED_RESULTS+=("SKIP  $j (Windows machine instead; by name to run it)")
                continue ;;
            # Boots a FreeBSD VM (vmactions/freebsd-vm), which act's
            # rootless container cannot; its Linux and mingw legs still
            # run. Skipped by the user's choice, 2026-12-03.
            act:mdns.yml:freebsd)
                CHANGED_RESULTS+=("SKIP  $j (needs a FreeBSD VM; GitHub runs it)")
                continue ;;
            esac
            n=$((n + 1))
            if [ "$CHANGED_MAX" -gt 0 ] && [ "$n" -gt "$CHANGED_MAX" ]; then
                CHANGED_RESULTS+=("SKIP  $j (over LOCAL_CI_CHANGED_MAX=$CHANGED_MAX)")
            else
                SELECTED+=("$j")
            fi
        done <<<"$changed"
    else
        CHANGED_RESULTS+=("FAIL  could not work out which jobs cover the unpushed commits")
    fi
fi

CI_TMP="${LOCAL_CI_TMPDIR:-$(git -C "$ROOT" config --get ants.localci.tmpdir)}"
CI_TMP="${CI_TMP:-${XDG_CACHE_HOME:-$HOME/.cache}/local-ci}"
mkdir -p "$CI_TMP"
# ccache for the native workflow steps, kept between runs beside the trees:
# the machine-wide cache is full, and its default home, ~/.cache, is on a
# nearly full system disk here. Its config file replaces the user's.
CI_CCACHE="$CI_TMP/ccache"
mkdir -p "$CI_CCACHE"
[ -f "$CI_CCACHE/ccache.conf" ] || echo "max_size = 8G" >"$CI_CCACHE/ccache.conf"
# ccache for the act containers, mounted at their ~/.ccache (job_act). Apart
# from CI_CCACHE: the image's compilers are not this machine's.
CI_ACT_CCACHE="$CI_TMP/act-ccache"
mkdir -p "$CI_ACT_CCACHE"
LOGDIR="$(mktemp -d "$CI_TMP/local-ci.XXXXXX")" || {
    echo "local-CI.sh: cannot create a log directory under $CI_TMP" >&2; exit 2; }
JPAR="-j$JOBS"

# nproc and getconf reporting $JOBS CPUs, first on PATH for every workflow
# step, so a step's `make -j$(nproc)` keeps to this machine's limit.
CPU_SHIM="$LOGDIR/cpu-shim"
mkdir -p "$CPU_SHIM"
# LOCAL_CI_NPROC, when set, gives a lane its share instead (LANE_WORKFLOWS).
printf '#!/bin/sh\necho "${LOCAL_CI_NPROC:-%s}"\n' "$JOBS" >"$CPU_SHIM/nproc"
printf '#!/bin/sh\ncase "$1" in _NPROCESSORS_ONLN|_NPROCESSORS_CONF) echo "${LOCAL_CI_NPROC:-%s}" ;;\n*) exec /usr/bin/getconf "$@" ;; esac\n' \
    "$JOBS" >"$CPU_SHIM/getconf"
# xvfb-run kills its Xvfb on exit without waiting for it, so a step running
# `xvfb-run -n 99` back to back can start while the last server still holds
# the display: "Xvfb failed to start" on a busy machine (RETR-0083). This
# waits, up to 10 s, for that server to exit, and on a failure prints the
# Xvfb errors xvfb-run would discard.
cat >"$CPU_SHIM/xvfb-run" <<'XVFB'
#!/bin/sh
n=99 want= err=
for a in "$@"; do
    if [ -n "$want" ]; then [ "$want" = n ] && n=$a; want=; continue; fi
    case "$a" in
        -n|--server-num) want=n ;;
        -e|--error-file) want=x err=given ;;
        -f|-p|-s|-w|--auth-file|--xauth-protocol|--server-args|--wait) want=x ;;
        --server-num=*) n=${a#*=} ;;
        -n[0-9]*) n=${a#-n} ;;
        -*) ;;
        *) break ;;
    esac
done
i=0
while [ "$i" -lt 100 ] && [ -e "/tmp/.X$n-lock" ] \
    && kill -0 "$(tr -d ' ' <"/tmp/.X$n-lock")" 2>/dev/null; do
    sleep 0.1; i=$((i + 1))
done
[ "$i" -gt 0 ] && echo "xvfb-run (local-CI): waited ${i}x0.1s for display :$n to close" >&2
[ -n "$err" ] && exec /usr/bin/xvfb-run "$@"
err=$(mktemp)
/usr/bin/xvfb-run -e "$err" "$@"; rc=$?
[ "$rc" -ne 0 ] && [ -s "$err" ] && sed 's/^/xvfb-run (local-CI) Xvfb: /' "$err" >&2
rm -f "$err"
exit "$rc"
XVFB
chmod +x "$CPU_SHIM/nproc" "$CPU_SHIM/getconf" "$CPU_SHIM/xvfb-run"

# Windows programs run on the Windows machine, not under Wine here: Wine
# loads this shared desktop (RETR-0077). For the native workflow steps,
# `wine` and `wine64` copy the working directory to $WINTEST_HOST over ssh,
# run the program there with its arguments and the variables the step set,
# and return its output and exit status. `wineserver -p` fails, so
# wine-server.sh starts no server here. Nothing is copied back. A program
# or argument outside the working directory is refused, not run some other
# way. LOCAL_CI_WINE=local runs real Wine instead.
WINE_MODE="${LOCAL_CI_WINE:-wintest}"
WINTEST_HOST="${LOCAL_CI_WINTEST_HOST:-wintest}"
WINTEST_TIMEOUT="${LOCAL_CI_WINTEST_TIMEOUT:-900}"   # seconds, per program
WINE_SHIM=""
if [ "$WINE_MODE" = wintest ]; then
    WINE_SHIM="$LOGDIR/wine-shim"
    mkdir -p "$WINE_SHIM/stage"
    printf '#!/bin/sh\n# no Wine server here (local-CI.sh, RETR-0077)\nexit 1\n' >"$WINE_SHIM/wineserver"
    cat >"$WINE_SHIM/run.ps1" <<'PS1'
# Runs on the Windows machine from <dir>\.ra-gate\: the program in <dir>
# with the arguments and variables written beside this, then removes <dir>.
param([int]$Cap)
$meta = $PSScriptRoot
$root = Split-Path -Parent $meta
foreach ($l in [IO.File]::ReadAllLines("$meta\env.txt")) {
    $i = $l.IndexOf('=')
    if ($i -gt 0) { [Environment]::SetEnvironmentVariable($l.Substring(0, $i), $l.Substring($i + 1), 'Process') }
}
function Quote([string]$a) {
    if ($a -eq '') { return '""' }
    if ($a -notmatch '[\s"]') { return $a }
    $s = $a -replace '(\\*)"', '$1$1\"'
    $s = $s -replace '(\\+)$', '$1$1'
    return '"' + $s + '"'
}
$psi = New-Object Diagnostics.ProcessStartInfo
$psi.FileName = Join-Path $root ([IO.File]::ReadAllText("$meta\prog.txt").Trim())
$psi.Arguments = (@([IO.File]::ReadAllLines("$meta\args.txt")) | ForEach-Object { Quote $_ }) -join ' '
$psi.WorkingDirectory = $root
$psi.UseShellExecute = $false
$p = [Diagnostics.Process]::Start($psi)
if ($p.WaitForExit($Cap * 1000)) { $code = $p.ExitCode }
else { $p.Kill(); $code = 124; [Console]::Error.WriteLine("wintest: killed after $Cap s") }
Set-Location $env:TEMP
Remove-Item -Recurse -Force -LiteralPath $root -ErrorAction SilentlyContinue
if ($code -lt 0 -or $code -gt 255) {
    [Console]::Error.WriteLine(('wintest: exit code 0x{0:X8}' -f $code)); $code = 1
}
exit $code
PS1
    { printf '#!/bin/bash\nhost=%q cap=%q shim=%q\n' "$WINTEST_HOST" "$WINTEST_TIMEOUT" "$WINE_SHIM"
      cat <<'SH'
# wine <program.exe> [args...], run on $host (local-CI.sh, RETR-0077).
set -uo pipefail
me="wine (local-CI.sh)"
[ $# -ge 1 ] || { echo "$me: no program named" >&2; exit 2; }
dir="$(pwd -P)"
real="$(realpath -e -- "$1")" || { echo "$me: no program $1" >&2; exit 2; }
case "$real" in
    "$dir"/*.exe|"$dir"/*.EXE) prog="${real#"$dir"/}" ;;
    *) echo "$me: $1 is not a .exe inside $dir; only those run on $host" >&2; exit 2 ;;
esac
shift
stage="$(mktemp -d "$shim/stage/XXXXXX")" || exit 2
trap 'rm -rf "$stage"' EXIT
m="$stage/.ra-gate"
mkdir "$m" && cp "$shim/run.ps1" "$m/" || exit 2
printf '%s\n' "${prog//\//\\}" >"$m/prog.txt"
: >"$m/args.txt"
for a in "$@"; do
    case "$a" in
        "$dir"/*) a="${a#"$dir"/}" ;;
        /*|../*|*/../*) echo "$me: argument $a is outside $dir" >&2; exit 2 ;;
    esac
    case "$a" in *$'\n'*) echo "$me: argument with a newline" >&2; exit 2 ;; esac
    printf '%s\n' "$a" >>"$m/args.txt"
done
# The variables the step or make set, against the step's starting set.
declare -A base=()
while IFS= read -r -d '' e; do base["$e"]=1; done <"${LOCAL_CI_WINE_BASE:?}"
while IFS= read -r -d '' e; do
    [ -n "${base["$e"]:-}" ] && continue
    case "${e%%=*}" in
        PWD|OLDPWD|SHLVL|_|PATH|WINEDEBUG|WINEPREFIX|MAKEFLAGS|MFLAGS|MAKELEVEL|MAKE_TERM*) continue ;;
    esac
    case "$e" in *$'\n'*) echo "$me: not passing ${e%%=*}: its value has a newline" >&2; continue ;; esac
    printf '%s\n' "$e"
done < <(env -0) >"$m/env.txt"
r="ra-gate-$(date +%s)-$$-$RANDOM"
tar -cf - --exclude='*.o' -C "$dir" . -C "$stage" .ra-gate \
    | ssh -o BatchMode=yes -o ConnectTimeout=15 "$host" \
        "mkdir %TEMP%\\ra-gate\\$r && tar -xf - -C %TEMP%\\ra-gate\\$r && powershell -NoProfile -NonInteractive -ExecutionPolicy Bypass -File %TEMP%\\ra-gate\\$r\\.ra-gate\\run.ps1 -Cap $cap"
rc=$?
[ "$rc" -eq 255 ] && echo "$me: ssh to $host failed" >&2
exit "$rc"
SH
    } >"$WINE_SHIM/wine"
    ln -s wine "$WINE_SHIM/wine64"
    chmod +x "$WINE_SHIM/wine" "$WINE_SHIM/wineserver"
fi

echo "== local-CI.sh =="
echo "repo:   $ROOT"
echo "ref:    $REF  ($(git -C "$ROOT" rev-parse --short "$ARCHIVE_REF" 2>/dev/null || echo '?'))"
echo "branch: $(git -C "$ROOT" rev-parse --abbrev-ref HEAD)"
echo "logs:   $LOGDIR"
echo "jobs:   ${SELECTED[*]}"
UNCLASSIFIED="$(unclassified_workflows)"
[ -n "$UNCLASSIFIED" ] && echo "FAIL:   unclassified workflows or jobs, run nowhere:" \
    "$(printf '%s\n' "$UNCLASSIFIED" | paste -sd' ')"
echo

# ---- helpers --------------------------------------------------------------

# export_tree <destdir> : lay down a clean copy of ARCHIVE_REF (no .git, no
# working-tree pollution, no untracked files — a faithful CI checkout).
export_tree() {
    git -C "$ROOT" archive --format=tar "$ARCHIVE_REF" | tar -x -C "$1"
}

have_image() { podman image exists "$IMG_I686"; }

ensure_image() {
    if [ "$DO_PULL" -eq 1 ] || ! have_image; then
        echo ">> pulling $IMG_I686 (first run only; ~GB) ..."
        podman pull "$IMG_I686" || return 1
    fi
}

# Wall-clock checks: upstream steps asserting a time or throughput floor. On
# this shared desktop they fail when other work loads the machine, with
# nothing wrong (RETR-0067: at load 24 the scan throughput factor read 0.98
# against 0.80, and the HTTP yield 246724 bytes per update against 262144). A
# gate that fails at random teaches pushing past it, so the push gate runs one
# only when the push changes a file it builds, and then on a quiet machine.
# Each name maps to the <directory>:<makefile> that builds its test.
declare -A TIMING_STEPS=(
    ["Build and run scan_begin_budget_test (plain, ASan + UBSan, TSan)"]="samples/tasks/database:Makefile"
    ["Build and run http_transfer_stress_test (ASan + UBSan, TSan)"]="samples/tasks/http:Makefile.stress"
)
# Host mismatches: upstream steps that compare against a host tool newer
# here than on GitHub's runner, and fail here with nothing wrong in the
# code under test. Every run leaves them out; GitHub CI still runs them.
# Each name maps to its reason, and the reason names the roadmap item that
# brings the step back.
declare -A HOST_SKIP_STEPS=(
    ["Sniff and fold FFmpeg's files with audio_transfer"]="FFmpeg 9's g.wma decodes 32722 frames against the source's 32193; ubuntu's FFmpeg passes (RETR-0071)"
    ["Decode audio_transfer's ATRAC files with FFmpeg"]="FFmpeg 9 decodes at3_stereo.wav differently from ubuntu's FFmpeg, which agrees within 6e-08 (RETR-0071)"
)
# Host mismatches inside a step: a test whose listed checks fail here for
# the same reason. The step still runs, and passes when those checks are
# its only failures; any other failure fails it. Each test maps to its
# failing checks as "<case>/<check>", sorted and joined by "|", and in
# HOST_KNOWN_REASON to the reason, naming the roadmap item that removes it.
declare -A HOST_KNOWN_FAILS=(
    [rmp3_gapless_test]="mpeg2_22k/a seek reads to the same end|mpeg2_22k/mpeg2_22k: 33333 samples in, 33862 out|mpeg2_22k/mpeg2_22k: the length is known up front"
)
declare -A HOST_KNOWN_REASON=(
    [rmp3_gapless_test]="FFmpeg 9.1 tags MPEG-2 streams with LAME delay 47, not 576; libretro/RetroArch#20208 (RETR-0081)"
)

# host_known_fails <step log> : succeed when the step ran to its summary and
# every failure it logged is a HOST_KNOWN_FAILS test failing on exactly its
# listed checks, naming each.
host_known_fails() {
    local t got n said=""
    n="$(grep -c '^::error' "$1")"
    [ "$n" -gt 0 ] && grep -qx "  Failed: $n" "$1" || return 1
    grep '^::error' "$1" | grep -qv '^::error title=Test failed::[^ ]* exited with status 1$' && return 1
    for t in $(sed -n 's/^::error title=Test failed::\([^ ]*\) exited with status 1$/\1/p' "$1"); do
        [ -n "${HOST_KNOWN_FAILS[$t]:-}" ] || return 1
        got="$(awk -v t="$t" '
            $0 ~ "^\\[run\\] .*/" t "$" { on = 1; next }
            !on { next }
            $0 == "::error title=Test failed::" t " exited with status 1" { exit }
            /^[^ ].*:$/ { c = $1; sub(/:$/, "", c); next }
            /^  .* FAIL$/ { s = $0; sub(/^  /, "", s); sub(/ +FAIL$/, "", s); print c "/" s }' "$1" \
            | LC_ALL=C sort | paste -sd'|')"
        [ "$got" = "${HOST_KNOWN_FAILS[$t]}" ] || return 1
        said+="== known host failure, accepted: $t (${HOST_KNOWN_REASON[$t]})"$'\n'
    done
    printf '%s' "$said"
}

QUIET_LOAD="${LOCAL_CI_QUIET_LOAD:-6}"     # one-minute load average
QUIET_WAIT="${LOCAL_CI_QUIET_WAIT:-3600}"  # seconds, then run regardless

# timing_skips <tree> : print the TIMING_STEPS a default run leaves out, one
# per line: those whose test sources (make -n in <tree>) and directory the
# unpushed commits do not touch. A header counts when it sits beside one of
# the sources or under libretro-common/include. A run naming its jobs skips
# nothing, and a step whose sources cannot be listed is never skipped.
timing_skips() {
    local name dir mf srcs srcdirs files f hit
    [ "$DEFAULT_RUN" -eq 1 ] || return 0
    files="$(unpushed_files)" || return 0
    for name in "${!TIMING_STEPS[@]}"; do
        dir="${TIMING_STEPS[$name]%%:*}"; mf="${TIMING_STEPS[$name]#*:}"
        srcs="$(cd "$1/$dir" && make -n -B -f "$mf" all 2>/dev/null \
            | grep -oE '[^ ]+\.c\b' | sort -u \
            | while read -r f; do realpath -m --relative-to="$1" "$f"; done)" || continue
        [ -n "$srcs" ] || continue
        srcdirs="$(printf '%s\n' "$srcs" | sed 's#/[^/]*$##' | sort -u)"
        hit=0
        while read -r f; do
            case "$f" in
                "") ;;
                "$dir"/*|libretro-common/include/*) hit=1 ;;
                *.h) grep -qxF "${f%/*}" <<<"$srcdirs" && hit=1 ;;
                *)   grep -qxF "$f" <<<"$srcs" && hit=1 ;;
            esac
        done <<<"$files"
        [ "$hit" -eq 0 ] && printf '%s\n' "$name"
    done
}

# wait_quiet : before a wall-clock step, wait until the one-minute load
# average is below QUIET_LOAD, checking every 30 s for up to QUIET_WAIT
# seconds, then run regardless and say so.
wait_quiet() {
    local waited=0 load
    while :; do
        read -r load _ </proc/loadavg
        awk -v l="$load" -v q="$QUIET_LOAD" 'BEGIN { exit !(l < q) }' && return 0
        if [ "$waited" -ge "$QUIET_WAIT" ]; then
            echo "== load still $load after ${QUIET_WAIT}s; running the wall-clock step anyway"
            return 0
        fi
        [ "$waited" -eq 0 ] && echo "== load $load; waiting for it to fall below $QUIET_LOAD before a wall-clock step"
        sleep 30
        waited=$((waited + 30))
    done
}

# The workflows' "Enable ccache" step is skipped here (workflow_tool), so the
# steps find ccache's compiler links first on PATH instead. Every run builds
# in a new directory, which BASEDIR and NOHASHDIR keep out of the hash.
CCACHE_WRAP=""
for d in /usr/lib64/ccache /usr/lib/ccache; do
    [ -x "$d/cc" ] && { CCACHE_WRAP="$d"; break; }
done

# run_workflow_job <job> : run the steps of the workflow job JOB_SOURCE
# names for <job>, natively, from a fresh export of the ref, stopping at the
# first step that fails, as a runner does.
run_workflow_job() {
    local wf="${JOB_SOURCE[$1]%%:*}" wj="${JOB_SOURCE[$1]#*:}" w st name t
    local WF_MATRIX="${JOB_MATRIX[$1]:-}" WF_SKIP_STEPS WF_HOST_SKIPS
    export WF_MATRIX WF_SKIP_STEPS WF_HOST_SKIPS
    w="$(mktemp -d "$LOGDIR/$1.XXXX")" && export_tree "$w" && mkdir "$w.tmp" || return 1
    WF_SKIP_STEPS="$(timing_skips "$w")"
    WF_HOST_SKIPS="$(for st in "${!HOST_SKIP_STEPS[@]}"; do
        printf '%s\t%s\n' "$st" "${HOST_SKIP_STEPS[$st]}"; done)"
    workflow_tool steps "$w/.github/workflows/$wf" "$wj" "$w.steps" || return 1
    for st in "$w.steps"/*.sh; do
        name="$(sed -n '1s/^# //p' "$st")"
        echo "== step: $name"
        [ -n "${TIMING_STEPS[$name]:-}" ] && wait_quiet
        # A private Wine prefix, not the user's; no core dump pop-up when a
        # test crashes. The wine stand-in passes on what differs from the
        # variables saved here, the ones the step itself sets.
        ( ulimit -c 0; cd "$w" && export PATH="${WINE_SHIM:+$WINE_SHIM:}$CPU_SHIM${CCACHE_WRAP:+:$CCACHE_WRAP}:$PATH" \
            CCACHE_DIR="$CI_CCACHE" CCACHE_CONFIGPATH="$CI_CCACHE/ccache.conf" \
            CCACHE_BASEDIR="$w" CCACHE_NOHASHDIR=1 RUNNER_TEMP="$w.tmp" \
            GITHUB_WORKSPACE="$w" WINEPREFIX="$w.tmp/wine" \
            LOCAL_CI_WINE_BASE="$w.tmp/wine-base.env" &&
          env -0 >"$LOCAL_CI_WINE_BASE" && bash "$st" ) | tee "$st.log"
        [ "${PIPESTATUS[0]}" -eq 0 ] || host_known_fails "$st.log" \
            || { echo "== step FAILED: $name"; return 1; }
        for t in "${!HOST_KNOWN_FAILS[@]}"; do
            if grep -qxF "[pass] $t" "$st.log"; then
                echo "== note: $t passes now; take it off HOST_KNOWN_FAILS"
            fi
        done
    done
}

# ---- job bodies -----------------------------------------------------------
# The two hand-written jobs; every other job runs its workflow's own steps.

# retroarch.yml :: linux-c89  (ubuntu-latest, native)
#
# This is a COMPILE validation of the whole repo source under the strict C89
# compiler. Two host-vs-CI realities are handled so the verdict matches CI:
#   1. Host system libraries can be NEWER than CI's pinned apt set, so their
#      headers (e.g. libxkbcommon) may use post-C89 constructs that trip
#      -pedantic where CI's older headers don't. Such errors originate under
#      /usr/** — they are reported as informational divergences, never a fail,
#      because CI compiles those same headers clean.
#   2. -k (keep-going) compiles the ENTIRE tree in one pass, so every
#      repo-source C89 error surfaces at once and a host-header divergence in
#      one TU doesn't hide our errors in the others.
# The job FAILS if a C89 error originates in a repo-tracked file, or if make
# fails with no host-header error to account for it (a missing rule, a
# killed compiler). Linking is NOT asserted here (a skipped host-divergent
# TU makes the local link unreliable); linux-i686 is the full build+link.
job_c89() {
    local w raw repo_err sys_err n make_rc
    w="$(mktemp -d "$LOGDIR/c89.XXXX")" && export_tree "$w" || return 1
    raw="$LOGDIR/c89.build.log"
    ( cd "$w" || exit 1
      ./configure "${C89_ALIGN[@]}"
      rc=0
      make $JPAR -k C89_BUILD=1 || rc=1
      make $JPAR clean
      make $JPAR -k DEBUG=1 GL_DEBUG=1 C89_BUILD=1 info all || rc=1
      exit "$rc"
    ) >"$raw" 2>&1
    make_rc=$?
    if [ ! -f "$w/config.h" ]; then
        echo "configure failed (no config.h produced) — see $raw"; return 1
    fi
    sys_err="$(grep -E 'error:' "$raw" | grep -E '/usr/' | sort -u)"
    repo_err="$(grep -E 'error:' "$raw" | grep -vE '/usr/' | sort -u)"
    if [ -n "$sys_err" ]; then
        n=$(printf '%s\n' "$sys_err" | grep -c .)
        echo "NOTE: $n host system-header divergence(s) (newer local libs than CI's"
        echo "      pinned apt set — CI compiles these headers clean; NOT a CI failure):"
        printf '%s\n' "$sys_err" | head -8 | sed 's/^/   /'
        [ "$n" -gt 8 ] && echo "   ... ($n total; full list in $raw)"
    fi
    if [ -n "$repo_err" ]; then
        echo "REPO-SOURCE C89 errors (these WOULD fail CI):"
        printf '%s\n' "$repo_err" | sed 's/^/   /'
        return 1
    fi
    if [ "$make_rc" -ne 0 ] && [ -z "$sys_err" ]; then
        echo "make failed with no C89 error to account for it — see $raw"; return 1
    fi
    echo "[pass] no repo-source C89 errors across the full tree (C89_BUILD + DEBUG)"
    return 0
}

# Linux.yml :: build  (i686 container — the image CI uses)
#   The job's steps run inside the container, from the workflow file at the
#   ref under test; workflow_tool refuses them if Linux.yml's image is not
#   IMG_I686.
job_linux_i686() {
    local s
    ensure_image || return 1
    s="$(mktemp -d "$LOGDIR/linux-i686.XXXX")" \
      && git -C "$ROOT" show "$ARCHIVE_REF:.github/workflows/Linux.yml" >"$s/Linux.yml" \
      && workflow_tool steps "$s/Linux.yml" build "$s/steps" "$IMG_I686" || return 1
    git -C "$ROOT" archive --format=tar "$ARCHIVE_REF" | podman run --rm -i --user root \
      -v "$s/steps:/steps:ro,Z" -v "$CPU_SHIM:/shim:ro,Z" "$IMG_I686" \
      bash -c 'set -e; mkdir -p /b && cd /b && tar x
               for st in /steps/*.sh; do
                   echo "== step: $(sed -n "1s/^# //p" "$st")"
                   PATH="/shim:$PATH" bash "$st"
               done'
}

# Linux-Headless.yml :: linux-nomenu  ("(i686)" name, but CI runs it on ubuntu-latest)
#   We reuse the xenial-gcc9 i686 image (isolation) and add --disable-qt — a
#   deviation from the workflow's bare --disable-menu. CI's headless job runs
#   Qt-off (ubuntu-latest, no Qt dev, so HAVE_QT=0); --disable-qt reproduces that,
#   and this image's bundled Qt5 doesn't link RA's Qt frontend anyway. Full
#   rationale + the Qt-link detail: docs/private/DEPENDENCY-POLICY.md §4a, on
#   the local/audit-2026-04 branch. A different OS and compiler from CI's,
#   so a warning or error only CI's newer gcc raises is not caught here.
job_headless_i686() {
    ensure_image || return 1
    git -C "$ROOT" archive --format=tar "$ARCHIVE_REF" | podman run --rm -i --user root -e JOBS="$JOBS" "$IMG_I686" \
      bash -c 'set -e; mkdir -p /b && cd /b && tar x
               ./configure --disable-menu --disable-qt
               make -j"$JOBS"'
}

# act:<workflow>  (ubuntu-latest, the real workflow file through act)
#   act needs a Docker API socket and a git checkout. A podman service is
#   started for the run and stopped on exit; the checkout is a depth-2 fetch
#   of ARCHIVE_REF at $CI_TMP/act-src, made once and reused by every act job, deep
#   enough for Removed-Member-Check's HEAD^. It holds its own objects: a clone sharing this
#   repository's has none inside the container. It is on a branch, not detached:
#   act copies files and no empty directories, so with no ref in .git/refs the
#   job's copy lacks that directory and git says "Not a git repository" there.
#   Jobs inside one workflow run one at a time, to bound RAM; the legs of one
#   job's matrix do not, as act ignores --concurrent-jobs for them.
#   The checkout's path is the same every run: act copies it into the job at
#   that path, and ccache hashes the directory of a -ftest-coverage compile
#   whatever CCACHE_NOHASHDIR says, so a new path per run missed on every
#   coverage object (RETR-0076). A lock keeps it to one run at a time; a
#   second run at once takes a path under its own $LOGDIR instead.
ACT_SRC=""
ACT_DIR=""
ACT_SOCK=""
ACT_PID=""
#   A failed setup is not retried: a second try would meet the first's
#   half-made checkout and start a second podman service, so every later
#   act job fails at once, pointing at the first job's log.
ACT_SETUP_FAILED=0
act_setup() {
    [ -n "$ACT_SRC" ] && return 0
    [ "$ACT_SETUP_FAILED" -eq 0 ] \
        || { echo "act setup failed for an earlier job; its log says why"; return 1; }
    act_setup_once || { ACT_SETUP_FAILED=1; return 1; }
}
act_setup_once() {
    [ -x "$ACT_BIN" ] || { echo "act not found at $ACT_BIN (set ACT_BIN)"; return 1; }
    ACT_SOCK="$LOGDIR/podman.sock"
    podman system service --time=0 "unix://$ACT_SOCK" >"$LOGDIR/podman-service.log" 2>&1 &
    ACT_PID=$!
    ACT_DIR="$LOGDIR/act-src"
    exec {ACT_LOCK}>"$CI_TMP/act-src.lock"
    if flock -n "$ACT_LOCK"; then
        ACT_DIR="$CI_TMP/act-src"
        rm -rf "$ACT_DIR"                  # a killed run's leftover
    else
        echo "another run holds $CI_TMP/act-src; checking out under $LOGDIR (cold ccache for coverage builds)"
    fi
    # The clone and the socket go too, so a kept log directory holds logs only.
    trap '[ -n "$ACT_PID" ] && kill "$ACT_PID" 2>/dev/null; rm -rf "$ACT_DIR" "$ACT_SOCK"' EXIT
    local _; for _ in 1 2 3 4 5 6 7 8 9 10; do [ -S "$ACT_SOCK" ] && break; sleep 1; done
    [ -S "$ACT_SOCK" ] || { echo "podman service did not start"; return 1; }
    git init -q "$ACT_DIR" \
      && git -C "$ACT_DIR" fetch -q \
           --upload-pack 'git -c uploadpack.allowAnySHA1InWant=true upload-pack' \
           --depth 2 \
           "file://$ROOT" "$(git -C "$ROOT" rev-parse "$ARCHIVE_REF")" \
      && git -C "$ACT_DIR" checkout -q -b local-ci FETCH_HEAD \
      || return 1
    act_image || return 1
    ACT_SRC="$ACT_DIR"
}

# act_image : set ACT_RUN_IMAGE, building it from ACT_IMAGE (see
# ACT_RUN_IMAGE for why) when it is missing or --pull asked for a fresh base.
act_image() {
    local pkgs p keep=""
    pkgs="$(python3 -I "$ACT_DIR/tools/ci_local.py" apt-pkgs)" \
        || { echo "tools/ci_local.py apt-pkgs failed at this ref"; return 1; }
    for p in $pkgs; do
        case " $ACT_IMAGE_LEAVE_OUT " in *" $p "*) ;; *) keep="$keep $p" ;; esac
    done
    printf '%s\n' "FROM docker.io/$ACT_IMAGE" \
        'RUN rm /var/run && mkdir /var/run && ln -s /run/lock /var/run/lock' \
        'RUN apt-get update && apt-get install -y --no-install-recommends ccache libjson-perl clang libclang-rt-18-dev' \
        'RUN printf "path-exclude=/usr/bin/%s\n" samba-tool ganesha.nfsd >/etc/dpkg/dpkg.cfg.d/local-ci-exclude' \
        'RUN echo force-unsafe-io >/etc/dpkg/dpkg.cfg.d/local-ci-unsafe-io' \
        "RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y$keep && apt-get clean" \
        'RUN ! command -v i686-w64-mingw32-gcc' \
        'RUN echo leak:libLLVM >/etc/local-ci-lsan.supp' \
        'RUN echo race:ui_companion_driver_log_active >/etc/local-ci-tsan.supp' \
        "RUN git config --system --add safe.directory '*'" \
        'RUN curl -fsSL -o /tmp/make.tar.gz https://ftp.gnu.org/gnu/make/make-4.4.1.tar.gz && echo "dd16fb1d67bfab79a72f5e8390735c49e3e8e70b4945a15ab1f81ddb78658fb3  /tmp/make.tar.gz" | sha256sum -c - && tar -xzf /tmp/make.tar.gz -C /tmp && cd /tmp/make-4.4.1 && ./configure -q --prefix=/usr/local --without-guile && make -j4 && make install && cd / && rm -rf /tmp/make.tar.gz /tmp/make-4.4.1' \
        'COPY nproc getconf xvfb-run /usr/local/bin/' >"$CPU_SHIM/Containerfile"
    ACT_RUN_IMAGE="localhost/local-ci-act:$(cat "$CPU_SHIM"/Containerfile "$CPU_SHIM"/nproc \
        "$CPU_SHIM"/getconf "$CPU_SHIM"/xvfb-run | sha256sum | cut -c1-12)"
    if [ "$DO_PULL" -eq 0 ] && podman image exists "$ACT_RUN_IMAGE"; then return 0; fi
    if [ "$DO_PULL" -eq 1 ] || ! podman image exists "docker.io/$ACT_IMAGE"; then
        podman pull "docker.io/$ACT_IMAGE" || return 1
    fi
    podman build -q -t "$ACT_RUN_IMAGE" -f "$CPU_SHIM/Containerfile" "$CPU_SHIM" \
        || return 1
    act_image_prune
}

# act_image_prune : remove every local-ci-act tag except ACT_RUN_IMAGE. Each
# change to the image inputs builds a new multi-GB tag, and nothing else
# removes the old ones. Runs only after a successful build, so a failed build
# keeps the last good image. podman refuses an image a container still uses;
# that one stays and is named.
act_image_prune() {
    local t
    for t in $(podman images --format '{{.Repository}}:{{.Tag}}' localhost/local-ci-act); do
        [ "$t" = "$ACT_RUN_IMAGE" ] && continue
        podman rmi "$t" >/dev/null 2>&1 || echo "kept $t: a container still uses it"
    done
}

# job_act <workflow>[:<job>] : the whole workflow, or one of its jobs.
# act exits 0 when every job is skipped or if-gated off, so a zero exit alone
# is not a pass: at least one "Job succeeded" line must show a job ran.
# --rm: without it act leaves a failed job's container running.
# seccomp=unconfined: a GitHub runner is a VM with no seccomp filter, and
# podman's default one refuses the personality call in the workflows'
# `setarch -R` ("failed to set personality"), so their TSan lanes fail here.
# --pids-limit: act's --container-options parser otherwise leaves the container
# a limit too low to fork a step's first child ("fork: retry: Resource
# temporarily unavailable"). 4096 is twice podman's default.
# --matrix <key>:ubuntu-latest, for a job whose runs-on is a matrix value: act
# resolves the image of such legs racily, and the ubuntu leg beside a macOS or
# Windows one sometimes starts with no image at all ("invalid reference
# format"). Dropping the other legs, which act would skip anyway, removes it.
# -P ubuntu-24.04: the image is 24.04, and act skips a job on a runner it has no
# image for.
# --network podman: act's default shares this machine's network, so a test's
# client reached the real Samba server on port 445. A GitHub runner has its own.
# --init: act's process 1 is `tail -f /dev/null`, which reaps nothing. A test
# that kills its Xvfb without waiting leaves a zombie whose pid keeps the lock
# file "live", so the next Xvfb on that display exits ("Server is already active
# for display 91"), as "xwd: unable to open display" or "Xvfb did not become
# ready". On a runner systemd reaps it.
# NET_RAW, NET_ADMIN: tshark captures on the container's own lo, as root on a
# runner can; without them it exits and local_read_plus_test.sh's kill fails.
# --action-offline-mode: matrix legs run at once and each otherwise updates
# act's shared copy of an action, so one fails ("remove .../.gitignore: no such
# file or directory") and takes the job's other legs with it.
# LSAN_OPTIONS: only stacks through libLLVM are suppressed; a step setting its
# own LSAN_OPTIONS replaces this.
# TSAN_OPTIONS: only races through ui_companion_driver_log_active, upstream's
# race between the Qt companion's start-up and an early log line from a task
# thread (RETR-0083). The image has Qt for other workflows; GitHub's runner
# for these jobs does not, so upstream's build has no companion to race.
# --cache-server-external-url: act tells a job to reach its cache server at
# this machine's LAN address, which under rootless podman's pasta network is
# the container's own copy of that address, so every actions/cache restore and
# save failed ("connect ECONNREFUSED") and each run downloaded every package
# again. host.containers.internal reaches the host. The URL needs the port, so
# a free one is picked per run; the server still binds the LAN address, as
# before.
# -v CI_ACT_CCACHE:/root/.ccache: the workflows' "Save ccache" runs only on a
# push to master, so through act nothing was ever saved and every compile
# missed. The mount keeps the cache between runs and jobs. CCACHE_MAXSIZE
# outranks the 250M the workflows' `ccache -M` writes. CCACHE_BASEDIR and
# NOHASHDIR: each run's checkout is under a new LOGDIR, and without them its
# path is part of every hash. :z labels the folder for containers; SELinux
# otherwise refuses every write ("failed to write to /root/.ccache/ccache.conf").
# -v cpu-online:/sys/devices/system/cpu/online: glibc's
# sysconf(_SC_NPROCESSORS_ONLN), and so Python's os.cpu_count(), reads the CPU
# count from that file, which the nproc and getconf shims do not reach.
# tools/stack_budget.py (upstream's) sizes its compiler pool by it, so every
# core compiled at once (RETR-0089). The file names the shims' count. The
# image's Python is 3.12, which ignores PYTHON_CPU_COUNT; podman here cannot
# set --cpuset-cpus (no cpuset controller for a rootless container).
job_act() {
    local wf="${1%%:*}" out rc key port online cpus
    local -a only=() runner=()
    [ "$wf" != "$1" ] && only=(-j "${1#*:}")
    act_setup || return 1
    port="$(python3 -Ic 'import socket; s = socket.socket(); s.bind(("", 0)); print(s.getsockname()[1])')" \
        || { echo "no free port for act's cache server"; return 1; }
    [ -f "$ACT_SRC/.github/workflows/$wf" ] || { echo "no such workflow at this ref: $wf"; return 1; }
    for key in $(sed -nE 's/^ *runs-on: *\$\{\{ *matrix\.([A-Za-z_]+) *\}\}.*/\1/p' \
            "$ACT_SRC/.github/workflows/$wf" | sort -u); do
        runner+=(--matrix "$key:ubuntu-latest")
    done
    out="$LOGDIR/$1.act.out"
    cpus="${ACT_NPROC:-$JOBS}"
    online="$LOGDIR/cpu-online-$cpus"
    printf '0-%d\n' "$((cpus - 1))" >"$online"
    ( cd "$ACT_SRC" && DOCKER_HOST="unix://$ACT_SOCK" "$ACT_BIN" \
        -W ".github/workflows/$wf" -P "ubuntu-latest=$ACT_RUN_IMAGE" \
        -P "ubuntu-24.04=$ACT_RUN_IMAGE" --network podman --action-offline-mode \
        --cache-server-port "$port" \
        --cache-server-external-url "http://host.containers.internal:$port" \
        --env LSAN_OPTIONS=suppressions=/etc/local-ci-lsan.supp \
        --env TSAN_OPTIONS=suppressions=/etc/local-ci-tsan.supp \
        --env CCACHE_MAXSIZE=8G --env CCACHE_BASEDIR="$ACT_SRC" --env CCACHE_NOHASHDIR=1 \
        ${ACT_NPROC:+--env LOCAL_CI_NPROC="$ACT_NPROC"} \
        --pull=false --rm --container-daemon-socket - --concurrent-jobs 1 \
        --container-options "--security-opt seccomp=unconfined --pids-limit 4096 --init --cap-add NET_RAW --cap-add NET_ADMIN -v $CI_ACT_CCACHE:/root/.ccache:z -v $online:/sys/devices/system/cpu/online:ro,z" \
        "${runner[@]}" "${only[@]}" ) 2>&1 | tee "$out"
    rc=${PIPESTATUS[0]}
    if [ "$rc" -eq 0 ] && ! grep -q 'Job succeeded' "$out"; then
        echo "act ran no job in $wf (every job skipped or if-gated off) — not a pass"
        rc=1
    fi
    rm -f "$out"
    return "$rc"
}

# ---- driver ---------------------------------------------------------------

declare -A DISPATCH=(
    [c89]=job_c89
    [samples-tasks]=run_workflow_job
    [samples-tasks-http]=run_workflow_job
    [common-samples-codecs]=run_workflow_job
    [common-samples-formats]=run_workflow_job
    [common-samples-core]=run_workflow_job
    [config-fuzz]=run_workflow_job
    [linux-i686]=job_linux_i686
    [headless-i686]=job_headless_i686
)

declare -a RESULTS=()
overall=0
if [ -n "$UNCLASSIFIED" ]; then
    RESULTS+=("FAIL  unclassified, run nowhere: $(printf '%s\n' "$UNCLASSIFIED" | paste -sd' ')")
    overall=1
fi
for r in "${CHANGED_RESULTS[@]}"; do
    RESULTS+=("$r")
    [ "${r%% *}" = FAIL ] && overall=1
done

# Compile-only and tree-scan act workflows: no timing step, no runtime test,
# no Wine. When a run selects two or more, they run first, LANES at once,
# each lane's steps told JOBS/LANES CPUs (LOCAL_CI_NPROC), so the machine
# still runs JOBS compiles in all (RETR-0075). Every other job runs alone.
LANE_WORKFLOWS=(Compile-Matrix.yml Linux-qnx-standin.yml Overlap-Copy-Check.yml
    Removed-Member-Check.yml Extern-C-Prototype-Check.yml Ctx-Presentable-Check.yml
    Samples-Objdir-Check.yml Msg-Hash-Packed-Check.yml Win-Macro-Names-Check.yml)
LANES="${LOCAL_CI_LANES:-2}"

# Pass reuse (RETR-0074). A job that passed with the same key is not run
# again: its pass is reused, and the summary says which run it came from.
# The key covers what a job reads: the tree, this script, whether the run is
# a default one and the files the unpushed commits change (they pick the
# TIMING_STEPS left out), the host's packages and kernel, the PATH
# directories outside /usr, the locale and LOCAL_CI_* settings; and for a
# container job its image's digest (a tag can move to a new image), and for
# act its version. Only passes are recorded: a failure always runs again. A
# default run (the push gate) reuses; a run naming its jobs runs them unless
# LOCAL_CI_REUSE=1; LOCAL_CI_REUSE=0 never reuses, nor does --pull, which
# replaces the images. A reused job ran on this exact tree, so it counts
# toward a full run (claude-config, 2026-11-23).
PASS_DIR="$CI_TMP/passes"
REUSE="${LOCAL_CI_REUSE:-$DEFAULT_RUN}"
[ "$DO_PULL" -eq 1 ] && REUSE=0
command -v rpm >/dev/null || REUSE=0
PASS_BASE=""
declare -A PASS_KEY=()
if [ "$REUSE" = 1 ] && tree="$(git -C "$ROOT" rev-parse "$ARCHIVE_REF^{tree}")"; then
    mkdir -p "$PASS_DIR"
    find "$PASS_DIR" -type f -mtime +30 -delete
    PASS_BASE="$( {
        echo "tree $tree"
        echo "script $(sha256sum <"${BASH_SOURCE[0]}")"
        echo "default $DEFAULT_RUN"
        [ "$DEFAULT_RUN" -eq 1 ] && unpushed_files
        echo "kernel $(uname -r)"
        rpm -qa --qf '%{NAME}-%{VERSION}-%{RELEASE}.%{ARCH}\n' | sort
        echo "PATH $PATH"
        tr : '\n' <<<"$PATH" | while read -r d; do
            case "$d" in /usr/local/*|/usr/local) ;; /usr/*|/bin|/sbin|"") continue ;; esac
            ls -lL --time-style=+%s "$d" 2>/dev/null
        done
        env | grep -E '^(LANG|LC_[A-Z]+|TZ|ACT_BIN|LOCAL_CI_[A-Z_]+)=' \
            | grep -v '^LOCAL_CI_REUSE=' | sort
    } | sha256sum | cut -c1-64)"
fi

# pass_key <job> : print the job's reuse key; fail where there is none (reuse
# off, or a container job whose image cannot be read), and the job then runs
# and records nothing.
pass_key() {
    local extra="" img
    [ -n "$PASS_BASE" ] || return 1
    case "$1" in
        act:*)
            [ -n "$ACT_RUN_IMAGE" ] || return 1
            img="$(podman image inspect --format '{{.Id}}' "$ACT_RUN_IMAGE" 2>/dev/null)" || return 1
            extra="act $("$ACT_BIN" --version) $img" ;;
        linux-i686|headless-i686)
            img="$(podman image inspect --format '{{.Id}}' "$IMG_I686" 2>/dev/null)" || return 1
            extra="$img" ;;
    esac
    printf '%s %s %s\n' "$PASS_BASE" "$1" "$extra" | sha256sum | cut -c1-64
}

# report <job> <rc> <log> : print a job's verdict and add it to RESULTS; a
# pass with a reuse key is recorded under it.
report() {
    if [ "$2" -eq 0 ]; then
        echo "PASS"; RESULTS+=("PASS  $1")
        [ -n "${PASS_KEY[$1]:-}" ] && printf '%s, %s, run %s\n' "$(date '+%Y-%m-%d %H:%M')" \
            "$(git -C "$ROOT" rev-parse --short "$ARCHIVE_REF")" "${LOGDIR##*/}" \
            >"$PASS_DIR/${PASS_KEY[$1]}"
    else
        echo "FAIL  (see $3)"; RESULTS+=("FAIL  $1 -> $3")
        echo "   --- last 20 log lines ---"
        tail -n 20 "$3" | sed 's/^/   /'
        overall=1
    fi
}

declare -a SERIAL=() LANED=()
# An act job's key needs its run image, which act setup builds; set up here,
# as the lanes do below, so the setup's EXIT trap belongs to this shell.
if [ -n "$PASS_BASE" ] && [ "$NO_CONTAINER" -eq 0 ]; then
    for job in "${SELECTED[@]}"; do
        [ "${job#act:}" != "$job" ] || continue
        act_setup >>"$LOGDIR/act-setup.log" 2>&1 \
            || echo "!! act setup failed — see $LOGDIR/act-setup.log"
        break
    done
fi
for job in "${SELECTED[@]}"; do
    fn="${DISPATCH[$job]:-}"; arg=""
    [ "${job#act:}" != "$job" ] && { fn=job_act; arg="${job#act:}"; }
    if [ -z "$fn" ]; then
        echo "!! unknown job '$job' (see --list)"; overall=1; RESULTS+=("SKIP  $job (unknown)"); continue
    fi
    if [ "$NO_CONTAINER" -eq 1 ] && { [ "$job" = "linux-i686" ] || [ "$job" = "headless-i686" ] || [ -n "$arg" ]; }; then
        echo "-- $job: skipped (--no-container)"; RESULTS+=("SKIP  $job (--no-container)"); continue
    fi
    # An ACT_WORKFLOWS entry upstream has since deleted is stale, not failing.
    if [ -n "$arg" ] && ! git -C "$ROOT" cat-file -e "$ARCHIVE_REF:.github/workflows/${arg%%:*}" 2>/dev/null; then
        for a in "${ACT_WORKFLOWS[@]}"; do
            [ "$a" = "${arg%%:*}" ] || continue
            echo "-- $job: skipped (not at this ref — stale ACT_WORKFLOWS entry)"
            RESULTS+=("SKIP  $job (stale ACT_WORKFLOWS entry: ${arg%%:*} not at this ref)")
            continue 2
        done
    fi
    if key="$(pass_key "$job")"; then
        PASS_KEY[$job]="$key"
        if [ -f "$PASS_DIR/$key" ]; then
            from="$(cat "$PASS_DIR/$key")"
            printf '>> %-14s ... PASS (reused: passed %s)\n' "$job" "$from"
            RESULTS+=("PASS  $job (reused: passed $from)")
            continue
        fi
    fi
    for a in "${LANE_WORKFLOWS[@]}"; do
        [ "$a" = "${arg%%:*}" ] && { LANED+=("$job"); continue 2; }
    done
    SERIAL+=("$job")
done
if [ "${#LANED[@]}" -lt 2 ] || [ "$LANES" -lt 2 ]; then
    SERIAL=("${LANED[@]}" "${SERIAL[@]}"); LANED=()
fi

if [ "${#LANED[@]}" -gt 0 ]; then
    # Set up act here, not in a lane: its EXIT trap stops the podman
    # service, and a lane's subshell would fire it when the lane ends.
    act_setup >>"$LOGDIR/act-setup.log" 2>&1 \
        || echo "!! act setup failed — see $LOGDIR/act-setup.log"
    echo ">> ${#LANED[@]} compile-only act jobs, $LANES at a time ..."
    lane_pids=()
    for ((l = 0; l < LANES; l++)); do
        ( ACT_NPROC=$((JOBS / LANES)); [ "$ACT_NPROC" -ge 1 ] || ACT_NPROC=1
          for ((i = l; i < ${#LANED[@]}; i += LANES)); do
              job="${LANED[$i]}"; arg="${job#act:}"
              # Outside an if, for the reason the serial loop gives.
              job_act "$arg" >"$LOGDIR/$arg.log" 2>&1
              echo $? >"$LOGDIR/$arg.rc"
          done ) &
        lane_pids+=($!)
    done
    # The lanes only: a bare wait would also wait on act_setup's podman
    # service, which runs until the script exits.
    wait "${lane_pids[@]}"
    for job in "${LANED[@]}"; do
        arg="${job#act:}"
        printf '>> %-14s ... ' "$job"
        report "$job" "$(cat "$LOGDIR/$arg.rc" 2>/dev/null || echo 1)" "$LOGDIR/$arg.log"
        rm -f "$LOGDIR/$arg.rc"
    done
fi

for job in "${SERIAL[@]}"; do
    fn="${DISPATCH[$job]:-}"; arg=""
    [ "${job#act:}" != "$job" ] && { fn=job_act; arg="${job#act:}"; }
    log="$LOGDIR/${arg:-$job}.log"
    printf '>> %-14s ... ' "$job"
    # Called outside an if: inside one, bash ignores set -e in the job and
    # everything it runs, so a job's `( set -e ...)` would stop on nothing
    # and only its last command could fail it.
    "$fn" "${arg:-$job}" >"$log" 2>&1
    rc=$?
    report "$job" "$rc" "$log"
done

echo
echo "== summary =="
for r in "${RESULTS[@]}"; do echo "  $r"; done
echo
# Build trees are directories; logs are files. A kept log directory holds
# logs only, so repeated failures do not fill the disk.
find "$LOGDIR" -mindepth 1 -maxdepth 1 -type d -exec rm -rf {} +
if [ "$overall" -eq 0 ]; then
    echo "All selected Linux CI jobs passed. (Cross-platform jobs are GitHub-only; see --list.)"
    rm -rf "$LOGDIR"
else
    echo "One or more jobs FAILED. Logs kept in: $LOGDIR"
fi
exit "$overall"
