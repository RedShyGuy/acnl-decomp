#pragma once

#include "decomp.h"
#include "netgame/netgame_Api.h"
#include "stage/stage_Api.h"

namespace sead {
class Heap;
} // namespace sead

// The states of the special NPCs in a network game: a record of 16 bytes per NPC (index 0..62 = netgame state 9..71,
// AcNpc keeps a pointer to its record) and a byte per NPC. Changes of the records are agreed between the players with
// PACKET_NPC_NET; the agreements of the players are collected in NpcPermitBitMgr. Class name after the RTTI of its
// disposer, all other names are ours.
class NpcNetPacketMgr
{
public:
    class SingletonDisposer_;

    // Record::state (meanings unknown)
    enum State
    {
        STATE_0 = 0,
        STATE_1 = 1, // asked for (Func29D730, ReleaseRecord)
        STATE_2 = 2, // (Func29D4C8)
        STATE_3 = 3, // taken by the host (COMMAND_STATE_3)
    };

    static const u32 RECORD_NUM = 63;
    // the index of a NPC without a record
    static const u8 INDEX_NONE = RECORD_NUM;
    // the netgame state of record 0
    static const u32 STATE_ID_FIRST = netgame::STATE_NPC_RECORD_FIRST;

    // the record of a NPC (position in units of the world, the high byte of the angle, the stage)
    struct Record
    {
        // (inline; its copy lies in another file; the bytes of the bit fields are cleared as a whole)
        Record() // 0x00206A2C
        {
            xLow = 0;
            byte0x1 = 0;
            zHigh = 0;
            angle = 0;
            stage = 0;
            byte0x5 = 0;
            counter = 0;
            _7[0] = 0;
            _7[1] = 0;
        }

        // nobody owns the record (stage: none; inline in NpcNetPacketMgr, the other files call the copy Clear)
        inline void ClearInline()
        {
            owner = netgame::PLAYER_NO_INVALID;
            player = netgame::PLAYER_NO_INVALID;
            state = STATE_0;
            counter = 0;
            stage = ::stage::NAME_MAX;
        }
        void Clear(); // 0x002069EC
        // nobody owns the record (inline, the copy lies in another file)
        void Reset() // 0x00206A10
        {
            owner = netgame::PLAYER_NO_INVALID;
            player = netgame::PLAYER_NO_INVALID;
            state = STATE_0;
            counter = 0;
        }
        // (an inline function of the original; its copy lies in the shared code)
        void SetPlayer(u8 no) { player = no; } // 0x00307F04
        // the unit
        u32 GetX() const { return xLow + (xHigh << 8); }
        u32 GetZ() const { return zLow + (zHigh << 4); }
        // the unit with the angle 0
        void SetUnit(u32 x, u32 z)
        {
            xLow = x;
            xHigh = (x & 0xF00) >> 8;
            zLow = z;
            zHigh = z >> 4;
            angle = 0;
        }

        u8 xLow;          // 0x0 the low 8 bits of x
        union
        {
            struct
            {
                u8 xHigh : 4; // 0x1 the high 4 bits of x
                u8 zLow : 4;  //     the low 4 bits of z
            };
            u8 byte0x1;
        };
        u8 zHigh;         // 0x2 the high 8 bits of z
        u8 angle;         // 0x3 the high byte of the angle
        u8 stage;         // 0x4 stage::Name
        union
        {
            struct
            {
                u8 owner : 3;  // 0x5 netgame::PlayerNo (the player whose game controls the NPC; 4: none)
                u8 player : 3; //     netgame::PlayerNo (the player who talks to the NPC; 4: none)
                u8 state : 2;  //     State
            };
            u8 byte0x5;
        };
        u8 counter;       // 0x6 (counts the changes of the state)
        u8 _7[2];         // 0x7 (cleared by the constructor)
        u8 _9[0x10 - 0x9];
    };

    // a byte per NPC (bit 0: the reset of the record is asked for, COMMAND_ASK_RESET)
    struct Flags
    {
        // (inline; its copy lies in another file)
        Flags() : bits(0) {} // 0x00270AB8

        u8 bits; // 0x0
    };

