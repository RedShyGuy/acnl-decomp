#include "Bs/dBsMenuRoomLightSwitch.h"
#include "Player/dPlayerApi.h"
#include "Camera/camera_Api.h"

#include "bg/bg_Extern.h"
#include "Bs/dBsMenuMain.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Bs/dBsMenuRoomMgr.h"
#include "Bs/dBsMenuTab.h"
#include "demo/demo_Api.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "Item/dItemExtern.h"
#include "netgame/dNetGameMgr.h"
#include "nw/lyt/lyt_Api.h"
#include "nw/lyt/lyt_Pane.h"
#include "Other/dController.h"
#include "Other/dPaneVisible.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvBgName.h"
#include "Sv/dSvPlayer.h"

namespace {
// the command cache sizes and the layer of the layouts
const u32 LAYOUT_CMD_CACHE_SIZE = 0x1800;
const u32 BUTTON_CMD_CACHE_SIZE = 0x1000;
const u8 LAYOUT_LAYER = 135;
// the frames of the hand cursor of the buttons
const s32 BUTTON_CURSOR_TIMER = 11;
// the frames of rom_lgt_kind: the buttons that are there
const f32 KIND_FRAME_NONE = 0.0f;
const f32 KIND_FRAME_EDITOR = 1.0f;
const f32 KIND_FRAME_STORAGE = 2.0f;
const f32 KIND_FRAME_STORAGE_AND_EDITOR = 3.0f;
const f32 KIND_FRAME_SHOWROOM_EDITOR = 4.0f;
const f32 KIND_FRAME_ARRANGING = 5.0f;
const f32 KIND_FRAME_SHOWROOM_ARRANGING = 6.0f;
// the think order of the player before the menu of a button opens
const u8 THINK_OPEN_ROOM_MENU = 139;
// the demo orders that keep the menu waiting
const demo::OrderID ORDER_14 = static_cast<demo::OrderID>(14);
const demo::OrderID ORDER_7 = static_cast<demo::OrderID>(7);
const demo::OrderID ORDER_13 = static_cast<demo::OrderID>(13);
// the think orders that are tried before the menu opens without one
const s32 DEMO_RETRIES = 5;

// a pane of the layout contains the touch
DECOMP_ALWAYS_INLINE bool IsTouched(::Layout& layout, nw::lyt::Pane* pane)
{
    nn::math::VEC2 pos;
    layout.ScreenToLayout(reinterpret_cast<const nn::math::VEC2&>(Controller::GetPointer()), &pos);
    return nw::lyt::IsContain(pane, pos);
}

// the editor cannot be used now: a connection is busy or other players are in the room
DECOMP_ALWAYS_INLINE bool IsEditorNg()
{
    netgame::ConnectMgr& connect = netgame::NetGameMgr::s_pInstance->m_ConnectMgr;
    return connect.IsConnectingOrDisconnecting(netgame::ConnectMgr::CONNECTION_LOCAL) ||
           connect.IsConnectingOrDisconnecting(netgame::ConnectMgr::CONNECTION_FRIEND_MATCH) ||
           stage::GetPrivateRoomState() == 2;
}

// the room of the own house has a light switch (not the tent)
DECOMP_ALWAYS_INLINE bool HasLightSwitch()
{
    if (stage::IsOwnHouseRoom(stage::GetCurrent())) {
        Field* field = FdInfo::GetCurrentField();
        if (field != NULL) {
            const BgInfo* bg = field->GetBg(0, 0);
            if (bg != NULL && bg->GetName() != BG_NAME_IDR_ROOM_1_T_4_S) {
                return true;
            }
        }
    }
    return false;
}
} // namespace

// 0x00951030
BsMenuRoomLightSwitch* BsMenuRoomLightSwitch::s_pInstance;

