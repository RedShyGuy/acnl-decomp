#include "nn/nex/nex_PacketBundling.h"
#include "nn/nex/nex_StreamBundling.h"

namespace nn {
namespace nex {
// 0x0096C92B (name is ours)
bool PacketBundling::s_Unknown0x96C92B = false;
// 0x0096C92C (name is ours)
bool PacketBundling::s_Unknown0x96C92C = true;
// 0x0096C92D (name is ours)
bool PacketBundling::s_Unknown0x96C92D = true;
// 0x0096C92E (name is ours)
bool PacketBundling::s_Unknown0x96C92E = true;
// 0x0096C93A (name is ours)
u16 PacketBundling::s_MaxHistoryCount = 32;
// 0x0096C93C (name is ours)
u16 PacketBundling::s_MaxBundledHistoryPacketCount = 0x7FFF;
// 0x0096C93E (name is ours)
u16 PacketBundling::s_MaxHistoryPacketBundleCount = 2;
// 0x0096C9B4 (name is ours)
s32 PacketBundling::s_HistoryDelay = 182;
// 0x0096C9B8 (name is ours)
s32 PacketBundling::s_RetransmissionDelay = 150;
// 0x0096C9BC (name is ours)
u32 PacketBundling::s_MaxBundleSize = 0x554;
// 0x00ADDBF8 (name is ours)
BundleStatistics g_BundleStatistics;

// 0x003745A4 slot 0x00
// 0x00374568 (deleting dtor)
nn::nex::StreamBundling::~StreamBundling()
{
    // nothing to do: the members and bases are destroyed / constructed by the compiler
}

} // namespace nex
} // namespace nn
