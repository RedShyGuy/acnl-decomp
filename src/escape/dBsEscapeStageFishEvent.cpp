#include "escape/dBsEscapeStageFishEvent.h"

extern const nn::math::VEC3 VEC3_ZERO;

namespace escape {
// (inline in its factory Process::Create<escape::BsEscapeStageFishEvent> 0x007F4544; the class is not written yet)
escape::BsEscapeStageFishEvent::BsEscapeStageFishEvent()
{
}

// 0x005D28E0 slot 0x00 | virtual slot, introduced by escape::BsEscapeStageFishEvent
void escape::BsEscapeStageFishEvent::vf_0x00()
{
    DestroyBsEscapeStageFish(reinterpret_cast<BsEscapeStageFish*>(this));
}

// 0x005D28D0 slot 0x04 | virtual slot, introduced by escape::BsEscapeStageFishEvent
void escape::BsEscapeStageFishEvent::vf_0x04()
{
    oml::framework::Process::operator delete(DestroyBsEscapeStageFish(reinterpret_cast<BsEscapeStageFish*>(this)));
}

// 0x0052A438 slot 0x08 | libgarden
void escape::BsEscapeStageFishEvent::CanInitialize() const
{
}

// 0x00521610 slot 0x10 | libgarden
void escape::BsEscapeStageFishEvent::HandleInitializationResult(oml::framework::Result)
{
}

// 0x0052A44C slot 0x14 | libgarden
void escape::BsEscapeStageFishEvent::CanFinalize() const
{
}

// 0x00521618 slot 0x1C | libgarden
void escape::BsEscapeStageFishEvent::HandleFinalizationResult(oml::framework::Result)
{
}

// 0x0052A3A0 slot 0x20 | libgarden
void escape::BsEscapeStageFishEvent::CanCalc() const
{
}

// (slot 0x24: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeStageFishEvent::vf_0x24()
{
}

// 0x00521714 slot 0x28 | libgarden
void escape::BsEscapeStageFishEvent::HandleCalcResult(oml::framework::Result)
{
}

// 0x0052A424 slot 0x2C | libgarden
void escape::BsEscapeStageFishEvent::CanDraw() const
{
}

// (slot 0x30: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeStageFishEvent::vf_0x30()
{
}

// 0x005220E8 slot 0x34 | libgarden
void escape::BsEscapeStageFishEvent::ProcessDrawResult(oml::framework::Result)
{
}

// 0x00521710 slot 0x38 | libgarden
void escape::BsEscapeStageFishEvent::OnNotify()
{
}

// (slot 0x40: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeStageFishEvent::vf_0x40()
{
}

// (slot 0x44: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeStageFishEvent::vf_0x44()
{
}

// (slot 0x48: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeStageFishEvent::vf_0x48()
{
}

// (slot 0x4C: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeStageFishEvent::vf_0x4C()
{
}

// (slot 0x50: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeStageFishEvent::vf_0x50()
{
}

// (slot 0x54: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeStageFishEvent::vf_0x54()
{
}

// (slot 0x58: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeStageFishEvent::vf_0x58()
{
}

// (slot 0x5C: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeStageFishEvent::vf_0x5C()
{
}

// 0x004E12E4 slot 0x60 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
void escape::BsEscapeStageFishEvent::vf_0x60()
{
}

// 0x004E1334 slot 0x64 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
void escape::BsEscapeStageFishEvent::vf_0x64()
{
}

// 0x004E1310 slot 0x68 | virtual slot, introduced by escape::BsEscapeStageFishEvent
const nn::math::VEC3& escape::BsEscapeStageFishEvent::vf_0x68()
{
    return VEC3_ZERO;
}

// 0x004E1320 slot 0x6C | virtual slot, introduced by escape::BsEscapeStageFishEvent
const nn::math::VEC3& escape::BsEscapeStageFishEvent::vf_0x6C()
{
    return VEC3_ZERO;
}

// 0x004E132C slot 0x70 | virtual slot, introduced by escape::BsEscapeStageFishEvent
s32 escape::BsEscapeStageFishEvent::vf_0x70()
{
    return 0;
}

// 0x004E12EC slot 0x74 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
void escape::BsEscapeStageFishEvent::vf_0x74()
{
}

// 0x004E12BC slot 0x78 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
void escape::BsEscapeStageFishEvent::vf_0x78()
{
}

// (slot 0x7C: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeStageFishEvent::vf_0x7C()
{
}

// (slot 0x80: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeStageFishEvent::vf_0x80()
{
}

// (slot 0x84: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeStageFishEvent::vf_0x84()
{
}

// 0x004E131C slot 0x88 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
void escape::BsEscapeStageFishEvent::vf_0x88()
{
}

} // namespace escape
