// The Thumb part of AcPlayer (the result of the initialization, the loading of the model and the steps of the
// finalization).
#include "Ac/dAcPlayer.h"
#include "ftr/dFtrApi.h"
#include "Player/dPlayerApi.h"
#include "Player/player_Extern.h"
#include "Other/dToolBankExtern.h"
#include "Sv/dSvApi.h"
#include "netgame/dGameGlobals.h"
#include "Audio/bgm/dBgmTrackMixer.h"
#include "stage/dTransitionMgr.h"

// 0x001170A5 slot 0x10
void AcPlayer::HandleInitializationResult(oml::framework::Result result)
{
    m_Unknown86C = m_Rotation.y.value;
    DemoActor::HandleInitializationResult(result);
}

// 0x001170B9 slot 0x7C
oml::framework::Result AcPlayer::UpdateInitialize()
{
    const bool isMale = m_ActionFlags.Test(ACTION_FLAG_IS_MALE);
    const bool isBothFaces = !(m_Unknown1B0 & 2);
    const SvPlayerAppearance* appearance = GetNetPlayerAppearance(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (appearance == NULL) {
        return oml::framework::RESULT_RETRY;
    }
    const SvPlayer* player = SvGetNetPlayerEntry(static_cast<netgame::PlayerNo>(m_PlayerNo));
    if (player == NULL) {
        return oml::framework::RESULT_RETRY;
    }
    // (the face with the bee stings)
    if (!m_Model.LoadAppearance(appearance, isMale, true, player->playerFlags.hasBeeSting, isBothFaces, m_PlayerNo)) {
        return oml::framework::RESULT_RETRY;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00117175 slot 0x84
bool AcPlayer::StartFinalize()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        Func4DF040(0);
    }
    m_Unk = 0;
    m_BeanEffect.SetUserData(NULL);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        // (not when the next stage takes the player back to a stored position)
        const stage::ReturnPoint* ret = &stage::GetTransitionMgr()->m_Return;
        const bool isLeaving = ret->stage == stage::NAME_NONE || !ret->isFromPlayer;
        if (m_State.flags2.Test(PlayerState::FLAG2_SITTING) && isLeaving) {
            ftr::ReleaseSeat2(this);
        }
        if (m_State.flags2.Test(PlayerState::FLAG2_SLEEPING) && isLeaving) {
            ftr::ReleaseSeat(this);
        }
    }
    if (m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_31)) {
        m_ActionFlags.Clear(ACTION_FLAG_UNKNOWN_31);
        m_State.flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        m_State.flags.Set(PlayerState::FLAG_SWIMMING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
        m_State.flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        m_State.chairDist = 0;
    }
    ReleaseMix();
    RemoveMixOnce(audio::bgm::TrackMixer::MIX_UNKNOWN_41);
    RemoveMixOnce(audio::bgm::TrackMixer::MIX_UNKNOWN_40);
    RemoveMixOnce(audio::bgm::TrackMixer::MIX_UNKNOWN_42);
    RemoveMixOnce(audio::bgm::TrackMixer::MIX_MEGAPHONE);
    EndFanfares(0);
    m_Audio.Stop();
    if (m_IsSlingshotSoundOn != 0) {
        m_IsSlingshotSoundOn = 0;
        m_SlingshotAudio.Stop();
    }
    EndOwnDemoOrder5();
    PlayerSetActor(static_cast<netgame::PlayerNo>(m_PlayerNo), NULL);
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        m_State.flags2.Set(PlayerState::FLAG2_DIALOG, m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL));
        g_PlayerWork.own.savedStateFlags2 = m_State.flags2.m_Bits;
    }
    (this->*s_ActionFuncs[m_CurrentAction].end)(static_cast<PlayerAction::Name>(0), &m_State);
    UpdateOwnState();
    return true;
}

// 0x0011715D slot 0x88
oml::framework::Result AcPlayer::UpdateFinalize()
{
    if (m_Model.Unload()) {
        return oml::framework::RESULT_SUCCESS;
    }
    return oml::framework::RESULT_RETRY;
}

// 0x00117125 slot 0x8C
bool AcPlayer::EndFinalize()
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED) && m_ActionFlags.Test(ACTION_FLAG_IS_OUTDOOR)) {
        g_PlayerWork.unkFlags.Clear(PlayerWork::UNK_FLAG_1);
    }
    SetUnkFlag2IfOutdoor();
    return true;
}
