#include "Other/dSystemTask.h"
#include "applet/dErrEulaMgr.h"
#include "Bs/dBsScene.h"
#include "Bs/dBsSceneExtern.h"
#include "Bs/dBsSeadParticleDraw2D.h"
#include "Bs/dBsSvMgr.h"
#include "compass/dMgr.h"
#include "g3d/g3d_System.h"
#include "math/dRandom.h"
#include "net/dAcConnection.h"
#include "Other/dProcessTables.h"
#include "net/dNet.h"
#include "netgame/dNetGameMgr.h"
#include "netgame/netgame_Api.h"
#include "nn/fnd/fnd_DateTime.h"
#include "nn/ubl/ubl_Api.h"
#include "oml/framework/dProcessManager.h"
#include "Other/dCaution.h"
#include "Other/dController.h"
#include "Other/dFade.h"
#include "Other/dGrShader.h"
#include "Other/dHeapInit.h"
#include "Other/dHeapUtil.h"
#include "Other/dHomeBtnProhibition.h"
#include "Other/dSystemTaskExtern.h"
#include "Other/dTouchState.h"
#include "Other/dWipe.h"
#include "sead/seadExpHeap.h"
#include "sead/seadHeapMgr.h"
#include "sead/seadNew.h"
#include "sead/seadTaskBase_CreateArg.h"
#include "sead/seadUnusedMgr.h"
#include "sead/seadViewport.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/dFlushCache.h"
#include "ssys/ma/dLoadSplitMgr.h"
#include "ssys/ma/lyt/dLayout.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "Sv/dSvProc.h"
#include "time/time_Api.h"
#include <new>
#include "Other/dFrameCounter.h"

namespace {
// the size of the heap "SystemDebugRootHeap"
const u32 DEBUG_ROOT_HEAP_SIZE = 0x4C800;
// the byte of the object g_pUnknown94F4C8 that enter sets (BsSvMgr sets it before the growth processing)
const u32 UNKNOWN_94F4C8_FLAG = 0xA10;
// the reasons of Func11F1F4 when the applet state stops the frame (names are ours)
const u32 STOP_REASON_CLOSE = 0;
const u32 STOP_REASON_2 = 1; // byte 2 of the applet state
const u32 STOP_REASON_3 = 2; // byte 3 of the applet state
} // namespace

// (name is ours)
// 0x0095D3F0
SystemTaskState g_SystemTaskState;

// (a variable of another file of the game)
// 0x00A837E8
UnknownA837E8 g_UnknownA837E8;

// 0x001B7494
template sead::TaskBase* sead::TaskFactory<SystemTask>(const sead::TaskConstructArg&);

// 0x001B74C0
SystemTask::SystemTask(const sead::TaskConstructArg& arg) : sead::UlcdTask(arg, "SystemTask")
{
}

// 0x00561964 slot 0x00 | slot vf_0x00 of sead::IDisposer
// 0x001B74E8 (deleting dtor)
SystemTask::~SystemTask()
{
    // (only the bases are destroyed; armlink folded the destructor with ~UlcdTask)
}

// 0x001B6C28 slot 0x58 | virtual slot, introduced by sead::DualScreenTask
void SystemTask::calc()
{
    if (IsAppletCloseRequested()) {
        Func11F1F4(&g_UnknownAC2930, STOP_REASON_CLOSE);
        return;
    }
    if (Func5CF6F8()) {
        Func11F1F4(&g_UnknownAC2930, STOP_REASON_3);
        return;
    }
    if (Func5CF6D8()) {
        Func11F1F4(&g_UnknownAC2930, STOP_REASON_2);
        return;
    }
    sead::ScopedCurrentHeapSetter setter(g_SystemTaskState.systemHeap);
    g_FrameCounter++;
    netgame::NetGameMgr::s_pInstance->CheckError();
    if (!applet::ErrEulaMgr::IsInputBlocked()) {
        g_TouchState.Update();
    }
    if (applet::ErrEulaMgr::s_pInstance->m_UnknownFAE == 0) {
        Wipe::s_pInstances[0]->Calc();
        Wipe::s_pInstances[1]->Calc();
        Fade::s_pInstances[0]->Calc();
        Fade::s_pInstances[1]->Calc();
    }
    Func6A6708();
    net::Net::s_Instance.Update();
    Func51C86C(&g_UnknownA837E8);
    if (g_SystemTaskState.unk_0x0 == 0) {
        // (the point gardenex::detail::systemTaskCalcHook of libgarden is behind this test)
        if (!oml::framework::ProcessManager::Get()->AreStepsDisabled(oml::framework::ProcessManager::DISABLE_INITIALIZE)) {
            BsScene::ProcessChange();
        }
        oml::framework::ProcessManager::Get()->Update();
        // (armlink removed a call on compass::Mgr::s_pInstance)
        ssys::ma::LoadSplit::WakeThread();
        netgame::NetGameMgr::s_pInstance->Update();
        Func6CFC20(g_pUnknown94F4C8);
        applet::ErrEulaMgr::Calc();
        HomeBtnProhibition::s_pInstance->Calc();
        Caution::s_pInstance->Calc();
        SvReleaseFinishedSaveThread();
    }
    SoundMgr::SCalcInterface();
    ssys::ma::FlushCache::s_pInstance->FlushAll();
}

// 0x001B6E64 slot 0x34 | slot vf_0x34 of sead::TaskBase
void SystemTask::exit()
{
    // empty (in the original too)
}

