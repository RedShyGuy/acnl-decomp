#include "Bs/dBsLightDiffuseCatalog.h"
#include "Bs/dBsLightParam.h"
#include "g3d/g3d_System.h"

// 0x00950578
const char* BsLightDiffuseCatalog::s_Name = "フラグメントライト（カタログ用）";

// 0x00325920 (name is ours)
void BsLightDiffuseCatalog::ApplyValue()
{
    // empty (in the original too)
}

// 0x00325924 (name is ours)
oml::framework::Result BsLightDiffuseCatalog::Draw()
{
    if (g3d::IsRendering() != true) {
        return oml::framework::RESULT_SUCCESS;
    }
    return BsLightFixBase::Draw();
}

// 0x0032594C (name is ours)
oml::framework::Result BsLightDiffuseCatalog::Initialize()
{
    m_Param = GetCatalogDiffuseParam();
    oml::framework::Result result = BsLightFixBase::Initialize();
    if (result == oml::framework::RESULT_SUCCESS) {
        m_SceneIndex = 1;
        m_Light.m_Index = 4;
    }
    return result;
}

// 0x003259A4 (name is ours)
oml::framework::Result BsLightDiffuseCatalog::Calc()
{
    if (g3d::IsRendering() != true) {
        return oml::framework::RESULT_SUCCESS;
    }
    return BsLightFixBase::Calc();
}

// 0x003259CC (name is ours)
const char* BsLightDiffuseCatalog::GetName()
{
    return s_Name;
}

// 0x003259DC (name is ours)
oml::framework::Result BsLightDiffuseCatalog::Finalize()
{
    BsLightFixBase::Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00325A10
// 0x003259EC (deleting dtor)
BsLightDiffuseCatalog::~BsLightDiffuseCatalog()
{
    // (only the members are destroyed)
}

// 0x007F2278
template oml::framework::Process* oml::framework::Process::Create<BsLightDiffuseCatalog>();
