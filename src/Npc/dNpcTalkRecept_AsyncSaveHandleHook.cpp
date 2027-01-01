#include "applet/dErrEulaMgr.h"
#include "netgame/dNetGameMgr.h"
#include "Npc/dNpcTalkRecept.h"
#include "Npc/npc_Extern.h"
#include "script/dTalkSystem.h"
#include "Sv/dSvStepInner.h"

// 0x00237928 slot 0x00
bool NpcTalkRecept::AsyncSaveHandleHook::invoke()
{
    switch (m_Step) {
    case 0:
        if (m_pStep->m_Result == 0) {
            m_pStep->Start();
            env::RequestUpdateIn(1);
            m_Step++;
        }
        return false;
    case 1: {
        NpcTalkRecept* recept = s_pCheckRecept;
        if (!m_pStep->m_IsDone || !recept->ITalkRecept::GetOwner()->CanQuit(false)) {
            env::RequestUpdateIn(1);
            return false;
        }
        m_Result = m_pStep->m_Result;
        if (m_pCallback != NULL) {
            m_pCallback(recept, m_Result);
        } else if (m_Result != SvStepInner::RESULT_OK) {
            if (applet::ErrEulaMgr::IsInputBlocked()) {
                return false;
            }
            netgame::NetGameMgr::s_pInstance->unk_0x132B4 = true;
            if (!netgame::NetGameMgr::s_pInstance->StopNetAndConnection()) {
                return false;
            }
            const s32 detail = m_pStep->m_Detail;
            if (detail != -1) {
                recept->SetError(sead::FixedSafeString<32>(sead::SafeStringBase<char>("SYS_Save")), detail);
                recept->m_Flags.Set(FLAG_RETURN_TO_LOAD, true);
            }
            netgame::NetGameMgr::s_pInstance->unk_0x132B4 = false;
        }
        m_pStep->m_Result = 0;
        m_pStep->m_IsDone = false;
        return true;
    }
    }
    return false;
}
