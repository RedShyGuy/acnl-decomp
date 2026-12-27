#pragma once

#include "decomp.h"
#include "Other/dBase.h"

// vtable +0x153C4 in ModuleAmiiboCamera.cro, offset_to_top 0, 16 entries
class BsAmiiboPhotoMgr : public ::Base
{
public:
    class CstmCamera;
    BsAmiiboPhotoMgr(); // ModuleAmiiboCamera.cro +0x0038C4 (import thunk 0x001509E0)
    virtual ~BsAmiiboPhotoMgr(); // ModuleAmiiboCamera.cro +0x003924 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleAmiiboCamera.cro +0x002F2C slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleAmiiboCamera.cro +0x003884 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleAmiiboCamera.cro +0x00307C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleAmiiboCamera.cro +0x002F24 slot 0x30
    u8 m_Unknown14[0x18]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsAmiiboPhotoMgr, 0x2C);
