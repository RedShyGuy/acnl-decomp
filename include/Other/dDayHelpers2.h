#pragma once

#include "decomp.h"

// Game helpers reached from the day change of the town (list E3; names are ours unless noted). Functions of existing
// classes are defined in the files of their classes.

struct SvPlayerUnlockedItems;
struct SvPlayerBadges;

// the number of the usual items that GetUnlockedMarkedPercent counts (bit 4 of ParamItemEntry::unk_0x1B[1])
const u32 MARKED_ITEM_NUM = 3718;

// (src/Sv/dSvPlayerUnlockedItems.cpp) the share in percent of the unlocked items with bit 4 of
// ParamItemEntry::unk_0x1B[1]; count and total (when not NULL) get the numbers
u32 GetUnlockedMarkedPercent(const SvPlayerUnlockedItems* items, u32* count, u32* total); // 0x0077107C

// The parameter files of the game that one loader holds (game code 0x0061602C..0x00616408 with the data 0x009535EC;
// names are ours): each file is loaded once with its own sead::MainFileDevice. The env files have getters in
// env/dEnvironment.h (GetParameterFile 0x006163DC, GetLampColorFile 0x006163CC, GetFlashColorFile 0x006163FC).
namespace sead {
class FileDevice;
class Heap;
} // namespace sead

// romfs Badge/BadgeParameter.bin: a header of four words (meaning unknown) and one entry per badge (SvPlayerBadges)
struct BadgeParameterEntry {
    // the value needed for the levels 1 (bronze), 2 (silver) and 3 (gold)
    /* 0x0000 */ u32 thresholds[3];
    // the message numbers of the levels 1..3 (Func716CB8 reads them with the level 1..3)
    /* 0x000C */ u32 messages[3];
    // the number of the hole pane (P_hole_NN) and the icon textures (bdg_NN) of the levels 1..3 (Func716CDC: level 0..3)
    /* 0x0018 */ u32 holePane;
    /* 0x001C */ u32 icons[3];
};
ASSERT_SIZE(BadgeParameterEntry, 0x28);

struct BadgeParameterFile {
    static const u32 BADGE_NUM = 24;

    /* 0x0000 */ u32 unk_0x0[4];
    /* 0x0010 */ BadgeParameterEntry entries[BADGE_NUM];
};
ASSERT_SIZE(BadgeParameterFile, 0x3D0);

struct ParameterFiles {
    enum Index : u32
    {
        FILE_ENVIRONMENT = 0,        // Environment/EnvironmentParameter.bin
        FILE_LAMP_COLOR = 1,         // Environment/LampColor.bin
        FILE_FIREWORKS_COLOR = 2,    // Environment/FireworksColor.bin
        FILE_BADGE = 3,              // Badge/BadgeParameter.bin
        FILE_TOUR_MEDAL = 4,         // Tour/TourMedalTbl.bin
        FILE_TOUR_DETAIL = 5,        // Tour/TourDetailTbl.bin
        FILE_SPOT_LIGHT_COLOR = 6,   // Club444/SpotLightColorTbl.bin
        FILE_SPOT_LIGHT_PATTERN = 7, // Club444/SpotLightColorPaternTbl.bin
        FILE_NUM = 8,
    };

    /* 0x0000 */ u8* data[FILE_NUM];
    /* 0x0020 */ sead::FileDevice* devices[FILE_NUM];
};
ASSERT_SIZE(ParameterFiles, 0x40);

extern ParameterFiles g_ParameterFiles;
// the heap of the files (nothing sets it: the files go to the current heap)
extern sead::Heap* g_pParameterFileHeap;

// the files that are not loaded yet are loaded (the code calls it through the veneer 0x00304FB0)
void LoadParameterFiles(); // 0x0061602C
// the data of the files (NULL before LoadParameterFiles)
const BadgeParameterFile* GetBadgeParameterFile(); // 0x006163AC
const void* GetTourMedalFile(); // 0x0061638C
const void* GetTourDetailFile(); // 0x0061639C
const void* GetSpotLightColorFile(); // 0x006163BC
const void* GetSpotLightPatternFile(); // 0x006163EC

// the value of the badge (SvBadgeValue) of the current player reaches the threshold of its next level (false at the
// gold level 3 or for an index of 24 or more)
bool IsBadgeLevelReached(const SvPlayerBadges* badges, u8 index); // 0x007168FC

// (name is ours) bit 0 of SvPlayer::hasTpcPic (the TPC picture is valid) is set
void SetTpcPictureValid(u32* hasTpcPic); // 0x006148C4

// (name is ours; the 16 characters of the code of SvStorageDataUnk153FCCA8::Set, also 0x002B87A8) all 16 characters
// are letters or digits
bool IsAlphanumeric16(const char* text); // 0x0075EC5C

// (the two tables behind GetStructureFootprint; meaning unknown, no callers in code.bin found: 27 / 1 for 252 or more)
u8 Func5CAD1C(u32 structure); // 0x005CAD1C
s8 Func5CAD34(u32 structure); // 0x005CAD34

namespace item {
struct ParamItemEntry;
}
// (a copy of an inline function of the item parameters, in src/Other/dDayHelpers2.cpp) Func749394 and the type of
// Func7493C4 is at most 2
bool Func749310(const item::ParamItemEntry* entry); // 0x00749310

struct SvReTailShop;
struct SvFgName;
// the item is a premium item of Re-Tail (one of the active premiumItems has its kind or its name; Func76A6D0 doubles
// the price then)
bool IsReTailPremiumItem(const SvReTailShop* shop, const SvFgName* item); // 0x00718644 (name is ours)
// (names are ours; only called by the CRO modules) the number of the counted premium items; the first slot with the
// sold-out sign; the kind of a premium item matched by its kind (KIND_END else); the slots without the sold-out sign;
// a premium item matched by its name (s_Empty else); a premium item matches by its kind; the price of a slot
// (GetReTailPremiumItemNum 0x007189CC is an inline function of src/Other/dDayHelpers2.cpp)
s32 FindReTailSoldOutSlot(const SvReTailShop* shop); // 0x0071888C
u32 GetReTailPremiumItemKind(const SvReTailShop* shop, s32 index); // 0x00718A30
s32 CountReTailItems(const SvReTailShop* shop); // 0x00718B60
SvFgName GetReTailPremiumNameItem(const SvReTailShop* shop, s32 index); // 0x00718BA0
bool IsReTailPremiumKindItem(const SvReTailShop* shop, s32 index); // 0x00718CE4
u32 GetReTailItemPrice(const SvReTailShop* shop, u32 slot); // 0x00718DA4
// (only called by the CRO modules; meaning of the values unknown) 97, 14..16, 20 or -1 by the hour and the ordinances
s32 Func7188D4(); // 0x007188D4

namespace stage {
enum Name : u8;
}
// the museum room in which the item is shown (stage::NAME_MUSEUM_FISH_0..NAME_MUSEUM_PICTURE_1; NAME_NONE for others)
stage::Name GetMuseumRoomOfItem(const SvFgName* item); // 0x0076CCA0 (name is ours)
