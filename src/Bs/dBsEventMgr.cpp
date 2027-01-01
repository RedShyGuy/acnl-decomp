#include "Bs/dBsEventMgr.h"
#include "Player/dPlayerWork.h"
#include "Audio/bgm/dBgmTrackMixer.h"
#include "Camera/camera_Api.h"
#include "demo/demo_Api.h"
#include "event/event_Api.h"
#include "event/event_Extern.h"
#include "netgame/netgame_Api.h"
#include "script/dMgr.h"
#include "script/dTalkSystem.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"
#include "time/time_Api.h"

namespace event {
// (the manager of the running event; its data lies between that of BsDemoCancelMgr and fgobj)
// 0x0094FE58
BsEventMgr* g_pEventMgr;
} // namespace event

namespace {

// the frames between two checks of the event
const s32 CHECK_FRAMES = 30;
// the voice of the announcer
const u8 ANNOUNCER_VOICE = 28;
// the countdown: the camera tilts up in the first seconds of a full hour
const s8 TILT_LAST_SECOND = 5;

// the end of the event: back to the start
inline void ResetEvent(BsEventMgr* mgr)
{
    mgr->m_Number = 0;
    mgr->m_State = BsEventMgr::STATE_WAIT;
    event::SetFlag1();
    mgr->m_Timer = 0;
}

// the announcement of m_Number (SYS_Announce)
inline void StartAnnouncement(BsEventMgr* mgr)
{
    const s32 number = mgr->m_Number;
    mgr->m_Recept.SetFile("SYS_Announce");
    mgr->m_Recept.SetNumberText(number);
    script::TalkSystem* talk = script::Mgr::s_pInstance->GetTalk();
    talk->SetRecept(&mgr->m_Recept);
    talk->Next(true);
}

// the player of the game has finished the first day
inline bool HasFinishedFirstDay()
{
    SvPlayer* player = PlayerGetOwnSvPlayer();
    return player != NULL && player->playerFlags.finishedFirstDay;
}

} // namespace

// 0x0018F618
void BsEventMgr::UpdatePhase()
{
    if (--m_Timer >= 0) {
        return;
    }
    if (!event::Func58EEB4()) {
        ResetEvent(this);
        return;
    }
    switch (event::GetCurrentPhase()) {
    case 0:
        break;
    case 1:
        m_Number = event::GetCurrentScheduleA();
        demo::MakeOrder11();
        m_State = STATE_ANNOUNCE;
        return;
    case 2:
        m_Number = event::GetCurrentScheduleB();
        demo::MakeOrder11();
        m_State = STATE_ANNOUNCE;
        return;
    case 3:
        if (event::GetCurrentScheduleFlag()) {
            m_State = STATE_WAIT_END;
        }
        break;
    default:
        if (event::Func58F5BC()) {
            m_State = STATE_WAIT_END;
        } else {
            ResetEvent(this);
        }
        break;
    }
    m_Timer = CHECK_FRAMES;
}

// 0x0018F6F4
void BsEventMgr::UpdateCountdown()
{
    if (!demo::CheckOrder(demo::ORDER_11, false)) {
        demo::MakeOrder11();
        return;
    }
    if (m_Recept.m_pOwner != NULL) {
        if (!m_Recept.m_pOwner->IsFinished()) {
            return;
        }
        script::Mgr::s_pInstance->GetTalk()->ReleaseRecept();
        demo::EndOrder11();
        ResetEvent(this);
        return;
    }
    if (event::IsActive(event::EVENT_ID_COUNTDOWN)) {
        // (the countdown music pauses for the announcement)
        const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
        audio::bgm::GetTrackMixer()->RemoveMix(audio::bgm::TrackMixer::MIX_UNKNOWN_44);
        audio::bgm::GetTrackMixer()->RemoveMix(audio::bgm::TrackMixer::MIX_UNKNOWN_45);
        audio::bgm::GetTrackMixer()->SkipMix(audio::bgm::TrackMixer::MIX_UNKNOWN_36);
        if (audio::bgm::GetTrackMixer()->IsMixActive(audio::bgm::TrackMixer::MIX_UNKNOWN_43)) {
            audio::bgm::GetTrackMixer()->RemoveMix(audio::bgm::TrackMixer::MIX_UNKNOWN_43);
        } else {
            audio::bgm::GetTrackMixer()->SkipMix(audio::bgm::TrackMixer::MIX_UNKNOWN_43);
        }
        if (static_cast<u8>(date->minute) == 0 && date->second <= TILT_LAST_SECOND) {
            camera::StartUpwardTiltNow();
        }
    }
    StartAnnouncement(this);
}

