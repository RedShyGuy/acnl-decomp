# Matching with ARMCC: what the code generation tells about the source

The original was built with ARMCC 4.1 (Build 1049). This page collects what a difference between our
code and the original says about the source. Every rule here was confirmed on several functions; a
rule is a hint where to look, it never justifies writing code that is wrong or unusual.

## Flags

    --cpu=MPCore --fpu=VFPv2 --apcs=/hardfp/interwork -O3 -Otime --split_sections --signed_chars --gnu
    --debug --no_debug_macros --no_multibyte_chars
    C++: --cpp --no_exceptions --rtti     C: --c99     *Thumb.cpp: --thumb

Optimization levels, matching functions per library in the first samples (2026-12-21):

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

`-O3 -Otime` is used for everything (nn is undecided, parts of it may be `-O2`) except the Thumb code of the C
library (`lib/clib/**/*Thumb.cpp`), which is `-O2 -Ospace`: only then the deleting destructors of the type_info
classes call the complete ones and the derived destructors call `~__class_type_info` (116 instead of 107 functions
of clib; `-O3 -Ospace` 115, `-O1 -Ospace` 109; the ARM files of clib lose with it, 113, and the Thumb files of the
game too). `--debug` (486 functions) changes nothing; `--fpmode=fast` only removes the errno check of `sqrtf`, which
the original does not have (see "ssys::ma::Vec3").

Open: the original calls `sprintf`, `swprintf` and `vsnprintf` of the C library itself (sead, pia, mw, imgdb,
nw::ut), where our ARMCC calls `__2sprintf` (with references to the `_printf_*` parts it needs) and
`__c89vsnprintf`. `--library_interface=aeabi_clib` gives the plain names but also turns `__hardfp_sinf`/`floorf`
into `sinf`/`floorf` and changes the ctype tests (`__rt_ctype_table`), which the original has (measured: 9 lost);
rvct30/31/40 and their `_c90` variants keep a specialised sprintf. Declaring the functions in a namespace or calling
them as `std::` does not change it.

Deleting destructors (2026-12-27): about 870 deleting destructors of the original call the complete destructor
(`push {r4, lr}; bl ~X; pop; b operator delete`) where ours inline it. That is mostly a symptom: the original's
complete destructor is much bigger (it inlines the destructors of members and bases that ours calls, e.g.
`~SoundTvBase` 416 bytes against our 172), and ARMCC inlines only small ones into the deleting destructor. Fix the
complete destructor first. (Flags do not help: on the Sound files `-O2 -Otime`, `-O3 -Ospace` and
`-O3 --no_autoinline` all lose more than they gain.)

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
- Upcasts and member pointers in front of a call (2026-12-31, with pull request 5): `mov r0, <object>` before `mov r1,
  <argument>` where our plain call has them the other way round means that the original held the object in a pointer of
  its own (`ssys::st::List* nodes = this; nodes->PushBack(node);`) or called a small inline member of the owner
  (`m_pButton->SetInactive(true)` for `m_pButton->m_Control.SetButtonInactive(0, true)`). Try the inline member first.
- `GetRandom` 0x2FF63C returns `s32`: the compares of its result with a percentage are signed.
- Order of the definitions (2026-12-26, tested with a small file): ARMCC creates the `{fn, 0}` constants of member
  function pointers (`Change(&X::State_Y)`, `IsState(&X::State_Y)`) in `.constdata` in the order of their first use
  in the source text, whatever the flags. The code itself it emits in the order of the declarations of the class
  (without `--split_sections`; with it, the sections are sorted by name). So the order of the functions in the
  original binary is the order of the declarations, and the order of the definitions in the original .cpp shows
  only in the constant block: there the definitions are ordered so that the first uses come in the order of the
  original's block (BsMenuMyDesignDreamPresent: the state functions in the order of the state table). Tool:
  `tools/decomp/reorder_defs.py` (plans and applies the reorder; it stops where the order inside one function is wrong, as in
  State_SlotOut, whose branch for the right button comes first in the original). An `inline` member function
  of the header creates its constants before those of the .cpp even when it is never used (tested), so a block that
  starts with constants no function of the .cpp uses first (WaitIcon, CatalogBase: In and Out) points to such a
  function of the original header. Applied 2026-12-26 to 73 files (+35 matches, none lost).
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
- libms (2026-12-26): the C functions of the original lie in alphabetical order across what were our files
  lms_Common/Flow/Message/Project (LMS_CloseFlow, LMS_GetAttribute, LMS_GetBranchCases, LMS_GetColor, ...,
  LMSi_SearchBlockByName at 0x159A5C-0x15A4FC), and neighbours call each other instead of inlining
  (LMSi_GetBlock calls LMSi_MemCmp, the wrapper LMS_GetBlock 0x15A308 is a tail call by `nop`). So libms has one
  file per function, named after it (`lib/libms/src/libms/LMS_*.cpp`, `LMSi_*.cpp`); +5 matches. The two functions
  the original inlines are in the file of their caller: LMS_GetFlowNode with LMS_GetBranchCases (both match),
  LMS_GetText with LMS_GetTextByLabel. LMS_GetAttribute, LMS_GetTextByLabel and the label searches differ only in
  register choice (tried: C instead of C++, operand orders, offset variables,
  helpers with a block index; the hash index loop is `for (;;) { s8 c = label[i]; if (c == 0) break; ... }`).
  Compiler of libms (2026-12-26): of the 4.1 builds tested (514, 561, 631, 713, 791, ... 1454) 631 and later give
  the same 59 matches. LMS_GetTextIndexByLabel/LMS_GetFlowEntryIndex push their registers before the first test in
  the original (`push; mov r4, #0; mov r9, r1; ldr; cmn; beq <pop>`): 514/561 do that, 631 and later move the early
  return in front of the push (`bxeq lr`), while the rest of the code matches only 631 and later. So libms was very
  likely built with a 4.1 build between 562 and 630 (none public; RVCT 4.0 patches 591/650/697 are older 4.0 builds).
  The scored source search tools/decomp/permsearch.py (equivalent rewrites of one function, scored against the original)
  found `const LMS_BinaryBlock* blocks = flow->common.blocks;` for LMS_GetFlowNode and, in LMS_GetBranchCases, the
  block pointer taken after LMSi_GetFlowNodeNum and before the node (the original loads blocks and flw3 with one
  `ldm` and computes the block before the -1 test). 61 of 67 match.
- More calls the original makes and we inline, still open (2026-12-23; scratchpad tool inlined2.py lists them per
  object): nex's `MemoryManager::Allocate` 0x361FA0 is called 376 times from the core blob although it uses the
  blob's data base 0x96C910; with `-O2` or `-Ospace` ARMCC keeps 266-297 of these calls, but nex compiled that way
  loses 400-650 matches, so nex stays `-O3 -Otime`. dSvCensus.cpp is solved (2026-12-31), see "The census file" below.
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
  A second cause: a local whose address is taken (`GLint isRunning; nngxGetCmdlistParameteri(..., &isRunning)`)
  stays live to the end of its scope, so ARMCC makes no tail call while it is in function scope. In the original
  such a local sits in a block of its own (sead `DoubleCmdGameFrameworkCtrNw4c::swapBuffer_`,
  `UlcdDoubleCmdGameFrameworkCtrNw4c::swapBuffer_`).
- Functions that the original always calls belong in the .cpp, not inline in the header.
  Many small helpers that have copies in the shared areas are called by every user in the original, also by the
  functions of their own file (`stage::GetCurrent` from about 800 functions, `stage::IsKind`, `time::GetCurrentDate`,
  `ssys::ma::lyt::Animation::IsDone`, `HeapAllocator::DestroyHeap`, the `HumanModel::GetAnim*` getters, `UiMgr::Begin`/
  `End`/`ReadWord`, `ItemDragWindow::IsMoving`): ARMCC inlines every inline function of a header, so they are declared in
  the header and defined at the end of their .cpp (behind their callers there). Finder: scratchpad `calledinl.py` (header
  functions with an address that the original calls with `bl`, by the number of callers that do not match). About +450.
  - A function that becomes smaller this way may now be inlined into its only caller of the file, which the original
    calls (open: `AcPlayer::EndWalk` in `EndNetWalk`, `fgobj::RequestThrow` and `PlaceHole` in their `…Entry`
    functions).
- A function inlined by one file but called by all others was defined in a file of the same `--multifile` group as
  the inlining one: `ChoiceStandard::Stop`/`SetItem`/`Start` are inlined by `TalkSystem::StopChoice`/`SetChoiceItem`/
  `StartChoice` and called by the menus, so dChoiceStandard.cpp and dTalkSystem.cpp are one group
  (`cmake/multifile_groups.txt`). The same for a base constructor that one derived constructor inlines and all others
  call: `g3d::Func()` inlines `TransformNode()` (dTransformNode.cpp + dFunc.cpp), `WordCPtrSv` inlines
  `WordCPtr(const char16*, u32)` (dWordCPtr.cpp + dWordCPtrSv.cpp).
- Parameters that the callers pass as whole words without narrowing them are words in the original, whatever another
  source says: `fgobj::RequestPlace` takes x and z as `s32` (libgarden: `u8`); with `u8` ARMCC masks them with
  `and #255` in every caller.
- A large inline helper shared by two thin wrappers is kept out of line, and ARMCC inlines the wrappers
  instead (their callers then call the helper). If the original's wrappers contain the whole body, the original
  had no shared helper: write the body in each function (`BsHandItem::Item::MoveNpc`/`MoveNpc2`,
  `CalcNpcTarget`/`CalcNpc2Target`, +14 in dBsHandItem.cpp). The same goes for the reloads: the copied body
  of `CalcNpcTarget` loads `m_Npc` again for the hand, like `CalcNpc2Target`.
