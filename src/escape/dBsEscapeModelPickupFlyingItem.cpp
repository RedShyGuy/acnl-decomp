#include "escape/dBsEscapeModelPickupFlyingItem.h"

extern char s_BsEscapeModelPickupVtable[] asm("_ZTVN6escape19BsEscapeModelPickupE");

namespace escape {
// (inline in its factory Process::Create<escape::BsEscapeModelPickupFlyingItem> 0x007F48A4; the class is not written yet)
escape::BsEscapeModelPickupFlyingItem::BsEscapeModelPickupFlyingItem()
{
}

// 0x005D2990 slot 0x00 | virtual slot, introduced by escape::BsEscapeModelPickupFlyingItem
void escape::BsEscapeModelPickupFlyingItem::vf_0x00()
{
    char* self = (char*)this;
    *(void**)self = s_BsEscapeModelPickupVtable + 8;
    self += 0x60;
    esc::DestroyBsEscModelBase((esc::BsEscModelBase*)((char*)esc::DestroyEscModel((esc::EscModel*)self) - 0x60));
}

// 0x005D296C slot 0x04 | virtual slot, introduced by escape::BsEscapeModelPickupFlyingItem
void escape::BsEscapeModelPickupFlyingItem::vf_0x04()
{
    char* self = (char*)this;
    *(void**)self = s_BsEscapeModelPickupVtable + 8;
    self += 0x60;
    oml::framework::Process::operator delete(
        esc::DestroyBsEscModelBase((esc::BsEscModelBase*)((char*)esc::DestroyEscModel((esc::EscModel*)self) - 0x60)));
}

// 0x0052A438 slot 0x08 | libgarden
void escape::BsEscapeModelPickupFlyingItem::CanInitialize() const
{
}

// 0x00521610 slot 0x10 | libgarden
void escape::BsEscapeModelPickupFlyingItem::HandleInitializationResult(oml::framework::Result)
{
}

// 0x0052A44C slot 0x14 | libgarden
void escape::BsEscapeModelPickupFlyingItem::CanFinalize() const
{
}

// 0x00521618 slot 0x1C | libgarden
void escape::BsEscapeModelPickupFlyingItem::HandleFinalizationResult(oml::framework::Result)
{
}

// 0x0052A3A0 slot 0x20 | libgarden
void escape::BsEscapeModelPickupFlyingItem::CanCalc() const
{
}

// (slot 0x24: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupFlyingItem::vf_0x24()
{
}

// 0x00521714 slot 0x28 | libgarden
void escape::BsEscapeModelPickupFlyingItem::HandleCalcResult(oml::framework::Result)
{
}

// 0x0052A424 slot 0x2C | libgarden
void escape::BsEscapeModelPickupFlyingItem::CanDraw() const
{
}

// (slot 0x30: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupFlyingItem::vf_0x30()
{
}

// 0x005220E8 slot 0x34 | libgarden
void escape::BsEscapeModelPickupFlyingItem::ProcessDrawResult(oml::framework::Result)
{
}

// 0x00521710 slot 0x38 | libgarden
void escape::BsEscapeModelPickupFlyingItem::OnNotify()
{
}

// (slot 0x40: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupFlyingItem::vf_0x40()
{
}

// (slot 0x44: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupFlyingItem::vf_0x44()
{
}

// (slot 0x48: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupFlyingItem::vf_0x48()
{
}

// (slot 0x4C: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupFlyingItem::vf_0x4C()
{
}

// (slot 0x50: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupFlyingItem::vf_0x50()
{
}

// (slot 0x54: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupFlyingItem::vf_0x54()
{
}

// (slot 0x58: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupFlyingItem::vf_0x58()
{
}

// 0x004E12E8 slot 0x5C | virtual slot, introduced by escape::BsEscapeModelPickupEvent
void escape::BsEscapeModelPickupFlyingItem::vf_0x5C()
{
}

// 0x004E12E4 slot 0x60 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
void escape::BsEscapeModelPickupFlyingItem::vf_0x60()
{
}

// 0x004E1334 slot 0x64 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
void escape::BsEscapeModelPickupFlyingItem::vf_0x64()
{
}

// (slot 0x68: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupFlyingItem::vf_0x68()
{
}

// (slot 0x6C: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupFlyingItem::vf_0x6C()
{
}

// (slot 0x70: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupFlyingItem::vf_0x70()
{
}

// 0x004E12EC slot 0x74 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
void escape::BsEscapeModelPickupFlyingItem::vf_0x74()
{
}

// 0x004E12BC slot 0x78 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
void escape::BsEscapeModelPickupFlyingItem::vf_0x78()
{
}

// (slot 0x7C: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupFlyingItem::vf_0x7C()
{
}

// (slot 0x80: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupFlyingItem::vf_0x80()
{
}

// (slot 0x84: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupFlyingItem::vf_0x84()
{
}

// 0x004E131C slot 0x88 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
void escape::BsEscapeModelPickupFlyingItem::vf_0x88()
{
}

} // namespace escape
