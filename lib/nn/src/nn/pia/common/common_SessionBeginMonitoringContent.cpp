#include "nn/pia/common/common_SessionBeginMonitoringContent.h"
#include "nn/cfg/CTR/CTR_Api.h"
#include "nn/pia/common/common_Api.h"
#include "nn/pia/common/common_Result.h"
#include <string.h>

namespace nn {
namespace pia {
namespace common {
namespace {
// m_Version (4.11.1, the version of pia?) and the other constants Initialize sets
const u32 MONITORING_VERSION = 0x040B01FF;
const u8 VALUE_0x1C = 3;
const u8 VALUE_0x1D = 2;
// the end of the block ("PiaM")
const u32 TERMINATOR = 0x5069614D;
const u8 INVALID_U8 = 0xFF;
const u16 INVALID_U16 = 0xFFFF;
const u32 INVALID_U32 = 0xFFFFFFFF;
} // namespace

// 0x00AE6C40
SessionBeginMonitoringContent g_SessionBeginMonitoringContent;

// 0x0042843C (name is ours)
void nn::pia::common::SessionBeginMonitoringContent::Initialize()
{
    memset(this, 0xFF, sizeof(*this));
    m_Header.m_Version = MonitoringHeader::VERSION;
    m_Header.m_Type = 0;
    m_Header.m_Size = GetSerializedSize();
    m_Version = MONITORING_VERSION;
    m_Unknown0x1C = VALUE_0x1C;
    m_Unknown0x1D = VALUE_0x1D;
    nn::cfg::CTR::Initialize();
    nn::cfg::CTR::SimpleAddressId id;
    nn::cfg::CTR::GetSimpleAddressId(&id);
    m_CountryCode = id.id >> 24;
    m_RegionCode = id.id >> 16;
    nn::cfg::CTR::Finalize();
    m_Terminator = TERMINATOR;
}

// 0x004284B8 | fefates:callgraph [tier C]
unsigned int nn::pia::common::SessionBeginMonitoringContent::GetSerializedSize()
{
    return 0x486;
}

// 0x004284C4 | fefates:callseq-callee [tier C]
void nn::pia::common::SessionBeginMonitoringContent::Cleanup()
{
    m_MinRtt = INVALID_U16;
    m_MinRttPrincipalIdHash = INVALID_U32;
    m_MaxRtt = INVALID_U16;
    m_MaxRttPrincipalIdHash = INVALID_U32;
    m_Unknown0xA4 = INVALID_U8;
    m_Unknown0xA5 = INVALID_U8;
    m_JoinStationNum = INVALID_U8;
    m_JoinResult = INVALID_U32;
    m_JoinElapsedMSec = INVALID_U32;
    m_RelayedStationNum = INVALID_U8;
    for (int i = 0; i < 23; i++) {
        m_RelayedStationPrincipalIdHashes[i] = INVALID_U32;
    }
    m_RelayStationNum = INVALID_U8;
    for (int i = 0; i < 12; i++) {
        m_RelayStationPrincipalIdHashes[i] = INVALID_U32;
    }
    m_Unknown0x144 = INVALID_U16;
    m_Unknown0x180 = INVALID_U32;
    m_Unknown0x184 = INVALID_U32;
    m_Unknown0x1A0 = INVALID_U16;
    m_Unknown0x1A4 = INVALID_U32;
    m_Unknown0x1A8 = INVALID_U8;
    m_Unknown0x1A9 = INVALID_U8;
    m_Unknown0x1AA = INVALID_U8;
    m_Unknown0x1AB = INVALID_U8;
    m_Unknown0x1E4 = INVALID_U8;
    m_Unknown0x1E6 = INVALID_U8;
    m_Unknown0x1E8 = INVALID_U32;
    m_Unknown0x1EC = INVALID_U8;
    m_Unknown0x1ED = INVALID_U8;
    m_Unknown0x1EE = INVALID_U8;
    m_Unknown0x1EF = INVALID_U8;
    m_Unknown0x228 = INVALID_U8;
    m_Unknown0x22A = INVALID_U8;
    for (int i = 0; i < 6; i++) {
        m_Unknown0x188[i] = INVALID_U32;
        m_Unknown0x1AC[i] = INVALID_U8;
        m_Unknown0x1B4[i] = INVALID_U8;
        m_Unknown0x1CC[i] = INVALID_U8;
        m_Unknown0x1F0[i] = INVALID_U8;
        m_Unknown0x1F8[i] = INVALID_U8;
        m_Unknown0x210[i] = INVALID_U8;
    }
    m_Unknown0x22C = INVALID_U8;
    m_Unknown0x22D = INVALID_U8;
    m_Unknown0x230 = INVALID_U32;
    m_Unknown0x234 = INVALID_U32;
    m_Unknown0x238 = INVALID_U32;
    m_Unknown0x23C = INVALID_U8;
    m_Unknown0x23D = INVALID_U8;
    m_Unknown0x240 = INVALID_U32;
    m_Unknown0x244 = INVALID_U32;
    m_Unknown0x248 = INVALID_U32;
    m_Unknown0x24C = INVALID_U8;
    m_Unknown0x24D = INVALID_U8;
    m_HostPrincipalId = INVALID_U32;
    m_Unknown0x258 = INVALID_U32;
    for (int i = 0; i < 23; i++) {
        m_Unknown0x274[i] = INVALID_U32;
        m_Unknown0x2D0[i] = INVALID_U32;
        m_Unknown0x32C[i] = INVALID_U32;
        m_Unknown0x388[i] = INVALID_U32;
        m_Unknown0x3E4[i] = INVALID_U8;
        m_Unknown0x440[i] = INVALID_U8;
    }
    m_Unknown0x49E = INVALID_U16;
    m_Unknown0x4A0 = INVALID_U16;
    m_Unknown0x4A2 = INVALID_U16;
    m_Unknown0x49C = INVALID_U8;
    m_Unknown0x49D = INVALID_U8;
    m_BandwidthCheckPacketSize = INVALID_U16;
    m_BandwidthCheckPacketLoss = INVALID_U16;
    m_BandwidthCheckBandwidth = INVALID_U32;
    m_BandwidthCheckResult = INVALID_U32;
}

} // namespace common
} // namespace pia
} // namespace nn
