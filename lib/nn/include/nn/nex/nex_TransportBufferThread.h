#pragma once

#include "decomp.h"
#include "nn/nex/nex_ForcedCriticalSection.h"
#include "nn/nex/nex_ObjectThread.h"
#include "nn/nex/nex_TransportBufferThreadInterface.h"
#include "nn/nex/nex_qSortedVector.h"

namespace nn {
namespace nex {
// One thread that sends and fills the transport buffer sets of all sockets in turn. The names of
// the members and of the functions without a reference name are ours.
// RTTI N2nn3nex21TransportBufferThreadE @ 0x008CEB50
// vtable 0x008FDF10 (vptr 0x008FDF18), offset_to_top 0, 8 entries
class TransportBufferThread : public ::nn::nex::TransportBufferThreadInterface
{
public:
    static const u32 LOCK_LEVEL = 0x8000;

    // (inline in SocketTransport)
    TransportBufferThread();
    virtual ~TransportBufferThread(); // 0x0039AD70 slot 0x00
    // 0x0039AC84 slot 0x04 (deleting dtor)
    virtual bool Start(); // 0x0039AC58 slot 0x08
    virtual void Stop(); // 0x0039AC34 slot 0x0C
    virtual bool InsertSocketPort(unsigned short port, nn::nex::QueuingSocket* pSocket); // 0x0039AB14 slot 0x10
    virtual void EraseSocketPort(unsigned short port); // 0x0039AAD4 slot 0x14
    virtual void SetPriority(int priority); // 0x0039A998 slot 0x18
    virtual int GetPriority() { return m_Thread.m_Priority; } // 0x0072CE40 slot 0x1C

    // the function of the thread
    void Run(void* pArgument); // 0x0039A9D4

    volatile bool m_IsStopRequested;                  // 0x04
    u32 m_Context;                                    // 0x08 (the pseudo singleton context of the creator)
    ForcedCriticalSection m_Lock;                     // 0x0C
    qSortedVector<u16, QueuingSocket*> m_Sockets;     // 0x34
    ObjectThread<TransportBufferThread, void*> m_Thread; // 0x44

    // the settings of the transport buffer threads (the names are ours; the one that selects the
    // kind of thread is Core::s_TransportBufferThreadMode)
    static bool s_Unknown0x96C92F; // (never read)
    static bool s_UsesTransportBuffer;
    static u32 s_BufferCount;
    static u32 s_SleepTime;    // milliseconds between the rounds (0: a yield)
    static s32 s_Priority;
    static s32 s_SendPriority; // (TransportBufferMultiThread)
    static u32 s_ReceiveCount;             // the buffers received per socket and round
    static u32 s_SendCount;                // the buffers sent per socket and round
    static s32 s_CoreNo;
    // (the linker removed the functions that set the settings that nothing reads)
    static void SetUnknown0x96C92F(bool value);
};
ASSERT_OFFSET(TransportBufferThread, m_Sockets, 0x34);
ASSERT_OFFSET(TransportBufferThread, m_Thread, 0x44);
ASSERT_SIZE(TransportBufferThread, 0x78);
} // namespace nex
} // namespace nn
