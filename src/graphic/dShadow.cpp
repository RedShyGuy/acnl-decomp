#include "graphic/dShadow.h"
#include "Bs/dBsShadowViewMgr.h"
#include "field/dFdInfo.h"
#include "Human/human_Extern.h"
#include "nn/math/math_Api.h"
#include "Other/dWorldCurve.h"
#include "stage/stage_Api.h"

namespace graphic {

// 0x00ABF1A4 (name is ours)
Shadow Shadow::s_Pool[Shadow::POOL_NUM];
// 0x00958338 (name is ours)
Shadow* Shadow::s_pFree = NULL;
// 0x00AC2854 (name is ours)
Shadow* Shadow::s_pLists[Shadow::LIST_NUM];
// 0x00AC28C0 (name is ours)
Shadow* Shadow::s_pListTails[Shadow::LIST_NUM];

// the shadows of the pool
// 0x0078BEFC (static initializer)

namespace {
// the scale, the rotation, the light flag and the list of a shadow that is set this frame (both Set functions)
DECOMP_ALWAYS_INLINE void SetParameters(Shadow* shadow, f32 scaleX, f32 scaleZ, s16 rotateY, bool isTurnedWithLight,
                                        u8 list)
{
    shadow->m_ScaleX = scaleX;
    shadow->m_ScaleZ = (scaleZ > 0.0f) ? scaleZ : scaleX;
    shadow->m_CommandTime = 0xFFFF;
    shadow->m_RotateY = rotateY;
    shadow->m_Length = 1.0f;
    shadow->m_Flags |= Shadow::FLAG_MOVED;
    if (isTurnedWithLight) {
        shadow->m_Flags |= Shadow::FLAG_LIGHT;
    } else {
        shadow->m_Flags &= ~Shadow::FLAG_LIGHT;
    }
    shadow->m_List = list;
}

// the matrix at a position, not turned
DECOMP_ALWAYS_INLINE void SetTranslation(nn::math::MTX34* matrix, f32 x, f32 y, f32 z)
{
    matrix->m[0][0] = 1.0f;
    matrix->m[0][1] = 0.0f;
    matrix->m[0][2] = 0.0f;
    matrix->m[1][0] = 0.0f;
    matrix->m[1][1] = 1.0f;
    matrix->m[1][2] = 0.0f;
    matrix->m[2][0] = 0.0f;
    matrix->m[2][1] = 0.0f;
    matrix->m[2][2] = 1.0f;
    matrix->m[0][3] = x;
    matrix->m[1][3] = y;
    matrix->m[2][3] = z;
}

// the matrix at a position, turned about x (the sine and cosine of the angle)
DECOMP_ALWAYS_INLINE void SetRotateX(nn::math::MTX34* matrix, f32 x, f32 y, f32 z, f32 sin, f32 cos)
{
    matrix->m[0][3] = x;
    matrix->m[1][3] = y;
    matrix->m[2][1] = sin;
    matrix->m[2][3] = z;
    matrix->m[1][1] = cos;
    matrix->m[2][2] = cos;
    matrix->m[0][0] = 1.0f;
    matrix->m[1][2] = -sin;
    matrix->m[0][1] = 0.0f;
    matrix->m[0][2] = 0.0f;
    matrix->m[1][0] = 0.0f;
    matrix->m[2][0] = 0.0f;
}

// a shadow of the pool for this frame (NULL when the pool is empty) with the alpha clamped to 0..1
DECOMP_ALWAYS_INLINE Shadow* TakeShadow(f32 alpha)
{
    Shadow* shadow = Shadow::s_pFree;
    if (shadow == NULL) {
        return NULL;
    }
    Shadow::s_pFree = shadow->m_pNext;
    if (alpha < 0.0f) {
        alpha = 0.0f;
    } else if (alpha > 1.0f) {
        alpha = 1.0f;
    }
    shadow->m_Alpha = alpha;
    return shadow;
}
} // namespace

// 0x006EFA44 (name is ours)
void InitializeShadows()
{
    for (s32 i = 0; i < Shadow::POOL_NUM - 1; i++) {
        Shadow::s_Pool[i].m_pNext = &Shadow::s_Pool[i + 1];
        Shadow::s_Pool[i].m_Flags = Shadow::FLAG_POOL;
    }
    Shadow::s_Pool[Shadow::POOL_NUM - 1].m_pNext = NULL;
    Shadow::s_Pool[Shadow::POOL_NUM - 1].m_Flags = Shadow::FLAG_POOL;
    for (s32 i = 0; i < Shadow::LIST_NUM; i++) {
        Shadow::s_pLists[i] = NULL;
        Shadow::s_pListTails[i] = NULL;
    }
    Shadow::s_pFree = Shadow::s_Pool;
}

// 0x006EFAD8 (name is ours)
void PutShadowLengthFirst(const nn::math::VEC3* position, s16 rotateY, bool isTurnedWithLight, u8 list, f32 length,
                          f32 scaleX, f32 scaleZ, f32 height, f32 alpha)
{
    PutShadow(position, rotateY, isTurnedWithLight, list, scaleX, scaleZ, height, alpha, length);
}

// 0x006EFAF4 (name is ours)
void PutShadow(const nn::math::VEC3* position, s16 rotateY, bool isTurnedWithLight, u8 list, f32 scaleX, f32 scaleZ,
               f32 height, f32 alpha, f32 length)
{
    Shadow* shadow = TakeShadow(alpha);
    if (shadow == NULL) {
        return;
    }
    shadow->SetOnGround(position, rotateY, isTurnedWithLight, list, scaleX, scaleZ, height);
    shadow->m_Length = length;
    shadow->AddToList();
}

// 0x006EFBF0 (name is ours)
void Shadow::AddToList()
{
    if ((m_Flags & FLAG_LISTED) || m_List >= LIST_NUM) {
        return;
    }
    m_Flags |= FLAG_LISTED;
    m_pNext = s_pLists[m_List];
    s_pLists[m_List] = this;
    if (s_pListTails[m_List] == NULL) {
        s_pListTails[m_List] = this;
    }
    if ((m_Flags & FLAG_CACHED) && !(m_Flags & FLAG_MOVED)) {
        BsShadowViewMgr::UpdateInstance(this);
    }
}

// 0x006EFC58 (name is ours)
void Shadow::SetOnGround(const nn::math::VEC3* position, s16 rotateY, bool isTurnedWithLight, u8 list, f32 scaleX,
                         f32 scaleZ, f32 height)
{
    SetParameters(this, scaleX, scaleZ, rotateY, isTurnedWithLight, list);
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        if (stage::IsKind(stage::KIND_TRAIN_STATION_ENVIRONMENT, stage::GetCurrent()) ||
            stage::IsKind(stage::KIND_CLUB, stage::GetCurrent()) ||
            stage::IsKind(stage::KIND_SCREEN, stage::GetCurrent())) {
            if (height < 0.0f) {
                height = FdInfo::GetHeight(*position, FIELD_NAME_CURRENT);
            }
        } else if (height < 0.0f) {
            height = 0.0f;
        }
        SetTranslation(&m_Matrix, position->x, height, position->z);
        return;
    }
    f32 x;
    f32 y;
    f32 z;
    f32 sin;
    f32 cos;
    if (stage::IsKind(stage::KIND_WORLD_CURVE, stage::GetCurrent())) {
        x = position->x;
        const f32 radius = WorldCurve::GetRadius();
        if (height < 0.0f) {
            height = FdInfo::GetHeightOrBgHeight(*position, FIELD_NAME_CURRENT);
        }
        const f32 distance = radius + height;
        const u16 angle = Func52E760(position);
        sin = nn::math::SinIdx(angle);
        cos = nn::math::CosIdx(angle);
        z = distance * sin;
        y = distance * cos;
    } else {
        if (stage::IsKind(stage::KIND_MINI_GAME, stage::GetCurrent())) {
            x = position->x;
            if (height < 0.0f) {
                height = position->y;
            }
        } else {
            x = position->x;
            if (height < 0.0f) {
                height = FdInfo::GetHeightOrBgHeight(*position, FIELD_NAME_CURRENT);
            }
        }
        z = position->z;
        y = height;
        sin = nn::math::SinIdx(0);
        cos = nn::math::CosIdx(0);
    }
    SetRotateX(&m_Matrix, x, y, z, sin, cos);
}

