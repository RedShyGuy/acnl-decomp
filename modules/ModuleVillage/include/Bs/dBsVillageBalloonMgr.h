#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// vtable +0x20BAC in ModuleVillage.cro, offset_to_top 0, 22 entries
class BsVillageBalloonMgr : public ::UtlBase<Base>
{
public:
    BsVillageBalloonMgr(); // ModuleVillage.cro +0x0019E0 (import thunk 0x00150C18)
    virtual ~BsVillageBalloonMgr(); // ModuleVillage.cro +0x001AF8 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleVillage.cro +0x01CC74 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleVillage.cro +0x01CD10 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleVillage.cro +0x0019A4 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleVillage.cro +0x00199C slot 0x30
    virtual bool StartInitialize(); // ModuleVillage.cro +0x001450 slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleVillage.cro +0x001280 slot 0x44
    virtual bool EndInitialize(); // ModuleVillage.cro +0x001190 slot 0x48
    virtual bool StartFinalize(); // ModuleVillage.cro +0x001658 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleVillage.cro +0x001650 slot 0x50
    virtual bool EndFinalize(); // ModuleVillage.cro +0x0015EC slot 0x54
    u8 m_Unknown14[0x588]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsVillageBalloonMgr, 0x59C);
