#include "nn/nex/nex_ComponentState.h"

#include <wchar.h>

namespace nn {
namespace nex {
// 0x00370F64 slot 0x10
void nn::nex::ComponentState::vf_0x10()
{
    // nothing to do
}

// 0x00370FC0 slot 0x00
// 0x00370F68 (deleting dtor)
nn::nex::ComponentState::~ComponentState()
{
    // nothing to do: the bases are destroyed by the compiler
}

} // namespace nex
} // namespace nn