// 0x00853DBC
const BsMenuRoomLightSwitch::Info BsMenuRoomLightSwitch::s_StateInfos[5] = {
    {"In", &BsMenuRoomLightSwitch::Trans_In, &BsMenuRoomLightSwitch::State_In},
    {"Neutral", &BsMenuRoomLightSwitch::Trans_Neutral, &BsMenuRoomLightSwitch::State_Neutral},
    {"Out", &BsMenuRoomLightSwitch::Trans_Out, &BsMenuRoomLightSwitch::State_Out},
    {"Interruput", &BsMenuRoomLightSwitch::Trans_Interrupt, &BsMenuRoomLightSwitch::State_Interrupt},
    {"Idle", &BsMenuRoomLightSwitch::Trans_Idle, &BsMenuRoomLightSwitch::State_Idle},
};

// 0x007F2340
template oml::framework::Process* oml::framework::Process::Create<BsMenuRoomLightSwitch>();

// 0x0018E9B4 (name is ours)
void BsMenuRoomLightSwitch::RoomButton::Setup(ssys::ma::lyt::ArcResAccReader* reader)
{
    ButtonActionControl::Description descs[3] = {
        {NULL, NULL, NULL, "rom_strg_touch.bclan", "rom_strg_select.bclan", "rom_strg_touch_ok.bclan",
         "rom_strg_select_ok.bclan", BUTTON_CURSOR_TIMER, NULL},
        {NULL, NULL, NULL, "rom_chip_touch.bclan", "rom_chip_select.bclan", "rom_chip_touch_ok.bclan",
         "rom_chip_select_ok.bclan", BUTTON_CURSOR_TIMER, NULL},
        {NULL, NULL, NULL, "rom_chip_ng.bclan", "rom_chip_ng_ok.bclan", "rom_chip_ng.bclan", "rom_chip_ng_ok.bclan",
         BUTTON_CURSOR_TIMER, NULL},
    };
    descs[0].resAcc = reader;
    descs[1].resAcc = reader;
    descs[0].layout = &m_Layout;
    descs[1].layout = &m_Layout;
    descs[2].layout = &m_Layout;
    descs[2].resAcc = reader;
    if (m_Kind == KIND_SECRET_STORAGE) {
        m_Control.Initialize(descs[0], NULL);
        m_Button.m_Se = SE_SYS_GARAGE_ACTIVE;
        m_Button.m_SoundEnabled = true;
        m_Button.m_SoundMode = true;
        m_Button.m_SeOk = SE_SYS_GARAGE_SELECTED;
        m_Button.m_OkSoundEnabled = true;
    } else if (IsEditorNg()) {
        // the editor cannot be used: the ng look
        nw::lyt::Group* group = m_Layout.FindGroup("G_btnA_00");
        ssys::ma::lyt::Animation anim;
        anim.Initialize("rom_chip_ng.bclan", reader);
        m_Layout.BindAnimation(&anim, group, false);
        m_Layout.Animate();
        m_Layout.UnbindAnimation(&anim, group, false);
        m_Control.Initialize(descs[m_Kind + 1], NULL);
        m_Button.m_Se = SE_SYS_BTN_ACTIVE_S;
        m_Button.m_SoundEnabled = true;
        m_Button.m_SoundMode = true;
        m_Button.m_SeOk = SE_SYS_BTN_ACT_INVALID;
        m_Button.m_OkSoundEnabled = true;
    } else {
        m_Control.Initialize(descs[m_Kind], NULL);
        m_Button.m_Se = SE_SYS_FUR_TIP_BTN_ACTIVE;
        m_Button.m_SoundEnabled = true;
        m_Button.m_SoundMode = true;
        m_Button.m_SeOk = SE_SYS_FUR_TIP_BTN_SELECTED;
        m_Button.m_OkSoundEnabled = true;
    }
    m_Control.SetCursor(false);
    m_Control.m_Flags |= ButtonActionControl::DISABLED;
    m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH;
    ButtonActionNode::Info info = {NULL, NULL, nn::math::VEC2(0.0f, 0.0f), 0, 0, NULL};
    info.pane = m_Layout.FindPane("B_btn_00");
    info.group = m_Layout.FindGroup("G_btnA_00");
    info.input = 0;
    info.index = 0;
    m_Button.Initialize(info);
    m_Control.AddNode(&m_Button, true);
}

