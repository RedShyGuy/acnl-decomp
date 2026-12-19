#include "Sv/dSvTown.h"

#include "event/event_Api.h"
#include "Item/item_Api.h"
#include "script/dScriptExtern.h"
#include "Sv/dSvDayChange.h"
#include "time/time_Extern.h"

// The day state of the town data (all names are ours).

// 0x002FD624 (name is ours)
bool SvTownDayInfo::HasFlag(u32 bits) const
{
    return (flags & bits) != 0;
}

// 0x002FF88C (name is ours)
void SvTownDayInfo::SetFlag(u32 bits)
{
    flags |= bits;
}

// 0x002FF89C (name is ours)
void SvTownDayInfo::ClearFlag(u32 bits)
{
    flags &= ~bits;
}

// 0x0052B160 (name is ours)
void SvTownDayInfo::UpdateBunnyDayFlag()
{
    if (event::IsActive(event::EVENT_ID_BUNNY_DAY)) {
        flags |= FLAG_BUNNY_DAY;
    } else {
        flags &= ~FLAG_BUNNY_DAY;
    }
}

// 0x0052B188 (name is ours)
void SvTownDayInfo::AddBytePair(u8 a, u8 b)
{
    if (bytePairNum < BYTE_PAIR_NUM) {
        bytePairNum++;
        bytePairIndex = bytePairNum - 1;
    } else {
        bytePairIndex++;
        if (bytePairIndex >= BYTE_PAIR_NUM) {
            bytePairIndex = 0;
        }
    }
    bytePairs[bytePairIndex][0] = a;
    bytePairs[bytePairIndex][1] = b;
}

// 0x0052B1E0 (name is ours)
void SvTownDayInfo::ClearBytePairs()
{
    bytePairNum = 0;
    bytePairIndex = 0;
}

// 0x0052B1F0 (name is ours)
void SvTownDayInfo::AddDayPlayed()
{
    if (daysPlayed < DAYS_PLAYED_MAX) {
        daysPlayed++;
    }
}

// 0x0052B20C (name is ours)
void SvTownDayInfo::SetupNewTown()
{
    time::SvTimeClear(&savedTime);
    bytePairNum = 0;
    bytePairIndex = 0;
    flags = 0;
    unk_0xE = 0;
    // (one of the five native fruits)
    townFruit = SvFgName::MakeOfKind(item::KIND_FRUIT, GetRandom(5));
    PlaceNewTownFruitTrees();
}

// 0x0052B260 (name is ours)
void SvTownDayInfo::Clear()
{
    time::SvTimeClear(&savedTime);
    bytePairNum = 0;
    bytePairIndex = 0;
    flags = 0;
    unk_0xE = 0;
}
