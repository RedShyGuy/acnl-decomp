#include "nn/nex/nex__DDL_GameSession.h"
#include "nn/nex/nex_GameSession.h"

namespace nn {
namespace nex {
// 0x0072B814 slot 0x08 | fefates:bytes
nn::nex::Gathering* nn::nex::_DDL_GameSession::Clone() const
{
    // (a new one, nothing is copied)
    return new GameSession();
}

// 0x00383F88 slot 0x1C | fefates:bytes
void nn::nex::_DDL_GameSession::StreamOut(nn::nex::Message* pMessage)
{
    Extract(pMessage, this);
}

} // namespace nex
} // namespace nn
