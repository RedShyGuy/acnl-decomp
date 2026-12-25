# Matching with ARMCC: what the code generation tells about the source

The original was built with ARMCC 4.1 (Build 1049). This page collects what a difference between our
code and the original says about the source. Every rule here was confirmed on several functions; a
rule is a hint where to look, it never justifies writing code that is wrong or unusual.

## Flags

    --cpu=MPCore --fpu=VFPv2 --apcs=/hardfp/interwork -O3 -Otime --split_sections --signed_chars --gnu
    --debug --no_debug_macros --no_multibyte_chars
    C++: --cpp --no_exceptions --rtti     C: --c99     *Thumb.cpp: --thumb

Open: the original calls `sprintf`, `swprintf` and `vsnprintf` of the C library itself (sead, pia, mw, imgdb,
nw::ut), where our ARMCC calls `__2sprintf` (with references to the `_printf_*` parts it needs) and
`__c89vsnprintf`. `--library_interface=aeabi_clib` gives the plain names but also turns `__hardfp_sinf`/`floorf`
into `sinf`/`floorf` and changes the ctype tests (`__rt_ctype_table`), which the original has (measured: 9 lost);
rvct30/31/40 and their `_c90` variants keep a specialised sprintf. Declaring the functions in a namespace or calling
them as `std::` does not change it.

A file with ARM and Thumb functions (like the original dSvShopZakka.cpp) switches with `#pragma thumb` and
`#pragma arm`; only files that are Thumb code from the start to the end are `*Thumb.cpp` (data alone does not
make a file ARM: a file with Thumb functions and a table is `*Thumb.cpp`). An inline function of a header that uses a
builtin of the compiler (`memcpy`, as `SvFgName::GetWord`) is inlined only into functions of the instruction set the
header was read in, which is the state at the top of the file; the other state calls an out-of-line copy (simple
inline functions are inlined into both).

`--no_allow_fpreg_for_nonfpdata`: the SDK modules of nn never move integers through VFP registers, pia
and nex do. CMakeLists.txt sets it for `lib/nn/src` except `nn/math`, `nn/nex` and `nn/pia`. Other
libraries: decide per module (a function that copies words with `vldr`/`vstr` was built without it).

## Files

- ARMCC inlines only within a file, but there it inlines a lot. A call that the original inlines and we
  do not (or the other way round) usually means the function is in the wrong file, or is `inline` in the
  original header and out of line in ours.
- The `.data`/`.bss` globals of one source file are addressed over one base literal, the start of that
  file's section. Two functions that use the same base with different offsets come from the same file.
- Functions of several of our files that use the same base: if their code interleaves in the original (the
  functions of one file lie between those of the other), the original had one source file, so the files are
  merged in address order (sead's `SingletonDisposer_` belongs in the file of its singleton, a nested class like
  `LoadSplitMgr::Thread` in the file of its owner, the free functions of `lyt_Api` in `dLayoutMgr.cpp`). If their
  code lies apart, the original compiled them together with `--multifile`: they are a group in
  `cmake/multifile_groups.txt` (LoadSplitMgr and LoadSplit share the block 0x976C50). CMake compiles a group
  from its last file with the others in front of it; ARMCC names the group's one static initializer after the
  first file, so a group can hold at most one file with an initializer of the original. In a group ARMCC
  inlines across the files, in either order. Open: the original's `LoadSplitMgr::Initialize` 0x567AA4 calls
  `LoadSplit::SetDefaultChunkSize` 0x56B570 although both address the block 0x976C50; ARMCC inlines the setter in
  the group in either order and also when the files are one, so the original must have prevented it in another way.
  `--no_autoinline` reproduces that call, but for the whole tree it costs about 2000 matches (2026-12-23: nn, nw
  and sead lose most); the files that win with it (netgame `dStateFunctions.cpp` +52, `dBsHandItem.cpp` +14,
  `dSoundMgrApi.cpp` +12) are more likely files whose helpers were in another file of the original (measured
  again 2026-12-24 after the reorganisation: 563 gained, 2792 lost; no library, directory or address range
  gains as a whole). Likewise
  dAcPlayer.cpp and dAcPlayerAction.cpp share one block of data in the original (0x94EEC4..0x94EFA4, their
  variables alternate), but compiled together they lose 14 matches: the original calls `GetPlayerActionInfo`
  0x64FE68 from the other file instead of inlining it.
