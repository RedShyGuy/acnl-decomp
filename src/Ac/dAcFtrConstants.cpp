#include "Ac/dAcFtr.h"
#include "field/dFdInfo.h"

// Constants of AcFtr that the original reads from memory (in a file of their own, otherwise GCC folds them into the
// functions of dAcFtr.cpp; the state tables would be called directly).

// 0x0086673C
const AcFtr::ChairPosition AcFtr::s_AutoCampRChairPosition = {232.0f, 170.0f};
// 0x00866744
const AcFtr::ChairPosition AcFtr::s_AutoCampLChairPosition = {200.0f, 170.0f};

// the gravity of the items that fly from the player to their place (BsFtrMgr)
// 0x00953A24
f32 g_FlyingItemGravity = FdInfo::UNIT_WORLD_SIZE_HALF_XF * 0.05f;

// a copy of FdInfo::UNIT_WORLD_SIZE_XF: the size of the culling test of the furniture (AcFtr::IsCulled; the
// initializer blob 0x007852E0 writes it together with globals of other files)
// 0x00953A28
f32 g_FtrUnitWorldSizeX = FdInfo::UNIT_WORLD_SIZE_XF;

// (the begin functions of the states)
// 0x0083F604
const AcFtr::BeginFunc AcFtr::s_BeginFuncs[STATE_NUM] = {
    &AcFtr::BeginAppear,   &AcFtr::BeginAppeared, &AcFtr::BeginIdle,       &AcFtr::BeginRotate, &AcFtr::BeginPush,
    &AcFtr::BeginPull,     &AcFtr::BeginSold,     &AcFtr::BeginStop,       &AcFtr::BeginVanish, &AcFtr::BeginIdle,
    &AcFtr::BeginUnknown10, &AcFtr::BeginTalking,    &AcFtr::BeginTalkEnd,
};

// (the update functions of the states)
// 0x0083F66C
const AcFtr::UpdateFunc AcFtr::s_UpdateFuncs[STATE_NUM] = {
    &AcFtr::UpdateBounce, &AcFtr::UpdateAppeared, &AcFtr::UpdateNone,      &AcFtr::UpdateRotation, &AcFtr::UpdateMove,
    &AcFtr::UpdatePull,   &AcFtr::UpdateSold,     &AcFtr::UpdateStop,      &AcFtr::UpdateVanish,   &AcFtr::UpdateNone,
    &AcFtr::UpdateUnknown10, &AcFtr::UpdateTalk,  &AcFtr::UpdateTalkEnd,
};
