#pragma once

#include "decomp.h"
#include "g3d/dResourceLoader.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBase.h"
#include "ssys/ma/dHeapAllocator.h"

class AcCockroach;
struct SvGardenPlus;

// The cockroaches of a room of a player house (class name after the RTTI, the rest is ours): the save data keeps which of the
// two cockroaches of each room are there (SvCockroachData); the manager loads Insect/ins_goki.bcres and creates the
// AcCockroach actors of ModuleIndoor (PROC_AC_COCKROACH). In the netgame the stage control places them and keeps their
// states in two netgame states per room, the others create them from these states. No cockroaches under the beautiful
// town ordinance and in the dream suite.
// RTTI 14BsCockroachMgr @ 0x008CBB48
// vtable 0x008EFB04 (vptr 0x008EFB0C), offset_to_top 0, 16 entries
class BsCockroachMgr : public ::Base
{
public:
    // the number of cockroaches of a room
    static const u32 COCKROACH_NUM = 2;

    // the steps of Initialize (m_InitState)
    enum InitState
    {
        INIT_STATE_NONE = 0,
        INIT_STATE_HEAP = 1, // the checks are done and the heap is made (then the file is loaded)
        INIT_STATE_DONE = 2,
    };

    // the state of a cockroach in the netgame (4 bytes; one netgame state each)
    struct NetState
    {
        // (inline: the netgame state functions build it in place; the copy is for the vector constructor of
        // BsCockroachMgr)
        NetState() // 0x0029EF84
        {
            u8* bytes = reinterpret_cast<u8*>(this);
            bytes[0] = 0;
            bytes[1] = 0;
            bytes[2] = 0;
            bytes[3] = 0;
        }
        void Reset(); // 0x0029EF64

        u32 unknown0 : 2;
        u32 isCreated : 4;  // 0x00.2 the actor of the stage control was created (its +0x94 was set)
        u32 x : 10;         // 0x00.6 the position x / 4
        u32 z : 10;         // 0x02.0 the position z / 4
        u32 unknown26 : 3;  // 4 after Reset
        u32 unknown29 : 3;
    };

    // a slot that an AcCockroach enters itself into (it clears it when it goes away; Func14FF70/Func14FDB0)
    struct Link
    {
        Link(); // 0x001BEFA8
        ~Link(); // 0x001BEFB4

        AcCockroach* pCockroach; // 0x0
    };

    BsCockroachMgr(); // 0x00251820
    virtual ~BsCockroachMgr(); // slot 0x00 (deleting: slot 0x04)
    oml::framework::Result Initialize(); // 0x00251384 slot 0x0C
    oml::framework::Result Finalize(); // 0x002517C4 slot 0x18
    oml::framework::Result Calc(); // 0x0025166C slot 0x24
    oml::framework::Result Draw(); // 0x0025137C slot 0x30

    // (called by ModuleIndoor) a position is outside the room or on a unit whose height is not the floor height (on the
    // stage control or alone; the others: false)
    bool IsBlocked(const nn::math::VEC3* position); // 0x00250B6C
    g3d::ResourceLoader* GetLoader(); // 0x00250C30
    // (called by ModuleIndoor; constants for the actors, meanings unknown)
    static f32 Func250C38(); // 0x00250C38 6.0
    static f32 Func250C44(); // 0x00250C44 3.0
    static f32 Func250C50(); // 0x00250C50 4.5
    static f32 Func250D20(); // 0x00250D20 8.0
    static f32 Func250D2C(); // 0x00250D2C 6.0
    static f32 Func250D38(); // 0x00250D38 3.0
    static f32 Func250D44(); // 0x00250D44 16.0
    static f32 Func250D50(); // 0x00250D50 4.5
    // (called by ModuleIndoor) the cockroach index of the own player's room is gone: removed from the save data (all gone:
    // cleared), sent to the others (netgame::PACKET_COCKROACH_GONE); when the last one is gone, a demo is tried for 600
    // frames (Calc)
    void RemoveCockroach(u8 player, u8 index); // 0x00250C5C
    // (the packet handler of PACKET_COCKROACH_GONE) the same in the save data of the room of the stage; *total: the
    // cockroaches left in the house
    static bool RemoveCockroach(u32* total, u32 sender, u8 stage, u32 index); // 0x00250D5C
    // the cockroaches of the room (num: as many as the save data has): the first on a floor unit, the second (only for
    // num 2) on a unit with another height
    void CreateCockroaches(u32 num); // 0x00250DD0
    // (called by BsSvMgr) BsTimeBelWindow::EndWeedingEvent, then the flags of the players are cleared
    static void Func2510F0(SvGardenPlus* data); // 0x002510F0
    static void ClearPlayerFlags(); // 0x00251100
    // the cockroaches of the room from the netgame states of the stage control
    void CreateCockroachesFromNetStates(); // 0x00251114
    // (called by ModuleIndoor) the room has cockroaches (after the initialization: actors, before: the save data)
    bool HasCockroach(); // 0x002512FC

    static BsCockroachMgr* s_pInstance;
    // (set by AcNpcSpRollan; meaning unknown) no cockroaches while it is set
    static u8 s_Unknown94FE3C;
    // a flag per player of the save data (set by 0x001DEE3C before it calls 0x001DEC20; cleared by ClearPlayerFlags)
    static u8 s_PlayerFlags[4];
    // (set by the static initializer, read nowhere in code.bin: maybe by ModuleIndoor) the unit size * 0.2 as a whole
    // number (6)
    static f32 s_Unknown94FE48;

    ssys::ma::HeapAllocator m_Allocator;   // 0x014 "BsCockroachMgr"
    g3d::ResourceLoader m_Loader;          // 0x01C Insect/ins_goki.bcres
    f32 m_MinX;                            // 0x124 the area of the room (Func285114)
    f32 m_MaxX;                            // 0x128
    f32 m_MinZ;                            // 0x12C
    f32 m_MaxZ;                            // 0x130
    u16 m_DemoTimer;                       // 0x134 the frames a demo is still tried after the last cockroach is gone
    u8 m_InitState;                        // 0x136 InitState
    bool m_IsGuest;                        // 0x137 the last Calc read the states of the stage control
    NetState m_NetStates[COCKROACH_NUM];   // 0x138
    Link m_Cockroaches[COCKROACH_NUM];     // 0x140
};
ASSERT_OFFSET(BsCockroachMgr, m_MinX, 0x124);
ASSERT_OFFSET(BsCockroachMgr, m_NetStates, 0x138);
ASSERT_SIZE(BsCockroachMgr, 0x148);
