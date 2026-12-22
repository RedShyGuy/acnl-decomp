#include "nn/nex/nex_MessageDeliveryServer.h"

namespace nn {
namespace nex {
// 0x0039A5D0 slot 0x5C
void nn::nex::MessageDeliveryServer::DeliverMessage(nn::nex::AnyObjectHolder<nn::nex::Data, nn::nex::String>& oUserMessage)
{
    ScopedCS lock(Scheduler::GetInstance()->m_Lock);
    if (m_pHandler != NULL) {
        m_pHandler->DeliverMessage(oUserMessage);
    }
}

} // namespace nex
} // namespace nn
