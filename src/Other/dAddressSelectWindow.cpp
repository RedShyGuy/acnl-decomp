#include "Other/dAddressSelectWindow.h"
#include "Player/dPlayerWork.h"

#include <string.h>
#include <new>

#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "event/event_Extern.h"
#include "font/dMgr.h"
#include "netgame/dGameFunctions.h"
#include "nw/lyt/lyt_Api.h"
#include "nw/lyt/lyt_Bounding.h"
#include "nw/lyt/lyt_Pane.h"
#include "nw/lyt/lyt_TextBox.h"
#include "Other/dController.h"
#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "Other/dTouchState.h"
#include "script/dRenderGarden.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordFix.h"
#include "sead/seadFixedSafeString.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvPlayer.h"

namespace {
// the command cache of the layout
const u32 CMD_CACHE_SIZE = 0x3700;
// the layer of the window
const u8 LAYOUT_LAYER = 159;
// the cursor id of the controls
const s32 CURSOR_TIMER = 11;
// the number of villagers / players of a town
const u32 VILLAGER_NUM = 10;
const u32 TOWN_PLAYER_NUM = 4;
// the index of a player that is not of this town
const u32 NO_PLAYER = 8;

// (inline) two towns are the same
inline bool IsSameTown(const SvTownId& a, const SvTownId& b)
{
    return a.tid == b.tid && a.region == b.region && std::memcmp(a.dataTownName, b.dataTownName, 18) == 0;
}
} // namespace

// 0x008461A4
const AddressSelectWindow::Info AddressSelectWindow::s_StateInfos[5] = {
    {"待機", &AddressSelectWindow::Trans_Wait, &AddressSelectWindow::State_Wait},
    {"Select In", &AddressSelectWindow::Trans_SelectIn, &AddressSelectWindow::State_SelectIn},
    {"Select Out", &AddressSelectWindow::Trans_SelectOut, &AddressSelectWindow::State_SelectOut},
    {"選択待ち", &AddressSelectWindow::Trans_Select, &AddressSelectWindow::State_Select},
    {"選択終了", &AddressSelectWindow::Trans_End, &AddressSelectWindow::State_End},
};

// 0x00846194
const SeID AddressSelectWindow::s_ArrowSeOk[2] = {SE_SYS_PAGE_DEC_S, SE_SYS_PAGE_INC_S};
// 0x0094F38C
const char* AddressSelectWindow::s_ArrowPanes[2] = {"P_btnL_00", "P_btnR_00"};
// 0x0094F394
const char* AddressSelectWindow::s_ArrowButtons[2] = {"B_btnL_00", "B_btnR_00"};
// 0x0094F39C
const char* AddressSelectWindow::s_ArrowGroups[2] = {"G_btnL_00", "G_btnR_00"};
// 0x0094F3A4
const char* AddressSelectWindow::s_RowGroups[ROW_NUM] = {"G_msg_00", "G_msg_01", "G_msg_02", "G_msg_03", "G_msg_04"};
// 0x00950DA0
s32 AddressSelectWindow::s_SelectedEntry = ENTRY_NONE;

// (inline) the off animation of an arrow and its button
inline void AddressSelectWindow::SetArrow(s32 index, f32 frame, bool active)
{
    ssys::ma::lyt::Animation* anim = &m_ArrowAnims[index];
    nw::lyt::Group* group = m_Layout.FindGroup(s_ArrowGroups[index]);
    m_Layout.BindAnimation(anim, group, false);
    anim->SetFrame(frame);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(anim, group, false);
    m_ArrowNodes[index].m_IsActive = active;
}

// 0x002ECE2C (name is ours)
void AddressSelectWindow::ChangePage()
{
    const s32 index = m_Arrows.GetPressedIndex();
    if (index < 0) {
        return;
    }
    if (index > 0) {
        m_Page++;
    } else {
        m_Page--;
    }
    if (m_Page == 0) {
        SetArrow(0, 1.0f, false);
        SetArrow(1, 0.0f, true);
    } else if (m_Page == m_LastPage) {
        SetArrow(0, 0.0f, true);
        SetArrow(1, 1.0f, false);
    } else {
        SetArrow(0, 0.0f, true);
        SetArrow(1, 0.0f, true);
    }
    m_Nodes[m_Cursor].Select(false, false);
    m_First = m_Page * ROW_NUM;
    for (s32 i = m_Cursor; i > -1; i--) {
        if (m_Entries[m_First + i] >= 0) {
            m_Cursor = i;
            m_Unknown0xD00 = -1;
            break;
        }
    }
    m_Choice.SelectNode(m_Cursor, true);
    m_Arrows.UnselectActive();
    m_Arrows.Reset();
    Refresh();
    SoundMgr::PlaySound(SE_SYS_PAGE_CHANGE, 0.0f);
}