- More calls the original makes and we inline, still open (2026-12-23; scratchpad tool inlined2.py lists them per
  object): nex's `MemoryManager::Allocate` 0x361FA0 is called 376 times from the core blob although it uses the
  blob's data base 0x96C910; with `-O2` or `-Ospace` ARMCC keeps 266-297 of these calls, but nex compiled that way
  loses 400-650 matches, so nex stays `-O3 -Otime`. In dSvCensus.cpp the original calls all 167 `Add...Total`
  functions (the per-player functions end with `b Add...Total`); ARMCC inlines them in one file in any order and
  also when their address is taken, so they were compiled apart from their callers. Their clamp is also not yet
  matched: the original computes the sum's low word into a new register (`adds r1, r0, r5; asr r3, r0, #31; adc r0,
  r3, r5, asr #31`) and loads the maximum twice (`ldr r3, =max` for the test, `ldrlt r1, =max` for the result); the
  second load needs the maximum as a literal or template constant (an inline function's parameter is kept in a
  register), the register order was not found yet.
- Open (2026-12-24): before a call with two constant arguments ARMCC sets r1 first (`mov r1, #0; mov r0, #4; bl`),
  in our build nearly always (584 of 610 calls). The original has 119 calls that set r0 first, 96 of them calls of
  `PlayerGetActor(PLAYER_NO_MAX, false)` 0x5C3EA0 in dPlayerApi (none of those callers matches; 24 other callers of
  the same function set r1 first). Not the cause: default arguments, an inline wrapper, the types of the parameters
  (enum, u8, u32), a static member, the line layout, `--debug`, the order of the declarations, the stack arguments
  of the following call.
- In a `--multifile` compilation ARMCC compares the tokens of every template body across the files (error #1176
  "had a different meaning"). `offsetof` of ARMCC's C headers names the namespace `std::` or `::std::` depending
  on the header read last, so a layout check in a template body differs between files: templates keep their
  checks at their explicit instantiation (`BlockingQueueBase<CriticalSection>::CheckLayout`).
- `bl X; pop {..., pc}` instead of the tail call `b X`: X is an inline function (header) or a template
  that was emitted in this file but not inlined. `b X` is an ordinary function.
- Functions that the original always calls belong in the .cpp, not inline in the header.
  Many small helpers that have copies in the shared areas are called by every user in the original, also by the
  functions of their own file (`stage::GetCurrent` from about 800 functions, `stage::IsKind`, `time::GetCurrentDate`,
  `ssys::ma::lyt::Animation::IsDone`, `HeapAllocator::DestroyHeap`, the `HumanModel::GetAnim*` getters, `UiMgr::Begin`/
  `End`/`ReadWord`, `ItemDragWindow::IsMoving`): ARMCC inlines every inline function of a header, so they are declared in
  the header and defined at the end of their .cpp (behind their callers there). Finder: scratchpad `calledinl.py` (header
  functions with an address that the original calls with `bl`, by the number of callers that do not match). About +450.
  - A function that becomes smaller this way may now be inlined into its only caller of the file, which the original
    calls (open: `AcPlayer::EndWalk` in `EndNetWalk`, `fgobj::RequestThrow` and `PlaceHole` in their `…Entry`
    functions, the `WordCPtr` constructor in `WordCPtrSv`).
- A function inlined by one file but called by all others was defined in a file of the same `--multifile` group as
  the inlining one: `ChoiceStandard::Stop`/`SetItem`/`Start` are inlined by `TalkSystem::StopChoice`/`SetChoiceItem`/
  `StartChoice` and called by the menus, so dChoiceStandard.cpp and dTalkSystem.cpp are one group
  (`cmake/multifile_groups.txt`).
- Parameters that the callers pass as whole words without narrowing them are words in the original, whatever another
  source says: `fgobj::RequestPlace` takes x and z as `s32` (libgarden: `u8`); with `u8` ARMCC masks them with
  `and #255` in every caller.
- A large inline helper shared by two thin wrappers is kept out of line, and ARMCC inlines the wrappers
  instead (their callers then call the helper). If the original's wrappers contain the whole body, the original
  had no shared helper: write the body in each function (`BsHandItem::Item::MoveNpc`/`MoveNpc2`,
  `CalcNpcTarget`/`CalcNpc2Target`, +14 in dBsHandItem.cpp). The same goes for the reloads: the copied body
  of `CalcNpcTarget` loads `m_Npc` again for the hand, like `CalcNpc2Target`.
- ARMCC does not inline a function whose body comes after the call in the file. A template member that the
  original calls out of line from a file can be declared in the class and defined in that file behind its
  callers, next to its explicit instantiation (`nn::Result::ConstRange<...>::Includes` in nfp/CTR/CTR_Api.cpp).
  Never force it with `noinline` or similar attributes.
