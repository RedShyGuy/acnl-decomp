#include "Other/dSeadParticle.h"
#include "ssys/ma/dVec3.h"
#include "Camera/dCameraGame.h"
#include "fgobj/dProc.h"
#include "fgobj/fgobj_Api.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "field/dFieldAttribute.h"
#include "math/dAngle16.h"
#include "Other/dHeapInit.h"
#include "Other/dSeadParticleHandle.h"
#include "Other/dWorldCurve.h"
#include "Particle/dParticleId.h"
#include "sead/ptcl/seadEmitterCalc.h"
#include "sead/ptcl/seadPtclInstance.h"
#include "sead/ptcl/seadPtclResource.h"
#include "nn/math/math_Quaternion.h"
#include "sead/seadExpHeap.h"
#include "sead/seadFileDevice.h"
#include "sead/seadFileDeviceMgr.h"
#include "sead/seadMathCalcCommon.h"
#include "sead/seadNew.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "Sv/dSvFgName.h"
#include <math.h>
#include <new>

extern const nn::math::VEC3 VEC3_ONE;
extern const math::Angle16Vec3 ANGLE16_VEC3_ZERO;

// 0x00958328
SeadParticle* SeadParticle::s_pInstance = NULL;
// 0x0095832C
const char* SeadParticle::s_ResourcePaths[SeadParticle::RESOURCE_NUM] = {"Particle/seadPtcl.ptcl", "Particle/minigame.ptcl"};

namespace {
// the sizes of the particle system (PtclSystem::Config)
const u8 BUFFER_LOCATION_VRAM_B = 2;
const u8 NUM_EMITTER_LOG2 = 7;
const u8 NUM_PTCL_LOG2 = 9;
const u8 NUM_EMITTER_SET_LOG2 = 7;
const u8 NUM_STRIPE_LOG2 = 5;
// the alignment of the files
const s32 FILE_ALIGNMENT = 128;
// the length of a normal of the ground below which it counts as straight up
const f32 NORMAL_EPSILON = 1.1920929e-07f;
} // namespace

// 0x00207708 (name is ours)
SeadParticle* SeadParticle::GetInstance()
{
    return s_pInstance;
}

// 0x00207718 (name is ours)
void SeadParticle::ClearUnknown21()
{
    m_Unknown21 = false;
}

// 0x00207724 (name is ours)
void SeadParticle::MakeGroundMatrix(nn::math::MTX34* matrix, const nn::math::VEC3* position, s16 rotateY, bool isOnGround)
{
    math::Angle16Vec3 rotate = {{0}, {static_cast<u16>(rotateY)}, {0}};
    MakeGroundMatrix(matrix, position, &rotate, isOnGround);
}

// 0x00545E54 (name is ours; falls into sead::Matrix34CalcCtr<float>::scaleBases in the original)
void SeadParticle::MakeGroundMatrix(nn::math::MTX34* matrix, const nn::math::VEC3* position, const math::Angle16Vec3* rotate,
                                    const nn::math::VEC3* scale, bool isOnGround)
{
    MakeGroundMatrix(matrix, position, rotate, isOnGround);
    sead::Matrix34CalcCtr<f32>::scaleBases(*matrix, scale->x, scale->y, scale->z);
}

