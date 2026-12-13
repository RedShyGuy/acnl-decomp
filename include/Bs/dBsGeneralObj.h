#pragma once

#include "decomp.h"
#include "g3d/dResourceLoader.h"
#include "g3d/dSkeletalAnim.h"
#include "g3d/dSkeletalModel.h"
#include "math/dAngle16.h"
#include "nn/math/math_MTX34.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBase.h"
#include "Other/dSeadParticleHandle.h"
#include "ssys/ma/dHeapAllocator.h"
#include "Utl/dUtlBase.h"

namespace sead {
class Heap;
} // namespace sead

// A model of a file with a skeletal animation, created by the stage modules (all names but the class are ours): it stands
// at a position (on the curve of the world) or follows a bone of a human model, can play the animations of its file and an
// effect at one of its bones. Each object has an id (< 32) that is marked while it exists.
// RTTI 12BsGeneralObj @ 0x008CB514
// vtable 0x008EDFD8 (vptr 0x008EDFE0), offset_to_top 0, 25 entries
class BsGeneralObj : public ::UtlBase<Base>
{
public:
    // the parameters of an object (copied by the constructor)
    struct Param
    {
        Param() {}
        // the parameters with a free id (FindFreeGeneralObjId; game code, not decompiled yet; name is ours)
        Param(sead::Heap* parent, const char* path, g3d::ResourceLoader* sharedLoader, u32 bufferOption); // 0x002B8610

        sead::Heap* parent;                // 0x00 the heap the object's heap is made in
        const char* path;                  // 0x04 the model file
        u32 id;                            // 0x08 (< 32; the argument of the process)
        g3d::ResourceLoader* sharedLoader; // 0x0C the textures etc. it shares (NULL: none)
        u32 bufferOption;                  // 0x10 of the model (g3d::Model::Create)
    };

    // the play modes of PlayAnim (2: the loop flag of the animation decides)
    static const u32 PLAY_MODE_FROM_ANIM = 2;

    // the arguments of the next constructor (set by Create)
    struct CreateArg
    {
        const nn::math::VEC3* pPosition;     // 0x0 (NULL: the origin, the matrix is not made from it)
        const math::Angle16Vec3* pRotation;  // 0x4
        const Param* pParam;                 // 0x8
    };

    BsGeneralObj(); // 0x001F9938
    virtual ~BsGeneralObj(); // slot 0x00 (deleting: slot 0x04)
    oml::framework::Result Calc() override; // 0x001F9434 slot 0x24
    oml::framework::Result Draw() override; // 0x001F9410 slot 0x30
    bool StartInitialize() override; // 0x001F9350 slot 0x40
    oml::framework::Result UpdateInitialize() override; // 0x001F92E8 slot 0x44
    bool EndInitialize() override; // 0x001F91DC slot 0x48
    bool StartFinalize() override; // 0x001F93FC slot 0x4C
    oml::framework::Result UpdateFinalize() override; // 0x001F93F4 slot 0x50
    bool EndFinalize() override; // 0x001F93BC slot 0x54
    // the skeletal animation of the file at index / of the name / an animation, with a play mode (0 once, 1 loop,
    // PLAY_MODE_FROM_ANIM), a speed and a frame range (endFrame 0: the end of the animation)
    virtual void PlayAnim(u32 index, u32 playMode, f32 speed, f32 startFrame, f32 endFrame); // 0x001F96E4 slot 0x58
    virtual void PlayAnim(const char* name, u32 playMode, f32 speed, f32 startFrame, f32 endFrame); // 0x001F9628 slot 0x5C
    virtual void PlayAnim(void* anim, u32 playMode, f32 speed, f32 startFrame, f32 endFrame); // 0x001F957C slot 0x60

    // the constant color 0 of a material: a color 0xRRGGBBAA / the four parts
    bool SetMaterialColor(u32 material, u32 color); // 0x001F9744
    bool SetMaterialColor(u32 material, s32 r, s32 g, s32 b, s32 a); // 0x001F97C8
    // an object as a child of parent
    static oml::framework::Process* Create(oml::framework::Process* parent, const Param* param,
                                           const nn::math::VEC3* position,
                                           const math::Angle16Vec3* rotation); // 0x001F984C
    void StopEffect(); // 0x001F9890
    // the effect at a bone (nothing while one runs)
    void StartEffect(u32 effectId, s32 bone); // 0x001F98D0
    // the world matrix of a bone (isCurved: on stages with the curve of the world from the position and rotation of the
    // object); false for a negative index
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool GetBoneMatrix(nn::math::MTX34* out, s32 bone, bool isCurved) const; // 0x00712900

    static CreateArg s_CreateArg;

    ssys::ma::HeapAllocator m_Alloc;      // 0x014 "BsGeneralObj"
    g3d::ResourceLoader m_Resource;       // 0x01C
    g3d::SkeletalModel m_Model;           // 0x124
    g3d::SkeletalAnim m_Anim;             // 0x130
    u8 m_HasAnim;                         // 0x148
    nn::math::VEC3 m_Position;            // 0x14C
    math::Angle16Vec3 m_Rotation;         // 0x158
    f32 m_Scale;                          // 0x160
    nn::math::MTX34 m_Matrix;             // 0x164
    nn::math::MTX34 m_BoneMatrix;         // 0x194 the matrix of the followed bone
    SeadParticleHandle m_Effect;          // 0x1C4
    u8 m_IsEffect;                        // 0x1DC
    s32 m_EffectBone;                     // 0x1E0
    u8 m_IsAnimating;                     // 0x1E4
    u8 m_IsMatrixFromPosition;            // 0x1E5
    u8 m_IsVisible;                       // 0x1E6
    Param m_Param;                        // 0x1E8
    u8 m_IsLoaded;                        // 0x1FC
    s32 m_FollowedBone;                   // 0x200 (-1: none)
    class AcNpc* m_pFollowed;             // 0x204 the NPC whose bone it follows (its HumanModel)
    nn::math::VEC3 m_FollowOffset;        // 0x208
};

// (game code, not decompiled yet; names are ours) the ids of the existing general objects in a bit set (0x00953AFC; ids
// of 32 and more are ignored)
void SetGeneralObjId(u32 id); // 0x002B8540
// the first id that is not set (0: none free)
u32 FindFreeGeneralObjId(); // 0x002B856C
void ClearGeneralObjId(u32 id); // 0x002B85DC

ASSERT_OFFSET(BsGeneralObj, m_Resource, 0x1C);
ASSERT_OFFSET(BsGeneralObj, m_Model, 0x124);
ASSERT_OFFSET(BsGeneralObj, m_Position, 0x14C);
ASSERT_OFFSET(BsGeneralObj, m_Effect, 0x1C4);
ASSERT_OFFSET(BsGeneralObj, m_Param, 0x1E8);
ASSERT_SIZE(BsGeneralObj, 0x214);
