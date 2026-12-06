#include "Ac/dAcRobjTrain.h"
#include "Bs/dBsWeatherExtern.h"
#include "nn/math/math_Vector3.h"

// the globals of the train station box (a file of their own: the static initializer builds only the box)

// 0x0094EFCC
AcRobjTrain* g_pTrain = NULL;
// 0x00986760
nw::math::AABB g_TrainStationBox(nn::math::VEC3(-110.0f, 0.0f, -12.0f), nn::math::VEC3(110.0f, 96.0f, 62.0f));

// (the box, normalized by AABB::Normalize)
// 0x0079C4FC (static initializer)
