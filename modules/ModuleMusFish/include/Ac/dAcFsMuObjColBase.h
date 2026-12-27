#pragma once

#include "decomp.h"
#include "Ac/dAcFishMuseumBase.h"
#include "Object/dObjectState.h"

// vtable +0x2EC74 in ModuleMusFish.cro, offset_to_top 0, 48 entries
// vtable +0x2ED40 in ModuleMusFish.cro, offset_to_top -208, 11 entries
// vtable +0x2ED74 in ModuleMusFish.cro, offset_to_top -552, 2 entries
// vtable +0x2EDAC in ModuleMusFish.cro, offset_to_top -696, 11 entries
class AcFsMuObjColBase : public ::AcFishMuseumBase, public ::ObjectState<AcFsMuObjColBase>
{
public:
    AcFsMuObjColBase(); // ModuleMusFish.cro +0x013320 (import thunk 0x00150960)
    virtual ~AcFsMuObjColBase(); // ModuleMusFish.cro +0x0133EC slot 0x00
    virtual void CleanupFish(); // ModuleMusFish.cro +0x013104 slot 0x98
    virtual const char* vf_0x48(); // ModuleMusFish.cro +0x01A98C slot 0x48
    virtual void SetupModel(); // ModuleMusFish.cro +0x01322C slot 0x70
    u8 m_Unknown228[0xA4]; // 0x228 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcFsMuObjColBase, 0x2CC);
