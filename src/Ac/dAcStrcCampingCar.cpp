#include "Ac/dAcStrcCampingCar.h"
#include "Bs/dBsCamera.h"
#include "Bs/dBsShadowViewMgr.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "Bs/dBsSvMgr.h"
#include "Other/dHeapInit.h"
#include "Other/dTicketList.h"
#include "Other/dWorldCurve.h"
#include "Sc/dScStage.h"
#include "Sound/dSoundLabel.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "bg/bg_Extern.h"
#include "field/dFdInfo.h"
#include "g3d/dResourceLoader.h"
#include "g3d/g3d_System.h"
#include "netgame/netgame_Api.h"
#include "nw/anim/res/anim_ResAnim.h"
#include "nw/gfx/gfx_Model.h"
#include "nw/gfx/res/gfx_ResGraphicsFile.h"
#include "nw/gfx/res/gfx_ResModel.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "sead/seadExpHeap.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadStringFormatter.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"

namespace {
// a camping car info of ScStage (only the two bytes of the camping car; name is ours)
struct CampingCarInfo
{
    u8 unk_0x00[0x88];
    u8 model;   // 0x88
    s8 texture; // 0x89
};

// the material of the scene object's model of the name (NULL: none)
inline nw::gfx::res::ResMaterialData* GetMaterial(const void* model, const char* name)
{
    return static_cast<nw::gfx::res::ResMaterialData*>(
        const_cast<void*>(nw::gfx::res::ResModel(const_cast<void*>(model)).ptr()->materials.GetData(name)));
}
} // namespace

// 0x0071FF7C (name is ours)
DECOMP_NOINLINE u8 GetCampingCarInfoModel(const void* info)
{
    const u8 model = static_cast<const CampingCarInfo*>(info)->model;
    if (model >= 2) {
        return 0;
    }
    return model;
}

// 0x0071FF8C (name is ours)
s8 GetCampingCarInfoTexture(const void* info)
{
    return static_cast<const CampingCarInfo*>(info)->texture;
}

// (ARMCC builds the values with the static initializer 0x0079BB08)
// 0x0094EFD4
AcStrcCampingCar::Param AcStrcCampingCar::s_Param = {
    static_cast<f32>(static_cast<u16>(FdInfo::UNIT_WORLD_SIZE_XF * 0.2f)),
    FdInfo::UNIT_WORLD_SIZE_XF,
};
// 0x0079BB08 (static initializer)

// 0x002AA0A0
AcStrcCampingCar::AcStrcCampingCar()
    : m_ResourceMgr(), m_pDoorInAnim(NULL), m_pDoorOutAnim(NULL), m_pEngineAnim(NULL), m_pShadowMaterial(NULL),
      m_pBodyMaterial(NULL), m_ModelIndex(0), m_TextureIndex(0), m_State(STATE_NUM), m_SoundId(-1), m_Timer(0),
      m_TimerEnd(0), m_EngineTimer(0), m_EngineTimerEnd(0), m_DoorTimer(0), m_DoorTimerEnd(0), m_Flags(0)
{
}

// 0x002AA228 slot 0x00
// 0x002AA1A8 slot 0x04 (deleting dtor)
AcStrcCampingCar::~AcStrcCampingCar()
{
    // (only the members and the bases are destroyed)
}

// 0x002A9698 slot 0xD8
bool AcStrcCampingCar::StartInitialize()
{
    AcStrcSetupFromArg(this);
    ScStage* scene = stage::GetScene();
    if (scene != NULL) {
        const void* info =
            scene->GetCampingCarInfo(Func1500B0(this) == STRUCTURE_CAMPING_CAR_1 ? 0 : 1);
        if (info != NULL) {
            m_ModelIndex = GetCampingCarInfoModel(info);
            m_TextureIndex = GetCampingCarInfoTexture(info);
        }
    }
    sead::ExpHeap* heap = HeapInit::s_pStrcHeap;
    m_Allocator.CreateExpHeap(0x2800, heap, "AcStrcCampingCar::Allocator", sead::Heap::HEAP_DIRECTION_FORWARD, false);
    m_ResourceMgr.Initialize(heap, 256000);
    return true;
}

