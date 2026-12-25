# Roadmap: from GCC (equivalent) to ARMCC (byte matching)

Branch `armcc`. Goal: every function, and in the end the whole `code.bin`, is byte-identical with the original when it
is built with ARMCC 4.1 [Build 1049]. GCC and the similarity score of `check.py` are dropped on this branch.

## Status (2026-12-23)

- Phase 0 and phase 1 are done: the whole tree (libraries, game, all 38 CRO modules, 1834 files) compiles with
  ARMCC, `match.py` compares every function byte for byte, and `decompdev_report.py` builds the decomp.dev report
  from its results.
- First full comparison: 14318 of 43028 functions of code.bin match (542 KB of 7.58 MB), 2933 more have at least
  90 % of their code right; nn 11.7 %, nw 9.2 %, sead 9.2 %, game 5.8 % of the bytes.
- Files with ARM and Thumb code are single files again (`#pragma thumb` / `#pragma arm`), like the original
  dSvShopZakka.cpp; only files that are Thumb code from start to end are `*Thumb.cpp`.
- Next: phase 2 and phase 3.

## What the pilot showed (2026-12-21)

The sources were copied to a temporary directory, converted to C++03 by a small script (no manual work) and
compiled with ARMCC. "Match" means: all words of the function are equal, with the operands that the linker fills in
(call targets, addresses in literal pools) left out of the comparison.

| Measurement | Result |
|---|---|
| Compiler | 4.1 [Build 1049] reproduces the original's code, including the loop unrolling GCC could never match |
| `nn::os::CriticalSection` (4 functions) | 4 of 4 match at once with `-O3 -Otime` |
| Random sample of `lib/` and `src/` | 379 of 883 files compile after the script |
| Functions in those files | 1201 of 2874 match (42 %); 383 of them match with GCC |
| Bytes in those files | about 20 % at most (the matches are mostly small functions) |
| Old `close` / `far` functions that match now | 121 |
| `--debug` on or off | no difference in 486 functions |
| `--fpmode=fast` | no difference in 529 functions |
| C library (`lib/clib`) | code of 242 of 310 functions found in the libraries shipped with ARMCC |

Optimization flags, matching functions per library (small samples):

| Library | -O3 -Otime | -O2 -Otime | -O3 -Ospace | -O2 -Ospace |
|---|---|---|---|---|
| nn | 66 | 67 | 51 | 49 |
| nw | 20 | 18 | 10 | 9 |
| sead | 16 | 15 | 16 | 15 |
| pead | 82 | 74 | 60 | 61 |
| imgdb | 56 | 50 | 44 | 44 |
| mw | 24 | 17 | 11 | 11 |
| cfl | 15 | 14 | 11 | 10 |
| libms | 31 | 29 | 23 | 23 |
| asr | 22 | 2 | 2 | 1 |
| game | 12 | 10 | 10 | 8 |

`-O3 -Otime` is the default for everything. Only nn is undecided (parts of it may use `-O2`), sead's sample is too small.

Limits of these numbers: only files that compiled were counted, and the relocation targets were not checked yet.

## Base flags

    --cpp -O3 -Otime --cpu=MPCore --arm --split_sections --debug --no_debug_macros

plus `--thumb` for the `*Thumb.cpp` files. This is the decomp.me preset with the target options. Settled since:
`--fpu=VFPv2 --apcs=/hardfp/interwork --signed_chars --gnu --no_multibyte_chars`, C++ with
`--no_exceptions --rtti`, and `--no_allow_fpreg_for_nonfpdata` for the SDK modules of nn (see
`docs/matching.md`, which also collects what the code generation tells about the source). Still open:
`--multifile` groups and the flags of the other libraries.

## Phases

### Phase 0: tools
- CMake toolchain file for ARMCC. The path of the compiler is a setting (`ARMCC_DIR`); the compiler, its headers and
  its libraries are never committed.
- A new comparison tool instead of `check.py`: exact bytes plus the check that every relocation points to the right
  symbol. Results per function: `match`, `reloc` (only a target differs), `diff`, `missing`. The address comments stay,
  they are the link between source and binary.
- A side by side diff of one function for the daily work.
- A list of matched functions that must never get worse.
- Done when: `nn::os::CriticalSection` is reported as matching by the new tools.

### Phase 1: the whole tree compiles
- Convert the sources to C++03 by script, one rule at a time: `nullptr`, `override` / `final`, typed enums, `u"..."`,
  `constexpr`, `auto`, lambdas, range-for, brace initializers, `> >`, defaulted functions, member initializers.
- By hand: unions with class members, GCC inline assembly (45 files) to ARMCC's `__asm` / intrinsics.
- Layout asserts stay on. ARMCC places members of derived classes differently from GCC, so wrong padding shows up here.
- Order: shared headers, then `lib/`, `src/`, `modules/`.
- Done when: every file compiles and all size / offset asserts hold.

### Phase 2: remove what was only there for GCC
- Done: the inlining macros of the GCC build (`DECOMP_NOINLINE`, `DECOMP_ALWAYS_INLINE`, `DECOMP_EMIT_COPY`,
  `DECOMP_NOIPA`) are gone. No attribute that forces or prevents inlining comes back: with ARMCC the inlining follows
  from the source alone (inline definitions in headers, which file a function is in, the order of the definitions;
  see `docs/matching.md`).
- Tables that were moved to files of their own so that GCC would not fold them go back.
- Settle the flags per library with the full tree.
- Done when: a first complete baseline of matching functions and bytes exists.

### Phase 3: match the libraries
- Order by dependencies and by the pilot: `clib`, `nn::os` / `nn::fs`, rest of nn, sead / pead, nw, libms, imgdb, mw,
  cfl, asr.
- Within each: the old `equivalent` functions that differ first (mostly source form), then `close`, then `far`.
- Matching is also evidence: a difference often shows a wrong type, a missing `const` or a wrong member.
- Recurring patterns go into a guide (`docs/matching.md`), e.g. "local pointer to a member table lets ARMCC unroll".

### Phase 4: match the game code
- The same for `src/`, unit by unit, with the patterns of phase 3.
- The functions that are not decompiled yet (2868 `todo`) are written directly as matching code.

### Phase 5: link
- `armlink` with a scatter file; order of the files and sections, shared inline copies, thunks, veneers, static
  initializers, `.data` / `.bss`.
- This needs the original division into files. Function order and inlining give the evidence for it.
- Functions that do not match yet are filled with the original bytes from the user's own dump, so that a
  bootable, identical `code.bin` exists early and stays identical.
- Done when: the linked `code.bin` has the checksum of the original.

### Phase 6: CRO modules
- The same tools for the 38 modules; exact comparison works per object, so nothing special is needed before linking.

## Risks
- **Division into files.** ARMCC inlines depending on what is in the same file (and across files with `--multifile`).
  Some functions will only match once the files are cut like the original.
- **Prebuilt libraries.** nn may have been built with another build of the compiler or with other flags.
- **Long tail.** Large functions depend on register allocation and can take many attempts.
