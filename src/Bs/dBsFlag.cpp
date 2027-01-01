#include "Bs/dBsFlag.h"
#include "Ac/dAcRobjTrain.h"
#include "Bs/dBsWeatherExtern.h"
#include "g3d/g3d_System.h"
#include "nw/gfx/res/gfx_ResGraphicsFile.h"
#include "nw/gfx/res/gfx_ResMaterial.h"
#include "nw/gfx/res/gfx_ResModel.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "Other/dHeapInit.h"
#include "Other/dProcMgr.h"
#include "Other/dToolBankExtern.h"
#include "Other/dWorldCurve.h"
#include "sead/seadExpHeap.h"
#include "sead/seadHeapMgr.h"
#include "sead/seadMathCalcCommon.h"
#include "sead/seadSafeStringBase.h"
#include "stage/stage_Api.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvFgNameExtern.h"
#include <math.h>

extern const nn::math::VEC3 VEC3_ZERO;
// g_SystemTaskState.systemHeap of Other/dSystemTask.h. This unit loads the address of the pointer itself, as for a
// global of its own and not for a member of the state
// 0x0095D3F8 (name is ours)
extern sead::Heap* g_SystemHeap;

namespace {

const u32 HEAP_SIZE = 0x4A00;
const u32 MODEL_ALIGNMENT = 128;
// the arguments of Func304EA0 / Func536B74 (meanings unknown)
const u32 DESIGN_ARG = 5;
const u32 LOAD_ARG = 9;
// the train moves the cloth up to this distance
const f32 TRAIN_WIND_DISTANCE = 512.0f;
// FlagFunctor::m_Radius of KIND_0
const f32 RADIUS_KIND_0 = 24.0f;
// FlagFunctor::m_ColorScale of the cloth
const f32 CLOTH_COLOR_SCALE = 0.85f;

} // namespace

// the center of the sphere of KIND_0
// 0x0098BEE8 (name is ours)
nn::math::VEC3 g_FlagCenterKind0(14.5f, -18.0f, 0.0f);
// the values of the flag created next
// 0x0098BEF4 (name is ours)
nn::math::VEC3 g_FlagCreatePosition(1915.0f, 192.0f, 536.0f);
// 0x0098BF00 (name is ours)
nn::math::VEC3 g_FlagCreateOffset(VEC3_ZERO);
// 0x009502E0 (name is ours)
math::Angle16Vec3 g_FlagCreateRotation = {{0}, {0}, {0}};

// 0x005BF404 (name is ours)
oml::framework::Process* BsFlag::Create(const nn::math::VEC3* position, const nn::math::VEC3* offset,
                                        const math::Angle16Vec3* rotation, oml::framework::Process* parent, u32 kind)
{
    sead::ScopedCurrentHeapSetter setter(g_SystemHeap);
    if (position != NULL) {
        g_FlagCreatePosition.x = position->x;
        g_FlagCreatePosition.y = position->y;
        g_FlagCreatePosition.z = position->z;
    }
    if (offset != NULL) {
        g_FlagCreateOffset.x = offset->x;
        g_FlagCreateOffset.y = offset->y;
        g_FlagCreateOffset.z = offset->z;
    }
    if (rotation != NULL) {
        g_FlagCreateRotation.x.value = rotation->x.value;
        g_FlagCreateRotation.y.value = rotation->y.value;
        g_FlagCreateRotation.z.value = rotation->z.value;
    }
    if (parent == NULL) {
        parent = reinterpret_cast<oml::framework::Process*>(stage::GetScene());
    }
    return ProcMgr::Create(PROC_BS_FLAG, parent, kind, PROC_TYPE_BASE);
}

// 0x005BF508 slot 0x48 (name is ours)
bool BsFlag::EndInitialize()
{
    m_ModelLoader.InitializeCgfx(&m_Allocator, NULL, true);
    Func52E9D8(&m_Matrix, &m_Position, &m_Rotation);
    void* texture = m_DesignLoader.GetGraphicsFile().ptr()->textures.GetData(0);
    const nw::gfx::res::ResModelData* model =
        static_cast<const nw::gfx::res::ResModelData*>(m_ModelLoader.GetGraphicsFile().ptr()->models.GetData(0));
    nw::gfx::res::ResMaterialData* material = static_cast<nw::gfx::res::ResMaterialData*>(model->materials.GetData("m_flag"));
    if (material != NULL && texture != NULL) {
        g3d::SetTexture(nw::gfx::res::ResMaterial(material), "cloth", nw::gfx::res::ResTexture(texture));
    }
    m_Functor.Initialize(&m_Allocator, m_Matrix, false);
    m_Functor.CreateModel(nw::gfx::res::ResSceneObject(m_ModelLoader.GetGraphicsFile().ptr()->models.GetData(0)),
                          &m_Allocator);
    if (GetArg() == KIND_0) {
        m_Functor.m_Center.x = g_FlagCenterKind0.x;
        m_Functor.m_Center.y = g_FlagCenterKind0.y;
        m_Functor.m_Center.z = g_FlagCenterKind0.z;
        m_Functor.m_Radius = RADIUS_KIND_0;
    }
    return true;
}

