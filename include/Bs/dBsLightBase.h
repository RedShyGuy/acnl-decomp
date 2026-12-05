#pragma once

#include "decomp.h"
#include "Other/dBase.h"

// The base of the light processes of BsLightMgr: a g3d light that the process registers with the manager when it is
// switched on, in the scene of m_SceneIndex. Slots and members are ours (the host I/O name of the base is "謎の光").
// RTTI 11BsLightBase @ 0x008CB24C
// vtable 0x008EC824 (vptr 0x008EC82C), offset_to_top 0, 19 entries
class BsLightBase : public ::Base
{
public:
    DECOMP_NOINLINE BsLightBase() : m_SceneIndex(0) {} // 0x001C2D20
    virtual ~BsLightBase(); // 0x001C2D50 slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x001C2D40 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Initialize(); // 0x005220B8 slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Finalize(); // 0x005220D8 slot 0x18 | slot vf_0x18 of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x005220C4 slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x005220AC slot 0x30 | slot vf_0x30 of oml::framework::Process
    virtual u32 GetTypeMask(); // 0x0070E3BC slot 0x3C (name is ours)
    // the light is switched on
    virtual bool IsEnabled() = 0; // slot 0x40
    virtual void SetEnabled(bool isEnabled) = 0; // slot 0x44
    // the name of the light in the host I/O
    virtual const char* GetName(); // 0x001C2D10 slot 0x48

    static const char* s_Name;

    s32 m_SceneIndex; // 0x14
};
ASSERT_SIZE(BsLightBase, 0x18);
