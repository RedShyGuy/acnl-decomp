#include "Other/dExplainPlate.h"

#include "nw/lyt/lyt_Pane.h"
#include "Sound/dSoundLabel.h"
#include "ssys/ma/lyt/dArcResAccReader.h"

namespace {
// the frames of the hand cursor of the button and the offset of the cursor
const s32 CURSOR_TIMER = 11;
const f32 CURSOR_OFFSET_Y = -60.0f;
} // namespace

// 0x00200D1C slot 0x10
void ExplainPlate::SetupName(bool isFish)
{
    nw::lyt::TextBox* textBox;
    if (isFish) {
        textBox = m_Layout.FindTextBox("T_Fitm_00");
    } else {
        textBox = m_Layout.FindTextBox("T_Iitm_00");
    }
    m_Name.SetTextBoxes(textBox, NULL);
}

// 0x00200D78 slot 0x0C
void ExplainPlate::SetupButton(ssys::ma::lyt::ArcResAccReader* reader, bool isFish)
{
    ButtonActionControl::Description desc = {
        NULL,
        NULL,
        NULL,
        "plt_btn_touch.bclan",
        "plt_btn_select.bclan",
        "plt_btn_touch_ok.bclan",
        "plt_btn_select_ok.bclan",
        CURSOR_TIMER,
        NULL,
    };
    desc.resAcc = reader;
    desc.layout = &m_Layout;
    m_Control.Initialize(desc, NULL);
    m_Control.SetFlags(ButtonActionControl::ENABLE_BUTTON_SHORTCUT, true);
    ButtonActionNode::Info info = {NULL, NULL, nn::math::VEC2(0.0f, CURSOR_OFFSET_Y), 0, 0, NULL};
    if (isFish) {
        info.pane = m_Layout.FindPane("B_fish_00");
        info.group = m_Layout.FindGroup("G_fish_00");
    } else {
        info.pane = m_Layout.FindPane("B_insct_00");
        info.group = m_Layout.FindGroup("G_insct_00");
    }
    info.index = 0;
    info.cursorCallback = NULL;
    m_Button.Initialize(info);
    m_Button.m_SeOk = SE_SYS_PLATE_CONTENT_BTN_SELECTED;
    m_Button.m_OkSoundEnabled = true;
    m_Button.m_Se = SE_SYS_PLATE_CONTENT_BTN_ACTIVE;
    m_Button.m_SoundEnabled = true;
    m_Button.m_SoundMode = true;
    m_Control.AddNode(&m_Button, true);
    m_Control.SetCursor(false);
    m_Control.SetFlags(ButtonActionControl::DISABLED, true);
    m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;
}

// 0x00200F04 slot 0x08
void ExplainPlate::Update()
{
    m_Layout.m_IsAnimationChanged = false;
    if (m_pRootPane->IsVisible()) {
        m_Control.Update();
        if (m_Layout.m_IsAnimationChanged) {
            static_cast<ssys::ma::lyt::Base2D&>(m_Layout).Animate();
        }
    }
}

// 0x00200F50
ExplainPlate::ExplainPlate()
{
    // (only the members are constructed)
}

// 0x00200FE8 slot 0x00
// 0x00200FA4 (deleting dtor)
ExplainPlate::~ExplainPlate()
{
    // (only the members are destroyed)
}
