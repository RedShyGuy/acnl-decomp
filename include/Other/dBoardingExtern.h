#pragma once

#include "decomp.h"
#include "nn/math/math_MTX34.h"

class Actor;

// What the models of passengers sit on (names are ours).

// (the class of the object is not known; its matrix carries the passenger in place of a boat)
struct BoardingCarrier
{
    u8 _000[0x484];
    nn::math::MTX34 m_Mtx; // 0x484
};

// (CRO imports of ModuleOutdoor: functions of the boat AcStrcBoat, names after the thunk addresses) a matrix of the boat:
// the one the model of a passenger is drawn with / the one its position comes from
void Func150148(Actor* boat, nn::math::MTX34* out); // 0x00150148 (ModuleOutdoor +0x5FB4)
void Func150160(Actor* boat, nn::math::MTX34* out); // 0x00150160 (ModuleOutdoor +0x5FC8)