// 0x0018F884
void BsEventMgr::UpdateAnnounce()
{
    if (event::g_Unknown94EDF8 != 0) {
        return;
    }
    if (demo::CheckOrder(demo::ORDER_11, false)) {
        if (m_Recept.m_pOwner != NULL) {
            if (!m_Recept.m_pOwner->IsFinished()) {
                return;
            }
            script::Mgr::s_pInstance->GetTalk()->ReleaseRecept();
            demo::EndOrder11();
            if (event::GetCurrentScheduleC()) {
                m_State = STATE_WAIT_END;
                event::SetFlag0();
            } else {
                ResetEvent(this);
            }
            return;
        }
        StartAnnouncement(this);
        return;
    }
    if (--m_Timer >= 0) {
        demo::MakeOrder11();
        return;
    }
    switch (event::GetCurrentPhase()) {
    case 0:
        m_State = STATE_PHASE;
        return;
    case 1:
        break;
    case 2:
        m_Number = event::GetCurrentScheduleB();
        break;
    default:
        ResetEvent(this);
        return;
    }
    m_Timer = CHECK_FRAMES;
    demo::MakeOrder11();
}

// 0x0018F9BC
void BsEventMgr::UpdateWait()
{
    if (event::GetFlag1()) {
        return;
    }
    if (--m_Timer >= 0) {
        return;
    }
    if (!event::Func58EEB4()) {
        m_Timer = CHECK_FRAMES;
        return;
    }
    m_State = event::Func58F5BC() ? STATE_WAIT_END : STATE_PHASE;
}

// 0x0018FA1C
oml::framework::Result BsEventMgr::Initialize()
{
    if (event::g_pEventMgr != NULL) {
        return oml::framework::RESULT_FAIL;
    }
    m_IsActive = HasFinishedFirstDay();
    m_Timer = 0;
    return oml::framework::RESULT_SUCCESS;
}

// 0x0018FA70
void BsEventMgr::Reset()
{
    m_Number = 0;
    m_State = STATE_WAIT;
    m_Timer = 0;
}

// 0x0018FA84
oml::framework::Result BsEventMgr::Calc()
{
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return oml::framework::RESULT_SUCCESS;
    }
    if (!m_IsActive) {
        if (!HasFinishedFirstDay()) {
            return oml::framework::RESULT_SUCCESS;
        }
        m_IsActive = true;
    }
    (this->*s_StateFuncs[m_State])();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0018FB20
oml::framework::Result BsEventMgr::Finalize()
{
    if (event::g_pEventMgr == this) {
        event::g_pEventMgr = NULL;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0018FB40
void BsEventMgr::UpdateWaitEnd()
{
    if (--m_Timer >= 0) {
        return;
    }
    if (event::GetCurrentPhase() != 4) {
        m_Timer = CHECK_FRAMES;
        return;
    }
    m_Number = event::GetCurrentScheduleC();
    m_State = STATE_COUNTDOWN;
    demo::MakeOrder11();
}

// 0x0018FB88
BsEventMgr::BsEventMgr() : m_State(STATE_WAIT), m_Number(0), m_IsActive(false)
{
}

// 0x0018FBE4
// 0x0018FBC0 (deleting dtor)
BsEventMgr::~BsEventMgr()
{
    // (only the members are destroyed)
}

// 0x00316D78
// 0x0018FA0C (deleting dtor)
BsEventMgr::Recept::~Recept()
{
    // (only the base is destroyed)
}

// 0x0070B2C0
void BsEventMgr::Recept::GetVoices(sead::CheckedArray<u8, 4>* voices)
{
    voices->mBuffer[0] = ANNOUNCER_VOICE;
}
