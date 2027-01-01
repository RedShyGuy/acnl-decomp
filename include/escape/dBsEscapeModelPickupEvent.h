#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"
#include "oml/framework/dProcess.h"

namespace esc {
class BsEscModelBase;
class EscModel;
} // namespace esc

namespace escape {
// (a view of the esc::EscModel that the pickup model events hold at 0x48/0x4C, whose header of ModuleMiniGame0 has no
// layout yet; vf_0x74 asks its slot 0x10 to update when it has a node and vf_0x78 sets its position)
class BsEscapeModelPickupModelView
{
public:
    virtual void vf_0x00(); // slot 0x00
    virtual void vf_0x04(); // slot 0x04
    virtual void vf_0x08(); // slot 0x08
    virtual void vf_0x0C(); // slot 0x0C
    virtual void vf_0x10(); // slot 0x10

    // (inline) the position and the flag that marks the model changed (true)
    bool SetPosition(const nn::math::VEC3& position)
    {
        bool ret = true;
        m_Position.x = position.x;
        m_Position.y = position.y;
        m_Position.z = position.z;
        m_Unknown108 = ret;
        return ret;
    }

    /* 0x04 */ u8 m_Unknown04[8];
    /* 0x0C */ nn::math::VEC3 m_Position;
    /* 0x18 */ u8 m_Unknown18[0xF0];
    /* 0x108 */ u8 m_Unknown108;
    /* 0x109 */ u8 m_Unknown109[7];
    /* 0x110 */ void* m_pNode;
};
ASSERT_OFFSET(BsEscapeModelPickupModelView, m_Position, 0xC);
ASSERT_OFFSET(BsEscapeModelPickupModelView, m_Unknown108, 0x108);
ASSERT_OFFSET(BsEscapeModelPickupModelView, m_pNode, 0x110);

// RTTI N6escape24BsEscapeModelPickupEventE @ 0x008D368C
// vtable 0x009093DC (vptr 0x009093E4), offset_to_top 0, 35 entries
class BsEscapeModelPickupEvent
{
public:
    BsEscapeModelPickupEvent(); // (inline in its factory Process::Create<escape::BsEscapeModelPickupEvent> 0x007F46B8; the class is not written yet)
    virtual void vf_0x00(); // 0x005D2908 slot 0x00 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
    virtual void vf_0x04(); // 0x005D28E4 slot 0x04 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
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
    virtual void vf_0x5C(); // 0x004E12E8 slot 0x5C | virtual slot, introduced by escape::BsEscapeModelPickupEvent
    virtual void vf_0x60(); // 0x004E12E4 slot 0x60 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
    virtual void vf_0x64(); // 0x004E1334 slot 0x64 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
    virtual void vf_0x68(); // 0x007B2C88 slot 0x68 | virtual slot, introduced by AcStrcCampingCar
    virtual void vf_0x6C(); // 0x007B2C88 slot 0x6C | virtual slot, introduced by AcStrcCampingCar
    virtual void vf_0x70(); // 0x007B2C88 slot 0x70 | virtual slot, introduced by AcStrcCampingCar
    virtual void vf_0x74(); // 0x004E12EC slot 0x74 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
    virtual bool vf_0x78(const nn::math::VEC3& position); // 0x004E12BC slot 0x78 | virtual slot, introduced by escape::BsEscapeModelPickupEvent
    virtual void vf_0x7C(); // 0x007B2C88 slot 0x7C | virtual slot, introduced by AcStrcCampingCar
    virtual void vf_0x80(); // 0x007B2C88 slot 0x80 | virtual slot, introduced by AcStrcCampingCar
    virtual void vf_0x84(); // 0x007B2C88 slot 0x84 | virtual slot, introduced by AcStrcCampingCar
    virtual void vf_0x88(); // 0x004E131C slot 0x88 | virtual slot, introduced by escape::BsEscapeModelPickupEvent

    // (the base escape::BsEscapeModelPickup of ModuleMiniGame0 has its esc::EscModel member at 0x60)
    /* 0x04 */ u8 m_Unknown04[0x44];
    /* 0x48 */ BsEscapeModelPickupModelView* m_pModel;
    /* 0x4C */ BsEscapeModelPickupModelView* m_pTransform;
};
ASSERT_OFFSET(BsEscapeModelPickupEvent, m_pModel, 0x48);
ASSERT_OFFSET(BsEscapeModelPickupEvent, m_pTransform, 0x4C);
} // namespace escape

namespace esc {
// (the destructors of the esc::EscModel member at 0x60 and of the esc::BsEscModelBase base: they are in
// ModuleMiniGame0, code.bin calls them through the import table)
esc::EscModel* DestroyEscModel(esc::EscModel* model); // ModuleMiniGame0.cro +0x070ED8 (import thunk 0x00150270)
esc::BsEscModelBase* DestroyBsEscModelBase(esc::BsEscModelBase* self); // ModuleMiniGame0.cro +0x070460 (import thunk 0x00150278)
} // namespace esc
