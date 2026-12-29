# Contributing

Thanks for helping. The goal is C++ source that compiles, with the original compiler, to exactly
the instructions of `CORE.GT4`. Only exact matches are merged.

## Ground rules

- **Never commit game data**: no disc images, no `CORE.GT4`, no extracted files, no dumps of the
  game's code or data. `.gitignore` already excludes `orig/*` and `build/`.
- Everything in the repository is in English.
- A function is accepted only when `python tools/match.py check ADDR FILE` prints `MATCH`.

## Getting started

Follow **Setup** in [README.md](README.md). Use the [live coverage report](https://github.com/gustavocanepa/gt4-decomp/blob/progress/report.json)
and its [build provenance](https://github.com/gustavocanepa/gt4-decomp/blob/progress/report.meta.json)
to identify actual remaining C/C++ targets. With the corresponding local build, run
`python tools/coverage.py --top 30`; see [the coverage map](knowledge/coverage-map.md).
The report distinguishes matched functions from those fully linked from source.
A missing address-named file does not imply a missing function: named and nested sources
are common. Original assembly and non-code spans are excluded from the C/C++ target inventory
(see `config/asm_functions.txt` and `config/noncode_text_splits.txt`). Then pick work:

1. **Match a function by hand.** Take a verified unmatched address from the report and use `build/functions.csv`
   to locate its span. Look at it with `python tools/match.py asm ADDR`, write
   `src/func_ADDR.cpp` and run `python tools/match.py check ADDR src/func_ADDR.cpp`. When it
   matches, run `python tools/dedup.py apply ADDR` to settle its exact copies too.
2. **Run the guided queue** (works for humans and AI agents alike):
   ```sh
   python tools/agent_step.py fill 300        # queue the smallest unmatched functions
   python tools/agent_step.py claim 1         # take one
   python tools/agent_step.py prompt ADDR     # rules, original asm, m2c draft, solved examples
   python tools/agent_step.py try ADDR FILE   # judge; on MATCH it is saved to src/
   python tools/agent_step.py giveup ADDR 4   # record a hard one as deferred
   ```
3. **Finish near misses** with the permuter: `python tools/permute_deferred.py`.
   Drafts that are almost there are listed in [near_misses/](near_misses/README.md).
4. **Hard functions**: deferred ones (see `python tools/autoloop.py report`) and the larger ones
   that need shared code reconstructed first (STL templates, the reference-counted string class).
5. **Understanding**: naming functions, recovering structs and classes, documenting idioms in
   [`knowledge/`](knowledge/). A new compiler rule that explains a family of mismatches is worth
   more than many single matches.

## Pull requests

- One topic per PR; matched functions can be batched.
- Say how the functions were produced (by hand, permuter, AI-assisted) in the description.
- Make sure `match.py check` passes for every file you add or change.
