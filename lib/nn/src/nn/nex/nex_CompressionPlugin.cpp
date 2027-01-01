#include "nn/nex/nex_CompressionPlugin.h"

namespace nn {
namespace nex {
// 0x0096CA00 (name is ours)
CompressionPlugin* CompressionPlugin::s_pInstance = NULL;
// 0x0096CA04 (name is ours)
u32 CompressionPlugin::s_Unknown0x96CA04 = 0;
// 0x0096CA08 (name is ours)
u32 CompressionPlugin::s_Unknown0x96CA08 = 0;

// (the original has more statics that only functions use that the linker removed; name is ours)
void nn::nex::CompressionPlugin::ResetUnknownStatics()
{
    s_pInstance = NULL;
    s_Unknown0x96CA04 = 0;
    s_Unknown0x96CA08 = 0;
}

// 0x00386254 slot 0x1C (name is ours)
u32 nn::nex::CompressionPlugin::GetType()
{
    return TYPE_COMPRESSION;
}

} // namespace nex
} // namespace nn
