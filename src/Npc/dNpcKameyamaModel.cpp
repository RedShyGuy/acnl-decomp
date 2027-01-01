#define virtual __attribute__((notailcall)) virtual
#include "Npc/dNpcSimpleModel.h"
#undef virtual
#include "Npc/dNpcKameyamaModel.h"
#include "Human/dHumanAnimName.h"
#include "Human/human_Extern.h"

// The special model destructors call the NpcModel destructor directly through the inline empty base destructor.
inline NpcSimpleModel::~NpcSimpleModel()
{
}

// ctor address unknown
NpcKameyamaModel::NpcKameyamaModel()
{
}

// 0x002BB3E0 slot 0x00 | virtual slot, introduced by HumanModel
bool NpcKameyamaModel::PlayAnim(u16 id, u32 playMode, u32 flags, f32 frame, f32 speed, f32 duration, bool* changed,
                                u8 morphType)
{
    bool isChanged = false;
    if (changed == NULL) {
        changed = &isChanged;
    }
    const bool result = NpcModel::PlayAnim(id, playMode, flags, frame, speed, duration, changed, morphType);
    if (*changed == true && m_IsNetAnim) {
        u32 slot = 2;
        m_PrevAnimIds[2] = m_AnimIds[2];
        m_AnimIds[2] = HumanAnimName::NET_WAIT_1;
        m_Anim.ChangeAnim(slot, Func770970(&g_HumanAnimTable, m_AnimIds[2])->anim0, 0, duration);
        // the original loads the element pointer through a literal of this address
        m_Anim.AssignBones(2, *reinterpret_cast<const char* const*>(0x00953D4C));
    }
    return result;
}

// 0x002BB49C
void NpcKameyamaModel::SetNetAnim(bool isNet)
{
    m_IsNetAnim = isNet;
    SetMeshVisible("net", isNet);
}

// 0x002BB4C0 slot 0x1C | slot vf_0x1C of HumanModel
NpcKameyamaModel::~NpcKameyamaModel()
{
    // (only the base is destroyed)
}
