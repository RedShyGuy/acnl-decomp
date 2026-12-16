#include "Ac/dAcPhotoMgr.h"

// (in a file of their own, GCC would fold them otherwise)

// 0x00843944
const AcPhotoMgr::StateFunc AcPhotoMgr::s_BeginFuncs[AcPhotoMgr::STATE_NUM] = {
    &AcPhotoMgr::BeginOrder,         &AcPhotoMgr::BeginStart,        &AcPhotoMgr::BeginTalk,
    &AcPhotoMgr::BeginCount,         &AcPhotoMgr::BeginShutter,      &AcPhotoMgr::BeginOpenPassport,
    &AcPhotoMgr::BeginWaitPassport,  &AcPhotoMgr::BeginPassport,     &AcPhotoMgr::BeginClose,
    &AcPhotoMgr::BeginEnd,
};

// 0x00843994
const AcPhotoMgr::StateFunc AcPhotoMgr::s_UpdateFuncs[AcPhotoMgr::STATE_NUM] = {
    &AcPhotoMgr::UpdateOrder,        &AcPhotoMgr::UpdateStart,       &AcPhotoMgr::UpdateTalk,
    &AcPhotoMgr::UpdateCount,        &AcPhotoMgr::UpdateShutter,     &AcPhotoMgr::UpdateOpenPassport,
    &AcPhotoMgr::UpdateWaitPassport, &AcPhotoMgr::UpdatePassport,    &AcPhotoMgr::UpdateClose,
    &AcPhotoMgr::UpdateEnd,
};