// 0x005BF720 (name is ours)
void BsFlag::CalcWave()
{
    math::Angle16 rotateY;
    rotateY.value = 0;
    MakeWorldCurveMatrix(&m_Matrix, &m_Position, rotateY);
    const nn::math::MTX34 offset(1.0f, 0.0f, 0.0f, m_Offset.x, 0.0f, 1.0f, 0.0f, m_Offset.y, 0.0f, 0.0f, 1.0f, m_Offset.z);
    sead::Matrix34CalcCtr<f32>::multiply(m_Matrix, m_Matrix, offset);
    m_Functor.UpdateWave(m_Matrix);
}

// 0x005BF7C8 slot 0x44 (name is ours)
oml::framework::Result BsFlag::UpdateInitialize()
{
    SvFgName item(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_SHIRT));
    item.Func304EA0(DESIGN_ARG, 0, 0);
    const bool isDesignLoaded = m_DesignLoader.Func536B74(&item, m_Allocator.m_pHeap, LOAD_ARG, 1, NULL, 1, 0);
    const bool isModelLoaded =
        m_ModelLoader.LoadAsync(sead::SafeStringBase<char>("Other/flag.bcres"), m_Allocator.m_pHeap, MODEL_ALIGNMENT);
    if (isModelLoaded & isDesignLoaded) {
        return oml::framework::RESULT_SUCCESS;
    }
    return oml::framework::RESULT_RETRY;
}

// 0x005BF89C slot 0x40 (name is ours)
bool BsFlag::StartInitialize()
{
    m_Allocator.CreateExpHeap(HEAP_SIZE, HeapInit::s_pStageHeap, sead::SafeStringBase<char>("OfficeFlag"),
                              sead::Heap::HEAP_DIRECTION_FORWARD, false);
    switch (GetArg()) {
    case KIND_CLOTH:
        m_Position.x = 204.0f;
        m_Position.y = 124.0f;
        m_Position.z = 350.0f;
        m_Rotation.x.value = 0;
        m_Rotation.y.value = 0xEF98;
        m_Rotation.z.value = 0xE800;
        m_Offset.x = VEC3_ZERO.x;
        m_Offset.y = VEC3_ZERO.y;
        m_Offset.z = VEC3_ZERO.z;
        m_CalcFunc = &BsFlag::CalcCloth;
        break;
    default:
        m_CalcFunc = &BsFlag::CalcWave;
        break;
    }
    return true;
}

// 0x005BF9B0 slot 0x54 (name is ours)
bool BsFlag::EndFinalize()
{
    m_Functor.m_Model.Finalize();
    m_Functor.m_Func.Finalize();
    m_DesignLoader.Release();
    m_ModelLoader.Unload();
    m_Allocator.DestroyHeap();
    return true;
}

// 0x005BF9F4 slot 0x50 (name is ours)
oml::framework::Result BsFlag::UpdateFinalize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x005BF9FC slot 0x4C (name is ours)
bool BsFlag::StartFinalize()
{
    return true;
}

// 0x005BFA04 (name is ours)
void BsFlag::CalcCloth()
{
    nn::math::VEC3 wind(0.1f, 0.0f, 0.05f);
    const AcRobjTrain* train = g_pTrain;
    if (train != NULL && train->m_Unknown480 != 0) {
        nn::math::VEC3 distance;
        sead::Vector3CalcCtr<f32>::sub(distance, m_Position, static_cast<const nn::math::VEC3&>(train->m_Position));
        const f32 speed = train->m_Speed;
        const f32 length = std::sqrt(distance.x * distance.x + distance.y * distance.y + distance.z * distance.z);
        if (length < TRAIN_WIND_DISTANCE) {
            const f32 rate = (TRAIN_WIND_DISTANCE - length) * (1.0f / TRAIN_WIND_DISTANCE);
            if (speed > 0.0f) {
                nn::math::VEC3 trainWind(0.3f, 0.0f, 0.2f);
                const f32 scale = rate * speed;
                trainWind.x *= scale;
                trainWind.y *= scale;
                trainWind.z *= scale;
                wind.x += trainWind.x;
                wind.y += trainWind.y;
                wind.z += trainWind.z;
            } else {
                nn::math::VEC3 trainWind(-0.1f, 0.0f, 0.35f);
                const f32 scale = -(rate * speed);
                trainWind.x *= scale;
                trainWind.y *= scale;
                trainWind.z *= scale;
                wind.x += trainWind.x;
                wind.y += trainWind.y;
                wind.z += trainWind.z;
            }
        }
    }
    MakeWorldCurveMatrix(&m_Matrix, &m_Position, &m_Rotation);
    m_Functor.m_ColorScale = CLOTH_COLOR_SCALE;
    m_Functor.Update(m_Matrix, wind);
}

// 0x005BFBD8 slot 0x30
oml::framework::Result BsFlag::Draw()
{
    m_Functor.AddToScene();
    return oml::framework::RESULT_SUCCESS;
}

// 0x005BFBEC slot 0x24
oml::framework::Result BsFlag::Calc()
{
    if (m_CalcFunc != NULL) {
        (this->*m_CalcFunc)();
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x005BFC40
BsFlag::BsFlag()
    : m_CalcFunc(NULL), m_Position(g_FlagCreatePosition), m_Offset(g_FlagCreateOffset), m_Rotation(g_FlagCreateRotation)
{
}

// 0x005BFEC0 slot 0x00
// 0x005BFE68 (deleting dtor)
BsFlag::~BsFlag()
{
    // (only the members are destroyed)
}
