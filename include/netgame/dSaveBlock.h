#pragma once

#include "decomp.h"
#include "netgame/netgame_Api.h"
#include "Sv/dSvNpc.h"

namespace netgame {
// A villager of a player that the host sends along (game code that is not decompiled yet; name is ours)
class SaveBlock
{
public:
    SaveBlock(); // 0x001AE79C
    ~SaveBlock(); // 0x001AE7C0
    void Reset(); // 0x001AE310
    // fills the block for the player
    void Build(PlayerNo player); // 0x001ADCE8
    // takes over a block received from the player
    void Apply(PlayerNo player); // 0x001ADFEC
    // (name is ours) the block takes the first kept villager of the town (GetKeptVillager row 0, place 0; that place is
    // cleared), the own principal id and the flags; g_Unknown9545F0 gets FLAG_HAS_ROOM
    void BuildFromKeptVillager(); // 0x001ADC10

    // the bits of m_Flags (names are ours)
    enum Flag : u8 {
        FLAG_KEPT_2_EMPTY = 1 << 0, // the kept villager of row 1, place 0 (SvNpcData::unk_0x1976C[2]) is not set
        FLAG_HAS_ROOM = 1 << 1,     // another villager can come to the town (HasRoomForVillager)
    };

    SvNpc m_Npc;          // 0x0 (cleared with ClearVillager)
    u32 m_PrincipalId;    // 0x2518 (the own principal id, friends::GetMyPrincipalId)
    u8 m_Flags;           // 0x251C (Flag; Apply tests bit 0)
    u8 unk_0x251D[3];
};
ASSERT_SIZE(SaveBlock, 0x2520);

// the villagers of a town as a bit set of the villager ids (bit id & 7 of byte id >> 3; ids from NPC_ID_VILLAGER_NUM on
// are ignored; names are ours)
class NpcInfo
{
public:
    NpcInfo(); // 0x0029BE2C
    ~NpcInfo(); // 0x0029BE44
    // the bit of the villager id is set
    void Set(u32 id); // 0x0029BDFC
    // all bits are cleared
    void Clear(); // 0x0029BE24

    u8 data[50];
};
ASSERT_SIZE(NpcInfo, 50);
} // namespace netgame
