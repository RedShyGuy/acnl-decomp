#include "nn/pia/transport/transport_ConnectionAnalysisData.h"
#include "nn/pia/transport/transport_AnalysisPrinter.h"

namespace nn {
namespace pia {
namespace transport {
// 0x0045BDAC | fefates:bytes [tier B]
void nn::pia::transport::ConnectionAnalysisData::Clear()
{
    for (u32 i = 0; i < STATION_NUM; i++) {
        m_StationData[i].m_Rtt = 0;
        m_StationData[i].m_LastReceivedNum = 0;
        m_StationData[i].m_ReceivedNum = 0;
        m_StationData[i].m_LastLostNum = 0;
        m_StationData[i].m_LostNum = 0;
        m_StationData[i].m_IsValid = false;
    }
    m_ElapsedMSec = 0;
}

} // namespace transport
} // namespace pia
} // namespace nn
