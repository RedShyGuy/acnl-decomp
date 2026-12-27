#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

namespace escape {
// The base of the events of Desert Island Escape (class name after the RTTI; the members are not known yet, they
// are named after their offset). The constructor is in code.bin (the factories of the events call it), the other
// functions are in ModuleMiniGame0.
// vtable +0xDFB14 in ModuleMiniGame0.cro, offset_to_top 0, 39 entries
class BsEscapeEventBase : public ::UtlBase<Base>
{
public:
    // (name is ours) a part of the event at 0x28 with its own constructor
    struct Unknown28 {
        Unknown28()
            : unk0(0), unk1(0), unk2(0), unk3(0), unk4(0), unk8(0.0f), unkC(0.0f), unk10(0.0f), unk14(0.0f), unk18(0),
              unk1C(0.0f), unk20(0), unk24(0), unk28(0), unk2C(0), unk30(0.0f), unk34(0), unk38(0), unk3C(0), unk3D(0),
              unk3E(0), unk3F(0), unk40(0), unk41(0), unk42(0), unk43(0), unk44(-1)
        {
        }

        /* 0x00 */ u8 unk0;
        /* 0x01 */ u8 unk1;
        /* 0x02 */ u8 unk2;
        /* 0x03 */ u8 unk3;
        /* 0x04 */ u8 unk4;
        /* 0x08 */ f32 unk8;
        /* 0x0C */ f32 unkC;
        /* 0x10 */ f32 unk10;
        /* 0x14 */ f32 unk14;
        /* 0x18 */ u32 unk18;
        /* 0x1C */ f32 unk1C;
        /* 0x20 */ u8 unk20;
        /* 0x24 */ u32 unk24;
        /* 0x28 */ u32 unk28;
        /* 0x2C */ u32 unk2C;
        /* 0x30 */ f32 unk30;
        /* 0x34 */ u32 unk34;
        /* 0x38 */ u32 unk38;
        /* 0x3C */ u8 unk3C;
        /* 0x3D */ u8 unk3D;
        /* 0x3E */ u8 unk3E;
        /* 0x3F */ u8 unk3F;
        /* 0x40 */ u8 unk40;
        /* 0x41 */ u8 unk41;
        /* 0x42 */ u8 unk42;
        /* 0x43 */ u8 unk43;
        /* 0x44 */ s32 unk44;
    };

    // (name is ours) a part of the event at 0x90 with its own constructor
    struct Unknown90 {
        Unknown90() : unk0(0), unk4(0), unk8(0.0f), unkC(0), unk10(0), unk11(0xFF), unk14(0) {}

        /* 0x00 */ u8 unk0;
        /* 0x04 */ u32 unk4;
        /* 0x08 */ f32 unk8;
        /* 0x0C */ u32 unkC;
        /* 0x10 */ u8 unk10;
        /* 0x11 */ u8 unk11;
        /* 0x14 */ u32 unk14;
    };

    BsEscapeEventBase(); // 0x005D27D8 (name after the RTTI)
    virtual ~BsEscapeEventBase(); // ModuleMiniGame0.cro +0x0431CC slot 0x00
    virtual oml::framework::Result Calc(); // ModuleMiniGame0.cro +0x04319C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleMiniGame0.cro +0x043064 slot 0x30
    virtual bool StartInitialize(); // ModuleMiniGame0.cro +0x03FA8C slot 0x40
    virtual oml::framework::Result UpdateInitialize(); // ModuleMiniGame0.cro +0x03FA84 slot 0x44
    virtual bool EndInitialize(); // ModuleMiniGame0.cro +0x03FA4C slot 0x48
    virtual bool StartFinalize(); // ModuleMiniGame0.cro +0x03FAA8 slot 0x4C
    virtual oml::framework::Result UpdateFinalize(); // ModuleMiniGame0.cro +0x03FAA0 slot 0x50
    virtual bool EndFinalize(); // ModuleMiniGame0.cro +0x03FA94 slot 0x54

    /* 0x14 */ u32 m_Unknown14;
    /* 0x18 */ u32 m_Unknown18;
    /* 0x1C */ BsEscapeEventBase* m_pUnknown1C; // the event itself
    /* 0x20 */ u32 m_Unknown20;
    /* 0x24 */ u32 m_Unknown24; // (not set by the constructor)
    /* 0x28 */ Unknown28 m_Unknown28;
    /* 0x70 */ u8 m_Unknown70;
    /* 0x71 */ u8 m_Unknown71;
    /* 0x72 */ u8 m_Unknown72;
    /* 0x73 */ u8 m_Unknown73;
    /* 0x74 */ u8 m_Unknown74;
    /* 0x78 */ u32 m_Unknown78;
    /* 0x7C */ u32 m_Unknown7C;
    /* 0x80 */ u32 m_Unknown80;
    /* 0x84 */ u32 m_Unknown84;
    /* 0x88 */ u32 m_Unknown88;
    /* 0x8C */ u8 m_Unknown8C;
    /* 0x90 */ Unknown90 m_Unknown90;
};
ASSERT_SIZE(BsEscapeEventBase, 0xA8);
} // namespace escape
