#include "Bs/dBsLightAmbientCatalog.h"
#include "Bs/dBsLightExtern.h"
#include "Bs/dBsLightMgr.h"
#include "g3d/g3d_System.h"
#include "nw/ut/ut_FloatColor.h"

// 0x0095055C
const char* BsLightAmbientCatalog::s_Name = "アンビエントライト（カタログ用）";
// 0x00847FE8
const BsLightAmbientParam BsLightAmbientCatalog::s_DefaultParam = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 1.0f}, {0, 0, 0, 0}};

// 0x003251EC (name is ours)
void BsLightAmbientCatalog::ApplyParam()
{
    // empty (in the original too)
}

// 0x003251F0 (name is ours)
oml::framework::Result BsLightAmbientCatalog::Draw()
{
    if (g3d::IsRendering() == true) {
        oml::framework::Result result = BsLightBase::Draw();
        if (result != oml::framework::RESULT_SUCCESS) {
            return result;
        }
        if (IsEnabled() && BsLightMgr::GetInstance()->RegisterAmbientLight(&m_Light)) {
            m_Light.AddToScene(1);
        }
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0032525C (name is ours)
oml::framework::Result BsLightAmbientCatalog::Initialize()
{
    m_Param = s_DefaultParam;
    m_Param = GetCatalogAmbientParam();
    BsLightBase::Initialize();
    m_Light.Initialize(NULL);
    nw::ut::FloatColor color(m_Param.color.r, m_Param.color.g, m_Param.color.b, m_Param.color.a);
    m_Light.SetColor(color);
    m_Light.Update();
    m_SceneIndex = 1;
    m_Light.m_Index = 4;
    return oml::framework::RESULT_SUCCESS;
}

// 0x003252E0 (name is ours)
oml::framework::Result BsLightAmbientCatalog::Calc()
{
    if (g3d::IsRendering() != true) {
        return oml::framework::RESULT_SUCCESS;
    }
    oml::framework::Result result = BsLightBase::Calc();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    ApplyParam();
    m_Light.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00325328 (name is ours)
const char* BsLightAmbientCatalog::GetName()
{
    return s_Name;
}

// 0x00325338 (name is ours)
oml::framework::Result BsLightAmbientCatalog::Finalize()
{
    m_Light.Finalize();
    BsLightBase::Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00325358 (name is ours)
void BsLightAmbientCatalog::SetEnabled(bool isEnabled)
{
    m_Light.m_ResLight.ptr()->isLightEnabled = isEnabled;
}

// 0x0072582C (name is ours)
bool BsLightAmbientCatalog::IsEnabled()
{
    return m_Light.m_ResLight.ptr()->isLightEnabled;
}

// 0x00325398
// 0x00325374 (deleting dtor)
BsLightAmbientCatalog::~BsLightAmbientCatalog()
{
    // (only the members are destroyed)
}

// 0x007F21C8
template oml::framework::Process* oml::framework::Process::Create<BsLightAmbientCatalog>();
