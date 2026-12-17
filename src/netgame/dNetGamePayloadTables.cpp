// the tables of the payloads (in their own file: GCC would fold them into the functions)
#include "netgame/dNetGamePayload.h"

namespace netgame {
namespace payload {
// the functions that fill and apply the payloads: all of them are empty in the original (a build returns -1 =
// nothing to send); names are ours
// 0x00183E24 (name is ours)
s32 BuildA(void*, u32, u32, u32, u32)
{
    return -1;
}

// 0x00184DC8 (name is ours)
void ApplyA(u32, u32, const void*, u32, u32)
{
    // empty (in the original too)
}

// 0x00183F74 (name is ours)
s32 BuildB(void*, u32, u32, u32)
{
    return -1;
}

// 0x00184FF8 (name is ours)
void ApplyB(u32, const void*, u32, u32)
{
    // empty (in the original too)
}

// 0x00184BBC (name is ours)
s32 BuildC(void*, u32, u32, u32)
{
    return -1;
}

// 0x00185FB8 (name is ours)
void ApplyC(u32, const void*, u32, u32)
{
    // empty (in the original too)
}

// 0x00183F7C (name is ours)
s32 BuildD(void*, u32, u32, u32)
{
    return -1;
}

// 0x00184FFC (name is ours)
void ApplyD(u32, const void*, u32, u32)
{
    // empty (in the original too)
}

// 0x00184BC4 (name is ours)
s32 BuildE(void*, u32, u32, u32)
{
    return -1;
}

// 0x00185FBC (name is ours)
void ApplyE(u32, const void*, u32, u32)
{
    // empty (in the original too)
}
} // namespace payload

using namespace payload;

// 0x0087C0E0
const netgame::PayloadA::Table netgame::PayloadA::s_Table = {1, BuildA, ApplyA};
// 0x0087C0EC
const netgame::PayloadB::Table netgame::PayloadB::s_Table = {1, BuildB, ApplyB};
// 0x0087C0F8
const netgame::PayloadC::Table netgame::PayloadC::s_Table = {1, BuildC, ApplyC};
// 0x0087CD0C
const netgame::PayloadD::Table netgame::PayloadD::s_Table = {1, BuildD, ApplyD};
// 0x0087CD18
const netgame::PayloadE::Table netgame::PayloadE::s_Table = {1, BuildE, ApplyE};
} // namespace netgame
