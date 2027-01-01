#include "Ac/dAcPhotoMgr.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuReaction.h"
#include "Bs/dBsMenuTab.h"
#include "demo/demo_Api.h"
#include "oml/framework/dProcess.h"
#include "Photo/dMgr.h"
#include "Player/dPlayerWork.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "stage/dTransitionMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"
#include "script/dMgr.h"
#include "script/dNpcObjCommonLabel.h"
#include "script/dTalkSystem.h"

namespace {
// the frames of STATE_START and of STATE_OPEN_PASSPORT
const s32 WAIT_FRAMES = 20;
// the frames of the countdown: the numbers 3, 2 and 1, the photo
const s32 COUNT_3_FRAME = 30;
const s32 COUNT_2_FRAME = 60;
const s32 COUNT_1_FRAME = 90;
const s32 COUNT_END_FRAME = 120;
} // namespace

// 0x0018E2D4
AcPhotoMgr::AcPhotoMgr()
    : m_State(STATE_ORDER), m_NextState(STATE_NONE), m_Timer(0), m_UnknownE8(0), m_IsReactionOpen(false),
      m_IsReactionLocked(false), m_pShutterFunc(NULL)
{
}

// 0x0018E45C
// 0x0018E3E4 (deleting dtor)
// 0x00771D50 (thunk)
// 0x00771CDC (deleting thunk)
AcPhotoMgr::~AcPhotoMgr()
{
    // (only the bases and the members are destroyed)
}

// 0x0018DEF0 (name is ours)
void AcPhotoMgr::BeginShutter()
{
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL) {
        photo::Mgr::s_pInstance->CaptureTpcPicture(&player->hasTpcPic);
    }
    m_pShutterFunc = &AcPhotoMgr::CalcShutter;
    m_Shutter.Start();
    SoundMgr::PlaySound(SE_SYS_PHOTO_BOX_SHUTTER, 0.0f);
}

// 0x0018DBEC (name is ours)
void AcPhotoMgr::CalcShutter()
{
    if (m_Shutter.IsActive()) {
        m_Shutter.Calc();
        if (m_Shutter.IsDone()) {
            m_Shutter.Stop();
            m_pShutterFunc = NULL;
        }
    }
}

// 0x0018DC40
// 0x00771C78 (thunk)
void AcPhotoMgr::OnPageEnd(u8)
{
    if (m_State == STATE_TALK) {
        GetOwner()->RequestQuit(0, false, false);
    }
}

// 0x0018DC70 (name is ours)
void AcPhotoMgr::UpdateTalk()
{
    bool isTalkDone = false;
    if (m_Timer > 0 && GetOwner()->IsClosed()) {
        isTalkDone = true;
    }
    bool isReady = false;
    if (!m_IsReactionOpen) {
        isReady = true;
    } else if ((BsMenuTab::s_Flags & BsMenuTab::MENU_IN_DONE) != 0) {
        if (isTalkDone) {
            // (the menu may be used again after the talk)
            if (!m_IsReactionLocked) {
                isReady = true;
            } else if (BsMenuMgr::s_pInstance->m_pBsMenuReaction != NULL) {
                BsMenuMgr::s_pInstance->m_pBsMenuReaction->SetLocked(false);
                m_IsReactionLocked = false;
                isReady = true;
            }
        } else if (!m_IsReactionLocked && BsMenuMgr::s_pInstance->m_pBsMenuReaction != NULL) {
            BsMenuMgr::s_pInstance->m_pBsMenuReaction->SetLocked(true);
            m_IsReactionLocked = true;
        }
    }
    if (isTalkDone && isReady) {
        m_NextState = STATE_COUNT;
    }
}

// 0x0018DD3C (name is ours)
void AcPhotoMgr::BeginTalk()
{
    m_Frame.ResetCount();
    GetOwner()->Next(true);
    if (!m_IsReactionOpen) {
        bool isOpen = false;
        const SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player != NULL && player->emotes.HasAny()) {
            isOpen = BsMenuMgr::OpenReaction(0, false);
        }
        m_IsReactionOpen = isOpen;
    }
}

static inline void SetHasTpcPicture(SvPlayerFlags& flags)
{
    flags.hasTpcPicture = 1;
}

// 0x0018DDAC (name is ours)
void AcPhotoMgr::UpdatePassport()
{
    if (BsMenuMgr::IsPassportForPhotoOpen()) {
        return;
    }
    u8 next;
    if (BsMenuMgr::s_Result == 0) {
        // the photo is taken again
        next = STATE_TALK;
    } else {
        SetHasTpcPicture(SvGetCurrentPlayer()->playerFlags);
        next = STATE_CLOSE;
    }
    m_NextState = next;
}

// 0x0018DDF8 (name is ours)
void AcPhotoMgr::UpdateClose()
{
    if (BsMenuMgr::IsAllMenusClosed()) {
        m_NextState = STATE_END;
    }
}

// 0x0018DE14 (name is ours)
void AcPhotoMgr::UpdateShutter()
{
    if (m_pShutterFunc != NULL) {
        (this->*m_pShutterFunc)();
    }
    if (m_pShutterFunc == NULL) {
        if (m_IsReactionOpen && !m_IsReactionLocked && BsMenuMgr::s_pInstance->m_pBsMenuReaction != NULL) {
            BsMenuMgr::s_pInstance->m_pBsMenuReaction->SetLocked(true);
            m_IsReactionLocked = true;
        }
        m_NextState = STATE_OPEN_PASSPORT;
    }
}

