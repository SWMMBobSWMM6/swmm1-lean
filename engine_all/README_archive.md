# SWMM 1 (1971) in C

The 1971 Storm Water Management Model, Version 1 (EPA 11024 DOC 10/71, Volume IV listing), as C.

- `c/` : 67 C files, 25,998 lines. 65 are the program units of the listing, translated by f2c (`f2c -w -E -Nn802 -Nx400`), one file per unit. `commons.c` defines each COMMON block once at its largest size. `arsin.c` supplies the IBM ARSIN function.
- `fortran/` : the Fortran each C file was made from. It is the listing as printed, with the build-time edits only (KILL renamed SKILL, the two unnamed BLOCK DATA units named, a DATA card moved below the type cards in INDATA, INQUAL and SWFLOW).
- `wmain.c` : the entry point used for the WebAssembly build only (the native build uses libf2c's own main). `build_wasm.sh`, `build_both.sh`, `build.sh` : how the app's engine is built (gcc for the native check, emcc for WebAssembly). `repair.py` : the five optional 2026 repaired cards (not applied to this C).

This is machine-translated C. It is the engine inside swmm1-runoff-engine.html (the "as printed" engine), not hand-written or cleaned up: GO TO becomes goto, arrays are 1-based through pointer offsets, and every READ and WRITE calls libf2c.

To compile: any C compiler with libf2c (not included; AT&T/Bellcore, packaged as libf2c2-dev on Debian and Ubuntu), for example
`gcc -O0 -w c/*.c -lf2c -lm -o swmm1` (the command in `build_wasm.sh`, which is the build that was tested). It reads the card deck on standard input and prints the 1971 report on standard output.

Made with Claude (Anthropic) under the direction of Robert Dickinson, November 2026. The translation is f2c's; no person has reviewed the C.

## Added in 3.6: the scripts behind the checks

- `tools/`: the Python scripts as they were run to type the decks (`*_data.py`, `mk_*.py`), score printouts against the 1971 tables (`score_*.py`), run the card experiments (`exper.py`) and build the page (`mkapp.py`, `mkdocx.py`, `mkczip.py`). They are working scripts, not a packaged tool. Since 3.7 each finds its folder from its own location (or from `SWMM1_ROOT`), so no machine path is written in. The page builders need the rest of the project kit (the v1.4 page, the app sources, the decks); several tools also expect the scanned pages, which are not shipped.
- `reference/`: the 1971 values the page compares against (`manual_recv.json`, `manual_baker.json`, `manual_wingo.json`, `manual_v2b.json`), typed from the reports. No second person has read them against the scans.
- `tests/`: the browser test scripts (Playwright).
- One command: `rebuild.sh` in the project kit (`swmm1-engine-project-kit.zip`, shipped as its own file with each release; on a host that serves it as `kit/swmm1-engine-project-kit.zip` beside the page, the Fortran tab's "Download the project kit" button saves it) rebuilds both full-program engines from this listing (`./rebuild.sh engines`), the page, its Word file and this archive, and runs the acceptance tests. With Ubuntu 24.04's gfortran 13.3, f2c 20200916 and Emscripten 3.1.6, both engines came out byte-identical to the ones in the page.
- `workbench/`: the hand-written C of the Runoff workbench engine (22 October 2026), recovered from that day's chat and added in 3.10, with `build.sh`, nine comparison decks and `README.md`. Rebuilt with Emscripten 3.1.6, it matches the shipped `runoff_v14.wasm` bit for bit on every deck. A native build with glibc differs from the browser in `sinf` and `cosf` only (cards `GUTT 94` to `101`), where the browser's answers are the correctly rounded ones; `c/trig_parity.h` makes a native build match. A byte-for-byte rebuild with wasi-sdk 24, the October compiler, has not been done: `WASI_SDK=... ./build.sh`.

## What this archive is not (3.11)

It is the source to read, not a complete rebuild. `rebuild.sh`, `tools/mkapp.py` and the tests are here so you can see how the page was made, but they expect the whole project layout (the page template, the engines as shipped, the scanned pages and figures, the sample decks), which is not in this archive. The complete package is the release zip, `swmm1-engine-v<version>-release.zip`: the page, the project kit beside it in `kit/`, the technical summary, the Word file and a SHA-256 manifest. In the kit, `./rebuild.sh verify` checks every file and `./rebuild.sh engines` rebuilds everything.
