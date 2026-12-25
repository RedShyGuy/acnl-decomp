// The weather of the game (the save data part is Thumb code in weather_TownThumb.cpp; all names are ours).
#include "weather/weather_Api.h"

#include "Bs/dBsWeatherPaper.h"
#include "Bs/dBsWeatherSakura.h"
#include "Bs/dBsWeatherSnow.h"
#include "event/event_Api.h"
#include "event/event_Extern.h"
#include "fgobj/fgobj_Extern.h"
#include "field/field_Extern.h"
#include "math/dRandom.h"
#include "netgame/netgame_Api.h"
#include "Other/dTourData.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"

namespace weather {
namespace {
// the parts of the year for ChoosePattern: up to the date lastDate (month << 8 | day) the weights weightsIndex
struct PatternWeightRange
{
    u8 weightsIndex;
    s16 lastDate;
};
const s32 PATTERN_WEIGHT_RANGE_NUM = 19;
const s32 PATTERN_WEIGHTS_NUM = 18;
// the weights add up to this (percent)
const f32 PATTERN_WEIGHT_TOTAL = 100.0f;

inline s16 MAKE_MONTH_DAY(s32 month, s32 day)
{
    return static_cast<s16>((month << 8) | day);
}

// the patterns of the island by the day
// 0x0089606C
const u8 s_IslandPatterns[3] = {4, 21, 33};

// 0x00896070
const PatternWeightRange s_PatternWeightRanges[PATTERN_WEIGHT_RANGE_NUM] = {
    {15, MAKE_MONTH_DAY(1, 4)},
    {16, MAKE_MONTH_DAY(2, 23)},
    {17, MAKE_MONTH_DAY(2, 24)},
    {0, MAKE_MONTH_DAY(3, 31)},
    {1, MAKE_MONTH_DAY(4, 10)},
    {2, MAKE_MONTH_DAY(6, 15)},
    {3, MAKE_MONTH_DAY(7, 5)},
    {4, MAKE_MONTH_DAY(7, 31)},
    {5, MAKE_MONTH_DAY(8, 31)},
    {6, MAKE_MONTH_DAY(9, 15)},
    {7, MAKE_MONTH_DAY(9, 30)},
    {8, MAKE_MONTH_DAY(11, 14)},
    {9, MAKE_MONTH_DAY(11, 24)},
    {10, MAKE_MONTH_DAY(11, 25)},
    {11, MAKE_MONTH_DAY(12, 9)},
    {12, MAKE_MONTH_DAY(12, 10)},
    {13, MAKE_MONTH_DAY(12, 23)},
    {14, MAKE_MONTH_DAY(12, 30)},
    {15, MAKE_MONTH_DAY(12, 31)},
};

// the values and colors of the weathers for the environment (see the header)
// 0x008960BC
const f32 s_Values8960BC[WEATHER_NUM] = {0.0f, 0.0001f, 0.0005f, 0.0005f, 0.0005f, 0.0005f, 0.0005f};
// 0x008960D8
const f32 s_Values8960D8[WEATHER_NUM] = {0.0f, 0.0005f, 0.0008f, 0.0008f, 0.001f, 0.0008f, 0.001f};
// 0x008960F4
const f32 s_Values8960F4[WEATHER_NUM] = {1.0f, 1.0f, 1.0f, 2.0f, 1.5f, 2.0f, 1.5f};
// 0x00896110
const f32 s_Values896110[WEATHER_NUM] = {0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f};
// 0x0089612C
const f32 s_Values89612C[WEATHER_NUM] = {0.0f, 0.2f, 0.4f, 1.0f, 1.0f, 1.0f, 1.0f};
// 0x00896148
const f32 s_Values896148[WEATHER_NUM] = {0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f};
// 0x00896164
const f32 s_Values896164[WEATHER_NUM] = {1.0f, 0.4f, 0.1f, 0.0f, 0.0f, 0.0f, 0.0f};
// 0x00896180
const f32 s_Values896180[WEATHER_NUM] = {1.3f, 1.2f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f};

// 0x0089619C
const sead::Color4f s_Colors89619C[WEATHER_NUM] = {
    sead::Color4f(0.6f, 0.65f, 0.56f, 1.0f),
    sead::Color4f(0.53f, 0.52f, 0.46f, 1.0f),
    sead::Color4f(1.0f, 1.0f, 0.6f, 1.0f),
    sead::Color4f(1.0f, 1.0f, 0.6f, 1.0f),
    sead::Color4f(1.0f, 1.0f, 0.6f, 1.0f),
    sead::Color4f(1.0f, 1.0f, 0.6f, 1.0f),
    sead::Color4f(1.0f, 1.0f, 0.6f, 1.0f),
};
// 0x0089620C
const sead::Color4f s_Colors89620C[WEATHER_NUM] = {
    sead::Color4f(0.5f, 0.57f, 0.5f, 1.0f),
    sead::Color4f(0.44f, 0.44f, 0.33f, 1.0f),
    sead::Color4f(0.57f, 0.5f, 0.3f, 1.0f),
    sead::Color4f(0.57f, 0.5f, 0.3f, 1.0f),
    sead::Color4f(0.57f, 0.5f, 0.3f, 1.0f),
    sead::Color4f(0.57f, 0.5f, 0.3f, 1.0f),
    sead::Color4f(0.57f, 0.5f, 0.3f, 1.0f),
};
// 0x0089627C
const sead::Color4f s_Colors89627C[WEATHER_NUM] = {
    sead::Color4f(1.0f, 1.0f, 0.74f, 0.7f),
    sead::Color4f(1.0f, 1.0f, 0.74f, 0.6f),
    sead::Color4f(1.0f, 1.0f, 0.3f, 0.4f),
    sead::Color4f(1.0f, 1.0f, 0.3f, 0.4f),
    sead::Color4f(1.0f, 1.0f, 0.3f, 0.4f),
    sead::Color4f(1.0f, 1.0f, 0.3f, 0.4f),
    sead::Color4f(1.0f, 1.0f, 0.3f, 0.4f),
};

// the hourly weathers of the patterns from 6:00 on
// 0x008962EC
const u8 s_PatternData[PATTERN_NUM][PATTERN_HOUR_NUM] = {
    {0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 0
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0}, // 1
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1}, // 2
    {1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}, // 3
    {1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1}, // 4
    {1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, // 5
    {2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, // 6
    {2, 2, 2, 2, 1, 1, 2, 2, 2, 1, 1, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 2, 2, 2}, // 7
    {2, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 2, 2, 2, 2, 2}, // 8
    {2, 2, 3, 3, 3, 2, 2, 2, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2}, // 9
    {3, 2, 2, 1, 2, 3, 3, 3, 3, 3, 3, 2, 2, 2, 3, 3, 3, 2, 2, 2, 2, 3, 3, 3}, // 10
    {3, 3, 3, 2, 2, 3, 3, 2, 2, 2, 3, 3, 3, 3, 3, 2, 2, 2, 2, 3, 3, 3, 3, 3}, // 11
    {3, 3, 3, 3, 3, 2, 3, 3, 3, 2, 3, 3, 3, 3, 3, 3, 3, 3, 2, 2, 3, 3, 3, 3}, // 12
    {3, 3, 3, 4, 4, 3, 3, 4, 4, 4, 4, 3, 3, 3, 3, 3, 2, 2, 3, 3, 3, 3, 3, 3}, // 13
    {3, 4, 4, 4, 4, 4, 4, 4, 4, 3, 3, 4, 4, 4, 4, 4, 4, 3, 3, 3, 4, 4, 4, 3}, // 14
    {4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 3, 3, 3, 2, 2, 3, 3, 3, 4, 4}, // 15
    {2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3}, // 16
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2}, // 17
    {0, 0, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 2, 2, 2, 2}, // 18
    {3, 3, 3, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 2}, // 19
    {3, 2, 2, 2, 2, 2, 3, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, // 20
    {2, 2, 3, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0}, // 21
    {1, 0, 0, 0, 0, 0, 1, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, // 22
    {0, 0, 0, 0, 1, 1, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, // 23
    {0, 0, 0, 0, 0, 0, 0, 1, 1, 4, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0}, // 24
    {1, 1, 0, 0, 0, 1, 1, 1, 4, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, // 25
    {2, 2, 1, 2, 2, 2, 3, 3, 3, 4, 4, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3}, // 26
    {2, 2, 2, 2, 3, 3, 3, 2, 2, 2, 3, 3, 3, 3, 3, 2, 3, 3, 3, 3, 3, 3, 2, 2}, // 27
    {2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 4, 3}, // 28
    {3, 3, 2, 2, 2, 3, 3, 2, 2, 2, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2}, // 29
    {3, 3, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2, 2, 2, 1, 1, 2, 2, 2, 2, 2, 2}, // 30
    {4, 4, 3, 3, 3, 2, 2, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 2, 2, 2, 2}, // 31
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0}, // 32
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1}, // 33
    {1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}, // 34
    {2, 2, 2, 2, 1, 1, 2, 2, 2, 1, 1, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 2, 2, 2}, // 35
    {2, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 2, 2, 2, 2, 2}, // 36
    {2, 2, 3, 3, 3, 2, 2, 2, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2}, // 37
    {1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1}, // 38
    {1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, // 39
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 40
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 41
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 42
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 43
    {1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1}, // 44
    {1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, // 45
    {2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2}, // 46
    {2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2}, // 47
    {2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2}, // 48
    {2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2}, // 49
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 50
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 51
};

// the weights (percent) of the patterns in the parts of the year
// 0x008967CC
const u8 s_PatternWeightData[PATTERN_WEIGHTS_NUM][PATTERN_NUM] = {
    {4, 9, 9, 9, 8, 8, 10, 2, 2, 2, 2, 2, 2, 0, 0, 0, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 1, 1, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0}, // 0
    {0, 25, 25, 25, 25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 1
    {1, 9, 9, 9, 8, 8, 10, 5, 5, 5, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0}, // 2
    {0, 0, 0, 0, 0, 5, 5, 7, 7, 7, 10, 10, 10, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 3
    {2, 11, 11, 11, 10, 4, 5, 1, 2, 2, 0, 0, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 5, 5, 3, 3, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0}, // 4
    {2, 11, 11, 11, 9, 5, 6, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 8, 8, 5, 5, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0}, // 5
    {3, 6, 6, 6, 6, 3, 3, 0, 0, 0, 0, 0, 0, 5, 5, 5, 0, 0, 0, 0, 0, 0, 8, 8, 15, 15, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 6
    {3, 11, 11, 11, 10, 4, 6, 2, 2, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 2, 2, 2, 4, 4, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0}, // 7
    {2, 13, 13, 13, 11, 6, 8, 2, 2, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0}, // 8
    {2, 13, 13, 13, 12, 9, 10, 2, 2, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 1, 1, 0, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0}, // 9
    {2, 11, 11, 12, 11, 10, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 10, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 10
    {2, 9, 9, 9, 7, 7, 8, 2, 2, 2, 3, 3, 3, 0, 0, 0, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0}, // 11
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 30, 40, 30, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 12
    {3, 5, 5, 6, 5, 5, 5, 2, 2, 2, 5, 5, 5, 3, 3, 3, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 13
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 10, 10, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 10, 10, 10, 10, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 14
    {4, 19, 20, 18, 17, 7, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0}, // 15
    {4, 12, 12, 12, 12, 4, 4, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // 16
    {2, 11, 11, 11, 9, 9, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 10, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0}, // 17
};

// 0x00896B74
const Forecast s_Forecasts[PATTERN_NUM] = {
    FORECAST_FINE, FORECAST_FINE, FORECAST_FINE, FORECAST_FINE,
    FORECAST_FINE, FORECAST_FINE, FORECAST_FINE, FORECAST_CLOUDY,
    FORECAST_CLOUDY, FORECAST_CLOUDY, FORECAST_RAIN, FORECAST_RAIN,
    FORECAST_RAIN, FORECAST_RAIN, FORECAST_RAIN, FORECAST_RAIN,
    FORECAST_FINE_CLOUDY, FORECAST_FINE_CLOUDY, FORECAST_FINE_CLOUDY, FORECAST_CLOUDY_FINE,
    FORECAST_CLOUDY_FINE, FORECAST_CLOUDY_FINE, FORECAST_FINE_RAIN, FORECAST_FINE_RAIN,
    FORECAST_FINE_RAIN, FORECAST_FINE_RAIN, FORECAST_CLOUDY_RAIN, FORECAST_CLOUDY_RAIN,
    FORECAST_CLOUDY_RAIN, FORECAST_RAIN_CLOUDY, FORECAST_RAIN_CLOUDY, FORECAST_RAIN_CLOUDY,
    FORECAST_FINE, FORECAST_FINE, FORECAST_FINE, FORECAST_CLOUDY,
    FORECAST_CLOUDY, FORECAST_CLOUDY, FORECAST_FINE, FORECAST_FINE,
    FORECAST_FINE, FORECAST_FINE, FORECAST_FINE, FORECAST_FINE,
    FORECAST_FINE, FORECAST_FINE, FORECAST_FINE, FORECAST_FINE,
    FORECAST_FINE, FORECAST_FINE, FORECAST_FINE, FORECAST_FINE,
};

// (inline) the stage is on the island (stage::KIND_KOTOBUKI)
inline bool IsIsland()
{
    return stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent());
}

// (inline) the weather of the hour of date in a pattern (the forced weather first; WEATHER_CLEAR for an invalid pattern)
inline u8 GetPatternWeather(u32 pattern, const nn::fnd::DateTimeParameters& date)
{
    if (s_ForcedWeather != WEATHER_NONE) {
        return s_ForcedWeather;
    }
    s32 hour = date.hour - PATTERN_FIRST_HOUR;
    if (hour < 0) {
        hour += PATTERN_HOUR_NUM;
    }
    if (pattern < PATTERN_NUM && hour < PATTERN_HOUR_NUM) {
        return s_Patterns[pattern][hour];
    }
    return WEATHER_CLEAR;
}

// (inline) rain becomes snow
inline u8 ToSnow(u8 weather)
{
    if (weather == WEATHER_RAIN) {
        return WEATHER_SNOW;
    }
    if (weather == WEATHER_HEAVY_RAIN) {
        return WEATHER_HEAVY_SNOW;
    }
    return weather;
}

// (inline) the forecast of a pattern on a date (the snowfall season of the date turns rain into snow)
inline Forecast GetPatternForecast(u32 pattern, const nn::fnd::DateTimeParameters& date)
{
    Forecast forecast = FORECAST_FINE;
    if (pattern < PATTERN_NUM) {
        forecast = s_Forecasts[pattern];
        nn::fnd::DateTimeParameters day = date;
        time::Func308EF0(&day);
        if (!IsIsland() && env::GetSeasonValue(time::GetSeasonPart(day), SEASON_COLUMN_SNOWFALL) == 1) {
            if (forecast == FORECAST_RAIN) {
                forecast = FORECAST_SNOW;
            } else if (forecast == FORECAST_CLOUDY_RAIN) {
                forecast = FORECAST_CLOUDY_SNOW;
            } else if (forecast == FORECAST_RAIN_CLOUDY) {
                forecast = FORECAST_SNOW_CLOUDY;
            }
        }
    }
    return forecast;
}

// (inline) the state of a sky event of today from start for hours
inline SkyEventState GetSkyEventState(nn::fnd::DateTimeParameters& start, s32 hours)
{
    if (time::GetDifference(*time::GetCurrentDate(), start, false) < 0) {
        return SKY_EVENT_BEFORE;
    }
    time::AddHours(&start, hours);
    if (time::GetDifference(*time::GetCurrentDate(), start, false) < 0) {
        return SKY_EVENT_ACTIVE;
    }
    return SKY_EVENT_AFTER;
}

// (inline) the strength of a sky event of an hour: 15 minutes to appear, 45 minutes to go
inline f32 GetHourIntensity(s32 hour)
{
    if (time::GetCurrentDate()->hour != hour) {
        return 0.0f;
    }
    const s32 minute = time::GetCurrentDate()->minute;
    const s32 second = time::GetCurrentDate()->second;
    if (minute < 15) {
        return (minute * 60 + second) * (1.0f / 900);
    }
    return (3600 - minute * 60 - second) * (1.0f / 2700);
}
} // namespace

// 0x0095EFB8
u8 s_ForcedWeather = WEATHER_NONE;
// the patterns (pointers into s_PatternData)
// 0x0095EFBC
const u8* s_Patterns[PATTERN_NUM] = {
    s_PatternData[0], s_PatternData[1], s_PatternData[2], s_PatternData[3],
    s_PatternData[4], s_PatternData[5], s_PatternData[6], s_PatternData[7],
    s_PatternData[8], s_PatternData[9], s_PatternData[10], s_PatternData[11],
    s_PatternData[12], s_PatternData[13], s_PatternData[14], s_PatternData[15],
    s_PatternData[16], s_PatternData[17], s_PatternData[18], s_PatternData[19],
    s_PatternData[20], s_PatternData[21], s_PatternData[22], s_PatternData[23],
    s_PatternData[24], s_PatternData[25], s_PatternData[26], s_PatternData[27],
    s_PatternData[28], s_PatternData[29], s_PatternData[30], s_PatternData[31],
    s_PatternData[32], s_PatternData[33], s_PatternData[34], s_PatternData[35],
    s_PatternData[36], s_PatternData[37], s_PatternData[38], s_PatternData[39],
    s_PatternData[40], s_PatternData[41], s_PatternData[42], s_PatternData[43],
    s_PatternData[44], s_PatternData[45], s_PatternData[46], s_PatternData[47],
    s_PatternData[48], s_PatternData[49], s_PatternData[50], s_PatternData[51],
};
// the weights of the parts of the year (pointers into s_PatternWeightData)
// 0x0095F08C
const u8* s_PatternWeights[PATTERN_WEIGHTS_NUM] = {
    s_PatternWeightData[0], s_PatternWeightData[1], s_PatternWeightData[2], s_PatternWeightData[3],
    s_PatternWeightData[4], s_PatternWeightData[5], s_PatternWeightData[6], s_PatternWeightData[7],
    s_PatternWeightData[8], s_PatternWeightData[9], s_PatternWeightData[10], s_PatternWeightData[11],
    s_PatternWeightData[12], s_PatternWeightData[13], s_PatternWeightData[14], s_PatternWeightData[15],
    s_PatternWeightData[16], s_PatternWeightData[17],
};

// 0x0062FB24
Weather GetWeather(const nn::fnd::DateTimeParameters& date)
{
    if (stage::GetCurrent() == stage::NAME_TRAIN || stage::GetCurrent() == stage::NAME_GARDEN_MANUAL_IMPORT ||
        stage::GetCurrent() == stage::NAME_GARDEN_PLUS_UPDATE) {
        return WEATHER_CLEAR;
    }
    if (s_ForcedWeather != WEATHER_NONE) {
        return static_cast<Weather>(s_ForcedWeather);
    }
    u8 weather = GetPatternWeather(GetPattern(date), date);
    if (!IsIsland() && IsSnowfallSeason()) {
        weather = ToSnow(weather);
    }
    return static_cast<Weather>(weather);
}

// 0x0062FB14 (a nop entry that falls into GetWeather)
Weather GetCurrentWeather()
{
    return GetWeather(*time::GetCurrentDate());
}

// 0x0062FC40
void UpdateTownWeather()
{
    GetGardenData()->townData.weather.Update();
}

// 0x0062FC5C
void FreezeWeather()
{
    if (stage::GetCurrent() == stage::NAME_SEA_RETURN && netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH) {
        return;
    }
    s_ForcedWeather = GetCurrentWeather();
}

// 0x0062FC9C
f32 GetValue896180(Weather weather)
{
    if (weather >= WEATHER_NUM) {
        weather = WEATHER_CLEAR;
    }
    return s_Values896180[weather];
}

// 0x0062FCB8
f32 GetValue896148(Weather weather)
{
    if (weather >= WEATHER_NUM) {
        weather = WEATHER_CLEAR;
    }
    return s_Values896148[weather];
}

// 0x0062FCD4
f32 GetValue896110(Weather weather)
{
    if (weather >= WEATHER_NUM) {
        weather = WEATHER_CLEAR;
    }
    return s_Values896110[weather];
}

// 0x0062FCF0
bool IsWeatherForced()
{
    return s_ForcedWeather != WEATHER_NONE;
}

// 0x0062FD0C
void ClearForcedWeather()
{
    s_ForcedWeather = WEATHER_NONE;
}

// 0x0062FD20
f32 GetAuroraIntensity()
{
    s8 hour = 0;
    s8 minute = 0;
    if (GetAuroraStartTime(&hour, &minute)) {
        const s32 second = time::GetCurrentDate()->second;
        const s32 nowMinute = time::GetCurrentDate()->minute;
        const s32 nowHour = time::GetCurrentDate()->hour;
        const s32 elapsed = ((nowHour * 60 + nowMinute) * 60 + second) - (hour * 3600 + minute * 60);
        if (elapsed >= 0) {
            if (elapsed < 300) {
                return elapsed * (1.0f / 300);
            }
            if (elapsed < 3300) {
                return 1.0f;
            }
            if (elapsed < 3600) {
                return (3600 - elapsed) * (1.0f / 300);
            }
        }
    }
    return 0.0f;
}

// 0x0062FE04
Weather GetWeatherAt(s64 time)
{
    const nn::fnd::DateTimeParameters date = time::ToParameters(time);
    if (s_ForcedWeather != WEATHER_NONE) {
        return static_cast<Weather>(s_ForcedWeather);
    }
    u8 weather = GetPatternWeather(GetTownPattern(date), date);
    if (IsSnowfallSeason()) {
        weather = ToSnow(weather);
    }
    return static_cast<Weather>(weather);
}

// 0x0062FEC8
Weather GetNextHourWeather()
{
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    time::AddHours(&date, 1);
    return GetWeather(date);
}

// 0x0062FF00
Weather GetPrevHourWeather()
{
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    time::AddHours(&date, -1);
    return GetWeather(date);
}

// 0x0062FF38
Weather GetIslandWeather(const nn::fnd::DateTimeParameters& date)
{
    return static_cast<Weather>(GetPatternWeather(GetIslandPattern(date), date));
}

// 0x0062FF90
Weather GetIslandWeatherAt(s64 time)
{
    const nn::fnd::DateTimeParameters date = time::ToParameters(time);
    return static_cast<Weather>(GetPatternWeather(GetIslandPattern(date), date));
}

// 0x00630000
f32 GetValue89612C(Weather weather)
{
    if (weather >= WEATHER_NUM) {
        weather = WEATHER_CLEAR;
    }
    return s_Values89612C[weather];
}

// 0x0063001C
f32 GetRainbowIntensity()
{
    return GetHourIntensity(GetRainbowHour());
}

// 0x0063009C
bool IsDoubleRainbow()
{
    nn::fnd::DateTimeParameters date;
    time::Func3004A8(&date);
    // (the day and the month are swapped in the seed compared with ChoosePattern)
    math::Random random((((date.year << 9) + (date.day << 6) + date.month) << 16) +
                        GetGardenPlus()->data.townData.townData1.tid);
    return static_cast<s32>(random.GetF32() * 2.0f) != 0;
}

// 0x00630114
f32 GetValue8960F4(Weather weather)
{
    if (weather >= WEATHER_NUM) {
        weather = WEATHER_CLEAR;
    }
    return s_Values8960F4[weather];
}

// 0x00630130
Forecast GetForecast(const nn::fnd::DateTimeParameters& date)
{
    return GetPatternForecast(GetPattern(date), date);
}

// 0x00630200
bool IsSnowCoverSeasonPart(u8 part)
{
    return !IsIsland() && env::GetSeasonValue(part, SEASON_COLUMN_GROUND) == SEASON_GROUND_SNOW;
}

// 0x00630244
bool IsSnowCoverDate(const nn::fnd::DateTimeParameters& date)
{
    return !IsIsland() && env::GetSeasonValue(time::GetSeasonPart(date), SEASON_COLUMN_GROUND) == SEASON_GROUND_SNOW;
}

// 0x00630288
const sead::Color4f& GetColor89619C(Weather weather)
{
    if (weather >= WEATHER_NUM) {
        weather = WEATHER_CLEAR;
    }
    return s_Colors89619C[weather];
}

// 0x006302A0
const sead::Color4f& GetColor89620C(Weather weather)
{
    if (weather >= WEATHER_NUM) {
        weather = WEATHER_CLEAR;
    }
    return s_Colors89620C[weather];
}

// 0x006302B8
const sead::Color4f& GetColor89627C(Weather weather)
{
    if (weather >= WEATHER_NUM) {
        weather = WEATHER_CLEAR;
    }
    return s_Colors89627C[weather];
}

// 0x0063061C
bool IsSnowCoverSeason()
{
    return !IsIsland() && env::GetCurrentSeasonValue(SEASON_COLUMN_GROUND) == SEASON_GROUND_SNOW;
}

// 0x00630510
bool IsAuroraDay()
{
    if (!IsSnowCoverSeason() || time::IsDateChanged()) {
        return false;
    }
    const u32 pattern = GetPattern(*time::GetCurrentDate());
    return pattern - PATTERN_AURORA_FIRST <= PATTERN_AURORA_LAST - PATTERN_AURORA_FIRST ||
           pattern == PATTERN_WINTER_SOLSTICE;
}

// 0x006302D0
bool GetAuroraStartTime(s8* hour, s8* minute)
{
    if (IsAuroraDay()) {
        switch (GetPattern(*time::GetCurrentDate())) {
        case 1:
            *hour = 23;
            *minute = 0;
            break;
        case 2:
            *hour = 22;
            *minute = 15;
            break;
        case 3:
            *hour = 21;
            *minute = 30;
            break;
        case 4:
        case PATTERN_WINTER_SOLSTICE:
            *hour = 20;
            *minute = 45;
            break;
        default:
            return false;
        }
    }
    return true;
}

// 0x00630428
Forecast GetTodayForecast()
{
    const u32 pattern = GetPattern(*time::GetCurrentDate());
    return GetPatternForecast(pattern, *time::GetCurrentDate());
}

// 0x006305DC
// 0x006305A0 (copy)
bool IsLeafCoverSeason()
{
    return !IsIsland() && static_cast<u32>(env::GetCurrentSeasonValue(SEASON_COLUMN_GROUND) - SEASON_GROUND_LEAVES_FIRST) <=
                              SEASON_GROUND_LEAVES_LAST - SEASON_GROUND_LEAVES_FIRST;
}

// 0x00630618 (a nop entry that falls into IsSnowCoverSeason())
bool IsSnowCoverSeason(const BsStrcMgr* mgr)
{
    (void)mgr;
    return IsSnowCoverSeason();
}

// 0x00630654
f32 GetValue8960BC(Weather weather)
{
    if (weather >= WEATHER_NUM) {
        weather = WEATHER_CLEAR;
    }
    return s_Values8960BC[weather];
}

// 0x00630670
f32 GetValue8960D8(Weather weather)
{
    if (weather >= WEATHER_NUM) {
        weather = WEATHER_CLEAR;
    }
    return s_Values8960D8[weather];
}

// 0x0063068C
f32 GetCumulusIntensity()
{
    return GetHourIntensity(GetCumulusHour());
}

// 0x0063070C
u8 GetTodayPattern()
{
    return GetPattern(*time::GetCurrentDate());
}

// 0x00630944
bool IsSnowfallSeason()
{
    return !IsIsland() && env::GetCurrentSeasonValue(SEASON_COLUMN_SNOWFALL) == 1;
}

// 0x006308AC
bool IsRainbowDay()
{
    if (IsSnowfallSeason() || time::IsDateChanged()) {
        return false;
    }
    return static_cast<u32>(GetTodayPattern() - PATTERN_RAINBOW_FIRST) <= PATTERN_RAINBOW_LAST - PATTERN_RAINBOW_FIRST;
}

// 0x00630744
s32 GetRainbowHour()
{
    if (IsRainbowDay()) {
        switch (GetTodayPattern()) {
        case 19:
            return 15;
        case 20:
        case 22:
            return 14;
        case 21:
        case 23:
            return 13;
        }
    }
    return -1;
}

// 0x00630854
bool IsMeteorShowerDay()
{
    return !time::IsDateChanged() && GetTodayPattern() == PATTERN_METEOR_SHOWER;
}

// 0x00630978
u8 GetPattern(const nn::fnd::DateTimeParameters& date)
{
    if (IsIsland()) {
        return GetIslandPattern(date);
    }
    return GetTownPattern(date);
}

// 0x006309AC
u8 GetTownPattern(const nn::fnd::DateTimeParameters& date)
{
    if (netgame::GetNetgameType() != netgame::TYPE_DREAM) {
        nn::fnd::DateTimeParameters day = date;
        time::Func308EF0(&day);
        nn::fnd::DateTimeParameters today = *time::GetCurrentDate();
        time::Func308EF0(&today);
        const s32 days = time::Func2FD4D8(&day, &today, true);
        if (days != 0) {
            if (days == 1) {
                return GetGardenPlus()->data.townData.weather.tomorrowPattern;
            }
            return ChoosePattern(date);
        }
    }
    return GetGardenPlus()->data.townData.weather.todayPattern;
}

// 0x00630A64
u8 GetIslandPattern(const nn::fnd::DateTimeParameters& date)
{
    if (stage::IsKind(stage::KIND_TOUR, stage::GetCurrent()) || stage::IsKind(stage::KIND_ISLAND_HUT, stage::GetCurrent())) {
        return Func76FB5C(&TourData::s_pInstance->m_Seed);
    }
    u32 days = nn::fnd::DateTime::DateToDays(date);
    if (date.hour >= PATTERN_FIRST_HOUR) {
        days++;
    }
    return s_IslandPatterns[days % 3];
}

// 0x00630AF4
bool IsCherryBlossomSeason()
{
    return !IsIsland() && env::GetCurrentSeasonValue(SEASON_COLUMN_BLOSSOM) == 1;
}

// 0x00630B28
Forecast GetTomorrowForecast()
{
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    event::AddDays(&date, 1);
    return GetPatternForecast(GetPattern(date), date);
}

// 0x00630C20
f32 GetValue896164(Weather weather)
{
    if (weather >= WEATHER_NUM) {
        weather = WEATHER_CLEAR;
    }
    return s_Values896164[weather];
}

// 0x00630C3C
bool IsCherryPetalDay()
{
    if (IsIsland()) {
        return false;
    }
    nn::fnd::DateTimeParameters date;
    time::Func3004A8(&date);
    if (date.month != 4) {
        return false;
    }
    nn::fnd::DateTimeParameters today = *time::GetCurrentDate();
    time::Func308EF0(&today);
    return static_cast<u8>(today.month) == 4 && today.day >= 7 && today.day < 11;
}

// 0x00630DCC
bool HasCumulusToday()
{
    if (IsIsland()) {
        return CalcCumulusHour(*time::GetCurrentDate(), true) >= 0;
    }
    return GetGardenPlus()->data.townData.weather.cumulusHour >= 0 && !time::IsDateChanged();
}

// 0x00630CC0
s8 GetCumulusHour()
{
    if (IsIsland()) {
        if (GetIslandPattern(*time::GetCurrentDate()) <= PATTERN_CUMULUS_LAST) {
            if (stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent())) {
                return CalcCumulusHour(*time::GetCurrentDate(), true);
            }
            if (stage::IsKind(stage::KIND_TOUR, stage::GetCurrent())) {
                return 12;
            }
        }
        return -1;
    }
    if (!HasCumulusToday()) {
        return -1;
    }
    return GetGardenPlus()->data.townData.weather.cumulusHour;
}

// 0x00630E3C
SkyEventState GetAuroraState()
{
    if (IsAuroraDay()) {
        s8 hour = 0;
        s8 minute = 0;
        if (GetAuroraStartTime(&hour, &minute)) {
            nn::fnd::DateTimeParameters start = *time::GetCurrentDate();
            time::Func308EF0(&start);
            time::SetHour(&start, hour);
            time::SetMinute(&start, minute);
            return GetSkyEventState(start, 1);
        }
    }
    return SKY_EVENT_NONE;
}

// 0x00630F84
SkyEventState GetMeteorShowerState()
{
    if (!IsMeteorShowerDay()) {
        return SKY_EVENT_NONE;
    }
    nn::fnd::DateTimeParameters start = *time::GetCurrentDate();
    time::Func308EF0(&start);
    time::SetHour(&start, 19);
    return GetSkyEventState(start, 9);
}

// 0x00631068
SkyEventState GetRainbowState()
{
    const s32 hour = GetRainbowHour();
    if (hour < 0) {
        return SKY_EVENT_NONE;
    }
    nn::fnd::DateTimeParameters start = *time::GetCurrentDate();
    time::Func308EF0(&start);
    time::SetHour(&start, hour);
    return GetSkyEventState(start, 1);
}

// 0x006310F4
s32 CalcCumulusHour(const nn::fnd::DateTimeParameters& date, bool isIsland)
{
    u16 townId = 0;
    if (!isIsland) {
        if (static_cast<u8>(date.month) != 8) {
            return -1;
        }
        if (GetGardenPlus()->data.townData.townData1.IsValid()) {
            townId = GetGardenPlus()->data.townData.townData1.tid;
        }
    }
    math::Random random((((((date.year << 6) + date.month) << 6) + date.day) << 12) + townId);
    random.GetU32();
    random.GetU32();
    if (static_cast<s32>(random.GetF32() * 2.0f) != 0) {
        return -1;
    }
    return static_cast<s32>(random.GetF32() * 6.0f) + 9;
}

// 0x006311C8
void Func6311C8()
{
    // empty (in the original too)
}

// 0x006311CC
void UpdateTownWeatherIfAllowed()
{
    if (g_SvIsSaveMemoryLocked) {
        return;
    }
    if (time::IsFrozen() || time::IsFlagBit3() || s_ForcedWeather != WEATHER_NONE) {
        return;
    }
    GetGardenData()->townData.weather.Update();
}

// 0x0063122C
void RestartWeatherEffects()
{
    if (BsWeatherPaper* paper = BsWeatherPaper::GetInstance()) {
        paper->RestartParticles();
    }
    if (BsWeatherSakura* sakura = BsWeatherSakura::GetInstance()) {
        sakura->RestartParticles();
    }
    if (BsWeatherSnow* snow = BsWeatherSnow::GetInstance()) {
        snow->RestartParticles();
    }
}

// 0x003187BC
u8 ChoosePattern(const nn::fnd::DateTimeParameters& date)
{
    // the day starts at 6:00
    nn::fnd::DateTimeParameters day = date;
    Func312848(&day, 0, -PATTERN_FIRST_HOUR, 0, 0);
    u16 townId = 0;
    if (GetGardenPlus()->data.townData.townData1.IsValid()) {
        townId = GetGardenPlus()->data.townData.townData1.tid;
    }
    math::Random random((((day.year << 9) + (day.month << 5) + day.day) << 16) + townId);
    random.GetU32();
    random.GetU32();

    if (event::IsEventOnDate(event::EVENT_ID_SUMMER_SOLSTICE, date, true)) {
        return PATTERN_SUMMER_SOLSTICE;
    }
    if (event::IsEventOnDate(event::EVENT_ID_WINTER_SOLSTICE, date, true)) {
        return PATTERN_WINTER_SOLSTICE;
    }
    // the first days of the town (meaning of the two flags unknown)
    if (g_SvIsSaveMemoryValid && (GetGardenPlus()->data.townData.townFlags.unk_0x1_3 ||
                                  GetGardenPlus()->data.townData.townFlags.unk_0xE_0)) {
        return PATTERN_EVENT_DAY;
    }
    if (event::IsEventOnDate(event::EVENT_ID_TOY_DAY, date, true)) {
        if (static_cast<s32>(random.GetF32() * PATTERN_WEIGHT_TOTAL) < 50) {
            return PATTERN_TOY_DAY;
        }
        return PATTERN_EVENT_DAY;
    }
    if (event::IsEventDay2(date, true)) {
        return PATTERN_EVENT_DAY;
    }

    const s16 monthDay = static_cast<s16>((static_cast<u8>(day.month) << 8) | static_cast<u8>(day.day));
    u32 weightsIndex = PATTERN_WEIGHTS_NUM;
    for (u32 i = 0; i < PATTERN_WEIGHT_RANGE_NUM; i++) {
        if (s_PatternWeightRanges[i].lastDate >= monthDay) {
            weightsIndex = s_PatternWeightRanges[i].weightsIndex;
            break;
        }
    }
    const u8* weights = s_PatternWeights[weightsIndex];
    const u32 value = static_cast<s32>(random.GetF32() * PATTERN_WEIGHT_TOTAL);
    u32 sum = 0;
    for (u8 pattern = 0; pattern < PATTERN_NUM; pattern++) {
        sum += *weights++;
        if (value < sum) {
            return pattern;
        }
    }
    return 0;
}
} // namespace weather

namespace weather {
// (the town slot is not used; armlink made the body a nop that falls into IsSnowCoverDate)
// 0x00630240 (name is ours)
u32 IsSnowCoverDateEntry(const nn::fnd::DateTimeParameters* date, u32)
{
    return IsSnowCoverDate(*date);
}
} // namespace weather
