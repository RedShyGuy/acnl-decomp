#pragma once

#include "decomp.h"
#include "netgame/netgame_Api.h"
#include "Npc/dNpcNetPacketMgr.h"

namespace sead {
class Heap;
} // namespace sead

// a bit per player in a byte (bits of other players are ignored; names are ours)
struct NpcPlayerBits
{
    // (inline; its copy lies in another file)
    NpcPlayerBits() : bits(0) {} // 0x00206F78

    void On(u32 player)
    {
        if (player < netgame::PLAYER_NO_MAX) {
            (&bits)[player >> 3] |= 1 << (player & 7);
        }
    }
    void Off(u32 player)
    {
        if (player < netgame::PLAYER_NO_MAX) {
            (&bits)[player >> 3] &= ~(1 << (player & 7));
        }
    }
    bool Test(u32 player) const
    {
        if (player >= netgame::PLAYER_NO_MAX) {
            return false;
        }
        return ((&bits)[player >> 3] >> (player & 7)) & 1;
    }
    // every player in the game has its bit
    bool HasAllPlayers() const
    {
        for (u32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
            if (!Test(static_cast<u8>(i)) && netgame::ExistsPlayer(static_cast<netgame::PlayerNo>(static_cast<u8>(i)))) {
                return false;
            }
        }
        return true;
    }

    u8 bits; // 0x0
};

// The agreements of the players to the changes of the records of NpcNetPacketMgr: a NpcPlayerBits per NPC (class name
// after the RTTI of its disposer, all other names are ours).
class NpcPermitBitMgr
{
public:
    class SingletonDisposer_;

    static const u32 ENTRY_NUM = 64;

    // (inline)
    NpcPermitBitMgr() {}

    static NpcPermitBitMgr* createInstance(sead::Heap* heap); // 0x0029D61C
    // no player has agreed to anything
    void Clear(); // 0x0029D70C

    // (the index is checked: 0 for a wrong one)
    NpcPlayerBits* GetBits(u32 index) { return &m_Bits[static_cast<u8>(index) < ENTRY_NUM ? static_cast<u8>(index) : 0]; }

    // player agrees (bits of the NPC of packet); when all agree: the owner sets state 0 / the host takes the NPC / the
    // record is reset / the host sends a session time (in another file; names are ours)
    static void AgreeOwner(NpcPlayerBits* bits, const NpcNetPacketMgr::Packet* packet, u32 player); // 0x00206A58
    static void AgreeHost(NpcPlayerBits* bits, const NpcNetPacketMgr::Packet* packet, u32 player); // 0x00206B50
    static void AgreeReset(NpcPlayerBits* bits, const NpcNetPacketMgr::Packet* packet, u32 player); // 0x00206CE4
    static void SendTime(NpcPlayerBits* bits, const NpcNetPacketMgr::Packet* packet); // 0x00206E74

    static NpcPermitBitMgr* s_pInstance;
    static SingletonDisposer_* s_pSingletonDisposer;

    u32 m_SingletonDisposerBuffer[4]; // 0x00
    NpcPlayerBits m_Bits[ENTRY_NUM];  // 0x10
};
ASSERT_SIZE(NpcPermitBitMgr, 0x50);
