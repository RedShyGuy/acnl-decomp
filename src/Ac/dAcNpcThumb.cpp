// The Thumb part of AcNpc (the result of the initialization and the steps of the finalization).
#include "Ac/dAcNpc.h"
#include "applet/dErrEulaMgr.h"
#include "Bs/dBsNpcMgr.h"
#include "netgame/netgame_Api.h"

// 0x0010C669
void AcNpc::HandleInitializationResult(oml::framework::Result result)
{
    if (result == oml::framework::RESULT_SUCCESS) {
        if (Func7533C4()) {
            vf_0xE0();
            m_Flags.Set(FLAG_UNKNOWN_33, true);
        } else {
            m_Flags.Set(FLAG_UNKNOWN_33, false);
        }
    }
    DemoActor::HandleInitializationResult(result);
}

// 0x0010C6AD
bool AcNpc::EndFinalize()
{
    m_Audio.Stop();
    RemoveUnit();
    BsNpcMgr::ClearUnknown951180(this);
    if (BsNpcMgr::s_pInstance != NULL) {
        BsNpcMgr::s_pInstance->RemoveNpc(this);
    }
    return true;
}

// 0x0010C6E1
bool AcNpc::StartFinalize()
{
    if (m_Flags.Test(FLAG_UNKNOWN_32)) {
        NpcNetPacketMgr::Record* record = m_pNetRecord;
        if (record != NULL) {
            record->SetPlayer(netgame::PLAYER_NO_INVALID);
            ReleaseRecord(record, m_NetIndex);
        }
    }
    return true;
}

// 0x00304175
oml::framework::Result AcNpc::UpdateInitialize()
{
    const oml::framework::Result result = oml::framework::Process::Initialize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    m_Action.Initialize(this);
    m_HeadCtrl.Initialize(this);
    m_HeadCtrl.LookAtMyPlayer(0);
    return oml::framework::RESULT_SUCCESS;
}

// 0x003041A9
oml::framework::Result AcNpc::UpdateFinalize()
{
    m_Action.m_Particle.SetUserData(NULL);
    NpcNetPacketMgr::Record* record = m_pNetRecord;
    if (netgame::IsMultiPlayer() && m_Flags.Test(FLAG_NET) && !applet::ErrEulaMgr::s_pInstance->m_FB0 &&
        record != NULL) {
        if (netgame::GetMyPlayerNo() == record->owner) {
            if (record->state == NpcNetPacketMgr::STATE_1 || record->state == NpcNetPacketMgr::STATE_3) {
                vf_0xE4();
            }
            if (record->state == NpcNetPacketMgr::STATE_0) {
                ReleaseRecord(record, m_NetIndex);
                record->SetPlayer(netgame::PLAYER_NO_INVALID);
                vf_0xE0();
            }
            return oml::framework::RESULT_RETRY;
        }
        if (m_Flags.Test(FLAG_UNKNOWN_20)) {
            return oml::framework::RESULT_RETRY;
        }
    }
    return oml::framework::RESULT_SUCCESS;
}
