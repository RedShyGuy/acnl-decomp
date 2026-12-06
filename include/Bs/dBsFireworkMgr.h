#pragma once

#include "decomp.h"
#include "Audio/dAudioObj1.h"
#include "g3d/modelEffect/dModelEffectHandle.h"
#include "nn/fnd/fnd_DateTime.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBase.h"
#include "Other/dSeadParticleHandle.h"
#include "sead/seadColor4f.h"

// The fireworks: every minute a program of 600 slots of 100 ms is chosen (random numbers of the minute and the town).
// On the day of the fireworks show (event::EVENT_ID_FIREWORKS_SHOW) random shots and the fireworks designs given to
// Isabelle (a show of all designs at every tenth minute, single designs in between; the design is the texture of a
// model effect in the village); on New Year (event::EVENT_ID_COUNTDOWN, 0:00-2:00) shots of the two fireworks items of
// the shop and the digits of the year at the countdowns. Up to five fireworks at once, each with a particle effect, a
// model effect and a sound (rise, then burst). Not on the stages of the kinds 1 << 21, 1 << 17, 1 << 11, 1 << 10 and
// 1 << 14 and in the Tour stages 22..24 and 153..156. Member and function names are ours.
// RTTI 13BsFireworkMgr @ 0x008CB8C0
// vtable 0x008EECFC (vptr 0x008EED04), offset_to_top 0, 16 entries
class BsFireworkMgr : public ::Base
{
public:
    // the fireworks at once / the slots of a minute
    static const s32 FIREWORK_NUM = 5;
    static const s32 SLOT_NUM = 600;
    // the shots of a slot (m_ShotKinds)
    enum Shot : u8
    {
        SHOT_NONE = 0,
        SHOT_DESIGN = 1,           // a random design of the list
        SHOT_DESIGN_SHOW = 2,      // all designs one after the other
        SHOT_COUNTDOWN = 3,        // the digits of the year
        SHOT_A = 4,                // PARTICLE_CG_ENV_FIREWORKS_A..D
        SHOT_B = 5,
        SHOT_C = 6,
        SHOT_D = 7,
        SHOT_E_COLOR_2 = 8,        // PARTICLE_CG_ENV_FIREWORKS_E in the colors of FireColored
        SHOT_E_COLOR_1 = 9,
        SHOT_E_COLOR_5 = 10,
        SHOT_E_COLOR_4 = 11,
        SHOT_F_COLOR_2 = 12,       // PARTICLE_CG_ENV_FIREWORKS_F
        SHOT_F_COLOR_1 = 13,
        SHOT_F_COLOR_5 = 14,
        SHOT_F_COLOR_4 = 15,
    };
    // the timing of the programs
    struct Param
    {
        s32 waitMin;              // 0x00 the slots between two shots of the show (at least)
        s32 waitRange;            // 0x04 (plus a random number below this)
        s32 designPerMille;       // 0x08 the chance of a design in a slot
        s32 countdownWaitMinEarly; // 0x0C New Year before 0:30
        s32 countdownWaitMinLate; // 0x10 New Year after 0:30
        s32 countdownWaitRange;   // 0x14
        s32 soundDelay;           // 0x18 the frames from the rise to the burst
        nn::math::VEC3_ designPlane; // 0x1C the heights of the design model at the default and the upward camera, and its depth
        f32 digitSpacing;         // 0x28 the distance of the digits of the year
    };

    BsFireworkMgr(); // 0x0021A6C4
    virtual ~BsFireworkMgr(); // 0x0021A7E4 slot 0x00
    // 0x0021A770 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x00219CB0 slot 0x0C
    oml::framework::Result Finalize() override; // 0x0021A69C slot 0x18
    oml::framework::Result Calc() override; // 0x00219FAC slot 0x24
    oml::framework::Result Draw() override; // 0x00219CAC slot 0x30

    // a digit of the year (0: the thousands) over the middle
    void FireYearDigit(s32 digitIndex); // 0x00218640
    // the particle effect of a firework at its position on the curve of the world; false if it did not start
    bool StartEffect(SeadParticleHandle* handle, u32 particleId, const nn::math::VEC3* position); // 0x002187DC
    // the program of the current minute
    void ChooseShots(); // 0x002188E0
    // a design of the list (its texture on the model effect in the village)
    void FireDesign(s32 index); // 0x00218F8C
    // a colored shot (PARTICLE_CG_ENV_FIREWORKS_E/F) at position 1..3
    void FireColored(u32 particleId, s32 color, s32 positionIndex); // 0x0021939C
    // the model effect of a design in front of the camera
    void UpdateModelEffect(s32 index); // 0x00219850
    // a shot (PARTICLE_CG_ENV_FIREWORKS_A..D) at position 1..3
    void FireShot(u32 particleId, s32 positionIndex); // 0x00219A94
    // the rise sound now and the burst sound later (indoors only the burst)
    void StartSound(u32 soundId, s32 index); // 0x00219E70

    static BsFireworkMgr* s_pInstance;
    static Param s_Param;
    // the positions of the fireworks (1..3 random, 3 the design, 4 the year)
    static nn::math::VEC3 s_Positions[FIREWORK_NUM];
    // the colors of FireColored (E, then F)
    static sead::Color4f s_Colors[2][4];

    u8 m_ShotKinds[SLOT_NUM];                              // 0x013 Shot (in the tail padding of the base)
    u8 m_ShotParams[SLOT_NUM];                             // 0x26B the position 1..3 (5: the year)
    u8 _4C3;
    g3d::modelEffect::ModelEffectHandle m_ModelEffects[FIREWORK_NUM]; // 0x4C4
    SeadParticleHandle m_Effects[FIREWORK_NUM];            // 0x500
    s32 m_Timers[FIREWORK_NUM];                            // 0x578
    s32 m_DesignIndex;                                     // 0x58C the next design of the show / digit of the year
    nn::fnd::DateTimeParameters m_Date;                    // 0x590 the minute of the program
    nn::math::VEC3 m_Positions[FIREWORK_NUM];              // 0x59C
    s32 m_DesignTimer;                                     // 0x5D8 the frames to the next design / digit
    bool m_IsDesignShowRequested;                          // 0x5DC
    bool m_IsDesignRequested;                              // 0x5DD
    bool m_IsDesignShow;                                   // 0x5DE
    bool m_IsCountdownRequested;                           // 0x5DF
    bool m_IsCountdown;                                    // 0x5E0
    AudioObj1 m_Sounds[FIREWORK_NUM];                      // 0x5E4
    s32 m_SoundTimers[FIREWORK_NUM];                       // 0x7C4
    u32 m_SoundIds[FIREWORK_NUM];                          // 0x7D8
    bool m_IsSoundHeld[FIREWORK_NUM];                      // 0x7EC
};
ASSERT_SIZE(BsFireworkMgr, 0x7F4);