- ARMCC emits an explicit instantiation (`template X* X::Create<T>();`) of a member template only when the
  template is defined outside its class; a body in the class makes it inline, and the instantiation produces
  nothing. Member templates whose instances the original has as copies are defined behind the class in the
  header (`oml::framework::Process::Create<T>`).
- The factories `Process::Create<T>` are instantiated implicitly by the process table (src/Other/dProcessTables.cpp
  includes the headers of all process classes and takes `&Create<T>`); in the original they lie together in the
  template area and call the constructors that are defined in a .cpp or in a CRO module (through the import
  thunk) out of line, and inline only constructors that the header defines. A constructor that the original has
  only inside its factory belongs in the header; one with an own copy belongs in the .cpp. The address of such an
  implicit instance is written behind the table entry: `{&Process::Create<BsRoot>, ...}, // 0x007F2F3C (instance)`.
- A module function that code.bin calls through its static.crs import thunk is declared with the thunk:
  `X(); // ModuleShop.cro +0x0070E8 (import thunk 0x001508F8)` (calls are compared with the thunk).
- The vtable of a module class that code.bin stores (the factories of module processes): the original's literal is
  a place that static.crs patches when the module is loaded (it holds the "unresolved import" stub 0x7B2C88).
  match.py reads the import table of static.crs and accepts our `vtable for X` there if the patched place is the
  address point of X's primary vtable in the module (config/<version>/modules/<Module>.json).
- An inline virtual destructor (or any inline virtual function) is emitted with the vtable in every file that
  needs the vtable, which is a file that constructs the class. Its copy only exists once such a constructor or
  factory is written.
- ARMCC inlines a function that is not tiny only at a few call sites per file (about 7); with more, every
  call goes to an out-of-line copy. Its cost estimate counts the source form: a helper class around an
  intrinsic makes an inline function too expensive (nn::os `AtomicAdd` with `__ldrex`/`__strex` directly
  in the loop is inlined at every nex `ReleaseRef`, the version over `ExclusiveAccess` was not). An
  unused return value counts too (`ReleaseRef` returns nothing).
- The nex blobs (`*_Blob.cpp`) are real: the static initializers of the original are named after them
  (`__sti___25_RendezVousClient_Blob_cpp`).
- Open in nex (2026-12-22): the original never inlines `nex::Job::SetState` 0x3CC750 (45 callers, also
  `SetToReady` in the same file), our build inlines it at every call; tested with 3 to 100 callers, with
  `--multifile` over separate files and with `-O2`, `-Ospace`, `--no_inline` (worse: the original inlines
  the implicit constructors). Constructors and destructors of nex also store the vptr in another order
  (`~RefCountedObject`: vptr first; `MD5Checksum()`: members first, vptr literal loaded late), which no flag
  set reproduces. `-O2 -Otime` for the core blob: 37 instead of 88 matching functions. Probably nex was
  built with another compiler build; left as it is.
- Also open in nex: `Scheduler::GetInstance` (`Core::GetInstance` + null test) is inlined in the original
  core blob at over 100 call sites, but called out of line (0x3D7A2C) in the Messaging, MatchmakingClient,
  NATTraversal and Utility blobs. Our build does the reverse in the core blob: compiling prefixes of
  `nex_Core_Blob.cpp` shows that ARMCC inlines it while there are few call sites and stops at every site
  once `nex_NATTraversalEngine.cpp` (14 more) is included. The source form of the function (ternary, early
  return, local, explicit `inline`) does not change that, and defining it in `nex_Scheduler.cpp` instead of
  the header costs more than it gains (the RendezVous blobs inline it in the original). Another hint at
  other inlining limits of the compiler build of nex.
- `--no_data_reorder` gives the original order of the globals of applet (`CTR_Api.cpp`: the bools in
  definition order; with data reordering ARMCC moves `s_IsVramSaved` into a section of its own), but for
  the system modules of nn as a whole it loses more than it gains (gxlow, fs, os, ubl are reordered in the
  original); left with the default.
- With `--split_sections` ARMCC writes the code sections of an object sorted by their mangled names, and
  armlink keeps that order; the anonymous constants (`.constdata`, e.g. the member function pointers of
  `SetStep`) follow the order of the source. The order of the definitions therefore decides the offsets in
  the constant pools, not the order of the code.
