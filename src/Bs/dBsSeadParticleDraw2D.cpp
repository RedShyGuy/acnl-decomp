#include "Bs/dBsSeadParticleDraw2D.h"
#include "ssys/ma/dVec3.h"
#include "nn/math/math_ARMv6.h"
#include "Other/dSeadParticle.h"

// 0x009513EC (name is ours)
BsSeadParticleDraw2D* BsSeadParticleDraw2D::s_pInstance = NULL;

namespace {
// the top screen (the projection is turned for the LCD) and the depth of the projection
const f32 SCREEN_HALF_WIDTH = 200.0f;
const f32 SCREEN_HALF_HEIGHT = 120.0f;
const f32 DEPTH_HALF = 500.0f;
// the distance of the camera in front of the origin
const f32 CAMERA_DISTANCE = 100.0f;
} // namespace

// 0x0031CA94 (name is ours)
oml::framework::Result BsSeadParticleDraw2D::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x0031CA9C (name is ours)
oml::framework::Result BsSeadParticleDraw2D::Initialize()
{
    const oml::framework::Result result = BsSeadParticleDrawBase::Initialize();
    if (result == oml::framework::RESULT_SUCCESS) {
        s_pInstance = this;
        nn::math::MTX44 projection;
        nn::math::ARMv6::MTX44OrthoC_FAST(&projection, -SCREEN_HALF_WIDTH, SCREEN_HALF_WIDTH, -SCREEN_HALF_HEIGHT,
                                          SCREEN_HALF_HEIGHT, -DEPTH_HALF, DEPTH_HALF);
        nn::math::ARMv6::MTX44PivotC_FAST(&projection, nn::math::PIVOT_DIRECTION_1);
        // 0x00AF91C4 (guard 0x009832B8)
        static const ssys::ma::Vec3 s_Target(0.0f, 0.0f, 0.0f);
        ssys::ma::Vec3 position(0.0f, 0.0f, CAMERA_DISTANCE);
        ssys::ma::Vec3 up(0.0f, 1.0f, 0.0f);
        nn::math::MTX34 view;
        nn::math::ARMv6::MTX34LookAtC_FAST(&view, &position, &up, &s_Target);
        for (s32 i = 0; i < 4; i++) {
            m_ViewMatrix.m[0][i] = view.m[0][i];
            m_ViewMatrix.m[1][i] = view.m[1][i];
            m_ViewMatrix.m[2][i] = view.m[2][i];
            m_ProjectionMatrix.m[0][i] = projection.m[0][i];
            m_ProjectionMatrix.m[1][i] = projection.m[1][i];
            m_ProjectionMatrix.m[2][i] = projection.m[2][i];
            m_ProjectionMatrix.m[3][i] = projection.m[3][i];
        }
    }
    return result;
}

// 0x0031CD74 (name is ours)
oml::framework::Result BsSeadParticleDraw2D::Finalize()
{
    const oml::framework::Result result = BsSeadParticleDrawBase::Finalize();
    if (result != oml::framework::RESULT_RETRY) {
        s_pInstance = NULL;
    }
    return result;
}

// 0x0031CD98 (name is ours)
BsSeadParticleDraw2D::BsSeadParticleDraw2D()
{
    m_Group = SeadParticle::GROUP_2D;
}

// 0x0032FE6C slot 0x00 (falls into the base destructor in the original)
// 0x0031CDB8 (deleting dtor)
BsSeadParticleDraw2D::~BsSeadParticleDraw2D()
{
    // (only the base is destroyed)
}

// 0x0032FB48 (name is ours; falls into the base in the original)
oml::framework::Result BsSeadParticleDraw2D::Calc()
{
    return BsSeadParticleDrawBase::Calc();
}

// 0x00726188 slot 0x48 (name is ours; falls into the base in the original)
u8 BsSeadParticleDraw2D::GetNumEmitterLog2()
{
    return BsSeadParticleDrawBase::GetNumEmitterLog2();
}

// 0x007261A0 slot 0x44 (name is ours; falls into the base in the original)
u8 BsSeadParticleDraw2D::GetNumPtclLog2()
{
    return BsSeadParticleDrawBase::GetNumPtclLog2();
}

// 0x007261B8 slot 0x50 (name is ours; falls into the base in the original)
s32 BsSeadParticleDraw2D::GetNumStripes()
{
    return BsSeadParticleDrawBase::GetNumStripes();
}

// 0x007261C4 slot 0x4C (name is ours; falls into the base in the original)
u8 BsSeadParticleDraw2D::GetNumEmitterSetLog2()
{
    return BsSeadParticleDrawBase::GetNumEmitterSetLog2();
}
