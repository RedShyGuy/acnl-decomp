#include "Sound/dSoundMgr.h"
#include "Audio/bgm/dBgmMgr.h"
#include "Audio/bgm/dBgmTrackMixer.h"
#include "Sound/dSoundDataLoadThread.h"
#include "stage/stage_Api.h"

// The static interface of the sound layer: the changes of the stage and the update of a frame (a file of its own: its global has a block of its own).

// 0x0094F44B
SoundMgr::InterfaceState SoundMgr::s_Interface = {0, 0, 0, 0, 0, 0, 1};

// 0x0058E078
s8 SoundMgr::SIsReset()
{
    return s_Interface.isReset;
}

// 0x0058E088
void SoundMgr::SBeginStageEnter()
{
    if (!s_Interface.isInitialized || s_Interface.isDisabled || s_Interface.isEntering) {
        return;
    }
    s_Interface.isEntering = 1;
    if (s_Interface.isExiting) {
        s_Interface.isExiting = 0;
        stage::Name next = stage::GetNext();
        if (s_Interface.isFull) {
            SReset();
            audio::bgm::StopWeather();
        }
        audio::bgm::Leave(next);
        s_Interface.isReset = 0;
    }
    stage::Name current = stage::GetCurrent();
    if (s_Interface.isFull) {
        audio::bgm::RefreshWeather();
        SEnterStage(current);
    }
    audio::bgm::ChangeStage(current);
}

// 0x0058E13C
void SoundMgr::SEndStageEnterEntry(u32)
{
    SEndStageEnter();
}

// 0x0058E140
void SoundMgr::SEndStageEnter()
{
    if (!s_Interface.isInitialized || s_Interface.isDisabled || !s_Interface.isEntering) {
        return;
    }
    s_Interface.isEntering = 0;
    if (s_Interface.isFull) {
        SBeginPlay();
    }
    audio::bgm::Ready();
    s_Interface.isFull = 0;
    s_Interface.flag5 = 0;
}

// 0x0058E194
bool SoundMgr::SIsStageGroupLoaded()
{
    return !SIsLoadingStageGroup();
}

// 0x0058E1A4
void SoundMgr::SBeginStageExit()
{
    if (!s_Interface.isInitialized || s_Interface.isDisabled || s_Interface.isExiting) {
        return;
    }
    s_Interface.isExiting = 1;
    if (s_Interface.isEntering) {
        s_Interface.isEntering = 0;
        if (s_Interface.isFull) {
            SBeginPlay();
        }
        audio::bgm::Ready();
        s_Interface.isFull = 0;
        s_Interface.flag5 = 0;
    }
    stage::Name next = stage::GetNext();
    if (s_Interface.isFull) {
        SPrepareStageChange(next);
    }
    audio::bgm::Begin(next, s_Interface.isFull);
}

// 0x0058E238
void SoundMgr::SEndStageExitEntry(u32)
{
    SEndStageExit();
}

// 0x0058E23C
void SoundMgr::SEndStageExit()
{
    if (!s_Interface.isInitialized || s_Interface.isDisabled || !s_Interface.isExiting) {
        return;
    }
    s_Interface.isExiting = 0;
    stage::Name next = stage::GetNext();
    if (s_Interface.isFull) {
        SReset();
        audio::bgm::StopWeather();
    }
    audio::bgm::Leave(next);
    s_Interface.isReset = 0;
}

// 0x0058E2A4
void SoundMgr::SInitializeInterface()
{
    if (!s_Interface.isInitialized) {
        SInitialize();
        audio::bgm::Initialize();
        s_Interface.isInitialized = 1;
    }
}

// 0x0058E2D0
void SoundMgr::SSetInterfaceFlag5()
{
    s_Interface.flag5 = 1;
}

// 0x0058E2E4
void SoundMgr::SSetFullStageChange()
{
    s_Interface.isFull = 1;
}

// 0x0058E2F8
void SoundMgr::SResetMusic()
{
    s_Interface.isReset = 1;
    audio::bgm::Reset();
}

// 0x0058E30C
void SoundMgr::SLoadCurrentStageGroups()
{
    if (s_Interface.isInitialized && !s_Interface.isDisabled) {
        SLoadStageGroups(stage::GetCurrent());
    }
}

// 0x0058E33C
void SoundMgr::SUnloadCurrentStageGroups()
{
    if (s_Interface.isInitialized && !s_Interface.isDisabled) {
        SUnloadStageGroups(stage::GetCurrent());
    }
}

// 0x0058E36C
void SoundMgr::SCalcInterface()
{
    if (s_pInstance == NULL || !s_Interface.isInitialized || s_Interface.isDisabled) {
        return;
    }
    SoundDataLoadThread::Wake();
    SCalc();
    SUpdateRiverMgr();
    SUpdateSeaMgr();
    audio::bgm::Update();
    audio::bgm::UpdateWeather();
}