- `nop; svc N; bx lr` or a `nop` at the end of a function followed by `svc N; bx lr`: a tail call of an
  out-of-line system call (`__asm` function in `svc_Api.cpp`) that lies directly behind the caller; armlink
  made the branch a `nop`. `ExitProcess` 0x11C7C4 exists twice: out of line (init, the entry code) and as the
  inline `__svc` `detail::ExitProcess` (applet).
- A constant that is computed at run time (`ldr r1, =X; rsb r1, r1, #0x8000000` instead of one folded
  immediate, `ldr r0, =0x100000` instead of `mov`) is the address of a symbol of the linker (ro: the end of the
  program 0xAFA000, the start and size of the code). They are `extern "C" u8 __name__[];` with the address in a
  comment line above (names ours); match.py reads such declarations like variables.
- A derived destructor that only destroys its base: callers in other files call the base destructor
  directly, so the derived destructor is `virtual ~X() {}` inline in the header.
- Hand-written assembly of the original is an armasm file (`*.s`, assembled by CMake's ASM language with
  `armasm`), not `__asm` functions in a .cpp: embedded functions get one section each with
  `--split_sections`, but the original loads constants from the literal pool of an earlier function
  (nn::jpeg `JpegMpDecoderAsm*`), which needs one `AREA` for all functions. Write such constants as
  `ldr rX, =value` and put `LTORG` where the original has its pools; armasm reuses an earlier pool entry
  in range. ac-decomp keeps its assembly files (`__exception.s`, `targsupp.s`) in `src/` beside the C
  sources in the same way.

## Data order inside a section

1. By size class: 1, 2, 4, 6, 8 bytes, then the larger ones (nex `StationURL` keys: `L"R"` with 4 bytes,
   `L"Ra"`/`L"Rp"`/`L"Pl"` with 6, `L"sid"`/`L"PID"` with 8 lie in three different places).
2. In a class: variables with an explicit initializer (also `= 0`, `= false`, `= NULL`), then statics with
   an initializer, then the uninitialised, constructed or dynamically initialised ones and guards.
3. By scope: global scope, static class members in the order of their declarations in the class definitions
   (classes in the order in which the translation unit declares them; the order of the definitions in the .cpp
   does not matter, so a wrong order inside a class is fixed by reordering the declarations), nested
   namespaces and classes before the variables of the enclosing namespace, namespace variables in the
   order of their definition, the unnamed namespace last.
4. An unreferenced external variable gets a section of its own. A gap in the middle of the original
   data means its only user was removed by armlink.
5. Zero-initialised objects larger than 8 bytes go to `.bss`, also with `= {0}`.
6. Unnamed constants in `.constdata` (member function pointers, the images of local aggregates) follow rule 1
   and, inside a size class, the order of their first use in the translation unit; the constants of inline
   functions defined in headers come first, in the order of the definitions (a used `void SetX() { m_p = &A::X; }`
   in a class body puts `&A::X` before every constant of the .cpp). The uses in the functions of one file share one
   constant; each file of a `--multifile` group and a template body have their own (ButtonActionControl's
   constructor has a second `&State_Normal` at 0x858274), and a comparison with a member function pointer
   (`m_p == &A::X`) needs none. With `--multifile` the files count in the order of the command line.
   Functions of several files that load the same unnamed constant from the original's `.rodata` were one
   compilation (scratchpad tool mfconst.py lists them; mfcmp.py compiles a group in every order and compares
   its `.constdata` with the original).

`const nn::Handle X;` is initialised dynamically; a constant handle is an aggregate
(`const nn::HandleValue X = {0};`).

So the original's data tells which variables had an initializer: a pointer that lies behind
uninitialised ones of its size class had none (the callbacks of `applet_Wrapper.cpp`), and an
initial value in the original's `.data` must be written (`s_ShaderManager` starts with -1, the
key derivation pointer of KerberosEncryption points to its default object). A literal of ours that
points to `.data` + offset where one of our variables starts refers to that variable; `match.py`
compares it with the variable's address, because a gap of the original (rule 4) moves everything
behind it.

Not reproducible: the gaps of rule 4 in `nex_Core_Blob` (the 0xFF byte at 0x96C910, 1000 at 0x96C988,
60000 at 0x96CA14, …), applet 0x975AD0, gxlow 0x97E8C8 (`"gsp::Lcd"`), fs 0x975F14, cec 0x975BB7/0x975BBE, pia 0x97F9F8. Their
variables were used only by functions armlink removed; every access through the base of such a
section after the gap has a different offset.

## Destructors and empty functions

- A vptr store in an apparently empty destructor: a member with an inline empty user destructor, or
  macro code that is empty in the release build.
