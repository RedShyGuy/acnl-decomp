#include "Other/dIconBase.h"

#include <math.h>

#include "nw/lyt/lyt_Api.h"
#include "nw/lyt/lyt_Pane.h"
#include "Other/dTouchState.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dLayoutMgr.h"

namespace {
// the touch moves away from the icon after this distance (in the layout)
const f32 MOVE_LIMIT = 15.0f;
// the frames a touch may be held on the icon
const s32 HOLD_LIMIT = 30;
// the sound pan: the middle of the lower screen and its half width
const f32 SCREEN_HALF_WIDTH = 160.0f;
} // namespace

// 0x006A96F4 (name is ours)
void IconBase::SetVisible(bool isVisible)
{
    if (m_pAllPane != NULL) {
        m_pAllPane->m_Flag = (m_pAllPane->m_Flag & ~nw::lyt::Pane::FLAG_VISIBLE) | isVisible;
    }
}

// 0x006A9714 (name is ours)
void IconBase::ResetAnims()
{
    m_IsDecided = 0;
    if (m_IsOkAnimPlaying == 1) {
        m_Layout.UnbindAnimation(&m_SelectOkAnim, m_pGroup, false);
        m_Layout.Animate();
        m_Layout.UnbindAnimation(&m_TouchOkAnim, m_pGroup, false);
        m_Layout.Animate();
        m_IsOkAnimPlaying = 0;
    }
    m_Layout.BindAnimation(&m_SelectAnim, m_pGroup, false);
    m_SelectAnim.SetFrame(0.0f);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_SelectAnim, m_pGroup, false);
    m_Layout.BindAnimation(&m_TouchAnim, m_pGroup, false);
    m_TouchAnim.SetFrame(0.0f);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_TouchAnim, m_pGroup, false);
}

// 0x006A9800 (name is ours)
bool IconBase::IsContain(const nn::math::VEC2& pos)
{
    if (m_pAllPane == NULL || m_pBoundingPane == NULL || !m_pAllPane->IsVisible() || !m_pBoundingPane->IsVisible()) {
        return false;
    }
    return nw::lyt::IsContain(m_pBoundingPane, pos);
}

// 0x006A9838 slot 0x0C
void IconBase::Animate()
{
    m_Layout.Animate();
}

// 0x006A9840 slot 0x08
void IconBase::SetArcReader(ssys::ma::lyt::ArcResAccReader* reader)
{
    m_Layout.m_pArcReader = reader;
    m_IsTouched = 0;
    m_IsOkAnimPlaying = 0;
}

// 0x006A9854 slot 0x10
void IconBase::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
}

