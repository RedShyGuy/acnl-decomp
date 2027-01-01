#include "Sv/dSvHolder.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvModelHouseData.h"

// The houses of the Happy Home Showcase (exhibition.dat): copies of header inline functions in the shared area (all
// names are ours).

// 0x00720900 (name is ours)
bool ModelHouseData::IsOwnPlayerBit0Set() const
{
    return IsPlayerBit0Set(SvGetPlayerSaveNo());
}

// 0x00720930 (name is ours)
bool ModelHouseData::IsFavoriteMarked() const
{
    return (flags & 4) >> 2;
}

// 0x00720948 (name is ours)
bool ModelHouseData::IsPlayerBit2Set(u32 saveNo) const
{
    if (saveNo >= 4) {
        return false;
    }
    return (playerFlags[saveNo] & 4) >> 2;
}

// 0x00720970 (name is ours)
bool ModelHouseData::IsFavoriteOfOwnPlayer() const
{
    return SvGetPlayerSaveNo() == favoritePlayer;
}

// 0x0072099C (name is ours)
bool ModelHouseData::IsPlayerBit3Set(u32 saveNo) const
{
    if (saveNo >= 4) {
        return false;
    }
    return (playerFlags[saveNo] & 8) >> 3;
}

// 0x007209EC (name is ours)
bool ModelHouseData::IsOwnPlayerBit1Set() const
{
    return IsPlayerBit1Set(SvGetPlayerSaveNo());
}

// 0x0071E198 (name is ours)
bool SvExhibitionSection::IsAnyOwnPlayerBit1Set() const
{
    for (u32 i = 0; i < HOUSE_NUM; i++) {
        if (houses[i].IsOwnPlayerBit1Set()) {
            return true;
        }
    }
    return false;
}

// 0x0071E1E0 (name is ours)
bool SvExhibitionSection::IsAnyPlayerBit3Set(u32 saveNo) const
{
    for (u32 i = 0; i < HOUSE_NUM; i++) {
        if (houses[i].IsPlayerBit3Set(saveNo)) {
            return true;
        }
    }
    return false;
}

// 0x0071E230 (name is ours)
u32 SvExhibitionSection::CountFree() const
{
    u32 count = 0;
    for (u32 i = 0; i < HOUSE_NUM; i++) {
        if (!houses[i].HasHouse()) {
            count++;
        }
    }
    return count;
}

// 0x0071E270 (name is ours)
s32 SvExhibitionSection::FindFree() const
{
    for (s32 i = 0; i < static_cast<s32>(HOUSE_NUM); i++) {
        if (!houses[i].HasHouse()) {
            return i;
        }
    }
    return -1;
}

// 0x0071E2B0 (name is ours)
bool SvExhibitionSection::IsAnyPlayerBit2Set(u32 saveNo) const
{
    for (u32 i = 0; i < HOUSE_NUM; i++) {
        if (houses[i].IsPlayerBit2Set(saveNo)) {
            return true;
        }
    }
    return false;
}

// 0x0071E300 (name is ours)
const ModelHouseData* SvExhibitionSection::GetHouse(u32 index) const
{
    if (index < HOUSE_NUM) {
        return &houses[index];
    }
    return houses;
}

// 0x0071E31C (name is ours)
s32 SvExhibition::PickSectionWithFree() const
{
    const u32 free1 = sections[1].CountFree();
    const u32 free2 = sections[2].CountFree();
    const u32 free0 = sections[0].CountFree();
    u32 limit = SvExhibitionSection::HOUSE_NUM;
    do {
        limit -= 4;
        if (free1 > limit) {
            return 1;
        }
        if (free2 > limit) {
            return 2;
        }
        if (free0 > limit) {
            return 0;
        }
    } while (limit != 0);
    return -1;
}

// 0x0071E39C (name is ours)
bool SvExhibition::IsAnyOwnPlayerBit3Set() const
{
    const u32 saveNo = SvGetPlayerSaveNo();
    if (saveNo < 4) {
        for (u32 i = 0; i < SECTION_NUM; i++) {
            if (sections[i].IsAnyPlayerBit3Set(saveNo)) {
                return true;
            }
        }
    }
    return false;
}

// 0x0071E404 (name is ours)
bool SvExhibition::IsAnyOwnPlayerBit2Set() const
{
    const u32 saveNo = SvGetPlayerSaveNo();
    if (saveNo < 4) {
        for (u32 i = 0; i < SECTION_NUM; i++) {
            if (sections[i].IsAnyPlayerBit2Set(saveNo)) {
                return true;
            }
        }
    }
    return false;
}

// 0x0071E484 (name is ours)
const SvExhibitionSection* SvExhibition::GetSection(u8 section) const
{
    if (section >= SECTION_NUM) {
        return &sections[0];
    }
    return &sections[section];
}

// 0x0071E4BC
bool SvExhibition::IsChecksumValid(bool isLogged) const
{
    (void)isLogged;
    const u32 calculated = SvCalcChecksum(&checksum + 1, sizeof(*this) - sizeof(checksum));
    return checksum == calculated;
}
