#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "script/dRenderGarden.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "state/dMode.h"

namespace nw {
namespace lyt {
class TextBox;
} // namespace lyt
} // namespace nw
namespace script {
class IWord;
} // namespace script
namespace ssys {
namespace ma {
namespace lyt {
class ArcResAccReader;
} // namespace lyt
} // namespace ma
} // namespace ssys

// A line of the credits BsMenuWhatTreeIsThisTree: a layout with a text (two text boxes, see SetTextBoxes) that rolls
// up from the bottom (START_Y) by s_Speed per frame and fades out above s_FadeOutY; at END_Y it waits again (Idle).
// Class name from the RTTI, all other names are ours.
// RTTI 8RollText @ 0x008CD560
// vtable 0x008F9DA8 (vptr 0x008F9DB0), offset_to_top 0, 3 entries
class RollText : public ::state::Mode<RollText>
{
public:
    // the height of a new line and the height where it stops
    static const f32 START_Y = -125.0f;
    static const f32 END_Y = 125.0f;

    // (inline in the constructors of the derived classes) the length of the texts
    explicit RollText(u32 textLength) : m_Text0(textLength), m_Text1(textLength) {}
    // 0x006B2594 (deleting dtor)
    ~RollText() {} // 0x006B25CC

    // the states of the line (the machine starts idle)
    void StartStates(); // 0x006B2210
    // the text boxes of the first or the second text (index 0/1)
    void SetTextBoxes(s32 index, nw::lyt::TextBox* textBox, nw::lyt::TextBox* textBox2); // 0x006B229C
    void Draw(); // 0x006B2498
    void Calc(); // 0x006B24B4
    // both texts show the word
    void SetText(const script::IWord* word); // 0x006B253C
    void Finalize(); // 0x006B2570
    // the height of the layout
    void SetY(f32 y); // 0x006B2578

    bool IsIdle() const { return GetState() == &RollText::State_Idle; }

    // the states (names from the table)
    void State_Idle(); // 0x006B22D0
    void Trans_Idle(); // 0x006B2470
    void State_Move(); // 0x006B22D4
    void Trans_Move(); // 0x006B2474

    static const Info s_StateInfos[2]; // 0x0087AD14
    // the height per frame and the height from which the line fades out (set by BsMenuWhatTreeIsThisTree::Initialize)
    static f32 s_Speed;     // 0x00954358
    static f32 s_FadeOutY;  // 0x0095435C

    ::Layout m_Layout;                          // 0x024
    ssys::ma::lyt::Animation m_FadeOutAnim;     // 0x170
    script::RenderGarden m_Text0;               // 0x198
    script::RenderGarden m_Text1;               // 0x25C
};
ASSERT_OFFSET(RollText, m_Layout, 0x24);
ASSERT_OFFSET(RollText, m_FadeOutAnim, 0x170);
ASSERT_OFFSET(RollText, m_Text0, 0x198);
ASSERT_OFFSET(RollText, m_Text1, 0x25C);
ASSERT_SIZE(RollText, 0x320);
