// (the headers of dSkeletalModel.h first, so the pragma below does not cover them)
#include "g3d/g3d_System.h"
#include "nn/math/math_MTX34.h"
#include "nn/math/math_Vector3.h"
#include "nw/gfx/gfx_SkeletalModel.h"
#include "nw/gfx/res/gfx_ResModel.h"

// the original calls SkeletalModel::GetBoneWorldMatrix (0x007466FC) instead of inlining it
#pragma push
#pragma no_inline
#include "g3d/dSkeletalModel.h"
#pragma pop

#include "Npc/dNpcModelBase.h"

#define virtual __attribute__((notailcall)) virtual
#include "Npc/dNpcSimpleModel.h"
#undef virtual
#include "Npc/dNpcResetChairSimpleModel.h"

#include "sead/seadMathCalcCommon.h"

// The special model destructors call the NpcModel destructor directly through the inline empty base destructor.
inline NpcSimpleModel::~NpcSimpleModel()
{
}

// ctor address unknown
NpcResetChairSimpleModel::NpcResetChairSimpleModel()
{
}

// 0x0033E810 slot 0x1C | slot vf_0x1C of HumanModel
NpcResetChairSimpleModel::~NpcResetChairSimpleModel()
{
}

// 0x0033E758 slot 0x24 | virtual slot, introduced by HumanModel
void NpcResetChairSimpleModel::SetMtx(const nn::math::MTX34* mtx)
{
    if (m_pChair != NULL) {
        nn::math::MTX34 world;
        m_pChair->GetBoneMatrix(&world, 7);
        nn::math::MTX34 local;
        local.m[0][0] = 1.0f;
        local.m[0][1] = 0.0f;
        local.m[0][2] = 0.0f;
        local.m[1][0] = 0.0f;
        local.m[1][1] = 1.0f;
        local.m[1][2] = 0.0f;
        local.m[2][0] = 0.0f;
        local.m[2][1] = 0.0f;
        local.m[2][2] = 1.0f;
        local.m[0][3] = m_ChairOffset.x;
        local.m[1][3] = m_ChairOffset.y;
        local.m[2][3] = m_ChairOffset.z;
        // (the reference in its own block gives the original's order of the arguments)
        {
            nn::math::MTX34& result = world;
            sead::Matrix34CalcCtr<f32>::multiply(result, result, local);
        }
        NpcModelBase::SetMtx(&world);
    } else {
        NpcModelBase::SetMtx(mtx);
    }
}