// 0x002ED1A4 (name is ours)
void AddressSelectWindow::BuildEntries()
{
    SvPlayer* me = PlayerGetOwnSvPlayer();
    SvGardenData* garden = &GetGardenPlus()->data;
    SvPlayerData* players = &garden->players;
    const u32 playerNum = players->CountValid();
    m_Count = 0;
    u32 self = NO_PLAYER;
    if (IsSameTown(garden->townData.townData1, me->playerInfo.townData)) {
        self = players->GetIndex(me);
    }
    for (u32 i = 0; i < TOWN_PLAYER_NUM; i++) {
        SvPlayer* player = netgame::Func3038EC(static_cast<u8>(i));
        if (player != NULL && player->playerInfo.IsValid()) {
            if (i == self) {
                // the player itself is the last one of the players
                m_Entries[playerNum - 1] = ENTRY_FUTURE_SELF;
            } else {
                m_Entries[m_Count] = i + ENTRY_PLAYER;
                m_Count++;
            }
        }
    }
    m_Count = playerNum;
    SvNpc* npcs = garden->npcData.villagers.npcs;
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
        SvNpc* npc = static_cast<SvNpc*>(event::Func300928(npcs, i));
        if (npc != NULL && npc->npc.Func302050()) {
            const SvNpcHomeHistory* memory = Func309D90(npc, &me->playerInfo);
            if (memory != NULL && memory->unk_0xBC_7 != 0) {
                m_Entries[m_Count] = i + ENTRY_VILLAGER;
                m_Count++;
            }
        }
    }
    m_Entries[m_Count] = ENTRY_CANCEL;
    m_Count++;
    for (s32 i = 0; i < static_cast<s32>(ENTRY_NUM) - m_Count; i++) {
        m_Entries[m_Count + i] = ENTRY_NONE;
    }
    for (s32 i = 0; i < static_cast<s32>(ROW_NUM); i++) {
        g_FormatBuffer.format("%s_%02d", "T_slct_cntnt", i);
        m_pTextBoxes[i] = m_Layout.FindTextBox(g_FormatBuffer.getCString());
        m_pRenders[i]->SetTextBoxes(m_pTextBoxes[i], NULL);
        m_pRenders[i]->m_Main.m_IsEndAtLineFeed = true;
    }
    m_pTitleBox = m_Layout.FindTextBox("T_msg");
    m_pTitleRender->SetTextBoxes(m_pTitleBox, NULL);
    m_pTitleRender->m_Main.m_IsEndAtLineFeed = true;
    script::WordFix<32> word;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_TITLE_SELECT_RECIPIENT, 0);
    script::UiMgr::s_pInstance->End(NULL);
    m_pTitleRender->SetText(&word);
    m_pTitleRender->CommitText();
    m_Page = 0;
    if (m_Count > static_cast<s32>(ROW_NUM)) {
        m_LastPage = (m_Count - 1) / static_cast<s32>(ROW_NUM);
        SetArrow(0, 1.0f, false);
        SetArrow(1, 0.0f, true);
    } else {
        m_LastPage = 0;
        SetArrow(0, 1.0f, false);
        SetFlagVisible(m_Layout.FindPane(s_ArrowPanes[0]), false);
        SetArrow(1, 1.0f, false);
        SetFlagVisible(m_Layout.FindPane(s_ArrowPanes[1]), false);
    }
}