// 0x0020774C (name is ours)
void SeadParticle::MakeGroundMatrix(nn::math::MTX34* matrix, const nn::math::VEC3* position, const math::Angle16Vec3* rotate,
                                    bool isOnGround)
{
    ssys::ma::Vec3 ground = *position;
    if (isOnGround) {
        ground.y = FdInfo::GetHeightDefault(ground, FIELD_NAME_CURRENT);
    }
    ssys::ma::Vec3 normal;
    FdInfo::GetNormal(&normal, ground, FIELD_NAME_CURRENT);
    s16 tilt = 0;
    if (stage::HasWorldCurve(stage::GetCurrent())) {
        tilt = GetWorldCurvePosition(&ground, ground).value;
    }
    *matrix = nn::math::MTX34(1.0f, 0.0f, 0.0f, ground.x, 0.0f, 1.0f, 0.0f, ground.y, 0.0f, 0.0f, 1.0f, ground.z);
    if (tilt != 0) {
        ssys::ma::RotateX(matrix, math::Angle16::Make(static_cast<u16>(tilt)));
    }
    if (std::fabs(normal.x) > NORMAL_EPSILON || std::fabs(normal.z) > NORMAL_EPSILON) {
        ssys::ma::Vec3 up(0.0f, 1.0f, 0.0f);
        ssys::ma::NormalizeIfPossible(&normal);
        nn::math::MTX34 tiltMatrix;
        nn::math::QUAT q;
        if (sead::QuatCalcCtr<f32>::makeVectorRotation(q, up, normal)) {
            sead::Matrix34CalcCtr<f32>::makeQ(tiltMatrix, q);
        } else {
            sead::Matrix34CalcCtr<f32>::makeIdentity(tiltMatrix);
        }
        sead::Matrix34CalcCtr<f32>::multiply(*matrix, *matrix, tiltMatrix);
    }
    ssys::ma::RotateY(matrix, rotate->y);
}

// 0x002078EC (name is ours)
bool SeadParticle::Create()
{
    s_pInstance = new (std::nothrow) SeadParticle;
    return s_pInstance != NULL;
}

// 0x0020791C (name is ours)
bool SeadParticle::Start2D(SeadParticleHandle* handle, u32 effectId, const nn::math::VEC3* position, const math::Angle16Vec3* rotate,
                           const nn::math::VEC3* scale)
{
    return Start(handle, effectId, position, rotate, scale, false, GROUP_2D);
}

// 0x00207940 (name is ours)
bool SeadParticle::Start2D(u32 effectId, const nn::math::VEC3* position, const math::Angle16Vec3* rotate, const nn::math::VEC3* scale)
{
    SeadParticleHandle handle;
    return Start(&handle, effectId, position, rotate, scale, false, GROUP_2D);
}

// 0x00207998 (name is ours)
bool SeadParticle::Start(SeadParticleHandle* handle, u32 effectId, const nn::math::VEC3* position, const math::Angle16Vec3* rotate,
                         const nn::math::VEC3* scale, bool isCurvedFromCamera, s32 group)
{
    handle->Clear();
    nn::math::MTX34 matrix;
    MakeEffectMatrix(&matrix, position, rotate, isCurvedFromCamera);
    if (scale->x == VEC3_ONE.x && scale->y == VEC3_ONE.y && scale->z == VEC3_ONE.z) {
        return StartMatrix(handle, effectId, group, &matrix);
    }
    sead::Matrix34CalcCtr<f32>::scaleBases(matrix, scale->x, scale->y, scale->z);
    const bool isStarted = StartMatrix(handle, effectId, group, &matrix);
    if (isStarted) {
        handle->SetMatrix(&matrix);
    }
    return isStarted;
}

// 0x00207B48 (name is ours)
bool SeadParticle::StartMatrix(u32 effectId, const nn::math::MTX34* matrix, s32 group)
{
    SeadParticleHandle handle;
    return StartMatrix(&handle, effectId, group, matrix);
}

// 0x00207B90 (name is ours)
bool SeadParticle::Start(u32 effectId, const nn::math::VEC3* position, const math::Angle16Vec3* rotate, const nn::math::VEC3* scale,
                         bool isCurvedFromCamera, s32 group)
{
    SeadParticleHandle handle;
    return Start(&handle, effectId, position, rotate, scale, isCurvedFromCamera, group);
}

// 0x00207BF8 (name is ours)
void SeadParticle::LoadMinigameResource()
{
    sead::FileDevice::LoadArg arg;
    arg.heap = HeapInit::s_pStageHeap;
    arg.bufferSizeAlignment = FILE_ALIGNMENT;
    arg.path = s_ResourcePaths[RESOURCE_MINIGAME];
    m_pResources[RESOURCE_MINIGAME] = sead::FileDeviceMgr::s_pInstance->mDefaultDevice->tryLoad(arg);
    sead::ptcl::BufferLocation location = {0};
    m_pSystem->entryResource(HeapInit::s_pStageHeap, m_pResources[RESOURCE_MINIGAME], RESOURCE_MINIGAME, location);
}