// 0x0018EC44
BsMenuRoomLightSwitch::RoomButton::RoomButton() : m_pPane(NULL), m_Kind(KIND_SECRET_STORAGE), m_IsDisabled(0)
{
}

// 0x005C01F4
BsMenuRoomLightSwitch::RoomButton::~RoomButton()
{
    // (only the members are destroyed)
}

// 0x0032694C (name is ours)
void BsMenuRoomLightSwitch::Setup()
{
    m_Layout.m_pArcReader = &m_Reader;
    m_Layout.Build("rom_lgt.bclyt", NULL, LAYOUT_CMD_CACHE_SIZE);
    m_Layout.m_Layer = LAYOUT_LAYER;
    m_InAnim.Initialize("rom_lgt_in.bclan", &m_Reader);
    m_SwitchAnim.Initialize("rom_lgt_swich.bclan", &m_Reader);
    m_OutAnim.Initialize("rom_lgt_out.bclan", &m_Reader);
    m_KindAnim.Initialize("rom_lgt_kind.bclan", &m_Reader);
    m_pSwitchTop = m_Layout.FindPane("B_btnT_00");
    m_pSwitchBottom = m_Layout.FindPane("B_btnB_00");
    m_pAngle = m_Layout.FindPane("N_angl_00");
    m_pSwitch = m_Layout.FindPane("N_swich_00");
    m_pButtonPositions[0] = m_Layout.FindPane("N_btn_pos_00");
    m_pButtonPositions[1] = m_Layout.FindPane("N_btn_pos_01");
    m_pInOutGroup = m_Layout.FindGroup("G_inout_00");
    m_pSwitchGroup = m_Layout.FindGroup("G_swich_00");
    for (s32 i = 0; i < BUTTON_NUM; i++) {
        RoomButton& button = m_Buttons[i];
        button.m_Layout.m_pArcReader = &m_Reader;
        const u8 kind = i;
        if (kind < RoomButton::KIND_NUM) {
            button.m_Kind = kind;
        } else {
            button.m_Kind = RoomButton::KIND_SECRET_STORAGE;
        }
        if (button.m_Kind == RoomButton::KIND_SECRET_STORAGE) {
            button.m_Layout.Build("rom_strg.bclyt", NULL, BUTTON_CMD_CACHE_SIZE);
        } else {
            button.m_Layout.Build("rom_chip.bclyt", NULL, BUTTON_CMD_CACHE_SIZE);
        }
        button.m_Layout.m_Layer = LAYOUT_LAYER;
        button.m_pPane = button.m_Layout.GetRootPane();
        button.Setup(&m_Reader);
        m_pButtonPositions[i]->AppendChild(button.m_pPane);
    }
}

// 0x00326B34 Idle
void BsMenuRoomLightSwitch::State_Idle()
{
    // empty (in the original too)
}

// 0x00326B38 Idle
void BsMenuRoomLightSwitch::Trans_Idle()
{
    // empty (in the original too)
}

