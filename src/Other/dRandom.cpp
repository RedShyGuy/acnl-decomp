// The random numbers of the game (names are ours).

#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Sv/dSvDayChange.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvFgNameSet.h"
#include "math/dRandom.h"
#include "stage/stage_Extern.h"

// 0x002FC2EC (name is ours)
s32 Func2FC2EC(s32 max)
{
    return static_cast<s32>(g_DayRandom.GetF32() * max);
}

// 0x002FF638 (name is ours; a nop that falls into GetRandom)
u32 Func2FF638(u32 max)
{
    return GetRandom(max);
}

// 0x002FF63C (name is ours)
u32 GetRandom(u32 max)
{
    return static_cast<s32>(math::g_Random.GetF32() * static_cast<s32>(max));
}

// 0x005666E4 (a tail call of GetRandomF01 directly behind it, which armlink made a nop)
f32 Func5666E4()
{
    return GetRandomF01();
}

// 0x005666E8 (name is ours)
f32 GetRandomF01()
{
    return math::g_Random.GetF32();
}

// 0x005666F8 (the body of math::GetRandomF32 0x005666F4 behind its removed call)
f32 GetRandomF(f32 max)
{
    return math::g_Random.GetF32() * max;
}
