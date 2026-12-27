#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "sead/hostio/seadNode.h"

// vtable +0x15308 in ModuleAmiiboCamera.cro, offset_to_top 0, 16 entries
// vtable +0x15350 in ModuleAmiiboCamera.cro, offset_to_top -20, 1 entries
class BsAmiiboCamera : public ::Base, public ::sead::hostio::Node
{
public:
    BsAmiiboCamera(); // ModuleAmiiboCamera.cro +0x002958 (import thunk 0x00150800)
    virtual ~BsAmiiboCamera(); // ModuleAmiiboCamera.cro +0x002A08 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleAmiiboCamera.cro +0x002064 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleAmiiboCamera.cro +0x0028D0 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleAmiiboCamera.cro +0x002508 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleAmiiboCamera.cro +0x00205C slot 0x30
    u32 GetTypeMask(); // ModuleAmiiboCamera.cro +0x0125BC slot 0x3C
    u8 m_Unknown18[0xA4]; // 0x18 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsAmiiboCamera, 0xBC);