// 0x002A93E8 slot 0xDC
oml::framework::Result AcStrcCampingCar::UpdateInitialize()
{
    {
        sead::FixedSafeString<80> path;
        sead::StringFormatter formatter(&path);
        formatter.append("Strc/sobj/sobj_RVcar%02d/sobj_RVcar%02d.bcres");
        formatter.appendValue(static_cast<s32>(m_ModelIndex));
        formatter.appendValue(static_cast<s32>(m_ModelIndex));
        formatter.flush();
        m_ModelKey = m_ResourceMgr.Load(path.getCString());
    }
    {
        sead::FixedSafeString<80> path;
        sead::StringFormatter formatter(&path);
        formatter.append("Strc/RVcarTex/RVcar%02d_%02d.bcres");
        formatter.appendValue(static_cast<s32>(m_ModelIndex));
        formatter.appendValue(m_TextureIndex);
        formatter.flush();
        m_TextureKey = m_ResourceMgr.Load(path.getCString());
    }
    return (m_ModelKey.IsValid() & m_TextureKey.IsValid()) ? oml::framework::RESULT_SUCCESS
                                                           : oml::framework::RESULT_RETRY;
}

// (inline) the fading between day and night of the body and the shadow from the camera
DECOMP_ALWAYS_INLINE void AcStrcCampingCar::UpdateLight()
{
    if (BsStrcMgr::s_pInstance != NULL) {
        if (BsStrcMgr::s_pInstance->m_IsNight) {
            if (!m_DayNight.m_IsNight) {
                m_DayNight.Set(true, true, false);
            }
        } else if (m_DayNight.m_IsNight) {
            m_DayNight.Set(false, false, false);
        }
        if (m_DayNight.Update() && m_pBodyMaterial != NULL) {
            g3d::SetConstantColor(m_pBodyMaterial, 0, -1, -1, -1, static_cast<s32>(m_DayNight.m_Value * 255.0f));
        }
    }
    BsCamera* camera = BsCamera::s_pInstance;
    if (camera != NULL && m_pShadowMaterial != NULL) {
        nn::math::VEC3 target = camera->m_MainG3dCamera.m_pViewData->targetPosition;
        nn::math::VEC3 position;
        GetWorldCurvePosition(&position, static_cast<const nn::math::VEC3&>(m_Position));
        const f32 falloff = BsShadowViewMgr::GetFalloff(&target, &position);
        g3d::SetConstantColor(m_pShadowMaterial, 1, -1, -1, -1,
                              static_cast<u8>(static_cast<u32>(static_cast<f32>(env::GetShadowAlpha8()) * falloff)));
    }
}

// 0x002A8B70 slot 0xE0
bool AcStrcCampingCar::EndInitialize()
{
    AcStrcSetupDemoActor(this);
    m_ReachDistanceSq = s_Param.reach * s_Param.reach;

    g3d::ResourceLoader* model = m_ResourceMgr.Get(m_ModelKey);
    model->Read(0x10000, 0x20000, 0x30000);
    model->InitializeCgfx(&m_Allocator, NULL, true);
    model->InitializeCgfx(&m_Allocator, BsStrcMgr::s_pInstance->GetSobjLut(), true);
    const void* resModel = model->GetGraphicsFile().GetModels(0);
    m_Model.Create(nw::gfx::res::ResSceneObject(resModel), &m_Allocator, &m_Allocator, 0, true, 1);
    m_pShadowMaterial = GetMaterial(resModel, "m_shadow");
    m_pBodyMaterial = GetMaterial(resModel, "m_b");
    m_pDoorInAnim = model->GetGraphicsFile().ptr()->skeletalAnims.GetData("RVcar_door_in");
    m_pDoorOutAnim = model->GetGraphicsFile().ptr()->skeletalAnims.GetData("RVcar_door_out");
    m_pEngineAnim = model->GetGraphicsFile().ptr()->skeletalAnims.GetData("RVcar_engine");
    m_Anim.Build(&m_Model, nw::anim::res::ResAnim(m_pDoorInAnim), &m_Allocator, 0);
    m_Model.SetSkeletalAnim(&m_Anim);
    m_Anim.SetFrame(0.0f);
    m_Anim.SetSpeed(0.0f);

    g3d::ResourceLoader* texture = m_ResourceMgr.Get(m_TextureKey);
    texture->InitializeCgfx(&m_Allocator, NULL, true);
    nw::gfx::res::ResMaterial material(GetMaterial(m_Model.GetModel()->GetResModel().ptr(), "m_b"));
    nw::gfx::res::ResTexture image(texture->GetGraphicsFile().ptr()->textures.GetData(0));
    {
        sead::FixedSafeString<64> name;
        sead::StringFormatter formatter(&name);
        formatter.append("dummy_RVcar0%d_base");
        formatter.appendValue(static_cast<s32>(m_ModelIndex));
        formatter.flush();
        g3d::SetTexture(material, name.getCString(), image);
    }

    UpdateLight();
    m_Model.UpdateAnims();
    nn::math::MTX34 mtx;
    const math::Angle16 rotateY = {0};
    MakeWorldCurveMatrixNoCamera(&mtx, static_cast<const nn::math::VEC3*>(&m_Position), rotateY);
    m_Model.SetMatrix(mtx);
    m_Model.Update();

    const nn::math::VEC3 talkPosition(m_Position.x + FdInfo::UNIT_WORLD_SIZE_HALF_XF, m_Position.y + 0.0f,
                                      m_Position.z + FdInfo::UNIT_WORLD_SIZE_HALF_ZF);
    AcStrcSetTalkPosition(this, &talkPosition);
    m_ViewSphere.center.x = m_Position.x - 16.0f;
    m_ViewSphere.center.y = m_Position.y + 44.0f;
    m_ViewSphere.center.z = m_Position.z;
    m_ViewSphere.radius = FdInfo::UNIT_WORLD_SIZE_XF * 2.0f;

    m_Sound.m_Obj.SetType11Entry();
    m_Sound.Start(static_cast<const nn::math::VEC3*>(&m_Position));
    m_DoorSound.Start(static_cast<const nn::math::VEC3*>(&m_Position));

    if (Func1500B0(this) == STRUCTURE_CAMPING_CAR_1) {
        ChangeState(STATE_IDLE);
    } else if (Func1500B0(this) == STRUCTURE_CAMPING_CAR_2) {
        SvTownFlags& flags = GetGardenData()->townData.townFlags;
        if (flags.unk_0xF_1) {
            if (!netgame::IsMultiplePlayer()) {
                ChangeState(STATE_ENGINE);
                return true;
            }
            flags.unk_0xF_1 = false;
        }
        ChangeState(STATE_IDLE);
    }
    return true;
}

