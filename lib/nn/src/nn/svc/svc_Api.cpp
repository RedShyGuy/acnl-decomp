// Assembly wrappers of the system calls that the original has as functions (the others are __svc in svc_Api.h).
// Instructions marked with an address are copied
// from ACNL USA 1.5 (orig/0004000000086300/code.elf).

#include "nn/svc/svc_Api.h"

namespace nn {
namespace svc {

// 0x0011DC50 | copied from the binary
__asm nn::Result ControlMemory(u32* outAddr, u32 addr0, u32 addr1, u32 size, u32 operation, u32 permission)
{
    push {r0, r4}
    ldr r0, [sp, #8]
    ldr r4, [sp, #12]
    svc 0x01
    ldr r2, [sp]
    str r1, [r2]
    add sp, sp, #4
    pop {r4}
    bx lr
}

// 0x0011F440 | copied from the binary
__asm nn::Result QueryMemory(MemoryInfo* info, PageInfo* page, u32 addr)
{
    push {r0, r1, r4, r5, r6}
    svc 0x02
    ldr r6, [sp]
    str r1, [r6]
    str r2, [r6, #4]
    str r3, [r6, #8]
    str r4, [r6, #12]
    ldr r6, [sp, #4]
    str r5, [r6]
    add sp, sp, #8
    pop {r4, r5, r6}
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result GetProcessIdealProcessor(s32* processorId, nn::Handle process)
{
    push {r0-r3}
    ldr r1, [sp, #4]
    svc 0x06
    ldr r12, [sp, #0]
    str r1, [r12]
    add sp, sp, #16
    bx lr
}

// 0x00122BD4 | copied from the binary
__asm nn::Result CreateThread(nn::Handle* thread, void (*entry)(uptr), uptr arg, uptr stackTop, s32 priority, s32 coreNo)
{
    push {r0, r4}
    ldr r0, [sp, #8]
    ldr r4, [sp, #12]
    svc 0x08
    ldr r2, [sp]
    str r1, [r2]
    add sp, sp, #4
    pop {r4}
    bx lr
}

// 0x0013DDB0 | copied from the binary
__asm nn::Result GetThreadPriority(s32* priority, nn::Handle thread)
{
    push {r0}
    svc 0x0B
    ldr r2, [sp]
    str r1, [r2]
    add sp, sp, #4
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result GetThreadIdealProcessor(s32* processorId, nn::Handle thread)
{
    push {r0-r3}
    ldr r1, [sp, #4]
    svc 0x0F
    ldr r12, [sp, #0]
    str r1, [r12]
    add sp, sp, #16
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result Run(nn::Handle process, s32 priority, u32 stackSize, s32 argc, u16* argv, u16* envp)
{
    push {r0-r3}
    push {r4, r5}
    ldr r0, [sp, #8]
    ldr r1, [sp, #12]
    ldr r2, [sp, #16]
    ldr r3, [sp, #20]
    ldr r4, [sp, #24]
    ldr r5, [sp, #28]
    svc 0x12
    pop {r4, r5}
    add sp, sp, #16
    bx lr
}

// 0x0014FB90 | copied from the binary
__asm nn::Result CreateMutex(nn::Handle* mutex, bool initialLocked)
{
    push {r0}
    svc 0x13
    ldr r2, [sp]
    str r1, [r2]
    add sp, sp, #4
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result CreateSemaphore(nn::Handle* semaphore, s32 initialCount, s32 maxCount)
{
    push {r0-r3}
    ldr r1, [sp, #4]
    ldr r2, [sp, #8]
    svc 0x15
    ldr r12, [sp, #0]
    str r1, [r12]
    add sp, sp, #16
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result ReleaseSemaphore(s32* count, nn::Handle semaphore, s32 releaseCount)
{
    push {r0-r3}
    ldr r1, [sp, #4]
    ldr r2, [sp, #8]
    svc 0x16
    ldr r12, [sp, #0]
    str r1, [r12]
    add sp, sp, #16
    bx lr
}

// 0x0012840C | copied from the binary
__asm nn::Result CreateEvent(nn::Handle* event, nn::os::ResetType resetType)
{
    push {r0}
    svc 0x17
    ldr r2, [sp]
    str r1, [r2]
    add sp, sp, #4
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result CreateTimer(nn::Handle* timer, nn::os::ResetType resetType)
{
    push {r0-r3}
    ldr r1, [sp, #4]
    svc 0x1A
    ldr r12, [sp, #0]
    str r1, [r12]
    add sp, sp, #16
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result SetTimer(nn::Handle timer, s64 initial, s64 interval)
{
    push {r0-r3}
    push {r4}
    ldr r0, [sp, #4]
    ldr r2, [sp, #12]
    ldr r3, [sp, #16]
    ldr r1, [sp, #20]
    ldr r4, [sp, #24]
    svc 0x1B
    pop {r4}
    add sp, sp, #16
    bx lr
}

// 0x0011C7C4 | copied from the binary
__asm void ExitProcess()
{
    svc 0x03
    bx lr
}

// 0x0012F3D0 | copied from the binary
__asm void ExitThread()
{
    svc 0x09
    bx lr
}

// 0x00135C84 | copied from the binary
__asm void Break(u32 reason, const void* data, u32 size)
{
    svc 0x3C
    bx lr
}

// 0x00135C8C | copied from the binary
__asm nn::Result CreateMemoryBlock(nn::Handle* memoryBlock, uptr addr, u32 size, u32 myPermission, u32 otherPermission)
{
    push {r0}
    ldr r0, [sp, #4]
    svc 0x1E
    ldr r2, [sp]
    str r1, [r2]
    add sp, sp, #4
    bx lr
}

// 0x0011F428 | copied from the binary
__asm nn::Result CreateAddressArbiter(nn::Handle* arbiter)
{
    push {r0}
    svc 0x21
    ldr r2, [sp]
    str r1, [r2]
    add sp, sp, #4
    bx lr
}

// 0x00135C5C | copied from the binary
__asm nn::Result ArbitrateAddress(nn::Handle arbiter, uptr addr, nn::os::ArbitrationType type, s32 value, s64 timeout)
{
    push {r4, r5}
    ldr r4, [sp, #8]
    ldr r5, [sp, #12]
    svc 0x22
    pop {r4, r5}
    bx lr
}

// 0x00128444 | copied from the binary
__asm nn::Result WaitSynchronizationN(s32* index, const nn::Handle* handles, s32 handleCount, bool waitAll, s64 timeout)
{
    push {r0, r4}
    ldr r0, [sp, #8]
    ldr r4, [sp, #12]
    svc 0x25
    ldr r2, [sp]
    str r1, [r2]
    add sp, sp, #4
    pop {r4}
    bx lr
}

// 0x0014FBA8 | copied from the binary
__asm nn::Result DuplicateHandle(nn::Handle* out, nn::Handle original)
{
    push {r0}
    svc 0x27
    ldr r2, [sp]
    str r1, [r2]
    add sp, sp, #4
    bx lr
}

// 0x0014FBC0 | copied from the binary
__asm nn::Result GetHandleInfo(s64* out, nn::Handle handle, u32 type)
{
    push {r0}
    svc 0x29
    ldr r3, [sp]
    str r1, [r3]
    str r2, [r3, #4]
    add sp, sp, #4
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result GetSystemInfo(s64* out, u32 type, s32 param)
{
    push {r0-r3}
    ldr r1, [sp, #4]
    ldr r2, [sp, #8]
    svc 0x2A
    ldr r12, [sp, #0]
    str r1, [r12]
    ldr r12, [sp, #0]
    str r2, [r12, #4]
    add sp, sp, #16
    bx lr
}

// 0x00122BF8 | copied from the binary
__asm nn::Result GetProcessInfo(s64* out, nn::Handle process, u32 type)
{
    push {r0}
    svc 0x2B
    ldr r3, [sp]
    str r1, [r3]
    str r2, [r3, #4]
    add sp, sp, #4
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result GetThreadInfo(s64* out, nn::Handle thread, u32 type)
{
    push {r0-r3}
    ldr r1, [sp, #4]
    ldr r2, [sp, #8]
    svc 0x2C
    ldr r12, [sp, #0]
    str r1, [r12]
    ldr r12, [sp, #0]
    str r2, [r12, #4]
    add sp, sp, #16
    bx lr
}

// 0x001283F4 | copied from the binary
__asm nn::Result ConnectToPort(nn::Handle* session, const char* portName)
{
    push {r0}
    svc 0x2D
    ldr r2, [sp]
    str r1, [r2]
    add sp, sp, #4
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result OpenProcess(nn::Handle* process, u32 processId)
{
    push {r0-r3}
    ldr r1, [sp, #4]
    svc 0x33
    ldr r12, [sp, #0]
    str r1, [r12]
    add sp, sp, #16
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result OpenThread(nn::Handle* thread, nn::Handle process, u32 threadId)
{
    push {r0-r3}
    ldr r1, [sp, #4]
    ldr r2, [sp, #8]
    svc 0x34
    ldr r12, [sp, #0]
    str r1, [r12]
    add sp, sp, #16
    bx lr
}

// 0x0012F3D8 | copied from the binary
__asm nn::Result GetProcessId(u32* processId, nn::Handle process)
{
    push {r0}
    svc 0x35
    ldr r2, [sp]
    str r1, [r2]
    add sp, sp, #4
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result GetProcessIdOfThread(u32* processId, nn::Handle thread)
{
    push {r0-r3}
    ldr r1, [sp, #4]
    svc 0x36
    ldr r12, [sp, #0]
    str r1, [r12]
    add sp, sp, #16
    bx lr
}

// 0x0013A354 | copied from the binary
__asm nn::Result GetThreadId(u32* threadId, nn::Handle thread)
{
    push {r0}
    svc 0x37
    ldr r2, [sp]
    str r1, [r2]
    add sp, sp, #4
    bx lr
}

// 0x0011DC74 | copied from the binary
__asm nn::Result GetResourceLimit(nn::Handle* resourceLimit, nn::Handle process)
{
    push {r0}
    svc 0x38
    ldr r2, [sp]
    str r1, [r2]
    add sp, sp, #4
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result CreatePort(nn::Handle* serverPort, nn::Handle* clientPort, const char* name, s32 maxSessions)
{
    push {r0-r3}
    ldr r2, [sp, #8]
    ldr r3, [sp, #12]
    svc 0x47
    ldr r12, [sp, #0]
    str r1, [r12]
    ldr r12, [sp, #4]
    str r2, [r12]
    add sp, sp, #16
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result CreateSessionToPort(nn::Handle* session, nn::Handle clientPort)
{
    push {r0-r3}
    ldr r1, [sp, #4]
    svc 0x48
    ldr r12, [sp, #0]
    str r1, [r12]
    add sp, sp, #16
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result CreateSession(nn::Handle* serverSession, nn::Handle* clientSession)
{
    push {r0-r3}
    svc 0x49
    ldr r12, [sp, #0]
    str r1, [r12]
    ldr r12, [sp, #4]
    str r2, [r12]
    add sp, sp, #16
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result AcceptSession(nn::Handle* session, nn::Handle serverPort)
{
    push {r0-r3}
    ldr r1, [sp, #4]
    svc 0x4A
    ldr r12, [sp, #0]
    str r1, [r12]
    add sp, sp, #16
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result ReplyAndReceive(s32* index, const nn::Handle* handles, s32 handleCount, nn::Handle replyTarget)
{
    push {r0-r3}
    ldr r1, [sp, #4]
    ldr r2, [sp, #8]
    ldr r3, [sp, #12]
    svc 0x4F
    ldr r12, [sp, #0]
    str r1, [r12]
    add sp, sp, #16
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result DebugActiveProcess(nn::Handle* debug, u32 processId)
{
    push {r0-r3}
    ldr r1, [sp, #4]
    svc 0x60
    ldr r12, [sp, #0]
    str r1, [r12]
    add sp, sp, #16
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result GetProcessList(s32* processCount, u32* processIds, s32 maxCount)
{
    push {r0-r3}
    ldr r1, [sp, #4]
    ldr r2, [sp, #8]
    svc 0x65
    ldr r12, [sp, #0]
    str r1, [r12]
    add sp, sp, #16
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result GetThreadList(s32* threadCount, u32* threadIds, s32 maxCount, nn::Handle process)
{
    push {r0-r3}
    ldr r1, [sp, #4]
    ldr r2, [sp, #8]
    ldr r3, [sp, #12]
    svc 0x66
    ldr r12, [sp, #0]
    str r1, [r12]
    add sp, sp, #16
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result QueryDebugProcessMemory(MemoryInfo* info, PageInfo* page, nn::Handle debug, uptr addr)
{
    push {r0-r3}
    push {r4, r5}
    ldr r2, [sp, #16]
    ldr r3, [sp, #20]
    svc 0x69
    ldr r12, [sp, #8]
    str r1, [r12]
    ldr r12, [sp, #8]
    str r2, [r12, #4]
    ldr r12, [sp, #8]
    str r3, [r12, #8]
    ldr r12, [sp, #8]
    str r4, [r12, #12]
    ldr r12, [sp, #12]
    str r5, [r12]
    pop {r4, r5}
    add sp, sp, #16
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result ControlProcessMemory(nn::Handle process, uptr addr0, uptr addr1, u32 size, u32 type, u32 permission)
{
    push {r0-r3}
    push {r4, r5}
    ldr r0, [sp, #8]
    ldr r1, [sp, #12]
    ldr r2, [sp, #16]
    ldr r3, [sp, #20]
    ldr r4, [sp, #24]
    ldr r5, [sp, #28]
    svc 0x70
    pop {r4, r5}
    add sp, sp, #16
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result CreateResourceLimit(nn::Handle* resourceLimit)
{
    push {r0-r3}
    svc 0x78
    ldr r12, [sp, #0]
    str r1, [r12]
    add sp, sp, #16
    bx lr
}

// not in ACNL - generic wrapper
__asm nn::Result QueryProcessMemory(MemoryInfo* info, PageInfo* page, nn::Handle process, uptr addr)
{
    push {r0-r3}
    push {r4, r5}
    ldr r2, [sp, #16]
    ldr r3, [sp, #20]
    svc 0x7D
    ldr r12, [sp, #8]
    str r1, [r12]
    ldr r12, [sp, #8]
    str r2, [r12, #4]
    ldr r12, [sp, #8]
    str r3, [r12, #8]
    ldr r12, [sp, #8]
    str r4, [r12, #12]
    ldr r12, [sp, #12]
    str r5, [r12]
    pop {r4, r5}
    add sp, sp, #16
    bx lr
}

} // namespace svc
} // namespace nn

// 0x00128428 (name is ours, like svcSleepThread)
extern "C" __asm s64 svcGetSystemTick()
{
    svc 0x28
    bx lr
}

// 0x0012843C | copied from the binary
extern "C" __asm void svcSleepThread(s64 nanoSeconds)
{
    svc 0x0A
    bx lr
}

