#include "Other/dUlcdFramework.h"
#include "Bs/dBsFtrMgr_TvMgr.h"
#include "Bs/dBsShadowMapMgr.h"
#include "Other/dSystemTaskExtern.h"
#include "cfl/dCfl.h"
#include "nn/gx/gx_Api.h"
#include "sead/seadDualScreenMethodTreeMgr.h"
#include "sead/seadFrameBuffer.h"
#include "sead/seadFrameBufferCtr.h"
#include "sead/seadGraphics.h"
#include "sead/RuntimeTypeInfo/seadDerive.h"
#include "sead/seadUlcdMethodTreeMgr.h"

// 0x009539D8
UlcdFramework* UlcdFramework::s_pInstance = NULL;

// 0x0011D148
UlcdFramework::UlcdFramework(const CreateArg& arg)
    : sead::UlcdDoubleCmdGameFrameworkCtrNw4c(arg), m_IsRendering3D(true), m_Unknown169(0), m_Cmdlist(0),
      m_RequestedDisplayMode(0)
{
    s_pInstance = this;
}

// (inline; name is ours)
inline void UlcdFramework::runOwnCmdlist_()
{
    sead::Graphics::s_pInstance->lockDrawContext();
    GLint current;
    nngxGetCmdlistParameteri(0x207, &current);
    nngxBindCmdlist(m_Cmdlist);
    nngxClearCmdlist();
    // (the cache of the bound frame buffer is invalidated)
    sead::FrameBufferCtr::s_BoundGrFrameBuffer.m_ColorBuffer.m_VirtualAddr = 0;
    getMethodFrameBuffer(3)->bind();
    nngxFlush3DCommand();
    nngxRunCmdlist();
    nngxBindCmdlist(current);
    sead::Graphics::s_pInstance->unlockDrawContext();
    nngxWaitCmdlistDone();
}

// 0x0024EFF4
void UlcdFramework::swapBuffer_()
{
    if (IsAppletCloseRequested() || Func5CF6F8()) {
        return;
    }
    if (mFrameCount <= 0) {
        return;
    }
    nngxBindCmdlist(mCmdLists[1 - mCmdListIndex]);
    {
        // (in a block of its own: the call at the end is a tail call)
        GLint isRunning;
        nngxGetCmdlistParameteri(0x201, &isRunning);
        if (isRunning != 0) {
            nngxWaitCmdlistDone();
        }
    }
    nngxStopCmdlist();
    nngxClearCmdlist();
    cfl::Update();
    if (BsShadowMapMgr::s_pInstance != NULL) {
        BsShadowMapMgr::ClearMap();
    }
    Func5CF954();
    if (Func5CF874()) {
        runOwnCmdlist_();
    }
    FtrTvMgr::UpdateScreenTexture();
    const s32 index = (mDisplayBufferIndex + 2) % 3;
    nngxActiveDisplay(0x400);
    nngxBindDisplaybuffer(mTopDisplayBuffers3[index]);
    nngxActiveDisplay(0x410);
    nngxBindDisplaybuffer(mRightDisplayBuffers[index]);
    nngxActiveDisplay(0x401);
    nngxBindDisplaybuffer(mBtmDisplayBuffers3[index]);
    nngxBindCmdlist(mCmdLists[mCmdListIndex]);
}

// 0x0024F17C (name is ours)
UlcdFramework* UlcdFramework::GetInstance()
{
    return s_pInstance;
}

// 0x0024F18C
void UlcdFramework::waitForVBlank_()
{
    DoubleCmdGameFrameworkCtrNw4c::waitForVBlank_();
    if (m_RequestedDisplayMode != 0) {
        // the display mode of the top screen: 3D or 2D (the values of setUlcdEnable)
        nngxSetDisplayMode(m_RequestedDisplayMode > 0 ? 0x702 : 0x700);
        m_RequestedDisplayMode = 0;
    }
}

// 0x0024F1C0
void UlcdFramework::clearFrameBuffers_(int methodType)
{
    if (m_IsRendering3D) {
        GameFrameworkCtrNw4c::clearFrameBuffers_(methodType);
    }
}

// 0x0024F1D4
void UlcdFramework::initRun_(sead::Heap* heap)
{
    UlcdDoubleCmdGameFrameworkCtrNw4c::initRun_(heap);
    sead::Graphics::s_pInstance->lockDrawContext();
    GLint current;
    nngxGetCmdlistParameteri(0x207, &current);
    nngxGenCmdlists(1, &m_Cmdlist);
    nngxBindCmdlist(m_Cmdlist);
    nngxCmdlistStorage(128, 8);
    nngxClearCmdlist();
    nngxBindCmdlist(current);
    sead::Graphics::s_pInstance->unlockDrawContext();
}

// 0x0024F238
void UlcdFramework::procDraw_()
{
    sead::UlcdMethodTreeMgr* mgr = sead::DynamicCast<sead::UlcdMethodTreeMgr>(mMethodTreeMgr);
    mTopFrameBuffer->bind();
    clearFrameBuffers_(sead::UlcdMethodTreeMgr::METHOD_LEFT_APP_DRAW);
    mgr->drawTopLeft();
    presentTopLeft_();
    mTopFrameBuffer->bind();
    clearFrameBuffers_(sead::UlcdMethodTreeMgr::METHOD_RIGHT_APP_DRAW);
    mgr->drawTopRight();
    presentTopRight_();
    mBtmFrameBuffer->bind();
    clearFrameBuffers_(sead::DualScreenMethodTreeMgr::METHOD_BTM_APP_DRAW);
    mgr->drawBtm();
    presentBtm_();
    mTopFrameBuffer->bind();
}

// 0x0024F380 slot 0x08
// 0x0024F354 (deleting dtor)
UlcdFramework::~UlcdFramework()
{
    s_pInstance = NULL;
}

// 0x00543044 slot 0x58
void UlcdFramework::waitStartDisplayLoop_()
{
    GameFramework::waitStartDisplayLoop_();
}

// 0x0054DAEC slot 0x64
void UlcdFramework::procFrame_()
{
    DoubleCmdGameFrameworkCtrNw4c::procFrame_();
}
