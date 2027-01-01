#pragma once

#include "decomp.h"
#include "Sv/dSvFgName.h"
#include "isfactory/dTourType.h"

struct TourDetailEntry;

namespace sead {
class Heap;
} // namespace sead

// the members of TourData. They are a base of their own: only so the code of the destructor in the SingletonDisposer_ is
// that of the original (name is ours)
struct TourDataMembers
{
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
    u8 _unknownE4[8];
    SvFgName m_RentalTools[8]; // 0x0EC the box of the rental tools of the tour (Func76F648)
    u8 m_State;             // 0x10C
    u8 m_OceanSide;         // 0x10D
};

// the data of the current tour (names are ours; only what the code reads; the class name is from the RTTI of its
// SingletonDisposer_)
class TourData : public TourDataMembers
{
public:
    class SingletonDisposer_;

    // the tours of the table of tours (m_Tour; a larger tour has the type TOUR_TYPE_HIDE_AND_SEEK)
    static const s8 TOUR_NUM = 64;
    // IsCurrentTour: any tour of the type
    static const s32 TOUR_ANY = TOUR_NUM;

    // the part of the tour from m_Seed on (0x010-0x0EB), as the host sends it to the guests (packet 96; names are ours).
    // It has the same layout as the members m_Seed..+0x0EB of TourData, which do not use this type yet.
    struct Params
    {
        Params(); // 0x006C5CD0
        ~Params(); // 0x006C5D20

        // the item lists of the Scavenger Tour (Setup: all NAME_EMPTY)
        struct ScavengerItems
        {
            u16 lists[6][10];       // 0x00 SvFgName::ID (Func76FC28)
            u16 playerItems[4][10]; // 0x78 (Func76FC98)
        };

        // the new parameters of the tour (the tour type sets the rest: Setup* by isfactory::TourType, the table
        // s_SetupFuncs); then TourResult::Reset
        void Setup(s8 tour); // 0x006C547C
        // (it reads the entry of the tour; armlink removed what it did with it, probably a debug output)
        void Log() const; // 0x006C53FC
        // the column of the medal table of the tour (TourDetailEntry::medalLevel; name is ours)
        u8 GetMedalLevel() const; // 0x0076F804

        // the setup of each tour type (playerNum: the players of the tour, at least 1); m_TreasurePairNum is the goal of
        // the tour in all of them
        void SetupNone(s32 playerNum);          // 0x006C4BD0 empty
        void SetupHideAndSeek(s32 playerNum);   // 0x006C5398
        void SetupFlowerPicking(s32 playerNum); // 0x006C56E8
        void SetupFishing(s32 playerNum);       // 0x006C51D4
        void SetupInsectCatching(s32 playerNum); // 0x006C58C8
        void SetupBalloon(s32 playerNum);       // 0x006C51A0
        void SetupTreasureHunt(s32 playerNum);  // 0x006C5444
        void SetupPikohan(s32 playerNum);       // 0x006C5320
        void SetupMaze(s32 playerNum);          // 0x006C4E04 (not decompiled yet)
        void SetupMining(s32 playerNum);        // 0x006C5088 (not decompiled yet)
        void SetupFossilDig(s32 playerNum);     // 0x006C5354
        void SetupDiving(s32 playerNum);        // 0x006C4F88 (not decompiled yet)
        void SetupBorrowingRace(s32 playerNum); // 0x006C5614
        // the setups by isfactory::TourType + 1 (the type TOUR_TYPE_NONE first)
        static void (Params::* const s_SetupFuncs[isfactory::TOUR_TYPE_NUM + 1])(s32 playerNum);

        u32 m_Seed;            // 0x00
        SvFgName m_TourItem;   // 0x04
        s32 m_TreasurePairNum; // 0x08
        s8 m_Tour;             // 0x0C (-1: none)
        u8 m_Unknown1D;        // 0x0D
        s8 m_Unknown1E;        // 0x0E (0: SetParams ignores the parameters)
        // the order of the players (Setup: 0..3, the first players of the tour shuffled)
        u8 m_PlayerOrder[4];   // 0x0F
        union {
            HutFossil m_HutFossils[4][HUT_FOSSIL_NUM]; // 0x14
            u16 m_Items[0x60];                         // 0x14
            ScavengerItems m_ScavengerItems;           // 0x14
        };

    private:
        // the tour has a type and an entry in the file of the tours (inline in Setup and Log)
        bool IsValid() const;
        // the entry of the tour in Tour/TourDetailTbl.bin
        const TourDetailEntry& GetDetail() const;
    };

    // takes the parameters of a tour that the table of tours knows (the tour 0..63 with a valid entry, or a larger one)
    void SetParams(const Params& params); // 0x006C4BD4

    // the type of the current tour (TOUR_TYPE_NONE off the tour stages, TOUR_TYPE_HIDE_AND_SEEK for an invalid one;
    // name is ours)
    isfactory::TourType GetCurrentTourType() const; // 0x0076F6E8
    // whether the list of 8 items of the tour type (a table 0x0095D704 of 12 lists) has an item (this is not used)
    bool Func76F678(isfactory::TourType tourType) const; // 0x0076F678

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
    // (game code, name after the address) a test of an item that depends on the kind of game of the tour (own tests for
    // the kinds 1, 2, 3 and 10, else by whether m_TourItem is empty); from m_Seed on like Func76FC98
    static bool Func76F828(const u32* part, const SvFgName* item); // 0x0076F828
    // (game code, name after the address) the item is one of the 6 x 10 items from m_Items on (from m_Seed on like
    // Func76FC98; an empty item never; the Scavenger Tour, TourResult::IsTourItem)
    static bool Func76FC28(const u32* part, const SvFgName* item); // 0x0076FC28

    // the members from m_Seed on as Params (they have its layout; name is ours)
    const Params& GetParams() const { return *reinterpret_cast<const Params*>(&m_Seed); }

    // (the SingletonDisposer_ clears it; name is ours)
    static TourData* s_pInstance;
    // (name is ours)
    static SingletonDisposer_* s_pDisposer; // 0x0095D6F4
};
ASSERT_SIZE(TourData::Params, 0xDC);
ASSERT_OFFSET(TourData::Params, m_PlayerOrder, 0x0F);
ASSERT_OFFSET(TourData::Params, m_ScavengerItems, 0x14);
ASSERT_OFFSET(TourData::Params, m_HutFossils, 0x14);
ASSERT_OFFSET(TourData, m_Seed, 0x10);
ASSERT_OFFSET(TourData, m_RentalTools, 0xEC);
ASSERT_OFFSET(TourData, m_State, 0x10C);
