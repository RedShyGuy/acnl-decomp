#pragma once

#include "decomp.h"
#include "Item/dResLoader.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBase.h"
#include "sead/seadCheckedArray.h"
#include "ssys/ma/dHeapAllocator.h"
#include "Utl/dUtlBase.h"

class AcTourBalloon;

// The balloons of the Balloon-Hunt Tour (isfactory::TOUR_TYPE_BALLOON; the class is in ModuleTour, the main program has
// its instance pointer, a value received before the instance exists and the network packet PACKET_TOUR_BALLOON; the
// class name is from the RTTI, all other names are ours): eight balloons of each player on a grid of cells, their
// models from four item resources.
// vtable +0x107D4 in ModuleTour.cro, offset_to_top 0, 22 entries
class BsTourBalloonMgr : public ::UtlBase<Base>
{
public:
    // the number of the players / of the balloons of a player
    static const s32 PLAYER_NUM = 4;
    static const s32 BALLOON_NUM = 8;
    // the number of the item resources
    static const s32 RESOURCE_NUM = 4;

    // eight bits, one for each balloon of a player (built by __aeabi_vec_ctor with its constructor in the module)
    struct BalloonBits
    {
        BalloonBits(); // ModuleTour.cro +0x001218 (also used by other classes of the module)

        void Set(u32 index)
        {
            if (index < BALLOON_NUM) {
                bits[index >> 3] |= 1 << (index & 7);
            }
        }

        u8 bits[1];
    };

    // the packet PACKET_TOUR_BALLOON (5 bytes)
    struct Packet
    {
        enum Flag
        {
            FLAG_MODE = 0x01,     // the mode of the tour in the bits 1.. (m_Mode; without the instance: s_ReceivedMode)
            FLAG_PLACED = 0x02,   // balloons of a player are placed (cells and values), else they were popped
            FLAG_UNKNOWN_10 = 0x10, // (with FLAG_PLACED) m_Unknown74C of the player
        };
        // the player of the balloons: (flags >> PLAYER_SHIFT) & PLAYER_MASK
        static const u32 PLAYER_SHIFT = 2;
        static const u32 PLAYER_MASK = 3;

        Packet() : flags(0), value(0), balloons(0), x(0), z(0) {}

        // cleared, except value; s_ReceivedMode too (the module sends its mode with it)
        void Clear(); // 0x002D05C0

        u8 flags;    // 0x0 Flag
        u8 value;    // 0x1 m_Unknown62C (placed) / m_Unknown6AC (popped) of the balloons
        u8 balloons; // 0x2 a bit for each balloon of the player
        u8 x;        // 0x3 (placed) the cell of the balloons
        u8 z;        // 0x4
    };

    BsTourBalloonMgr(); // ModuleTour.cro +0x006108 (import thunk 0x00150A18)
    virtual ~BsTourBalloonMgr(); // ModuleTour.cro +0x006304 slot 0x00
    // ModuleTour.cro +0x0062C0 slot 0x04 (deleting dtor)
    virtual oml::framework::Result Initialize(); // ModuleTour.cro +0x00E868 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleTour.cro +0x00E904 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleTour.cro +0x0060CC slot 0x24
    virtual oml::framework::Result Draw(); // ModuleTour.cro +0x0060C4 slot 0x30
    bool StartInitialize() override; // ModuleTour.cro +0x005558 slot 0x40
    oml::framework::Result UpdateInitialize() override; // ModuleTour.cro +0x00530C slot 0x44
    // sets s_pInstance
    bool EndInitialize() override; // ModuleTour.cro +0x0052F8 slot 0x48
    // stops the balloons and clears s_pInstance
    bool StartFinalize() override; // ModuleTour.cro +0x00560C slot 0x4C
    oml::framework::Result UpdateFinalize() override; // ModuleTour.cro +0x005604 slot 0x50
    bool EndFinalize() override; // ModuleTour.cro +0x0055CC slot 0x54

    // the position of a balloon of a player (NULL if it does not exist; the map draws them)
    const nn::math::VEC3* GetBalloonPosition(u32 index, u32 player); // ModuleTour.cro +0x00D0BC (import thunk 0x0014FE50)
    // bit 31 of the argument of a balloon (the map draws such a balloon with the second icon)
    bool IsBalloonArgFlagSet(u32 index, u32 player); // ModuleTour.cro +0x00D040 (import thunk 0x0014FE90)

