#include "Other/dBingoMassBase.h"

#include "script/dWordNumDigit.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "Sound/dSoundLabel.h"

namespace {
// the hand cursor points a bit below the field
const f32 CURSOR_OFFSET_Y = -60.0f;
// the cursor timer of the control
const s32 CONTROL_CURSOR_TIMER = 6;
// the format of the number (see script::WordNumDigit)
const u32 NUMBER_FORMAT_A = 10;
const u32 NUMBER_FORMAT_B = 10;
const u32 NUMBER_FORMAT_C = 4;
} // namespace

// 0x00213A7C (name is ours)
void BingoMassBase::Punch()
{
    m_Layout.BindAnimation(&m_TouchOkAnim, m_Layout.FindGroup("G_flsh_00"), false);
    m_Layout.BindAnimation(&m_TouchOkAnim, m_Layout.FindGroup("G_flshBS_00"), false);
    m_Layout.BindAnimation(&m_SelectOkAnim, m_Layout.FindGroup("G_flsh_00"), false);
    m_TouchOkAnim.SetLastFrame();
    m_SelectOkAnim.SetLastFrame();
    m_Layout.ssys::ma::lyt::Layout::Animate();
    m_Layout.UnbindAnimation(&m_TouchOkAnim, m_Layout.FindGroup("G_flsh_00"), false);
    m_Layout.UnbindAnimation(&m_TouchOkAnim, m_Layout.FindGroup("G_flshBS_00"), false);
    m_Layout.UnbindAnimation(&m_SelectOkAnim, m_Layout.FindGroup("G_flsh_00"), false);
    m_Number = 0;
    m_Node.m_IsActive = false;
}

// 0x00213B9C (name is ours)
void BingoMassBase::SetupButton(ssys::ma::lyt::ArcResAccReader* reader)
{
    const ButtonActionControlTouchOkAnmSwitch::Description desc = {reader,
                                                                   &m_Layout,
                                                                   NULL,
                                                                   "event_bng_flsh_touch.bclan",
                                                                   "event_bng_flsh_select.bclan",
                                                                   "event_bng_flsh_touch_ok.bclan",
                                                                   "event_bng_flsh_select_ok.bclan",
                                                                   "event_bng_flsh_touch_ng.bclan",
                                                                   "event_bng_flsh_select_ng.bclan",
                                                                   CONTROL_CURSOR_TIMER,
                                                                   NULL};
    m_Control.Initialize(desc);
    m_Control.m_Flags |= ButtonActionControl::ENABLE_BUTTON_SHORTCUT;
    ButtonActionNode::Info info = {m_Layout.FindPane("B_flsh_00"), m_Layout.FindGroup("G_flsh_00"),
                                   nn::math::VEC2(0.0f, CURSOR_OFFSET_Y), 0, 0, NULL};
    m_Node.Initialize(info);
    m_Node.m_Se = SE_SYS_BINGO_CARD_NUM_ACTIVE;
    m_Node.m_SoundEnabled = true;
    m_Node.m_SoundMode = true;
    m_Control.AddNode(&m_Node, true);
    m_Control.SetCursor(false);
    m_Control.m_Flags |= ButtonActionControl::FLAG_100;
    m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH;
}

// 0x00213CD4 (name is ours)
void BingoMassBase::SetNumber(u32 number)
{
    if (number == 0) {
        Punch();
        return;
    }
    m_Number = number;
    script::WordNumDigit word;
    word.Func312CD4(m_Number, NUMBER_FORMAT_A, NUMBER_FORMAT_B, NUMBER_FORMAT_C);
    m_Text.SetText(&word);
    m_Text.CommitText();
}

// 0x00213DBC (name after the RTTI)
// 0x00213D50 (deleting dtor)
BingoMassBase::~BingoMassBase()
{
    // (only the members are destroyed)
}
