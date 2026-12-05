#include "Bs/dBsLightHemiSphereCatalog.h"
#include "g3d/g3d_System.h"
#include "ssys/ma/ma_Math.h"

// 0x0095058C
const char* BsLightHemiSphereCatalog::s_Name = "半球ライト（カタログ用）";
// 0x00848488
const BsLightHemiSphereParam BsLightHemiSphereCatalog::s_DefaultParam = {
    0, 0, 0, {0.0f, 0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f, 1.0f}, 0.5f, {0.0f, 1.0f, 0.0f}, 0,
};

// 0x00336350 (name is ours)
void BsLightHemiSphereCatalog::ApplyDirection()
{
    nn::math::VEC3 direction(m_Param.direction.x, m_Param.direction.y, m_Param.direction.z);
    ssys::ma::NormalizeIfPossible(&direction);
    m_Light.SetDirection(direction);
}

// 0x00336384 (name is ours)
oml::framework::Result BsLightHemiSphereCatalog::Draw()
{
    if (g3d::IsRendering() != true) {
        return oml::framework::RESULT_SUCCESS;
    }
    return BsLightHemiSphereBase::Draw();
}

// 0x003363AC (name is ours)
oml::framework::Result BsLightHemiSphereCatalog::Initialize()
{
    m_Param = s_DefaultParam;
    m_Param = GetCatalogHemiSphereParam();
    oml::framework::Result result = BsLightHemiSphereBase::Initialize();
    if (result == oml::framework::RESULT_SUCCESS) {
        m_SceneIndex = 1;
        m_Light.m_Index = 4;
    }
    return result;
}

// 0x0033642C (name is ours)
oml::framework::Result BsLightHemiSphereCatalog::Calc()
{
    if (g3d::IsRendering() != true) {
        return oml::framework::RESULT_SUCCESS;
    }
    return BsLightHemiSphereBase::Calc();
}

// 0x00336454 (name is ours)
const char* BsLightHemiSphereCatalog::GetName()
{
    return s_Name;
}

// 0x00336488
// 0x00336464 (deleting dtor)
BsLightHemiSphereCatalog::~BsLightHemiSphereCatalog()
{
    // (only the members are destroyed)
}

// 0x007F28D0
template oml::framework::Process* oml::framework::Process::Create<BsLightHemiSphereCatalog>();
