#define virtual __attribute__((notailcall)) virtual
#include "Npc/dNpcSimpleModel.h"
#undef virtual
#include "Npc/dNpcBoardingSimpleModel.h"
#include "Other/dActor.h"
#include "Other/dWorldCurve.h"
#include "sead/seadMathCalcCommon.h"
#include "ssys/ma/ma_Math.h"

// The special model destructors call the NpcModel destructor directly through the inline empty base destructor.
inline NpcSimpleModel::~NpcSimpleModel()
{
}

namespace {
// mtx is moved by offset
inline void Translate(nn::math::MTX34* mtx, const nn::math::VEC3& offset)
{
    const nn::math::MTX34 translate(1.0f, 0.0f, 0.0f, offset.x, 0.0f, 1.0f, 0.0f, offset.y, 0.0f, 0.0f, 1.0f, offset.z);
    sead::Matrix34CalcCtr<f32>::multiply(*mtx, *mtx, translate);
}
} // namespace

// 0x00331B84
void NpcBoardingSimpleModel::SetMtx(const nn::math::MTX34* mtx)
{
    if (m_pBoat != NULL) {
        nn::math::MTX34 boatMtx;
        Func150148(m_pBoat, &boatMtx);
        const s16 angle = m_pBoat->m_Rotation.y.value;
        Translate(&boatMtx, m_Offset);
        nn::math::VEC3& position = static_cast<nn::math::VEC3&>(m_pActor->m_Position);
        nn::math::MTX34 positionMtx;
        Func150160(m_pBoat, &positionMtx);
        sead::Vector3CalcCtr<f32>::mul(position, positionMtx, m_Offset);
        if (m_IsTurning) {
            ssys::ma::RotateY(&boatMtx, math::Angle16::Make(static_cast<u16>(m_pActor->m_Rotation.y.value - m_BoatAngle)));
        } else {
            m_pActor->m_Rotation.y.value = angle;
            m_pActor->m_PrevRotation.y.value = angle;
        }
        NpcModelBase::SetMtx(&boatMtx);
    } else if (m_pCarrier != NULL) {
        nn::math::MTX34 carrierMtx;
        sead::Matrix34CalcCtr<f32>::copy(carrierMtx, m_pCarrier->m_Mtx);
        Translate(&carrierMtx, m_Offset);
        const nn::math::VEC3 position(carrierMtx.m[0][3], carrierMtx.m[1][3], carrierMtx.m[2][3]);
        Func52EA98(&static_cast<nn::math::VEC3&>(m_pActor->m_Position), &position);
        NpcModelBase::SetMtx(&carrierMtx);
    } else {
        NpcModelBase::SetMtx(mtx);
    }
}

// 0x00331D64 (name is ours)
void NpcBoardingSimpleModel::StartTurning()
{
    m_BoatAngle = m_pBoat->m_Rotation.y.value;
    m_IsTurning = true;
}
