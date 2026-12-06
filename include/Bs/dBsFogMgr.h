#pragma once

#include "decomp.h"
#include "g3d/dFog.h"
#include "Other/dBase.h"

// The fog of the outdoor stages: a g3d::Fog whose start, end and color follow the light of the time of the day
// (the other values come from s_Param). Member and function names are ours.
// RTTI 8BsFogMgr @ 0x008CD460
// vtable 0x008F98BC (vptr 0x008F98C4), offset_to_top 0, 16 entries
class BsFogMgr : public ::Base
{
public:
    // the fog settings (the start and end are set from the light every frame)
    struct Param
    {
        u32 type;          // 0x00 nw::gfx::res::ResFogUpdaterData::FogType
        f32 start;         // 0x04
        f32 end;           // 0x08
        f32 density;       // 0x0C
        f32 colorRatio;    // 0x10 between the two fog colors of the light
    };
    static const s32 FOG_NUM = 1;

    BsFogMgr(); // 0x00690624
    virtual ~BsFogMgr(); // 0x00690690 slot 0x00
    // 0x00690654 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x0069055C slot 0x0C
    oml::framework::Result Finalize() override; // 0x006905E0 slot 0x18
    oml::framework::Result Calc() override; // 0x006905AC slot 0x24
    oml::framework::Result Draw() override; // 0x00690528 slot 0x30
    u32 GetTypeMask() override; // 0x00766F68 slot 0x3C

    // the instance (NULL: none)
    static BsFogMgr* GetInstance(); // 0x00690518
    // the resource of the fog takes the settings (and the new color when the light changed)
    void UpdateFog(); // 0x006903AC

    static BsFogMgr* s_pInstance;
    // the name of the setting ("通常", normal)
    static const char* s_Name;
    static Param s_Param;

    g3d::Fog m_Fogs[FOG_NUM]; // 0x14
};
ASSERT_SIZE(BsFogMgr, 0x20);
