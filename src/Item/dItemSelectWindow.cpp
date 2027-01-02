#include "Item/dItemSelectWindow.h"
#include "ssys/ma/dVec3.h"

#include <math.h>

#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "font/dMgr.h"
#include "nw/lyt/lyt_Api.h"
#include "nw/lyt/lyt_Bounding.h"
#include "nw/lyt/lyt_TextBox.h"
#include "Other/dController.h"
#include "Other/dTouchState.h"
#include "sead/seadFixedSafeString.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dLayoutMgr.h"

namespace {
// the command cache of the layout
const u32 CMD_CACHE_SIZE = 0x4000;
// the layer of the window
const u8 LAYOUT_LAYER = 159;
// the cursor id of the control
const s32 CURSOR_TIMER = 11;
// the half size of the bottom screen in layout units
const f32 SCREEN_HALF_WIDTH = 160.0f;
const f32 SCREEN_HALF_HEIGHT = 120.0f;
} // namespace

// 0x0087A44C
const ItemSelectWindow::Info ItemSelectWindow::s_StateInfos[5] = {
    {"待機", &ItemSelectWindow::Trans_Wait, &ItemSelectWindow::State_Wait},
    {"Select In", &ItemSelectWindow::Trans_SelectIn, &ItemSelectWindow::State_SelectIn},
    {"Select Out", &ItemSelectWindow::Trans_SelectOut, &ItemSelectWindow::State_SelectOut},
    {"選択待ち", &ItemSelectWindow::Trans_Select, &ItemSelectWindow::State_Select},
    {"選択終了", &ItemSelectWindow::Trans_End, &ItemSelectWindow::State_End},
};

// 0x009542D4
s32 ItemSelectWindow::s_Cursor;
// 0x009542D8
const char* ItemSelectWindow::s_Buttons[CHOICE_NUM] = {
    "B_cntnts_00", "B_cntnts_01", "B_cntnts_02", "B_cntnts_03", "B_cntnts_04", "B_cntnts_05",
};
// 0x009542F0
const char* ItemSelectWindow::s_Texts[CHOICE_NUM] = {
    "T_slct_cntnt_00", "T_slct_cntnt_01", "T_slct_cntnt_02", "T_slct_cntnt_03", "T_slct_cntnt_04", "T_slct_cntnt_05",
};
// 0x00954308
const char* ItemSelectWindow::s_Rows[CHOICE_NUM] = {
    "N_slct_cntnt_00", "N_slct_cntnt_01", "N_slct_cntnt_02", "N_slct_cntnt_03", "N_slct_cntnt_04", "N_slct_cntnt_05",
};
// 0x00954320
const char* ItemSelectWindow::s_Lines[CHOICE_NUM] = {
    "P_undrLine_00", "P_undrLine_01", "P_undrLine_02", "P_undrLine_03", "P_undrLine_04", "P_undrLine_05",
};
// 0x00954338
const char* ItemSelectWindow::s_Groups[CHOICE_NUM] = {
    "G_msg_00", "G_msg_01", "G_msg_02", "G_msg_03", "G_msg_04", "G_msg_05",
};