    // the balloon of a player (NULL for an index from BALLOON_NUM)
    AcTourBalloon* GetBalloon(s32 player, s32 index)
    {
        return index < BALLOON_NUM ? m_Balloons[player][index] : NULL;
    }

    // the instance (between EndInitialize and StartFinalize)
    static BsTourBalloonMgr* s_pInstance;
    // the mode of a FLAG_MODE packet that came before the instance (the module takes it as m_Mode; Packet::Clear clears it)
    static u32 s_ReceivedMode;

    sead::CheckedArray<sead::CheckedArray<AcTourBalloon*, BALLOON_NUM>, PLAYER_NUM> m_Balloons; // 0x014
    ssys::ma::HeapAllocator m_Allocator;                       // 0x094
    item::ResLoader m_Resources[RESOURCE_NUM];                 // 0x09C
    s32 m_IsResourceLoaded[RESOURCE_NUM];                      // 0x4EC (the constructor clears only the first two)
    u8 m_State;                                                // 0x4FC the state of Calc (1 host, 2 guest of the network)
    BalloonBits m_Unknown4FD[PLAYER_NUM];                      // 0x4FD
    u32 m_NextBalloon;                                         // 0x504 (0..7)
    BalloonBits m_PlacedBits[PLAYER_NUM];                      // 0x508 FLAG_PLACED
    BalloonBits m_PoppedBits[PLAYER_NUM];                      // 0x50C (not FLAG_PLACED, for balloons that exist)
    s32 m_GridX;                                               // 0x510 the unit of the first cell
    s32 m_GridZ;                                               // 0x514
    u32 m_GridColumns;                                         // 0x518
    u32 m_GridRows;                                            // 0x51C
    u16 m_UsedCells[PLAYER_NUM];                               // 0x520 a bit for each cell
    sead::CheckedArray<sead::CheckedArray<s32, BALLOON_NUM>, PLAYER_NUM> m_BalloonX; // 0x528 (-1: none)
    sead::CheckedArray<sead::CheckedArray<s32, BALLOON_NUM>, PLAYER_NUM> m_BalloonZ; // 0x5A8
    u32 m_Unknown628;                                          // 0x628
    sead::CheckedArray<sead::CheckedArray<s32, BALLOON_NUM>, PLAYER_NUM> m_Unknown62C; // 0x62C
    sead::CheckedArray<sead::CheckedArray<s32, BALLOON_NUM>, PLAYER_NUM> m_Unknown6AC; // 0x6AC
    s32 m_Unknown72C;                                          // 0x72C
    u32 m_Unknown730;                                          // 0x730
    u8 m_Unknown734;                                           // 0x734
    u8 m_Mode;                                                 // 0x735 FLAG_MODE
    f32 m_Unknown738;                                          // 0x738
    u32 m_Unknown73C[PLAYER_NUM];                              // 0x73C
    u8 m_Unknown74C[PLAYER_NUM];                               // 0x74C FLAG_UNKNOWN_10
    u8 m_Unknown750;                                           // 0x750
    u8 m_Unknown754[0x76C - 0x751];                            // 0x751 (the dates of the tour from 0x754)
};
ASSERT_OFFSET(BsTourBalloonMgr, m_Balloons, 0x014);
ASSERT_OFFSET(BsTourBalloonMgr, m_Allocator, 0x094);
ASSERT_OFFSET(BsTourBalloonMgr, m_IsResourceLoaded, 0x4EC);
ASSERT_OFFSET(BsTourBalloonMgr, m_Unknown4FD, 0x4FD);
ASSERT_OFFSET(BsTourBalloonMgr, m_NextBalloon, 0x504);
ASSERT_OFFSET(BsTourBalloonMgr, m_PlacedBits, 0x508);
ASSERT_OFFSET(BsTourBalloonMgr, m_UsedCells, 0x520);
ASSERT_OFFSET(BsTourBalloonMgr, m_BalloonX, 0x528);
ASSERT_OFFSET(BsTourBalloonMgr, m_Unknown62C, 0x62C);
ASSERT_OFFSET(BsTourBalloonMgr, m_Unknown6AC, 0x6AC);
ASSERT_OFFSET(BsTourBalloonMgr, m_Mode, 0x735);
ASSERT_OFFSET(BsTourBalloonMgr, m_Unknown74C, 0x74C);
ASSERT_OFFSET(BsTourBalloonMgr, m_Unknown750, 0x750);
ASSERT_SIZE(BsTourBalloonMgr, 0x76C);
