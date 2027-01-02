#pragma once

#include "Other/dFlags.h"
#include "decomp.h"
#include "math/dAngle16.h"
#include "nn/math/math_MTX34.h"
#include "ssys/ma/dVec3.h"
#include "Other/dWorldCurve.h"
#include "ssys/ma/ma_Math.h"
#include "ssys/st/dList.h"
#include "ssys/st/dListNode.h"
#include "sead/ptcl/seadEmitterSet.h"
#include "sead/seadColor4f.h"
#include "stage/stage_Api.h"

// A handle of a particle effect (an emitter set of the sead::ptcl::PtclSystem of SeadParticle): the emitter set and its
// create id when the effect started. Handles that wait for their effect to end, or whose effect takes the color of the
// light, are in s_List; SeadParticleHandle::UpdateAll goes through them once a frame. Member and function names are
// ours.
// RTTI 18SeadParticleHandle @ 0x008CC8BC
// vtable 0x008F4A94 (vptr 0x008F4A9C), offset_to_top 0, 2 entries
class SeadParticleHandle : public ::ssys::st::ListNode
{
public:
    // m_Flags
    enum Flag
    {
        FLAG_IN_LIST = 1 << 0,     // the handle is in s_List
        FLAG_FADING = 1 << 1,      // the effect fades; the handle lets it go when its emitters are gone
        FLAG_COLOR = 1 << 2,       // a color was set
        FLAG_LIGHT_COLOR = 1 << 3, // the effect takes the color of the light (again when the light changes)
    };
    // the words of s_PreCalcBuffer
    static const s32 PRE_CALC_BUFFER_WORDS = 0x1800;

    SeadParticleHandle(); // 0x00316940
    // (leaves s_List when it is in it)
    virtual ~SeadParticleHandle(); // 0x002E6F10 slot 0x00
    // 0x002E6EC4 (deleting dtor)

    // the emitter set while it still belongs to the handle (NULL: none; inline)
    sead::ptcl::EmitterSet* GetEmitterSet() const
    {
        if (m_pEmitterSet != NULL && m_CreateId == m_pEmitterSet->mCreateID) {
            return m_pEmitterSet;
        }
        return NULL;
    }
    // whether the effect still runs: the emitter set still belongs to the handle and has emitters
    bool IsAlive() const; // 0x00721490
    // whether the effect fades or is gone
    bool IsFading() const; // 0x00721454
    // a bit of the upper half of the user data of the emitter set in its resource (bit 0: it takes the color of the light
    // outdoors)
    bool HasUserDataBit(s32 bit) const; // 0x007213E4

    // the effect fades out; the handle keeps it until its emitters are gone (an effect with SetKillOnFade is killed and
    // let go at once); false if there is no effect
    bool Fade(); // 0x002E60D4
    // the effect fades out (or is killed, see Fade) and the handle lets it go at once
    bool Release(); // 0x002E6934
    // the effect is killed and let go; false if there is no effect
    bool Kill(); // 0x002E6A1C
    // the handle lets the effect go without stopping it
    void Detach(); // 0x002E64E0
    // Release and the flags are cleared (before a new effect starts)
    void Clear(); // 0x002E6A88

