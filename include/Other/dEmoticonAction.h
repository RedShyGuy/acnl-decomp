#pragma once

#include "decomp.h"
#include "g3d/modelEffect/dModelEffectHandle.h"
#include "Human/dHumanAnimName.h"
#include "nn/math/math_MTX34.h"
#include "nn/math/math_Vector3.h"
#include "nw/gfx/res/gfx_ResSceneObject.h"
#include "Other/dSeadParticleHandle.h"

class HumanModel;

// An emotion (emoticon) of a human model: a sequence of steps, each with an animation of the body (or the face only),
// an effect (model effects and particles at the head) and a hook for the sound (EmoticonActionEx). The 65 emotions and
// 36 effects are tables of the game. Class name after the RTTI, all other names are ours.
// RTTI 14EmoticonAction @ 0x008CBCC4
// vtable 0x008F035C (vptr 0x008F0364), offset_to_top 0, 2 entries
class EmoticonAction
{
public:
    // a step of an emotion (12 bytes)
    struct Step
    {
        // hookType
        enum HookType : u8
        {
            HOOK_NONE = 0,
            HOOK_START = 1,  // vf_0x00(arg) when the step starts (or its effect starts on a loop)
            HOOK_UPDATE = 2, // vf_0x04(arg) in every frame of the step
        };

        u16 animId;     // 0x0 HumanAnimName
        u8 effectId;    // 0x2 the effect (EFFECT_NONE: none, EFFECT_STOP_ALL: the others stop)
        s8 isExclusive; // 0x3 the other effects fade out first
        u8 faceMode;    // 0x4 PlayAnim: what the face plays
        u8 isEffectOnLoop; // 0x5 the effect starts again whenever the looped animation passes its frame 0
        u8 hookType;    // 0x6 HookType
        u8 _7;
        u32 arg;        // 0x8 SeID of the hook
    };
    // an emotion: its steps (12 bytes)
    struct Info
    {
        const Step* steps; // 0x0
        u32 count;         // 0x4
        u32 unknown8;      // 0x8 (not read by this code)
    };
    // an effect: its parts as words (bits 0-9: the particle id, 0-7: the model effect file, 10-11: the placement,
    // 12-13: the side (1/2: only when the camera sees the left / right), 14-16: the joint (s_Joints; 3: between the
    // eyes), 17: a model effect instead of a particle)
    struct EffectInfo
    {
        const u32* parts; // 0x0
        u16 count;        // 0x4
    };
    // a joint that a part follows
    struct Joint
    {
        const char* name; // 0x0
        s32 index;        // 0x4
    };

    // the special effect ids of Step::effectId
    static const u8 EFFECT_NUM = 36;
    static const u8 EFFECT_STOP_ALL = 36;
    static const u8 EFFECT_NONE = 37;
    static const u8 EMOTICON_NUM = 65;
    static const u8 EMOTICON_UNKNOWN_30 = 30; // (AcPlayer::UpdateEmoticonFrame sets ACTION_FLAG_UNKNOWN_30 after 7 frames)

    // a part of an effect: a model effect or a particle at a position (44 bytes)
    struct Part
    {
        // where the part is placed (from the matrix of the head; false: the matrix of the head itself)
        typedef bool (Part::*PlaceFunc)(nn::math::MTX34* out, const nn::math::MTX34* head);

        Part(); // 0x0026A9AC
        ~Part(); // 0x004EBBAC (in the code of g3d)

        bool Update(const nn::math::MTX34* head); // 0x0026A794
        // upright: the world curve tilts it
        bool PlaceUpright(nn::math::MTX34* out, const nn::math::MTX34* head); // 0x0026A360
        // turned to the camera
        bool PlaceFacingCamera(nn::math::MTX34* out, const nn::math::MTX34* head); // 0x0026A414
        // at the root bone of the model
        bool PlaceAtRoot(nn::math::MTX34* out, const nn::math::MTX34* head); // 0x0026A568
        // upright with the scale of the head
        bool PlaceScaled(nn::math::MTX34* out, const nn::math::MTX34* head); // 0x0026A590
        // turned to the camera with the scale of the head
        bool PlaceFacingCameraScaled(nn::math::MTX34* out, const nn::math::MTX34* head); // 0x0026A600

        // (inline) the part stops at once / fades out
        void Stop()
        {
            if (m_Particle.GetEmitterSet() != NULL) {
                m_Particle.Detach();
            }
            if (m_ModelEffect.GetContainer() != NULL) {
                m_ModelEffect.Release();
            }
        }
        void Fade()
        {
            if (m_Particle.GetEmitterSet() != NULL) {
                m_Particle.Release();
            }
            if (m_ModelEffect.GetContainer() != NULL) {
                m_ModelEffect.Fade();
            }
        }

        g3d::modelEffect::ModelEffectHandle m_ModelEffect; // 0x00
        SeadParticleHandle m_Particle;                     // 0x0C
        const nn::math::VEC3* m_pPosition;                 // 0x24 the joint position (NULL: the head)
        s16 m_Unknown28;                                   // 0x28
        s16 m_Place;                                       // 0x2A index of s_PlaceFuncs
    };

    class Effects;

    // an effect of an emotion with up to four parts (252 bytes)
    struct Effect
    {
        typedef void (Effect::*StateFunc)(const nn::math::MTX34* head);

