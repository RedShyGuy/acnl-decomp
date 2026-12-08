#pragma once

#include "decomp.h"
#include "nn/math/math_Vector2.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBase.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

namespace nw {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw

// The hand of the lower screen that points at the buttons while the menus are used with the cursor keys
// (Layout/Cursor/crsl_hand.arc). Class name after the RTTI, Disable after libgarden, the rest is ours.
// RTTI 12BsHandCursor @ 0x008CB52C
// vtable 0x008EE0A4 (vptr 0x008EE0AC), offset_to_top 0, 16 entries
// vtable 0x008EE0EC (vptr 0x008EE0F4), offset_to_top -20, 3 entries
class BsHandCursor : public ::Base, public ::state::Mode<BsHandCursor>
{
public:
    // (inline in the factory 0x007ED4B8, which clears the object before)
    BsHandCursor() {}
    virtual ~BsHandCursor(); // 0x001FACA0 slot 0x00
    // 0x001FAC3C slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x001FA5D8 slot 0x0C
    oml::framework::Result Finalize() override; // 0x001FAC1C slot 0x18
    oml::framework::Result Calc() override; // 0x001FA9D8 slot 0x24
    oml::framework::Result Draw() override; // 0x001FA5AC slot 0x30

    void Disable(); // 0x001FA910 | libgarden [tier A]
    // shows the cursor for the cursor keys / circle pad (nothing while it is locked)
    void Enable(); // 0x001FA84C
    // the hand pressed or not (only while it points or holds; false: not possible)
    bool SetPressed(bool pressed); // 0x001F9E40
    // moves the cursor pane (and animates its layout)
    void SetPosition(const nn::math::VEC2* pos); // 0x001F9F70
    void SetPosition(const nn::math::VEC3* pos); // 0x001F9FA0
    // the hand grips something / lets it go (isDisable: the cursor is disabled after it)
    void Grip(); // 0x001F9FC4
    void Release(bool isDisable); // 0x001FA0C4
    // the hand points or is not shown (no grip, release or click runs)
    bool IsIdle(); // 0x001FA040
    // moves the cursor by the circle pad (m_HandMode 1)
    void MoveByStick(); // 0x001F9D4C

    // the states (the names in the comments are the debug names of the binary)
    void State_Wait();      // 0x001F9F68 待機 (wait: not shown or pressed)
    void Enter_Wait();      // 0x001F9F6C
    void State_Select();    // 0x001FA308 選択 (select: the hand points)
    void Enter_Select();    // 0x001FA324
    void State_Grip();      // 0x001FA148 掴む (grip)
    void Enter_Grip();      // 0x001FA1C4
    void State_GripWait();  // 0x001FA534 掴んだまま (holding)
    void Enter_GripWait();  // 0x001FA554
    void State_Release();   // 0x001FA35C 手放 (let go)
    void Enter_Release();   // 0x001FA4B4
    void State_Click();     // 0x001FA218 クリック (click)
    void Enter_Click();     // 0x001FA2A4

    // (inline) all animations that are bound are unbound
    void UnbindAll();
    // (inline) the hand open: the last frame of m_ReleaseAnim
    void ShowOpenHand();
    // (inline) the cursor is hidden and waits
    void Hide();

    typedef ::state::Mode<BsHandCursor>::Info StateInfo;
    static const StateInfo s_StateInfos[6];

    Layout m_Layout;                          // 0x038
    ssys::ma::lyt::ArcResAccReader m_Reader;  // 0x184
    ssys::ma::lyt::Animation m_PointAnim;     // 0x3CC
    ssys::ma::lyt::Animation m_GripAnim;      // 0x3F4
    ssys::ma::lyt::Animation m_GripWaitAnim;  // 0x41C
    ssys::ma::lyt::Animation m_ReleaseAnim;   // 0x444
    ssys::ma::lyt::Animation m_ClickAnim;     // 0x46C
    ssys::ma::lyt::Animation m_KeepAnim;      // 0x494 the hand pressed
    nw::lyt::Pane* m_pPane;                   // 0x4BC N_all
    nn::math::VEC2 m_Position;                // 0x4C0
    nn::math::VEC2 m_Move;                    // 0x4C8 the circle pad
    bool m_IsMovable;                         // 0x4D0 the circle pad moves the cursor
    bool m_IsEnabled;                         // 0x4D1
    u8 m_HandMode;                            // 0x4D2 BsMenuMgr::m_HandMode (copied by BsMenuMgr::Calc)
    bool m_IsDisableAfterRelease;             // 0x4D3 (Release)
    bool m_IsClickable;                       // 0x4D4 the A button clicks
    bool m_IsPressed;                         // 0x4D5 the A button is held (m_IsPressable)
    bool m_IsPressable;                       // 0x4D6 the hand stays pressed while the A button is held, else it clicks
    bool m_IsLocked;                          // 0x4D7 Enable does nothing
};
ASSERT_OFFSET(BsHandCursor, m_Reader, 0x184);
ASSERT_OFFSET(BsHandCursor, m_Position, 0x4C0);
ASSERT_SIZE(BsHandCursor, 0x4D8);