// 0x002A9860
void AcStrcCampingCar::StartHonk(u32 soundId)
{
    if ((m_UtlFlags & UTL_FLAG_INITIALIZED) && m_State == STATE_IDLE) {
        m_SoundId = soundId;
        ChangeState(STATE_SOUND);
    }
}

// 0x002A988C slot 0xEC
bool AcStrcCampingCar::EndFinalize()
{
    m_Sound.Stop();
    m_DoorSound.Stop();
    return true;
}

// 0x002A98AC slot 0xE8
oml::framework::Result AcStrcCampingCar::UpdateFinalize()
{
    if (m_Model.GetNode() != NULL) {
        m_Model.Finalize();
    }
    if (m_Anim.m_pAnimObject != NULL) {
        m_Anim.Finalize();
    }
    m_ResourceMgr.Finalize();
    m_Allocator.DestroyHeap();
    return oml::framework::Process::Finalize();
}

// 0x002A99A4 slot 0xE4
bool AcStrcCampingCar::StartFinalize()
{
    return true;
}

// 0x002A99AC
void AcStrcCampingCar::CalcSound()
{
    ChangeState(STATE_IDLE);
}

// 0x002A99B4
void AcStrcCampingCar::ChangeState(u8 state)
{
    if (m_State < STATE_NUM) {
        (this->*s_StateFuncs[m_State].end)();
    }
    if (state < STATE_NUM) {
        m_Timer = 0;
        m_TimerEnd = 0;
        m_EngineTimer = 0;
        m_EngineTimerEnd = 0;
        m_State = state;
        (this->*s_StateFuncs[state].begin)();
    }
}

// 0x002A9A58
void AcStrcCampingCar::CalcIdle()
{
    // empty (in the original too)
}

// 0x002A9A5C slot 0x80
bool AcStrcCampingCar::vf_0x80()
{
    return true;
}

// 0x002A9A64
void AcStrcCampingCar::EndSound()
{
    // empty (in the original too)
}

// 0x002A9A68
void AcStrcCampingCar::EndIdle()
{
    // empty (in the original too)
}

// 0x002A9A6C slot 0x7C
void AcStrcCampingCar::vf_0x7C(u32 a, u32)
{
    if (a) {
        m_Anim.ChangeAnim(nw::anim::res::ResAnim(m_pDoorInAnim));
        m_Anim.SetFrame(0.0f);
        m_Anim.SetSpeed(1.0f);
    } else {
        m_Anim.ChangeAnim(nw::anim::res::ResAnim(m_pDoorOutAnim));
        m_Anim.SetFrame(0.0f);
        m_Anim.SetSpeed(1.0f);
    }
    m_DoorSound.StartSound(SE_OBJ_CAMPINGCAR_OPEN);
    m_Flags |= FLAG_DOOR;
    m_DoorTimer = 0;
    m_DoorTimerEnd = 35;
}

