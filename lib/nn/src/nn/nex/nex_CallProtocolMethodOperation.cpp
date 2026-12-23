#include "nn/nex/nex_CallProtocolMethodOperation.h"
#include "nn/nex/nex_ResultCodes.h"

namespace nn {
namespace nex {
// 0x003BC298 | mk7dlp:bytes [tier A]
void nn::nex::CallProtocolMethodOperation::InitializeForNewCallAttempt()
{
    m_AttemptCount++;
    m_Unknown0x14 = false;
    m_Result = qResult(RESULT_SUCCESS);
}

// 0x003BC2E4 slot 0x14
void nn::nex::CallProtocolMethodOperation::vf_0x14()
{
    // nothing to do
}

} // namespace nex
} // namespace nn