    // the commands of PACKET_NPC_NET (names are ours)
    enum Command
    {
        COMMAND_ASK_OWNER = 0,   // to all: the owner agrees for itself and the sender, the others ask the owner
        COMMAND_AGREE_OWNER = 1, // to the owner: the sender agrees; when all agree, the record gets state 0 (Func29D730)
        COMMAND_ASK_HOST = 2,    // to all: the host agrees for itself and the sender, the others ask the host
        COMMAND_AGREE_HOST = 3,  // to the host: the sender agrees; when all agree, the host takes the NPC
        COMMAND_STATE_3 = 4,     // to all: the record of the host (state 3 with its counter)
        COMMAND_READ = 5,        // to all: the record is read from its netgame state
        COMMAND_6 = 6,           // (not handled)
        COMMAND_ASK_RESET = 7,   // to the host: the sender agrees to the reset of the record
        COMMAND_RESET_DONE = 8,  // to all: the record was reset
        COMMAND_ASK_TIME = 9,    // to the host: the sender agrees; when all agree, the host sends COMMAND_TIME
        COMMAND_TIME = 10,       // to all: a session time for the NPC (BsNpcMgr::SetValueOfKind)
        COMMAND_NUM = 11,
    };

    // the packet of PACKET_NPC_NET (7 bytes)
    struct Packet
    {
        u8 GetIndex() const { return indexLow + (indexHigh << 3); }
        void SetIndex(u8 index)
        {
            indexLow = index;
            indexHigh = (index & 0xF8) >> 3;
        }

        u8 command : 5;   // 0x0 Command
        u8 indexLow : 3;  //     the index of the record (low 3 bits)
        u8 indexHigh : 5; // 0x1 (high 5 bits)
        u8 player : 3;    //     netgame::PlayerNo
        u8 counter;       // 0x2 Record::counter (COMMAND_STATE_3)
        u8 time[4];       // 0x3 (COMMAND_TIME)
    };

    // (inline)
    NpcNetPacketMgr() {}

    static NpcNetPacketMgr* createInstance(sead::Heap* heap); // 0x0029D130

    // the records are read from their netgame states
    void ReceiveAll(); // 0x0029D0E0
    // the records 0..9 / 22..24 belong to nobody (the second is called from ModuleAutoCamp)
    void ClearRecords0To9(); // 0x0029D238
    void ClearRecords22To24(); // 0x0029D2A8
    // the records are read from their netgame states and belong to nobody
    void ReceiveAndResetAll(); // 0x0029D318
    // all records belong to nobody (stage: none)
    void ClearAll(); // 0x0029D3CC
    // all records belong to nobody; the host sends them
    void ResetAll(); // 0x0029D43C
    // the packet of player
    // (the handler of netgame::PACKET_NPC_NET: the arguments of a packet handler)
    static void OnPacket(u32 player, const Packet* packet, u32 size, u32 target, u32 stage); // 0x0029DA0C

    // (the index is checked: 0 for a wrong one)
    Record& GetRecord(u32 index) { return m_Records[static_cast<u8>(index) < RECORD_NUM ? static_cast<u8>(index) : 0]; }

    static NpcNetPacketMgr* s_pInstance;
    static SingletonDisposer_* s_pSingletonDisposer;

    u32 m_SingletonDisposerBuffer[4];  // 0x000
    Record m_Records[RECORD_NUM];      // 0x010
    Flags m_Flags[RECORD_NUM];         // 0x400
};
DECOMP_STATIC_ASSERT(sizeof(NpcNetPacketMgr::Record) == 0x10);
DECOMP_STATIC_ASSERT(sizeof(NpcNetPacketMgr::Packet) == 7);
ASSERT_OFFSET(NpcNetPacketMgr, m_Records, 0x10);
ASSERT_OFFSET(NpcNetPacketMgr, m_Flags, 0x400);

// the record gets state 2 and is sent
void Func29D4C8(NpcNetPacketMgr::Record* record, u8 index); // 0x0029D4C8
// the record is sent (netgame::UpdateState)
void SendRecord(NpcNetPacketMgr::Record* record, u8 index, bool shouldSend); // 0x0029D4EC
// the record is read from its netgame state
void ReceiveRecord(NpcNetPacketMgr::Record* record, u8 index); // 0x0029D500
// the new owner is already in the record: all players are asked to agree (state 1, COMMAND_ASK_OWNER)
void Func29D730(NpcNetPacketMgr::Record* record, u8 index); // 0x0029D730
// the own player asks the host for a session time for the NPC (COMMAND_ASK_TIME)
void AskTime(u8 index); // 0x0029D7E4
// the own player asks the host to reset the record (COMMAND_ASK_RESET; the record is not used)
void AskReset(NpcNetPacketMgr::Record* record, u8 index); // 0x0029D910
// the record belongs to nobody (directly when this game controls its stage, else the host is asked: COMMAND_ASK_HOST)
void ReleaseRecord(NpcNetPacketMgr::Record* record, u8 index); // 0x00307DB0
// this game controls the NPC of the record (state 2 or the own player owns it; without an owner the game that controls
// the stage; never in the states 1 and 3; its copy lies in the shared code)
bool IsRecordControlledHere(const NpcNetPacketMgr::Record* record); // 0x0071317C
