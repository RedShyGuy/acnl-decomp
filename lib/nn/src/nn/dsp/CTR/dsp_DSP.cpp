#include "nn/dsp/CTR/dsp_DSP.h"
#include "nn/os/os_IpcCommand.h"
#include "nn/svc/svc_Api.h"

namespace nn {
namespace dsp {
namespace CTR {
namespace {
// command headers (3dbrew "DSP Services")
const bit32 COMMAND_RECV_DATA = 0x00010040;
const bit32 COMMAND_RECV_DATA_IS_READY = 0x00020040;
const bit32 COMMAND_SET_SEMAPHORE = 0x00070040;
const bit32 COMMAND_CONVERT_PROCESS_ADDRESS_FROM_DSP_DRAM = 0x000C0040;
const bit32 COMMAND_WRITE_PROCESS_PIPE = 0x000D0082;
const bit32 COMMAND_READ_PIPE_IF_POSSIBLE = 0x001000C0;
const bit32 COMMAND_LOAD_COMPONENT = 0x001100C2;
const bit32 COMMAND_UNLOAD_COMPONENT = 0x00120000;
const bit32 COMMAND_FLUSH_DATA_CACHE = 0x00130082;
const bit32 COMMAND_REGISTER_INTERRUPT_EVENTS = 0x00150082;
const bit32 COMMAND_GET_SEMAPHORE_EVENT_HANDLE = 0x00160000;
const bit32 COMMAND_SET_SEMAPHORE_MASK = 0x00170040;
const bit32 COMMAND_FORCE_HEADPHONE_OUT = 0x00200040;

inline nn::Result Send(const nn::Handle& session, bit32* command)
{
    nn::Result result = nn::svc::SendSyncRequest(session);
    if (result.IsFailure()) {
        return result;
    }
    return nn::Result(command[1]);
}
} // namespace

// 0x00130B28 | fefates:bytes [tier B]
nn::Result nn::dsp::CTR::DSP::ForceHeadphoneOut(bool isForced)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_FORCE_HEADPHONE_OUT;
    nn::os::detail::SetIpcParameter(&command[1], isForced);
    return Send(m_Session, command);
}

// 0x00136864 | nintendogs:bytes [tier A]
nn::Result nn::dsp::CTR::DSP::LoadComponent(const unsigned char* component, unsigned size, unsigned short programMask, unsigned short dataMask,
                                            bool* pIsLoaded)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_LOAD_COMPONENT;
    command[1] = size;
    nn::os::detail::SetIpcParameter(&command[2], programMask);
    nn::os::detail::SetIpcParameter(&command[3], dataMask);
    nn::os::detail::SetIpcReadBuffer(&command[4], component, size);
    nn::Result result = nn::svc::SendSyncRequest(m_Session);
    if (result.IsFailure()) {
        return result;
    }
    *pIsLoaded = *reinterpret_cast<bool*>(&command[2]);
    return nn::Result(command[1]);
}

// 0x001368C4 | nintendogs:bytes [tier A]
nn::Result nn::dsp::CTR::DSP::UnloadComponent()
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_UNLOAD_COMPONENT;
    return Send(m_Session, command);
}

// 0x001436D0 | nintendogs:bytes [tier A]
nn::Result nn::dsp::CTR::DSP::FlushDataCache(nn::Handle process, unsigned address, unsigned size)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_FLUSH_DATA_CACHE;
    command[1] = address;
    command[2] = size;
    nn::os::detail::SetIpcCopyHandle(&command[3], process, index);
    return Send(m_Session, command);
}

// 0x003517E8 | nintendogs:bytes [tier A]
nn::Result nn::dsp::CTR::DSP::SetSemaphore(unsigned short value)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_SET_SEMAPHORE;
    nn::os::detail::SetIpcParameter(&command[1], value);
    return Send(m_Session, command);
}

