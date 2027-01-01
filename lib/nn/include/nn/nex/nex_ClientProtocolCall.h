#pragma once

#include "decomp.h"
#include "nn/nex/_Type_buffer/_Type_buffer_Api.h"
#include "nn/nex/_Type_qresult/_Type_qresult_Api.h"
#include "nn/nex/_Type_stationurl/_Type_stationurl_Api.h"
#include "nn/nex/_Type_string/_Type_string_Api.h"
#include "nn/nex/nex_Buffer.h"
#include "nn/nex/nex_ClientProtocol.h"
#include "nn/nex/nex_Core.h"
#include "nn/nex/nex_Message.h"
#include "nn/nex/nex_ProtocolCallContext.h"
#include "nn/nex/nex_ProtocolRequestBroker.h"
#include "nn/nex/nex_Scheduler.h"
#include "nn/nex/nex_StationURL.h"
#include "nn/nex/nex_String.h"

namespace nn {
namespace nex {
// The parts of the calls of the generated protocol clients (inline in every call; the names are
// ours).
namespace ClientProtocolCall {
// the flag of the protocols whose local calls are sent without the lock
const u32 FLAG_SEND_UNLOCKED = 1 << 4;

// the lock of the scheduler
inline CriticalSection& GetLock()
{
    Core* pCore = Core::GetInstance();
    return (pCore != NULL ? pCore->m_pScheduler : NULL)->m_Lock;
}

// the lock of the scheduler through the out-of-line Scheduler::GetInstance (the clients of the
// smaller protocols)
inline CriticalSection& GetSchedulerLock()
{
    return Scheduler::GetInstance()->m_Lock;
}

// the lock of a call: entered for the start of the request and left explicitly, before or after the sending (every
// generated call has the whole sequence in its body; the class name is ours)
class CallLock
{
public:
    explicit CallLock(CriticalSection& lock) : m_pLock(&lock) { m_pLock->Enter(); }
    void Leave() { m_pLock->Leave(); }

    CriticalSection* m_pLock; // 0x00
};

// (inline) the protocol key of a request: InitMessage of the request broker without its call. A template over the
// method, because ARMCC gives the original's registers only to a helper with one caller (name is ours)
template <int METHOD>
inline void AddRequestKey(Message* pMessage, u16 protocolId, Protocol::_Command type = Protocol::COMMAND_REQUEST)
{
    Protocol::AddProtocolKey(pMessage, type, protocolId);
}

// the results of a call: into the return values, or into temporaries if they are null
inline void ExtractReturn(Message* pMessage, qResult* pResult)
{
    if (pResult != NULL) {
        _Type_qresult::Extract(pMessage, pResult);
    } else {
        qResult temporary[1];
        _Type_qresult::Extract(pMessage, temporary);
    }
}
inline void ExtractReturn(Message* pMessage, u32* pValue)
{
    if (pValue != NULL) {
        pMessage->ExtractPrimitive(pValue);
    } else {
        u32 temporary;
        pMessage->ExtractPrimitive(&temporary);
    }
}
inline void ExtractReturn(Message* pMessage, bool* pValue)
{
    if (pValue != NULL) {
        *pMessage >> *pValue;
    } else {
        bool temporary;
        *pMessage >> temporary;
    }
}
inline void ExtractReturn(Message* pMessage, Buffer* pBuffer)
{
    if (pBuffer != NULL) {
        _Type_buffer::Extract(pMessage, pBuffer);
    } else {
        Buffer temporary[1];
        _Type_buffer::Extract(pMessage, temporary);
    }
}
inline void ExtractReturn(Message* pMessage, String* pString)
{
    if (pString != NULL) {
        _Type_string::Extract(pMessage, pString);
    } else {
        String temporary[1];
        _Type_string::Extract(pMessage, temporary);
    }
}
inline void ExtractReturn(Message* pMessage, StationURL* pURL)
{
    if (pURL != NULL) {
        _Type_stationurl::Extract(pMessage, pURL);
    } else {
        StationURL temporary[1];
        _Type_stationurl::Extract(pMessage, temporary);
    }
}
} // namespace ClientProtocolCall
} // namespace nex
} // namespace nn