// 0x002ED7F0 (name is ours)
void AddressSelectWindow::Refresh()
{
    m_IsCancelShown = false;
    s32 shown;
    if (m_First + static_cast<s32>(ROW_NUM) > m_Count) {
        shown = m_Count - m_First;
    } else {
        shown = ROW_NUM;
    }
    for (s32 i = 0; i < static_cast<s32>(ROW_NUM); i++) {
        ButtonActionNode& node = m_Nodes[i];
        node.m_Input = 0;
        if (i < shown) {
            const s32 entry = m_Entries[m_First + i];
            if (entry == ENTRY_FUTURE_SELF) {
                script::WordFix<21> word;
                script::UiMgr::s_pInstance->Begin(NULL);
                script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_FUTURE_SELF, 0);
                script::UiMgr::s_pInstance->End(NULL);
                m_pRenders[i]->SetText(&word);
                node.m_SeOk = m_IsChangeAddressee == 1 ? SE_SYS_WIN_LETTER_DECIDE_ADDRESS : SE_SYS_WIN_SELECT_ITEM_DECIDE;
                node.m_OkSoundEnabled = true;
            } else if (entry < ENTRY_VILLAGER) {
                script::WordFix<9> word;
                Func56DDD4(&word, static_cast<PlayerSaveNumber>(static_cast<u8>(entry - ENTRY_PLAYER)));
                m_pRenders[i]->SetText(&word);
                node.m_SeOk = m_IsChangeAddressee == 1 ? SE_SYS_WIN_LETTER_DECIDE_ADDRESS : SE_SYS_WIN_SELECT_ITEM_DECIDE;
                node.m_OkSoundEnabled = true;
            } else if (entry < ENTRY_CANCEL) {
                SvGardenPlus* plus = GetGardenPlus();
                const void* npc = event::Func300928(plus->data.npcData.villagers.npcs, entry - ENTRY_VILLAGER);
                script::WordFix<9> word;
                Func56E310(&word, npc);
                m_pRenders[i]->SetText(&word);
                node.m_SeOk = m_IsChangeAddressee == 1 ? SE_SYS_WIN_LETTER_DECIDE_ADDRESS : SE_SYS_WIN_SELECT_ITEM_DECIDE;
                node.m_OkSoundEnabled = true;
            } else {
                script::WordFix<11> word;
                script::UiMgr::s_pInstance->Begin(NULL);
                script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_QUIT, 0);
                script::UiMgr::s_pInstance->End(NULL);
                m_pRenders[i]->SetText(&word);
                node.m_SeOk = SE_SYS_CANCEL;
                node.m_OkSoundEnabled = true;
                node.m_Input = BsMenuMgr::INPUT_B;
                m_IsCancelShown = true;
            }
            g_FormatBuffer.format("%s_%02d", "N_slct_cntnt", i);
            SetFlagVisible(m_Layout.FindPane(g_FormatBuffer.getCString()), true);
            const f32 width = m_pRenders[i]->MeasureWidth();
            m_pTextBoxes[i]->m_Size.width = width;
            g_FormatBuffer.format("%s_%02d", "P_undrLine", i);
            m_Layout.FindPane(g_FormatBuffer.getCString())->m_Size.width = width;
            node.m_IsActive = true;
        } else {
            g_FormatBuffer.format("%s_%02d", "N_slct_cntnt", i);
            SetFlagVisible(m_Layout.FindPane(g_FormatBuffer.getCString()), false);
            node.m_IsActive = false;
        }
        m_pRenders[i]->CommitText();
    }
    BsMenuMgr::Get()->m_HandMode = 1;
}

// 0x002EDD24 待機
void AddressSelectWindow::State_Wait()
{
    // empty (in the original too)
}

// 0x002EDD28 待機
void AddressSelectWindow::Trans_Wait()
{
    // empty (in the original too)
}

// 0x002EDD2C (name is ours)
void AddressSelectWindow::UpdateCursor()
{
    if (m_ShownCursor != m_Cursor) {
        g_FormatBuffer.format("%s_%02d", "N_slct_cntnt", m_Cursor);
        nw::lyt::Pane* row = m_Layout.FindPane(g_FormatBuffer.getCString());
        m_pCursorPane->m_Translate.y = row->m_Translate.y;
        nw::ut::ClearBits(&m_pCursorPane->m_Flag, nw::lyt::Pane::FLAG_MTX_CONDITION_MASK);
        m_ShownCursor = m_Cursor;
    }
}

