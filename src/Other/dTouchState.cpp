#include "Other/dTouchState.h"
#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuMgr.h"
#include "Other/dController.h"

namespace {
// the hold frames of a tap at most
const u8 TAP_FRAMES_MAX = 15;
// the hold frames of a held touch at least
const u8 HELD_FRAMES_MIN = 3;
// the middle of the lower screen (320 x 240)
const f32 SCREEN_CENTER_X = 160.0f;
const f32 SCREEN_CENTER_Y = 120.0f;
} // namespace

// 0x00AD66E0
TouchState g_TouchState;

// 0x001B78E8 (name is ours)
void TouchState::Reset()
{
    isTouch = false;
    isChanged = false;
    x = -1;
    y = -1;
    holdFrames = 0;
    releaseFrames = FRAMES_MAX;
    prevHoldFrames = 0;
    prevReleaseFrames = FRAMES_MAX;
}

// 0x001B7918 (name is ours)
void TouchState::Update()
{
    prevStartX = startX;
    prevStartY = startY;
    prevLastX = lastX;
    prevLastY = lastY;
    prevHoldFrames = holdFrames;
    prevReleaseFrames = releaseFrames;
    prevIsTouch = isTouch;
    prevIsChanged = isChanged;
    prevY = y;

    const bool touch = Controller::IsHold(Controller::TOUCH);
    isChanged = isTouch ^ touch;
    isTouch = touch;
    const sead::Vector2<s32>& pointer = Controller::GetPointerS32();
    x = pointer.x;
    y = pointer.y;

    if (Controller::IsHold(Controller::TOUCH)) {
        if (Controller::IsTrig(Controller::TOUCH)) {
            startX = x;
            holdFrames = 0;
            startY = y;
        }
        if (holdFrames < FRAMES_MAX) {
            holdFrames++;
        }
        lastX = x;
        lastY = y;
    } else {
        if (Controller::IsRelease(Controller::TOUCH)) {
            releaseFrames = 0;
        }
        if (releaseFrames < FRAMES_MAX) {
            releaseFrames++;
        }
    }

    position.x = lastX - SCREEN_CENTER_X;
    position.y = SCREEN_CENTER_Y - lastY;

    if (Controller::IsRelease(Controller::TOUCH) && BsMenuMgr::Get() != NULL) {
        BsHandCursor* cursor = BsMenuMgr::Get()->m_pBsHandCursor;
        if (cursor != NULL) {
            cursor->SetPosition(&position);
            cursor->m_Position = position;
        }
    }
}

// 0x001B7ABC (name is ours)
bool TouchState::IsHeld() const
{
    return Controller::IsHold(Controller::TOUCH) && holdFrames >= HELD_FRAMES_MIN;
}

// 0x001B7AEC (name is ours)
bool TouchState::WasTapped() const
{
    return !g_TouchState.prevIsTouch && g_TouchState.prevIsChanged && prevHoldFrames <= TAP_FRAMES_MAX;
}