- The order of the definitions in a file does not decide inlining: with -O3 -Otime ARMCC inlines a small function
  of the same file also when its body comes after the call (tested; sorting dAcPlayerAction.cpp by the original
  addresses changed no function). What decides is whether the body is visible in the translation unit at all: a
  function the original calls from other files is defined in its .cpp, not inline in the header. A template member
  that the original calls out of line is declared in the class and defined outside it, next to its explicit
  instantiation (`nn::Result::ConstRange<...>::Includes` in nfp/CTR/CTR_Api.cpp).
  Never force it with `noinline` or similar attributes.
- A function that the original calls at some call sites and inlines at others was inline in its header: ARMCC
  decides per call site. Moving it into its .cpp loses the inlining sites (tested: `nw::lyt::Pane::SetTranslate`,
  inlined in `BsHandCursor::SetPosition` and `BsMenuBulletinBoard`, called from DragIconNode; the nex `GetInstance`
  functions; `~NpcSimpleModel`, inlined into the destructors of its derived classes). Only functions that every
  caller in other files calls belong into the .cpp.
- Multifile groups from the data: ARMCC puts a variable that its own translation unit never uses into a section of
  its own. When the original has such a variable inside the block of another file, the file that uses it was in
  the same translation unit: stage_Api.cpp + dTransitionMgr.cpp + stage_Command.cpp (s_pShopNameA/B and
  s_ZeroRotation in the stage block 0x958340, +17), cfl_Database.cpp + cfl_Net.cpp (s_NetMagicN), the TourDesk and
  NpcTalkRecept files. A group of all cfl files was worse (-12: ARMCC then inlines across files where the original
  calls). Variables only next to a block are no evidence (neighbouring translation units).
- ARMCC addresses every variable of its translation unit through the base of the section, also in a `--multifile`
  group (all files share one `.data`; tested). A literal that is the address of the variable itself (odd for a
  `bool`) means the variable is in a section of its own or defined in another translation unit.
  - Open: the `SoundMgr` flags of the Sea/River/RoomMusic facades (0x0094F454..56) are loaded that way in
    dSoundMgrApi, while the Live pair (0x0094F452/53) and the Barcarolle pair (0x0094F448/49) are each one base with
    `[r0, #1]`: so they were defined outside the facade's file (the pairs as small objects of two flags). Which file
    defined them is not known; 12 facade functions differ only by that.
- Open: the order ARMCC gives the variables of a section. Small ones (up to 8 bytes) come first, larger ones in the
  order of their definitions in small tests, but in stage_Api.o the 16-byte command tables come before s_Infos
  although they are defined after it, and the original .bss of BsFlag/FlagFunctor follows neither the definition
  order nor the order of its static initializer. Many near matches only differ in such data offsets.
- A template defined in the ARM part of a file and used in a `#pragma thumb` function is not inlined there: the
  Thumb code calls a copy, ARM code inlines it (SmallBitArray<N>, the day change calls the copies 0x814E7C.. through
  veneers).
- `memset(p, on ? 0xFF : 0, n)` becomes one call; the original's copies write `if (on) memset(p, 0xFF, n); else
  memset(p, 0, n);`, where ARMCC inlines the zero case (SmallBitArray<N>::SetAll).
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
- Open (2026-12-25): nop entries that fall into a larger function of the same file, called from other files:
  0x4C6A9C in front of `nw::snd TaskManager::RemoveTaskById` (written as `CancelTaskById`, the stream loader calls
  it), 0x2E98F0 in front of `~SoundObjWithMelody` (the destructor of `AudioObjDoor`), 0x624AF8 `~AvatarInfoBase` in
  front of `~Principal`. ARMCC inlines the larger function into the wrapper in every order of the definitions
  (a later definition is inlined too), so the wrapper only matches where its callee is not in the compilation.
- A function whose start lies before its `push` (ARMCC moves the argument setup of the first call in front of
  it: `mov r2, #N; add r1, r0, #24; push`): symbols.json may name the `push`, then the function and the one in
  front of it have wrong sizes (`WordFix<4>()`/`<70>()`).
- A copy of a whole small struct with its padding (`ldm/stm` inline, `ldrd/ldr/str/strd` out of line) is
  `std::memcpy(this, &other, sizeof(*this))` in its assignment (`script::WordInfo`); memberwise copies give
  `ldrb/strb` and `ldr/str`.
- Filling an array in a loop that ARMCC unrolls twice and counts down (`subs; strh [rX, #2]; strh [rX, #4]!`) is
  `T* p = a; for (u32 i = N; i != 0; i--) { *p++ = v; }`; `a[i] = v` over an index unrolls fully (small N) or
  keeps two counters.
- Which instances of a template see a helper's body tells their file: the WordFix instances whose Copy/Clear/
  constructor inline the WordInfo functions (sizes 1, 2, 13, 17, 22, 29, 36, 45, 57, 85, 109, 400, 1536) were made
  in the file of WordInfo, the others call them. Only the sizes with an explicit constructor specialization get
  their code there in our build (explicit instantiations of inline members emit nothing).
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
  sead's `seadMathCtrAsm.s` (41 *CalcCtr functions, one `AREA`): four functions share the 0.0 of one
  pool (behind Matrix34::inverseTranspose), and some pools are not in the order of the first use, so the
  literals there are labelled words (`L_<address>` + `DCD`) at the place of the original pool; `vldr.f32
  sX, =value` would put them in the order of use. The tables they read stay C++ (`seadMathTables.cpp`).

- Missing starts behind a function (2026-12-27): a function whose bytes equal the start of the original (match.py
  `prefix`) and whose original continues behind a return, an unconditional branch or a literal with an instruction
  (`bx lr`, a `nop` entry, `push`, a tail-called handler) ends there: no branch of ours goes past our end, so the rest
  is another function that symbols.json did not know. 287 such starts were added (scratchpad hi/prefscan.py); 286
  functions matched with them. The rest of the `prefix` list continues into data or with a fall-through.
- A call of a known copy of a function (`// 0x... (copy)`) counts as a call of the function (match.py
  `addresses.COPY_OF`): ARMCC emitted the copies and armlink's choice of one per caller depends on the layout of the
  original files (SvPlayerHouseList::Get 0x3180C8, ItemDragWindow::GetIconNode 0x719858).

- Module classes (2026-12-27): a factory `Process::Create<T>` passes the size of T to `operator new`
  (`mov r0, #size` or a literal behind the code). Until a module class is decompiled, it ends with
  `u8 m_UnknownXXX[N]; // 0xXXX the members of the module class (not decompiled yet)` up to that size and an
  `ASSERT_SIZE` with the size of the original (303 classes; replace the block by the members when the module is
  decompiled).
- A data block that the original addresses from a variable in the middle of ours belongs to another file from
  there on: the process tables of ProcessManager (0x9762B4) are their own file `dProcessManagerTables.cpp`.
- libms: the C++ wrappers at 0x159xxx fall into their C functions; a wrapper in the file of its C function is
  inlined into it, so they are defined in `libms.cpp`.

- Which callees the original inlines: scratchpad ourcalls.py lists the functions that our non-matching functions
  call and the original does not call there (counted per callee); `find_refs.py` then counts the original's calls
  of the callee. A callee that the original calls almost nowhere is inline in its header (`~WordPtr`, `~MsgEngine`,
  `ObjectResource()`, `Actor()`, `ResourceGetSklVis()`, `~DragIconGroup`: +137, a few callers that call the
  out-of-line copy are lost). It does not pay when the callers differ for other reasons too (tested and taken back:
  the constructors of ResourceLoadAsyncSkeletal, ResourceGetSkeletal, VisibilityAnim, AcInsectFieldBase,
  AcInsectFieldFly: +1, -5).
- Class templates are defined in their header: the members of `SoundObj<N>` were in dSoundObj.cpp with explicit
  instantiations; in the header the users inline the destructor as the original does (+15, -2; the explicit
  instantiations with their addresses stay in the .cpp).
- Not every never-called destructor can become inline: when the class's deleting destructor is called (or its
  callers differ for other reasons), the users that called the out-of-line copy are lost. Kept inline: `~ComTitle`,
  `~WaitIcon`, `~ButtonActionControlTouchOkAnmSwitch`, `nw::font::TagProcessorBase<T>` (+26, -3); taken back:
  pia `InetAddress` (called from many places), `CameraShutter`, `PhotoBoxFrame`, `ButtonActionControlEx`,
  `BsLightFixBase`, `WordCPtr`, sead `StringPrintOutput` (+12, -30).
- Function starts that symbols.json lacks make the original look too big ("size"/"prefix"): every address of our
  sources that is no start is checked against the word in front of it (an unconditional return, `b`, `nop` or a
  literal pool word = a real start; 698 added) and every function whose original returns early and pushes again
  without a branch across (scratchpad hi/dtorstarts.py, 79 added). ARMCC may load a literal before the `push`: the
  start is the `ldr` in front of it (0x001BA3C4, 0x0071C0D4, 0x00795FA8).
- The script tag handlers that pass the phrase of their system read it into a local first
  (`TalkPhrase* phrase = m_pOwner->m_pPhrase; InsertWord2AC(phrase, tag, 13, 7);`); the direct
  `m_pOwner->m_pPhrase` argument and the inline `GetPhrase()` load it after the constants (+52). Open: the 56-byte
  handlers `m_Frame.InsertWordEx(GetInsert()->GetX(), tag)` set `r0 = &m_Frame` before `r2 = tag` in the original;
  no source form (locals, references, the frame as base, other compiler builds) does that.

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

