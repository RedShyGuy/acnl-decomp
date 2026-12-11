#include "Player/dPlayerBoardingModel.h"
#include "Other/dActor.h"
#include "Other/dWorldCurve.h"
#include "sead/seadMathCalcCommon.h"

namespace {
// mtx is moved by offset; the actor goes there (on the curve of the world)
DECOMP_ALWAYS_INLINE void PlaceActor(nn::math::MTX34* mtx, const nn::math::VEC3& offset, Actor* const& actor)
{
    const nn::math::MTX34 translate(1.0f, 0.0f, 0.0f, offset.x, 0.0f, 1.0f, 0.0f, offset.y, 0.0f, 0.0f, 1.0f, offset.z);
    sead::Matrix34CalcCtr<f32>::multiply(*mtx, *mtx, translate);
    const nn::math::VEC3 position(mtx->m[0][3], mtx->m[1][3], mtx->m[2][3]);
    Func52EA98(&static_cast<nn::math::VEC3&>(actor->m_Position), &position);
}
} // namespace

// 0x002FAA24
void PlayerBoardingModel::SetMtx(const nn::math::MTX34* mtx)
{
    if (m_pBoat != NULL) {
        nn::math::MTX34 boatMtx;
        Func150148(m_pBoat, &boatMtx);
        const s16 angle = m_pBoat->m_Rotation.y.value;
        PlaceActor(&boatMtx, m_Offset, m_pActor);
        m_pActor->m_Rotation.y.value = angle;
        m_pActor->m_PrevRotation.y.value = angle;
        PlayerModel::SetMtx(&boatMtx);
    } else if (m_pCarrier != NULL) {
        nn::math::MTX34 carrierMtx;
        sead::Matrix34CalcCtr<f32>::copy(carrierMtx, m_pCarrier->m_Mtx);
        PlaceActor(&carrierMtx, m_Offset, m_pActor);
        PlayerModel::SetMtx(&carrierMtx);
    } else {
        PlayerModel::SetMtx(mtx);
    }
}

// 0x002FABB4
// 0x002FABA4 (deleting dtor)
PlayerBoardingModel::~PlayerBoardingModel()
{
    // (only the base is destroyed)
}
