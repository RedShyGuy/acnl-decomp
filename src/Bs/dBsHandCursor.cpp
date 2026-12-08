#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuMgr.h"
#include "nw/lyt/lyt_Pane.h"
#include "Other/dController.h"
#include "Other/dFormatBuffer.h"
#include "ssys/ma/lyt/dLayoutMgr.h"

// the states with their names (debug); the machine starts waiting
// 0x00847F30
const BsHandCursor::StateInfo BsHandCursor::s_StateInfos[6] = {
    {"待機", &BsHandCursor::Enter_Wait, &BsHandCursor::State_Wait},
    {"選択", &BsHandCursor::Enter_Select, &BsHandCursor::State_Select},
    {"掴む", &BsHandCursor::Enter_Grip, &BsHandCursor::State_Grip},
    {"掴んだまま", &BsHandCursor::Enter_GripWait, &BsHandCursor::State_GripWait},
    {"手放", &BsHandCursor::Enter_Release, &BsHandCursor::State_Release},
    {"クリック", &BsHandCursor::Enter_Click, &BsHandCursor::State_Click},
};

namespace {
const u32 CMD_CACHE_SIZE = 0xC00;
const u8 LAYER = 163;
// the group of the animations
const char* const GROUP_NAME = "A00_cursol";
// m_HandMode: the cursor follows the circle pad
const u8 HAND_MODE_STICK = 1;
// the movement of a frame and the limits of the position
const f32 STICK_SPEED = 9.5f;
const f32 MIN_X = -160.0f;
const f32 MAX_X = 148.0f;
const f32 MIN_Y = -108.0f;
const f32 MAX_Y = 120.0f;
} // namespace

inline void BsHandCursor::UnbindAll()
{
    ssys::ma::lyt::Animation* anims[] = {&m_PointAnim,   &m_GripAnim,  &m_GripWaitAnim,
                                         &m_ReleaseAnim, &m_ClickAnim, &m_KeepAnim};
    for (u32 i = 0; i < 6; i++) {
        if (anims[i]->m_IsBound) {
            m_Layout.UnbindAnimation(anims[i]);
        }
    }
}

inline void BsHandCursor::ShowOpenHand()
{
    m_Layout.BindAnimation(&m_ReleaseAnim);
    m_ReleaseAnim.SetLastFrame();
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_ReleaseAnim);
}

DECOMP_ALWAYS_INLINE void BsHandCursor::Hide()
{
    m_IsEnabled = false;
    m_IsMovable = false;
    UnbindAll();
    BsMenuMgr::Get()->m_HandMode = 0;
    ShowOpenHand();
    Change(&BsHandCursor::State_Wait);
}

// 0x001F9D4C (name is ours)
void BsHandCursor::MoveByStick()
{
    if ((m_Move.x == 0.0f && m_Move.y == 0.0f) || m_IsMovable != true || m_IsEnabled != true) {
        return;
    }
    m_Position.x += m_Move.x * STICK_SPEED;
    m_Position.y += m_Move.y * STICK_SPEED;
    if (m_Position.x <= MIN_X) {
        m_Position.x = MIN_X;
    }
    if (m_Position.x > MAX_X) {
        m_Position.x = MAX_X;
    }
    if (m_Position.y <= MIN_Y) {
        m_Position.y = MIN_Y;
    }
    if (m_Position.y > MAX_Y) {
        m_Position.y = MAX_Y;
    }
    m_pPane->SetTranslate(nn::math::VEC3(m_Position.x, m_Position.y, 0.0f));
    m_Layout.Animate();
}

