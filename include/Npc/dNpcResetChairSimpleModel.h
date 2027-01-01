#pragma once

#include "decomp.h"
#include "Npc/dNpcSimpleModel.h"

// the chair the model sits on (only the skeletal model is known; name is ours)
struct NpcResetChair
{
    u8 _0[0x50];               // 0x00
    g3d::SkeletalModel m_Model; // 0x50

    // the world matrix of a bone of the chair (inline; name is ours)
    bool GetBoneMatrix(nn::math::MTX34* out, s32 boneIdx) const { return m_Model.GetBoneWorldMatrix(out, boneIdx); }
};

// RTTI 24NpcResetChairSimpleModel @ 0x008CD018
// vtable 0x008F78E4 (vptr 0x008F78EC), offset_to_top 0, 20 entries
class NpcResetChairSimpleModel : public ::NpcSimpleModel
{
public:
    NpcResetChairSimpleModel(); // ctor address unknown
    virtual ~NpcResetChairSimpleModel(); // 0x0033E810 slot 0x1C | slot vf_0x1C of HumanModel
    // 0x0033E800 slot 0x20 | slot vf_0x20 of HumanModel (deleting dtor)
    // the world matrix follows a bone of the chair, moved by the offset
    void SetMtx(const nn::math::MTX34* mtx); // 0x0033E758 slot 0x24

    nn::math::VEC3 m_ChairOffset; // 0x4D4
    u8 m_Unknown4E0[4];           // 0x4E0
    NpcResetChair* m_pChair;      // 0x4E4 (NULL: none)
};
ASSERT_OFFSET(NpcResetChairSimpleModel, m_ChairOffset, 0x4D4);
ASSERT_OFFSET(NpcResetChairSimpleModel, m_pChair, 0x4E4);
