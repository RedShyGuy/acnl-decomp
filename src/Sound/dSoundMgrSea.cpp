#include "Sound/dSoundMgr.h"
#include "Other/dHeapInit.h"
#include "Other/dTourData.h"
#include "Sound/dSoundSeaMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "stage/stage_Api.h"
#include "sead/seadExpHeap.h"

// The static interface of the sound layer: the sea (a file of its own: its global has a block of its own).

// 0x0094F456
bool SoundMgr::s_IsSeaCreated = false;

// 0x0058D70C
void SoundMgr::SCreateSeaMgr()
{
    if ((!stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) ||
        stage::GetCurrent() == stage::NAME_VILLAGE_PROLOGUE) &&
        !stage::IsKind(stage::KIND_DOWNTOWN, stage::GetCurrent()) &&
        !stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent()) &&
            !stage::IsKind(stage::KIND_TOUR, stage::GetCurrent())) {
        return;
    }
    SoundSeaMgr::createInstance(HeapInit::s_pStageHeap);
    s_IsSeaCreated = true;
    if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
        if (s_IsSeaCreated) {
            SoundSeaMgr::s_pInstance->m_Type = SoundSeaMgr::TYPE_VILLAGE;
        }
        bool side = GetGardenPlus()->data.townData.townMap.oceanSide == 1;
        if (s_IsSeaCreated) {
            SoundSeaMgr::s_pInstance->SetOceanSide(side);
        }
    } else if (stage::IsKind(stage::KIND_DOWNTOWN, stage::GetCurrent())) {
        if (s_IsSeaCreated) {
            SoundSeaMgr::s_pInstance->m_Type = SoundSeaMgr::TYPE_DOWNTOWN;
        }
        bool side = GetGardenPlus()->data.townData.townMap.oceanSide == 1;
        if (s_IsSeaCreated) {
            SoundSeaMgr::s_pInstance->SetOceanSide(side);
        }
    } else if (stage::IsKind(stage::KIND_TOUR, stage::GetCurrent())) {
        u8 state = TourData::s_pInstance->m_State;
        if (state == 0) {
            if (s_IsSeaCreated) {
                SoundSeaMgr::s_pInstance->m_Type = SoundSeaMgr::TYPE_VILLAGE;
            }
            bool side = TourData::s_pInstance->m_OceanSide == 1;
            if (s_IsSeaCreated) {
                SoundSeaMgr::s_pInstance->SetOceanSide(side);
            }
        } else if (state == 1) {
            if (s_IsSeaCreated) {
                SoundSeaMgr::s_pInstance->SetType(SoundSeaMgr::TYPE_TOUR_1);
            }
        } else if (state == 2) {
            if (s_IsSeaCreated) {
                SoundSeaMgr::s_pInstance->SetType(SoundSeaMgr::TYPE_TOUR_2);
            }
        }
    } else if (stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent())) {
        if (s_IsSeaCreated) {
            SoundSeaMgr::s_pInstance->SetType(SoundSeaMgr::TYPE_ISLAND);
        }
    }
}

// 0x0058D978
void SoundMgr::SDestroySeaMgr()
{
    if (s_IsSeaCreated) {
        s_IsSeaCreated = false;
        SoundSeaMgr::destroyInstance();
    }
}

// 0x0058D99C
void SoundMgr::SUpdateSeaMgr()
{
    if (s_IsSeaCreated) {
        SoundSeaMgr::s_pInstance->Update();
    }
}

// 0x0058D9C4
void SoundMgr::SSetSeaListenerPos(const nn::math::VEC3* pos)
{
    if (s_IsSeaCreated) {
        SoundSeaMgr::s_pInstance->m_pListenerPos = pos;
    }
}
