#pragma once

#include "decomp.h"
#include "oml/framework/dProcess.h"
#include "nn/math/math_Vector3.h"

namespace escape {
class BsEscapeStageFish;

// (the destructor of the base escape::BsEscapeStageFish: it is in ModuleMiniGame0, code.bin calls it through the import
// table; it returns the object)
BsEscapeStageFish* DestroyBsEscapeStageFish(BsEscapeStageFish* self); // ModuleMiniGame0.cro +0x04578C (import thunk 0x00150268)

// RTTI N6escape22BsEscapeStageFishEventE @ 0x008D3680
// vtable 0x00909348 (vptr 0x00909350), offset_to_top 0, 35 entries
class BsEscapeStageFishEvent
{
public:
    BsEscapeStageFishEvent(); // (inline in its factory Process::Create<escape::BsEscapeStageFishEvent> 0x007F4544; the class is not written yet)
    virtual void vf_0x00(); // 0x005D28E0 slot 0x00 | virtual slot, introduced by escape::BsEscapeStageFishEvent
    virtual void vf_0x04(); // 0x005D28D0 slot 0x04 | virtual slot, introduced by escape::BsEscapeStageFishEvent
    virtual void CanInitialize() const; // 0x0052A438 slot 0x08 | libgarden
    virtual void HandleInitializationResult(oml::framework::Result); // 0x00521610 slot 0x10 | libgarden
    virtual void CanFinalize() const; // 0x0052A44C slot 0x14 | libgarden
    virtual void HandleFinalizationResult(oml::framework::Result); // 0x00521618 slot 0x1C | libgarden
    virtual void CanCalc() const; // 0x0052A3A0 slot 0x20 | libgarden
    virtual void vf_0x24(); // 0x007B2C88 slot 0x24 | virtual slot, introduced by AcStrcCampingCar
    virtual void HandleCalcResult(oml::framework::Result); // 0x00521714 slot 0x28 | libgarden
    virtual void CanDraw() const; // 0x0052A424 slot 0x2C | libgarden
    virtual void vf_0x30(); // 0x007B2C88 slot 0x30 | virtual slot, introduced by AcStrcCampingCar
    virtual void ProcessDrawResult(oml::framework::Result); // 0x005220E8 slot 0x34 | libgarden
    virtual void OnNotify(); // 0x00521710 slot 0x38 | libgarden
    virtual void vf_0x40(); // 0x007B2C88 slot 0x40 | virtual slot, introduced by AcStrcCampingCar
    virtual void vf_0x44(); // 0x007B2C88 slot 0x44 | virtual slot, introduced by AcStrcCampingCar
    virtual void vf_0x48(); // 0x007B2C88 slot 0x48 | virtual slot, introduced by AcStrcCampingCar
    virtual void vf_0x4C(); // 0x007B2C88 slot 0x4C | virtual slot, introduced by AcStrcCampingCar
    virtual void vf_0x50(); // 0x007B2C88 slot 0x50 | virtual slot, introduced by AcStrcCampingCar
    virtual void vf_0x54(); // 0x007B2C88 slot 0x54 | virtual slot, introduced by AcStrcCampingCar
    virtual void vf_0x58(); // 0x007B2C88 slot 0x58 | virtual slot, introduced by AcStrcCampingCar
    virtual void vf_0x5C(); // 0x007B2C88 slot 0x5C | virtual slot, introduced by AcStrcCampingCar
    virtual void vf_0x60(); // 0x004E12E4 slot 0x60 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
    virtual void vf_0x64(); // 0x004E1334 slot 0x64 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
    virtual const nn::math::VEC3& vf_0x68(); // 0x004E1310 slot 0x68 | virtual slot, introduced by escape::BsEscapeStageFishEvent
    virtual const nn::math::VEC3& vf_0x6C(); // 0x004E1320 slot 0x6C | virtual slot, introduced by escape::BsEscapeStageFishEvent
    virtual s32 vf_0x70(); // 0x004E132C slot 0x70 | virtual slot, introduced by escape::BsEscapeStageFishEvent
    virtual void vf_0x74(); // 0x004E12EC slot 0x74 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
    virtual void vf_0x78(); // 0x004E12BC slot 0x78 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
    virtual void vf_0x7C(); // 0x007B2C88 slot 0x7C | virtual slot, introduced by AcStrcCampingCar
    virtual void vf_0x80(); // 0x007B2C88 slot 0x80 | virtual slot, introduced by AcStrcCampingCar
    virtual void vf_0x84(); // 0x007B2C88 slot 0x84 | virtual slot, introduced by AcStrcCampingCar
    virtual void vf_0x88(); // 0x004E131C slot 0x88 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
};
} // namespace escape
