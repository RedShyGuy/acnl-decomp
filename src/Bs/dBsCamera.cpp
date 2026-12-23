#include "Bs/dBsCamera.h"
#include "Bs/dBsCharRoomViewMgr.h"
#include "Camera/dCameraGame.h"
#include "nn/math/math_ARMv6.h"
#include "oml/framework/dProcess.h"
#include "Other/dWorldCurve.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include <new>

// 0x0094FDE4
BsCamera* BsCamera::s_pTitleInstance = NULL;
// 0x0094FDE8
BsCamera* BsCamera::s_pInstance = NULL;

// 0x007F3404
template oml::framework::Process* oml::framework::Process::Create<BsCamera>();

// 0x0068F650 (name is ours)
g3d::Camera* BsCamera::GetG3dCamera()
{
    return m_pSubCamera != NULL ? &m_SubG3dCamera : &m_MainG3dCamera;
}

// 0x0068F7B0 (name is ours)
void BsCamera::UpdateView(g3d::Camera* g3dCamera, nn::math::MTX34* viewMtx, const CameraBase* camera, bool isMain)
{
    nn::math::VEC3 up(0.0f, 1.0f, 0.0f);
    ssys::ma::RotateX(&up, math::Angle16::Make(static_cast<u16>(-camera->m_Rotation[0])));
    ssys::ma::RotateY(&up, math::Angle16::Make(static_cast<u16>(camera->m_Rotation[1])));
    nn::math::ARMv6::MTX34LookAtC_FAST(viewMtx, &camera->m_Eye, &up, &camera->m_Target);
    if (isMain) {
        // on the curve of the world; the up vector turns with it
        nn::math::VEC3 curved;
        math::Angle16 angle = GetWorldCurvePositionFromCamera(&curved, camera->m_Eye);
        g3dCamera->SetTranslate(curved);
        GetWorldCurvePositionFromCamera(&curved, camera->m_Target);
        g3dCamera->SetTarget(curved, -camera->m_Rotation[0], camera->m_Rotation[1], angle.value);
    } else {
        g3dCamera->SetTranslate(camera->m_Eye);
        g3dCamera->SetTarget(camera->m_Target, -camera->m_Rotation[0], camera->m_Rotation[1], 0);
    }
}

// 0x0068FCFC (name is ours)
void BsCamera::InitializeOnTitle()
{
    if (s_pTitleInstance != NULL && stage::GetCurrent() == stage::NAME_TITLE && s_pInstance == NULL) {
        s_pInstance = s_pTitleInstance;
        s_pTitleInstance->Initialize();
    }
}

// 0x0068FF6C
oml::framework::Result BsCamera::Draw()
{
    GetG3dCamera()->AddToScene(m_pSubCamera != NULL ? 1 : 0);
    m_pCamera->Draw();
    if (m_pSubCamera != NULL) {
        m_pSubCamera->Draw();
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0068FFC0
oml::framework::Result BsCamera::Initialize()
{
    // on the title screen the cameras are made later (InitializeOnTitle)
    if (s_pInstance == NULL && stage::GetCurrent() == stage::NAME_TITLE) {
        s_pTitleInstance = this;
        return oml::framework::RESULT_SUCCESS;
    }
    // (the argument of a removed call)
    stage::GetCurrent();
    // the rooms wait for their view
    if (stage::IsKind(stage::KIND_PLAYER_HOUSE, stage::GetCurrent()) || stage::IsKind(stage::KIND_NPC_HOUSE, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_MODEL_HOUSE, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_ISLAND_HUT, stage::GetCurrent()) || stage::GetCurrent() == stage::NAME_CHIP_TUTORIAL) {
        if (BsCharRoomViewMgr::s_pInstance == NULL) {
            return oml::framework::RESULT_RETRY;
        }
    }
    m_KeepGameCamera = false;
    m_pGameCamera = new (std::nothrow) CameraGame();
    if (m_pGameCamera == NULL) {
        return oml::framework::RESULT_FAIL;
    }
    m_pCamera = m_pGameCamera;
    s_pTitleInstance = this;
    s_pInstance = this;
    m_MainG3dCamera.Initialize(m_pCamera->m_Target, *m_pCamera->InitPerspectiveParam(), NULL);
    UpdateView(&m_MainG3dCamera, &m_ViewMtx, m_pCamera, true);
    m_SubG3dCamera.Initialize(m_CatalogCamera.m_Target, *m_CatalogCamera.InitPerspectiveParam(), NULL);
    UpdateView(&m_SubG3dCamera, &m_SubViewMtx, &m_CatalogCamera, false);
    return oml::framework::RESULT_SUCCESS;
}

// 0x006901A0
oml::framework::Result BsCamera::Calc()
{
    CameraBase* camera = m_pCamera;
    camera->Update();
    UpdateView(&m_MainG3dCamera, &m_ViewMtx, camera, true);
    // (called through the vtable)
    static_cast<g3d::TransformNode&>(m_MainG3dCamera).Update();
    m_MainG3dCamera.CalcFrustum(&m_Frustum);
    if (CameraGame::s_pInstance == camera) {
        CameraGame::s_pInstance->SetFrustum(&m_Frustum);
    }
    CameraBase* subCamera = m_pSubCamera;
    if (subCamera != NULL) {
        subCamera->Update();
        UpdateView(&m_SubG3dCamera, &m_SubViewMtx, subCamera, false);
        static_cast<g3d::TransformNode&>(m_SubG3dCamera).Update();
        m_SubG3dCamera.CalcFrustum(&m_Frustum);
        if (CameraGame::s_pInstance == subCamera) {
            CameraGame::s_pInstance->SetFrustum(&m_Frustum);
        }
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00690288
oml::framework::Result BsCamera::Finalize()
{
    m_MainG3dCamera.Finalize();
    m_SubG3dCamera.Finalize();
    if (!m_KeepGameCamera && m_pGameCamera != NULL) {
        delete m_pGameCamera;
    }
    m_pCamera = NULL;
    m_pSubCamera = NULL;
    s_pInstance = NULL;
    s_pTitleInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x006902E4
BsCamera::BsCamera() : m_pCamera(NULL), m_pSubCamera(NULL), m_pGameCamera(NULL), m_KeepGameCamera(false)
{
}

// 0x0069037C
// 0x00690348 (deleting dtor)
BsCamera::~BsCamera()
{
    // (only the members are destroyed)
}

// 0x00766EAC (name is ours)
u32 BsCamera::GetTypeMask()
{
    return TYPE_MASK_BASE | TYPE_MASK_ENVIRONMENT;
}