// 0x002B9B2C (name is ours)
void ItemSelectWindow::UpdateChoices()
{
    m_Count = 0;
    f32 maxWidth = 0.0f;
    for (s32 i = 0; i < CHOICE_NUM; i++) {
        ChoiceText* text = &m_Texts[i];
        if (text->pText->m_TextLen != 0) {
            SetFlagVisible(m_Layout.FindPane(s_Rows[i]), true);
            m_Nodes[i].m_IsActive = true;
            m_Nodes[i].m_Input = 0;
            const f32 width = text->pText->m_Size.width;
            m_Nodes[i].m_SeOk = static_cast<SeID>(text->sound);
            m_Nodes[i].m_OkSoundEnabled = true;
            m_Count++;
            if (width > maxWidth) {
                maxWidth = width;
            }
        } else {
            SetFlagVisible(m_Layout.FindPane(s_Rows[i]), false);
            m_Nodes[i].m_IsActive = false;
            text->sound = SE_SYS_WIN_SELECT_ITEM_DECIDE;
        }
    }
    const f32 rowHeight = m_Layout.FindPane("T_slct_cntnt_00")->m_Size.height;
    const f32 width = maxWidth + 15.0f;
    m_pWindow->m_Size.width = width + 30.0f;
    f32 height = 11.0f + rowHeight * static_cast<f32>(m_Count);
    if (height <= 32.0f) {
        height = 32.0f;
    }
    m_pWindow->m_Size.height = height;
    const f32 windowX = m_pWindow->m_Translate.x;
    for (s32 i = 0; i < m_Count; i++) {
        nw::lyt::Pane* button = m_Layout.FindPane(s_Buttons[i]);
        button->m_Size = nw::lyt::Size(width, button->m_Size.height);
        nw::lyt::Pane* row = m_Layout.FindPane(s_Rows[i]);
        const ssys::ma::Vec3& translate = row->m_Translate;
        row->SetTranslate(ssys::ma::Vec3(std::ceil(windowX - width * 0.5f + 15.0f), translate.y, translate.z));
    }
    const f32 titleWidth = m_pTitleText->m_Size.width;
    const f32 nameWidth = titleWidth + 30.0f;
    m_pNameWindow->m_Size = nw::lyt::Size(nameWidth, m_pNameWindow->m_Size.height);
    const f32 nameHeight = m_Layout.FindPane("N_itm_nm_00")->m_Size.height;
    m_Layout.FindPane("N_itm_nm_00")->m_Size = nw::lyt::Size(nameWidth * 0.94f, nameHeight);
    const f32 nameX = m_pNameWindow->m_Translate.x;
    nw::lyt::Pane* title = m_Layout.FindPane("T_itm_nm_00");
    const ssys::ma::Vec3 titleTranslate = title->m_Translate;
    title->SetTranslate(ssys::ma::Vec3(std::ceil(nameX - titleWidth * 0.5f), titleTranslate.y, titleTranslate.z));
    m_Control.Reset();
    m_Control.ResetSelectAll();
    if (m_CancelIndex != -1 && m_Count > m_CancelIndex) {
        m_Nodes[m_CancelIndex].m_Input = BsMenuMgr::INPUT_B;
    }
    if (m_CancelIndex >= m_Count) {
        m_Control.m_Flags2 |= ButtonActionControl::CAN_RELEASE;
    } else {
        m_Control.m_Flags2 &= ~ButtonActionControl::CAN_RELEASE;
    }
    m_Control.SelectByIndex(m_CurrentRow);
}

// 0x002B9E28 (name is ours)
void ItemSelectWindow::UpdatePosition()
{
    const ssys::ma::Vec3& pos = m_AttachPosition;
    const nw::lyt::Size& attach = m_pAttachPane->m_Size;
    nw::lyt::Pane* name = m_Layout.FindPane("N_itm_nm_00");
    f32 nameWidth = name->m_Size.width;
    f32 nameHeight = name->m_Size.height;
    f32 nameY = 0.0f;
    if (m_IsNameVisible == 1) {
        nameY = nameHeight * 0.5f;
    } else {
        nameWidth = 0.0f;
        nameHeight = 0.0f;
    }
    f32 windowWidth = m_pWindow->m_Size.width;
    f32 windowHeight = m_pWindow->m_Size.height;
    f32 offsetX = 0.0f;
    f32 offsetY = 0.0f;
    f32 nameX = 0.0f;
    if (m_IsWindowVisible != 1) {
        windowWidth = 0.0f;
        windowHeight = 0.0f;
    } else {
        offsetY = nameHeight + attach.height * 0.5f;
    }
    m_IsFlipped = false;
    const f32 total = nameHeight + windowHeight;
    if (pos.y + (total + attach.height * 0.5f) < SCREEN_HALF_HEIGHT && m_CanFlip == 1) {
        // above the pane
        m_IsFlipped = true;
        SetBasePositionV(m_pWindow, 2, windowHeight);
        nameY -= nameHeight;
    } else {
        const f32 bottom = pos.y - attach.height * 0.5f - total;
        offsetY = -offsetY;
        if (bottom < -SCREEN_HALF_HEIGHT) {
            offsetY = (-SCREEN_HALF_HEIGHT - bottom) + offsetY;
        }
    }
    // inside the screen horizontally (the name window moves on only beyond the window)
    const f32 windowHalf = (windowWidth + 5.0f) * 0.5f;
    f32 over = 0.0f;
    if (pos.x + windowHalf > SCREEN_HALF_WIDTH) {
        over = pos.x + windowHalf - SCREEN_HALF_WIDTH;
        offsetX -= over;
    }
    if (pos.x - windowHalf < -SCREEN_HALF_WIDTH) {
        over = -SCREEN_HALF_WIDTH - (pos.x - windowHalf);
        offsetX += over;
    }
    const f32 nameHalf = (nameWidth + 5.0f) * 0.5f;
    f32 right = pos.x + nameHalf;
    if (right > SCREEN_HALF_WIDTH) {
        right -= SCREEN_HALF_WIDTH;
        if (over < right) {
            nameX -= right - over;
        }
    }
    const f32 left = pos.x - nameHalf;
    if (left < -SCREEN_HALF_WIDTH) {
        const f32 overLeft = -SCREEN_HALF_WIDTH - left;
        if (overLeft > over) {
            nameX += overLeft - over;
        }
    }
    name->SetTranslate(ssys::ma::Vec3(nameX, nameY, 0.0f));
    m_pAll->SetTranslate(ssys::ma::Vec3(pos.x + offsetX, pos.y + offsetY, 0.0f));
}

