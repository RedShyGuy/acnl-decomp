#pragma once

#include "decomp.h"
#include "Other/dInOutWindow.h"

// An explanation window: an InOutWindow with the 3D effect and the fade animations "<layout>_fade_in" / "_fade_out" of
// the group G_fade_00. Class name from the RTTI, all other names are ours.
// RTTI 13ExplainWindow @ 0x008CB9FC
// vtable 0x008EF290 (vptr 0x008EF298), offset_to_top 0, 13 entries
class ExplainWindow : public ::InOutWindow
{
public:
    // the animations of StartAnimation (InOutWindow::AnimKind and the fades)
    enum
    {
        ANIM_FADE_IN = 2,
        ANIM_FADE_OUT = 3,
    };

    ExplainWindow(); // 0x0022CD84 (name after the RTTI)
    // 0x0022CDEC (deleting dtor)
    ~ExplainWindow() override; // 0x0022CE38 slot 0x00
    // the parallax of the layout (a nop entry that falls into ssys::ma::lyt::Layout::UpdateParallax)
    void Update() override; // 0x00569170 slot 0x10
    // the layout on layer 129 with the 3D effect, and the fade animations
    void Setup(const InitArg& arg) override; // 0x0022CBE8 slot 0x28

    // the in, out or a fade animation starts (name is ours)
    void StartAnimation(s32 kind); // 0x0022CCDC

    ssys::ma::lyt::Animation m_FadeInAnim;      // 0x1B0
    ssys::ma::lyt::Animation m_FadeOutAnim;     // 0x1D8
    nw::lyt::Group* m_pFadeGroup;               // 0x200 G_fade_00
};
ASSERT_OFFSET(ExplainWindow, m_FadeInAnim, 0x1B0);
ASSERT_OFFSET(ExplainWindow, m_pFadeGroup, 0x200);
ASSERT_SIZE(ExplainWindow, 0x204);
