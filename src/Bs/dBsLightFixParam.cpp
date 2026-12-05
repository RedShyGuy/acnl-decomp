#include "Bs/dBsLightFixParam.h"
#include "Bs/dBsLightMgr.h"
#include "field/field_Extern.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadStringFormatter.h"
#include "stage/stage_Api.h"

// 0x00950588
const char* BsLightFixParam::s_Name = "フラグメントライト（固定ライトステージ用）";

// 0x00285740 (name is ours)
oml::framework::Result BsLightFixParam::Initialize()
{
    sead::FixedSafeString<256> path;
    if (stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_MUSEUM_FISH) {
        if (stage::GetCurrent() == stage::NAME_MUSEUM_FISH_1) {
            if (m_Arg == 1) {
                sead::StringFormatter formatter(&path);
                formatter.append("Light/Museum_Fish_1_fish.bltpf").flush();
            } else {
                sead::StringFormatter formatter(&path);
                formatter.append("Light/Museum_Fish_1.bltpf").flush();
            }
        } else {
            if (m_Arg == 1) {
                sead::StringFormatter formatter(&path);
                formatter.append("Light/Museum_Fish_fish.bltpf").flush();
            } else {
                sead::StringFormatter formatter(&path);
                formatter.append("Light/Museum_Fish.bltpf").flush();
            }
        }
    } else if (stage::GetCurrent() == stage::NAME_CAMP_NPC && !Func6CC54C()) {
        sead::StringFormatter formatter(&path);
        formatter.append("Light/Igloo.bltpf").flush();
    } else {
        sead::StringFormatter formatter(&path);
        formatter.append("Light/%s.bltpf").append(BsLightMgr::GetLightFileName(stage::NAME_CURRENT)).flush();
    }
    LoadLightParam(&m_Param, path);
    return BsLightFixBase::Initialize();
}

// 0x00285A0C (name is ours)
const char* BsLightFixParam::GetName()
{
    return s_Name;
}

// 0x00285A40
// 0x00285A1C (deleting dtor)
BsLightFixParam::~BsLightFixParam()
{
    // (only the members are destroyed)
}

// 0x007EF610
template oml::framework::Process* oml::framework::Process::Create<BsLightFixParam>();
