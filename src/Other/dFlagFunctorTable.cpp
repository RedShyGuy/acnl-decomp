#include "Other/dFlagFunctorTable.h"

// (in their own file: GCC would fold them into the loops)

// 0x00847C4C (name is ours)
extern const f32 g_FlagWaveAmplitudes[5] = {0.0f, 4.0f, 6.0f, 8.0f, 12.0f};

// 0x00847C60 (name is ours)
extern const f32 g_FlagWaveDistances[FlagFunctor::POINT_NUM] = {
    40.0f,  42.16f, 48.07f, 56.57f,
    26.66f, 29.74f, 37.71f, 48.07f,
    13.33f, 18.85f, 29.74f, 42.16f,
    0.0f,   13.33f, 26.66f, 40.0f,
};

// 0x00847CA0 (name is ours)
extern const u8 g_FlagWaveLevels[FlagFunctor::POINT_NUM] = {
    0, 1, 2, 3,
    1, 2, 3, 4,
    1, 2, 3, 4,
    0, 1, 2, 3,
};