A variable of another class in the middle of a block was defined in the file of the block: `BsMenuTab::s_Flags`
0x950D68 lies between the BsMenuMgr statics, defined in dBsMenuMgr.cpp with `= 0`, and the BsMenuMgr words behind it
have no initializer (rule 2: the initialised ones of every class of a size class come before the uninitialised ones).
Compiling dBsMenuMgr.cpp and dBsMenuTab.cpp as one `--multifile` group gives the same data but makes ARMCC inline
`Mode<BsMenuTab>::Change` in nine states that call it in the original (+39 / -9 against +46 / 0).

`const nn::Handle X;` is initialised dynamically; a constant handle is an aggregate
(`const nn::HandleValue X = {0};`).

So the original's data tells which variables had an initializer: a pointer that lies behind
uninitialised ones of its size class had none (the callbacks of `applet_Wrapper.cpp`), and an
initial value in the original's `.data` must be written (`s_ShaderManager` starts with -1, the
key derivation pointer of KerberosEncryption points to its default object). A literal of ours that
points to `.data` + offset where one of our variables starts refers to that variable; `match.py`
compares it with the variable's address, because a gap of the original (rule 4) moves everything
behind it.


Examples of these rules: `BsBalloonChat::s_pInstance = NULL` puts the pointer in front of `g_BalloonItem` (a
constructed object), as in the original; `g_FlagCenterKind0`, the names of the bulletin board and
`s_ResourceFileNames` of nw::lyt were defined in the order of their addresses (rule 3, the definitions of one
namespace); the allocator of dNetCec is a variable of `net::cec` (its class is in the unnamed namespace, the
variable is not: a nested namespace would put it in front of the pointers), and the unused `f32` of dSvFgName.cpp is
in the unnamed namespace (it lies behind the statics of SvFgName, but the static initializer computes it first,
so it is defined first). A block of one file that another file addresses through its base (the save thread:
dSvProc.cpp and dSaveProcess.cpp, whose functions read `g_SvIdentity` and its file name, rule 4) is one
`--multifile` group.

Not reproducible: the gaps of rule 4 in `nex_Core_Blob` (the 0xFF byte at 0x96C910, 1000 at 0x96C988,
60000 at 0x96CA14, …), applet 0x975AD0, gxlow 0x97E8C8 (`"gsp::Lcd"`), fs 0x975F14, cec 0x975BB7/0x975BBE, pia 0x97F9F8. Their
variables were used only by functions armlink removed; every access through the base of such a
section after the gap has a different offset.

- A flag that the original reads with `ldrb` and no normalization (cfl `s_HDMode`/`s_DatabaseRepairable`/
  `s_DatabaseMounted`, g3d `s_IsRendering`) is `u8`, and so is the getter that returns it (C-library style);
  with `--signed_chars` a `bool` is read with `ldrsb`.

## Destructors and empty functions

- A local object whose class has an empty destructor that the original calls ends with `mov r0, sp; nop` (or
  `add r0, sp, #k; nop`): the destructor is out of line in the class's .cpp (SvFgNameSet, Vector2i 0x52F798).
  Define it in front of the functions of that file that hold a static of the class: when ARMCC has seen the empty
  body, it does not register the static with __aeabi_atexit (Vector2i::Zero, as in the original).
- In Thumb code armlink replaces the call of an empty function (`__cxa_guard_release`) by two Thumb nops;
  match.py accepts them when our callee is only `bx lr`.

- An empty base destructor that the derived destructors end in `bx lr` for (instead of `b ~Base`) is inline in
  the base's header (sead Camera/Projection/Controller/AudioResetter/LogicalFrameBuffer, CameraBase). Check the
  callers first: a call of an empty function is a `nop` in the original (armlink), which find_refs does not see.
  Where the original has that `nop` for a derived destructor (g3d::Camera for ~PerspectiveProjection, BsCamera for
  ~CameraCatalog), the derived destructor is out of line in its .cpp; script::WordCPtr stays out of line (locals
  and members of other files call it).
- Thumb code that calls ARM code: our `bl` becomes the original's `blx` (armlink); match.py ignores that bit and
  checks the target.
- An Angle16 shifted to its high byte: the original often shifts it signed (`asr`):
  `data->angle = static_cast<s16>(angle.value) >> 8;` (StartRodFishShow, StartCeremonyTreePut).

- `match.py` accepts the address of another copy of a function (`// 0x... (copy)`) or of ARMCC's helper `b f`
  as a literal (the element destructor of `__aeabi_vec_dtor`: 0x001CC0BC for `WordFix<33u>`, 0x006EF8AC for
  `RenderGarden`), and a call of a `nop` in front of the callee (an entry whose first call armlink removed, e.g.
  0x0012624C in front of `FileData::Load`, 0x002E98F0 in front of `~SoundObjWithMelody`).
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
- The same for the result of a call: `&GetGardenPlus()->data.townData.townFlags` folds into one literal
  (`ldr r1, =0x621CF; add r0, r0, r1`); the original's `add r0, r0, #0x80; ldr r1, =0x6214F; add r0, r0, r1`
  comes from a local `SvGardenData* data = &GetGardenPlus()->data;` (also inside an inline function, not from an
  inline function that returns the address directly). 174 of the 967 calls of `GetGardenPlus` in the original have
  the separate `+0x80` (VisitorLocalInfo::GetTownFlags/SetupTownFlags).
  The same holds one level deeper: `add r0, #0x62000; add r0, #0x250; ldrb r0, [r0, #20]` is a local pointer to
  `shops` or `shops.shopZakka` (base + 0x62250), a chain `+0x62250, +0x4494, [#16]` two pointers (`shops`, then
  `&shops->leif`); the folded form is a literal (`ldr r1, =K; ldrb r0, [r0, r1]`). The initiative tests in
  dSvInitiativeInfo.cpp are written with such locals.
- `and r1, rX, #255` right before a call (after the other arguments are built) narrows a wider value to an `u8`
  parameter of the callee: 38 of the 52 callers of `Func302030(SvPlayerData*, u8)` do it. A narrowing at the top
  of the function (`and r4, r1, #255`) is a wider parameter of an inline helper that takes an `u8`.
- A bit field returned as `bool` gives `and r0, r0, #0x80; lsr r0, r0, #7`; `lsr r0, r0, #7` alone is the bit
  returned from a function with an integer return type (the initiative tests return `u32`).
- `return a && f();` normalizes the result of `f` (`cmp r0, #0; movne r0, #1`); the original's tail call `b f`
  comes from `if (!a) { return false; } return f();`.
- A struct with alignment 2 and an odd payload (SvPlayerOutfit: 8 SvFgName + u8 = 0x21) is 0x22 bytes with its
  tail padding: `__aeabi_vec_dtor` with an element size of 34, and the next member 0x22 behind it. A byte "pad"
  member behind such a struct is its tail padding, not a field.
- ARMCC tail-calls a void member function at the end of a void function (`b`), whatever its return type;
  VisitorLocalInfo::SetupFlags/ResetFlags call `Flags::ClearAll` 0x002BBA7C with `push; bl; pop` in the original
  (open).
- The guard variables of the function statics of one file are in the original not in the order of their
  functions (VisitorLocalInfo: the guard of GetFlags before those of GetByte41/GetByte42, ours in the order of the
  functions; open). The class statics `s_pInstance`/`s_pSingletonDisposer` lie before the guards, so they have
  `= NULL` (rule 2 of the data order).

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

- `if (Attach(...)) { m_X = b; return true; } return false;` gives the original's `movne r0, #1`; returning
  the result of the call does not (nn::snd DspFxReverb::Attach).
- An early return with the same result (`if (!x) { return SUCCESS; } ...; return SUCCESS;`) gives the
  original's `moveq r0, #2` before the branch (three Draw functions).
- A `const` local copy of a returned struct is read with `ldrb`; a non-`const` one with `ldr; and #255`
  (FieldAttributeParts in dFdInfo).
- `memset(x, 0, 2)` gives one `strh`, `memset(x, -1, n)` gives `mvn r2, #0` (StreamTrackInfo).
- A parameter that the original masks first (`and r0, #255`) is a `u32` that the function narrows
  (AcInsectFishPlate::MakeArg, AcObjectBase::MakeCreateArg).
- An argument that the callee does not read (`this` in r1 for MailMgr::End) is an unused parameter of the
  callee.

## Registers

- Registers follow the weight of a value (number of uses): more uses, lower register. A named local
  variable can change the weight; a value compared after being stored in a named variable is loaded first
  (`cmp r1, r0` with the field in r1).
- The arguments of a call are evaluated from right to left.
- A pointer argument built from a call and two `add`s (`bl GetGardenPlus; add r0, #0x29000; mov r1, rI; add r0,
  #0x2A4; bl Func300928`) comes from a named local (`SvGardenPlus* plus = GetGardenPlus();`): without it the two
  `add`s stand together before the `mov`; an inline helper does not split them (tested). When the other argument is
  itself a call (`stage::GetNpcHouseIndex(...)`), it is evaluated first and the split comes without a local
  (AcFtrAudio::BeginSubTalk). Matches: BsNpcMgr::SetupAccessory, Func5BE63C.
- Constant arguments are set from right to left (`mov r1, #0; mov r0, #4; bl f`). The opposite order
  (`mov r0, #4; mov r1, #0`) after the parameters of the caller were saved comes from an inlined forwarder
  `g(a, b) { return f(a, b); }`: its parameters are assigned in order. Example: the functions of dPlayerApi.cpp
  get the own player over `PlayerGetActorEntry` (0x5C3E9C, armlink replaced its tail call by a nop); calls with
  a variable player or `includeHidden = true` and a few calls at the very start of a function without
  parameters call `PlayerGetActor` directly (both give the same code otherwise). Open: AcPlayer::StingByBee,
  PlayerStartScorpionBiteFaint and PlayerStartPutawayHeldItem (in dAcPlayerAction) have the order too, but
  other files call 0x5C3E9C out of line, so the forwarder is not a header inline.