// 0x002EDDA8 Select In
void AddressSelectWindow::State_SelectIn()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_W_slct"), false);
        Change(&AddressSelectWindow::State_Select);
        return;
    }
    m_InAnim.IncreaseFrame();
}

// 0x002EDE14 Select In
void AddressSelectWindow::Trans_SelectIn()
{
    m_Choice.UnselectActive();
    m_Choice.Reset();
    m_Arrows.UnselectActive();
    m_Arrows.Reset();
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_W_slct"), false);
    m_InAnim.SetFrame(0.0f);
    m_IsOpen = true;
    SoundMgr::PlaySound(SE_SYS_WIN_SELECT_ITEM_OPEN, 0.0f);
}

// 0x002EDEB4 選択終了
void AddressSelectWindow::State_End()
{
    // empty (in the original too)
}

// 0x002EDEB8 Select Out
void AddressSelectWindow::State_SelectOut()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("G_W_slct"), false);
        m_IsOpen = false;
        Change(&AddressSelectWindow::State_End);
        return;
    }
    m_OutAnim.IncreaseFrame();
}

// 0x002EDF2C 選択終了
void AddressSelectWindow::Trans_End()
{
    // empty (in the original too)
}

// 0x002EDF30 Select Out
void AddressSelectWindow::Trans_SelectOut()
{
    m_Choice.m_Flags |= ButtonActionControl::DISABLED;
    m_Arrows.m_Flags |= ButtonActionControl::DISABLED;
    m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("G_W_slct"), false);
    m_OutAnim.SetFrame(0.0f);
}

// 0x002EDF94 選択待ち
void AddressSelectWindow::State_Select()
{
    bool isBusy = false;
    if (m_Choice.IsSelectOkDone()) {
        m_Cursor = m_Choice.GetPressedIndex();
        isBusy = true;
        const s32 entry = m_Entries[m_First + m_Cursor];
        if (entry != ENTRY_CANCEL) {
            s_SelectedEntry = entry;
        } else {
            m_IsCanceled = true;
        }
        Change(&AddressSelectWindow::State_SelectOut);
    } else if (!m_Choice.IsSelectOkDone() && !m_Choice.IsSelectOkOngoing() &&
               m_Arrows.IsSelectOkDone()) {
        ChangePage();
    } else {
        if (m_Choice.IsSelectOkDone() || m_Choice.IsSelectOkOngoing()) {
            m_Arrows.m_Flags |= ButtonActionControl::DISABLED;
            isBusy = true;
        }
        const s32 selected = m_Choice.GetSelectedIndex();
        if (selected >= 0) {
            m_Cursor = selected;
        } else {
            m_Choice.SelectNode(m_Cursor, true);
            BsMenuMgr::Get()->m_HandMode = 1;
        }
        if (!isBusy && !m_IsCancelShown && BsMenuMgr::IsCancelPressed()) {
            SoundMgr::PlaySound(SE_SYS_CANCEL, 0.0f);
            m_IsCanceled = true;
            Change(&AddressSelectWindow::State_SelectOut);
            return;
        }
    }
    bool isTouchOutside = false;
    if (Controller::IsTrig(Controller::TOUCH)) {
        BsMenuMgr::Get()->m_HandMode = 0;
        const nn::math::VEC2 screen(g_TouchState.lastX, g_TouchState.lastY);
        nn::math::VEC2 pos;
        m_Layout.ScreenToLayout(screen, &pos);
        if (!nw::lyt::IsContain(m_Layout.FindPane("W_slct_00"), pos)) {
            isTouchOutside = true;
        }
    }
    if (isTouchOutside && !isBusy) {
        SoundMgr::PlaySound(SE_SYS_WIN_SELECT_ITEM_CLOSE, 0.0f);
        m_IsCanceled = true;
        SetFlagVisible(m_pCursorPane, false);
        Change(&AddressSelectWindow::State_SelectOut);
    }
}

// 0x002ED7B8 (name is ours)
void AddressSelectWindow::Open(nw::lyt::Pane* parent)
{
    if (!m_IsOpen) {
        m_pParentPane = parent;
        Refresh();
        Change(&AddressSelectWindow::State_SelectIn);
    }
}

