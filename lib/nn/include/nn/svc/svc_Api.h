#pragma once

// nn::svc - the 3DS system calls (supervisor calls).
// After the 3dbrew SVC table (register usage as in libctru). Calls whose arguments are already in r0-r3 are inline
// "svc n" in the original (__svc), the others are small assembly functions (svc_Api.cpp).

#include "decomp.h"
#include "nn/Handle.h"
#include "nn/Result.h"
#include "nn/os/os_Types.h"

// C wrappers that the original calls instead of the inline svc (only the ones that are used)
extern "C" void svcSleepThread(s64 nanoSeconds); // svc 0x0A | 0x0012843C
// (nngxlowGetSystemTick and nnosTickGetSystemCurrent branch to it; the name is ours, like svcSleepThread)
extern "C" s64 svcGetSystemTick(); // svc 0x28 | 0x00128428

namespace nn {
namespace svc {

// The inline system calls: __svc takes and returns integers only, the functions behind them have the types.
namespace detail {
__svc(0x04) bit32 GetProcessAffinityMask(uptr affinityMask, bit32 process, s32 processorCount);
__svc(0x05) bit32 SetProcessAffinityMask(bit32 process, uptr affinityMask, s32 processorCount);
__svc(0x07) bit32 SetProcessIdealProcessor(bit32 process, s32 processorId);
__svc(0x0C) bit32 SetThreadPriority(bit32 thread, s32 priority);
__svc(0x0D) bit32 GetThreadAffinityMask(uptr affinityMask, bit32 thread, s32 processorCount);
__svc(0x0E) bit32 SetThreadAffinityMask(bit32 thread, uptr affinityMask, s32 processorCount);
__svc(0x10) bit32 SetThreadIdealProcessor(bit32 thread, s32 processorId);
__svc(0x14) bit32 ReleaseMutex(bit32 mutex);
__svc(0x18) bit32 SignalEvent(bit32 event);
__svc(0x19) bit32 ClearEvent(bit32 event);
__svc(0x1C) bit32 CancelTimer(bit32 timer);
__svc(0x1D) bit32 ClearTimer(bit32 timer);
__svc(0x1F) bit32 MapMemoryBlock(bit32 memoryBlock, uptr addr, u32 myPermission, u32 otherPermission);
__svc(0x20) bit32 UnmapMemoryBlock(bit32 memoryBlock, uptr addr);
__svc(0x23) bit32 CloseHandle(bit32 handle);
__svc(0x32) bit32 SendSyncRequest(bit32 session);
__svc(0x39) bit32 GetResourceLimitLimitValues(uptr values, bit32 resourceLimit, uptr names, s32 nameCount);
__svc(0x3A) bit32 GetResourceLimitCurrentValues(uptr values, bit32 resourceLimit, uptr names, s32 nameCount);
__svc(0x3D) bit32 OutputDebugString(uptr string, s32 length);
__svc(0x50) bit32 BindInterrupt(u32 interruptId, bit32 event, s32 priority, bool isManualClear);
__svc(0x51) bit32 UnbindInterrupt(u32 interruptId, bit32 event);
__svc(0x52) bit32 InvalidateProcessDataCache(bit32 process, uptr addr, u32 size);
__svc(0x53) bit32 StoreProcessDataCache(bit32 process, uptr addr, u32 size);
__svc(0x54) bit32 FlushProcessDataCache(bit32 process, uptr addr, u32 size);
__svc(0x56) bit32 StopDma(bit32 dma);
__svc(0x57) bit32 GetDmaState(uptr state, bit32 dma);
__svc(0x59) bit32 SetGpuProt(bool useApplicationRestriction);
__svc(0x5A) bit32 SetWifiEnabled(bool enabled);
__svc(0x61) bit32 BreakDebugProcess(bit32 debug);
__svc(0x62) bit32 TerminateDebugProcess(bit32 debug);
__svc(0x63) bit32 GetProcessDebugEvent(uptr info, bit32 debug);
__svc(0x64) bit32 ContinueDebugEvent(bit32 debug, u32 flags);
__svc(0x67) bit32 GetDebugThreadContext(uptr context, bit32 debug, u32 threadId, u32 controlFlags);
__svc(0x68) bit32 SetDebugThreadContext(bit32 debug, u32 threadId, uptr context, u32 controlFlags);
__svc(0x6A) bit32 ReadProcessMemory(uptr buffer, bit32 debug, uptr addr, u32 size);
__svc(0x6B) bit32 WriteProcessMemory(bit32 debug, uptr buffer, uptr addr, u32 size);
__svc(0x6C) bit32 SetHardwareBreakPoint(s32 registerId, u32 control, u32 value);
__svc(0x71) bit32 MapProcessMemory(bit32 process, uptr destAddr, u32 size);
__svc(0x72) bit32 UnmapProcessMemory(bit32 process, uptr destAddr, u32 size);
__svc(0x76) bit32 TerminateProcess(bit32 process);
__svc(0x77) bit32 SetProcessResourceLimits(bit32 process, bit32 resourceLimit);
__svc(0x79) bit32 SetResourceLimitValues(bit32 resourceLimit, uptr names, uptr values, s32 nameCount);
__svc(0x7B) bit32 Backdoor(uptr callback);
__svc(0x7C) bit32 KernelSetState(u32 type, u32 param0, u32 param1, u32 param2);
// (not noreturn: the applet functions return their result after it)
__svc(0x03) void ExitProcess(); // svc 0x03
} // namespace detail

// QueryMemory output (3dbrew "MemoryInfo")
struct MemoryInfo {
    uptr baseAddress;
    u32 size;
    u32 permission;
    u32 state;
};
ASSERT_SIZE(MemoryInfo, 0x10);

// QueryMemory output (3dbrew "PageInfo")
struct PageInfo {
    u32 flags;
};
ASSERT_SIZE(PageInfo, 0x4);

nn::Result ControlMemory(u32* outAddr, u32 addr0, u32 addr1, u32 size, u32 operation, u32 permission); // svc 0x01 | 0x0011DC50 (name from reference symbols)
nn::Result QueryMemory(MemoryInfo* info, PageInfo* page, u32 addr); // svc 0x02 | 0x0011F440 (name inferred from the svc number)
// (an out-of-line function; the applet functions use the svc directly)
void ExitProcess(); // svc 0x03 | 0x0011C7C4 (name inferred from the svc number)
inline nn::Result GetProcessAffinityMask(u8* affinityMask, nn::Handle process, s32 processorCount) // svc 0x04
{
    return detail::GetProcessAffinityMask(reinterpret_cast<uptr>(affinityMask), process.GetPrintableBits(), processorCount);
}
inline nn::Result SetProcessAffinityMask(nn::Handle process, const u8* affinityMask, s32 processorCount) // svc 0x05
{
    return detail::SetProcessAffinityMask(process.GetPrintableBits(), reinterpret_cast<uptr>(affinityMask), processorCount);
}
nn::Result GetProcessIdealProcessor(s32* processorId, nn::Handle process); // svc 0x06
inline nn::Result SetProcessIdealProcessor(nn::Handle process, s32 processorId) // svc 0x07
{
    return detail::SetProcessIdealProcessor(process.GetPrintableBits(), processorId);
}
nn::Result CreateThread(nn::Handle* thread, void (*entry)(uptr), uptr arg, uptr stackTop, s32 priority, s32 coreNo); // svc 0x08 | 0x00122BD4 (name from reference symbols)
// (the only copy of "svc 0x09" in the binary: an out-of-line function)
DECOMP_NORETURN void ExitThread(); // svc 0x09 | 0x0012F3D0 (name inferred from the svc number)
inline void SleepThread(s64 nanoSeconds) { svcSleepThread(nanoSeconds); } // svc 0x0A
nn::Result GetThreadPriority(s32* priority, nn::Handle thread); // svc 0x0B | 0x0013DDB0 (name from reference symbols)
inline nn::Result SetThreadPriority(nn::Handle thread, s32 priority) // svc 0x0C
{
    return detail::SetThreadPriority(thread.GetPrintableBits(), priority);
}
inline nn::Result GetThreadAffinityMask(u8* affinityMask, nn::Handle thread, s32 processorCount) // svc 0x0D
{
    return detail::GetThreadAffinityMask(reinterpret_cast<uptr>(affinityMask), thread.GetPrintableBits(), processorCount);
}
inline nn::Result SetThreadAffinityMask(nn::Handle thread, const u8* affinityMask, s32 processorCount) // svc 0x0E
{
    return detail::SetThreadAffinityMask(thread.GetPrintableBits(), reinterpret_cast<uptr>(affinityMask), processorCount);
}
nn::Result GetThreadIdealProcessor(s32* processorId, nn::Handle thread); // svc 0x0F
inline nn::Result SetThreadIdealProcessor(nn::Handle thread, s32 processorId) // svc 0x10
{
    return detail::SetThreadIdealProcessor(thread.GetPrintableBits(), processorId);
}
__svc(0x11) s32 GetCurrentProcessorNumber(); // svc 0x11
nn::Result Run(nn::Handle process, s32 priority, u32 stackSize, s32 argc, u16* argv, u16* envp); // svc 0x12 | loader only
nn::Result CreateMutex(nn::Handle* mutex, bool initialLocked); // svc 0x13 | 0x0014FB90 (name from reference symbols)
inline nn::Result ReleaseMutex(nn::Handle mutex) { return detail::ReleaseMutex(mutex.GetPrintableBits()); } // svc 0x14
nn::Result CreateSemaphore(nn::Handle* semaphore, s32 initialCount, s32 maxCount); // svc 0x15
nn::Result ReleaseSemaphore(s32* count, nn::Handle semaphore, s32 releaseCount); // svc 0x16
nn::Result CreateEvent(nn::Handle* event, nn::os::ResetType resetType); // svc 0x17 | 0x0012840C (name from reference symbols)
inline nn::Result SignalEvent(nn::Handle event) { return detail::SignalEvent(event.GetPrintableBits()); } // svc 0x18
inline nn::Result ClearEvent(nn::Handle event) { return detail::ClearEvent(event.GetPrintableBits()); } // svc 0x19
nn::Result CreateTimer(nn::Handle* timer, nn::os::ResetType resetType); // svc 0x1A
nn::Result SetTimer(nn::Handle timer, s64 initial, s64 interval); // svc 0x1B
inline nn::Result CancelTimer(nn::Handle timer) { return detail::CancelTimer(timer.GetPrintableBits()); } // svc 0x1C
inline nn::Result ClearTimer(nn::Handle timer) { return detail::ClearTimer(timer.GetPrintableBits()); } // svc 0x1D
nn::Result CreateMemoryBlock(nn::Handle* memoryBlock, uptr addr, u32 size, u32 myPermission, u32 otherPermission); // svc 0x1E | 0x00135C8C (name from reference symbols)
inline nn::Result MapMemoryBlock(nn::Handle memoryBlock, uptr addr, u32 myPermission, u32 otherPermission) // svc 0x1F
{
    return detail::MapMemoryBlock(memoryBlock.GetPrintableBits(), addr, myPermission, otherPermission);
}
inline nn::Result UnmapMemoryBlock(nn::Handle memoryBlock, uptr addr) // svc 0x20
{
    return detail::UnmapMemoryBlock(memoryBlock.GetPrintableBits(), addr);
}
nn::Result CreateAddressArbiter(nn::Handle* arbiter); // svc 0x21 | 0x0011F428 (name from reference symbols)
nn::Result ArbitrateAddress(nn::Handle arbiter, uptr addr, nn::os::ArbitrationType type, s32 value, s64 timeout); // svc 0x22 | 0x00135C5C (name from reference symbols)
inline nn::Result CloseHandle(nn::Handle handle) { return detail::CloseHandle(handle.GetPrintableBits()); } // svc 0x23
// (the timeout is in r2 and r3, r1 is not used; __svc takes no 64 bit arguments)
inline nn::Result WaitSynchronization1(nn::Handle handle, s64 timeout) // svc 0x24 | 3dbrew: WaitSynchronization1
{
    const bit32 handleBits = handle.GetPrintableBits();
    const u32 low = static_cast<u32>(timeout);
    const u32 high = static_cast<u32>(timeout >> 32);
    bit32 result;
    __asm { svc 0x24, {r0=handleBits, r2=low, r3=high}, {result=r0}, {r1} }
    return result;
}
nn::Result WaitSynchronizationN(s32* index, const nn::Handle* handles, s32 handleCount, bool waitAll, s64 timeout); // svc 0x25 | 0x00128444 (name from reference symbols)
nn::Result DuplicateHandle(nn::Handle* out, nn::Handle original); // svc 0x27 | 0x0014FBA8 (name from reference symbols)
__svc(0x28) s64 GetSystemTick(); // svc 0x28
nn::Result GetHandleInfo(s64* out, nn::Handle handle, u32 type); // svc 0x29 | 0x0014FBC0 (name inferred from the svc number)
nn::Result GetSystemInfo(s64* out, u32 type, s32 param); // svc 0x2A
nn::Result GetProcessInfo(s64* out, nn::Handle process, u32 type); // svc 0x2B | 0x00122BF8 (name inferred from the svc number)
nn::Result GetThreadInfo(s64* out, nn::Handle thread, u32 type); // svc 0x2C
nn::Result ConnectToPort(nn::Handle* session, const char* portName); // svc 0x2D | 0x001283F4 (name from reference symbols)
inline nn::Result SendSyncRequest(nn::Handle session) // svc 0x32
{
    return detail::SendSyncRequest(session.GetPrintableBits());
}
nn::Result OpenProcess(nn::Handle* process, u32 processId); // svc 0x33
nn::Result OpenThread(nn::Handle* thread, nn::Handle process, u32 threadId); // svc 0x34
nn::Result GetProcessId(u32* processId, nn::Handle process); // svc 0x35 | 0x0012F3D8 (name from reference symbols)
nn::Result GetProcessIdOfThread(u32* processId, nn::Handle thread); // svc 0x36
nn::Result GetThreadId(u32* threadId, nn::Handle thread); // svc 0x37 | 0x0013A354 (name from reference symbols)
nn::Result GetResourceLimit(nn::Handle* resourceLimit, nn::Handle process); // svc 0x38 | 0x0011DC74 (name from reference symbols)
inline nn::Result GetResourceLimitLimitValues(s64* values, nn::Handle resourceLimit, const u32* names, s32 nameCount) // svc 0x39
{
    return detail::GetResourceLimitLimitValues(reinterpret_cast<uptr>(values), resourceLimit.GetPrintableBits(), reinterpret_cast<uptr>(names), nameCount);
}
inline nn::Result GetResourceLimitCurrentValues(s64* values, nn::Handle resourceLimit, const u32* names, s32 nameCount) // svc 0x3A
{
    return detail::GetResourceLimitCurrentValues(reinterpret_cast<uptr>(values), resourceLimit.GetPrintableBits(), reinterpret_cast<uptr>(names), nameCount);
}
// (the only copy of "svc 0x3C" in the binary: an out-of-line function)
void Break(u32 reason, const void* data, u32 size); // svc 0x3C | 0x00135C84 (name inferred from the svc number) | data / size only for the CRO notifications
inline nn::Result OutputDebugString(const char* string, s32 length) // svc 0x3D
{
    return detail::OutputDebugString(reinterpret_cast<uptr>(string), length);
}
nn::Result CreatePort(nn::Handle* serverPort, nn::Handle* clientPort, const char* name, s32 maxSessions); // svc 0x47
nn::Result CreateSessionToPort(nn::Handle* session, nn::Handle clientPort); // svc 0x48
nn::Result CreateSession(nn::Handle* serverSession, nn::Handle* clientSession); // svc 0x49
nn::Result AcceptSession(nn::Handle* session, nn::Handle serverPort); // svc 0x4A
nn::Result ReplyAndReceive(s32* index, const nn::Handle* handles, s32 handleCount, nn::Handle replyTarget); // svc 0x4F
inline nn::Result BindInterrupt(u32 interruptId, nn::Handle event, s32 priority, bool isManualClear) // svc 0x50
{
    return detail::BindInterrupt(interruptId, event.GetPrintableBits(), priority, isManualClear);
}
inline nn::Result UnbindInterrupt(u32 interruptId, nn::Handle event) // svc 0x51
{
    return detail::UnbindInterrupt(interruptId, event.GetPrintableBits());
}
inline nn::Result InvalidateProcessDataCache(nn::Handle process, uptr addr, u32 size) // svc 0x52
{
    return detail::InvalidateProcessDataCache(process.GetPrintableBits(), addr, size);
}
inline nn::Result StoreProcessDataCache(nn::Handle process, uptr addr, u32 size) // svc 0x53
{
    return detail::StoreProcessDataCache(process.GetPrintableBits(), addr, size);
}
inline nn::Result FlushProcessDataCache(nn::Handle process, uptr addr, u32 size) // svc 0x54
{
    return detail::FlushProcessDataCache(process.GetPrintableBits(), addr, size);
}
inline nn::Result StopDma(nn::Handle dma) { return detail::StopDma(dma.GetPrintableBits()); } // svc 0x56
inline nn::Result GetDmaState(void* state, nn::Handle dma) // svc 0x57
{
    return detail::GetDmaState(reinterpret_cast<uptr>(state), dma.GetPrintableBits());
}
inline nn::Result SetGpuProt(bool useApplicationRestriction) // svc 0x59
{
    return detail::SetGpuProt(useApplicationRestriction);
}
inline nn::Result SetWifiEnabled(bool enabled) { return detail::SetWifiEnabled(enabled); } // svc 0x5A
nn::Result DebugActiveProcess(nn::Handle* debug, u32 processId); // svc 0x60 | debug
inline nn::Result BreakDebugProcess(nn::Handle debug) // svc 0x61 | debug
{
    return detail::BreakDebugProcess(debug.GetPrintableBits());
}
inline nn::Result TerminateDebugProcess(nn::Handle debug) // svc 0x62 | debug
{
    return detail::TerminateDebugProcess(debug.GetPrintableBits());
}
inline nn::Result GetProcessDebugEvent(void* info, nn::Handle debug) // svc 0x63 | debug
{
    return detail::GetProcessDebugEvent(reinterpret_cast<uptr>(info), debug.GetPrintableBits());
}
inline nn::Result ContinueDebugEvent(nn::Handle debug, u32 flags) // svc 0x64 | debug
{
    return detail::ContinueDebugEvent(debug.GetPrintableBits(), flags);
}
nn::Result GetProcessList(s32* processCount, u32* processIds, s32 maxCount); // svc 0x65
nn::Result GetThreadList(s32* threadCount, u32* threadIds, s32 maxCount, nn::Handle process); // svc 0x66
inline nn::Result GetDebugThreadContext(void* context, nn::Handle debug, u32 threadId, u32 controlFlags) // svc 0x67 | debug
{
    return detail::GetDebugThreadContext(reinterpret_cast<uptr>(context), debug.GetPrintableBits(), threadId, controlFlags);
}
inline nn::Result SetDebugThreadContext(nn::Handle debug, u32 threadId, void* context, u32 controlFlags) // svc 0x68 | debug
{
    return detail::SetDebugThreadContext(debug.GetPrintableBits(), threadId, reinterpret_cast<uptr>(context), controlFlags);
}
nn::Result QueryDebugProcessMemory(MemoryInfo* info, PageInfo* page, nn::Handle debug, uptr addr); // svc 0x69 | debug
inline nn::Result ReadProcessMemory(void* buffer, nn::Handle debug, uptr addr, u32 size) // svc 0x6A | debug
{
    return detail::ReadProcessMemory(reinterpret_cast<uptr>(buffer), debug.GetPrintableBits(), addr, size);
}
inline nn::Result WriteProcessMemory(nn::Handle debug, const void* buffer, uptr addr, u32 size) // svc 0x6B | debug
{
    return detail::WriteProcessMemory(debug.GetPrintableBits(), reinterpret_cast<uptr>(buffer), addr, size);
}
inline nn::Result SetHardwareBreakPoint(s32 registerId, u32 control, u32 value) // svc 0x6C | debug
{
    return detail::SetHardwareBreakPoint(registerId, control, value);
}
nn::Result ControlProcessMemory(nn::Handle process, uptr addr0, uptr addr1, u32 size, u32 type, u32 permission); // svc 0x70
inline nn::Result MapProcessMemory(nn::Handle process, uptr destAddr, u32 size) // svc 0x71
{
    return detail::MapProcessMemory(process.GetPrintableBits(), destAddr, size);
}
inline nn::Result UnmapProcessMemory(nn::Handle process, uptr destAddr, u32 size) // svc 0x72
{
    return detail::UnmapProcessMemory(process.GetPrintableBits(), destAddr, size);
}
inline nn::Result TerminateProcess(nn::Handle process) // svc 0x76
{
    return detail::TerminateProcess(process.GetPrintableBits());
}
inline nn::Result SetProcessResourceLimits(nn::Handle process, nn::Handle resourceLimit) // svc 0x77
{
    return detail::SetProcessResourceLimits(process.GetPrintableBits(), resourceLimit.GetPrintableBits());
}
nn::Result CreateResourceLimit(nn::Handle* resourceLimit); // svc 0x78
inline nn::Result SetResourceLimitValues(nn::Handle resourceLimit, const u32* names, const s64* values, s32 nameCount) // svc 0x79
{
    return detail::SetResourceLimitValues(resourceLimit.GetPrintableBits(), reinterpret_cast<uptr>(names), reinterpret_cast<uptr>(values), nameCount);
}
inline nn::Result Backdoor(s32 (*callback)()) // svc 0x7B | removed in later firmware
{
    return detail::Backdoor(reinterpret_cast<uptr>(callback));
}
inline nn::Result KernelSetState(u32 type, u32 param0, u32 param1, u32 param2) // svc 0x7C
{
    return detail::KernelSetState(type, param0, param1, param2);
}
nn::Result QueryProcessMemory(MemoryInfo* info, PageInfo* page, nn::Handle process, uptr addr); // svc 0x7D

} // namespace svc
} // namespace nn
