#pragma once

#include "decomp.h"
#include "Audio/dAudioObj1.h"
#include "nn/fnd/fnd_DateTime.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBase.h"
#include "Other/dSeadParticleHandle.h"

// The shooting stars of a meteor shower (weather::GetMeteorShowerState): in half of the minutes five or eight seconds
// are chosen (random numbers of the minute and the town); in such a second a star starts at a random point of the sky
// in front of the camera, flies with s_Velocity and burns for s_Param.duration frames. Up to four stars with a normal
// and a big effect each (the big one when the player wishes, see StartBigStar). Outdoors only: in the village, Main
// Street, the exhibition and the campground. Member and function names are ours.
// RTTI 17BsShootingStarMgr @ 0x008CC4CC
// vtable 0x008F3638 (vptr 0x008F3640), offset_to_top 0, 16 entries
class BsShootingStarMgr : public ::Base
{
public:
    // the stars at the same time
    static const s32 STAR_NUM = 4;
    static const s32 SECONDS_PER_MINUTE = 60;
    // the stars and their timing
    struct Param
    {
        f32 depth;     // 0x00 the stars start this far in front of the camera target
        f32 minX;      // 0x04 the area of the start points
        f32 minY;      // 0x08
        f32 maxX;      // 0x0C
        f32 maxY;      // 0x10
        s32 duration;  // 0x14 the frames of a star
        s32 delay;     // 0x18 the frames from the sound to the effects
    };

    BsShootingStarMgr(); // 0x002CA458
    virtual ~BsShootingStarMgr(); // 0x002CA584 slot 0x00
    // 0x002CA4F4 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x002C9F48 slot 0x0C
    oml::framework::Result Finalize() override; // 0x002CA400 slot 0x18
    oml::framework::Result Calc() override; // 0x002CA090 slot 0x24
    oml::framework::Result Draw() override; // 0x002C9E30 slot 0x30

    // the seconds of stars of the current minute
    void ChooseStarSeconds(); // 0x002C9918
    // a new star in a free slot (none if all four fly)
    void StartStar(); // 0x002C9A6C
    // the matrices and the direction of the effects of the star
    void UpdateStar(s32 index); // 0x002C9C40
    // a flying star gets the big effects and burns (the wish of the player; 0x006828A0); false if there is none
    bool StartBigStar(); // 0x002C9E34
    // a star is flying (its timer or its normal effect; AcPlayer::TryStartPressAction: STAR_PRAY; name is ours)
    bool IsStarFlying(); // 0x0071F928

    static BsShootingStarMgr* s_pInstance;
    static Param s_Param;
    // the movement of the stars in a frame
    static nn::math::VEC3 s_Velocity;

    SeadParticleHandle m_NormalEffectsA[STAR_NUM];  // 0x014 PARTICLE_CGU_ENV_SHOOTINGSTAR_NML_A
    SeadParticleHandle m_NormalEffectsB[STAR_NUM];  // 0x074 PARTICLE_CGU_ENV_SHOOTINGSTAR_NML_B
    SeadParticleHandle m_BigEffectsA[STAR_NUM];     // 0x0D4 PARTICLE_CGU_ENV_SHOOTINGSTAR_BIG_A
    SeadParticleHandle m_BigEffectsB[STAR_NUM];     // 0x134 PARTICLE_CGU_ENV_SHOOTINGSTAR_BIG_B
    u32 m_Unknown194;                               // 0x194
    bool m_IsStarSecond[SECONDS_PER_MINUTE];        // 0x198
    nn::fnd::DateTimeParameters m_Date;             // 0x1D4 the minute of m_IsStarSecond
    nn::math::VEC3 m_Positions[STAR_NUM];           // 0x1E0 relative to the camera target
    s32 m_Timers[STAR_NUM];                         // 0x210 the frames of the star that are left
    bool m_IsSoundRequested[STAR_NUM];              // 0x220
    AudioObj1 m_Sounds[STAR_NUM];                   // 0x224
};
ASSERT_SIZE(BsShootingStarMgr, 0x3A4);
