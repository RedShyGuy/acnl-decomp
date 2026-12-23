#include "nn/pia/common/common_MonitoringDataSender.h"

namespace nn {
namespace pia {
namespace common {
// 0x004283B0
void nn::pia::common::MonitoringDataSender::vf_0x08()
{
    m_Flag = false;
}

// 0x004283BC
nn::pia::common::MonitoringDataSender::MonitoringDataSender() : m_Flag(false)
{
}

// 0x004283D8
// 0x004283D4 (deleting dtor)
nn::pia::common::MonitoringDataSender::~MonitoringDataSender()
{
    // nothing to do: the members and bases are destroyed / constructed by the compiler
}

} // namespace common
} // namespace pia
} // namespace nn
