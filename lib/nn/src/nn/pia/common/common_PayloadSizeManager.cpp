#include "nn/pia/common/common_PayloadSizeManager.h"
#include "nn/pia/common/common_Api.h"
#include "nn/pia/common/common_Result.h"

namespace nn {
namespace pia {
namespace common {
// 0x0097E3D0
PayloadSizeManager* PayloadSizeManager::s_pInstance;

// 0x00427FD4 | fefates:callgraph [tier C]
nn::Result nn::pia::common::PayloadSizeManager::CreateInstance()
{
    if (!IsInitialized()) {
        return RESULT_NOT_INITIALIZED;
    }
    if (!IsInSetupMode()) {
        return RESULT_INVALID_STATE;
    }
    if (s_pInstance != NULL) {
        return RESULT_ALREADY_EXISTS;
    }
    s_pInstance = new PayloadSizeManager();
    return nn::SuccessResult();
}

// 0x00428058 | fefates:callgraph [tier C]
void nn::pia::common::PayloadSizeManager::DestroyInstance()
{
    if (s_pInstance != NULL) {
        delete s_pInstance;
        s_pInstance = NULL;
    }
}

// 0x00428080 | fefates:callgraph [tier C]
nn::Result nn::pia::common::PayloadSizeManager::SetSignatureSize(unsigned int signatureSize)
{
    return SetSize(m_MtuSize, signatureSize);
}

// 0x0042808C | fefates:callgraph [tier C]
nn::Result nn::pia::common::PayloadSizeManager::SetMtuSize(unsigned int mtuSize)
{
    return SetSize(mtuSize, m_SignatureSize);
}

} // namespace common
} // namespace pia
} // namespace nn
