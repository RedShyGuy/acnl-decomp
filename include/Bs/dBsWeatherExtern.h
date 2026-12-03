#pragma once

#include "decomp.h"
#include "nw/math/math_AABB.h"

class Actor;

// Game functions and globals the weather effects (BsWeatherRain/Snow/Sakura/Paper) use; their own code is not
// decompiled yet (names are ours).

// (island demo) the share of the island weather in the weather shown: the effects blend the drops/flakes of the weather
// of the town and of the island with it (a float of the object 0x009530CC)
f32 Func1E83F0(); // 0x001E83F0

// an actor the box g_TrainStationBox is relative to (no writer found in code.bin; meaning unknown)
extern Actor* g_pUnknown94EFCC;
// a box on the train station, relative to the position of g_pUnknown94EFCC if there is one: rain drops and snow flakes
// that end inside it end on its top (also read by BsLightFixBase, AcNpcSpMaiko and BsFlag)
extern nw::math::AABB g_TrainStationBox;
