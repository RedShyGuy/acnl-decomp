#pragma once

#include "decomp.h"
#include "Sv/dSvFgName.h"

namespace sead {
class Heap;
} // namespace sead

// the data of the current tour (names are ours; only what the code reads; the class name is from the RTTI of its
// SingletonDisposer_)
class TourData
{
public:
    class SingletonDisposer_;

    // a fossil in a template hut of the Fossil Finder's Tour (an even hut; names are ours)
    struct HutFossil
    {
        s32 x;      // 0x0 the unit
        s32 z;      // 0x4
        u16 item;   // 0x8 SvFgName::ID
        u8 unk_0xA; // 0xA (Func76A388 of the item)
    };
    // the fossils of one hut
    static const u32 HUT_FOSSIL_NUM = 4;

    // the kind of game of the current tour (-1 without a tour; name after the address until it is decompiled)
    s8 Func76F6E8() const; // 0x0076F6E8
    // whether the list of 8 items of the tour type (a table 0x0095D704 of 12 lists) has an item (this is not used)
    bool Func76F678(s8 tourType) const; // 0x0076F678

    // the item of the tour that the players get when the tour starts (BsPlayerMgr::GiveTourItems)
    const SvFgName* Func76F580() const; // 0x0076F580
    // the 8 slots of the box of the rental tools of the tour (+0xEC; ChangeStockRental): an item (the first for an invalid
    // slot) / set one (only rental tools and the empty item; false otherwise)
    const SvFgName* Func76F648(u32 slot) const; // 0x0076F648
    bool Func6C4530(u32 slot, const SvFgName* item); // 0x006C4530

    // the instance (292 bytes) in heap, with its SingletonDisposer_ (name after the sead singletons)
    static TourData* createInstance(sead::Heap* heap); // 0x006C4634
    // (game code, name after the address) an item of a player in the part from m_Seed on (+0x8C + player * 20 + index * 2;
    // the scavenger hunt has three)
    static SvFgName Func76FC98(const u32* part, u32 player, s32 index); // 0x0076FC98

    // (the SingletonDisposer_ clears it; name is ours)
    static TourData* s_pInstance;

    u8 _unknown0[0x10];
    // the seed of the random numbers of the tour fields (the island huts); the functions of the tour read the part from
    // here on (Func76F7E4)
    u32 m_Seed;             // 0x010
    // the item of the tour (the flower picking: the flower to pick; NAME_EMPTY: any)
    SvFgName m_TourItem;    // 0x014
    // the half of the places for treasures of the treasure hunt (isfactory::TreasureHuntBuilder::Setup1C)
    s32 m_TreasurePairNum;  // 0x018
    s8 m_Tour;              // 0x01C the tour (see GetTourType)
    u8 m_Unknown1D;         // 0x01D (1: BsTimeBelWindow shows the bell counter on the tours of the types 2, 3 and 10)
    s8 m_Unknown1E;         // 0x01E (BsTourMgr passes it to BsTimeBelWindow::StartTour: the minutes of the tour)
    u8 _unknown1F[5];
    union {
        // the fossils of the even huts of the tour of type 9 (ishutfact2::FossilTemplateBuilder::SetupGrass)
        HutFossil m_HutFossils[4][HUT_FOSSIL_NUM]; // 0x024
        // the items of other tours (the maze reads 12; SvFgName::NAME_EMPTY: none)
        u16 m_Items[0x60]; // 0x024
    };
    u8 _unknownE4[0x28];
    u8 m_State;             // 0x10C
    u8 m_OceanSide;         // 0x10D
};
