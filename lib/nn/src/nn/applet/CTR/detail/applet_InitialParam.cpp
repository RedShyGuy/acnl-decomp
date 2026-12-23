// The parameter the applet was started with (file name is ours)
#include "nn/applet/CTR/detail/detail_Api.h"

namespace nn {
namespace applet {
namespace CTR {
namespace detail {
// the parameter of the first wakeup of an application (Enable)
// 0x00975B14
bool s_IsInitialParamValid;
// 0x00975B15
nn::applet::CTR::WakeupState s_InitialWakeupState;
// 0x00975B18
u32 s_InitialParamSenderId;
// 0x00975B1C
s32 s_InitialParamSize;
// 0x00AE0A5C
u8 s_InitialParamBuffer[0x1000];

// 0x001202C0 | nintendogs:callgraph [tier A]
void SetInitialParamSize(int size)
{
    s_InitialParamSize = size;
}

// 0x001202D0 | nintendogs:callgraph [tier A]
void SetInitialParamValid()
{
    s_IsInitialParamValid = true;
}

// 0x001202E4 | nintendogs:callgraph [tier A]
u8* GetInitialParamBuffer()
{
    return s_InitialParamBuffer;
}

// 0x001202F0 | nintendogs:callgraph [tier A]
void SetInitialWakeupState(nn::applet::CTR::WakeupState state)
{
    s_InitialWakeupState = state;
}

// 0x001204B8 | nintendogs:callgraph [tier A]
void SetInitialParamSenderId(unsigned senderAppId)
{
    s_InitialParamSenderId = senderAppId;
}
} // namespace detail
} // namespace CTR
} // namespace applet
} // namespace nn
