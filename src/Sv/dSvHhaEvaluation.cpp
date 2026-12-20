#include "Sv/dSvPlayer.h"

// The evaluation of the house of a player by the Happy Home Academy (SvPlayer::hhaHouse; the code 0x001DF52C..
// 0x001DF82C and the copy 0x0070FA0C; all names are ours).

// 0x001DF52C (name is ours)
void SvHhaEvaluation::SetNecessitySeriesFlag()
{
    houseUnk15 |= 4;
}

// 0x001DF53C (name is ours)
void SvHhaEvaluation::SetDeductionFlag()
{
    houseUnk15 |= 1;
}

// 0x001DF54C (name is ours)
void SvHhaEvaluation::ResetResult()
{
    houseUnk0 = 1;
    houseUnk1 = 0;
    houseUnk2 = 0;
    houseUnk3 = 0;
    houseUnk5 = 0;
    houseUnk7 = 5;
    houseUnk8 = 5;
    houseUnk9 = 0;
    hhaItem1 = SvFgName::NAME_EMPTY;
    hhaItem2 = SvFgName::NAME_EMPTY;
    hhaItem3 = SvFgName::NAME_EMPTY;
    hhaItem4 = SvFgName::NAME_EMPTY;
    hhaItem5 = SvFgName::NAME_EMPTY;
    hhaItem7 = SvFgName::NAME_EMPTY;
    itemExterior = SvFgName::NAME_EMPTY;
    itemInterior = SvFgName::NAME_EMPTY;
    houseExteriorObeyingTheme = 0;
    houseInteriorObeyingTheme = 0;
    whichFloorWasImpressive = 0;
    houseUnk14 = 0;
    houseUnk15 = 0;
    futureAdvice = 0;
}

// 0x001DF5BC (name is ours)
void SvHhaEvaluation::SetNecessitiesFlag()
{
    houseUnk15 |= 2;
}

// 0x001DF5CC (name is ours)
void SvHhaEvaluation::SetHouseUnk10(u8 value)
{
    houseUnk10 = value;
}

// 0x001DF5D4 (name is ours)
void SvHhaEvaluation::SetHhaItem1(u16 item)
{
    hhaItem1 = item;
}

// 0x001DF5DC (name is ours)
void SvHhaEvaluation::Reset()
{
    ResetEvaluation();
    hhaAwardsUnlocked = 0;
    hhaAwardsReceived = 0;
    goldExteriorsUnlocked = 0;
    goldExteriorsApplied = 0;
}

// 0x001DF66C (name is ours)
void SvHhaEvaluation::Clear()
{
    ResetEvaluation();
    hhaAwardsUnlocked = 0;
    hhaAwardsReceived = 0;
    goldExteriorsUnlocked = 0;
    goldExteriorsApplied = 0;
}

// 0x001DF6FC (name is ours)
void SvHhaEvaluation::ClearTheme()
{
    currentHouseTheme = THEME_NONE;
}

// 0x001DF708 (name is ours)
void SvHhaEvaluation::SetHousePoints(u32 points)
{
    hhaHousePoints = points;
    evaluationType |= 1;
    if (HasTheme()) {
        evaluationType |= 2;
        u8 level = 0;
        for (u32 i = GOLD_EXTERIOR_NUM; i != 0; i--) {
            if (s_GoldExteriorPoints[i] <= points) {
                level = i;
                break;
            }
        }
        if (goldExteriorsUnlocked < level) {
            goldExteriorsUnlocked = level;
        }
    } else {
        evaluationType &= ~2;
        u8 level = 0;
        for (u32 i = AWARD_NUM; i != 0; i--) {
            if (s_AwardPoints[i] <= points) {
                level = i;
                break;
            }
        }
        if (hhaAwardsUnlocked < level) {
            hhaAwardsUnlocked = level;
        }
    }
}

// 0x001DF7B0 (name is ours)
void SvHhaEvaluation::ResetEvaluation()
{
    currentHouseTheme = THEME_NONE;
    hhaHousePoints = 0;
    evaluationType = 0;
    ResetResult();
}

// 0x0070FA0C (name is ours)
bool SvHhaEvaluation::HasTheme() const
{
    return currentHouseTheme < THEME_NONE;
}

// 0x001DFA80
SvMannequin::SvMannequin()
{
    hat = SvFgName::s_Empty;
    accessory = SvFgName::s_Empty;
    topWear = SvFgName::s_Empty;
    bottomWear = SvFgName::s_Empty;
    socks = SvFgName::s_Empty;
    shoes = SvFgName::s_Empty;
}

// 0x0070F9E0 (name is ours)
bool SvHhaEvaluation::HasNecessitySeriesFlag() const
{
    return (houseUnk15 & 4) != 0;
}

// 0x0070F9F0 (name is ours)
bool SvHhaEvaluation::HasDeductionFlag() const
{
    return (houseUnk15 & 1) != 0;
}

// 0x0070F9FC (name is ours)
bool SvHhaEvaluation::HasNecessitiesFlag() const
{
    return (houseUnk15 & 2) != 0;
}
