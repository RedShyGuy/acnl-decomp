#include "Bs/dBsLightAmbientFix.h"
#include "Bs/dBsLightMgr.h"
#include "field/field_Extern.h"
#include "nw/ut/ut_FloatColor.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadStringFormatter.h"
#include "stage/stage_Api.h"

// 0x00950568
const char* BsLightAmbientFix::s_Name = "アンビエントライト（固定ライトステージ用）";
// 0x008480E0
const BsLightAmbientParam BsLightAmbientFix::s_DefaultParam = {{0, 0, 0, 0}, {0.0f, 0.05f, 0.2f, 1.0f}, {0, 0, 0, 0}};

// 0x002C7220 (name is ours)
void BsLightAmbientFix::ApplyParam()
{
    nw::ut::FloatColor color(m_Param.color.r, m_Param.color.g, m_Param.color.b, m_Param.color.a);
    m_Light.SetColor(color);
}

// 0x002C7248 (name is ours)
oml::framework::Result BsLightAmbientFix::Draw()
{
    BsLightBase::Draw();
    if (IsEnabled() && BsLightMgr::GetInstance()->RegisterAmbientLight(&m_Light)) {
        m_Light.AddToScene(m_SceneIndex);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C729C (name is ours)
oml::framework::Result BsLightAmbientFix::Initialize()
{
    m_Param = s_DefaultParam;
    sead::FixedSafeString<256> path;
    if (stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_MUSEUM_FISH) {
        if (stage::GetCurrent() == stage::NAME_MUSEUM_FISH_1) {
            if (m_Arg == 1) {
                sead::StringFormatter formatter(&path);
                formatter.append("Light/Museum_Fish_1_fish.bltpa").flush();
            } else {
                sead::StringFormatter formatter(&path);
                formatter.append("Light/Museum_Fish_1.bltpa").flush();
            }
        } else {
            if (m_Arg == 1) {
                sead::StringFormatter formatter(&path);
                formatter.append("Light/Museum_Fish_fish.bltpa").flush();
            } else {
                sead::StringFormatter formatter(&path);
                formatter.append("Light/Museum_Fish.bltpa").flush();
            }
        }
    } else if (stage::GetCurrent() == stage::NAME_CAMP_NPC && !Func6CC54C()) {
        sead::StringFormatter formatter(&path);
        formatter.append("Light/Igloo.bltpa").flush();
    } else {
        sead::StringFormatter formatter(&path);
        formatter.append("Light/%s.bltpa").append(BsLightMgr::GetLightFileName(stage::NAME_CURRENT)).flush();
    }
    LoadLightParam(&m_Param, path);
    BsLightBase::Initialize();
    m_Light.Initialize(NULL);
    nw::ut::FloatColor color(m_Param.color.r, m_Param.color.g, m_Param.color.b, m_Param.color.a);
    m_Light.SetColor(color);
    // the light sets: the second light of the fish room only the first set
    if (stage::GetLightKind(stage::GetCurrent()) != stage::LIGHT_KIND_MUSEUM_FISH) {
        m_Light.m_Index = 11;
    } else {
        m_Light.m_Index = m_Arg == 1 ? 1 : 10;
    }
    m_Light.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C75F0 (name is ours)
oml::framework::Result BsLightAmbientFix::Calc()
{
    BsLightBase::Calc();
    ApplyParam();
    m_Light.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C761C (name is ours)
const char* BsLightAmbientFix::GetName()
{
    return s_Name;
}

// 0x002C762C (name is ours)
oml::framework::Result BsLightAmbientFix::Finalize()
{
    m_Light.Finalize();
    BsLightBase::Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C764C (name is ours)
void BsLightAmbientFix::SetEnabled(bool isEnabled)
{
    m_Light.m_ResLight.ptr()->isLightEnabled = isEnabled;
}

// 0x0071F908 (name is ours)
bool BsLightAmbientFix::IsEnabled()
{
    return m_Light.m_ResLight.ptr()->isLightEnabled;
}

// 0x002C768C
// 0x002C7668 (deleting dtor)
BsLightAmbientFix::~BsLightAmbientFix()
{
    // (only the members are destroyed)
}

// 0x007F0910
template oml::framework::Process* oml::framework::Process::Create<BsLightAmbientFix>();