// 0x00326B3C (name is ours)
void BsMenuRoomLightSwitch::UpdateButtons()
{
    SvPlayer* player = SvGetCurrentPlayer();
    // the secret storage is not reached from the showroom
    bool hasStorage = false;
    if (!stage::IsOwnShowroom(stage::GetCurrent()) && player != NULL) {
        hasStorage = player->playerFlags.unlockedSecretStorage;
    }
    bool hasEditor = false;
    if (player != NULL) {
        hasEditor = player->playerFlags.unlockedHouseEditor;
    }
    f32 frame = KIND_FRAME_NONE;
    const bool isArranging = BsMenuMgr::s_pInstance->m_pBsMenuMain->m_IsFurnitureArrange;
    if (stage::IsOwnShowroom(stage::GetCurrent())) {
        if (isArranging) {
            frame = KIND_FRAME_SHOWROOM_ARRANGING;
            hasEditor = false;
        } else if (hasEditor) {
            frame = KIND_FRAME_SHOWROOM_EDITOR;
        }
    } else if (isArranging) {
        frame = KIND_FRAME_ARRANGING;
        hasStorage = false;
        hasEditor = false;
    } else if (hasStorage) {
        frame = hasEditor ? KIND_FRAME_STORAGE_AND_EDITOR : KIND_FRAME_STORAGE;
    } else if (hasEditor) {
        frame = KIND_FRAME_EDITOR;
    }
    nw::lyt::Group* group = m_Layout.FindGroup("G_kind_00");
    m_Layout.BindAnimation(&m_KindAnim, group, false);
    m_KindAnim.SetFrame(frame);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_KindAnim, group, false);
    // the buttons the player has
    m_Buttons[RoomButton::KIND_SECRET_STORAGE].m_Control.UnselectActive();
    m_Buttons[RoomButton::KIND_SECRET_STORAGE].m_Control.Reset();
    RoomButton& storage = m_Buttons[RoomButton::KIND_SECRET_STORAGE];
    SetFlagVisible(storage.m_pPane, hasStorage);
    storage.m_Layout.Animate();
    storage.m_IsDisabled = !hasStorage;
    storage.m_Control.SetFlags(ButtonActionControl::DISABLED, storage.m_IsDisabled);
    m_Buttons[RoomButton::KIND_HOUSE_EDITOR].m_Control.UnselectActive();
    m_Buttons[RoomButton::KIND_HOUSE_EDITOR].m_Control.Reset();
    RoomButton& editor = m_Buttons[RoomButton::KIND_HOUSE_EDITOR];
    SetFlagVisible(editor.m_pPane, hasEditor);
    editor.m_Layout.Animate();
    editor.m_IsDisabled = !hasEditor;
    editor.m_Control.SetFlags(ButtonActionControl::DISABLED, editor.m_IsDisabled);
}