// 0x00207CA8 (name is ours)
bool SeadParticle::StartMinigame(SeadParticleHandle* handle, u32 effectId, const nn::math::VEC3* position,
                                 const math::Angle16Vec3* rotate, const nn::math::VEC3* scale)
{
    return Start(handle, effectId, position, rotate, scale, false, GROUP_MINIGAME);
}

// 0x00207CCC (name is ours)
void SeadParticle::UnloadMinigameResource()
{
    m_pSystem->deleteResource(RESOURCE_MINIGAME);
    if (m_pResources[RESOURCE_MINIGAME] != NULL) {
        operator delete(m_pResources[RESOURCE_MINIGAME]);
        m_pResources[RESOURCE_MINIGAME] = NULL;
    }
}

// 0x00207CFC (name is ours; falls into the overload below in the original)
bool SeadParticle::StartMatrix(SeadParticleHandle* handle, u32 effectId, const nn::math::MTX34* matrix, s32 group)
{
    return StartMatrix(handle, effectId, group, matrix);
}

// 0x00207D0C (name is ours)
bool SeadParticle::StartMatrix(SeadParticleHandle* handle, u32 effectId, s32 group, const nn::math::MTX34* matrix)
{
    handle->Clear();
    s32 resource = RESOURCE_COMMON;
    if (group == GROUP_MINIGAME || group == GROUP_2D) {
        resource = RESOURCE_MINIGAME;
    } else if (group >= GROUP_NUM) {
        resource = RESOURCE_OTHER;
        group = GROUP_DEFAULT;
    }
    const bool isStarted = s_pInstance->m_pSystem->createEmitterSetID(
        reinterpret_cast<sead::ptcl::Handle*>(&handle->m_pEmitterSet), *static_cast<const sead::Matrix34<f32>*>(matrix),
        effectId, resource, static_cast<u8>(group), 0xFFFFFFFF);
    if (isStarted && handle->HasUserDataBit(0) && stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        handle->ApplyLightColor();
    }
    return isStarted;
}

// 0x00207DC4 (name is ours; falls into LandCallback in the original)
void SeadParticle::GroundWaterLandCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl)
{
    LandCallback(emitter, ptcl, PARTICLE_CG_MOD, PARTICLE_CG_WATERS);
}

namespace {
// the effect of a landing particle at position with the height y (a temporary handle)
inline void StartLandEffect(s32 effect, const ssys::ma::Vec3& position, f32 y)
{
    ssys::ma::Vec3 at(position.x, y, position.z);
    SeadParticleHandle handle;
    SeadParticle::Start(&handle, effect, &at, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, SeadParticle::GROUP_DEFAULT);
}
} // namespace

// 0x00207DD0 (name is ours)
void SeadParticle::LandCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl, s32 groundEffect,
                                s32 waterEffect)
{
    const ssys::ma::Vec3 local(ptcl->mPos.x, ptcl->mPos.y, ptcl->mPos.z);
    const nn::math::MTX34 srt = *sead::ptcl::EmitterCalc::getPtclSRT(emitter, ptcl);
    ssys::ma::Vec3 world;
    sead::Vector3CalcCtr<f32>::mul(world, srt, local);
    ssys::ma::Vec3 position;
    Func52EA98(&position, &world);
    sead::ptcl::PtclSystem* system = s_pInstance->m_pSystem;
    if (system == NULL) {
        return;
    }
    if (waterEffect >= 0 || waterEffect == LAND_EFFECT_REMOVE) {
        if (GetAttribute95E93EAt(position, FIELD_NAME_CURRENT)) {
            const f32 height = FdInfo::GetSurfaceHeight(position, FIELD_NAME_CURRENT);
            if (position.y < height) {
                if (waterEffect >= 0 && std::fabs(position.y - height) < std::fabs(ptcl->mPosDiff.y) + 1.0f) {
                    StartLandEffect(waterEffect, position, height);
                }
                system->removePtcl(emitter, ptcl);
                return;
            }
        }
    }
    if (groundEffect >= 0 || groundEffect == LAND_EFFECT_REMOVE) {
        f32 height;
        if (groundEffect == LAND_EFFECT_REMOVE) {
            height = FdInfo::Func6C8C4C(position, FIELD_NAME_CURRENT);
        } else {
            height = FdInfo::GetUnitOrBgHeight(position, FIELD_NAME_CURRENT);
        }
        if (position.y >= height) {
            return;
        }
        if (groundEffect >= 0) {
            const Field* field = FdInfo::GetCurrentField();
            if (field != NULL) {
                s32 unitX;
                s32 unitZ;
                FdInfo::ToUnit(unitX, unitZ, position);
                const SvFgName* item = field->GetFg(unitX, unitZ, 0);
                if (item != NULL) {
                    const fgobj::FgModel* model = fgobj::GetFgModelOf(item);
                    ssys::ma::Vec3 center;
                    FdInfo::ToCenterWorld(&center, position);
                    bool isLanded = true;
                    if (item->IsName(SvFgName::NAME_HOLE)) {
                        // into a hole only outside of its radius
                        if (model == NULL) {
                            isLanded = false;
                        } else {
                            const f32 dx = center.x - position.x;
                            const f32 dz = center.z - position.z;
                            const s8 radius = model->collisionRadius;
                            if (dx * dx + dz * dz <= static_cast<f32>(radius * radius)) {
                                isLanded = false;
                            }
                        }
                    }
                    if (isLanded && std::fabs(position.y - height) < std::fabs(ptcl->mPosDiff.y) + 1.0f) {
                        StartLandEffect(groundEffect, position, height);
                    }
                }
            }
        }
        system->removePtcl(emitter, ptcl);
    }
}