// 0x002BA068 待機
void ItemSelectWindow::State_Wait()
{
    // empty (in the original too)
}

// 0x002BA06C 待機
void ItemSelectWindow::Trans_Wait()
{
    // empty (in the original too)
}

// 0x002BA17C Select In
void ItemSelectWindow::Trans_SelectIn()
{
    if (m_IsTabBlocked) {
        BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    }
    m_Control.SetFlags(ButtonActionControl::DISABLED, true);
    m_HandMode = BsMenuMgr::Get()->m_HandMode;
    BsMenuMgr::s_pInstance->m_HandGrabTimer = CURSOR_TIMER;
    BsMenuMgr::Get()->m_pBsHandCursor->Disable();
    BsMenuMgr::Get()->m_HandMode = 1;
    SetFlagVisible(m_pAll, true);
    m_Cursor = -1;
    m_Unknown0x4CE = 0;
    m_IsCanceled = false;
    m_CurrentRow = 0;
    s_Cursor = 0;
    UpdateChoices();
    UpdatePosition();
    SetFlagVisible(m_pCursorPane, true);
    MoveCursor(m_CurrentRow);
    m_pCursorPane->CalculateMtx(m_Layout.m_DrawInfo);
    m_Layout.m_AnimateDone = true;
    m_Layout.BindAnimation(&m_InNameAnim, m_Layout.FindGroup("G_name"), false);
    m_Layout.BindAnimation(&m_InWindowAnim, m_Layout.FindGroup("G_W_slct"), false);
    m_InNameAnim.SetFrame(0.0f);
    m_InWindowAnim.SetFrame(0.0f);
    SoundMgr::PlaySound(SE_SYS_WIN_SELECT_ITEM_OPEN, m_Layout.FindPane("N_slct_win")->m_Translate.x / SCREEN_HALF_WIDTH);
}

// 0x002BA34C (name is ours)
void ItemSelectWindow::MoveCursor(s32 row)
{
    const f32 windowY = m_pWindow->m_Translate.y;
    const ssys::ma::Vec3& translate = m_Layout.FindPane(s_Rows[row])->m_Translate;
    m_pCursorPane->SetTranslate(ssys::ma::Vec3(translate.x, translate.y + windowY, translate.z));
}

// 0x002BA3A8 選択終了
void ItemSelectWindow::State_End()
{
    // empty (in the original too)
}

// 0x002BA650 選択終了
void ItemSelectWindow::Trans_End()
{
    m_Control.SetFlags(ButtonActionControl::DISABLED, true);
    SetFlagVisible(m_pCursorPane, false);
}

// 0x002BA670 Select Out
void ItemSelectWindow::Trans_SelectOut()
{
    m_Control.SetFlags(ButtonActionControl::DISABLED, true);
    m_Layout.BindAnimation(&m_OutNameAnim, m_Layout.FindGroup("G_name"), false);
    m_Layout.BindAnimation(&m_OutWindowAnim, m_Layout.FindGroup("G_W_slct"), false);
    m_OutNameAnim.SetFrame(0.0f);
    m_OutWindowAnim.SetFrame(0.0f);
}

