#include "Bs/dBsLightPointFix.h"
#include "field/field_Extern.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadStringFormatter.h"
#include "stage/stage_Api.h"

// 0x009506C8
const char* BsLightPointFix::s_Name = "固定ポイントライト";
// 0x00848530
const BsLightPointParam BsLightPointFix::s_DefaultParam = {
    {0, 0}, 9, 0, {1.0f, 1.0f, 1.0f, 1.0f}, {1.0f, 1.0f, 1.0f, 1.0f}, {0.0f, 0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f},
    0.0f, 100.0f, {},
};

// 0x00285A60 (name is ours)
oml::framework::Result BsLightPointFix::Initialize()
{
    m_Param = s_DefaultParam;
    sead::FixedSafeString<256> path;
    if (stage::GetCurrent() == stage::NAME_CAMP_NPC && !Func6CC54C()) {
        sead::StringFormatter formatter(&path);
        formatter.append("Light/Igloo.bltpp").flush();
    } else {
        sead::StringFormatter formatter(&path);
        formatter.append("Light/%s.bltpp").append(stage::GetName(stage::NAME_CURRENT)).flush();
    }
    LoadLightParam(&m_Param, path);
    BsLightPointBase::Initialize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00285BA0 (name is ours)
const char* BsLightPointFix::GetName()
{
    return s_Name;
}

// 0x00285BDC
// 0x00285BB0 (deleting dtor)
BsLightPointFix::~BsLightPointFix()
{
    // (only the members are destroyed)
}

// 0x007EF638
template oml::framework::Process* oml::framework::Process::Create<BsLightPointFix>();
