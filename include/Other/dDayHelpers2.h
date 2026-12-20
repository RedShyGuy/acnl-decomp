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
    // the message numbers of the levels 1..3 (SvPlayerBadges::GetMessage)
    /* 0x000C */ u32 messages[3];
    // the number of the hole pane (P_hole_NN) and of the icon textures (bdg_NN) of the levels 1..3
    // (SvPlayerBadges::GetPane: level 0..3)
    /* 0x0018 */ u32 panes[4];
};
ASSERT_SIZE(BadgeParameterEntry, 0x28);

struct BadgeParameterFile {
    static const u32 BADGE_NUM = 24;

    /* 0x0000 */ u32 unk_0x0[4];
    /* 0x0010 */ BadgeParameterEntry entries[BADGE_NUM];
};
ASSERT_SIZE(BadgeParameterFile, 0x3D0);

// an entry of Tour/TourDetailTbl.bin, one for each tour 0..63 (TourData::Params::Setup and the Setup* of the types;
// names are ours)
struct TourDetailEntry {
    /* 0x0000 */ u32 unk_0x0;
    /* 0x0004 */ s16 type;    // isfactory::TourType (GetTourType)
    /* 0x0006 */ u16 unk_0x6; // (100 in all entries)
    /* 0x0008 */ u8 minutes;  // the time of the tour (TourData::m_Unknown1E)
    /* 0x0009 */ u8 unk_0x9;  // a value of the type, below 3 (the Setup* of the types: the flower picking mode, the
                              // number of insects/fish per player, the Bells)
    /* 0x000A */ u8 unk_0xA[2];
    /* 0x000C */ u8 mode;     // TourData::m_Unknown1D of the fishing and the insect tours
    /* 0x000D */ u8 unk_0xD[5];
    /* 0x0012 */ u16 medalLevel; // the column of Tour/TourMedalTbl.bin (0..4; grows with the difficulty unk_0x9; read as a
                                 // byte by TourData::Params::GetMedalLevel)
};
ASSERT_SIZE(TourDetailEntry, 0x14);

// Tour/TourDetailTbl.bin (names are ours)
struct TourDetailFile {
    /* 0x0000 */ u32 unk_0x0[4];
    /* 0x0010 */ TourDetailEntry entries[64];
};
ASSERT_SIZE(TourDetailFile, 0x510);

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
// Tour/TourMedalTbl.bin (names are ours): the medals of a tour by TourDetailEntry::medalLevel
struct TourMedalFile {
    /* 0x00 */ u8 unk_0x0[16];          // (u32 3000, 1000, 0, 0; not read by the tour code)
    /* 0x10 */ s8 gradeMedals[5][5];    // [TourResult::GRADE_MAX - grade][medalLevel] (TourResult::GetGradeMedals)
    /* 0x29 */ s8 rankMedals[4][5];     // [4 - players of the tour + position][medalLevel] (TourResult::GetRankMedals)
    /* 0x3D */ s8 bonusMedals[12];      // by isfactory::TourType, added for a grade above GRADE_NONE
};
ASSERT_SIZE(TourMedalFile, 0x49);

const TourMedalFile* GetTourMedalFile(); // 0x0061638C
const TourDetailFile* GetTourDetailFile(); // 0x0061639C
const void* GetSpotLightColorFile(); // 0x006163BC
const void* GetSpotLightPatternFile(); // 0x006163EC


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
// (only called by the CRO modules; meaning of the values unknown) 97, 14..16, 20 or -1 by the hour and the ordinances
s32 Func7188D4(); // 0x007188D4

namespace stage {
enum Name : u8;
}
