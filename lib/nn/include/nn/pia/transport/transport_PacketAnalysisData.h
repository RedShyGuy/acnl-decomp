#pragma once

#include "decomp.h"
#include "nn/pia/transport/transport_AnalysisPrinter.h"
#include "nn/pia/transport/transport_ProtocolId.h"

namespace nn {
namespace pia {
namespace transport {
// Packet counters per protocol and in total (PacketAnalyzer counts into it, Print writes it with
// the AnalysisPrinter). The layout is from ClearExceptName and PacketAnalyzer::
// UpdatePacketAnalysisData; the member names, ProtocolData and AddProtocol are ours.
class PacketAnalysisData
{
public:
    static const u32 PROTOCOL_NUM_MAX = 32;
    static const u32 NAME_LENGTH = 32;

    // the counters of one protocol: the packets and bytes since the last ClearCounters and in
    // total
    struct ProtocolData
    {
        ProtocolData(); // 0x00457C08 (name is ours)

        ProtocolId m_ProtocolId; // 0x00
        u32 m_PacketNum;         // 0x04
        u32 m_Size;              // 0x08
        u32 m_TotalPacketNum;    // 0x0C
        u64 m_TotalSize;         // 0x10
    };

    void ClearCounters(); // 0x00457B54 | fefates:bytes [tier B]
    void ClearExceptName(); // 0x00457B94 | fefates:bytes [tier B]
    // printAll: also the protocols of pia itself
    // 0x00735C0C | fefates:bytes [tier B]
    void Print(bool printAll) const
    {
        AnalysisPrinter::Write("[Analysis] ------ BEGIN(%s, %d.%03d sec. passed) ------", m_Name, m_ElapsedMSec / 1000, m_ElapsedMSec % 1000);
        AnalysisPrinter::Write("[Analysis] ProtocolId, TotalNum, TotalSize, AverageSize, Protocol(port)");
        AnalysisPrinter::Write("[Analysis] 0xffffffff, %8d,  %8d,    %8d, Packet", m_PacketNum, m_Size, m_PacketNum != 0 ? m_Size / m_PacketNum : 0);
        for (u32 i = 0; i < m_ProtocolNum; i++) {
            const ProtocolData& data = m_ProtocolData[i];
            if (!printAll) {
                // the protocols of pia itself
                switch (data.m_ProtocolId.GetType()) {
                case PROTOCOL_TYPE_RELAY:
                case PROTOCOL_TYPE_KEEP_ALIVE:
                case PROTOCOL_TYPE_STATION:
                case PROTOCOL_TYPE_MESH:
                case PROTOCOL_TYPE_SYNC_CLOCK:
                case PROTOCOL_TYPE_NAT:
                case PROTOCOL_TYPE_GATEWAY:
                case PROTOCOL_TYPE_RTT:
                case PROTOCOL_TYPE_SESSION:
                case PROTOCOL_TYPE_FEEDBACK:
                case PROTOCOL_TYPE_RELAY_SERVICE:
                    continue;
                }
            }
            const char* name;
            switch (data.m_ProtocolId.GetType()) {
            case PROTOCOL_TYPE_SYNC:
                name = "Sync";
                break;
            case PROTOCOL_TYPE_SYNC_CLOCK:
                name = "SyncClock";
                break;
            case PROTOCOL_TYPE_RELAY:
                name = "Relay";
                break;
            case PROTOCOL_TYPE_KEEP_ALIVE:
                name = "KeepAlive";
                break;
            case PROTOCOL_TYPE_STATION:
                name = "Station";
                break;
            case PROTOCOL_TYPE_MESH:
                name = "Mesh";
                break;
            case PROTOCOL_TYPE_NAT:
                name = "Nat";
                break;
            case PROTOCOL_TYPE_GATEWAY:
                name = "Gateway";
                break;
            case PROTOCOL_TYPE_RTT:
                name = "Rtt";
                break;
            case PROTOCOL_TYPE_SYNC_OLD:
                name = "SyncOld";
                break;
            case PROTOCOL_TYPE_RELIABLE:
                name = "Reliable";
                break;
            case PROTOCOL_TYPE_UNRELIABLE:
                name = "Unreliable";
                break;
            case PROTOCOL_TYPE_ROUNDROBIN_UNRELIABLE:
                name = "RoundrobinUnreliable";
                break;
            case PROTOCOL_TYPE_CLONE:
                name = "Clone";
                break;
            case PROTOCOL_TYPE_VOICE:
                name = "Voice";
                break;
            case PROTOCOL_TYPE_RELIABLE_BROADCAST:
                name = "ReliableBroadcast";
                break;
            case PROTOCOL_TYPE_SESSION:
                name = "Session";
                break;
            case PROTOCOL_TYPE_FEEDBACK:
                name = "Feedback";
                break;
            case PROTOCOL_TYPE_RELAY_SERVICE:
                name = "RelayService";
                break;
            default:
                name = "(UNKNOWN PROTOCOL NAME)";
                break;
            }
            AnalysisPrinter::Write("[Analysis] 0x%08x, %8d,  %8d,    %8d, %s(%d)", data.m_ProtocolId.m_Id, data.m_PacketNum, data.m_Size,
                                   data.m_PacketNum != 0 ? data.m_Size / data.m_PacketNum : 0xFFFFFFFF, name, data.m_ProtocolId.GetPort());
        }
        AnalysisPrinter::Write("[Analysis] ---------------------------- END ----------------------------");
    }
    // the index of the protocol, -1 if it has no counters
    s32 GetIndex(nn::pia::transport::ProtocolId protocolId) const; // 0x00736014 | fefates:bytes [tier B]
    // counters for a new protocol, -1 if there is no room
    s32 AddProtocol(nn::pia::transport::ProtocolId protocolId); // 0x00457B28 (name is ours)

    ProtocolData m_ProtocolData[PROTOCOL_NUM_MAX]; // 0x000
    u32 m_ProtocolNum;                             // 0x300
    // the time since the start of the analysis (set by PacketAnalyzer::GetPacketAnalysisData)
    s32 m_ElapsedMSec;                             // 0x304
    char m_Name[NAME_LENGTH];                      // 0x308
    u32 m_PacketNum;                               // 0x328
    u32 m_Size;                                    // 0x32C
    u32 m_TotalPacketNum;                          // 0x330
    u64 m_TotalSize;                               // 0x338
};
ASSERT_OFFSET(PacketAnalysisData, m_ProtocolNum, 0x300);
ASSERT_OFFSET(PacketAnalysisData, m_PacketNum, 0x328);
ASSERT_SIZE(PacketAnalysisData, 0x340);
} // namespace transport
} // namespace pia
} // namespace nn