// 0x0018DEC0 (name is ours)
void AcPhotoMgr::BeginPassport()
{
    // empty (in the original too)
}

static inline void SetMenuFlag(u32& flags, u32 bit)
{
    flags |= bit;
}

// 0x0018DEC4 (name is ours)
void AcPhotoMgr::BeginClose()
{
    if (m_IsReactionOpen) {
        SetMenuFlag(BsMenuTab::s_Flags, BsMenuTab::MENU_OUT);
        m_IsReactionOpen = false;
    }
}

// 0x0018DF54 (name is ours)
void AcPhotoMgr::BeginOrder()
{
    // empty (in the original too)
}

// 0x0018DF58 (name is ours)
void AcPhotoMgr::UpdateStart()
{
    if (m_Timer >= WAIT_FRAMES) {
        m_NextState = STATE_TALK;
    }
}

// 0x0018DF6C (name is ours)
void AcPhotoMgr::UpdateCount()
{
    if (m_Timer == COUNT_3_FRAME) {
        SoundMgr::PlaySound(SE_SYS_PHOTO_BOX_COUNT_3, 0.0f);
        m_Frame.StartCount();
    } else if (m_Timer == COUNT_2_FRAME) {
        SoundMgr::PlaySound(SE_SYS_PHOTO_BOX_COUNT_2, 0.0f);
        m_Frame.CountDown();
    } else if (m_Timer == COUNT_1_FRAME) {
        SoundMgr::PlaySound(SE_SYS_PHOTO_BOX_COUNT_1, 0.0f);
        m_Frame.CountDown();
    }
    if (m_Timer >= COUNT_END_FRAME) {
        m_Frame.CountDown();
        m_NextState = STATE_SHUTTER;
    }
}

// 0x0018E024 (name is ours)
void AcPhotoMgr::UpdateEnd()
{
    // empty (in the original too)
}

// 0x0018E028 (name is ours)
void AcPhotoMgr::UpdateOpenPassport()
{
    if (m_Timer <= WAIT_FRAMES) {
        return;
    }
    if (m_IsReactionOpen) {
        BsMenuMgr::OpenNextPassportForPhoto();
        m_NextState = STATE_WAIT_PASSPORT;
    } else if (BsMenuMgr::IsAllMenusClosed()) {
        BsMenuMgr::OpenPassportForPhoto();
        m_NextState = STATE_WAIT_PASSPORT;
    }
}

// 0x0018E07C (name is ours)
void AcPhotoMgr::BeginStart()
{
    script::Mgr::s_pInstance->GetTalk()->SetRecept(this);
    SetFile("NPC_Obj_Common");
}

// 0x0018E0BC (name is ours)
void AcPhotoMgr::BeginCount()
{
    // empty (in the original too)
}

// 0x0018E0C0 (name is ours)
void AcPhotoMgr::BeginEnd()
{
    script::Mgr::s_pInstance->GetTalk()->ReleaseRecept();
    stage::GetTransitionMgr()->TransitionByEntrance(0, 0, 0, 1, 1);
}

// 0x0018E104 (name is ours)
void AcPhotoMgr::BeginOpenPassport()
{
    // empty (in the original too)
}

// 0x0018E108 (name is ours)
void AcPhotoMgr::UpdateWaitPassport()
{
    if (BsMenuMgr::IsPassportForPhotoOpen()) {
        m_NextState = STATE_PASSPORT;
    }
}

// 0x0018E124 (name is ours)
void AcPhotoMgr::BeginWaitPassport()
{
    // empty (in the original too)
}

// 0x0052CB80
void AcPhotoMgr::UpdateOrder()
{
    demo::MakeOrderDefaultTalk(this);
}

// 0x0018E128
// 0x00771CAC (thunk)
void AcPhotoMgr::OnMessage(script::TalkLabel* message)
{
    if (m_State == STATE_TALK) {
        message->SetNumber(NPC_OBJ_COMMON_PHOTO_BOOTH_READY);
    } else if (m_State == STATE_WAIT_PASSPORT) {
        message->SetNumber(NPC_OBJ_COMMON_UNKNOWN_45);
    }
}

// 0x0018E15C
oml::framework::Result AcPhotoMgr::Draw()
{
    m_Frame.Register();
    if (m_State == STATE_SHUTTER) {
        m_Shutter.Register();
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0018E188
oml::framework::Result AcPhotoMgr::Initialize()
{
    if (!m_Frame.Initialize()) {
        return oml::framework::RESULT_RETRY;
    }
    SetIndexOnly(0);
    m_State = STATE_ORDER;
    m_NextState = STATE_NONE;
    m_UnknownE8 = 0;
    m_IsReactionOpen = false;
    m_IsReactionLocked = false;
    SetFlag3();
    m_Shutter.Initialize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0018E1E8
oml::framework::Result AcPhotoMgr::Calc()
{
    if (m_NextState != STATE_NONE) {
        m_State = m_NextState;
        m_NextState = STATE_NONE;
        m_Timer = 0;
        (this->*s_BeginFuncs[m_State])();
    }
    (this->*s_UpdateFuncs[m_State])();
    m_Timer++;
    m_Frame.Calc();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0018E2A0
oml::framework::Result AcPhotoMgr::Finalize()
{
    m_Shutter.UnbindAllAnimation();
    m_Frame.Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0018E2C4
void AcPhotoMgr::vf_0x50(u8 message, netgame::PlayerNo)
{
    if (message == 4) {
        m_NextState = STATE_START;
    }
}
