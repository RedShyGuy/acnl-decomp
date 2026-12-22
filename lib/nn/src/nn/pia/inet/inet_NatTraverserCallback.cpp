// inet_NatTraverserCallback.cpp (file name is ours): the callback of the port detection was a file
// of its own (in the file of OnPortDetected ARMCC would inline it)

#include "nn/pia/inet/inet_NatTraverser.h"

namespace nn {
namespace pia {
namespace inet {
// 0x003E62BC (name is ours)
void nn::pia::inet::NatTraverser::OnPortDetectedCallback(nn::Result, void* pArg)
{
    static_cast<NatTraverser*>(pArg)->OnPortDetected(true);
}
} // namespace inet
} // namespace pia
} // namespace nn
