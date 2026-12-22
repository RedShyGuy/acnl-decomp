# Matching with ARMCC: what the code generation tells about the source

The original was built with ARMCC 4.1 (Build 1049). This page collects what a difference between our
code and the original says about the source. Every rule here was confirmed on several functions; a
rule is a hint where to look, it never justifies writing code that is wrong or unusual.

## Flags

    --cpu=MPCore --fpu=VFPv2 --apcs=/hardfp/interwork -O3 -Otime --split_sections --signed_chars --gnu
    --debug --no_debug_macros --no_multibyte_chars
    C++: --cpp --no_exceptions --rtti     C: --c99     *Thumb.cpp: --thumb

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
- ARMCC inlines a function that is not tiny only at a few call sites per file (about 7); with more, every
  call goes to an out-of-line copy. Its cost estimate counts the source form: a helper class around an
  intrinsic makes an inline function too expensive (nn::os `AtomicAdd` with `__ldrex`/`__strex` directly
  in the loop is inlined at every nex `ReleaseRef`, the version over `ExclusiveAccess` was not). An
  unused return value counts too (`ReleaseRef` returns nothing).
- The nex blobs (`*_Blob.cpp`) are real: the static initializers of the original are named after them
  (`__sti___25_RendezVousClient_Blob_cpp`).
- A derived destructor that only destroys its base: callers in other files call the base destructor
  directly, so the derived destructor is `virtual ~X() {}` inline in the header.

## Data order inside a section

1. By size class: 1, 2, 4, then 8 and more bytes.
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

## Destructors and empty functions

- A vptr store in an apparently empty destructor: a member with an inline empty user destructor, or
  macro code that is empty in the release build.
- `nop` in a destructor chain or a function: the call of an empty function that is defined out of line
  in a .cpp (armlink removed the call).
- A missing empty base destructor: `virtual ~X() {}` inline in the header.
- Any statement in a destructor body keeps the vptr store, even one that compiles to nothing
  (`(void)0`, a call of an empty inline function); an empty body drops it.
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

## Other patterns

- pia swaps bytes in two steps (`rev16; ror #16`, 64 bits in three), nex with one `rev`.
- `cmp #2; cmpne #3; cmpne #4; ldreq; bne` is the positive form
  `if (type == X && IsFinished()) { return result; } return INVALID;`.
- Enumerations are as wide as their values need: a 16-bit enumeration has an enumerator above 0xFF.
- Iterators returned by value: `for (It it = l.Begin(); it != l.End(); ++it)` computes the end every
  time; `It end = l.End();` before the loop computes it once.
