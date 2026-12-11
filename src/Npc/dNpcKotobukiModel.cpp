#include "Npc/dNpcKotobukiModel.h"
#include "Human/dHumanAnimName.h"
#include "Human/human_Extern.h"

// 0x002BB4CC
bool NpcKotobukiModel::PlayAnim(u16 id, u32 playMode, u32 flags, f32 frame, f32 speed, f32 duration, bool* changed,
                                u8 morphType)
{
    bool isChanged = false;
    if (changed == NULL) {
        changed = &isChanged;
    }
    const bool result = NpcModel::PlayAnim(id, playMode, flags, frame, speed, duration, changed, morphType);
    if (*changed) {
        m_PrevAnimIds[ANIM_SLOT_STICK] = m_AnimIds[ANIM_SLOT_STICK];
        m_AnimIds[ANIM_SLOT_STICK] = HumanAnimName::TTL_STICK_1;
        m_Anim.ChangeAnim(ANIM_SLOT_STICK, Func770970(&g_HumanAnimTable, HumanAnimName::TTL_STICK_1)->anim0, 0, duration);
        m_Anim.AssignBones(ANIM_SLOT_STICK, s_BoneNames[BONE_NAME_R_ARM_1]);
    }
    return result;
}

// 0x002BB58C
// 0x002BB57C (deleting dtor)
NpcKotobukiModel::~NpcKotobukiModel()
{
    // (only the base is destroyed)
}