// 0x002BA714 選択待ち
void ItemSelectWindow::State_Select()
{
    bool isBusy = false;
    if (m_Control.IsSelectOkDone()) {
        m_Cursor = m_Control.GetPressedIndex();
        if ((m_KeepCursorMask & (1 << m_Cursor)) != 0 && m_Cursor != m_CancelIndex) {
            m_IsCursorRestored = false;
        }
        Change(&ItemSelectWindow::State_End);
        return;
    }
    if (m_Control.IsSelectOkDone() || m_Control.IsSelectOkOngoing()) {
        isBusy = true;
    }
    const s32 selected = m_Control.GetSelectedIndex();
    if (selected >= 0) {
        s_Cursor = selected;
    } else {
        m_Control.SelectNode(m_CurrentRow, true);
        BsMenuMgr::Get()->m_HandMode = 1;
    }
    bool isTouchOutside = false;
    if (Controller::IsTrig(Controller::TOUCH)) {
        BsMenuMgr::Get()->m_HandMode = 0;
        const nn::math::VEC2 screen(g_TouchState.lastX, g_TouchState.lastY);
        nn::math::VEC2 pos;
        m_Layout.ScreenToLayout(screen, &pos);
        if (!nw::lyt::IsContain(m_pWindow, pos)) {
            isTouchOutside = true;
        }
    }
    if (isTouchOutside && !isBusy) {
        SoundMgr::PlaySound(SE_SYS_WIN_SELECT_ITEM_CLOSE, 0.0f);
        m_Cursor = m_CancelIndex;
        m_IsCanceled = true;
        SetFlagVisible(m_pCursorPane, false);
        Change(&ItemSelectWindow::State_End);
    }
    if (m_pCursorPane->IsVisible() && m_CurrentRow != s_Cursor) {
        m_CurrentRow = s_Cursor;
        MoveCursor(s_Cursor);
    }
}

// 0x002BA0A8 Select In
void ItemSelectWindow::State_SelectIn()
{
    if (m_InNameAnim.IsDone() && m_InWindowAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InNameAnim, m_Layout.FindGroup("G_name"), false);
        m_Layout.UnbindAnimation(&m_InWindowAnim, m_Layout.FindGroup("G_W_slct"), false);
        s_Cursor = 0;
        Change(&ItemSelectWindow::State_Select);
        return;
    }
    m_InNameAnim.IncreaseFrame();
    m_InWindowAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x002BA3AC Select Out
void ItemSelectWindow::State_SelectOut()
{
    if (m_OutNameAnim.IsDone() && m_OutWindowAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutNameAnim, m_Layout.FindGroup("G_name"), false);
        m_Layout.UnbindAnimation(&m_OutWindowAnim, m_Layout.FindGroup("G_W_slct"), false);
        if (m_IsFlipped == 1) {
            SetBasePositionV(m_pWindow, 0, -(m_pWindow->m_Size.height * m_pWindow->m_Scale.y));
            m_IsFlipped = false;
            if (m_IsTabBlocked) {
                BsMenuTab::s_Flags &= ~BsMenuTab::DO_NOT_UPDATE_BUTTONS;
            }
            m_Control.ResetSelectAll();
        }
        if (!m_IsNameVisible) {
            SetNameVisible(true);
        }
        if (!m_IsWindowVisible) {
            SetWindowVisible(true);
        }
        SetFlagVisible(m_pAll, false);
        m_pAll->CalculateMtx(m_Layout.m_DrawInfo);
        m_Layout.m_AnimateDone = true;
        m_Control.Reset();
        if (m_IsCursorRestored) {
            if (m_HandMode == 1 && !g_TouchState.isTouch) {
                BsMenuMgr::Get()->m_HandMode = 1;
                BsMenuMgr::Get()->m_pBsHandCursor->Enable();
            } else {
                BsMenuMgr::Get()->m_HandMode = 0;
            }
        } else {
            BsMenuMgr::Get()->m_HandMode = 0;
            BsMenuMgr::Get()->m_pBsHandCursor->Disable();
        }
        m_IsCursorRestored = true;
        m_KeepCursorMask = 0;
        for (s32 i = 0; i < CHOICE_NUM; i++) {
            m_Texts[i].sound = SE_SYS_WIN_SELECT_ITEM_DECIDE;
        }
        Change(&ItemSelectWindow::State_Wait);
        return;
    }
    m_OutNameAnim.IncreaseFrame();
    m_OutWindowAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x002BA8E0 選択待ち