// 0x00326D5C Neutral
void BsMenuRoomLightSwitch::State_Neutral()
{
    ButtonActionControl* controls[BUTTON_NUM];
    for (s32 i = 0; i < BUTTON_NUM; i++) {
        RoomButton& button = m_Buttons[i];
        if (button.m_pPane->IsVisible()) {
            // no button while the tab bar chooses something
            BsMenuTab* tab = BsMenuMgr::s_pInstance->m_pBsMenuTab;
            bool isDisabled;
            if (button.m_Kind == RoomButton::KIND_SECRET_STORAGE) {
                const bool isBusy1 = tab->m_ButtonControl1.IsSelectOkDone() || tab->m_ButtonControl1.IsSelectOkOngoing();
                const bool isBusy2 = tab->m_ButtonControl2.IsSelectOkDone() || tab->m_ButtonControl2.IsSelectOkOngoing();
                isDisabled = (isBusy1 | isBusy2) | !Func5C382C();
            } else {
                const bool isBusy1 = tab->m_ButtonControl1.IsSelectOkDone() || tab->m_ButtonControl1.IsSelectOkOngoing();
                const bool isBusy2 = tab->m_ButtonControl2.IsSelectOkDone() || tab->m_ButtonControl2.IsSelectOkOngoing();
                isDisabled = (isBusy1 | isBusy2) | !Func5C3820();
            }
            button.m_IsDisabled = isDisabled;
            button.m_Control.SetFlags(ButtonActionControl::DISABLED, button.m_IsDisabled != 0);
            button.m_Control.Update();
        }
        controls[i] = &button.m_Control;
    }
    if (controls[0]->m_pCurrent != NULL || controls[1]->m_pCurrent != NULL) {
        m_Layout.Animate();
    }
    for (s32 i = 0; i < BUTTON_NUM; i++) {
        ButtonActionControl* control = controls[i];
        if (control->IsSelectOkDone() || control->IsSelectOkOngoing()) {
            m_Selected = i;
            if (m_State != STATE_NONE) {
                return;
            }
            if (g_pUnknown950D98 != NULL) {
                g_pUnknown950D98->invoke();
                m_State = STATE_INTERRUPT;
                return;
            }
            if (!demo::CheckOrder(ORDER_14, false) || demo::CheckOrder(ORDER_7, false) || demo::CheckOrder(ORDER_13, false)) {
                if (demo::CheckOrder(ORDER_7, false) || demo::CheckOrder(ORDER_13, false)) {
                    m_State = STATE_DEMO;
                    if (demo::CheckOrder(ORDER_13, false)) {
                        camera::StartState25();
                    }
                    return;
                }
                if (m_DemoRetries > 0) {
                    m_DemoRetries--;
                    if (i == RoomButton::KIND_SECRET_STORAGE || (i == RoomButton::KIND_HOUSE_EDITOR && m_IsEditorNg)) {
                        demo::MakeOrderPlayerThink(THINK_OPEN_ROOM_MENU);
                    } else {
                        demo::MakeOrder13();
                    }
                    return;
                }
            }
            m_State = STATE_OPEN;
            return;
        }
        if (controls[i]->IsSelectOkDone() && m_State != STATE_NONE) {
            switch (m_State) {
            case STATE_INTERRUPT:
                BsMenuMgr::s_pInstance->m_pBsMenuTab->SetButtonsDisabled(true);
                ChangeInline(&BsMenuRoomLightSwitch::State_Interrupt);
                break;
            case STATE_DEMO:
                BsMenuMgr::s_pInstance->m_pBsMenuTab->SetButtonsDisabled(true);
                ChangeInline(&BsMenuRoomLightSwitch::State_Out);
                break;
            default:
                controls[i]->Reset();
                ChangeInline(&BsMenuRoomLightSwitch::State_Neutral);
                break;
            }
            return;
        }
    }
    // the light switch
    if (!m_pSwitch->IsVisible()) {
        return;
    }
    if (Controller::IsRelease(Controller::TOUCH)) {
        m_IsSwitchTouched = false;
    }
    if (Controller::IsTrig(Controller::TOUCH)) {
        if (IsTouched(m_Layout, m_pSwitchTop) || IsTouched(m_Layout, m_pSwitchBottom)) {
            m_IsSwitchTouched = true;
        }
    }
    if (!m_IsSwitchTouched) {
        return;
    }
    if (!env::IsRoomLightOn(stage::GetCurrent()) && IsTouched(m_Layout, m_pSwitchTop)) {
        // on
        env::SetRoomLightOn(0, stage::GetCurrent());
        m_Layout.BindAnimation(&m_SwitchAnim, m_pSwitchGroup, false);
        m_SwitchAnim.SetFrame(1.0f);
        m_Layout.Animate();
        m_Layout.UnbindAnimation(&m_SwitchAnim, m_pSwitchGroup, false);
        SoundMgr::PlaySound(env::IsFluorescentRoom(stage::GetCurrent()) ? SE_SYS_INTERIOR_ROOF_LAMP_FL_ON
                                                            : SE_SYS_INTERIOR_ROOF_LAMP_ON,
                            0.0f);
        return;
    }
    if (env::IsRoomLightOn(stage::GetCurrent()) && IsTouched(m_Layout, m_pSwitchBottom)) {
        // off
        env::SetRoomLightOff(0, stage::GetCurrent());
        m_Layout.BindAnimation(&m_SwitchAnim, m_pSwitchGroup, false);
        m_SwitchAnim.SetFrame(0.0f);
        m_Layout.Animate();
        m_Layout.UnbindAnimation(&m_SwitchAnim, m_pSwitchGroup, false);
        SoundMgr::SStopSound(env::IsFluorescentRoom(stage::GetCurrent()) ? SE_SYS_INTERIOR_ROOF_LAMP_FL_ON
                                                             : SE_SYS_INTERIOR_ROOF_LAMP_ON,
                             5);
        SoundMgr::PlaySound(SE_SYS_INTERIOR_ROOF_LAMP_OFF, 0.0f);
    }
}

// 0x00327720 Neutral
void BsMenuRoomLightSwitch::Trans_Neutral()
{
    m_DemoRetries = DEMO_RETRIES;
    m_Selected = -1;
    m_State = STATE_NONE;
}