// 0x002080B0 (name is ours; falls into LandCallback in the original)
void SeadParticle::WaterLandCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl)
{
    LandCallback(emitter, ptcl, LAND_EFFECT_NONE, PARTICLE_CG_WATER);
}

// 0x002080C0 (name is ours)
void SeadParticle::PauseCalc()
{
    m_IsCalcPaused = true;
}

// 0x002080CC (name is ours)
void SeadParticle::ResumeCalc()
{
    m_IsCalcPaused = false;
}

// 0x002080D8 (name is ours)
SeadParticle::SeadParticle() : m_pSystem(NULL), m_IsCalcPaused(false), m_Unknown21(false), m_IsDrawPaused(false)
{
    m_pResources[RESOURCE_COMMON] = NULL;
    m_pResources[RESOURCE_MINIGAME] = NULL;
    m_Config.editorHeap = NULL;
    m_Config.numEmitterLog2 = NUM_EMITTER_LOG2;
    m_Config.numPtclLog2 = NUM_PTCL_LOG2;
    m_Config.numEmitterSetLog2 = NUM_EMITTER_SET_LOG2;
    m_Config.numStripeLog2 = NUM_STRIPE_LOG2;
    m_Config.bufferLocation = BUFFER_LOCATION_VRAM_B;
    m_Config.heap = HeapInit::s_pSeadParticleHeap;
    m_Config.numResourceMax = RESOURCE_NUM;
    m_pSystem = new (std::nothrow) sead::ptcl::PtclSystem(m_Config);
    if (m_pSystem != NULL) {
        SetPerspectiveFactor(m_pSystem);
    }
    sead::FileDevice::LoadArg arg;
    arg.heap = HeapInit::s_pSeadParticleHeap;
    arg.bufferSizeAlignment = FILE_ALIGNMENT;
    arg.path = s_ResourcePaths[RESOURCE_COMMON];
    m_pResources[RESOURCE_COMMON] = sead::FileDeviceMgr::s_pInstance->mDefaultDevice->tryLoad(arg);
    sead::ptcl::BufferLocation location = {1};
    m_pSystem->entryResource(HeapInit::s_pSeadParticleHeap, m_pResources[RESOURCE_COMMON], RESOURCE_COMMON, location);
}

// 0x002082A0 slot 0x00
// 0x00208240 (deleting dtor)
SeadParticle::~SeadParticle()
{
    for (s32 i = 0; i < RESOURCE_NUM; i++) {
        if (m_pResources[i] != NULL) {
            operator delete(m_pResources[i]);
            m_pResources[i] = NULL;
        }
    }
    if (m_pSystem != NULL) {
        operator delete(m_pSystem);
        m_pSystem = NULL;
    }
}
