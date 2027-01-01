#pragma once

#include "decomp.h"
#include "Ac/dAcInsectMuseumBase.h"
#include "Object/dObjectState.h"
#include "Resource/dResourceGetMaterial.h"

// vtable +0x223A0 in ModuleMusIns.cro, offset_to_top 0, 47 entries
// vtable +0x22468 in ModuleMusIns.cro, offset_to_top -396, 7 entries
// vtable +0x2248C in ModuleMusIns.cro, offset_to_top -448, 2 entries
// vtable +0x224C4 in ModuleMusIns.cro, offset_to_top -728, 11 entries
class AcIsMuAnt : public ::AcInsectMuseumBase, public ::ResourceGetMaterial, public ::ObjectState<AcIsMuAnt>
{
public:
    AcIsMuAnt(); // ModuleMusIns.cro +0x01114C (import thunk 0x00150DF8)
    virtual ~AcIsMuAnt(); // ModuleMusIns.cro +0x011200 slot 0x00
    // the place of the insect in the museum (g_InsectMuseumPlaceFuncs)
    static bool Place(ssys::ma::Vec3* position, math::Angle16Vec3* rotation,
                      u8 id); // (in ModuleMusIns +0x010EF0, the table gets it from the import table of static.crs)
    virtual u32 vf_0x8C(); // ModuleMusIns.cro +0x011F5C slot 0x8C
    virtual const char* vf_0x48(); // ModuleMusIns.cro +0x011F38 slot 0x48
    virtual const char* GetModelPath() const; // ModuleMusIns.cro +0x011F64 slot 0x68
    virtual void SetupModel(); // ModuleMusIns.cro +0x010FE4 slot 0x70
};