- `nop` in a destructor chain or a function: the call of an empty function that is defined out of line
  in a .cpp (armlink removed the call).
- A missing empty base destructor: `virtual ~X() {}` inline in the header.
- A class whose empty destructor the original calls (a `nop` behind the construction of a local, a
  temporary built on the stack before an assignment, the destructor as argument of `__aeabi_vec_ctor` /
  `__aeabi_vec_dtor`) has a user destructor defined in its .cpp: `SvFgName::~SvFgName` 0x2F776C (+63).
  It also makes ARMCC build `x = T()` as a real temporary (`SvFgName(ID)` on the stack, `operator=`,
  destructor); a trivial destructor lets ARMCC assign the fields of `T()` directly. Open: the exchange
  bank of the player heads resets its `PlayerHeadBankKeyword` field by field in the original (7 functions).
- Any statement in a destructor body keeps the vptr store, even one that compiles to nothing
  (`(void)0`, a call of an empty inline function); an empty body or a lone `;` drops it. The original
  had debug code there whose release form is `(void)0`; we write `NEX_DEBUG_ONLY();` (`nex_Debug.h`,
  content unknown), like the release assert macros of other decomp projects.
- `mov r0, #imm` where a call with its arguments set up should be: armlink put the only instruction of
  a tiny function (`return true;`) in the place of the call. The function is out of line in another
  file than its callers; the body itself may be gone from the binary (nex
  `ServiceClient::UnregisterProtocol`).

## Results and locks

- `lsrs rX, rX, #31` is the free helper `IsFailure(result)` / `IsSuccess(result)`; `ands #0x80000000`
  or `and; cmp` is the member `result.IsFailure()`.
- `and r0, #0x80000000; cmp r0, #0; ldrsbge ...; movlt #0` is `return result.IsSuccess() ? x : false;`.
- `ldreq r0, =RESULT; moveq r1, pc; bleq ThrowFatalErrAll` is
  `if (!valid) { ThrowFatalErrAllIfFailure(nn::Result(RESULT_...)); }`.
- `mov r0, rX` before `Exit`/`Unlock` is a `ScopedLock`; the address built again is a manual
  `Enter`/`Exit` pair.
- `ands rX, r0, #0x80000000; bpl` followed by `mov r1, pc; lsrs r2, r0, #31; blne ThrowFatalErr*` is
  `nn::Result result = F(); if (result.IsFailure()) { ThrowFatalErrAllIfFailure(result); }`: the check
  before the helper (cfg `Initialize`/`IsDebugMode`, pl `MountGameCoin`).
- `ands r1, r0, #0x80000000` (r0 kept) before an early exit: the exit returns the result. camera
  `detail::LeaveApplication` returns `nn::Result` although no caller reads it.
- `mov r5, #0` early (an extra callee-saved register) and `mov r0, r5` at the end: the result is declared
  at the start of the function (`nn::Result result;`), assigned later and returned (pia `*Async`,
  `PacketHandler::Commit`).
- The literal of an error code loaded before a chain of tests: the tests are separate `if`s that return the
  same code (`if (m_CallContext.m_State == IN_PROGRESS) { return X; } if (... || ...) { return X; }`).
- A retry loop is `nn::Result result; for (;;) { result = F(); if (!IsBusy(result)) { break; } Wait(); }
  return result;`.
- The first error of a loop (`lsrs; beq; lsrs rX, rResult, #31; moveq`) is
  `if (r.IsFailure()) { if (result.IsSuccess()) { result = r; } }`; the same with `&&` gives `ands`.

## Expressions

- A member of a global struct read as `g_X.a.b` folds the whole offset into the literal (`ldr r0, =g_X+0x...`).
  Where the original loads the address of the sub-object and keeps the offset in the load (`ldr r0, =&g_X.a;
  ldr r0, [r0, #off]`), the source reads it over a local pointer to the sub-object (also inside an inline
  function). Example: `PlayerGetOwnSvPlayer()` in Player/dPlayerWork.h (310 sites over `&g_PlayerWork.own`, 14
  direct reads in dSvApi.cpp/dPlayerApi.cpp).

- An `Angle16` argument copied over the stack (`strh rX, [sp, #n]` ... `ldr r1, [sp, #n]`) is an `Angle16`
  object such as `actor->m_Rotation.y`; `math::Angle16::Make(static_cast<u16>(value))` gives `uxth r1, r0`.
- `push {r4, lr}; bl f; cmp r0, #0; movne r0, #1; pop {r4, pc}` for a bool function that forwards another bool
  function is `if (f()) { return true; } return false;`; `return f();`, `return f() ? true : false;`,
  `return f() != false;` and `return !!f();` all give the tail call `b f` (Base::CanCalc, BsScene::CanDraw).
