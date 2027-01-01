#pragma once

#include "decomp.h"
#include "math/dAngle16.h"
#include "ssys/ma/dVec3.h"
#include "Other/dBase.h"
#include "Other/dProcMgr.h"

// The base of the actors of the game: a process with a position and a rotation (class, field and GetPositionTo names
// after libgarden, the rest is ours). Actor::Create passes the start position and rotation to the constructor through
// s_CreateArg.
// RTTI 5Actor @ 0x008CD298
// vtable 0x008F89B0 (vptr 0x008F89B8), offset_to_top 0, 17 entries
class Actor : public ::Base
{
public:
    // the start position and rotation of the next actor (set by Create; NULL: none)
    struct CreateArg
    {
        const nn::math::VEC3_* pPosition;        // 0x0
        const math::Angle16Vec3* pRotation;      // 0x4
    };

    Actor(); // 0x0057C550
    virtual ~Actor(); // 0x0057C654 slot 0x00
    virtual bool CanInitialize() const; // 0x0057C528 slot 0x08
    virtual void HandleInitializationResult(oml::framework::Result result); // 0x0057C470 slot 0x10
    virtual bool CanFinalize() const; // 0x0057C53C slot 0x14
    virtual void HandleFinalizationResult(oml::framework::Result result); // 0x0057C474 slot 0x1C
    // the position and the rotation of the last frame are kept
    virtual bool CanCalc() const; // 0x0057C478 slot 0x20
    virtual void HandleCalcResult(oml::framework::Result result); // 0x0057C50C slot 0x28
    virtual bool CanDraw() const; // 0x0057C514 slot 0x2C
    virtual void ProcessDrawResult(oml::framework::Result result); // 0x005220E4 slot 0x34
    virtual u32 GetTypeMask(); // 0x007537F0 slot 0x3C (name is ours)
    // the part of the ground normal along the facing of the last frame (m_PrevRotation.y; positive: downhill ahead;
    // name is ours)
    f32 CalcSlopeAhead(const ssys::ma::Vec3* normal) const; // 0x007537F8
    // a bean that this actor threw landed at position (AcPlayer::BeanHit; name is ours)
    virtual void OnThrownBeanLand(const ssys::ma::Vec3* position); // 0x0057C510 slot 0x40

    // the position at distance from the actor in the direction angle (with withHeight on the ground of field 0)
    // (libgarden writes the angle as u16; the original passes the Angle16 on to CalcPositionAtAngle unextended)
    void GetPositionTo(ssys::ma::Vec3& out, math::Angle16 angle, f32 distance,
                       bool withHeight) const; // 0x0076330C | libgarden [tier A]

    // an actor of the process class as a child of parent at position with rotation (NULL for a parent of NULL)
    static oml::framework::Process* Create(ProcName name, oml::framework::Process* parent, u32 arg,
                                           const nn::math::VEC3_* position,
                                           const math::Angle16Vec3* rotation); // 0x0057C4C4
    // the angle around y from from to to
    static math::Angle16 CalcAngleY(const nn::math::VEC3_* from, const nn::math::VEC3_* to); // 0x0057C4F0

    static CreateArg s_CreateArg;

    // (names after libgarden)
    nn::math::VEC3_ m_Position;         // 0x14
    nn::math::VEC3_ m_BackupPosition;   // 0x20 the position of the last frame
    math::Angle16Vec3 m_Rotation;       // 0x2C
    math::Angle16Vec3 m_BackupRotation; // 0x32 the rotation of the last frame
    math::Angle16Vec3 m_PrevRotation;   // 0x38
    f32 m_Speed;                        // 0x40
    u8 m_Unk;                           // 0x44
};
ASSERT_SIZE(Actor, 0x48);

// the position at distance from from in the direction angle (y stays; out NULL: nothing; name is ours)
void CalcPositionAtAngle(nn::math::VEC3_* out, const nn::math::VEC3_* from, math::Angle16 angle, f32 distance); // 0x005D4EC4
// out = from + offset turned by rotateY (a matrix of the rotation y with the translation from; out NULL: nothing;
// a nop entry; name is ours)
void AddRotatedOffset(ssys::ma::Vec3* out, const ssys::ma::Vec3* from, math::Angle16 rotateY,
                const ssys::ma::Vec3* offset); // 0x005D4E20
// the speed in xz that goes from from to to in frames (y 0; VEC3_ZERO for 0 frames; name is ours)
void CalcMoveSpeed(ssys::ma::Vec3* out, const ssys::ma::Vec3* from, const ssys::ma::Vec3* to, u32 frames); // 0x005D5138
// the same with the start speed y of a throw that reaches to in frames with gravity added each frame (name is ours)
void CalcThrowSpeed(ssys::ma::Vec3* out, const ssys::ma::Vec3* from, const ssys::ma::Vec3* to, u32 frames,
                    f32 gravity); // 0x005D4FD4
// out: distance from from towards to in xz, with the height of to (from itself when they meet) (name is ours)
void CalcPositionTowards(nn::math::VEC3_* out, const nn::math::VEC3_* from, const nn::math::VEC3_* to,
                f32 distance); // 0x005D4F1C

inline Actor::Actor()
{
    m_Rotation.x.value = 0;
    m_Rotation.y.value = 0;
    m_Rotation.z.value = 0;
    m_BackupRotation.x.value = 0;
    m_BackupRotation.y.value = 0;
    m_BackupRotation.z.value = 0;
    m_PrevRotation.x.value = 0;
    m_PrevRotation.y.value = 0;
    m_PrevRotation.z.value = 0;
    m_Speed = 0.0f;
    m_Unk = 0;
    if (s_CreateArg.pPosition != NULL) {
        m_Position = *s_CreateArg.pPosition;
        m_BackupPosition = m_Position;
    }
    if (s_CreateArg.pRotation != NULL) {
        m_Rotation = *s_CreateArg.pRotation;
        m_BackupRotation = m_Rotation;
        m_PrevRotation = m_Rotation;
    }
}