// 0x006EFEEC (name is ours)
void PutTurnedShadow(const nn::math::VEC3* position, s16 curveAngle, bool isTurnedWithLight, u8 list, s16 rotateY,
                     f32 scaleX, f32 scaleZ, f32 offset, f32 alpha)
{
    Shadow* shadow = TakeShadow(alpha);
    if (shadow == NULL) {
        return;
    }
    shadow->SetTurned(position, curveAngle, isTurnedWithLight, list, rotateY, scaleX, scaleZ, offset);
    shadow->AddToList();
}

// 0x006EFFDC (name is ours)
Shadow* AllocShadow()
{
    Shadow* shadow = Shadow::s_pFree;
    if (shadow != NULL) {
        shadow->m_Flags = (shadow->m_Flags & ~Shadow::FLAG_MOVED) | Shadow::FLAG_CACHED | Shadow::FLAG_HELD;
        Shadow::s_pFree = Shadow::s_pFree->m_pNext;
        shadow->m_CommandTime = 0xFFFF;
        shadow->m_Alpha = 1.0f;
        shadow->m_Length = 1.0f;
    }
    return shadow;
}

// 0x006F0028 (name is ours)
void Shadow::SetTurned(const nn::math::VEC3* position, s16 curveAngle, bool isTurnedWithLight, u8 list, s16 rotateY,
                       f32 scaleX, f32 scaleZ, f32 offset)
{
    SetParameters(this, scaleX, scaleZ, rotateY, isTurnedWithLight, list);
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        SetTranslation(&m_Matrix, position->x, position->y + offset, position->z);
        return;
    }
    const f32 x = position->x;
    f32 y = position->y;
    f32 z = position->z;
    const f32 sin = nn::math::SinIdx(static_cast<u16>(curveAngle));
    const f32 cos = nn::math::CosIdx(static_cast<u16>(curveAngle));
    if (offset != 0.0f) {
        z += sin * offset;
        y += cos * offset;
    }
    SetRotateX(&m_Matrix, x, y, z, sin, cos);
}