        enum State
        {
            STATE_START = 0,
            STATE_PLAY = 1,
            STATE_FADE = 2,
            STATE_NONE = 3,
        };

        Effect(); // 0x00269FA8
        ~Effect(); // 0x0026A004

        void Play(const nn::math::MTX34* head); // 0x00269A90
        void Start(const nn::math::MTX34* head); // 0x00269AE4
        void Fade(const nn::math::MTX34* head); // 0x00269F54

        // (inline) all parts stop / fade
        void StopParts()
        {
            for (Part* part = m_Parts; part != m_Parts + 4; part++) {
                part->Stop();
            }
        }
        void FadeParts()
        {
            for (Part* part = m_Parts; part != m_Parts + 4; part++) {
                part->Fade();
            }
        }

        u16 m_Unknown0;                     // 0x00
        nn::math::VEC3* m_pPositions;       // 0x04 the joint positions (m_Positions)
        nn::math::VEC3* m_pNextPosition;    // 0x08
        u32 m_PositionNum;                  // 0x0C
        nn::math::VEC3 m_Positions[3];      // 0x10
        Part m_Parts[4];                    // 0x34
        u8 m_Id;                            // 0xE4 EffectInfo of s_Effects
        const StateFunc* m_pStateFuncs;     // 0xE8 s_StateFuncs
        u32 m_State;                        // 0xEC State
        u32 m_Unknown240;                   // 0xF0 (never set; FindFree takes the fading effect with the largest)
        s16 m_RotationY;                    // 0xF4 of the model when the effect started
        Effects* m_pEffects;                // 0xF8
    };

    // the effects of an emotion action (1016 bytes)
    class Effects
    {
    public:
        Effects(); // 0x0026AC28
        ~Effects(); // 0x0026AC50

        // a free effect (else the playing one is stopped, else the oldest fading one)
        Effect* FindFree(); // 0x0026A02C
        // an effect starts (false: none)
        bool Start(u8 id, u16 animId, s8 isExclusive); // 0x0026A194
        // the effects at the head of the model
        void Update(HumanModel* model); // 0x0026A9D4
        // all effects fade
        void FadeAll(); // 0x0026AB98
        // the three values of the user data name of the model from index on (a float array; false: none)
        bool GetJointPosition(nn::math::VEC3* out, const char* name, s32 index) const; // 0x007195A8

        Effect m_Effects[4];                       // 0x000
        nw::gfx::res::ResSceneObject m_ResModel;   // 0x3F0 the resource of the model of the human
        bool m_IsActive;                     // 0x3F4 an effect plays
    };

    EmoticonAction(); // 0x00269A34
    // (the hooks of a step)
    virtual void vf_0x00(u32 arg); // 0x00269A30 slot 0x00 | virtual slot, introduced by EmoticonAction
    virtual void vf_0x04(u32 arg); // 0x002697C0 slot 0x04 | virtual slot, introduced by EmoticonAction
    ~EmoticonAction(); // 0x00269A74

    void SetModel(HumanModel* model); // 0x00269350
    // the emotion starts (animId: the body animation in place of a waiting one)
    void Start(u8 emoticon, u16 animId); // 0x00269370
    // the animation of a step (faceMode: 0 the face keeps its animation, 1/2 the face animations ANIM_FA/FB / FC/FD)
    bool PlayAnim(u16 animId, u32 playMode, u8 faceMode, f32 frame, f32 speed, f32 duration, bool isStopArms); // 0x00269664
    void Update(); // 0x002697C4

    // only the face plays the animations
    static void SetFaceOnly(bool isFaceOnly); // 0x002697B0

    // the tables
    // (in .data, as in the original)
    static Info s_Infos[EMOTICON_NUM];
    static const EffectInfo* s_Effects[EFFECT_NUM];
    static const Joint s_Joints[6];
    static Effect::StateFunc s_StateFuncs[3];
    static Part::PlaceFunc s_PlaceFuncs[8];
    static bool s_IsFaceOnly;
    // the model while Effects::Update runs, the place functions, the name of the eye joint
    static HumanModel* s_pUpdateModel;
    static const Part::PlaceFunc* s_pPlaceFuncs;
    static const char* s_EyeName;
    // the speed of the animations (and the morph of the arms when they stop), the morph of the first step
    static const f32 s_AnimSpeed;
    static const f32 s_StartMorphDuration;

    Effects m_Effects;     // 0x004
    HumanModel* m_pModel;  // 0x3FC
    u8 m_Emoticon;         // 0x400
    u8 m_Unknown401;       // 0x401
    u16 m_State;           // 0x402 1: running
    u16 m_Step;            // 0x404
    bool m_IsLooped;       // 0x406 the looped animation of the step passed its frame 0
    bool m_IsHooked;       // 0x407 the start hook was called in this frame (cleared at the end of Update)
};
ASSERT_SIZE(EmoticonAction::Step, 0xC);
ASSERT_SIZE(EmoticonAction::Part, 0x2C);
ASSERT_SIZE(EmoticonAction::Effect, 0xFC);
ASSERT_SIZE(EmoticonAction::Effects, 0x3F8);
ASSERT_SIZE(EmoticonAction, 0x408);
