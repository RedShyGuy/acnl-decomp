#pragma once

#include "decomp.h"
#include "env/dEnvironment.h"
#include "nw/math/math_AABB.h"

class AcRobjTrain;

// Game functions and globals the weather effects (BsWeatherRain/Snow/Sakura/Paper) use; their own code is not
// decompiled yet (names are ours).


// the train of the station (an AcRobjTrain of ModuleIndoor that writes it; BsShadowMapMgr waits for the actor
// PROC_AC_ROBJ_TRAIN of the stage and gets its model from the AcRobjTrain code of the module)
extern AcRobjTrain* g_pTrain;
// a box on the train station, relative to the position of g_pTrain if there is one: rain drops and snow flakes
// that end inside it end on its top (also read by BsLightFixBase, AcNpcSpMaiko and BsFlag)
extern nw::math::AABB g_TrainStationBox;