// 0x00327740 In
void BsMenuRoomLightSwitch::State_In()
{
    if (!m_InAnim.IsDone()) {
        m_InAnim.IncreaseFrame();
        m_Layout.Animate();
        return;
    }
    if (BsMenuMgr::s_pInstance->m_pBsMenuTab->m_TabSelection == 0 && g_pModuleIndoor8E30C == NULL) {
        return;
    }
    m_Layout.UnbindAnimation(&m_InAnim, m_pInOutGroup, false);
    if (HasLightSwitch()) {
        Change(&BsMenuRoomLightSwitch::State_Neutral);
    } else if ((stage::IsOwnHouseRoom(stage::GetCurrent()) || stage::IsOwnShowroom(stage::GetCurrent())) &&
               FdInfo::GetCurrentField() != NULL) {
        if (IsEditorNg()) {
            m_IsEditorNg = true;
        }
        Change(&BsMenuRoomLightSwitch::State_Neutral);
    } else {
        Change(&BsMenuRoomLightSwitch::State_Idle);
    }
    m_IsIn = true;
    BsMenuTab::s_Flags = (BsMenuTab::s_Flags & ~BsMenuTab::FLAG_MAP_1) | BsMenuTab::FLAG_MAP_2;
}

// 0x003278F4 In
void BsMenuRoomLightSwitch::Trans_In()
{
    UpdateButtons();
    if (m_IsIn) {
        // in again from where the out animation is
        const f32 frame = m_InAnim.m_FrameCount - m_OutAnim.m_Frame;
        m_Layout.UnbindAnimation(&m_OutAnim, m_pInOutGroup, false);
        m_Layout.BindAnimation(&m_InAnim, m_pInOutGroup, false);
        m_InAnim.SetFrame(frame);
        return;
    }
    m_Layout.BindAnimation(&m_InAnim, m_pInOutGroup, false);
    m_InAnim.SetFrame(0.0f);
    const bool hasAngle = stage::IsKind(stage::KIND_HOUSE_OR_GALLERY, stage::GetCurrent());
    SetFlagVisible(m_pAngle, hasAngle);
    m_IsAngleVisible = hasAngle;
    const bool hasSwitch = HasLightSwitch();
    SetFlagVisible(m_pSwitch, hasSwitch);
    SetFlagVisible(m_pButtonPositions[0], hasSwitch);
    bool hasEditor = true;
    if ((stage::IsOwnHouseRoom(stage::GetCurrent()) || stage::IsOwnShowroom(stage::GetCurrent())) &&
        FdInfo::GetCurrentField() != NULL) {
        if (IsEditorNg()) {
            m_IsEditorNg = hasEditor;
        }
    } else {
        hasEditor = false;
    }
    SetFlagVisible(m_pButtonPositions[1], hasEditor);
    m_IsVisible = hasSwitch | hasEditor;
    if (hasSwitch) {
        const bool isOn = env::IsRoomLightOn(stage::GetCurrent());
        m_Layout.BindAnimation(&m_SwitchAnim, m_pSwitchGroup, false);
        m_SwitchAnim.SetFrame(isOn ? 1.0f : 0.0f);
        m_Layout.Animate();
        m_Layout.UnbindAnimation(&m_SwitchAnim, m_pSwitchGroup, false);
    }
}

// 0x00327B8C Out
void BsMenuRoomLightSwitch::State_Out()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim, m_pInOutGroup, false);
        m_IsIn = false;
        StopSelf();
        Change(&BsMenuRoomLightSwitch::State_Idle);
        return;
    }
    m_OutAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x00327BFC Out
void BsMenuRoomLightSwitch::Trans_Out()
{
    if (m_IsIn != true) {
        // out again from where the in animation is
        const f32 frame = m_OutAnim.m_FrameCount - m_InAnim.m_Frame;
        m_Layout.UnbindAnimation(&m_InAnim, m_pInOutGroup, false);
        m_Layout.BindAnimation(&m_OutAnim, m_pInOutGroup, false);
        m_OutAnim.SetFrame(frame);
        return;
    }
    m_Layout.BindAnimation(&m_OutAnim, m_pInOutGroup, false);
    m_OutAnim.SetFrame(0.0f);
}

