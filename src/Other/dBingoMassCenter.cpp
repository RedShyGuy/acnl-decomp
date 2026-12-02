#include "Other/dBingoMassCenter.h"

#include "Sound/dSoundLabel.h"
#include "ssys/ma/lyt/dArcResAccReader.h"

namespace {
// the hand cursor points a bit below the field
const f32 CURSOR_OFFSET_Y = -60.0f;
// the cursor timer of the control
const s32 CONTROL_CURSOR_TIMER = 6;
} // namespace

// 0x0028375C (name is ours)
void BingoMassCenter::Punch()
{
    m_Layout.BindAnimation(&m_TouchOkAnim, m_Layout.FindGroup("G_flshC_00"), false);
    m_Layout.BindAnimation(&m_TouchOkAnim, m_Layout.FindGroup("G_flshCBS_00"), false);
    m_Layout.BindAnimation(&m_SelectOkAnim, m_Layout.FindGroup("G_flshC_00"), false);
    m_TouchOkAnim.SetLastFrame();
    m_SelectOkAnim.SetLastFrame();
    m_Layout.ssys::ma::lyt::Layout::Animate();
    m_Layout.UnbindAnimation(&m_TouchOkAnim, m_Layout.FindGroup("G_flshC_00"), false);
    m_Layout.UnbindAnimation(&m_TouchOkAnim, m_Layout.FindGroup("G_flshCBS_00"), false);
    m_Layout.UnbindAnimation(&m_SelectOkAnim, m_Layout.FindGroup("G_flshC_00"), false);
    m_Number = 0;
    m_Node.m_IsActive = false;
}

// 0x00283880 (name is ours)
void BingoMassCenter::SetupButton(ssys::ma::lyt::ArcResAccReader* reader)
{
    // the second ok animations are the normal ones: the center is always right
    const ButtonActionControlTouchOkAnmSwitch::Description desc = {reader,
                                                                   &m_Layout,
                                                                   NULL,
                                                                   "event_bng_flshC_touch.bclan",
                                                                   "event_bng_flshC_select.bclan",
                                                                   "event_bng_flshC_touch_ok.bclan",
                                                                   "event_bng_flshC_select_ok.bclan",
                                                                   "event_bng_flshC_touch_ok.bclan",
                                                                   "event_bng_flshC_select_ok.bclan",
                                                                   CONTROL_CURSOR_TIMER,
                                                                   NULL};
    m_Control.Initialize(desc);
    m_Control.m_Flags |= ButtonActionControl::ENABLE_BUTTON_SHORTCUT;
    ButtonActionNode::Info info = {m_Layout.FindPane("B_flsh_00"), m_Layout.FindGroup("G_flshC_00"),
                                   nn::math::VEC2(0.0f, CURSOR_OFFSET_Y), 0, 0, NULL};
    m_Node.Initialize(info);
    m_Node.m_SeOk = SE_SYS_BINGO_CARD_NUM_OPEN;
    m_Node.m_OkSoundEnabled = true;
    m_Node.m_Se = SE_SYS_BINGO_CARD_NUM_ACTIVE;
    m_Node.m_SoundEnabled = true;
    m_Node.m_SoundMode = true;
    m_Control.AddNode(&m_Node, true);
    m_Control.SetCursor(false);
    m_Control.m_Flags |= ButtonActionControl::FLAG_100;
    m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH;
}

// 0x00283A48 (name is ours)
void BingoMassCenter::SetNumber(u32 number)
{
    if (number == 0) {
        Punch();
        return;
    }
    m_Number = number;
}

// 0x00283AD0 (name after the RTTI)
// 0x00283A64 (deleting dtor)
BingoMassCenter::~BingoMassCenter()
{
    // (only the members are destroyed)
}
