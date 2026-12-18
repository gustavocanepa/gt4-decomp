#!/usr/bin/env bash
# Compile one source file with the project's compiler (Linux or WSL).
# Usage: cc_wsl.sh input output.o compile-command...   (the command gets "input -o output" appended)
# Old 32-bit compilers fail to stat files on Windows drives mounted in WSL, so the compiler only
# ever sees files under /tmp. Each call works in its own temporary directory (many run at once),
# and the output exists afterwards only if the compile succeeded: a stale output.o from an earlier
# call is removed first, so a failure never leaves an object a later step could take for valid.
set -eo pipefail
in="$1"; out="$2"; shift 2
tools="$(cd "$(dirname "$0")" && pwd)"
# The alignment retry imports the project tools (rabbitizer): use the project venv when there is one.
py="$HOME/.local/share/gt4/venv/bin/python"; [ -x "$py" ] || py=python3
rm -f "$out"
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
cp "$in" "$work/"
# The project's headers (include/, include/stl, include/shim) next to the source, for commands that
# say -Iinclude/...; include/ is also on the search path of commands that do not say it (CPATH, e.g.
# for the candidate commands of tools/compiler_probe.py). See include_wsl.sh.
. "$(dirname "$0")/include_wsl.sh"
include_into "$work"
src="$(basename "$in")"
(cd "$work" && eval "$*" "\"$src\"" -o out.o)
# ee-as 2.96 can leave a load opcode on a %hi of .rodata; a checked retry repairs exactly that.
# gen_headers.py test uses -S for layout checks and produces assembly, not an ELF object.
if [[ " $* " != *" -S "* ]]; then
    (cd "$work" && "$py" "$tools/compiler_alignment.py" "$src" out.o --command "$*")
fi
# Copy under a temporary name and rename: a reader never sees a half-written object.
cp "$work/out.o" "$out.part.$$"
mv -f "$out.part.$$" "$out"