- A virtual call with a constant argument: a direct `m_p->F(1)` loads the vtable first (`ldr r1, [r0]; ldr r2, [r1,
  #n]; mov r1, #1`); the same call inside an inlined member function of the caller that gets the value as a
  parameter (`void Helper(u32 i) { m_r = m_p->F(i); }`, `Helper(1)`) sets the argument first and loads the vtable
  into r2 (`mov r1, #1; ldr r2, [r0]; ldr r2, [r2, #n]`), like the original's 22 InsertSearcher::Tag18_* (helper
  `SearchTag5_32`). A forwarder on the callee's class or a free function does not do it (tested). Likewise
  `TTreeNode<T>::pushBackChild(TTreeNode*)` forwards to `TreeNode::pushBackChild` (MethodTreeNode: the `this`
  adjustment comes before the null test of the argument).
- A converted value used by several calls (`sxtb r0, r4; mov r4, r0` before the first call) is written as the
  cast at each use (`SetAuxReturnVolume(static_cast<AuxBusId>(bus), 1.0f); return SetEffect(static_cast<AuxBusId>
  (bus), pEffect);`); a local `const AuxBusId busId = static_cast<AuxBusId>(bus);` converts into the callee-saved
  register first (`sxtb r4, r4; mov r0, r4`). Matches: the six nw::snd HardwareManager::AppendEffect/Initialize.
  The permuter has this as the rewrite `castuse`.
- The instance of a singleton in a local first (`SoundMgr* mgr = s_pInstance; mgr->m_BgmMgr.StopJingle(frames);`,
  `NetGameMgr* mgr = NetGameMgr::s_pInstance;`) loads the instance into a free register before the arguments
  (`ldr r2, =s_pInstance; mov r1, r0; ldr r2, [r2]; add r0, r2, #n`) and puts stack arguments last; the direct form
  `s_pInstance->m_X.F(a)` moves the arguments first. A member function of the class that forwards gives the same code.
  The original has both forms, even in one file: tested over all singletons (1324 functions), the local matched in 75
  (SoundMgr facade, netgame packet handlers and API, a few pia/sead/game functions) and lost 59 elsewhere; only the
  functions that match have it. Script: scratchpad hi/mgrlocal3.py (2026-12-27).
- An address of a member as an argument: `SvPlayerInventory* inventory = &player->inventory; F(inventory, ...)`
  (likewise `unlockedItems->Unlock`) adds the offset before the other arguments (`add r0, #0x6000; add r0, #0xBD0;
  mov r3, #0`); `F(&player->inventory, ...)` splits the two `add`s around them. Matches: IFlowRecept::Clear/
  SetSelectedPocketItem/SetPocketItemAndNotify, ftr::RefreshPocketDesigns, the three AcPlayer::UnlockItem. Not general:
  the same change lost in BsMenuMyDesign::Action_Wear* and found nothing in 9 other functions.
- An element of a member array with the base added first (`rsb r1, r1, r1, lsl #4; add r0, r0, #20; add r0, r0, r1,
  lsl #3`) is an access through `sead::CheckedArray<T, N>::operator[]` (its index test folds into the caller's own
  `index < N`); a plain array adds the index first. BsHandItem::m_Items (8 functions); pointer loops go over `mBuffer`.
- A forwarder at the level of the containing object: `SvGardenData::GetPlayerHouse(i) { return
  townData.playerHouses.Get(i); }` and `SvPlayer::AddInitiativeProgress(id, v) { initiative.AddProgress(id, v); }`
  set the arguments before the second `add` of the offset (`mov r1, r4; add r0, #0x5C000; pop; add r0, #0x1880`);
  a forwarder on SvTownData does the same but cannot fold the offset of GardenPlus->data.townData. When an argument
  is a call (`SvGetInitiativeInfo(id)->goal`), it is evaluated first only from a local before the call
  (CountBellsSpent).
- `Angle16 a = {0};` clears the object as a word (`str`, the padding of the aggregate too); `Angle16 a;
  a.value = 0;` stores the half word (`strh`) like the original in AcPlayer/dPlayerApi/ftr (no function lost).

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
- State tests of `state::Mode<T>`: the original compares the current state with a member function pointer
  that it loads from `.constdata` (`ldr rX, =block; ldr [rX]; ldr [rX, #4]` and the full PMF comparison with
  `orr; tst #1`). That is `IsState(&T::State_X)` (the pointer is a by-value parameter of an inline function);
  `GetState() == &T::State_X` folds the constant (`cmp; cmpeq #0`). The PMFs of a file stand in `.constdata`
  in the order ARMCC first needs them, so a missing `IsState` also moves the other constants of the file
  (BsMenuBingoCard: `Calc` takes `State_Out`/`State_In` first).
- Open: in some files the PMF constants of the original do not follow the order of our functions.
  BsMenuBingoCard: Out, In, WaitDecideNumber, PushHoleCenter, PushHole, Bingo, Idle (ours by first use:
  Out, Bingo, Idle, WaitDecideNumber, PushHoleCenter, PushHole, In). BsMenuSetupTime: the block 0x854230 starts
  with SetDateTimeBg In, Out, Neutral, and `SetDateTimeBg::State_In`/`State_Out` (0x244C94/0x244D74, code far
  from BsMenuSetupTime) load `State_Neutral` from it, so SetDateTimeBg and BsMenuSetupTime were one
  translation unit; the same holds for BingoMassBase/BingoMassCenter (0x213B9C/0x283880) and the block
  0x849190 of BsMenuBingoCard. A test group of both files gives the right number of constants but not their
  order (ARMCC numbers them by first use in source order, tested), so the original had more or other
  functions in front; not grouped yet.

## String literals

- ARMCC puts the literals of a function behind its code (`add rX, pc, #n`). A literal that the original
  loads with `ldr rX, =` from `.rodata` is not a literal of this function:
  - a named constant array (`const wchar_t KEY[] = L"sid";`, in `.constdata`, after other constants of
    the file; nex `StationURL::KEY_*`),
  - or the literal of another function that ARMCC also emits out of line and inlined here: a function
    with external linkage in the same file (nex `OutputFormat::AppendText`, removed by armlink) or the
    out-of-line default constructor `String()` (its `L""`). Such a function uses `ldr` in its own copy too.
- Identical literals in `.conststring`/`.constwstring` are merged by armlink across all files.
- A function with string literals keeps them in its own pool only when no function of the same file calls it
  (tested): with a caller in the file ARMCC considers inlining it (one caller is enough, even for a large
  function) and moves its literals to `.constdata`. About 177 functions of the original keep pool strings although
  their callers are near them (BsMenuBulletinBoard::Refresh, 32 dialogs of BsMenuBestFriendList), so in the
  original they were in another file than their callers (open).

## Other patterns

- The save structures SvNpc, SvPlayer and SvTownData are word aligned in the original (CopyNpc copies SvNpc with
  `__rt_memcpy_w`); only the fields at odd offsets are packed: `SvTime unk_0x8BE __attribute__((packed));` (SvNpc),
  unk_0x1AE6E and unk_0x1DABE (SvTownData); SvPlayer needs none. Tool: scratchpad unpack.py/offchk.py (removes the
  pack pair and packs the first field that moves until every commented offset holds).
- BitFlag<96>::Test has the range test of the class (bit >= 96 gives false; copy 0x316964), BitFlag<7>::Test
  0x316984, BitFlag<9>::Clear 0x814D8C: the Thumb code calls these copies. With the range test ARMCC inlines
  AcPlayer::UpdatePostClose into UpdatePostClose2, which falls into it in the original (open).

- Null checks with a return: `if (p == NULL) { return 0; } if (!p->F()) { return 0; }` lets ARMCC reuse the
  r0 = 0 of the first test; `if (p == NULL || !p->F())` emits a second `mov r0, #0`. Tested automatically on
  every `||` return with a small size difference (2026-12-29): 11 functions match split (player API starters,
  SetHeadTarget, Net::SearchSessions, SvLeifShop::IsLeifShopOpenNow, ...), the others keep `||`.
- A function that returns `this` in r0 is a constructor (SvFgName::MakeOfKind 0x6BC8A4 is SvFgName(u8, u32)).
- A call through an entry of a member function pointer table: `const F* f = &s_Table[i]; (this->**f)();` (the
  original keeps the entry address in a register).
- A call result that is multiplied goes into a local first (y2r GetOutputBlockSize: `size_t bytes = ...;`).
- `nop; bx lr` at the end of a destructor is a `b` into an empty function that follows directly (armlink turned
  the tail call into a fall-through): ~CharWriter 0x4D6EF0 after ~TextWriterBase, ~IMaterialActivator 0x49E9DC
  after the activator destructors; both are empty out-of-line destructors.
- The script code 0x5D5000-0x604000 addresses the managers' globals (0x95EECC: Mgr, Project, StrMgr, MailMgr,
  UiMgr and their disposers) through one base with offsets in 17 files (Insert, TalkSystem, MailSystem, FlowSeq,
  ...), which points to one --multifile call. Tested 2026-12-29 as one group of the 98 files of that range: +16,
  -102 (ARMCC inlines across the files what the original calls: TalkMeasure/UiSeq tags, script::Base, Replace),
  so not kept. How the original kept the calls is open.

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
- Open: the order of the null member function pointer constants of `state::Mode` in the factory block
  0x887F80 (BsMenuMapVillage +20, ModelHomeBoard +76, SvMgr +124, Atm +156, NumberInput +164, Letter +172,
  LetterEditer +180, LetterMgr +188, BbsEditer +196); ours follows the order of the includes.
