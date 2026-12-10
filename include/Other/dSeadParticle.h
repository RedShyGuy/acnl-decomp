#pragma once

#include "decomp.h"
#include "math/dAngle16.h"
#include "nn/math/math_MTX34.h"
#include "nn/math/math_Vector3.h"
#include "sead/ptcl/seadPtclSystem.h"

class SeadParticleHandle;

namespace sead {
namespace ptcl {
class EmitterInstance;
class PtclInstance;
} // namespace ptcl
} // namespace sead

// The particle system of the game (one instance, made at the start of the game): a sead::ptcl::PtclSystem with the
// common effects (Particle/seadPtcl.ptcl, resource 0) and the effects of the minigames (Particle/minigame.ptcl,
// resource 1, loaded with the stage); the effects start into a SeadParticleHandle. Member and function names are ours.
// RTTI 12SeadParticle @ 0x008CB7EC
// vtable 0x008EE7E8 (vptr 0x008EE7F0), offset_to_top 0, 2 entries
class SeadParticle
{
public:
    // the groups of the emitters (one BsSeadParticleDraw* process each, see BsSeadParticleMgr); the minigame and 2D
    // groups take their effects from resource 1, the groups from GROUP_NUM on from resource 2 (as group 0)
    enum Group : u8
    {
        GROUP_DEFAULT = 0,   // BsSeadParticleDrawDefault
        GROUP_FOOTMARK = 1,  // BsSeadParticleDrawFootmark
        GROUP_FIREWORKS = 2, // BsSeadParticleDrawFireworks
        GROUP_MINIGAME = 3,  // BsSeadParticleDrawMinigame (stages of stage::KIND_MINI_GAME)
        GROUP_2D = 4,        // BsSeadParticleDraw2D (the Puzzle League stage stage::NAME_MINI_GAME_1)
        GROUP_NUM = 5,
    };
    // the resources of the particle system
    enum Resource
    {
        RESOURCE_COMMON = 0,   // Particle/seadPtcl.ptcl
        RESOURCE_MINIGAME = 1, // Particle/minigame.ptcl
        RESOURCE_OTHER = 2,    // (not loaded here)
        RESOURCE_NUM = 2,      // the files of s_ResourcePaths
    };
    // no effect for the landing callbacks / the particle only disappears
    static const s32 LAND_EFFECT_NONE = -1;
    static const s32 LAND_EFFECT_REMOVE = -2;

    SeadParticle(); // 0x002080D8
    virtual ~SeadParticle(); // 0x002082A0 slot 0x00
    // 0x00208240 slot 0x04 (deleting dtor)

    // the instance (NULL: none)
    static SeadParticle* GetInstance(); // 0x00207708
    // makes the instance; false if it could not
    static bool Create(); // 0x002078EC

    // Particle/minigame.ptcl into the stage heap / out of it
    void LoadMinigameResource(); // 0x00207BF8
    void UnloadMinigameResource(); // 0x00207CCC
    // the emitters are not calculated (the draw processes skip them) / again
    void PauseCalc(); // 0x002080C0
    void ResumeCalc(); // 0x002080CC
    void ClearUnknown21(); // 0x00207718

    // the effect effectId of the group into handle at position with rotate and scale (see MakeEffectMatrix); false
    // if it could not start
    static bool Start(SeadParticleHandle* handle, u32 effectId, const nn::math::VEC3* position, const math::Angle16Vec3* rotate,
                      const nn::math::VEC3* scale, bool isCurvedFromCamera, s32 group); // 0x00207998
    // the same into a temporary handle (the effect runs on alone)
    static bool Start(u32 effectId, const nn::math::VEC3* position, const math::Angle16Vec3* rotate, const nn::math::VEC3* scale,
                      bool isCurvedFromCamera, s32 group); // 0x00207B90
    // the effect at the matrix
    static bool StartMatrix(SeadParticleHandle* handle, u32 effectId, s32 group, const nn::math::MTX34* matrix); // 0x00207D0C
    static bool StartMatrix(SeadParticleHandle* handle, u32 effectId, const nn::math::MTX34* matrix, s32 group); // 0x00207CFC
    static bool StartMatrix(u32 effectId, const nn::math::MTX34* matrix, s32 group); // 0x00207B48
    // an effect of the minigame and 2D groups (not on the curve of the world)
    static bool Start2D(SeadParticleHandle* handle, u32 effectId, const nn::math::VEC3* position, const math::Angle16Vec3* rotate,
                        const nn::math::VEC3* scale); // 0x0020791C
    static bool Start2D(u32 effectId, const nn::math::VEC3* position, const math::Angle16Vec3* rotate,
                        const nn::math::VEC3* scale); // 0x00207940
    static bool StartMinigame(SeadParticleHandle* handle, u32 effectId, const nn::math::VEC3* position,
                              const math::Angle16Vec3* rotate, const nn::math::VEC3* scale); // 0x00207CA8

    // the matrix of an effect on the ground at position (with the height of the ground if isOnGround): tilted to the
    // normal of the ground and turned by the y angle of rotate
    static void MakeGroundMatrix(nn::math::MTX34* matrix, const nn::math::VEC3* position, const math::Angle16Vec3* rotate,
                                 bool isOnGround); // 0x0020774C
    static void MakeGroundMatrix(nn::math::MTX34* matrix, const nn::math::VEC3* position, s16 rotateY, bool isOnGround); // 0x00207724
    // the same with the axes scaled by scale (FootMark; its copy lies in the code of sead)
    static void MakeGroundMatrix(nn::math::MTX34* matrix, const nn::math::VEC3* position, const math::Angle16Vec3* rotate,
                                 const nn::math::VEC3* scale, bool isOnGround); // 0x00545E54

    // a particle callback: a particle that falls into water / onto the ground starts the effect there (if it moves
    // little enough in a frame) and disappears; LAND_EFFECT_NONE: no test, LAND_EFFECT_REMOVE: it only disappears
    static void LandCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl, s32 groundEffect,
                             s32 waterEffect); // 0x00207DD0
    // LandCallback with PARTICLE_CG_WATER in the water only / with PARTICLE_CG_MOD on the ground and PARTICLE_CG_WATERS in
    // the water
    static void WaterLandCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl); // 0x002080B0
    static void GroundWaterLandCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl); // 0x00207DC4

    // (inline) the size factor of the particles of the system for the field of view of the game camera
    static void SetPerspectiveFactor(sead::ptcl::PtclSystem* system);

    static SeadParticle* s_pInstance;
    // the files of the resources
    static const char* s_ResourcePaths[RESOURCE_NUM];

    sead::ptcl::PtclSystem* m_pSystem;          // 0x04
    void* m_pResources[RESOURCE_NUM];           // 0x08 the files
    sead::ptcl::PtclSystem::Config m_Config;    // 0x10
    bool m_IsCalcPaused;                        // 0x20
    bool m_Unknown21;                           // 0x21
    bool m_IsDrawPaused;                        // 0x22 (never set here)
};
ASSERT_SIZE(SeadParticle, 0x24);

#include "Camera/dCameraGame.h"
#include <cmath>

inline void SeadParticle::SetPerspectiveFactor(sead::ptcl::PtclSystem* system)
{
    // 1.2 / tan(field of view in radians; pi / 180 is a literal in the original)
    system->field_0x8C0 = 1.2f / std::tan(CameraGame::ResetPerspectiveParam() * 2.0f * 0.5f * 0.017453292f);
}