- `push {r4, lr}` in a function without a call: the original called a function of one instruction and armlink put
  that instruction in place of the `bl` (`mov r0, #1` for Process::CanCalc). The source has the call; where we
  inline the callee (a header inline function), the original saw no body.
- Bits of a byte flag cleared with `and rX, rX, #imm8` (`#254`, `#207`) instead of `bic rX, rX, #1`: the mask was
  made in the type of the field before it was applied (`const T mask = T(~(1 << pos)); *bits &= mask;`). A mask
  of type `int` (`m_Flag &= ~FLAG_X`, also over an inline function with a mask parameter) gives `bic`. The layout
  code clears pane and material flags only this way (595 sites, no `bic` at Pane+0xB7), and sets a bit as
  `and #254; orr #1` also for a constant true: `nw::ut::SetBit`/`SetBits`/`ClearBits` in nw/ut/ut_Bit.h. Bitfields
  and plain `&= ~X` keep `bic` (906 sites).
- Open: `~TextAreaOneLine` (0x507C54) is called by the destructors of Chat/Birth/Friend/Comment and by its own
  deleting destructor's neighbours, but inlined into `~TextAreaOneLineComTitle` and into its own deleting
  destructor; all of them lie interleaved in one block. ARMCC inlines a base destructor into every derived one of
  the same compilation (explicit or implicit, before or after its definition, also with `--multifile`), so no
  layout of our files gives both; the same holds for `g3d::Model::~Model` (inlined only into SkeletalModel).
- `ldrb; ands r0, r0, #1; movne r0, #1` for a returned bit is `if (flags & 1) { return true; } return false;`
  (`return flags & 1;` gives `and r0, r0, #1`).
- `mov r1, #a; movne r1, #b` is a default with an `if` (`u16 bits = A; if (x) { bits = B; }`);
  `x ? B : A` gives `moveq; movne`.
- Loop and compare signs: `blt/ble/bgt` compare signed, `bcc/bls/bhi` unsigned. An enum without negative values
  is unsigned in ARMCC, so `for (s32 i = 0; i < SOME_NUM; ...)` against an enumerator compares unsigned; the
  original's `blt` needs a signed bound (an `s32` constant or `sead::CheckedArray::size()`, SoundMgr::Pause).
- Float compares after `vcmpe`: `bls` and `ble` differ only for unordered values, so the operator does not
  decide which one ARMCC picks; the shape of the `if` does. `if (a && !(h > l)) return; Block();` gives `bls`,
  `if (!a || h > l) Block();` gives `ble` (AStarForeachPreSisyoCB, FollowerAStarForeachCB).
- With an early return, the conditional instructions of the `if` body come first: `if (x) { return &a; } return NULL;`
  gives `addne; moveq`, `if (!x) { return NULL; } return &a;` gives `moveq; addne` (BsFtrMgr::GetTvReceptorLoader,
  GetPlayerActionInfo, AcFtr::Timer::Tick).
- A clamp `x++; if (x > 999) { x = 999; }` gives `ldrge; str` (the store unconditional); `if (x >= 1000) { x = 999; }`
  gives `ldrge; strge` (BsTimeBelWindow::AddCount0..2).
- A range check with a table: `if (i >= 6) { return 0; } return table[i];` gives `ldrcc; movcs; addcc; ldrhcc`,
  `return i < 6 ? table[i] : 0;` puts the `movcs` last (the gene getters of dFlowerGenes, SvShopZakka::GetNumItems).
- A constant loaded unconditionally but stored conditionally (`mov r2, #0; strbcc r2, [r0, r1]`) went through a
  parameter of an inlined function: `Mgr8::Clear(no)` is `SetData(no, 0)`; writing the `if` again gives `movcc`.
- `movcs r0, #0; and r0, r0, #255` (the truncation after the select) is `if (x >= K) { x = 0; } return x;` with
  a local of the loaded type; a second `return 0` gives `andcc` (AcFtr::GetRoomParam0).
- Stores through a local reference (`State& s = s_State; s.a = ...`) are scheduled differently from stores to the
  global itself (BsTimeBelWindow::StopLocal).
- An argument loaded from memory is set before an object pointer that comes from an inline member getter
  (`Core::GetInstance()->GetCallContextRegister()->GetCallContext(m_Id)`: `ldr r1` first), but after a direct field
  access (`->m_pCallContextRegister`: `ldr r0` first).