- Open: 37 functions start with a `nop` in the original (a removed call of an empty, unknown function, e.g.
  ftr::GetSeatPermission); left as they are.
- Open: ScStageMiniGame0/1 factories (store order around the vptr), AcSimpleTalk<T>::GetActorIndex (extra push),
  BsSvMgr save steps (GetTalk addressing), StageOpusShopBase::Setup (s_TownState through s_ClockState - 20).
- A function-local static needs its guard in the address line (`// 0x00AF0768 (guard 0x0097F668)`), otherwise
  match.py cannot verify the literal of the guard (nw::snd singletons, nex `SystemSetting`).
- ARMCC calls `__ARM_common_memset4_3` for a 3-byte memset of a halfword-aligned object (clib 0x0077A638; the
  name decides whether our call resolves, `SmallBitArray<18>`/`<23>`).
- `addresses.py` reads arrays of pointers to members (`void (X::*const X::s_Funcs[N])()`), e.g. the update tables
  of SoundSeaMgr/SoundHaniwaMgr/SoundBarcarollePlayer.
- A value the original passes in a register (`mvn r2, #0` where we had `mov r2, #1`) is often a data error in the
  source: the bulletin board notices of the tourney results come the day after (`daysBefore = -1`).
- Open: the original returns `nn::math::VEC3` through memory in some functions (`r0` = result: the operators
  0x750E74/0x750EA4/0x750ECC, which only dCollide.cpp and dFollower.cpp call, `CommonScrollBar::GetGlobalPosition`,
  AcPlayer position getters), in s0-s2 elsewhere. A user copy constructor on VEC3 gives +3/-2 (the returns improve,
  block copies like the AABB of BsWeatherGlobals get worse), an empty user destructor -40 (every destructor of a
  class with VEC3 members changes); neither is kept. Perhaps those functions use another vector type.
- A removed call of an empty destructor: `sub r0, r0, #k; nop` in a destructor of the original (the member at
  that offset) means the member's class had an empty destructor *out of line in another file*: ARMCC drops a call
  of an empty function whose body it sees, armlink replaced the call by `nop` and removed the body (no address).
  Declare it in the class and define it empty in the class's .cpp without an address line (`mutil::ResourceKey`,
  `bgcheck::MoveTest`, `script::WordInfo`); match.py accepts our call against the `nop`. The ResourceKey
  functions are a file of their own (dResourceKey.cpp): the resource nodes call `ResourceKey()` and its destructor,
  `BaseResourceMgr::Initialize` calls `Clear`.
- The same for a non-empty destructor: a derived class whose destructor calls the base's out-of-line body (also a
  VTT body, `AcInsectFieldBase` 0x2C41B8) needs the base destructor in the base's .cpp, not inline. A member
  destructor the original calls (`NpcSimpleModel` 0x270B0C, in the alphabetical place of dNpcSimpleModel.cpp)
  is defined there; the special NPCs call it, but its derived models NpcResetModel/NpcBoardingSimpleModel go on
  to `~NpcModel` directly (open). `~LoaderWrapper` is inline (the nodes call `~LoadSplit`), `LoadSplit()` is out of
  line (called from 42 places).
- `WordPtr::~WordPtr` (0x308368) and `WordInfo::~WordInfo` (removed) are out of line: the WordFix instances
  outside script call both (`nop` and `b 0x308368`). Open: the instances of script's own files (WordFix<11>,
  <12>, <13>, ..., WordKey<9>, `ITalkRecept`, `DialogCompo`) inline both, as if the bodies were visible there;
  one `--multifile` group of all script files was worse then (1271 against 1310). Since the getters of script are
  normal functions of their .cpp files the group is better, 109 files of script are one group now (2026-12-31).
- Missing function starts behind the end of ours: `prefix` (our bytes are the start of the original's) and `size`
  functions whose original extent has a `push` behind a return, branch or literal at our size (+0..8 for a pool).
- Open: in about 30 `PlayAnim` calls of dAcPlayerAction (`PlayAnim(anim, 0, 0, 0.0f, 1.0f, 6.0f, 6.0f, 6.0f, 15)`)
  the original loads `s0` after `mov r2, r3`; no build (561-1454), `--cpu`, `--fpu`, -O2/-Ospace or source form
  (wrappers, locals, parameter types) changes the order.
- Open: the flags of the SoundMgr facade (0x94F434..0x94F456) are addressed by their own literals in every
  function of the facade, as variables of another file; the data of 0x94F434..0x94F43C is addressed from one base
  by the jingle functions. The files that defined them are unknown.
- Open: nex core `.data` (0x96C910): inside a size class the order follows the class definitions of the
  translation unit (rule 3), in the original ObjectThreadRoot, Platform, CriticalSection, ThreadVariableList,
  PseudoSingleton, SystemClock, CallContextRegister, Core, InetAddress, Scheduler; ours starts with SystemClock.
- A constructor or reset that clears bit fields writes the whole byte in the original (`strb rX, [..]` with 0, no
  `bic`): the fields share a byte that the code also names. Write it as `union { struct { the bit fields }; u8
  byteN; };` and clear `byteN` (`NpcNetPacketMgr::Record` +53, the fish/insect packets, `PlayerSimpleMessage`
  flags, `SvStorageDataUnk14CB4Unk208`). The packets of fish and insects share their functions (0x2BBA20..)
  in a file of their own (dFishInsectPackets.cpp, `InsectPacket()` folded with `OwnershipPacket()`).
- `bge`/`bxge`/`blt` on a parameter means a signed parameter, `bcs`/`bcc` an unsigned one (SvTownHistory
  RemovePlayer/RemoveVillager take `s32`, the unit map of ftr is cleared with `u32` loops).
- A loop that the original repeats in several functions of a file is an inline member function of the class it
  works on (`ftr::UnitMap::Clear`, `ftr::FtrActors::Clear`): the register use of `ftr::Reset` comes out only then.
- `MyButtonActionControl::~MyButtonActionControl` is inline (the original never calls it).
- A small inline helper of a class is used again where the original repeats its code (`AcPlayer::ResetTurn()` in
  `ChaseRotationY` gives the `uxth` of the original).
- `ldrsb` on a flag means `bool` (`UiSeq::m_IsColored`), `ldrb` with `cmp` a `u8`.
- Data that the sources do not define yet (unwritten game code) is declared `extern` with its address line in the
  .cpp that uses it (`g_FishParams` 0x86B2D0 in dBsFishFieldMgr.cpp, `g_FgDataLayouts` 0x9B4B08 in
  dFieldBuilderUtil.cpp): addresses.py reads variables only from .cpp files.
- The thunks of a secondary base and the deleting destructor come from the vtables: the secondary vtable entries
  are the thunks, the primary entry behind the complete destructor is the deleting one. Where the original has
  `__cxa_pure_virtual` (0x11C12F) in those slots (ChangeListBase), no thunk exists.
- addresses.py: explicit instantiations of static data members (`template T X<A>::s;`, e.g. the type info of
  `BasicRenderQueue<...>` 0x9830AC, `TextWriterBase<wchar_t>::s_DefaultTagProcessor` 0x9830BC), template
  arguments nested three deep, and `offsetof(` inside template arguments.
- Open: fgobj addresses its globals from one base (0x94FE5C) in all its files and its code is interleaved
  0x590040..0x5A3640; one `--multifile` group of all fgobj files is worse (114 against 118: it inlines the callee
  of `SetFieldBit`).
- `UiMgr::End` takes the recept that was given to `Begin` (`End(IUiRecept*)`, not used): the original sets `r1`
  in front of 135 of its 136 calls (`mov r1, #0` after `Begin(NULL)`, `add r1, sp, #12` after `Begin(&recept)`).
- The order of the constants of member function pointers can show an inline helper of the header: a constant
  used first by an inline function of the class comes before the ones of every .cpp function
  (`BsMenuMailbox::IsIdle`, `BsMenuSendMailMe::IsIdle`: the letter window waits and the mailbox/title is idle,
  used by `State_In` and `State_Out`; `Calc` comes before the states).
- armlink moves a section that ends with a tail call in front of its target, also from another object
  (`--tailreorder`, "Tail calling Section ... placed before ..."), and turns the branch into a `nop`. A 4-byte
  `…Entry` function (`nop` in front of its callee) is such a tail-calling function: ARMCC did not inline the
  callee, so the callee was not visible in its translation unit (the big callees, `ResetSub`, also in the same
  file). Where ARMCC inlines a small callee into our forwarder (`netgame::IsMultiPlayerEntry`,
  `AcPlayer::GetStepSoundMaxSpeedEntry`), the forwarder was in another file (open: which one).
- A destructor thunk of a secondary base that calls instead of branching (`sub r0, r0, #N; push {r4, lr};
  bl ~X; pop {r4, pc}`, 16 bytes) belongs to a destructor that is inline in the class: ARMCC emits that form for an
  inline destructor and `sub; b ~X` for one defined in the .cpp (tested). 38 menu classes (BsMenu*, AcPlayer,
  ChangeStockLetter/-MyDesign, ProButtonNode, the imgdb archive mounters) have their empty destructor in the class
  (+43). Not for BsMenuCoolbox and BsMenuRentalHaniwa: their destructor is still smaller than the original's (which
  inlines the member destructors), so ARMCC inlines it into the deleting destructor (open).
  Any `inline` destructor gives that thunk, also `inline X::~X()` in the .cpp. Open: `~BsMenuLetterStock` gets
  bigger when inline (552 against 352 bytes: ARMCC inlines more member destructors into an inline destructor),
  so one of its member destructors is probably not inline in the original.