// 0x001F9E40 (name is ours)
bool BsHandCursor::SetPressed(bool pressed)
{
    if (Mode::GetState() != &BsHandCursor::State_Select && Mode::GetState() != &BsHandCursor::State_Wait) {
        return false;
    }
    if (pressed) {
        m_Layout.BindAnimation(&m_KeepAnim);
        m_KeepAnim.SetLastFrame();
        m_Layout.Animate();
        m_Layout.UnbindAnimation(&m_KeepAnim);
        Change(&BsHandCursor::State_Wait);
    } else {
        m_Layout.BindAnimation(&m_KeepAnim);
        m_KeepAnim.SetFrame(0.0f);
        m_Layout.Animate();
        m_Layout.UnbindAnimation(&m_KeepAnim);
        Change(&BsHandCursor::State_Select);
    }
    return true;
}

// 0x001F9F68
void BsHandCursor::State_Wait()
{
    // empty (in the original too)
}

// 0x001F9F6C
void BsHandCursor::Enter_Wait()
{
    // empty (in the original too)
}

// 0x001F9F70 (name is ours)
void BsHandCursor::SetPosition(const nn::math::VEC2* pos)
{
    m_pPane->SetTranslate(nn::math::VEC3(pos->x, pos->y, 0.0f));
    m_Layout.Animate();
}

// 0x001F9FA0 (name is ours)
void BsHandCursor::SetPosition(const nn::math::VEC3* pos)
{
    m_pPane->SetTranslate(*pos);
    m_Layout.Animate();
}

// 0x001F9FC4 (name is ours)
void BsHandCursor::Grip()
{
    UnbindAll();
    Change(&BsHandCursor::State_Grip);
}

// 0x001FA040 (name is ours)
bool BsHandCursor::IsIdle()
{
    return Mode::GetState() == &BsHandCursor::State_Select || Mode::GetState() == &BsHandCursor::State_Wait;
}

// 0x001FA0C4 (name is ours)
void BsHandCursor::Release(bool isDisable)
{
    UnbindAll();
    m_IsDisableAfterRelease = isDisable;
    Change(&BsHandCursor::State_Release);
}

// 0x001FA148
void BsHandCursor::State_Grip()
{
    if (m_GripAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_GripAnim, m_Layout.FindGroup(GROUP_NAME), false);
        m_Layout.Animate();
        Change(&BsHandCursor::State_GripWait);
        return;
    }
    m_GripAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x001FA1C4
void BsHandCursor::Enter_Grip()
{
    m_IsMovable = false;
    m_Layout.BindAnimation(&m_GripAnim, m_Layout.FindGroup(GROUP_NAME), false);
    m_GripAnim.SetFrame(0.0f);
}

// 0x001FA218
void BsHandCursor::State_Click()
{
    if (m_ClickAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_ClickAnim, m_Layout.FindGroup(GROUP_NAME), false);
        m_Layout.Animate();
        m_IsMovable = true;
        Change(&BsHandCursor::State_Select);
        return;
    }
    m_ClickAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x001FA2A4