// 0x002EE20C 選択待ち
void AddressSelectWindow::Trans_Select()
{
    BsMenuMgr::s_pInstance->m_HandGrabTimer = CURSOR_TIMER;
    m_Choice.m_Flags &= ~ButtonActionControl::DISABLED;
    m_Arrows.m_Flags &= ~ButtonActionControl::DISABLED;
    m_Nodes[m_Cursor].Select(true, false);
    m_Choice.SelectByIndex(m_Cursor);
}

// 0x002EE27C (name is ours)
void AddressSelectWindow::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
}

// 0x002EE298 (name is ours)
bool AddressSelectWindow::IsClosed() const
{
    return IsState(&AddressSelectWindow::State_End);
}

// 0x002EE2E8 (name is ours)
bool AddressSelectWindow::Setup()
{
    if (!m_IsRead) {
        return false;
    }
    if (m_pReader == NULL) {
        m_pReader = &m_Reader;
    }
    m_pReader->GetResourceAccessorVRAM()->RegistFont(
        font::Mgr::s_pInstance->GetFontName(font::GARDEN_MSG_16)->getCString(),
        font::Mgr::s_pInstance->GetFont(font::GARDEN_MSG_16));
    m_Layout.SetArcResAccReader(m_pReader);
    m_Layout.Build("itm_slct_ltr.bclyt", NULL, CMD_CACHE_SIZE);
    m_Layout.SetLayer(LAYOUT_LAYER);
    {
        const ButtonActionControl::Description desc = {
            m_pReader,
            &m_Layout,
            static_cast<nw::lyt::Bounding*>(m_Layout.FindPane("W_slct_00")),
            "itm_slct_ltr_touch.bclan",
            "itm_slct_ltr_select.bclan",
            "itm_slct_ltr_touch_ok.bclan",
            "itm_slct_ltr_select_ok.bclan",
            CURSOR_TIMER,
            NULL,
        };
        m_Choice.Initialize(desc, NULL);
    }
    for (s32 i = 0; i < static_cast<s32>(ROW_NUM); i++) {
        ButtonActionNode::Info info;
        g_FormatBuffer.format("%s_%02d", "B_cntnts", i);
        info.pane = m_Layout.FindPane(g_FormatBuffer.getCString());
        info.group = m_Layout.FindGroup(s_RowGroups[i]);
        info.pos.x = 0.0f;
        info.pos.y = 0.0f;
        info.input = 0;
        info.index = i;
        info.cursorCallback = NULL;
        m_Nodes[i].Initialize(info);
        m_Choice.AddNode(&m_Nodes[i], true);
    }
    m_pTitleRender = new (std::nothrow) script::RenderGarden(32);
    m_Cursor = 0;
    m_Choice.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR_PERMANENT |
                        ButtonActionControl::ENABLE_NODE_SHORTCUT;
    m_Choice.InitializeCursor(true);
    m_Choice.SetCursor(true);
    m_Choice.m_Flags = ((m_Choice.m_Flags | ButtonActionControl::FLAG_100) & ~ButtonActionControl::FLAG_80) |
                       ButtonActionControl::DISABLED;
    {
        const ButtonActionControl::Description desc = {
            m_pReader,
            &m_Layout,
            NULL,
            "itm_slct_ltr_touch.bclan",
            "itm_slct_ltr_select.bclan",
            "itm_slct_ltr_btn_touch_ok.bclan",
            "itm_slct_ltr_btn_select_ok.bclan",
            CURSOR_TIMER,
            NULL,
        };
        m_Arrows.Initialize(desc, NULL);
    }
    for (s32 i = 0; i < 2; i++) {
        ButtonActionNode::Info info;
        info.pane = m_Layout.FindPane(s_ArrowButtons[i]);
        info.group = m_Layout.FindGroup(s_ArrowGroups[i]);
        info.pos.x = 0.0f;
        info.pos.y = 0.0f;
        info.input = 0;
        info.index = i;
        info.cursorCallback = NULL;
        m_ArrowNodes[i].Initialize(info);
        m_Arrows.AddNode(&m_ArrowNodes[i], true);
        m_ArrowNodes[i].m_Se = SE_SYS_BTN_ACTIVE_S;
        m_ArrowNodes[i].m_SoundEnabled = true;
        m_ArrowNodes[i].m_SoundMode = true;
        m_ArrowNodes[i].m_SeOk = s_ArrowSeOk[i];
        m_ArrowNodes[i].m_OkSoundEnabled = true;
    }
    m_Arrows.m_Flags2 = ButtonActionControl::ENABLE_TOUCH;
    m_Arrows.m_Flags |= ButtonActionControl::DISABLED;
    m_InAnim.Initialize("itm_slct_ltr_in.bclan", m_pReader);
    m_OutAnim.Initialize("itm_slct_ltr_out.bclan", m_pReader);
    m_KindAnim.Initialize("itm_slct_ltr_kind.bclan", m_pReader);
    m_ArrowAnims[0].Initialize("itm_slct_ltr_ng.bclan", m_pReader);
    m_ArrowAnims[1].Initialize("itm_slct_ltr_ng.bclan", m_pReader);
    nw::lyt::Group* group = m_Layout.FindGroup("G_W_slct");
    m_Layout.BindAnimation(&m_InAnim, group, false);
    m_InAnim.SetFrame(0.0f);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_InAnim, group, false);
    BuildEntries();
    m_pCursorPane = m_Layout.FindPane("N_slct_00");
    // the window has one to five rows
    u32 rows = m_Count - 2;
    if (rows > 4) {
        rows = 4;
    }
    group = m_Layout.FindGroup("G_win_00");
    m_Layout.BindAnimation(&m_KindAnim, group, false);
    m_KindAnim.SetFrame(static_cast<f32>(rows));
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_KindAnim, group, false);
    m_IsOpen = false;
    m_Unknown0xD00 = -1;
    m_First = 0;
    m_HandMode = BsMenuMgr::Get()->m_HandMode;
    Start("AddressSelectWindow", s_StateInfos, 5);
    return true;
}

