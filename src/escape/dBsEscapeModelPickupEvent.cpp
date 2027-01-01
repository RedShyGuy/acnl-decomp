#include "escape/dBsEscapeModelPickupEvent.h"

extern char s_BsEscapeModelPickupVtable[] asm("_ZTVN6escape19BsEscapeModelPickupE");

namespace escape {
// (inline in its factory Process::Create<escape::BsEscapeModelPickupEvent> 0x007F46B8; the class is not written yet)
escape::BsEscapeModelPickupEvent::BsEscapeModelPickupEvent()
{
}

// 0x005D2908 slot 0x00 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
void escape::BsEscapeModelPickupEvent::vf_0x00()
{
    char* self = (char*)this;
    *(void**)self = s_BsEscapeModelPickupVtable + 8;
    self += 0x60;
    esc::DestroyBsEscModelBase((esc::BsEscModelBase*)((char*)esc::DestroyEscModel((esc::EscModel*)self) - 0x60));
}

// 0x005D28E4 slot 0x04 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
void escape::BsEscapeModelPickupEvent::vf_0x04()
{
    char* self = (char*)this;
    *(void**)self = s_BsEscapeModelPickupVtable + 8;
    self += 0x60;
    oml::framework::Process::operator delete(
        esc::DestroyBsEscModelBase((esc::BsEscModelBase*)((char*)esc::DestroyEscModel((esc::EscModel*)self) - 0x60)));
}

// 0x0052A438 slot 0x08 | libgarden
void escape::BsEscapeModelPickupEvent::CanInitialize() const
{
}

// 0x00521610 slot 0x10 | libgarden
void escape::BsEscapeModelPickupEvent::HandleInitializationResult(oml::framework::Result)
{
}

// 0x0052A44C slot 0x14 | libgarden
void escape::BsEscapeModelPickupEvent::CanFinalize() const
{
}

// 0x00521618 slot 0x1C | libgarden
void escape::BsEscapeModelPickupEvent::HandleFinalizationResult(oml::framework::Result)
{
}

// 0x0052A3A0 slot 0x20 | libgarden
void escape::BsEscapeModelPickupEvent::CanCalc() const
{
}

// (slot 0x24: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupEvent::vf_0x24()
{
}

// 0x00521714 slot 0x28 | libgarden
void escape::BsEscapeModelPickupEvent::HandleCalcResult(oml::framework::Result)
{
}

// 0x0052A424 slot 0x2C | libgarden
void escape::BsEscapeModelPickupEvent::CanDraw() const
{
}

// (slot 0x30: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupEvent::vf_0x30()
{
}

// 0x005220E8 slot 0x34 | libgarden
void escape::BsEscapeModelPickupEvent::ProcessDrawResult(oml::framework::Result)
{
}

// 0x00521710 slot 0x38 | libgarden
void escape::BsEscapeModelPickupEvent::OnNotify()
{
}

// (slot 0x40: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupEvent::vf_0x40()
{
}

// (slot 0x44: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupEvent::vf_0x44()
{
}

// (slot 0x48: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupEvent::vf_0x48()
{
}

// (slot 0x4C: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupEvent::vf_0x4C()
{
}

// (slot 0x50: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupEvent::vf_0x50()
{
}

// (slot 0x54: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupEvent::vf_0x54()
{
}

// (slot 0x58: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupEvent::vf_0x58()
{
}

// 0x004E12E8 slot 0x5C | virtual slot, introduced by escape::BsEscapeModelPickupEvent
void escape::BsEscapeModelPickupEvent::vf_0x5C()
{
}

// 0x004E12E4 slot 0x60 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
void escape::BsEscapeModelPickupEvent::vf_0x60()
{
}

// 0x004E1334 slot 0x64 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
void escape::BsEscapeModelPickupEvent::vf_0x64()
{
}

// (slot 0x68: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupEvent::vf_0x68()
{
}

// (slot 0x6C: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupEvent::vf_0x6C()
{
}

// (slot 0x70: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupEvent::vf_0x70()
{
}

// 0x004E12EC slot 0x74 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
void escape::BsEscapeModelPickupEvent::vf_0x74()
{
    BsEscapeModelPickupModelView* model = m_pModel;
    if (model != NULL && model->m_pNode != NULL) {
        model->vf_0x10();
    }
}

// 0x004E12BC slot 0x78 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
bool escape::BsEscapeModelPickupEvent::vf_0x78(const nn::math::VEC3& position)
{
    return m_pTransform->SetPosition(position);
}

// (slot 0x7C: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupEvent::vf_0x7C()
{
}

// (slot 0x80: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupEvent::vf_0x80()
{
}

// (slot 0x84: a function of the module; code.bin has the unresolved-import stub 0x007B2C88 there until it is loaded)
void escape::BsEscapeModelPickupEvent::vf_0x84()
{
}

// 0x004E131C slot 0x88 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
void escape::BsEscapeModelPickupEvent::vf_0x88()
{
}

} // namespace escape
