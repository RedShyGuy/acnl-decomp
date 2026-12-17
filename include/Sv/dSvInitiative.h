#pragma once

// Meow Coupon initiatives (Welcome amiibo).
//
// Offsets in /* */ are relative to the struct and verified by the ASSERT_SIZE checks.

#include "decomp.h"
#include "Sv/dSvCommon.h"
#include "nn/fnd/fnd_DateTime.h"

struct SvPlayer;

struct SvInitiative {
    // the number of initiatives (with None; name is ours)
    static const s32 NUM = 102;

    enum Name {
        None = 0x0,
        FashionForward = 0x1,
        CouponKickoff = 0x2,
        GardenGrooming = 0x3,
        ClearWater = 0x4,
        PublicWorks = 0x5,
        Rainmaker = 0x6,
        TPCRefresh = 0x7,
        LookFabulous = 0x8,
        IslandTime = 0x9,
        FossilRecord = 0xA,
        RetailTherapy = 0xB,
        ProDesign = 0xC,
        GameOn = 0xD,
        ReelEm = 0xE,
        BugBoss = 0xF,
        DiveDeep = 0x10,
        RideTheRails = 0x11,
        HostTheMost = 0x12,
        StockpileSweets = 0x13,
        InteriorDesign = 0x14,
        EquityBuilding = 0x15,
        ArtAppreciation = 0x16,
        TreeHugger = 0x17,
        CicadaResearch = 0x18,
        Salmon = 0x19,
        GiantSnakehead = 0x1A,
        NibbleFish = 0x1B,
        OutsideOptions = 0x1C,
        ShipIt = 0x1D,
        FortuneSeeker = 0x1E,
        StrikeItRich = 0x1F,
        LuckyItem = 0x20,
        Beekeeper = 0x21,
        InvestInYourself = 0x22,
        LetItSnowman = 0x23,
        MoleCricket = 0x24,
        BandedDragonfly = 0x25,
        PetaltailDragonfly = 0x26,
        Tarantula = 0x27,
        Scorpion = 0x28,
        WalkingLeaf = 0x29,
        TigerBeetle = 0x2A,
        OrchidMantis = 0x2B,
        BirdwingButterfly = 0x2C,
        DivingBeetle = 0x2D,
        Stringfish = 0x2E,
        Koi = 0x2F,
        SoftShelledTurtle = 0x30,
        KingSalmon = 0x31,
        MittenCrab = 0x32,
        Pike = 0x33,
        Dorado = 0x34,
        SaddledBichir = 0x35,
        Coelacanth = 0x36,
        Tuna = 0x37,
        Napoleonfish = 0x38,
        BlueMarlin = 0x39,
        OceanSunfish = 0x3A,
        Oarfish = 0x3B,
        MorayEel = 0x3C,
        SpiderCrab = 0x3D,
        HorseshoeCrab = 0x3E,
        HQHornedBeetle = 0x3F,
        HQStagBeetle = 0x40,
        Shark = 0x41,
        GiantIsopod = 0x42,
        InGoodGracie = 0x43,
        CurbAppeal = 0x44,
        SouvenirSales = 0x45,
        PayItForward = 0x46,
        ShellingOut = 0x47,
        BaristaBooster = 0x48,
        KeeeHaMoata = 0x49,
        DreamSharing = 0x4A,
        PaybackTime = 0x4B,
        TurnipProfit = 0x4C,
        CashForClutter = 0x4D,
        LocalFruit = 0x4E,
        BugBoost = 0x4F,
        FishItForward = 0x50,
        FossilBoss = 0x51,
        JokesOnYou = 0x52,
        TropicalShop = 0x53,
        PyrotechnicPro = 0x54,
        GoodFit = 0x55,
        LocalMusic = 0x56,
        SmallTalk = 0x57,
        IslandImport = 0x58,
        RockOn = 0x59,
        ResettiOutreach = 0x5A,
        Mushroom = 0x5B,
        SnagASnowflake = 0x5C,
        TropicalGarden = 0x5D,
        GreenThumb = 0x5E,
        FlowerPower = 0x5F,
        HappiestHomes = 0x60,
        SlingshotSniper = 0x61,
        AxeCollector = 0x62,
        FertileLand = 0x63,
        FashionForward2 = 0x64,
        SmallTalk2 = 0x65,
    };
};

// The info of an initiative (table 0x0087A674 of 102 entries, index = SvInitiative::Name; names are ours). The title and the
// text are the entries id - 1 of STR_LifeSupport_Title/STR_LifeSupport_Explain.
struct SvInitiativeInfo {
    // whether the initiative may be offered on a day (to a player of a town slot)
    typedef bool (*IsAvailableFunc)(const nn::fnd::DateTimeParameters* date, u8 townSlot);

    // the list that offers the initiative: the tutorial (SvPlayerInitiative::tutorialInitiative), the two weekly ones, the
    // two lists of the days (SvPlayerInitiative::dailyInitiatives[0]/[1]); KIND_NONE: only SvInitiative::None
    enum Kind {
        KIND_TUTORIAL = 0,
        KIND_WEEKLY = 1,
        KIND_DAILY_0 = 2,
        KIND_DAILY_1 = 3,
        KIND_NONE = 4,
    };
    // the progress shown in the window as "progress/goal": none, a number, bells (after the texts)
    enum CountKind {
        COUNT_NONE = 0,
        COUNT_NUMBER = 1,
        COUNT_BELLS = 2,
    };

    /* 0x0000 */ IsAvailableFunc isAvailable; // NULL: never
    /* 0x0004 */ u32 kind;                    // Kind
    /* 0x0008 */ u32 countKind;               // CountKind
    /* 0x000C */ u32 goal;                    // completed when the progress reaches it
};
ASSERT_SIZE(SvInitiativeInfo, 0x10);