- The `SvUpdate...Checksum` functions (one checksum of the save data each) only branch to the checksum function of
  the part: they are in a file of their own (dSvChecksumUpdate.cpp), otherwise ARMCC inlines the callee. The ones in
  front of a Thumb callee end in a `nop` followed by armlink's ARM-to-Thumb veneer (`add ip, pc, #1; bx ip`); 29 such
  veneers got their own start in symbols.json, and match.py takes a `nop` in front of a veneer of the target as the
  branch. In the checksum functions the original keeps the data pointer and/or the calculated value in locals
  (`const u32* data = &checksum + 1;`, `const u32 calculated = SvCalcChecksum(...); return checksum == calculated;`).
- `g_PlayerWork` is defined in a file of its own (dPlayerWork.cpp): dPlayerApi reads its members over literals of the
  exact member address (+10 there; open: `Func5C7230` copies the date differently then).
- `SelectCase` of IFlowRecept takes the condition as `s32` (`cmp; movne #0; moveq #1` instead of `eor #1`).
- `UiMgr`/`SendMailMe`: see above; `SvInsectConvention`/`SvFishingConvention::GetPlace...`: `place < 3 ?
  &array[place] : &array[0]` (`addlt`), `Control1Button::SetSeOk` reads the button into a local,
  `imgdb::IndexInfo::Initialize` is `*this = IndexInfo();` (one word store).
- The deleting destructor (and the thunks) call the complete destructor instead of copying it when the destructor is
  big enough for ARMCC; the size counts the calls of empty out-of-line destructors that armlink later replaced by
  `nop`. A deleting destructor of 16 bytes in the original next to our copied body means such a call is missing:
  `BsSkb` has four single readers (made and destroyed one by one, no `__aeabi_vec_ctor`) and destroys
  `lyt::TextCheck`, whose empty destructor exists at 0x524C88 (`bx lr` behind its constructor; TextCheck is written in
  lyt/dTextCheck.cpp except the two functions that ask ugc::Mgr). Open: `DragIconGroup` (7 calls, the original calls).
- Empty destructors in a file of their own (no address, armlink removed them): `SvMailMelody` (~SvMail), and
  `SvBulletinBoardMessage` (~BsMenuBbsEditer). `FieldRect::iterator` has its constructor 0x52F7D4 and empty
  destructor 0x52F7EC in dFieldRect.cpp (the destructor of BsMenuMyDesignSelect calls it).
- `mov r0, rX; strb rY, [r0, #k]` in the original where we store directly: a call of a tiny out-of-line setter whose
  only instruction armlink put in the place of the call (`SvRoom::SetWallpaperParam/SetFlooringParam`, defined
  without address in dSvHouse.cpp).
- A loop whose base register the original computes once before the loop (`add r5, rThis, #68` then `addcc r0, r5,
  ...`) is an inline member function of the member (`SoundHandleSet::DetachAll/StopAll/IsAnyAttached`); a loop behind
  `mov r4, r6` is an inline member function of the class itself (`SoundObj::UpdateHandles`). Open: `SoundObj<N>::
  StartSound/HoldSound/PrepareSound` inline `PrepareStart` in the original (we call it, three callers).
- `sead::SoundHandle::~SoundHandle` has the same code as the one of nw: one copy at 0x138BDC is the element destructor
  of the handle arrays of both. `// 0x... (folded)` above an inline definition in a header now registers the address
  for calls and literals (addresses.py).
- `BaseResourceMgr::Get` keeps the result in a variable and breaks out of the loop (`T* resource = NULL; ... break;`).
- `pia::common::SimpleContainer<T, N>`: N is an `int` (the RTTI names `SimpleContainer<..., 4>`, mangled `Li4E`);
  with `u32` the vtable names (`4u`) did not resolve. match.py: `__2swprintf` is `swprintf`.
- A global passed by reference to an inline helper (`DestroyHeap(T*& heap)`) is addressed through its own literal
  (`ldr r4, =var; ldr r0, [r4]`); the original's `ldr r4, =block; ldr r0, [r4, #off]` comes from writing the body in
  place (`s_pScriptHeap->destroy(); s_pScriptHeap = NULL;`, HeapInit). ARMCC moves a variable that its file never uses
  out of the data block: `HeapInit::s_pParameterFileHeap` (0x953C88) lies inside HeapInit's block, so a function of that
  file used it in the original (open: the heaps behind it are addressed 4 bytes lower).
- A constant the original materializes before a call in a callee-saved register (`movs r4, #35; lsls r4, #10` before
  the SafeString constructor) is a local `const u32 size = 0x8C00;`; a default taken by a literal load before the test
  is a named local constant (`const u32 DEFAULT_SIZE = 0x140000; if (size == 0) size = DEFAULT_SIZE;`).
- An element read once and stored (`ldrh ip, [ip]; cmp; strh ip`) is read into a local (`CFLi_CopyString16`); a field of
  an array element addressed as `add r0, base, i, lsl #4; ldr r0, [r0, #12]` instead of a hoisted offset register comes
  from a local pointer to the element (`PictureDatabase::GetEmptyRecordNum`).
- A struct whose first fields come from members in one aggregate (`Info info = {m_pButtonPane, m_pGroup, ...}`) has
  no dead store of the first field (`BookIconBase::SetKind`); `if (x) {...} else { flag = false; }` instead of an early
  return stores the known 0 without `moveq` (`audio::bgm::UpdateClock`).
- Tested and reverted: all 80 audio::bgm files as one multifile group (0 gained; StageOpusShopBase::Setup, which
  addresses `s_TownState` as `s_ClockState - 20`, got longer). The bgm block 0x94F494 mixes variables of four files.
- HeapInit: the original CreateAllHeaps (ARM) calls the Thumb Create functions and addresses the heaps by their own
  addresses, the Thumb functions address them through the block; the Thumb code calls the ARM copy of the SafeString
  constructor. Tested: the Thumb part as a file of its own (-O3 -Otime, -Ospace, -O2): 16 instead of 22 matches
  (ARMCC inlines the SafeString constructor there), reverted. Open: why ARMCC does not inline them into CreateAllHeaps.
- A member function whose `this` is unused is still a member function when the original passes the object in r0 and
  the value in r1 (`Session::SetSyncClockRequestInterval`, called on `s_pInstance`).
- A `bool` result written as `bool isDone = true; if (x != k) isDone = false;` gives `mov r0, #1; movne r0, #0`
  (`IMailRecept::IsDone`); a clamp written as a conditional expression (`top = m_TopLine > 0 ? m_TopLine : 0`) keeps
  `movle` (TextAreaBoard).
- Loop counters compared unsigned (`bcc`, `bls`) are `u32`, signed ones (`blt`) `s32`: SetTexMapNum, SvEmoticons::HasAny,
  BsMenuBingoCard::Finalize, Func6FAA84; PostDragWindow's slots and first slot are `s32` (signed lower bound, unsigned
  upper bound through the `u32` LETTER_NUM).
- Loops over a `nw::ut::LinkList` (`for (it = list.begin(); it != list.end(); ++it)`) have a test in front of the
  loop in the original (`cmp; beq` to the exit, the test at the bottom too); 713, 1049 and 1454 jump to the test at
  the bottom instead (8 bytes shorter: ssys Layout::SetGroupVisible/BindAnimation/UnbindAnimation,
  nw AnimResource::CalcAnimationNum, ...). No iterator form changes that (tested: member/free/friend operators,
  by value, post-increment). Build 561 makes the front test, with a writeback load the original does not have:
  like libms, the code looks like a 4.1 build between 561 and 631, which we do not have.
- Draw functions of the lights: `if (IsEnabled() && Register(&m_Light)) { m_Light.AddToScene(...); return
  RESULT_SUCCESS; } return RESULT_SUCCESS;` (two return blocks) in BsLightAmbient/AmbientFix/AmbientClub/
  AmbientCatalog/HemiSphereBase; FixBase, DiffuseBase and PointBase have one return.
- A nop entry whose callers pass an argument takes it, even if it does not use it: ARMCC passes arguments to a
  function it calls, whether the callee reads them or not. `netgame::IsMultiPlayerEntry`/`IsStageControlEntry` (the
  fish and insects pass themselves), `SoundMgr::SIsSpeechSyllableEntry` (the talk system), `BsMenuMgr::IsMenuIdle`
  (the player); `AcInsectFieldBase::IsControlledHere` is a const member, not static. Found with a scan of all nop
  entries whose original callers set r0 in front of the call.
- Function pointer calls that the original makes with `ldr` of the arguments in front of `cmp rF, #0; blxne rF` come
  from an inline helper (`net::nex::Impl::CallErrorCallback(level, code)`, 35 calls: +3). gui's `SendEvent` already is
  one; its functions differ in the addressing of `g_Callback`/`g_pCallbackUser` (one block of another file).
- A value the original passes from a register that already holds it comes from re-reading the stored field
  (`node->Animate(node->m_TouchOk, node->m_IsPressed)` right after `m_IsPressed = true`, `return device->status` after
  storing it) or from the local (`if (lhs == rhs) return 0; return 1;` in CompareLastUpdated: the `orrs` result is the 0).
