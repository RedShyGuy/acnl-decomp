// The Thumb part of AcNpcDemoDollBase (the steps of the initialization and finalization).
#include "Ac/dAcNpcDemoDollBase.h"
#include "Player/dPlayerApi.h"
#include "Human/dHumanAnimName.h"
#include "Human/dHumanModel.h"
#include "Npc/dNpcDemoDollTalkRecept.h"
#include "Sound/sound_Extern.h"

// 0x0010B869
bool AcNpcDemoDollBase::EndInitialize()
{
    if (!AcNpc::EndInitialize()) {
        return false;
    }
    if (m_IsState27) {
        m_Action.RequestState27(0);
    }
    if (m_IsTurnedToPlayer && PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true) != NULL) {
        const math::Angle16 angle = GetAngleToPlayer(netgame::PLAYER_NO_MY_NO);
        m_Rotation.y = angle;
        m_PrevRotation.y = angle;
    }
    if (m_IsLookingAtNothing) {
        m_HeadCtrl.LookAtNothing(1);
    }
    if (m_IsHeadHalfPitch) {
        m_pModel->m_HeadCtrl.m_IsHalfPitch = true;
    }
    return true;
}

// 0x0010B8D9
oml::framework::Result AcNpcDemoDollBase::UpdateInitialize()
{
    if (!LoadModel()) {
        return oml::framework::RESULT_RETRY;
    }
    m_Anims.waitId = HumanAnimName::NML_WAIT_1;
    const oml::framework::Result result = AcNpc::UpdateInitialize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (m_HasSequence && !s_Sequence.pRecept->Initialize()) {
        return oml::framework::RESULT_RETRY;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0010B92D
bool AcNpcDemoDollBase::StartInitialize()
{
    m_StartPosition = static_cast<const nn::math::VEC3&>(m_Position);
    if (!AcNpc::StartInitialize()) {
        return false;
    }
    if (m_HasSequence) {
        SetNetIndex(SEQUENCE_NET_INDEX);
    }
    return true;
}

// 0x0010B965
oml::framework::Result AcNpcDemoDollBase::UpdateFinalize()
{
    if (m_HasSequence && !s_Sequence.pRecept->Finalize()) {
        return oml::framework::RESULT_RETRY;
    }
    const oml::framework::Result result = AcNpc::UpdateFinalize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (!UnloadModel()) {
        return oml::framework::RESULT_RETRY;
    }
    return oml::framework::RESULT_SUCCESS;
}