// 0x001B6E68 slot 0x30 | slot vf_0x30 of sead::TaskBase
void SystemTask::enter()
{
    nn::ubl::Initialize();
    time::Initialize();
    sead::ScopedCurrentHeapSetter setter(g_SystemTaskState.systemHeap);
    ssys::ma::FlushCache::createInstance(NULL);
    Controller::SetupCirclePad();
    g_TouchState.Reset();
    applet::ErrEulaMgr::createInstance();
    g_SystemTaskState.processMgr = new (std::nothrow) oml::framework::ProcessManager;
    SetProcessTables();
    sead::Heap* heap = sead::HeapMgr::s_pInstance->getCurrentHeap();
    Func617968(heap);
    GrShader::Initialize();
    ssys::ma::LoadSplitMgr::Initialize(heap);

    // the seed of the random numbers from the date and the clock of the game
    const nn::fnd::DateTime now = nn::fnd::DateTime::GetNow();
    const s64 realNow = time::GetRealNow();
    const u32 seed = now.GetYear() * 1234 + now.GetMonth() * 30 + now.GetDay() * 86400 + now.GetDayOfWeek() +
                     now.GetHour() * 3600 + now.GetMinute() * 600000 + now.GetSecond() * 70000000 +
                     now.GetMilliSecond();
    math::SetRandomSeed(static_cast<u32>(realNow / 0x100000000LL) + seed + static_cast<u32>(realNow % 0x100000000LL));

    net::AcConnection::Create();
    compass::Mgr::createInstance(NULL);
    // (armlink removed a call on compass::Mgr::s_pInstance)
    Func5D102C();
    netgame::CreateNetGameMgr();
    BsScene::RequestBoot();
    Wipe::Create();
    Fade::Create();
    Func6A6400();
    Func6CFADC(g_pUnknown94F4C8);
    if (g_pUnknown94F4C8 != NULL) {
        g_pUnknown94F4C8[UNKNOWN_94F4C8_FLAG] = 1;
    }
    HomeBtnProhibition::s_pInstance->Initialize();
    Caution::s_pInstance->Initialize();
    Func6A67E4(1, 1, 0);
    // (armlink removed two calls here)
    SoundMgr::SInitializeInterface();
    if (sead::UnusedMgr::s_pInstance != NULL) {
        sead::UnusedMgr::s_pInstance->setPair0x12C(0, 0);
        sead::UnusedMgr::s_pInstance->setPair0x134(0, 0);
    }
    g_SystemTaskState.isEntered = true;
}

// 0x001B7134 slot 0x60 | virtual slot, introduced by sead::DualScreenTask
void SystemTask::drawBtm()
{
    if (IsAppletCloseRequested() || Func5CF6F8()) {
        return;
    }
    sead::ScopedCurrentHeapSetter setter(g_SystemTaskState.systemHeap);
    sead::Viewport viewport;
    viewport.apply();
    HomeBtnProhibition::s_pInstance->Draw();
    Caution::s_pInstance->Draw();
    // (the point gardenex::detail::systemTaskDrawBHook of libgarden)
    ssys::ma::lyt::LayoutMgr::Get()->DrawBottom();
}

// 0x001B71E4 slot 0x28 | slot vf_0x28 of sead::TaskBase
void SystemTask::prepare()
{
    sead::Heap* heap = sead::HeapMgr::s_pInstance->getCurrentHeap();
    g_SystemTaskState.debugRootHeap = HeapUtil::CreateExpHeapWithCName(DEBUG_ROOT_HEAP_SIZE, heap, "SystemDebugRootHeap", 32);
    g_SystemTaskState.systemHeap = HeapUtil::CreateExpHeapWithCName(0, heap, "SystemHeap", 32);
    g_SystemTaskState.systemHeap->mFlag |= sead::Heap::FLAG_ENABLE_LOCK;
}

// 0x001B7268 slot 0x64 | virtual slot, introduced by sead::UlcdTask
void SystemTask::drawTopLeft()
{
    if (IsAppletCloseRequested() || Func5CF6F8()) {
        return;
    }
    sead::ScopedCurrentHeapSetter setter(g_SystemTaskState.systemHeap);
    oml::framework::ProcessManager::Get()->Draw();
    // (armlink removed a call on net::Net::s_Instance)
    g3d::RenderShadow();
    sead::Viewport viewport;
    viewport.apply();
    g3d::DrawFirstScene(ssys::ma::lyt::Layout::DRAW_MODE_TOP_LEFT);
    Func6CAE04();
    Func566C3C();
    ssys::ma::lyt::LayoutMgr::Get()->DrawTopLeft();
    g3d::Draw(ssys::ma::lyt::Layout::DRAW_MODE_TOP_LEFT);
    if (BsSeadParticleDraw2D::s_pInstance != NULL) {
        BsSeadParticleDraw2D::s_pInstance->Func31C998();
    }
    // (the point gardenex::detail::systemTaskDrawAHook of libgarden)
    Func5A3E90();
}

// 0x001B7388 slot 0x68 | virtual slot, introduced by sead::UlcdTask
void SystemTask::drawTopRight()
{
    if (IsAppletCloseRequested() || Func5CF6F8()) {
        return;
    }
    sead::ScopedCurrentHeapSetter setter(g_SystemTaskState.systemHeap);
    sead::Viewport viewport;
    viewport.apply();
    g3d::DrawFirstScene(ssys::ma::lyt::Layout::DRAW_MODE_TOP_RIGHT);
    Func6CB22C();
    Func566C3C();
    ssys::ma::lyt::LayoutMgr::Get()->DrawTopRight();
    g3d::Draw(ssys::ma::lyt::Layout::DRAW_MODE_TOP_RIGHT);
    if (BsSeadParticleDraw2D::s_pInstance != NULL) {
        BsSeadParticleDraw2D::s_pInstance->Func31C998();
    }
    Func5A3F5C();
    g3d::EndFrame();
    // (armlink removed two calls on Wipe::s_pInstances[0] and [1])
}