    // the matrix of the emitter set (EmitterSet::setMtx)
    void SetMatrix(const nn::math::MTX34* matrix); // 0x002E6C58
    // the matrix as the rotation and translation of the set with the scale 1
    void SetMatrixRT(const nn::math::MTX34* matrix); // 0x002E61B8
    // the matrix with its axes scaled by scale
    void SetMatrix(const nn::math::MTX34* matrix, f32 scale); // 0x002E624C
    // the matrix of the emitter set at position with rotate (on the curve of the world on stages that have it,
    // isCurvedFromCamera: relative to the camera)
    void SetTransform(const nn::math::VEC3* position, const math::Angle16Vec3* rotate, bool isCurvedFromCamera); // 0x002E6ACC
    // the same with the axes scaled by scale
    void SetTransform(const nn::math::VEC3* position, const math::Angle16Vec3* rotate, const nn::math::VEC3* scale,
                      bool isCurvedFromCamera); // 0x002E6C8C
    // the particles of the emitters move by offset (EmitterSet::emitParticle); false if there is no effect
    bool EmitParticle(const nn::math::VEC3* offset); // 0x002E64A4
    // the frames since the last emission of an emitter, counted from the last one (-1: none)
    s32 GetEmitCnt(s32 index) const; // 0x002E651C
    // the direction the particles move in
    void SetDirectional(const nn::math::VEC3* direction); // 0x002E6550
    // the scale of the volumes of the emitters (EmitterSet::mEmitterVolumeScale)
    void SetEmitterVolumeScale(const nn::math::VEC3* scale); // 0x002E659C
    // the factors of the emit rate / the emit interval of all emitters (1: as in the resource)
    void SetEmitRate(f32 rate); // 0x002E65E0
    void SetEmitInterval(f32 interval); // 0x002E6734
    // the scale of the particles
    void SetPtclScale(f32 scale); // 0x002E6644
    void SetPtclScale(f32 scaleX, f32 scaleY); // 0x002E6690
    // the velocity scales of the emitter set
    void SetFigureVelocityScale(f32 scale); // 0x002E681C
    void SetDirectionalVelocityScale(f32 scale); // 0x002E66DC
    // Fade and Release kill the effect at once (EmitterSet::mIsStopCalc, which sead itself does not read)
    void SetKillOnFade(bool isKillOnFade); // 0x002E6708
    // the emitters start at the last frame (EmitterSet::mStartFrame)
    void SetStartFrameMax(bool isMax); // 0x002E6848
    // the color / its alpha / its red, green and blue
    void SetColor(const sead::Color4f* color); // 0x002E6E00
    void SetAlpha(f32 alpha); // 0x002E6DD4
    void SetColor(f32 r, f32 g, f32 b); // 0x002E6E44
    // the color of the effect is the color of the light (and follows it, see UpdateAll)
    void ApplyLightColor(); // 0x002E6798
    // the callback for the particles of the emitter at index (-1: of all emitters)
    void SetPtclCallback(sead::ptcl::PtclCallback callback, s32 index); // 0x002E6880
    // the user data of the emitter set (EmitterSet +0xF8; an inline function of the original, its copy lies in the
    // shared code)
    void SetUserData(void* data); // 0x00307CB4
    // the emitters are calculated for frames frames at once (EmitterSet::preCalc into s_PreCalcBuffer)
    void PreCalc(s32 frames); // 0x002E6E84

    // once a frame (BsSeadParticleMgr::Calc): the effects of the light color take the new color when the light
    // changed; fading effects whose emitters are gone are let go
    static void UpdateAll(); // 0x002E6344

    // the handles with FLAG_IN_LIST
    static ssys::st::List s_List;
    // the commands of PreCalc (not drawn)
    static u32 s_PreCalcBuffer[PRE_CALC_BUFFER_WORDS];

    sead::ptcl::EmitterSet* m_pEmitterSet; // 0x0C
    u32 m_CreateId;                        // 0x10 the create id of the emitter set when the effect started
    Flags<u8> m_Flags;                            // 0x14 Flag

private:
    // (inline) into s_List / out of it
    void AddToList();
    void RemoveFromList();
};
ASSERT_SIZE(SeadParticleHandle, 0x18);

// the matrix at position with rotate: on stages with a curved world on the curve (from the camera if
// isCurvedFromCamera) and tilted with it (inline; name is ours)
inline void MakeEffectMatrix(nn::math::MTX34* matrix, const nn::math::VEC3* position, const math::Angle16Vec3* rotate,
                             bool isCurvedFromCamera)
{
    ssys::ma::Vec3 curved = *position;
    const math::Angle16Vec3 angle = *rotate;
    s16 tilt = 0;
    if (stage::HasWorldCurve(stage::GetCurrent())) {
        if (isCurvedFromCamera) {
            tilt = GetWorldCurvePositionFromCamera(&curved, *position).value;
        } else {
            tilt = GetWorldCurvePosition(&curved, *position).value;
        }
    }
    *matrix = nn::math::MTX34(1.0f, 0.0f, 0.0f, curved.x, 0.0f, 1.0f, 0.0f, curved.y, 0.0f, 0.0f, 1.0f, curved.z);
    if (tilt != 0) {
        ssys::ma::RotateX(matrix, math::Angle16(static_cast<u16>(tilt)));
    }
    ssys::ma::RotateYXZ(matrix, angle.x.value, angle.y.value, angle.z.value);
}
