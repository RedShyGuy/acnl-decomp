// The Thumb part of AcNpcSp (the constructor and the steps of the initialization).
#include "Ac/dAcNpcSp.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "g3d/dSkeletalModel.h"
#include "Npc/dNpcModel.h"
#include "Npc/dNpcSpTalkRecept.h"
#include "Npc/npc_Extern.h"
#include "script/dStrSpNpcNameLabel.h"

extern const u16 g_AcNpcDefaultAnims[4];

// 0x00116D59
AcNpcSp::AcNpcSp(NpcTalkRecept* recept, NpcModel* model)
    : AcNpc(recept, model), m_pSpModel(model), m_Follower(this),
      m_ReturnDelegate(this, &AcNpcSp::TurnToReturnAngle), m_ReturnAngle(0), m_HasReturnAngle(false), m_IsGst(false),
      m_TailBone(-1)
{
    m_WaitTimer.value = 0;
    m_HeadTimer.value = 0;
    m_StuckFrames.value = 0;
    m_FailCount = 0;
}

// 0x00300751
bool AcNpcSp::StartInitialize()
{
    const stage::NpcInfo* info = Func10C71C(reinterpret_cast<const stage::NpcInfo*>(GetArg()), NULL);
    const bool isGst = vf_0xB4();
    if (isGst) {
        SetArg(reinterpret_cast<u32>(&s_GstInfo));
    }
    if (!AcNpc::StartInitialize()) {
        return false;
    }
    if (isGst && info != NULL) {
        const UnknownA8513C::Entry* entry = g_UnknownA8513C.Find(info->model);
        if (entry != NULL && entry->villager >= 0) {
            SetNetIndex(entry->villager + 25);
        }
    }
    return true;
}

// 0x00303F21
bool AcNpcSp::EndInitialize()
{
    if (!AcNpc::EndInitialize()) {
        return false;
    }
    m_Follower.Setup(m_pModel);
    const UnknownA8513C::Entry* entry = g_UnknownA8513C.Find(m_Info.model);
    if (entry != NULL) {
        const s32 name = GetRecept()->m_Name;
        if (vf_0xB4()) {
            static_cast<NpcSpTalkRecept*>(m_pRecept)->m_Name = STR_SPNPC_NAME_WISP;
        } else if (name == -1) {
            static_cast<NpcSpTalkRecept*>(m_pRecept)->m_Name = entry->replyNumber;
        }
        static_cast<NpcSpTalkRecept*>(m_pRecept)->m_Voice = entry->voice;
        m_Audio.SetFootstepSize(entry->footstepSize);
    }
    if (vf_0xB4()) {
        m_Anims.SetSlow(g_AcNpcDefaultAnims[0]);
        m_Anims.SetMiddle(g_AcNpcDefaultAnims[0]);
        m_Anims.SetFast(g_AcNpcDefaultAnims[0]);
        m_TailBone = m_pModel->m_Model.GetBoneIndex(s_Params.tailBone);
    }
    return true;
}
