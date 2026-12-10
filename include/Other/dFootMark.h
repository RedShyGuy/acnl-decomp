#pragma once

#include "decomp.h"
#include "math/dAngle16.h"
#include "nn/math/math_Vector3.h"
#include "Other/dSeadParticleHandle.h"

// The footprints of a character: up to 16 particle effects (SeadParticle group 1 "Footmark"); the characters
// (AcNpc +0x664, AcPlayer) place them (class name after the RTTI, all other names are ours).
// The kinds KIND_H, KIND_S and KIND_SLIP are single marks in a ring of m_Num effects whose older marks fade out; the
// other kinds are one effect in m_Marks[0] that follows the character and emits its particles.
// RTTI 8FootMark @ 0x008CD4F0
// vtable 0x008F9C08 (vptr 0x008F9C10), offset_to_top 0, 2 entries
class FootMark
{
public:
    static const s32 MARK_NUM = 16;

    // the kinds of marks (names after their particles, PARTICLE_CG_FOOTMRK_* and PARTICLE_CG_SLIPMRK)
    enum Kind
    {
        KIND_H = 0,
        KIND_S = 1,
        KIND_SLIP = 2,
        KIND_S00 = 3,
        KIND_PAD00 = 4,
        KIND_HOOF00 = 5,
        KIND_BIRD00 = 6,
        KIND_BIRD200 = 7,
        KIND_BEAST00 = 8,
        KIND_H00 = 9,
        KIND_NUM = 10,
    };
    // the particles of a kind for the left and the right foot
    struct Effects
    {
        u32 left;  // ParticleId
        u32 right; // ParticleId
    };

    FootMark(); // 0x006A93B8
    virtual ~FootMark(); // 0x006A942C slot 0x00
    // 0x006A93F8 slot 0x04 (deleting dtor)

    // a mark of the left / right foot at position with rotate (and scale; else 1)
    bool PutLeft(const nn::math::VEC3* position, const math::Angle16Vec3* rotate, s32 kind); // 0x006A8ED4
    bool PutLeft(const nn::math::VEC3* position, const math::Angle16Vec3* rotate, const nn::math::VEC3* scale,
                 s32 kind); // 0x006A8F1C
    bool PutRight(const nn::math::VEC3* position, const math::Angle16Vec3* rotate, s32 kind); // 0x006A8FC0
    bool PutRight(const nn::math::VEC3* position, const math::Angle16Vec3* rotate, const nn::math::VEC3* scale,
                  s32 kind); // 0x006A900C
    // the newest mark moves to position with rotate (false: it is gone)
    bool MoveLast(const nn::math::VEC3* position, const math::Angle16Vec3* rotate); // 0x006A8F4C
    // the marks are killed; num marks are kept from now on
    void Initialize(s32 num); // 0x006A9040

    // the particle effectId of kind at position (false: no mark)
    bool Put(s32 kind, u32 effectId, const nn::math::VEC3* position, const math::Angle16Vec3* rotate,
             const nn::math::VEC3* scale); // 0x006A9070

    static const Effects s_Effects[KIND_NUM];

    SeadParticleHandle m_Marks[MARK_NUM]; // 0x004
    s32 m_Index;                          // 0x184 the newest mark
    s32 m_Num;                            // 0x188 the marks that are kept (MARK_NUM)
    bool m_Unknown18C;                    // 0x18C
};
ASSERT_SIZE(FootMark, 0x190);