// 0x00351820 | nintendogs:bytes [tier A]
nn::Result nn::dsp::CTR::DSP::RecvDataIsReady(unsigned short registerNumber, bool* pIsReady)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_RECV_DATA_IS_READY;
    nn::os::detail::SetIpcParameter(&command[1], registerNumber);
    nn::Result result = nn::svc::SendSyncRequest(m_Session);
    if (result.IsFailure()) {
        return result;
    }
    *pIsReady = *reinterpret_cast<bool*>(&command[2]);
    return nn::Result(command[1]);
}

// 0x00351864 | nintendogs:bytes [tier A]
nn::Result nn::dsp::CTR::DSP::SetSemaphoreMask(unsigned short mask)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_SET_SEMAPHORE_MASK;
    nn::os::detail::SetIpcParameter(&command[1], mask);
    return Send(m_Session, command);
}

// 0x0035189C | nintendogs:bytes [tier A]
nn::Result nn::dsp::CTR::DSP::WriteProcessPipe(int channel, const unsigned char* buffer, unsigned size)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_WRITE_PROCESS_PIPE;
    command[1] = channel;
    command[2] = size;
    nn::os::detail::SetIpcStaticBuffer(&command[3], buffer, size, 1);
    return Send(m_Session, command);
}

// 0x003518E4 | nintendogs:bytes [tier A]
nn::Result nn::dsp::CTR::DSP::ReadPipeIfPossible(int channel, int peer, unsigned char* buffer, unsigned short size, unsigned short* pReadSize)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_READ_PIPE_IF_POSSIBLE;
    command[1] = channel;
    command[2] = peer;
    nn::os::detail::SetIpcParameter(&command[3], size);
    nn::Result result;
    {
        nn::os::detail::IpcReceiveBuffers<1> receiveBuffers;
        receiveBuffers.Set(0, buffer, size, index);
        result = nn::svc::SendSyncRequest(m_Session);
    }
    if (result.IsFailure()) {
        return result;
    }
    *pReadSize = *reinterpret_cast<u16*>(&command[2]);
    return nn::Result(command[1]);
}

// 0x0035194C | nintendogs:bytes [tier A]
nn::Result nn::dsp::CTR::DSP::GetSemaphoreEventHandle(nn::Handle* pEvent)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_GET_SEMAPHORE_EVENT_HANDLE;
    nn::Result result = nn::svc::SendSyncRequest(m_Session);
    if (result.IsFailure()) {
        return result;
    }
    *pEvent = nn::Handle(command[3]);
    return nn::Result(command[1]);
}

// 0x00351980 | nintendogs:bytes [tier A]
nn::Result nn::dsp::CTR::DSP::RegisterInterruptEvents(nn::Handle event, int interrupt, int channel)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_REGISTER_INTERRUPT_EVENTS;
    command[1] = interrupt;
    command[2] = channel;
    nn::os::detail::SetIpcCopyHandle(&command[3], event, index);
    return Send(m_Session, command);
}

// 0x003519BC | nintendogs:bytes [tier A]
nn::Result nn::dsp::CTR::DSP::ConvertProcessAddressFromDspDram(unsigned address, unsigned* pAddress)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_CONVERT_PROCESS_ADDRESS_FROM_DSP_DRAM;
    command[1] = address;
    nn::Result result = nn::svc::SendSyncRequest(m_Session);
    if (result.IsFailure()) {
        return result;
    }
    *pAddress = command[2];
    return nn::Result(command[1]);
}

// 0x003519F8 | nintendogs:bytes [tier A]
nn::Result nn::dsp::CTR::DSP::RecvData(unsigned short registerNumber, unsigned short* pData)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_RECV_DATA;
    nn::os::detail::SetIpcParameter(&command[1], registerNumber);
    nn::Result result = nn::svc::SendSyncRequest(m_Session);
    if (result.IsFailure()) {
        return result;
    }
    *pData = *reinterpret_cast<u16*>(&command[2]);
    return nn::Result(command[1]);
}

} // namespace CTR
} // namespace dsp
} // namespace nn
