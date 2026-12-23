# Matching with ARMCC: what the code generation tells about the source

The original was built with ARMCC 4.1 (Build 1049). This page collects what a difference between our
code and the original says about the source. Every rule here was confirmed on several functions; a
rule is a hint where to look, it never justifies writing code that is wrong or unusual.

## Flags

    --cpu=MPCore --fpu=VFPv2 --apcs=/hardfp/interwork -O3 -Otime --split_sections --signed_chars --gnu
    --debug --no_debug_macros --no_multibyte_chars
    C++: --cpp --no_exceptions --rtti     C: --c99     *Thumb.cpp: --thumb

A file with ARM and Thumb functions (like the original dSvShopZakka.cpp) switches with `#pragma thumb` and
`#pragma arm`; only files that are Thumb code from the start to the end are `*Thumb.cpp`.

`--no_allow_fpreg_for_nonfpdata`: the SDK modules of nn never move integers through VFP registers, pia
and nex do. CMakeLists.txt sets it for `lib/nn/src` except `nn/math`, `nn/nex` and `nn/pia`. Other
libraries: decide per module (a function that copies words with `vldr`/`vstr` was built without it).

## Files

- ARMCC inlines only within a file, but there it inlines a lot. A call that the original inlines and we
  do not (or the other way round) usually means the function is in the wrong file, or is `inline` in the
  original header and out of line in ours.
- The `.data`/`.bss` globals of one source file are addressed over one base literal, the start of that
  file's section. Two functions that use the same base with different offsets come from the same file.
- `bl X; pop {..., pc}` instead of the tail call `b X`: X is an inline function (header) or a template
  that was emitted in this file but not inlined. `b X` is an ordinary function.
- Functions that the original always calls belong in the .cpp, not inline in the header.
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
3. By scope: global scope, static class members in the order of the class definition, nested
   namespaces and classes before the variables of the enclosing namespace, namespace variables in the
   order of their definition, the unnamed namespace last.
4. An unreferenced external variable gets a section of its own. A gap in the middle of the original
   data means its only user was removed by armlink.
5. Zero-initialised objects larger than 8 bytes go to `.bss`, also with `= {0}`.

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

- `ldrb; ands r0, r0, #1; movne r0, #1` for a returned bit is `if (flags & 1) { return true; } return false;`
  (`return flags & 1;` gives `and r0, r0, #1`).
- `mov r1, #a; movne r1, #b` is a default with an `if` (`u16 bits = A; if (x) { bits = B; }`);
  `x ? B : A` gives `moveq; movne`.
- `ldrb; cmp r0, #1` for a `bool` member is `m_IsJoined == true` (pia `Mesh`).
- `ldrh a; ldrh b; ldr base; add a, b; add base` is `base + (a + b)` (pia `LocalMessage::SetData`).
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
