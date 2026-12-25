#pragma once

#include "decomp.h"
#include "Sound/dSoundSongQueue.h"
#include "Other/dSmallBitArray.h"

namespace sead { class Heap; }

// Values of the town that every machine of a session keeps in the same state (names are ours, RTTI only names the class
// and its disposer). Many are copies of values of the host: on a guest the readers take them from here, on the host from
// its own data (e.g. the two villager bytes 0x84/0x8E = bytes 78/79 of the host's villager entries, read by
// Func51DA2C/Func51D9D8). Reset (end of a session) takes the current values of the own town again. The meaning of most
// fields is not known yet; they are named when their users are written.
class NpcNetShareInfo
{
public:
    class SingletonDisposer_;

    enum
    {
        VILLAGER_NUM = 10,
        PLAYER_NUM = 4,
        UNKNOWN_6C_NUM = 11,
    };

    // the part that the entry data of the network game carries (everything in front of the disposer)
    static const u32 SHARED_SIZE = 0xB4;

    NpcNetShareInfo(); // 0x002FA2FC
    void Reset();      // 0x002FA1FC

    static NpcNetShareInfo* createInstance(sead::Heap* heap); // 0x0029D538

    // (the part 0x00..0x3B; Func2C2644 clears it)
    u8 unk_0x00;                             // 0x00 (bitfields, see Func2C2644)
    u8 unk_0x01;                             // 0x01 (bitfields, see Func2C2644)
    u8 unk_0x02;                             // 0x02
    u8 unk_0x03;                             // 0x03
    u8 unk_0x04;                             // 0x04
    u8 unk_0x05;                             // 0x05 (bitfields, see Func2C2644)
    u8 unk_0x06;                             // 0x06
    u8 unk_0x07;                             // 0x07
    u8 unk_0x08;                             // 0x08
    u8 unk_0x09;                             // 0x09
    u8 unk_0x0A[0x2A];                       // 0x0A (a u16 text at 0x0A)
    bool unk_0x34[PLAYER_NUM];               // 0x34 per player (IsOwnPlayerUnk34Set)
    u8 unk_0x38;                             // 0x38
    u8 unk_0x39;                             // 0x39
    u8 unk_0x3A;                             // 0x3A
    u8 unk_0x3B;                             // 0x3B
    SoundSongQueueData songQueue;            // 0x3C the songs of K.K. (sent as a whole)
    u8 unk_0x64;                             // 0x64
    u8 unk_0x65;                             // 0x65
    u32 unk_0x68;                            // 0x68
    u16 unk_0x6C[UNKNOWN_6C_NUM];            // 0x6C copies of the host's u16 values 0xA84348 (Func51D990)
    u8 unk_0x82;                             // 0x82 Func51DFB8(1, 1) of the host
    u8 unk_0x83;                             // 0x83 Func51DFB8(0, 1) of the host
    s8 villagerUnk78[VILLAGER_NUM];          // 0x84 byte 78 of the host's villager entries
    s8 villagerUnk79[VILLAGER_NUM];          // 0x8E byte 79 of the host's villager entries
    SmallBitArray<10> villagersInTown;       // 0x98 one bit per villager: in the town (BsNpcMgr, online)
    s8 aprilFoolsVillager;                   // 0x9A the villager that stays at home on April Fools' Day (-1: none chosen)
    s8 unk_0x9B;                             // 0x9B (sub-packet of PACKET_UNKNOWN_65, Func3054F8)
    u8 unk_0x9C;                             // 0x9C 1: (BsNpcMgr, the secretary)
    u8 unk_0x9D;                             // 0x9D
    u8 unk_0x9E;                             // 0x9E a unit (x | z << 4; BsNpcMgr)
    u8 unk_0x9F;                             // 0x9F flags (bit 1: 0x9E is set)
    u16 weedPullerPids[PLAYER_NUM];          // 0xA0 the pid of the last player that pulled a weed, per player
    u16 unk_0xA8;                            // 0xA8
    u8 unk_0xAA;                             // 0xAA (Func305454/Func305488)
    u8 unk_0xAB;                             // 0xAB
    u8 unk_0xAC;                             // 0xAC
    u16 unk_0xAE;                            // 0xAE
    u16 unk_0xB0;                            // 0xB0
    u8 unk_0xB2;                             // 0xB2
    u32 m_SingletonDisposerBuf[4];           // 0xB4 (SingletonDisposer_, built by createInstance)

    // the instance (called by BsTelop and BsBalloonChat; the copy of the original lies behind AcNpcSpResetsan)
    static NpcNetShareInfo* GetInstance(); // 0x00282284 (name is ours)
    // (name is ours; meaning unknown, BsTelop and BsBalloonChat wait while it is true) the bits 2..5 of unk_0x00 are at
    // least 3 and, in a network game, unk_0x34 of the own player is set
    bool IsOwnPlayerUnk34Set() const; // 0x0071F6A0

    static NpcNetShareInfo* s_pInstance;               // 0x0095488C
    static SingletonDisposer_* s_pSingletonDisposer;   // 0x00954890
};
ASSERT_OFFSET(NpcNetShareInfo, songQueue, 0x3C);
ASSERT_OFFSET(NpcNetShareInfo, unk_0x68, 0x68);
ASSERT_OFFSET(NpcNetShareInfo, villagersInTown, 0x98);
ASSERT_OFFSET(NpcNetShareInfo, weedPullerPids, 0xA0);
ASSERT_OFFSET(NpcNetShareInfo, unk_0xAE, 0xAE);
ASSERT_OFFSET(NpcNetShareInfo, m_SingletonDisposerBuf, 0xB4);
ASSERT_SIZE(NpcNetShareInfo, 0xC4);

// (game code, not decompiled yet) clears the part 0x00..0x3B and the text at 0x0A
void Func2C2644(NpcNetShareInfo* info); // 0x002C2644