- An object destroyed before a later store (the original's call of the empty `~SvFgName` comes first) lives in an inner
  block (`fgobj::FinishCoinStone`).
- Parameters the original masks with `and #255` at every caller are `u8` (`ftr::Touch::Get`/`GetActor`).
- "(copy)" lines are read only above definitions (in a .cpp or above an inline definition in a header), not above a
  declaration: `libms::FlowNode::GetParam(u32*)` 0x756AD0 (+3), `JmpUnit::operator=`, `BitFlag<8>::Set`.
- Tables a function addresses through one base literal belong to its translation unit: the EntryData tables
  (dNetGameMgr_EntryDataTables.cpp) are a multifile group with dNetGameMgr_EntryData.cpp; Load/Save index them through
  `GetData(u8)`/`GetDataSize(u8)` (the original masks the index once). Open: the original calls the function under the
  `data != NULL` condition (`blxne`), we branch around it.
- ARMCC addresses the data of a translation unit through the start of its `.data` section (tested: static members,
  file statics and unnamed-namespace variables alike). In the original the sound facade's flags (`s_IsRiverCreated`
  0x94F454, `s_IsRoomMusicCreated`, `s_IsSeaCreated`, `s_IsDJCreated`, the Barcarolle and Live pairs, `s_Interface`)
  each have a literal of their own while the jingle block 0x94F434 is shared: they were defined in other translation
  units than the facade functions (which ones is unknown; 12 functions differ only in that offset). Open.
- `AcNpcSp::TurnToPlayer` and five other callers of `NpcAction::RequestState4` store the angle as a word (a
  `math::Angle16` returned in r0), the others as a halfword: the parameter is probably `const math::Angle16*`, which
  needs `SetRequest` and its 41 calls changed too. Open.

### nex: Core::GetInstance and the size of the translation unit (open)

The original calls `Core::GetInstance` (0x3CD83C) 605 times and `MemoryManager::Allocate` 376 times; it inlines
`Scheduler::GetInstance` everywhere. `Core::GetInstance` is large in the original because it inlines
`ThreadVariable<u32>::GetRef` and `InstanceTable::GetInstance` (the four PseudoSingleton `GetInstance` functions
RVClientCore, RootTransport, Core and Network are the only ones that inline `GetRef`; 56 other places call it).
Compiled alone, `nex_Core.cpp` gives exactly that form. In the core blob (177 files) ARMCC does not inline `GetRef`
there, `Core::GetInstance` stays small and is inlined at every call site, and `Scheduler::GetInstance` is then too
large and called (99 times). The switch happens between 100 and 120 files and does not depend on one file, on the
place of `nex_Core.cpp` in the blob, on the explicit instantiation of `GetRef`, or on the compiler build (561, 631,
713 give the same). The data of `nex_Core.cpp` and `nex_Network.cpp` lie interleaved in one block in the original,
so the blob is a real translation unit. Tested and rejected: `--no_autoinline` for nex (+97, -441: it also stops
the inlining of the Rogue Wave tree functions, which the original inlines).

### Zero objects in .data (open)

ARMCC puts a zero-initialized global of up to 8 bytes into `.data` and a larger one into `.bss` (`--bss_threshold`,
default 8; tested: 8 bytes `.data`, 9 bytes `.bss`; a constructor or an all-zero initializer changes nothing, a
`-0.0f` does). The original agrees for 202 zero objects of the game, but eight lie in `.data` with zero bytes:
`audio::bgm::s_TownState` 0x94F4A0 (between `s_State` and `s_ClockState` of the bgm block, so `StageOpusShopBase::Setup`
addresses it as `s_ClockState - 20`), `netgame::g_IslandData`, `g_TownMailSendState`, `g_SystemTaskState`,
`demo::s_State`, `g_ParameterFiles`, `s_Zero` (dAcFtr), `g_SvSaveMemory`, `g_NpcDayState`. Some are written by a static
initializer, some not. With `--bss_threshold=16` and dBgmMgr.cpp + dEventOpusList.cpp + dStageOpusShopBase.cpp as a
multifile group `Setup` addresses `s_TownState` over the shared base, but the order of the block still differs. Open.

### A constructor folded with a function that returns the same class

ARMCC uses the result register after a call only for a constructor (the C++ ABI for ARM returns `this`); after a
function that returns a class in memory it addresses the result over sp again, with every build. 0x2FEA78 is called
both ways: 13 callers take the word from r0, 29 address it over sp. It is the constructor
`script::WordFix<33>::WordFix(const SvFgName& item, void* myDesign)` and `SvFgName::GetName(void*)` (libgarden), whose
body is that constructor; armlink folded the two (same code). The callers that take r0 construct the word
(`script::WordFix<33>(*item, NULL)`), the others call `GetName` (`// 0x… (folded)`). The fill loop of the `WordFix`
constructors is a `do … while` (the `for` form peels the first character with other registers).

### Pools of called functions

0x118000–0x142000 (and parts of 0x2F0000–0x31C000) hold small functions of many files that the rest of the program
calls (`ssys::st::List::List()`, `FileData::Load`, `Animation::Animation()` 0x126200 with ~500 callers, the
Mii/Principal helpers …). A header inline function whose address lies there is a normal function of its .cpp in the
original (moving `Animation()` out of line brought +40). The same holds for functions with an address that we never
emit (status `None`: an inline function whose body the original has inside its file, e.g. `SvPersonalId()` 0x1B5138,
`WaveBuffer()` 0x460CFC, `JmpUnit::~JmpUnit`, `fgobj` packet constructors, the TalkSystem/MailChecker getters). Not
for all of them: `nn::os::CriticalSection::~CriticalSection` 0x34C070, `RenderBase::Position::~Position`,
`FlowSystem::Abort` and `ButtonActionNode::UnbindAnimation` have a copy, but nex/pia/sead, the Render classes,
`FlowSeq::OnNodeDone` and `EndSelectOk` embed them (moving them lost 62, 8, 1 and 2 functions): such a function stays
inline in its header.

### Empty destructors that are called (nop) and their bodies

- A `nop` in a destructor chain at the offset of a member or base: the destructor of that class is empty and defined
  in another file (`SoPaCaWindowBase::~SoPaCaWindowBase` 0x2BCF14, `cfl::MiiIcon::~MiiIcon` 0x4E10CC). armlink may
  also drop the body once all calls are nops: `nn::ulcd::CTR::StereoCamera::~StereoCamera` has no address (LayoutMgr).
- A vptr store in an empty base destructor, kept by the derived destructors that embed it (`script::MsgEngine` for its
  33 engines, `g3d::AnimPack`, `GroupTransformAnim`, `TransformNode`): a statement that is empty in the release build.
  Like `NEX_DEBUG_ONLY()` this is `GAME_DEBUG_ONLY()` (`Other/dDebug.h`). A member array whose element has an inline
  empty user destructor also keeps the store, but only in the class itself, not in the derived destructors.
- Separate members, not an array: the original builds and destroys six `item::ResLoader` of `BsMyDesignEditModel` one
  by one (no `__aeabi_vec_ctor`/`vec_dtor`), so they are six members.
- A base destructor that nothing calls and that the derived destructors embed is inline in its header
  (`BsLightHemiSphereBase`, `BsLightFixBase`, `BsLightPointBase`, `BsLightDiffuseBase`, `BsLightAmbientFix`,
  `g3d::BaseAnim`); the address lines of its deleting destructor go in front of the inline body.
- A function whose result the original takes as `this` after the call is a constructor: `netgame::Principal(const
  SvPersonalId&, const u32&)` 0x624AC8 builds a local on the stack and calls `AvatarId(const SvPersonalId&)` 0x6261D0.

### Locks and reloads

- The original keeps the address of a critical section in a callee-saved register over the whole function (`add r5,
  r0, #16; mov r0, r5; bl Enter … mov r0, r5; b Exit`): the source uses `ScopedLock`. Manual Enter/Leave computes the
  address twice.
- A field that the original loads again at every use (pia `PacketStream` reader/writer `m_Position`, `Accessor::m_Head`)
  is `volatile`.

### match.py rules (2026-12-30)

- `body_at`: a call or address of one of our functions without an address (inline, implicit, a vec_ctor element
  constructor) is compared with the original's function at the target, relocations included.
- A string-only block of `.constdata` is compared up to the NUL of the string at the literal.
- Our callee begins with a nop that falls into the original's target: the original calls the place behind it
  (`nw::lyt::Drawer::~Drawer` 0x4D8734 → 0x4D8738).

### The tag handlers of the script engines

- The handler reads the word through an inline getter of the phrase that keeps it in a local (`script/dPhraseWords.h`)
  and gives it to an inline `InsertWord(frame, word, tag)` that binds the frame reference after the word. This gives
  `mov r1, r0; add r0, r4, #100; mov r2, r5` (frame before tag). A direct `m_Frame.InsertWord(insert->GetX(), tag)`
  gives the tag before the frame.
- `InsertWord(m_Frame, m_pOwner->m_pPhrase->GetDateDay(), tag);` for the plain handlers; the indexed ones take the
  phrase first, then `u8 index; ReadTagArgs(tag, &index);`, then test the index.
- Tag arguments are read by functions with out parameters. A `u16` that is cut to a byte is read as a `u16` and then
  assigned to a `u8` (`and r1, r0, #255`).
- A colour that is always set comes from a shared helper with `if (isColor)` and `frame.InsertWord(phrase->GetX(),
  tag)`; UiSeq, where the colour depends on a member, copies the member into a local first and writes the body out.
- A getter that tests its index gives `mov r1, #n` before the load of the vtable (`Phrase::GetTag5_32`).
- `(this->*s_Funcs[i])(tag)` without a local loads the member pointer with two `ldr`; a local gives `ldrd`; a local
  with a NULL test `ldrd; cmp; bne; tst`.
- A branch tag assigns its index in both branches of an `if`; a default value or `?:` gives other code.
- The register of the vtable load shows the arguments of a slot: `ldr r1, [r0]` = none, r2 = one argument.

### Tail calls and the order of the functions (armlink `--tailreorder`)

