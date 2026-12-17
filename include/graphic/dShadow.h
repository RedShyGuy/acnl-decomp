#pragma once

#include "decomp.h"
#include "nn/math/math_MTX34.h"
#include "nn/math/math_Vector3.h"

namespace graphic {
// A blob shadow on the ground under an object: a world matrix with a scale, the shadow model it is drawn with (its list)
// and the cached WrldMtx uniform of BsShadowViewMgr. The shadows of a frame come from a pool of 100 (PutShadow, freed
// again when the lists are cleared after drawing); objects that keep a shadow over frames hold one of the pool
// (AllocShadow/FreeShadow) or own one (fgobj). Each frame the shadows are added to the list of their model, which
// BsShadowViewMgr draws (the code 0x006EF9C0..0x006F0230 and the class name are ours, all names are ours).
class Shadow
{
public:
    // the shadow models of BsShadowViewMgr and one more list (BsShadowViewMgr::LIST_NUM)
    static const s32 LIST_NUM = 27;
    // the shadows of the pool
    static const s32 POOL_NUM = 100;

    // the bits of m_Flags
    enum Flag : u8
    {
        FLAG_CACHED = 1 << 0,     // the uniform is kept in m_UniformCommand over frames (BsShadowViewMgr::UpdateInstance)
        FLAG_LIGHT = 1 << 1,      // turned with the light outdoors (BsShadowViewMgr::MakeShadowMatrix)
        FLAG_HELD = 1 << 2,       // a shadow of the pool held by an object (AllocShadow)
        FLAG_POOL = 1 << 3,       // a shadow of the pool
        FLAG_LISTED = 1 << 4,     // in a list this frame
        FLAG_MOVED = 1 << 5,      // set this frame: the uniform is made again when it is drawn
    };

    // (inline in the constructors of the owners; the copy is the constructor of the pool, which ARMCC builds with
    // __aeabi_vec_ctor; the matrix stays uninitialized)
    DECOMP_EMIT_COPY Shadow() // 0x006EF9C0
        : m_ScaleX(0.0f), m_ScaleZ(0.0f), m_Length(0.0f), m_Alpha(1.0f), m_RotateY(0), m_CommandTime(0),
          m_Flags(FLAG_CACHED), m_List(LIST_NUM), m_pNext(NULL)
    {
        for (u32 i = 0; i < 16; i++) {
            m_UniformCommand[i] = 0;
        }
    }

    // the shadow on the ground at position (height < 0: the height of the field there; on the curve of the world turned
    // with it); scaleZ <= 0 is scaleX
    void SetOnGround(const nn::math::VEC3* position, s16 rotateY, bool isTurnedWithLight, u8 list, f32 scaleX, f32 scaleZ,
                     f32 height); // 0x006EFC58
    // the shadow at position, turned about x by curveAngle and moved by offset along its up axis (indoors only moved up)
    void SetTurned(const nn::math::VEC3* position, s16 curveAngle, bool isTurnedWithLight, u8 list, s16 rotateY,
                   f32 scaleX, f32 scaleZ, f32 offset); // 0x006F0028
    // the shadow into the list of its model for this frame (once a frame; the cached uniform is updated if it did not move)
    void AddToList(); // 0x006EFBF0

    // the shadows of the pool, the free ones and the lists of the shadow models (first and last)
    static Shadow s_Pool[POOL_NUM];
    static Shadow* s_pFree;
    static Shadow* s_pLists[LIST_NUM];
    static Shadow* s_pListTails[LIST_NUM];

    nn::math::MTX34 m_Matrix;   // 0x00 the position is the translation
    f32 m_ScaleX;               // 0x30
    f32 m_ScaleZ;               // 0x34
    f32 m_Length;               // 0x38 the length of the shadow away from the light
    u32 m_UniformCommand[16];   // 0x3C the WrldMtx uniform of the shadow (cached, see BsShadowViewMgr::UpdateInstance)
    f32 m_Alpha;                // 0x7C 0..1
    u16 m_RotateY;              // 0x80
    u16 m_CommandTime;          // 0x82 the hour << 8 | minute of m_UniformCommand (0xFFFF: none)
    u8 m_Flags;                 // 0x84 Flag
    u8 m_List;                  // 0x85 the shadow model (LIST_NUM: none); 0 is stretched away from the light
    Shadow* m_pNext;            // 0x88 in a list or in the free shadows
};
ASSERT_SIZE(Shadow, 0x8C);

// the free shadows and the lists are set up (when BsShadowViewMgr starts)
void InitializeShadows(); // 0x006EFA44
// the lists are cleared after drawing: the shadows of the pool that are not held are free again
void ClearShadowLists(); // 0x006F01A0
// a shadow of the pool held by an object (NULL when the pool is empty) and its release
Shadow* AllocShadow(); // 0x006EFFDC
void FreeShadow(Shadow* shadow); // 0x006F016C
// a shadow of the pool for this frame, on the ground (Shadow::SetOnGround; alpha clamped to 0..1; nothing when the pool
// is empty)
void PutShadow(const nn::math::VEC3* position, s16 rotateY, bool isTurnedWithLight, u8 list, f32 scaleX, f32 scaleZ,
               f32 height, f32 alpha, f32 length); // 0x006EFAF4
// the same with the length first (falls into PutShadow)
void PutShadowLengthFirst(const nn::math::VEC3* position, s16 rotateY, bool isTurnedWithLight, u8 list, f32 length,
                          f32 scaleX, f32 scaleZ, f32 height, f32 alpha); // 0x006EFAD8
// a shadow of the pool for this frame, turned (Shadow::SetTurned; alpha clamped to 0..1)
void PutTurnedShadow(const nn::math::VEC3* position, s16 curveAngle, bool isTurnedWithLight, u8 list, s16 rotateY,
                     f32 scaleX, f32 scaleZ, f32 offset, f32 alpha); // 0x006EFEEC
} // namespace graphic