void ItemSelectWindow::Trans_Select()
{
    m_Control.SetFlags(ButtonActionControl::DISABLED, false);
    BsMenuMgr::s_pInstance->m_CurrentActionNodeIndex = s_Cursor;
    m_CurrentRow = s_Cursor;
    MoveCursor(s_Cursor);
}

// 0x002BA910 (name is ours)
void ItemSelectWindow::SetBasePositionV(nw::lyt::Pane* pane, u32 vertical, f32 offset)
{
    pane->m_BasePosition = (pane->m_BasePosition & 0xF0) | ((pane->m_BasePosition & 0xF) % 3 + vertical * 3);
    for (nw::lyt::Pane::PaneList::iterator it = pane->m_ChildList.begin(); it != pane->m_ChildList.end(); ++it) {
        nw::lyt::Pane* child = nw::lyt::Pane::FromLink(it.GetNode());
        const ssys::ma::Vec3& translate = child->m_Translate;
        child->SetTranslate(ssys::ma::Vec3(translate.x, translate.y + offset, translate.z));
    }
}

// 0x002BA9A0 (name is ours)
void ItemSelectWindow::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
}

// 0x002BA9BC (name is ours)
bool ItemSelectWindow::Setup(ssys::ma::lyt::ArcResAccReader* reader)
{
    m_pReader = reader;
    if (reader == NULL) {
        m_pReader = &m_Reader;
    }
    m_pReader->GetResourceAccessorVRAM()->RegistFont(
        font::Mgr::s_pInstance->GetFontName(font::GARDEN_MSG_16)->getCString(),
        font::Mgr::s_pInstance->GetFont(font::GARDEN_MSG_16));
    m_Layout.SetArcResAccReader(m_pReader);
    m_Layout.Build("itm_slct_win.bclyt", NULL, CMD_CACHE_SIZE);
    m_Layout.SetLayer(LAYOUT_LAYER);
    m_InNameAnim.Initialize("itm_slct_win_in_itm_nm.bclan", m_pReader);
    m_OutNameAnim.Initialize("itm_slct_win_out_itm_nm.bclan", m_pReader);
    m_InWindowAnim.Initialize("itm_slct_win_in_slct_win.bclan", m_pReader);
    m_OutWindowAnim.Initialize("itm_slct_win_out_slct_win.bclan", m_pReader);
    SetupButtons();
    m_Layout.Animate();
    Start("ItemSelectWindow", s_StateInfos, 5);
    return true;
}

// 0x002BAC6C (name is ours)
bool ItemSelectWindow::Finalize()
{
    if (m_IsRead == 1) {
        m_Reader.Clear();
    }
    m_Layout.UnbindAllAnimation();
    if (m_IsTabBlocked) {
        BsMenuTab::s_Flags &= ~BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    }
    return true;
}

// 0x002BACB8 (name is ours)
void ItemSelectWindow::Update()
{
    Call();
    m_Control.Update();
    m_Layout.Animate();
}

// 0x002BAD54 (name is ours)
bool ItemSelectWindow::ReadArchive()
{
    const bool isRead = m_Reader.ReadArc("Layout/ItemWin/itm_slct_win.arc");
    if (isRead) {
        m_IsRead = true;
    }
    return isRead;
}