// (name is ours) the info of an initiative
const SvInitiativeInfo* SvGetInitiativeInfo(u32 id); // 0x0029BE48

// The initiatives of a day by the weekday (0: Sunday, like nn::fnd::DateTimeParameters::week)
struct SvInitiativeWeek {
    /* 0x0000 */ u8 days[7]; // SvInitiative::Name
};
ASSERT_SIZE(SvInitiativeWeek, 0x7);

// Initiatives (method names are ours)
struct SvPlayerInitiative {
    // the bits of initiativeFlags
    enum {
        FLAG_COLLECTED = 1 << 0,    // the coupons of the completed initiative were given
        FLAG_STAMP_SHOWN = 1 << 1,  // the stamp of the completed initiative was shown
        FLAG_CENSUS_COUNTED = 1 << 2, // the census counted it (SvCensus::AddTownInitiativesCompleted)
    };

    // cleared (Clear)
    SvPlayerInitiative(); // 0x0024BCEC

    // the coupons of the completed initiatives that were not given yet (marked as given, counted by the census; at most
    // 99999; SvPlayer::CollectInitiativeCoupons)
    u32 CollectCoupons(); // 0x0024AC8C
    // the first tutorial: FashionForward when the house of the player is at least level 2, else SmallTalk2 (ModulePrologue)
    void SetFirstInitiative(const SvPlayer* player); // 0x0024AD5C
    // all cleared: two copies, for SvPlayer::InitializeNew and SvPlayer::Clear
    void Reset(); // 0x0024AD90
    void Clear(); // 0x0024AE04
    // a new day: some initiatives are completed by the state of the town; in a new week the coupons of the completed
    // ones are given, all but the tutorial are cleared and the initiatives of the week and of its days are picked
    void Update(SvPlayer* player, const nn::fnd::DateTimeParameters* date, u8 townSlot); // 0x0024AE78
    // progress of an initiative that is offered now (CouponKickoff always; not in the Dream Suite); a negative value is
    // taken off
    void AddProgress(u32 id, s32 value); // 0x0024BA04
    // a town reached by train / a town whose visitor came through the gate (each town once, at most 3 / 5)
    void AddRideTheRailsTown(u32 town); // 0x0024BABC
    void AddHostTheMostTown(u32 town); // 0x0024BBEC
    // FLAG_STAMP_SHOWN / FLAG_CENSUS_COUNTED (the census counts it once)
    void SetStampShown(u32 id); // 0x0024AC74
    void SetCensusCounted(u32 id); // 0x0024BBBC

    // (copies in the shared area) the initiative of a place of the passport list (0: none; 0 the daily one of list 1, 1
    // the daily one of list 0, 2/3 the weekly ones; before the explanations only the tutorial (and CouponKickoff))
    DECOMP_NOINLINE u32 GetInitiative(u32 index) const; // 0x00716500
    // the coupons of the completed initiatives that were not given yet (ModuleVillage)
    u32 CountPendingCoupons() const; // 0x0071663C
    // the coupons of an initiative (by its kind: the tutorial 2, weekly 3, daily list 0 2, daily list 1 1)
    u32 GetCoupons(u32 id) const; // 0x007166D8
    // the completed tutorial initiatives
    u32 CountCompletedTutorials() const; // 0x00716714
    // a tutorial is completed and the coupons of the current one were given (ModuleOutdoor)
    bool IsTutorialCollected() const; // 0x0071676C
    bool IsCompleted(u32 id) const; // 0x007167E8
    // the initiative is in its list now
    bool IsOffered(u32 id) const; // 0x00716818

    /* 0x0000 */ SvTime lastUpdate; // the day of the last Update
    /* 0x0008 */ u8 weeklyInitiatives[2]; // SvInitiative::Name
    /* 0x000A */ SvInitiativeWeek dailyInitiatives[2]; // SvInitiativeInfo::KIND_DAILY_0 / KIND_DAILY_1
    /* 0x0018 */ u8 tutorialInitiative; // SvInitiative::Name; 101 (SmallTalk2) after Clear
    /* 0x0019 */ u8 unk_0x19; // ???; Set to 0 in player ctor
    /* 0x001A */ u8 unk_0x1A; // ???; Set to 0 in player ctor
    /* 0x001B */ u8 pad_0x1B; // Padding: Not set in player ctor
    /* 0x001C */ u32 initiativeProgress[0x66]; // If current progress is the same or higher than initiative goal, then initiative is completed
    /* 0x01B4 */ u8 initiativeFlags[0x66]; // FLAG_*
    /* 0x021A */ u8 pad_0x21A; // Padding: Not set in player ctor
    /* 0x021B */ u8 pad_0x21B; // Padding: Not set in player ctor
    /* 0x021C */ u32 rideTheRailsTowns[3]; // AddRideTheRailsTown
    /* 0x0228 */ u32 hostTheMostTowns[5]; // AddHostTheMostTown
};
ASSERT_SIZE(SvPlayerInitiative, 0x23C);

// (game code, not decompiled yet) the Thumb tests of the initiatives LocalFruit (a count of the field search with the
// callback 0x00105E11), TropicalGarden (callback 0x00106219) and GreenThumb (callback 0x00106359)
u16 Func114BE8(); // 0x00114BE8 (Thumb)
bool Func114C04(); // 0x00114C04 (Thumb)
bool Func114CF0(); // 0x00114CF0 (Thumb)
// (open; the test of the initiative HappiestHomes) the u16 at +0xC of SvSharedDataUnk0 is not 0
bool Func71ABD4(); // 0x0071ABD4