void BsHandCursor::Enter_Click()
{
    m_IsMovable = false;
    m_Layout.BindAnimation(&m_ClickAnim, m_Layout.FindGroup(GROUP_NAME), false);
    m_ClickAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x001FA308
void BsHandCursor::State_Select()
{
    m_PointAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x001FA324
void BsHandCursor::Enter_Select()
{
    if (!m_PointAnim.m_IsBound) {
        m_Layout.BindAnimation(&m_PointAnim);
        m_PointAnim.SetFrame(0.0f);
    }
}

// 0x001FA35C
void BsHandCursor::State_Release()
{
    if (m_ReleaseAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_ReleaseAnim, m_Layout.FindGroup(GROUP_NAME), false);
        m_Layout.Animate();
        if (m_IsDisableAfterRelease) {
            Hide();
        } else {
            m_IsMovable = true;
            Change(&BsHandCursor::State_Select);
        }
        return;
    }
    m_ReleaseAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x001FA4B4
void BsHandCursor::Enter_Release()
{
    if (m_GripWaitAnim.m_IsBound) {
        m_Layout.UnbindAnimation(&m_GripWaitAnim);
    }
    m_IsMovable = false;
    m_Layout.BindAnimation(&m_ReleaseAnim, m_Layout.FindGroup(GROUP_NAME), false);
    m_ReleaseAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x001FA534
void BsHandCursor::State_GripWait()
{
    m_GripWaitAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x001FA554
void BsHandCursor::Enter_GripWait()
{
    m_IsMovable = true;
    if (m_PointAnim.m_IsBound) {
        m_Layout.UnbindAnimation(&m_PointAnim);
    }
    m_Layout.BindAnimation(&m_GripWaitAnim);
    m_GripWaitAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x001FA5AC slot 0x30
oml::framework::Result BsHandCursor::Draw()
{
    if (m_IsEnabled == true) {
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x001FA5D8 slot 0x0C
oml::framework::Result BsHandCursor::Initialize()
{
    m_Reader.ReadArc("Layout/Cursor/crsl_hand.arc");
    m_Layout.SetArcResAccReader(&m_Reader);
    m_Layout.Build("crsl_hand.bclyt", NULL, CMD_CACHE_SIZE);
    m_Layout.SetLayer(LAYER);
    m_PointAnim.Initialize("crsl_hand_Wait_point.bclan", &m_Reader);
    m_GripAnim.Initialize("crsl_hand_Grip.bclan", &m_Reader);
    m_GripWaitAnim.Initialize("crsl_hand_Wait_grip.bclan", &m_Reader);
    m_ReleaseAnim.Initialize("crsl_hand_Releas.bclan", &m_Reader);
    m_ClickAnim.Initialize("crsl_hand_Click.bclan", &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "crsl_hand", "Keep");
    m_KeepAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    m_pPane = m_Layout.FindPane("N_all");
    m_IsEnabled = false;
    m_HandMode = 0;
    m_IsMovable = false;
    m_Layout.Animate();
    m_Layout.BindAnimation(&m_PointAnim);
    m_PointAnim.SetFrame(0.0f);
    Start("BsHandCursor", s_StateInfos, 6);
    return oml::framework::RESULT_SUCCESS;
}

// 0x001FA84C (name is ours)
void BsHandCursor::Enable()
{
    if (m_IsLocked == true || m_IsEnabled == true) {
        return;
    }
    m_IsEnabled = true;
    m_IsMovable = true;
    BsMenuMgr::Get()->m_HandMode = 1;
    UnbindAll();
    Change(&BsHandCursor::State_Select);
}

// 0x001FA910 | libgarden [tier A]
void BsHandCursor::Disable()
{
    Hide();
}

// 0x001FA9D8 slot 0x24
oml::framework::Result BsHandCursor::Calc()
{
    const sead::Vector2<f32>& stick = BsMenuMgr::s_pInstance->GetLeftStick();
    m_Move.x = stick.x;
    m_Move.y = stick.y;
    if (m_HandMode == HAND_MODE_STICK) {
        MoveByStick();
    }
    if (m_IsClickable && m_IsEnabled && BsMenuMgr::Get()->m_HandMode != 0) {
        if (m_IsPressable) {
            if (Controller::IsTrig(Controller::A) && !m_IsPressed) {
                SetPressed(true);
                m_IsPressed = true;
            } else if (Controller::IsRelease(Controller::A) && m_IsPressed) {
                SetPressed(false);
                m_IsPressed = false;
            }
        } else if (Controller::IsTrig(Controller::A)) {
            UnbindAll();
            Change(&BsHandCursor::State_Click);
        }
    }
    Call();
    return oml::framework::RESULT_SUCCESS;
}

// 0x001FAC1C slot 0x18
oml::framework::Result BsHandCursor::Finalize()
{
    m_Reader.Clear();
    m_Layout.UnbindAllAnimation();
    return oml::framework::RESULT_SUCCESS;
}

// 0x001FACA0 slot 0x00
// 0x001FAC3C (deleting dtor)
// 0x00775698 (thunk)
// 0x00775634 (deleting thunk)
BsHandCursor::~BsHandCursor()
{
    // (only the members are destroyed)
}