// 0x006A9870 slot 0x14
void IconBase::Update()
{
    TouchState* touch = &g_TouchState;
    nn::math::VEC2 pos;
    if (touch->isTouch) {
        nn::math::VEC2 screen(static_cast<f32>(touch->lastX), static_cast<f32>(touch->lastY));
        m_Layout.ScreenToLayout(screen, &pos);
        if (touch->prevIsTouch) {
            if (m_IsTouched != 1) {
                goto end;
            }
            // held
            const bool isContained = IsContain(pos);
            m_Layout.BindAnimation(&m_SelectAnim, m_pGroup, false);
            m_SelectAnim.SetFrame(isContained ? 1.0f : 0.0f);
            m_Layout.Animate();
            m_Layout.UnbindAnimation(&m_SelectAnim, m_pGroup, false);
            const f32 dx = m_TouchPosition.x - pos.x;
            const f32 dy = m_TouchPosition.y - pos.y;
            if (std::sqrt(dx * dx + dy * dy) > MOVE_LIMIT) {
                m_State = STATE_MOVED_AWAY;
                return;
            }
            if (!isContained) {
                goto end;
            }
            if (m_HoldFrames > HOLD_LIMIT) {
                m_State = STATE_MOVED_AWAY;
                return;
            }
            m_State = STATE_HELD;
            m_HoldFrames++;
            return;
        }
        // the touch began
        if (IsContain(pos)) {
            m_State = STATE_TOUCHED;
            m_IsTouched = 1;
            m_HoldFrames = 0;
            m_Layout.BindAnimation(&m_TouchAnim, m_pGroup, false);
            m_TouchAnim.SetFrame(1.0f);
            m_Layout.Animate();
            m_Layout.UnbindAnimation(&m_TouchAnim, m_pGroup, false);
            m_TouchPosition = pos;
            if (m_IsSoundEnabled == 1) {
                SoundMgr::PlaySound(m_TouchSe, (screen.x - SCREEN_HALF_WIDTH) / SCREEN_HALF_WIDTH);
            }
            return;
        }
        m_Layout.BindAnimation(&m_SelectAnim, m_pGroup, false);
        m_SelectAnim.SetFrame(0.0f);
        m_Layout.Animate();
        m_Layout.UnbindAnimation(&m_SelectAnim, m_pGroup, false);
        m_Layout.BindAnimation(&m_TouchAnim, m_pGroup, false);
        m_TouchAnim.SetFrame(0.0f);
        m_Layout.Animate();
        m_Layout.UnbindAnimation(&m_TouchAnim, m_pGroup, false);
        m_IsDecided = 0;
        return;
    }
    if (touch->prevIsTouch && m_IsTouched == 1) {
        // released
        nn::math::VEC2 screen(static_cast<f32>(touch->prevLastX), static_cast<f32>(touch->prevLastY));
        m_Layout.ScreenToLayout(screen, &pos);
        if (IsContain(pos)) {
            m_State = STATE_DECIDED;
            m_IsTouched = 0;
            m_Layout.BindAnimation(&m_SelectOkAnim, m_pGroup, false);
            m_SelectOkAnim.SetFrame(0.0f);
            m_Layout.BindAnimation(&m_TouchOkAnim, m_pGroup, false);
            m_TouchOkAnim.SetFrame(0.0f);
            m_Layout.Animate();
            m_IsOkAnimPlaying = 1;
            m_IsDecided = 1;
            if (m_IsSoundEnabled == 1) {
                SoundMgr::PlaySound(m_DecideSe, (screen.x - SCREEN_HALF_WIDTH) / SCREEN_HALF_WIDTH);
            }
        } else {
            m_State = STATE_RELEASED;
            m_Layout.BindAnimation(&m_SelectAnim, m_pGroup, false);
            m_SelectAnim.SetFrame(0.0f);
            m_Layout.Animate();
            m_Layout.UnbindAnimation(&m_SelectAnim, m_pGroup, false);
            m_Layout.BindAnimation(&m_TouchAnim, m_pGroup, false);
            m_TouchAnim.SetFrame(0.0f);
            m_Layout.Animate();
            m_Layout.UnbindAnimation(&m_TouchAnim, m_pGroup, false);
            m_IsDecided = 0;
            m_IsTouched = 0;
        }
    }
end:
    // (the state of the frame only lasts until here)
    m_State = STATE_NONE;
    if (m_IsOkAnimPlaying == 1) {
        if (m_SelectOkAnim.IsDone()) {
            m_Layout.Animate();
            m_Layout.UnbindAnimation(&m_SelectOkAnim, m_pGroup, false);
            m_Layout.UnbindAnimation(&m_TouchOkAnim, m_pGroup, false);
            m_IsOkAnimPlaying = 0;
            return;
        }
        m_SelectOkAnim.IncreaseFrame();
        m_TouchOkAnim.IncreaseFrame();
        m_Layout.Animate();
    }
}

// 0x006A9D14 (name is ours)
bool IconBase::IsVisible() const
{
    if (m_pAllPane == NULL) {
        return false;
    }
    return m_pAllPane->IsVisible();
}

// 0x006A9D80 slot 0x00
// 0x006A9D30 (deleting dtor)
IconBase::~IconBase()
{
    // (only the members are destroyed)
}
