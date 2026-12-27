#include <string.h>
#include "Sc/dScStageMiniGame1.h"
#include "Audio/bgm/dBgmTrackMixer.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsScene.h"
#include "env/dEnvironment.h"
#include "field/dBgJmpData.h"
#include "ftr/dFtrApi.h"
#include "Human/human_Extern.h"
#include "Other/dFrameCounter.h"
#include "Other/dHeapInit.h"
#include "Other/dUlcdFramework.h"
#include "Player/dPlayerApi.h"
#include "Player/dPlayerWork.h"
#include "Sc/dScStageExtern.h"
#include "Sound/dSoundMgr.h"
#include "demo/demo_Api.h"
#include "nn/gx/gx_Api.h"
#include "script/dStrMgr.h"
#include "sead/seadExpHeap.h"
#include "stage/stage_Api.h"
#include "time/time_Api.h"
#include "weather/weather_Api.h"
#include "Ac/dAcNpcDemoDollBase.h"

namespace {
// the parameters of nngxGetCmdlistParameteri that EndInitialize reads (as in ScStage)
const GLenum CMDLIST_USED_SIZE = 0x202;
const GLenum CMDLIST_REQUEST_COUNT = 0x203;
const GLenum CMDLIST_BUFFER_SIZE = 0x204;
const GLenum CMDLIST_MAX_REQUEST_COUNT = 0x205;
const GLenum CMDLIST_NAME = 0x207;
const GLenum CMDLIST_REQUEST_ADDRESS = 0x20B;
// the size of the sound heap of the stage (like ScStage on the mini game stages)
const u32 SOUND_EXT_STAGE_HEAP_SIZE = 0x100000;
} // namespace


// 0x002BCEB0 slot 0x00 | slot vf_0x00 of oml::framework::Process
ScStageMiniGame1::~ScStageMiniGame1()
{
    // (only the bases are destroyed)
}

// 0x002BCE5C slot 0x24 | slot vf_0x24 of oml::framework::Process
oml::framework::Result ScStageMiniGame1::Calc()
{
    Func52E654();
    g_PlayerWork.stage.unitMarks[0].Clear();
    g_StageFrameCounter++;
    time::Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002BCE54 slot 0x30 | slot vf_0x30 of oml::framework::Process
oml::framework::Result ScStageMiniGame1::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x0071DF84 slot 0x40 | virtual slot, introduced by BsScene
oml::framework::Result ScStageMiniGame1::vf_0x40()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x002BCCC8 slot 0x44
bool ScStageMiniGame1::StartInitialize()
{
    AcNpcDemoDollBase::ResetDemoIndex();
    sead::Heap* heap = HeapInit::s_pStageHeap;
    if (!m_IsNextApplied) {
        stage::ApplyNext();
        m_IsNextApplied = true;
    }
    time::Update();
    env::Reset();
    stage::GetCurrent(); // (the result is not used)
    Func52E1B8(0);
    if (heap != NULL) {
        if (HeapInit::s_pVrBoxHeap == NULL) {
            HeapInit::CreateVrBoxHeap(heap);
        }
        if (HeapInit::s_pSoundExtStageHeap != NULL) {
            HeapInit::DestroySoundExtStageHeap();
        }
        HeapInit::CreateSoundExtStageHeap(heap, SOUND_EXT_STAGE_HEAP_SIZE);
    }
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        ftr::ClearFlags();
    }
    PlayerResetStageWork();
    return true;
}

// 0x002BCC80 slot 0x48
oml::framework::Result ScStageMiniGame1::UpdateInitialize()
{
    const bool isAnimLoaded = Func6E59D0(&g_HumanAnimTable, HeapInit::s_pStageHeap);
    const bool isSceneLoaded = script::StrMgr::s_pInstance->LoadScene(this);
    return (isAnimLoaded && isSceneLoaded) ? oml::framework::RESULT_SUCCESS : oml::framework::RESULT_RETRY;
}

// 0x002BCBEC slot 0x4C
bool ScStageMiniGame1::EndInitialize()
{
    stage::GetCurrent(); // (the result is not used)
    stage::BuildMiniGame1(this);
    ResetStageFrameCounter();
    demo::StartFirstOrder();
    // (the values are not used)
    GLint name;
    GLint value;
    nngxGetCmdlistParameteri(CMDLIST_NAME, &name);
    nngxGetCmdlistParameteri(CMDLIST_BUFFER_SIZE, &value);
    nngxGetCmdlistParameteri(CMDLIST_MAX_REQUEST_COUNT, &value);
    nngxGetCmdlistParameteri(CMDLIST_REQUEST_ADDRESS, &value);
    nngxGetCmdlistParameteri(CMDLIST_USED_SIZE, &value);
    nngxGetCmdlistParameteri(CMDLIST_REQUEST_COUNT, &value);
    UlcdFramework::GetInstance()->m_IsRendering3D = true;
    return true;
}

// 0x002BCE3C slot 0x50
bool ScStageMiniGame1::StartFinalize()
{
    BgJmpData::GetInstance()->UnloadIndoor();
    Func6D4128();
    return true;
}

// 0x002BCE24 slot 0x54
oml::framework::Result ScStageMiniGame1::UpdateFinalize()
{
    if (!Func6D4574()) {
        return oml::framework::RESULT_RETRY;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002BCDB4 slot 0x58
bool ScStageMiniGame1::EndFinalize()
{
    stage::GetCurrent(); // (the result is not used)
    Func6E57E4(&g_HumanAnimTable);
    ftr::Reset();
    weather::ClearForcedWeather();
    env::Resume();
    stage::Destroy();
    Func133CB8(script::StrMgr::s_pInstance);
    Func6D401C();
    if (HeapInit::s_pMyDesignWorkHeap != NULL) {
        HeapInit::DestroyMyDesignWorkHeap();
    }
    if (HeapInit::s_pStrcHeap != NULL) {
        HeapInit::DestroyStrcHeap();
    }
    return true;
}
