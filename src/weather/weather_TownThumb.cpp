// The Thumb part of the weather: the patterns of the town in the save data (SvTownWeather; names are ours).
#include "weather/weather_Api.h"

#include "netgame/netgame_Api.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvTown.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"

// 0x00118A7C
void SvTownWeather::Init()
{
    time::SvTimeClear(&lastUpdate);
    Update();
}

// 0x00118A8C
void SvTownWeather::Clear()
{
    time::SvTimeClear(&lastUpdate);
    cumulusHour = -1;
    todayPattern = weather::PATTERN_NUM;
    tomorrowPattern = weather::PATTERN_NUM;
}

// 0x00118AAC
bool SvTownWeather::Update()
{
    if (time::SvTimeIsValid(&lastUpdate) && Func75A6C8(&lastUpdate, 1)) {
        return false;
    }
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return false;
    }

    // today follows the saved tomorrow only if the last update was yesterday
    bool isNewToday = true;
    if (time::SvTimeIsValid(&lastUpdate)) {
        nn::fnd::DateTimeParameters last = time::SvTimeToParameters(&lastUpdate);
        time::Func308EF0(&last);
        nn::fnd::DateTimeParameters today = *time::GetCurrentDate();
        time::Func308EF0(&today);
        if (time::Func2FD4D8(&today, &last, true) == 1) {
            isNewToday = false;
        }
    }
    time::SvTimeSetNow(&lastUpdate);

    nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&lastUpdate);
    todayPattern = isNewToday ? weather::ChoosePattern(date) : tomorrowPattern;
    Func312848(&date, 1, 0, 0, 0);
    tomorrowPattern = weather::ChoosePattern(date);

    if (todayPattern > weather::PATTERN_CUMULUS_LAST) {
        cumulusHour = -1;
    } else {
        const nn::fnd::DateTimeParameters now = time::SvTimeToParameters(&lastUpdate);
        cumulusHour = weather::CalcCumulusHour(now, false);
    }
    return true;
}