// 0x002BAD98 (name is ours)
void ItemSelectWindow::SetupButtons()
{
    m_pWindow = m_Layout.FindPane("W_slct_00");
    const ButtonActionControl::Description desc = {
        m_pReader,
        &m_Layout,
        static_cast<nw::lyt::Bounding*>(m_pWindow),
        "itm_slct_win_touch.bclan",
        "itm_slct_win_select.bclan",
        "itm_slct_win_touch_ok.bclan",
        "itm_slct_win_select_ok.bclan",
        CURSOR_TIMER,
        NULL,
    };
    m_Control.Initialize(desc, NULL);
    for (s32 i = 0; i < CHOICE_NUM; i++) {
        ButtonActionNode::Info info;
        info.pane = m_Layout.FindPane(s_Buttons[i]);
        info.group = m_Layout.FindGroup(s_Groups[i]);
        info.pos.x = 0.0f;
        info.pos.y = 0.0f;
        info.input = 0;
        info.index = i;
        info.cursorCallback = NULL;
        m_Nodes[i].Initialize(info);
        m_Nodes[i].m_Se = SE_SYS_WIN_SELECT_CURSOR;
        m_Nodes[i].m_SoundEnabled = true;
        m_Nodes[i].m_SoundMode = false;
        m_Control.AddNode(&m_Nodes[i], true);
        m_Texts[i].pText = m_Layout.FindTextBox(s_Texts[i]);
        m_Texts[i].pPane = m_Layout.FindPane(s_Lines[i]);
    }
    m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR_PERMANENT |
                         ButtonActionControl::ENABLE_NODE_SHORTCUT;
    m_Control.InitializeCursor(true);
    m_Control.SetCursor(true);
    m_Control.m_Flags = ((m_Control.m_Flags | ButtonActionControl::FLAG_100) & ~ButtonActionControl::FLAG_80) |
                        ButtonActionControl::DISABLED;
    m_pCursorPane = m_Layout.FindPane("N_slct_00");
    SetFlagVisible(m_pCursorPane, false);
    m_pAll = m_Layout.FindPane("N_all");
    SetFlagVisible(m_pAll, false);
    m_pNameWindow = m_Layout.FindPane("W_itm_nm_00");
    m_pNameWindow->m_Size = nw::lyt::Size(m_pNameWindow->m_Size.width, m_pNameWindow->m_Size.height + 0.5f);
    m_IsNameVisible = true;
    m_IsWindowVisible = true;
    m_pTitleText = m_Layout.FindTextBox("T_itm_nm_00");
}

// 0x002BB054 (name is ours)
void ItemSelectWindow::Open(s32 cancel)
{
    if (IsState(&ItemSelectWindow::State_Wait)) {
        m_CancelIndex = cancel;
        Change(&ItemSelectWindow::State_SelectIn);
    }
}

// 0x002BB0B4 (name is ours)
void ItemSelectWindow::RequestClose()
{
    Change(&ItemSelectWindow::State_SelectOut);
}

// 0x002BB0CC (name after the RTTI)
ItemSelectWindow::ItemSelectWindow()
    : m_pReader(NULL), m_pTitleText(NULL), m_pWindow(NULL), m_pNameWindow(NULL), m_pAll(NULL), m_pAttachPane(NULL),
      m_pCursorPane(NULL), m_Cursor(-1), m_Count(0), m_CurrentRow(0), m_CancelIndex(-1), m_IsCanceled(false),
      m_IsFlipped(false), m_Unknown0x4CE(0), m_IsNameVisible(false), m_IsWindowVisible(false), m_IsRead(false),
      m_HandMode(0), m_CanFlip(true), m_IsCursorRestored(true), m_IsTabBlocked(false), m_KeepCursorMask(0)
{
}

// 0x002BB248 slot 0x00 (name after the RTTI)
// 0x002BB1D8 (deleting dtor)
ItemSelectWindow::~ItemSelectWindow()
{
    // (only the members are destroyed)
}

// 0x0082BD00 slot 0x08
const char* ItemSelectWindow::GetName(Func func) const
{
    return FindName(func);
}

// 0x00819D80
template void state::Mode<ItemSelectWindow>::Change(Func func);

// 0x002BA070
void ItemSelectWindow::SetNameVisible(bool visible)
{
    m_IsNameVisible = visible;
    SetFlagVisible(m_Layout.FindPane("N_itm_nm_00"), m_IsNameVisible);
}

// 0x0071DE5C
bool ItemSelectWindow::IsWaiting() const
{
    return IsState(&ItemSelectWindow::State_Wait);
}

// 0x0071DD70
bool ItemSelectWindow::IsClosed() const
{
    return GetState() == &ItemSelectWindow::State_End;
}