// 0x00327C98 Interruput
void BsMenuRoomLightSwitch::State_Interrupt()
{
    if (g_pUnknown950D98 == NULL) {
        BsMenuMgr::s_pInstance->m_pBsMenuTab->SetButtonsDisabled(false);
        Change(&BsMenuRoomLightSwitch::State_Neutral);
    }
}

// 0x00327CE4 Interruput
void BsMenuRoomLightSwitch::Trans_Interrupt()
{
    // empty (in the original too)
}

// 0x00327CE8 slot 0x30
oml::framework::Result BsMenuRoomLightSwitch::Draw()
{
    if (m_IsVisible) {
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00327D18 slot 0x0C
oml::framework::Result BsMenuRoomLightSwitch::Initialize()
{
    if (!m_Reader.ReadArc("Layout/room/room.arc")) {
        return oml::framework::RESULT_RETRY;
    }
    Setup();
    m_IsVisible = true;
    BsMenuMgr::s_Unknown950D34 = 1;
    m_IsIn = false;
    Start("BsMenuRoomLightSwitch", s_StateInfos, 5);
    s_pInstance = this;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00327E00 slot 0x24
oml::framework::Result BsMenuRoomLightSwitch::Calc()
{
    // the angle is hidden while the object of 0x00951884 wants it
    if (camera::IsManualLocked()) {
        if (m_pAngle->IsVisible()) {
            SetFlagVisible(m_pAngle, false);
        }
    } else if (!m_pAngle->IsVisible() && m_IsAngleVisible == true) {
        SetFlagVisible(m_pAngle, true);
    }
    if (!m_IsVisible) {
        return oml::framework::RESULT_SUCCESS;
    }
    for (s32 i = 0; i < BUTTON_NUM; i++) {
        ButtonActionControl& control = m_Buttons[i].m_Control;
        if (Func5C382C() || m_Selected != -1) {
            control.m_Flags &= ~ButtonActionControl::DISABLED;
            m_Unknown0xAC0 = 0;
        } else {
            if (control.m_pCurrent != NULL && m_Buttons[i].m_IsDisabled != 0) {
                control.Reset();
                control.UnselectActive();
                m_Layout.Animate();
            }
            control.m_Flags |= ButtonActionControl::DISABLED;
        }
    }
    Call();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00327F80 slot 0x18
oml::framework::Result BsMenuRoomLightSwitch::Finalize()
{
    m_Layout.UnbindAllAnimation();
    for (s32 i = 0; i < BUTTON_NUM; i++) {
        RoomButton& button = m_Buttons[i];
        button.m_Layout.UnbindAllAnimation();
        if (button.m_pPane->m_pParent != NULL) {
            button.m_pPane->m_pParent->RemoveChild(button.m_pPane);
        }
    }
    m_Reader.Clear();
    BsMenuRoomMgr::s_pInstance->m_IsDone = 1;
    BsMenuRoomMgr::s_pInstance->m_pLightSwitch = NULL;
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00328004
BsMenuRoomLightSwitch::BsMenuRoomLightSwitch()
    : m_pSwitchTop(NULL), m_pSwitchBottom(NULL), m_pAngle(NULL), m_pSwitch(NULL), m_pInOutGroup(NULL),
      m_pSwitchGroup(NULL), m_IsVisible(false), m_IsSwitchTouched(false), m_IsAngleVisible(false), m_IsIn(false),
      m_Unknown0xAC0(0), m_IsEditorNg(0), m_DemoRetries(0), m_Selected(-1), m_State(STATE_NONE)
{
}

// 0x00328160 slot 0x00
// 0x003280E4 (deleting dtor)
// 0x00775910 (thunk)
// 0x0077589C (deleting thunk)
BsMenuRoomLightSwitch::~BsMenuRoomLightSwitch()
{
    // (only the members are destroyed)
}