- A hand-written inline `operator=` that only calls the base (`base_type::operator=(other); return *this;`) makes
  ARMCC set r0 before r1 for the base call; the implicit one sets r1 first like the original (nex `qVector`:
  the DDL `operator=` match without the hand-written one; `qList` shows no difference and keeps its own).
- An empty enumeration as a parameter type makes ARMCC assume a small range and drop masks of high bits
  (`name & ~0x8000` in `SvFgName(SvFgName::ID)`); the original's `bic` shows that its enumeration covers them.
- A small member function that the original calls instead of inlining, and whose only copy lies in its own class's
  code region (between the functions of its .cpp), was a normal function of that .cpp, not an inline function of
  the header: define it there (`BsMenuMgr::Get` 0x6D29B4, `LoadSplit::IsSucceeded` 0x56B7E4).
  Copies in the collection areas (0x72xxxx–0x78xxxx, 0x13xxxx) say nothing about the file.
  (`script::ChoiceStandard::Stop`, called by the menus and inlined by `TalkSystem::StopChoice`: a `--multifile` group,
  see “Files”.)
- Open: in many `Player*` functions of dPlayerApi the original sets r0 (`mov r0, #4`) before r1 (`mov r1, #0`) for
  `PlayerGetActor(PLAYER_NO_MAX, false)`; a direct call always sets r1 first, whatever the parameter types or
  optimisation options. r0 comes first when the player number is the parameter of an inlined function with its own
  body (`static inline void F(PlayerNo p) { AcPlayer* a = PlayerGetActor(p, false); if (a == NULL) return; ... }`
  called as `F(4)`, or `inline bool Get(PlayerNo p, AcPlayer*& out)`), not with a one-line helper
  (`inline AcPlayer* G(PlayerNo p) { return PlayerGetActor(p, false); }`) and not through a default argument.
- Open: in all 79 `ChoiceSeq` tag handlers `m_Frame.InsertWord(GetInsert()->GetX(), tag)` the original sets
  `add r0, r4, #100` (the frame) before `mov r2, r5` (the tag); ARMCC sets r2 first for every form tried (member or
  base class frame, getter, reference or pointer parameters, locals, inline helper, member function pointer).
- An `and rX, rY, #255` that the original lacks shows that a parameter is byte-sized: the caller has extended a
  `u8` or a byte-ranged enum argument, so the callee need not mask it (`static_cast<PlayerNo>(u32)` masks). The packet
  handlers take `(PlayerNo sender, const void* data, u32 size, u32 target, u8 stage)`, the system packet handlers
  `(PlayerNo sender, const void* data, u32 size)` (the original's `DispatchSystemPacket` jumps with `bx r3`, so there
  is no fourth argument), the `PlayerStartTransaction*` wrappers a `u8` kind.
- `ldrb; cmp r0, #1` for a `bool` member is `m_IsJoined == true` (pia `Mesh`).
- `ldrh a; ldrh b; ldr base; add a, b; add base` is `base + (a + b)` (pia `LocalMessage::SetData`).
- A member function pointer `{fn, 0}` to a three-instruction function `ldr r1, [r0]; ldr r1, [r1, #N]; bx r1`:
  ARMCC represents a pointer to a virtual function as `{N, 1}`, so the original pointed to a non-virtual function
  that calls the virtual one (`ButtonActionControl::State_Custom` 0x2F617C calls slot 0x38; `SvStep<…>::Step_*`).
- A namespace-scope `const char* const X = "...";` is a pointer object in `.constdata` that every use loads
  (`ldr rX, =obj; ldr rY, [rX]`); a string written in the call is addressed pc-relative (`add rY, pc, #n`) or
  through its own literal. The original wrote the strings in the calls (ItemDragIconGroup "item_icon").
- Member function pointers: copied through a parameter of an inline function (`SetStep(&X::F, "X::F")`)
  they move with `ldm/stm` or `vldm/vstm`; `static_cast<F>(&X::F)` written in the function itself gives
  `ldrd/strd` from the constant. pia's `SetStep` stores through an inline member of the step
  (`m_Step.Set(function, name)`): the base register is then `&m_Step` (`add r0, r0, #32`; 12 functions).
  Open: the original loads the pointer with `ldr rX, =<start of the object's constant pool>` plus the offset
  in the load (`ldr r2, [r3, #64]; vldr s0, [r3, #68]`) even when the function uses only one constant; our
  build puts the offset into the literal (`vldmia`). Neither the order of the definitions nor other options
  (`-O2`, `-Ospace`, without `--split_sections`) change that.
