#include "Sound/dSoundMgr.h"
#include "Other/dHeapInit.h"
#include "Sound/dSoundRiverMgr.h"
#include "sead/seadExpHeap.h"

// The static interface of the sound layer: the rivers (a file of its own: its global has a block of its own).

// 0x0094F454
bool SoundMgr::s_IsRiverCreated = false;

// 0x0058DD94
void SoundMgr::SCreateRiverMgr()
{
    SoundRiverMgr::createInstance(HeapInit::s_pStageHeap);
    s_IsRiverCreated = true;
}

// 0x0058DDBC
void SoundMgr::SDestroyRiverMgr()
{
    s_IsRiverCreated = false;
    SoundRiverMgr::destroyInstance();
}

// 0x0058DDD0
void SoundMgr::SUpdateRiverMgr()
{
    if (s_IsRiverCreated) {
        SoundRiverMgr::s_pInstance->Update();
    }
}
