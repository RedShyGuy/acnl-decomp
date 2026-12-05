#include "Bs/dBsLightHemiSphereFix.h"
#include "Bs/dBsLightMgr.h"
#include "field/field_Extern.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadStringFormatter.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"

// 0x00950590
const char* BsLightHemiSphereFix::s_Name = "半球ライト（固定ライトステージ用）";
// 0x008484C0
const BsLightHemiSphereParam BsLightHemiSphereFix::s_DefaultParam = {
    0, 0, 0, {0.2f, 0.25f, 0.375f, 1.0f}, {0.5f, 0.4f, 0.2f, 1.0f}, 0.5f, {0.0f, 1.0f, 0.5f}, 0,
};

// 0x00305510 (name is ours)
void BsLightHemiSphereFix::ApplyDirection()
{
    nn::math::VEC3 direction(m_Param.direction.x, m_Param.direction.y, m_Param.direction.z);
    ssys::ma::NormalizeIfPossible(&direction);
    m_Light.SetDirection(direction);
}

// 0x0030571C (name is ours)
oml::framework::Result BsLightHemiSphereFix::Initialize()
{
    m_Param = s_DefaultParam;
    sead::FixedSafeString<256> path;
    if (stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_MUSEUM_FISH) {
        if (stage::GetCurrent() == stage::NAME_MUSEUM_FISH_1) {
            if (m_Arg == 1) {
                sead::StringFormatter formatter(&path);
                formatter.append("Light/Museum_Fish_1_fish.bltph").flush();
            } else {
                sead::StringFormatter formatter(&path);
                formatter.append("Light/Museum_Fish_1.bltph").flush();
            }
        } else {
            if (m_Arg == 1) {
                sead::StringFormatter formatter(&path);
                formatter.append("Light/Museum_Fish_fish.bltph").flush();
            } else {
                sead::StringFormatter formatter(&path);
                formatter.append("Light/Museum_Fish.bltph").flush();
            }
        }
    } else if (stage::GetCurrent() == stage::NAME_CAMP_NPC && !Func6CC54C()) {
        sead::StringFormatter formatter(&path);
        formatter.append("Light/Igloo.bltph").flush();
    } else {
        sead::StringFormatter formatter(&path);
        formatter.append("Light/%s.bltph").append(BsLightMgr::GetLightFileName(stage::NAME_CURRENT)).flush();
    }
    LoadLightParam(&m_Param, path);
    oml::framework::Result result = BsLightHemiSphereBase::Initialize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    // the light sets: the second light of the fish room only the first set
    if (stage::GetLightKind(stage::GetCurrent()) != stage::LIGHT_KIND_MUSEUM_FISH) {
        m_Light.m_Index = 11;
    } else {
        m_Light.m_Index = m_Arg == 1 ? 1 : 10;
    }
    m_SceneIndex = 0;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00305CDC (name is ours)
oml::framework::Result BsLightHemiSphereFix::Calc()
{
    BsLightHemiSphereBase::Calc();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00305CF0 (name is ours)
const char* BsLightHemiSphereFix::GetName()
{
    return s_Name;
}

// 0x00305D2C
// 0x00305D04 (deleting dtor)
BsLightHemiSphereFix::~BsLightHemiSphereFix()
{
    // (only the members are destroyed)
}

// 0x007F1BD8
template oml::framework::Process* oml::framework::Process::Create<BsLightHemiSphereFix>();