// 0x006F016C (name is ours)
void FreeShadow(Shadow* shadow)
{
    if (shadow == NULL) {
        return;
    }
    shadow->m_Flags &= ~(Shadow::FLAG_HELD | Shadow::FLAG_MOVED);
    if (!(shadow->m_Flags & Shadow::FLAG_LISTED)) {
        shadow->m_pNext = Shadow::s_pFree;
        Shadow::s_pFree = shadow;
    }
}

// 0x006F01A0 (name is ours)
void ClearShadowLists()
{
    for (s32 i = 0; i < Shadow::LIST_NUM; i++) {
        if (Shadow::s_pListTails[i] != NULL && Shadow::s_pLists[i] != NULL) {
            Shadow* shadow = Shadow::s_pLists[i];
            do {
                Shadow* next = shadow->m_pNext;
                shadow->m_Flags &= ~(Shadow::FLAG_LISTED | Shadow::FLAG_MOVED);
                if ((shadow->m_Flags & Shadow::FLAG_POOL) && !(shadow->m_Flags & Shadow::FLAG_HELD)) {
                    shadow->m_pNext = Shadow::s_pFree;
                    Shadow::s_pFree = shadow;
                }
                shadow = next;
            } while (shadow != NULL);
        }
        Shadow::s_pLists[i] = NULL;
        Shadow::s_pListTails[i] = NULL;
    }
}

} // namespace graphic
