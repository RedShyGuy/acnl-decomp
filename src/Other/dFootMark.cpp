#include "Other/dFootMark.h"
#include "ssys/ma/dVec3.h"
#include "field/dFdInfo.h"
#include "field/dFieldAttribute.h"
#include "math/dAngle16.h"
#include "Other/dSeadParticle.h"
#include "Particle/dParticleId.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "weather/weather_Api.h"

namespace {
// the alpha of the marks falls by this from mark to mark (from m_Num * ALPHA_STEP for the newest)
const f32 ALPHA_STEP = 0.1f;

// a mark may be put on the part attribute of the unit (outdoors)
inline bool CanPutOn(const ssys::ma::Vec3* position)
{
    const FieldAttribute attribute = FdInfo::GetPartAttribute(*position, FIELD_NAME_CURRENT);
    if (attribute == FIELD_ATTRIBUTE_SOIL_14) {
        return FdInfo::Func6C92C8(*position) < 64 || weather::IsSnowCoverSeason();
    }
    if (attribute == FIELD_ATTRIBUTE_STONE_11 || attribute == FIELD_ATTRIBUTE_STONE_17) {
        return false;
    }
    return attribute == FIELD_ATTRIBUTE_SAND_16 || attribute == FIELD_ATTRIBUTE_WATER;
}
} // namespace

// 0x00866404
const FootMark::Effects FootMark::s_Effects[KIND_NUM] = {
    {PARTICLE_CG_FOOTMRK_H_L, PARTICLE_CG_FOOTMRK_H_R},
    {PARTICLE_CG_FOOTMRK_S, PARTICLE_CG_FOOTMRK_S},
    {PARTICLE_CG_SLIPMRK, PARTICLE_CG_SLIPMRK},
    {PARTICLE_CG_FOOTMRK_S00, PARTICLE_CG_FOOTMRK_S00},
    {PARTICLE_CG_FOOTMRK_PAD00, PARTICLE_CG_FOOTMRK_PAD00},
    {PARTICLE_CG_FOOTMRK_HOOF00, PARTICLE_CG_FOOTMRK_HOOF00},
    {PARTICLE_CG_FOOTMRK_BIRD00, PARTICLE_CG_FOOTMRK_BIRD00},
    {PARTICLE_CG_FOOTMRK_BIRD200, PARTICLE_CG_FOOTMRK_BIRD200},
    {PARTICLE_CG_FOOTMRK_BEAST00, PARTICLE_CG_FOOTMRK_BEAST00},
    {PARTICLE_CG_FOOTMRK_H00_L, PARTICLE_CG_FOOTMRK_H00_R},
};

// 0x006A8ED4 (name is ours)
bool FootMark::PutLeft(const ssys::ma::Vec3* position, const math::Angle16Vec3* rotate, s32 kind)
{
    const ssys::ma::Vec3 scale(1.0f, 1.0f, 1.0f);
    return Put(kind, s_Effects[kind].left, position, rotate, &scale);
}

// 0x006A8F1C (name is ours)
bool FootMark::PutLeft(const ssys::ma::Vec3* position, const math::Angle16Vec3* rotate, const ssys::ma::Vec3* scale,
                       s32 kind)
{
    return Put(kind, s_Effects[kind].left, position, rotate, scale);
}

// 0x006A8F4C (name is ours)
bool FootMark::MoveLast(const ssys::ma::Vec3* position, const math::Angle16Vec3* rotate)
{
    if (m_Marks[m_Index].GetEmitterSet() == NULL) {
        return false;
    }
    nn::math::MTX34 matrix;
    SeadParticle::MakeGroundMatrix(&matrix, position, rotate, true);
    m_Marks[m_Index].SetMatrixRT(&matrix);
    return true;
}

// 0x006A8FC0 (name is ours)
bool FootMark::PutRight(const ssys::ma::Vec3* position, const math::Angle16Vec3* rotate, s32 kind)
{
    const ssys::ma::Vec3 scale(1.0f, 1.0f, 1.0f);
    return Put(kind, s_Effects[kind].right, position, rotate, &scale);
}

// 0x006A900C (name is ours)
bool FootMark::PutRight(const ssys::ma::Vec3* position, const math::Angle16Vec3* rotate, const ssys::ma::Vec3* scale,
                        s32 kind)
{
    return Put(kind, s_Effects[kind].right, position, rotate, scale);
}

// 0x006A9040 (name is ours)
void FootMark::Initialize(s32 num)
{
    m_Num = num;
    for (s32 i = 0; i < MARK_NUM; i++) {
        m_Marks[i].Kill();
    }
}

// 0x006A9070 (name is ours)
bool FootMark::Put(s32 kind, u32 effectId, const ssys::ma::Vec3* position, const math::Angle16Vec3* rotate,
                   const ssys::ma::Vec3* scale)
{
    bool result = false;
    nn::math::MTX34 matrix;
    if (kind == KIND_H || kind == KIND_S || kind == KIND_SLIP) {
        // a new mark in the ring
        m_Index++;
        if (m_Index >= m_Num) {
            m_Index = 0;
        }
        if (m_Marks[m_Index].GetEmitterSet() != NULL) {
            m_Marks[m_Index].Release();
        }
        if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) && CanPutOn(position)) {
            SeadParticle::MakeGroundMatrix(&matrix, position, rotate, scale, true);
            result = SeadParticle::StartMatrix(&m_Marks[m_Index], effectId, &matrix, SeadParticle::GROUP_FOOTMARK);
        }
        // the older marks fade out
        f32 alpha = static_cast<f32>(m_Num) * ALPHA_STEP;
        s32 index = m_Index;
        for (;;) {
            index--;
            if (index < 0) {
                index = m_Num - 1;
            }
            if (m_Index == index) {
                break;
            }
            alpha += -ALPHA_STEP;
            if (alpha >= 1.0f) {
                continue;
            }
            if (alpha > 0.0f) {
                m_Marks[index].SetAlpha(alpha);
            } else {
                m_Marks[index].Kill();
            }
        }
        return result;
    }
    // one effect that emits its particles (the matrix is set below; the original starts it with the matrix not set yet)
    if (m_Marks[0].GetEmitterSet() == NULL) {
        if (!SeadParticle::StartMatrix(&m_Marks[0], effectId, &matrix, SeadParticle::GROUP_FOOTMARK)) {
            return false;
        }
        m_Marks[0].SetStartFrameMax(true);
    }
    if (!stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) || !CanPutOn(position)) {
        return result;
    }
    if (scale->x == VEC3_ONE.x && scale->y == VEC3_ONE.y && scale->z == VEC3_ONE.z) {
        SeadParticle::MakeGroundMatrix(&matrix, position, rotate, true);
        m_Marks[0].SetMatrixRT(&matrix);
    } else {
        SeadParticle::MakeGroundMatrix(&matrix, position, rotate, scale, true);
        m_Marks[0].SetMatrix(&matrix);
    }
    const ssys::ma::Vec3 offset(0.0f, 0.0f, 0.0f);
    return m_Marks[0].EmitParticle(&offset);
}

// 0x006A93B8 (name is ours)
FootMark::FootMark() : m_Index(0), m_Num(MARK_NUM), m_Unknown18C(false)
{
}

// 0x006A942C slot 0x00
// 0x006A93F8 (deleting dtor)
FootMark::~FootMark()
{
    // (only the members are destroyed)
}