- Open: access through `operator->` of an iterator that belongs to a class template (ngc
  `UnitList<RegexToken>::Iterator`) gives a different register choice than the original (`ldr ip` and
  both constants first); a non-template iterator gives the original's code. Not solved.

## Registers

- Registers follow the weight of a value (number of uses): more uses, lower register. A named local
  variable can change the weight; a value compared after being stored in a named variable is loaded first
  (`cmp r1, r0` with the field in r1).
- The arguments of a call are evaluated from right to left.

## IPC commands (nn::os::detail, `os_IpcCommand.h`)

- The command header is a constant in each function; the statements follow the order of the words
  (header first).
- Small or large parameters (`u8`, `u16`, `bool`, enums, `u64`) are written with
  `SetIpcParameter(&command[n], value)`; they go over the stack and back. Shared inline bodies take their
  parameters as `const T&` too. Structures that fill whole words are assigned directly
  (`*reinterpret_cast<T*>(&command[n]) = value;`), except where the original copies them like a parameter.
- Returned structures are read with `GetIpcParameter<T>(&command[n])` (a reference); a single byte is read
  as a byte (`*reinterpret_cast<u8*>(&command[2])`).
- Translation descriptors are written by the helpers (`SetIpcStaticBuffer`, `SetIpcReadBuffer`,
  `SetIpcWriteBuffer`, `SetIpcProcessId`, `SetIpcCopyHandle`): descriptor first, then the address.
- The index 0 of the first static buffer, of the receive buffers and of copy handles comes from an
  `IpcIndex` declared directly after `GetIpcCommandBuffer()`.
- Receive buffers are saved and restored as a structure by `IpcReceiveBuffers<N>` in an inner block
  around `SendSyncRequest`.
- Session helpers take `const nn::Handle&`.

## Library calls

- ARMCC calls `__aeabi_memcpy`, `__aeabi_memcpy4`, `__aeabi_memclr`, ...; the original names the same code
  `memcpy` (0x2F85E4), `__rt_memcpy_w`, `__rt_memclr`, ... `tools/decomp/addresses.py` maps the names.
- Some pia files call `nnnstdMemCpy` / `nnnstdMemMove` instead of `memcpy` / `memmove`; the call target
  shows which one.

## Constants

- A constant bound to a `const T&` parameter (nex `qResult(const int&)`) is loaded from an object when it
  is a `const int` variable or a `static const` member; the original folds it or makes a temporary on
  the stack, so such constants are enumerators (nex result codes, `qResult::SUCCESS`).

## String literals

- ARMCC puts the literals of a function behind its code (`add rX, pc, #n`). A literal that the original
  loads with `ldr rX, =` from `.rodata` is not a literal of this function:
  - a named constant array (`const wchar_t KEY[] = L"sid";`, in `.constdata`, after other constants of
    the file; nex `StationURL::KEY_*`),
  - or the literal of another function that ARMCC also emits out of line and inlined here: a function
    with external linkage in the same file (nex `OutputFormat::AppendText`, removed by armlink) or the
    out-of-line default constructor `String()` (its `L""`). Such a function uses `ldr` in its own copy too.
- Identical literals in `.conststring`/`.constwstring` are merged by armlink across all files.

## Other patterns

- pia swaps bytes in two steps (`rev16; ror #16`, 64 bits in three), nex with one `rev`.
- `cmp #2; cmpne #3; cmpne #4; ldreq; bne` is the positive form
  `if (type == X && IsFinished()) { return result; } return INVALID;`.
- Open: an argument kept in `ip` (`mov ip, r0; ... mov r1, ip`) around the literal of `this` (os
  `AllocateFromMemoryBlockSpace`/`AllocateFromSharedMemorySpace`): the object is evaluated before the
  arguments; only a local reference (`AddressSpaceManager& space = s_X;`) reproduces it, an inline accessor
  does not. Left as it is. Similar: the `this` adjustment before `&local` (fs `FileStream::Read`), the handle
  load as `ldreq` before the branch (os `Thread::FinalizeImpl`).
- `nninitRegion` 0x100024 (`cmp; strcc [r0], #4; bcc`) is hand-written assembly like the entry code in front
  of it; as C it needs an artificial `while (true) { if (p >= end) break; ... }`. Left as C.
- Enumerations are as wide as their values need: a 16-bit enumeration has an enumerator above 0xFF.
- Iterators returned by value: `for (It it = l.Begin(); it != l.End(); ++it)` computes the end every
  time; `It end = l.End();` before the loop computes it once.
