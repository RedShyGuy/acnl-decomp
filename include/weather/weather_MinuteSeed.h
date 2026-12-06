#pragma once

#include "decomp.h"
#include "nn/fnd/fnd_DateTime.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "time/time_Api.h"

namespace weather {
// (inline; name is ours) the seed of the random numbers of the current minute: the date of the game day (it starts at
// 6:00), the hour and minute and the town id (the thunder of BsThunderMgr and the shooting stars of BsShootingStarMgr)
inline u32 GetMinuteSeed()
{
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    Func312848(&date, 0, -6, 0, 0);
    const u16 townId = GetGardenPlus()->data.townData.townData1.tid;
    return ((((date.year << 9) + (date.month << 5) + date.day) << 8) + (date.hour << 16) + (date.minute << 8)) + townId;
}
} // namespace weather