- A function that ends in a tail call is put in front of its target, and the branch becomes a `nop`. Such a forwarder
  belongs to the file of its own class, not to the file of the target. An inline function of a header with a tail
  caller in front of it is a normal function of a .cpp.
- A forwarder that does not use its first argument is a method of the caller's class.
- A wrapper that only a table refers to does not exist: the table names the target itself.

### nex: generated code and small types

- The generated protocol code writes the calls (`Call...`, `Add...`, `Extract...`) out in every function.
- Its lock object holds a pointer and has an explicit `Leave()`.
- Values are read byte by byte; `CheckReadable(size)` stands in front.
- `MemAllocator::destroy` binds a reference first: `T& object = *p; object.~T();`.

### The census file (2026-12-31)

- dSvCensus.cpp is compiled with `--no_autoinline` (CMakeLists.txt). Only this option gives both properties of the
  original: the `inline` clamp is inlined at all 165 places, the `Add...Total` functions of the same file are called.
  Without it ARMCC stops inlining the clamp after a few uses and inlines the totals. 176 of 182 functions match
  (15 before).
- The clamp is two inline functions: the 64-bit sum (`AddWide(s32, s32)`) and `sum < 0 ? 0 : (sum > MAX ? MAX : sum)`
  with MAX as a template constant (the original loads it twice). The sum written in the clamp itself gives other
  registers.
- The register order of ARMCC also depends on the amount of code in front of a function: with about 10,000 functions
  in front of it the other form of the clamp matched as well. Do not rely on such a match in a test file.
- Open: `Clear`, `SetEarnedBadgesForSlot`, `SetAbdBalanceForSlot`.

### Getters, setters and state tables (2026-12-31)

- armlink replaces a call of a function with one instruction (`ldr`, `add r0, r0, #k`, `str r1, [r0, #k]`) by that
  instruction. Such a getter is a normal function in the .cpp of its class; the sign is the extra `mov r0, rX` in front
  of the access. If all calls were replaced, the function is missing in the binary. This does not hold for every
  getter: `ssys::st::List::GetFirst` is inline (out of line it cost about 35 matches).
- `state::Mode` and `state::Step`: the table and its length are one small struct; the loop goes over an info pointer,
  the comparison is a method of the info. `Mode::Change`: see "Open" below.
- An inline helper with a `const s32&` parameter keeps a constant argument in a register.
- Whether ARMCC inlines a small function of the same file depends on its form: separate `if (...) { return false; }`
  statements are called, one `return a && b;` is inlined. A `?:` clamp in `AcFtr::GetFtrKind` made its callers match.
- A `switch` sorts its comparisons, an `if` chain keeps the order of the source.

### The form of conditions and returns (2027-01-01)

- The branch written first decides the order of `movne`/`moveq` and of the blocks: `if (!ok) { return ERROR; } return
  value;` and `if (ok) { return value; } return ERROR;` give different code, and so do `c ? a : b` and its inverse.
- `if (F()) { return true; } return false;` normalises the result (`cmp; movne #1`), `return F();` does not.
- `a && b` in one `return` is inlined into callers of the same file, separate `if` statements are called.
- The order of statements shows: a local that only one later statement needs is calculated in front of it or not, and
  the members of a small object are stored in the order of the source (x, y, z is not always the order).
- `a > b` and `b < a` load their operands in a different order; the same holds for both sides of `+`.
- A value that goes through an extra inline function evaluates the address of the object first (`add r0, r0, #8` in
  front of `mov r1, sp`). That shows the forwarding layers of the original: `nn::fs::detail::FileBase` has the
  throwing `Read`/`GetSize`/`Seek`.
- A component of a vector that a function returns goes into an `f32` local.
- A constant that is converted from u32 to f32 for an argument comes from a small getter.

### ssys::ma::Vec3 and --fpmode=fast (2027-01-01)

- The vector class of the game is `ssys::ma::Vec3` (RTTI in ModuleIndoor), derived from `nn::math::VEC3`. It copies
  component by component, its constructor with three floats is out of line, and functions return it through a hidden
  pointer. Parameters that receive `&VEC3_ZERO` stay `const nn::math::VEC3&`.
- None of the original's functions with `vsqrt` has the errno check of the library, so the game is built with
  `--fpmode=fast` (cmake/toolchains/armcc.cmake).

### More on the order of .data (2027-01-01)

- Inside a size class, variables with an explicit initializer (`= 0`, `= NULL`, `= false`) come first, in the order of
  their definitions; variables without one and those that are set dynamically follow. So `= NULL` on the instance
  pointer or its absence is visible in the original (`SoundMgr::s_NewPriority`, `BsFtrMgr::s_pInstance`).
- External variables and static members of a size class come in front of the internal ones. A variable between two
  static members is a static member itself.
- The guards of function-local statics follow the order in which the class declares the functions, not the order of
  the definitions (`VisitorLocalInfo`).
- Functions of other files load the exact address of a variable. If they do so for a "member" of a global structure,
  it is no structure but a row of single variables (the 24 bytes of BsNpcMgr from 0x951140).
- A variable that has a literal of its own in a function of its supposed file belongs to another file
  (`g_FlyingItemGravity` 0x953A24, `fgobj_Api.cpp`/`fgobj_Request.cpp`).
- nex core: the addresses 0x96C910..0x96CDF4 give the original order of the files in the blob. About 25 variables in
  between are not referenced by anything known, so about 20 functions still differ in one offset.

### Inlining (2027-01-02)

- ARMCC decides per translation unit, by the estimated size of the function times the number of its calls. Out-of-line
  functions of the same file have a small budget (their calls stay `bl`/`b`), `inline`, in-class and template functions
  a larger one; above it an inline function becomes a shared copy. Fewer levels of inline helpers lower the estimate.
- Where we inline more than the original, the called function usually lives in another file. Where the original inlines
  more, it compiled more files together (a `--multifile` group).

### Local variables, references and flags (2027-01-02)

- A reference to a member object as a local (`Tab<4>& tab = m_Tab; tab.Change(...)`) calculates its address once and
  before the arguments; writing `m_Tab.` at every use calculates it after them. Both occur in the original.
- `IWord& dst = m_Tag5_0; dst.Copy(word);` is a virtual tail call. `static_cast<IWord&>(m_Tag5_0).Copy(word)` is not
  (ARMCC knows the class and inlines the call).
- An argument with a name of its own (`const s32 slot = GetSlot(index); return GetIcon(slot)...`) is evaluated before
  the address of the object. The same holds for a value in front of a later call (`item::GetIndex`).
- `bool result = false; if (...) { result = true; } return result;` keeps the result in its own register
  (`mov r1, #0 ... moveq r1, #1; mov r0, r1`); `return a == b;` gives `moveq`/`movne`.
- `if (SvPlayer* player = SvGetCurrentPlayer()) {` and the early return give a different order of the address
  calculations in front of the call.
- The address of a member of an object that may be missing is a conditional expression:
  `inventory = player != NULL ? &player->inventory : NULL;` followed by one test of `inventory`.
- `m_Timer--; if (m_Timer > 0)` and `if (--m_Timer > 0)` use different registers.
- Declaring first and assigning afterwards keeps the copy of a structure (`DateTimeParameters date; date = ...;`).
- `u16& bits = m_Bits; bits &= ~mask;` gives the access with writeback (`ldrh r1, [r0, #14]!; strh r1, [r0]`).
- The order of two assignments to the same structure matters: the original does not always fill `g_CommonDialogArg` in the
  order of its members.
- Flag bytes are bit arrays: `SmallBitArray<N>`, `BitFlag<N>` (g_PlayerWork.flags is a `BitFlag<15>`).
- A state of a file that is addressed through several literals is a row of variables, no structure (`time_Api.cpp`). A
  write through a helper with a reference parameter uses the literal of the variable itself.
- `x % 10u` is `umull`, `x % 10` with a signed x is `smull`. Loops over small tables use s32 and u32 counters; the
  condition (`blt`/`bcc`) shows which one.

### Angles (2027-01-02)

- `math::Angle16` has a default constructor that stores 0 (copy 0x007C8A08) and the constructor `Angle16(s16)`
  (0x00304000). Functions that calculate an angle (`Atan2`, `math::GetAngleY`, `Actor::CalcAngleY`) return s16. Angle
  parameters are `const math::Angle16&` where callers pass a literal, else by value.
- Rotation matrices write the row of the axis of rotation first.

### Open

- `AcInsectField*` and the player/NPC model destructors: the original calls the base destructor with `bl` + `pop`
  instead of a tail call; neither an inline base nor a statement gives that form.
- `script::WordFix<N>::~WordFix`: half of the instances have only the vptr store, the others call `~WordPtr`
  (depends on the file that made the instance).
- Data blocks with an unread word in front of the used variable (BsFogMgr 0x9502E8, BsShowMgr, BsSvMgr) and the
  SoundMgr facade, nex.
- `BsMenuMgr::CountPocketItems/CollectPocketItems` (exact address in BsMenuMgr's own range),
  `SeqEngine::InsertTag5_24OrWord278` (the two branches have different argument orders), `TalkSeq::Tag18_1`,
  `AcFtr::TurnOnAudio`, `SvMyDesign::IsWearable`.
- Player actions store the bytes 5, 6, 9 and 10 of their action data through the register of the state in the same basic
  block that calculates `state + 14` (about 60 functions, e.g. 0x661770, 0x65ED68); no form of the source gives that yet.
- `state::Mode::Change`: about 56 copies in classes with `Mode` as their second base differ in one register. The
  definition in the header matches the copies of the classes that have it as their first base.
- `BitFlag<N>::Set`: in 8 copies the original masks the bit (`and r3, r1, #7`) before the `push`.
