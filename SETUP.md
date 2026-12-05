# Setup walkthrough

A tested, step-by-step version of **Setup** in [README.md](README.md), with every place a first
build got stuck and what fixed it. The proof is the same as for any change: `python tools/build.py`
prints `.text OK` and `.data OK`.

| Path | Status |
|---|---|
| Ubuntu 24.04 in Distrobox on Arch Linux (Omarchy 4.0.6) | tested 2026-10-25 at `b1e5cc1f6efc`, full build OK |
| Windows 11 + WSL 3.0.3 (Ubuntu 26.04) | tested 2026-11-03 at `122afce11`, full build OK, see [the end of this file](#windows--wsl) |

Measured times below are from that run (one machine, x86_64, `--jobs 2`); expect different numbers
on other hardware.

## 1. Ubuntu container (Arch-based hosts only)

`tools/setup_linux.sh` uses `apt` and `dpkg`, so on a distribution without them run the project
inside an Ubuntu container. Distrobox shares your home directory with the container, so the clone
and the disc image can stay where they are.

```sh
sudo pacman -S --needed distrobox podman
distrobox create -n gt4 -i docker.io/library/ubuntu:24.04
distrobox enter gt4
```

The first `distrobox enter` installs Ubuntu's base packages (77 s). It may print that it cannot
turn `/etc/resolv.conf` into a symlink (`Device or resource busy`): the container mounts that file
from the host, and the warning is harmless. Every following step runs inside the container.

On Ubuntu or Debian itself, skip this section.

## 2. Packages, clone and Python

```sh
sudo apt update && sudo apt install -y git curl xz-utils python3 python3-venv python3-pip
git clone https://github.com/gustavocanepa/gt4-decomp && cd gt4-decomp
python3 -m venv .venv && . .venv/bin/activate
pip install rabbitizer
pip install toml Levenshtein pynacl
```

Ubuntu 24.04 marks its system Python as externally managed, so the walkthrough uses a virtual
environment. Keep it active for every step below (`. .venv/bin/activate` in each new shell).

**Permuter modules.** `tools/setup_linux.sh` installs them (`toml Levenshtein pynacl`, the
[decomp-permuter README](https://github.com/simonlindholm/decomp-permuter)'s prerequisite list) into its own
venv at `~/.local/share/gt4/venv` and runs the permuter check with that venv's Python, so the check
passes or the script stops with `permuter check failed`; it no longer exits 0 after a
`ModuleNotFoundError`.

## 3. Disc image and executable

Place your own dump as described in [`orig/README.md`](orig/README.md); a symlink works and leaves
the image where it is:

```sh
mkdir -p orig/SCUS-97328
ln -s "/path/to/Gran Turismo 4 (USA).iso" "orig/SCUS-97328/Gran Turismo 4 (USA) (v1.01).iso"
python tools/iso_extract.py "orig/SCUS-97328/Gran Turismo 4 (USA) (v1.01).iso" CORE.GT4 SYSTEM.CNF SCUS_973.28 -o orig/SCUS-97328/files
python tools/core2elf.py orig/SCUS-97328/files/CORE.GT4 orig/SCUS-97328/CORE.GT4.elf
sha1sum orig/SCUS-97328/files/CORE.GT4 orig/SCUS-97328/files/SCUS_973.28 orig/SCUS-97328/CORE.GT4.elf
```

Compare the three hashes with the table in [`orig/README.md`](orig/README.md) (under a second).

## 4. Compilers, binutils, permuter and splat

```sh
bash tools/setup_linux.sh
```

This installs the MIPS binutils, the 32-bit libc, ee-gcc 2.96 under `~/.local/share/gt4/ee-gcc2.96`,
every compiler profile, decomp-permuter and splat. Check that its output has both `permuter ok` and `splat 0.50.1`
(or later).

`setup_linux.sh` also installs every compiler profile of `project.toml` (`tools/install_compilers.py`,
the same script `.github/workflows/check.yml` runs with `--used src`): the ee-gcc 2.9 and 2.96 copies
under `~/.local/share/gt4/compilers/` and the ee-gcc 3.2 assembler some profiles need. Sources whose
first line is `/* compiler: NAME */` use the profile `NAME`, and cannot be compiled without it. Run
`python3 tools/install_compilers.py` again at any time; directories already installed are left alone.

## 5. Split, function list and full build

```sh
bash tools/splat.sh
python tools/inventory.py
python tools/build.py --jobs 2
bash tools/run_tests.sh
```

- `splat.sh` (43 s) writes one `.s` per function under `build/splat/`. splat 0.50.1 prints
  `Error: Unable to determine a segment for the following user-declared symbols.` for
  `D_006D6050`, `D_0083F5C8`, `D_0083F5E8` and `D_00846468`; it still exits 0 and the build is
  unaffected.
- **Stuck point: `build/functions.csv`.** `build.py` reads it at start-up and fails with
  `FileNotFoundError: ... build/functions.csv` on a fresh checkout, so the inventory comes
  before the build. `inventory.py` builds it from splat's split (about a second, 31,166
  functions). `find_functions.py` writes the same file from call targets only (15,068
  functions): the build still passes with it, but `match.py` then rejects every function reached
  only through a pointer or a vtable as `not a known function start`, 13 of the drafts in
  `near_misses/` among them, and `work_queue.py` and `agent_step.py fill` never offer those
  functions.
- `build.py` compiled 30,157 sources and linked 29,995 functions in 867 s, with `--jobs 2` (the
  limit in `.claude/skills/gt4-decomp/SKILL.md`). It ends with
  `.text OK  sha1 28422e7e20a6298224294255355487b9a22cef31` and `.data OK`; `build/full/report.json`
  records the commit, `partial: false`, and the SHA-1 of both segments.
- `run_tests.sh`: 108 tests, all passing.

From installing the host packages to the build proof: 19 minutes, most of it the build.

## Windows + WSL

Tested 2026-11-03 at `122afce11` on Windows 11 Pro (build 26200), 16 cores, with WSL's default
`Ubuntu` (26.04.1 LTS, Python 3.14): full build OK. Steps 2 to 5 apply as they are inside the
distribution, without step 1; the places that got stuck:

- **Distribution name.** `wsl --install -d Ubuntu-24.04` failed with `WSL_E_DISTRO_NOT_FOUND`:
  `wsl --list --online` offered only `Ubuntu` (now 26.04). `wsl --install -d Ubuntu --no-launch`
  installs it; `ubuntu.exe install --root` registers it without the interactive user prompt.
- **`Catastrophic failure` / `Wsl/Service/E_UNEXPECTED`** on every start of the distribution, with
  WSL 2.3.24: `wsl --update` (to 3.0.3), then `wsl --shutdown`, fixed it.
- **Clone on the Linux filesystem** (`~/gt4-decomp`), not under `/mnt/c`: 65,000 files build much
  faster there. Edit it from Windows through `\\wsl.localhost\Ubuntu\root\gt4-decomp`.
- **Disc image.** `iso_extract.py` and `core2elf.py` also run under Windows' own Python, so the
  image can stay on the Windows side; copy `orig/SCUS-97328/files/` and `CORE.GT4.elf` into the
  Linux clone and check the hashes there.
- **Python 3.14** worked for everything: `tools/setup_linux.sh` as is, and `rabbitizer` installed
  into its venv (`~/.local/share/gt4/venv/bin/pip install rabbitizer`); one venv is enough.
- **`cpp`** is not in the WSL image; `tools/permute.py` needs it (`run.sh: cpp: command not found`).
  `setup_linux.sh` now installs it.

- **m2c** (for `tools/cpu_solve.py`, `autoloop.py`, `swarm.py`) is not installed by any script: clone it
  into `tools/ext/m2c` (gitignored) and apply the project's patches in this order:
  `git clone https://github.com/matt-kempster/m2c tools/ext/m2c && cd tools/ext/m2c && for p in
  unused-params passthrough-args ee-float-ops; do git apply ../../patches/m2c-$p.patch; done`, then
  `pip install pycparser` in the venv. `tools/types_db.py build` (about a minute) before
  `cpu_solve.py --context types`.

Times: `splat.sh` 62 s, `find_functions.py` under a second, the first `build.py --jobs 2` 38 minutes
(judge runs alongside it), ending in `.text OK  sha1 28422e7e20a6298224294255355487b9a22cef31` and
`.data OK`.
