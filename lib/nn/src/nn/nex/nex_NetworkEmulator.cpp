#include "nn/nex/nex_NetworkEmulator.h"
#include "nn/nex/nex_Platform.h"
#include "nn/nex/nex_Time.h"

namespace nn {
namespace nex {
static void AddTime(Time& time, u32 milliseconds)
{
    time += milliseconds;
}
namespace {
// (inline) a random number from 0 to max
inline f32 GetRandomRatio(f32 max)
{
    RandomNumberGenerator& generator = Platform::GetRandomNumberGenerator();
    if (max > 0.0f) {
        return generator.GetRandomNumber(0x10000) * (1.0f / 0x10000) * max;
    }
    return 0.0f;
}
} // namespace

// 0x007D4000
// 0x007D3FD0 (deleting dtor)
template <typename T>
TimedQueue<T>::~TimedQueue()
{
    while (m_Entries.size() != 0) {
        PopHead();
    }
}

// 0x007D3C98 | fefates:bytes [tier B]
template <typename T>
void TimedQueue<T>::Queue(const T& value, nn::nex::Time time)
{
    typename qList<Entry>::iterator itPos = m_Entries.end();
    while (itPos != m_Entries.begin()) {
        typename qList<Entry>::iterator itPrev = itPos;
        --itPrev;
        if (!(time < itPrev->m_Time)) {
            break;
        }
        itPos = itPrev;
    }
    Entry entry(value);
    entry.m_Time = time;
    m_Entries.insert(itPos, entry);
}

// 0x007D3EA4 (name is ours)
template <typename T>
bool TimedQueue<T>::IsHeadReady(nn::nex::Time time)
{
    return m_Entries.size() != 0 && !(time < m_Entries.front().m_Time);
}

// 0x007D3F68 | fefates:callgraph [tier B]
template <typename T>
T TimedQueue<T>::GetHead(nn::nex::Time time)
{
    return m_Entries.front().m_Value;
}

// 0x007D3EE0 (name is ours)
template <typename T>
void TimedQueue<T>::PopHead()
{
    m_Entries.pop_front();
}

// 0x007D4678
// 0x007D4648 (deleting dtor)
template <typename T>
VirtualModem<T>::~VirtualModem()
{
    // nothing to do
}

// 0x007D45C8 | fefates:callgraph
template <typename T>
void VirtualModem<T>::Queue(const T& value, nn::nex::Time time)
{
    if (m_NextTime < time) {
        m_NextTime = time;
    }
    Time start = m_NextTime;
    TimedQueue<T>::Queue(value, start);
    if (m_pDevice->m_Bandwidth != -1) {
        u32 size = value.GetSize();
        s32 bandwidth = m_pDevice->m_Bandwidth;
        AddTime(m_NextTime, size * 8000 / bandwidth);
    }
}

// 0x007D70E0
// 0x007D70BC (deleting dtor)
template <typename T>
VirtualInternet<T>::~VirtualInternet()
{
    // nothing to do
}

// 0x007D6F1C | fefates:callgraph
template <typename T>
void VirtualInternet<T>::Queue(const T& value, nn::nex::Time time)
{
    f32 lossRate = m_pDevice->m_LossRate;
    if (GetRandomRatio(1.0f) >= lossRate) {
        s32 latency = m_pDevice->m_Latency;
        s32 jitter = m_pDevice->m_Jitter;
        if (jitter != 0) {
            TimedQueue<T>::Queue(value, time + latency + static_cast<s32>(Platform::GetRandomNumber(jitter)));
        } else {
            TimedQueue<T>::Queue(value, time + latency);
        }
    }
}

template class TimedQueue<nn::nex::NetworkEmulator::NetworkPacket>;
template class VirtualModem<nn::nex::NetworkEmulator::NetworkPacket>;
template class VirtualInternet<nn::nex::NetworkEmulator::NetworkPacket>;

// 0x0037AD74 | mk7dlp:callseq [tier A]
nn::nex::NetworkEmulator::NetworkEmulator(nn::nex::EmulationDevice* pDevice) : m_Modem(pDevice), m_Internet(pDevice), m_pDevice(pDevice)
{
}

// 0x0037A6AC | fefates:bytes [tier B]
void nn::nex::NetworkEmulator::Queue(nn::nex::Buffer* pBuffer, nn::nex::InetAddress& address)
{
    m_Modem.Queue(NetworkPacket(pBuffer, address), SystemClock::GetTime());
}

// 0x0037A7C4 | fefates:bytes [tier B]
__attribute__((noinline)) void nn::nex::NetworkEmulator::Dequeue(nn::nex::Buffer* pBuffer)
{
    NetworkPacket packet = m_Internet.GetHead(SystemClock::GetTime());
    m_Internet.RemoveHead();
}

// 0x0037A8AC | fefates:callgraph [tier C]
bool nn::nex::NetworkEmulator::GetHead(nn::nex::Buffer** ppBuffer, nn::nex::InetAddress* pAddress)
{
    // the packets that left the modem go into the internet
    while (m_Modem.IsHeadReady(SystemClock::GetTime())) {
        m_Internet.Queue(m_Modem.GetHead(SystemClock::GetTime()), SystemClock::GetTime());
        {
            NetworkPacket packet = m_Modem.GetHead(SystemClock::GetTime());
            m_Modem.RemoveHead();
        }
    }
    if (!m_Internet.IsHeadReady(SystemClock::GetTime())) {
        return false;
    }
    NetworkPacket packet = m_Internet.GetHead(SystemClock::GetTime());
    if (ppBuffer != NULL) {
        *ppBuffer = packet.m_pBuffer;
    }
    if (pAddress != NULL) {
        *pAddress = packet.m_Address;
    }
    return true;
}

} // namespace nex
} // namespace nn