// 0x002EE974 (name is ours)
bool AddressSelectWindow::Finalize()
{
    if (m_IsRead == 1) {
        m_Reader.Clear();
    }
    m_Layout.UnbindAllAnimation();
    for (s32 i = 0; i < static_cast<s32>(ROW_NUM); i++) {
        m_pRenders[i]->Clear();
        delete m_pRenders[i];
        m_pRenders[i] = NULL;
    }
    m_pTitleRender->Clear();
    delete m_pTitleRender;
    m_pTitleRender = NULL;
    if (m_IsCanceled == 1 || m_IsChangeAddressee == 1) {
        if (m_HandMode == 1) {
            BsMenuMgr::Get()->m_HandMode = 1;
            BsMenuMgr::Get()->m_pBsHandCursor->Enable();
        } else {
            BsMenuMgr::Get()->m_HandMode = 0;
        }
    }
    return true;
}

// 0x002EEA6C (name is ours)
void AddressSelectWindow::Update()
{
    m_Choice.Update();
    if (m_Count > static_cast<s32>(ROW_NUM)) {
        m_Arrows.Update();
    }
    Call();
    UpdateCursor();
    m_Layout.Animate();
}

// 0x002EEB30 (name is ours)
bool AddressSelectWindow::ReadArchive()
{
    const bool isRead = m_Reader.ReadArc("Layout/ItemWin/itm_slct_win.arc");
    if (isRead) {
        m_IsRead = true;
    }
    return isRead;
}

// 0x002EEB74 (name after the RTTI)
AddressSelectWindow::AddressSelectWindow()
    : m_pReader(NULL), m_pParentPane(NULL), m_pCursorPane(NULL), m_pTitleBox(NULL), m_pTitleRender(NULL),
      m_IsRead(false), m_IsOpen(false), m_IsCanceled(false), m_IsChangeAddressee(false), m_IsCancelShown(false),
      m_HandMode(0), m_Unknown0xCEC(0), m_First(0), m_Count(0), m_Cursor(0), m_ShownCursor(0), m_Unknown0xD00(0),
      m_Page(0), m_LastPage(0)
{
    for (s32 i = 0; i < static_cast<s32>(ROW_NUM); i++) {
        m_pRenders[i] = new (std::nothrow) script::RenderGarden(21);
        m_pTextBoxes[i] = NULL;
    }
}

// 0x002EED78 slot 0x00
// 0x002EECC4 (deleting dtor)
AddressSelectWindow::~AddressSelectWindow()
{
    // (only the members are destroyed)
}
