#pragma once

#include "decomp.h"
#include "ssys/co/dFaderBase.h"

// RTTI 10FaderColor @ 0x008CB0DC
// vtable 0x008EC174 (vptr 0x008EC17C), offset_to_top 0, 8 entries
// a fade over the Fade layout of its screen (names are ours)
class FaderColor : public ::ssys::co::FaderBase
{
public:
    // color = {alpha, red, green, blue}; isLow plays the low animations of the Fade (only with white)
    FaderColor(u8 screen, const u8* color, u32 isLow, s32 status); // 0x001AA9F8
    virtual ~FaderColor(); // 0x00567008 slot 0x00
    void SetStatus(s32 status) override; // 0x001AA9C8 slot 0x08
    bool FadeIn() override; // 0x001AA840 slot 0x10
    bool FadeOut() override; // 0x001AA908 slot 0x14
    bool Calc() override; // 0x001AA734 slot 0x18
    void Draw() override; // 0x001AA83C slot 0x1C

    // [0] the alpha: 255 covered, 0 clear (set one frame after the Fade has ended)
    u8 m_Color[4]; // 0x10
    u8 m_IsLow;    // 0x14
};
ASSERT_OFFSET(FaderColor, m_Color, 0x10);
ASSERT_SIZE(FaderColor, 0x18);
