# acnl-decomp
[![Match](https://decomp.dev/RedShyGuy/acnl-decomp/0004000000086300.svg?mode=shield&label=Match&color=%2324aa27&measure=matched_code_percent)](https://decomp.dev/RedShyGuy/acnl-decomp)
[![Fuzzy](https://decomp.dev/RedShyGuy/acnl-decomp/0004000000086300.svg?mode=shield&label=Fuzzy+Match&measure=fuzzy_match_percent)](https://decomp.dev/RedShyGuy/acnl-decomp)
[![Function Completion](https://decomp.dev/RedShyGuy/acnl-decomp/0004000000086300.svg?mode=shield&measure=functions&label=Functions)](https://decomp.dev/RedShyGuy/acnl-decomp)

[![Project Completion](https://decomp.dev/RedShyGuy/acnl-decomp/0004000000086300.svg?mode=overview)](https://decomp.dev/RedShyGuy/acnl-decomp)

Decompilation of **Animal Crossing: New Leaf - Welcome amiibo** (3DS, USA, version 1.5). The goal is C++ source that
compiles to the original `code.bin` and CRO modules byte for byte. It is built with the compiler of the original,
**ARMCC 4.1 [Build 1049]** (ARM C/C++ Compiler), and every function is compared with the original instruction by
instruction (see "Matching").

## Roadmap

The first step was to decompile the standard libraries used in ACNL: nn, nw, sead, pead, mw, libms, imgdb, asr, clib
and cfl. Every known function of them is written; new functions found to belong to a library go there too.

Then the game itself: the main program (`src/`) and the CRO modules (`modules/`). The whole tree compiles with ARMCC;
the work now is to make each function match the original byte for byte, while keeping the source clean (no tricks
that only exist to get a match). [docs/matching.md](docs/matching.md) collects what the code generation of
ARMCC tells about the source.

## Setup

You need your own dump of the game and your own copy of the compiler. Nothing from the game and nothing of the compiler
is in this repository.

1. Dump the game with GodMode9 and extract the decrypted ExeFS / RomFS (for example with GodMode9 itself or ctrtool).
2. Turn `.code` into an ELF:
   - use any code.bin-to-ELF tool (like [CTR-elf2](https://github.com/NWPlayer123/ctr-elf2)) (text at 0x00100000, rodata at 0x0083A000, data at 0x00946000);
   - if the tool kept `.code` BLZ-compressed, run [tools/analysis/blz_fix_elf.py](tools/analysis/blz_fix_elf.py) `<in.elf> <out.elf>` to decompress it;
   - save the result as `orig/0004000000086300/code.elf`.
3. Copy `romfs:/cro/*.cro` (plus `static.crs` / `static.crr`) to `orig/0004000000086300/cro/`.
4. Install:
   - ARMCC 4.1 [Build 1049] (`bin/armcc`, `bin/armasm` and its `include/` directory); its directory is passed as
     `ARMCC_DIR` (CMake option or environment variable);
   - Python 3.10+;
   - CMake 3.20+ and Ninja;
   - ARM binutils (`arm-none-eabi-objdump` and `arm-none-eabi-c++filt`, for example from
     [devkitARM](https://devkitpro.org)) for the side by side diffs and demangled names;
   - devkitPro's PICA200 shader assembler `picasso` (the shaders of the libraries are picasso sources).

## Building

```sh
cmake -B build/armcc -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/armcc.cmake -DARMCC_DIR=<ARMCC installation>
cmake --build build/armcc
cmake --build build/armcc --target match      # compare every compiled function with the original
cmake --build build/armcc --target progress   # matched functions / bytes per library / game
```

Every unit (each library, the game, each CRO module) is an object library, so functions are compared one by one. The
compiler options are those of the original as far as they are known, see
[cmake/toolchains/armcc.cmake](cmake/toolchains/armcc.cmake). Thumb code is written like in the original: a file
switches with `#pragma thumb` / `#pragma arm`, and files that are Thumb code only (`*Thumb.cpp`) are built with
`--thumb`.

## Matching

[tools/decomp/match.py](tools/decomp/match.py) compares our objects with `orig/<version>/code.elf`:

```sh
python tools/decomp/match.py                                          # everything, writes build/armcc/match/results.json
python tools/decomp/match.py --unit lib_nn                            # only some objects
python tools/decomp/match.py --function "nn::os::CriticalSection::Enter()"   # side by side diff
python tools/decomp/match.py --list differs --unit sead               # the functions with a status
```

A function `match`es when every byte is the same and every relocation (call, address in a literal pool) goes to the
same target as in the original. Other states: `reloc` (same code, a call or an address goes somewhere else), `differs`
(same size, other code), `size`, `prefix` (the original continues: a function start is probably missing in
symbols.json), `stub` (our body is still empty) and `unverified` (same bytes, but a target address is not known yet).
A run over everything reports the functions that matched before and no longer do.

[tools/decomp/permute.py](tools/decomp/permute.py) tries readable rewrites of functions that do not match yet (order of
operands and statements, if/else the other way round, ...) and keeps a rewrite only when it makes the function match.

## Layout

```
include/            game headers (include/<prefix>/d<Class>.h, like the original dFoo.cpp names)
  Sv/               save data: SvGardenPlus, SvPlayer, SvNpc, SvTownData, ...  (docs/save_format.md)
src/                game sources (src/<prefix>/d<Class>.cpp, src/anonymous/<original file>.cpp)
lib/<library>/      nn (CTR-SDK), nw (NintendoWare), sead, pead, cfl, imgdb, libms, mw, asr, clib (ARM C library)
  include/ src/
modules/<Module>/   CRO modules (docs/cro.md); modules/_shared = classes used by several modules
config/0004000000086300/
  symbols.json      every class (RTTI, vtables) and named function with source + tier
  modules/*.json    the same per CRO module
  extracted_data.json  data blocks without source (firmware): copied from your code.elf, never stored in the repository
  inputs/           raw inputs of the analysis (libgarden symbols, reference matches, hand names, ...)
orig/0004000000086300/       your dump: code.elf, cro/*.cro  (ignored by git)
ghidra/             symbols, data types and scripts for Ghidra (ghidra/README.md)
tools/analysis/     binary analysis: RTTI, vtables, xrefs, CRO parsing, hand named symbols, disassembly
tools/decomp/       match, permute, progress, decomp.dev report, data extraction, Ghidra export
tools/build/        build steps (pica_build.py: picasso shader sources into C++ arrays, message label enums)
cmake/              toolchain (armcc) and build helpers
docs/               naming.md, matching.md, cro.md, save_format.md
report/             the decomp.dev report (generated with tools/decomp/decompdev_report.py after a full match run)
```

## Workflow

1. Pick a function. `python tools/decomp/progress.py --functions-csv build/functions.csv` lists them all with size and status.
2. Read the original: in Ghidra (names and types: [ghidra/README.md](ghidra/README.md)) or with `python tools/analysis/disasm.py <start> <end>` (named calls and literals); `python tools/analysis/find_refs.py <address>` finds callers and users.
3. Write the C++ so that it does what the original does, then build and run `match.py --function "<name>"`. The diff
   shows where our code still differs; [docs/matching.md](docs/matching.md) collects what such differences usually mean
   (a function in the wrong file, an inline function that is not inline, the order of statements, ...).
4. A function is done when it matches. If a correct and clean source does not match, it stays as it is and the
   reason goes into a comment; the source is never bent just to match.

## Naming

Names only go in when they are certain (details in [docs/naming.md](docs/naming.md)). Unknown things stay `vf_0x24`, `unk_0x10`, `SvPlayerUnk8D4C`. Every declaration says where its name comes from, for example `// 0x0064DB90 | libgarden [tier A]`, `// 0x0013098C (name after 3dbrew)` or `// 0x003DADC8 (name is ours)`. Names from Nintendo's SDK (headers, sources, documentation) are never used.

## Credits

- Save research: Slattz' [ACNL_Research](https://github.com/Slattz/ACNL_Research) with additions from the [Vapecord-ACNL-Plugin](https://github.com/RedShyGuy/Vapecord-ACNL-Plugin).
- [libgarden](https://github.com/Pienco/libgarden) symbols (CC0).
- [3dbrew](https://www.3dbrew.org/wiki/Main_Page) (SVC table, IPC command names, CRO format, result codes) and [libctru](https://github.com/devkitPro/libctru) (system call register usage).
- [Reference symbols](https://www.3dbrew.org/wiki/Titles_With_Code_Symbols): Nintendogs + Cats, Fire Emblem Fates, Mario Kart 7 (Download Play).
- [ac-decomp](https://github.com/ACreTeam/ac-decomp) project structure inspiration

AI-assisted development was used during the reconstruction of parts of the project. AI-generated code is reviewed, tested against the original binary where possible, and validated against the project's build and behavioral requirements. Reverse-engineering decisions, structure definitions, constraints, and validation methodology are maintained by the project author.

## License

The project's own files are released under CC0 1.0, see [LICENSE](LICENSE).

This project is an independent reverse-engineering effort. No original Nintendo source code or SDK source files are included.