// 0x002A9B18
void AcStrcCampingCar::CalcEngine()
{
    if (stage::GetCurrent() == stage::NAME_AUTO_CAMP_L) {
        if (m_Timer >= m_TimerEnd && m_Anim.GetFrame() == 0.0f) {
            m_Sound.StartSound(SE_OBJ_CAMPINGCAR_STOP);
            ChangeState(STATE_IDLE);
            return;
        }
        if (m_Timer < m_TimerEnd) {
            m_Timer++;
        }
        m_Sound.HoldSound(SE_OBJ_CAMPINGCAR_STOPPING_LOOP);
        return;
    }
    if (m_Flags & FLAG_UNKNOWN_1) {
        if (m_Timer >= m_TimerEnd && m_Anim.GetFrame() == 0.0f) {
            ChangeState(STATE_IDLE);
        } else if (m_Timer < m_TimerEnd) {
            m_Timer++;
        }
    } else if (Func566AD0() && !(m_Flags & FLAG_HIDDEN)) {
        m_Flags |= FLAG_UNKNOWN_1;
    }
    if (m_EngineTimer >= m_EngineTimerEnd && m_Anim.GetFrame() == 0.0f) {
        m_Sound.StartSound(SE_OBJ_CAMPINGCAR_STOP);
        ChangeState(STATE_IDLE);
        return;
    }
    if (m_EngineTimer < m_EngineTimerEnd) {
        m_EngineTimer++;
    }
    m_Sound.HoldSound(SE_OBJ_CAMPINGCAR_STOPPING_LOOP);
}

// 0x002A9C94
void AcStrcCampingCar::EndEngine()
{
    m_Anim.ChangeAnim(nw::anim::res::ResAnim(m_pDoorInAnim));
    m_Anim.SetFrame(0.0f);
    m_Anim.SetSpeed(0.0f);
}

// 0x002A9CD8
void AcStrcCampingCar::BeginSound()
{
    if (m_SoundId >= 0) {
        m_Sound.StartSound(m_SoundId);
    }
}

// 0x002A9CF0
void AcStrcCampingCar::BeginIdle()
{
    // empty (in the original too)
}

// 0x002A9CF4 slot 0xC8
void AcStrcCampingCar::vf_0xC8(InfoC8* out)
{
    out->angle = AcStrcGetKindAngle(6);
    out->kind = 6;
    out->sound = SE_OBJ_CAMPINGCAR_KNOCKED;
    out->value = AcStrcGetKindValue(6);
}

// 0x002A9D34
void AcStrcCampingCar::BeginEngine()
{
    m_Anim.ChangeAnim(nw::anim::res::ResAnim(m_pEngineAnim));
    m_Anim.SetFrame(0.0f);
    m_Anim.SetSpeed(1.0f);
    m_Timer = 0;
    m_TimerEnd = 30;
    m_EngineTimer = 0;
    m_EngineTimerEnd = 240;
    GetGardenData()->townData.townFlags.unk_0xF_1 = false;
}

// 0x002A9DB4 slot 0xCC
void AcStrcCampingCar::vf_0xCC(InfoCC* out)
{
    out->kind = 6;
    out->value = AcStrcGetKindValue(6);
}

// 0x002A9DD0 slot 0x30
oml::framework::Result AcStrcCampingCar::Draw()
{
    if (!(m_Flags & FLAG_HIDDEN)) {
        m_Model.AddToScene(0);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002A9DF4 slot 0x24
oml::framework::Result AcStrcCampingCar::Calc()
{
    if (m_UnknownAcStrc87) {
        AcStrcFunc1500D0(this);
    }
    if (!m_Anim.IsFinished()) {
        m_Model.UpdateAnims();
    }
    m_Model.Update();
    if (m_State < STATE_NUM) {
        (this->*s_StateFuncs[m_State].calc)();
    }
    if ((m_Flags & FLAG_DOOR) && m_Anim.IsFramePassed(35.0f)) {
        m_Flags &= ~FLAG_DOOR;
        m_DoorSound.StartSound(SE_OBJ_CAMPINGCAR_CLOSE);
    }
    m_Sound.SetPosition(static_cast<const nn::math::VEC3*>(&m_Position));
    m_DoorSound.SetPosition(static_cast<const nn::math::VEC3*>(&m_Position));
    UpdateLight();
    BsCamera* camera = BsCamera::s_pInstance;
    if (camera != NULL) {
        nw::math::SPHERE sphere;
        GetWorldCurvePositionFromCamera(&sphere.center, m_ViewSphere.center);
        sphere.radius = m_ViewSphere.radius;
        if (camera->m_Frustum.IntersectSphere(sphere)) {
            m_Flags &= ~FLAG_HIDDEN;
            return oml::framework::RESULT_SUCCESS;
        }
    }
    m_Flags |= FLAG_HIDDEN;
    return oml::framework::RESULT_SUCCESS;
}

// 0x007EFFDC
template oml::framework::Process* oml::framework::Process::Create<AcStrcCampingCar>();
