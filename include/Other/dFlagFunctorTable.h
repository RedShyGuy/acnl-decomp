#pragma once

#include "decomp.h"
#include "Other/dFlagFunctor.h"

// The tables of FlagFunctor::UpdateWave (names are ours): the amplitudes by level, and for every point its distance along
// the wave and its level (0: the point does not move).
extern const f32 g_FlagWaveAmplitudes[5];
extern const f32 g_FlagWaveDistances[FlagFunctor::POINT_NUM];
extern const u8 g_FlagWaveLevels[FlagFunctor::POINT_NUM];
