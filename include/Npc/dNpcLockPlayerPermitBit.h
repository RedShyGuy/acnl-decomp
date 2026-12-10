#pragma once

#include "decomp.h"
#include "Npc/dNpcPermitBitMgr.h"

namespace sead {
class Heap;
} // namespace sead

// The lock of the players for a NPC in a network game (a talk with several players): a player asks the others with the
// sub-packet 0 of PACKET_UNKNOWN_65 (LockPacket); everyone answers, and when all accept the NPC gets the packet. Class
// name after the RTTI of its disposer, all other names are ours.
class NpcLockPlayerPermitBit
{
public:
    class SingletonDisposer_;

    // m_State
    enum State : s32
    {
        STATE_NONE = 0,
        STATE_ASKING = 1,   // the own player asks the others
        STATE_ASKED = 2,    // another player asked the own player
        STATE_ANSWERED = 3, // all players answered
    };

    // the kinds of the lock packets
    enum Kind : u8
    {
        KIND_ASK = 0,
        KIND_ACCEPT = 1,
        KIND_DENY = 2,
        KIND_RELEASE = 3,
        KIND_CANCEL = 4,
    };

    // the test of the players before an answer (LockPacket::check; the classes derived from TryLockPlayerBase)
    enum Check : u8
    {
        CHECK_NONE = 0,
        CHECK_SYNC_SPEAK = 1,         // TryLockPlayerSyncSpeak
        CHECK_SYNC_SPEAK_ON_BOAT = 2, // TryLockPlayerSyncSpeakOnBoat (ModuleKappei)
    };

    // the data of the sub-packet 0 of PACKET_UNKNOWN_65 (3 bytes)
    struct LockPacket
    {
        u8 GetIndex() const { return indexLow + (indexHigh << 4); }
        void SetIndex(u8 index)
        {
            indexLow = index;
            indexHigh = (index & 0xF0) >> 4;
        }

        u8 kind : 4;      // 0x0 Kind
        u8 check : 4;     //     Check
        u8 value : 4;     // 0x1 (handed to the NPC; meaning unknown)
        u8 indexLow : 4;  //     the index of the record of the NPC (NpcNetPacketMgr)
        u8 indexHigh : 4; // 0x2
        u8 player : 3;    //     netgame::PlayerNo (who asks)
        u8 _2_7 : 1;
    };

    // (inline)
    NpcLockPlayerPermitBit() { Reset(); }

    static NpcLockPlayerPermitBit* createInstance(sead::Heap* heap); // 0x00331DA0
    // no lock (an inline function; its copy lies behind the disposer)
    DECOMP_EMIT_COPY void Reset() // 0x00331FD4
    {
        m_Answered.bits = 0;
        m_Accepted.bits = 0;
        m_Player = netgame::PLAYER_NO_INVALID;
        m_Index = NpcNetPacketMgr::INDEX_NONE;
        m_State = STATE_NONE;
    }
    // the answer of player to packet; when all players answered, the NPC gets the packet (all accepted) or the lock is
    // cancelled
    void Answer(const LockPacket* packet, u32 player, bool isAccepted); // 0x00331E20

    // the own player releases / cancels the lock of the NPC index (KIND_RELEASE / KIND_CANCEL to all)
    static void Release(u8 index); // 0x002F9BE4
    static void Cancel(u8 index); // 0x002F9CA0
    // the lock packet of player (sent from the stage stage; unknown: not used)
    static void OnPacket(const LockPacket* packet, u32 player, u32 unknown, u32 stage); // 0x002F9D18
    // the own player asks the others for the NPC index with the test T (value: LockPacket::value)
    template <typename T>
    static void Ask(u8 index, u8 value);

    static NpcLockPlayerPermitBit* s_pInstance;
    static SingletonDisposer_* s_pSingletonDisposer;

    u32 m_SingletonDisposerBuffer[4]; // 0x00
    NpcPlayerBits m_Answered;         // 0x10
    NpcPlayerBits m_Accepted;         // 0x11
    u8 m_Player;                      // 0x12 netgame::PlayerNo (who asked)
    u8 m_Index;                       // 0x13 the NPC (index of its record)
    s32 m_State;                      // 0x14 State
};
ASSERT_SIZE(NpcLockPlayerPermitBit, 0x18);

// (game code, not decompiled yet; names after the addresses) a flag of the own player (bit 3 of 0x00AAEAD4): it is
// set (false: not possible), it is set, it is cleared
bool Func5C83F0(); // 0x005C83F0
bool Func5C7704(); // 0x005C7704
void Func5C7A4C(); // 0x005C7A4C
// (netgame, not decompiled yet) the sub-packet 0 / 35 of PACKET_UNKNOWN_65 to target
void Func7D1E5C(netgame::PlayerNo target, const NpcLockPlayerPermitBit::LockPacket* packet); // 0x007D1E5C
void Func7D2264(netgame::PlayerNo target, const u8* value); // 0x007D2264
// (netgame, not decompiled yet) a value of player (NetGameMgr +0xB0; a delay?)
u32 Func6259C0(netgame::PlayerNo player); // 0x006259C0
