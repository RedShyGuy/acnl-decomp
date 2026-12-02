#include "Bs/dBsMenuBook.h"

#include "Audio/bgm/dBgmTrackMixer.h"
#include "Bs/dBsMenuBg.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "font/dMgr.h"
#include "Item/item_Api.h"
#include "nn/math/math_ARMv6.h"
#include "nw/lyt/lyt_Pane.h"
#include "Other/dCatalogList.h"
#include "Other/dController.h"
#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvPlayer.h"

namespace {
// the command cache sizes and the layer of the layouts
const u32 BASE_CMD_CACHE_SIZE = 0x2000;
const u32 ICON_CMD_CACHE_SIZE = 0x2000;
const u8 LAYOUT_LAYER = 132;
// the frames of the hand cursor of the tabs and the offset of the cursor
const s32 TAB_CURSOR_TIMER = 7;
const f32 CURSOR_OFFSET_Y = -60.0f;
// the visible columns of the scroll bar
const s32 VISIBLE_COLUMNS = 8;

// the button looks pressed
DECOMP_ALWAYS_INLINE void ShowPressed(ButtonActionNode& node)
{
    node.m_IsPressed = true;
    node.Animate(node.m_TouchOk, node.m_IsPressed);
    node.Animate(node.m_SelectOk, node.m_IsPressed);
}
} // namespace

// 0x00849528
const BsMenuBook::Info BsMenuBook::s_StateInfos[8] = {
    {"In", &BsMenuBook::Trans_In, &BsMenuBook::State_In},
    {"Neutral", &BsMenuBook::Trans_Neutral, &BsMenuBook::State_Neutral},
    {"Out", &BsMenuBook::Trans_Out, &BsMenuBook::State_Out},
    {"PlaySelectAnime", &BsMenuBook::Trans_PlaySelectAnime, &BsMenuBook::State_PlaySelectAnime},
    {"ExplainWindowIn", &BsMenuBook::Trans_ExplainWindowIn, &BsMenuBook::State_ExplainWindowIn},
    {"IconFadeIn", &BsMenuBook::Trans_IconFadeIn, &BsMenuBook::State_IconFadeIn},
    {"IconFadeOut", &BsMenuBook::Trans_IconFadeOut, &BsMenuBook::State_IconFadeOut},
    {"Idle", &BsMenuBook::Trans_Idle, &BsMenuBook::State_Idle},
};

// 0x007EC1B8
template oml::framework::Process* oml::framework::Process::Create<BsMenuBook>();

// 0x00190FDC (name is ours)
void BsMenuBook::UpdateIconSelection()
{
    if (m_TabControl.IsSelectOkDone() || m_TabControl.IsSelectOkOngoing()) {
        return;
    }
    if (m_SelectedIcon != -1) {
        m_Icons[m_SelectedIcon].Update();
        if (!m_Icons[m_SelectedIcon].m_Control.IsSelectOkDone()) {
            return;
        }
        BookIconBase& icon = m_Icons[m_SelectedIcon];
        icon.m_Control.UnselectCurrent();
        icon.m_Control.Reset();
        // the chosen icon stays pressed, the one of the item shown before is released
        icon.m_Button.m_IsActive = false;
        ShowPressed(icon.m_Button);
        const s32 shown = m_SelectedIndex - m_ScrollBar.m_Scroll * ROW_NUM;
        if (static_cast<u32>(shown) < ICON_NUM) {
            m_Icons[shown].m_Button.m_IsActive = true;
            m_Icons[shown].m_Button.Select(false);
        }
        const s32 index = m_SelectedIcon + m_ScrollBar.m_Scroll * ROW_NUM;
        if (m_SelectedIndex != index) {
            m_SelectedIndex = index;
            Change(&BsMenuBook::State_PlaySelectAnime);
        }
        return;
    }
    for (s32 i = FIRST_VISIBLE_ICON; i < LAST_VISIBLE_ICON; i++) {
        m_Icons[i].Update();
        if (m_Icons[i].m_Control.IsSelectOkDone() || m_Icons[i].m_Control.IsSelectOkOngoing()) {
            m_SelectedIcon = i;
            return;
        }
    }
}

// 0x00191254 (name is ours)
void BsMenuBook::UpdateIconPositions()
{
    for (s32 i = 0; i < ICON_NUM; i++) {
        nn::math::VEC3 pos(0.0f, 0.0f, 0.0f);
        nn::math::ARMv6::VEC3TransformAsm(&pos, &m_pPositions[i]->m_GlbMtx, &pos);
        m_Icons[i].m_pAllPane->SetTranslate(pos);
        m_Icons[i].m_Layout.Animate();
    }
}

// 0x001912E4 (name is ours)
void BsMenuBook::OnScrollCallback(void* container)
{
    static_cast<BsMenuBook*>(container)->UpdateIcons();
}

// 0x001912E8 (name is ours)
void BsMenuBook::UpdateIcons()
{
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return;
    }
    const SvPlayerUnlockedItems& unlocked = player->unlockedItems;
    if (m_pSelectPane->m_pParent != NULL) {
        m_pSelectPane->m_pParent->RemoveChild(m_pSelectPane);
    }
    s32 lasts[BookIconBase::KIND_NUM];
    s32 firsts[BookIconBase::KIND_NUM];
    lasts[BookIconBase::KIND_INSECT] = m_pRanges[BookIconBase::KIND_INSECT]->last;
    lasts[BookIconBase::KIND_FISH] = m_pRanges[BookIconBase::KIND_FISH]->last;
    lasts[BookIconBase::KIND_SEA_CREATURE] = m_pRanges[BookIconBase::KIND_SEA_CREATURE]->last;
    firsts[BookIconBase::KIND_INSECT] = m_pRanges[BookIconBase::KIND_INSECT]->first;
    firsts[BookIconBase::KIND_FISH] = m_pRanges[BookIconBase::KIND_FISH]->first;
    firsts[BookIconBase::KIND_SEA_CREATURE] = m_pRanges[BookIconBase::KIND_SEA_CREATURE]->first;
    const s32 start = m_ScrollBar.m_Scroll * ROW_NUM;
    s32 i = 0;
    if (start == 0) {
        // the column before the first one stays empty
        for (s32 j = 0; j < ROW_NUM; j++) {
            SetFlagVisible(m_Icons[j].m_pAllPane, false);
        }
        i = ROW_NUM;
    }
    for (; i < ICON_NUM; i++) {
        BookIconBase& icon = m_Icons[i];
        SetFlagVisible(icon.m_pAllPane, true);
        icon.m_Button.m_IsActive = true;
        icon.m_Button.Select(false);
        SetFlagVisible(icon.m_pIcon, false);
        SetFlagVisible(icon.m_pIconShadow, false);
        icon.m_Control.m_Flags |= ButtonActionControl::DISABLED;
        const s32 id = start + i - ROW_NUM + firsts[m_Kind];
        if (id > lasts[m_Kind]) {
            SetFlagVisible(icon.m_pAllPane, false);
            continue;
        }
        const SvFgName item(static_cast<SvFgName::ID>(id));
        if (unlocked.Func7711D4(item)) {
            SetFlagVisible(icon.m_pIcon, true);
            SetFlagVisible(icon.m_pIconShadow, true);
            icon.SetIcon(&m_IconReader, &item);
            icon.m_Control.m_Flags &= ~ButtonActionControl::DISABLED;
            if (i + start == m_SelectedIndex) {
                // the icon of the shown item
                icon.m_pAllPane->PrependChild(m_pSelectPane);
                icon.m_Button.m_IsActive = false;
                ShowPressed(icon.m_Button);
            }
        }
    }
}

// 0x00191564 (name is ours)
void BsMenuBook::SetKind(s8 kind)
{
    m_Kind = kind;
    for (s32 i = 0; i < ICON_NUM; i++) {
        m_Icons[i].SetKind(m_Kind);
    }
    if (m_pSelectPane->m_pParent != NULL) {
        m_pSelectPane->m_pParent->RemoveChild(m_pSelectPane);
    }
    m_BaseLayout.GetRootPane()->AppendChild(m_pSelectPane);
    m_BaseLayout.BindAnimation(&m_KindAnim, m_BaseLayout.FindGroup("G_slct_00"), false);
    switch (m_Kind) {
    case BookIconBase::KIND_INSECT:
        m_KindAnim.SetFrame(0.0f);
        break;
    case BookIconBase::KIND_FISH:
        m_KindAnim.SetFrame(1.0f);
        break;
    case BookIconBase::KIND_SEA_CREATURE:
        m_KindAnim.SetFrame(2.0f);
        break;
    }
    m_BaseLayout.Animate();
    m_BaseLayout.UnbindAnimation(&m_KindAnim, m_BaseLayout.FindGroup("G_slct_00"), false);
    m_SelectedIndex = -1;
    SetFlagVisible(m_pSelectPane, false);
    switch (m_Kind) {
    case BookIconBase::KIND_INSECT:
        m_ScrollBar.SetItemNum(m_ColumnNums[BookIconBase::KIND_INSECT], false);
        break;
    case BookIconBase::KIND_FISH:
        m_ScrollBar.SetItemNum(m_ColumnNums[BookIconBase::KIND_FISH], false);
        break;
    case BookIconBase::KIND_SEA_CREATURE:
        m_ScrollBar.SetItemNum(m_ColumnNums[BookIconBase::KIND_SEA_CREATURE], false);
        break;
    }
}

// 0x00191720 Idle
void BsMenuBook::State_Idle()
{
    // empty (in the original too)
}

// 0x00191724 Idle
void BsMenuBook::Trans_Idle()
{
    // empty (in the original too)
}

// 0x00191728 (name is ours)
void BsMenuBook::UpdateTabKeys()
{
    if (Controller::IsHold(Controller::TOUCH)) {
        return;
    }
    if (m_ScrollBar.m_IsDragging == true) {
        return;
    }
    if (m_SelectedIcon != -1) {
        return;
    }
    if (m_TabControl.IsSelectOkDone() || m_TabControl.IsSelectOkOngoing()) {
        return;
    }
    if (BsMenuMgr::s_pInstance->IsPressed(BsMenuMgr::INPUT_DPAD_RIGHT)) {
        switch (m_Kind) {
        case BookIconBase::KIND_INSECT:
            m_NewKind = BookIconBase::KIND_FISH;
            break;
        case BookIconBase::KIND_FISH:
            m_NewKind = BookIconBase::KIND_SEA_CREATURE;
            break;
        case BookIconBase::KIND_SEA_CREATURE:
            m_NewKind = BookIconBase::KIND_INSECT;
            break;
        }
    } else if (BsMenuMgr::s_pInstance->IsPressed(BsMenuMgr::INPUT_DPAD_LEFT)) {
        switch (m_Kind) {
        case BookIconBase::KIND_SEA_CREATURE:
            m_NewKind = BookIconBase::KIND_FISH;
            break;
        case BookIconBase::KIND_FISH:
            m_NewKind = BookIconBase::KIND_INSECT;
            break;
        case BookIconBase::KIND_INSECT:
            m_NewKind = BookIconBase::KIND_SEA_CREATURE;
            break;
        }
    }
    if (m_Kind == m_NewKind) {
        return;
    }
    m_TabControl.UnselectCurrent();
    SoundMgr::PlaySound(SE_SYS_BOOK_TAB_SELECTED, m_TabPans[m_NewKind]);
    m_Tabs[m_Kind].Select(false);
    m_Tabs[m_Kind].m_IsActive = true;
    ShowPressed(m_Tabs[m_NewKind]);
    m_Tabs[m_NewKind].m_IsActive = false;
    Change(&BsMenuBook::State_IconFadeOut);
}

// 0x00191920 (name is ours)
void BsMenuBook::SetupScrollBar()
{
    for (s32 i = 0; i < ICON_NUM; i++) {
        m_ContentNodes[i].m_pPane = m_Icons[i].m_pAllPane;
        m_ContentNodes[i].m_BasePosition = m_Icons[i].m_pAllPane->m_Translate;
        m_ScrollBar.AddContent(&m_ContentNodes[i]);
    }
    ScrollBarDescription desc = {ScrollBarSize::LARGE, 0.0f, VISIBLE_COLUMNS, 0, 0, OnScrollCallback, NULL};
    // one step is the distance of two columns
    desc.scrollSpace = m_Icons[ROW_NUM].m_pAllPane->m_Translate.x - m_Icons[0].m_pAllPane->m_Translate.x;
    desc.scrollSteps2 = m_ColumnNums[BookIconBase::KIND_INSECT];
    desc.unk0 = m_ColumnNums[BookIconBase::KIND_INSECT];
    m_ScrollBar.Initialize(static_cast<ScrollBarDescription&&>(desc), false);
    m_ScrollBar.SetParent(m_BaseLayout.FindPane("N_scrl_pos_00"));
    m_ScrollBar.m_IsPadEnabled = false;
}

// 0x00191A38 Neutral
void BsMenuBook::State_Neutral()
{
    if ((BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) != 0) {
        Change(&BsMenuBook::State_Out);
        return;
    }
    if (m_SelectedIcon != -1 || m_TabControl.IsSelectOkDone() || m_TabControl.IsSelectOkOngoing()) {
        m_ScrollBar.SetFrozen(true);
    } else {
        m_ScrollBar.SetFrozen(false);
    }
    UpdateIconSelection();
    UpdateTabs();
    UpdateTabKeys();
}

// 0x00191B04 Neutral
void BsMenuBook::Trans_Neutral()
{
    m_TabControl.m_Flags &= ~ButtonActionControl::DISABLED;
    m_ScrollBar.SetFrozen(false);
    m_TabControl.Reset();
    for (s32 i = FIRST_VISIBLE_ICON; i < ICON_NUM; i++) {
        m_Icons[i].m_Control.UnselectCurrent();
        m_Icons[i].m_Control.Reset();
        m_Icons[i].ChangeInline(&BookIconBase::State_Neutral);
    }
    m_SelectedIcon = -1;
}

// 0x00191CA8 (name is ours)
void BsMenuBook::SetupTabs()
{
    ButtonActionControl::Description desc = {
        NULL,
        NULL,
        NULL,
        "m_book_base_touch.bclan",
        "m_book_base_select.bclan",
        "m_book_base_touch_ok.bclan",
        "m_book_base_select_ok.bclan",
        TAB_CURSOR_TIMER,
        NULL,
    };
    desc.resAcc = &m_Reader;
    desc.layout = &m_BaseLayout;
    m_TabControl.Initialize(desc, NULL);
    m_TabControl.m_Flags |= ButtonActionControl::ENABLE_BUTTON_SHORTCUT;
    ButtonActionNode::Info info = {NULL, NULL, nn::math::VEC2(0.0f, CURSOR_OFFSET_Y), 0, 0, NULL};
    const char* paneNames[BookIconBase::KIND_NUM] = {"B_bug_tab_00", "B_fish_tab_00", "B_sea_tab_00"};
    const char* groupNames[BookIconBase::KIND_NUM] = {"G_bug_00", "G_fish_00", "G_sea_00"};
    for (s32 i = 0; i < BookIconBase::KIND_NUM; i++) {
        info.pane = m_BaseLayout.FindPane(paneNames[i]);
        info.group = m_BaseLayout.FindGroup(groupNames[i]);
        info.index = i;
        info.input = 0;
        m_Tabs[i].Initialize(info);
        m_TabControl.AddNode(&m_Tabs[i], true);
        m_Tabs[i].m_SeOk = SE_SYS_BOOK_TAB_SELECTED;
        m_Tabs[i].m_OkSoundEnabled = true;
        m_Tabs[i].m_Se = SE_SYS_BOOK_TAB_ACTIVE;
        m_Tabs[i].m_SoundEnabled = true;
        m_Tabs[i].m_SoundMode = true;
        m_TabPans[i] = GetPaneSoundPan(info.pane);
    }
    m_TabControl.SetCursor(false);
    m_TabControl.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;
}

// 0x00191E4C In
void BsMenuBook::State_In()
{
    if (m_BaseInAnim.IsDone()) {
        m_BaseLayout.UnbindAnimation(&m_BaseInAnim, m_BaseLayout.FindGroup("G_inout"), false);
        BsMenuTab::s_Flags |= BsMenuTab::MENU_IN_DONE;
        Change(&BsMenuBook::State_Neutral);
        return;
    }
    m_BaseInAnim.IncreaseFrame();
    m_BaseLayout.Animate();
    UpdateIconPositions();
}

// 0x00191EEC In
void BsMenuBook::Trans_In()
{
    BsMenuTab::s_Flags = (BsMenuTab::s_Flags & ~BsMenuTab::MENU_IN_DONE) | BsMenuTab::MENU_IN;
    m_BaseLayout.BindAnimation(&m_BaseInAnim, m_BaseLayout.FindGroup("G_inout"), false);
    m_BaseInAnim.SetFrame(0.0f);
    m_TabControl.m_Flags |= ButtonActionControl::DISABLED;
    m_ScrollBar.SetFrozen(true);
}

// 0x00191F80 Out
void BsMenuBook::State_Out()
{
    if (m_BaseOutAnim.IsDone() && m_Content.GetState() != &ExplainBookContent::State_Out) {
        m_BaseLayout.UnbindAnimation(&m_BaseOutAnim, m_BaseLayout.FindGroup("G_inout"), false);
        BsMenuTab::s_Flags &= ~(BsMenuTab::MENU_IN | BsMenuTab::MENU_IN_DONE);
        StopSelf();
        return;
    }
    m_BaseOutAnim.IncreaseFrame();
    m_BaseLayout.Animate();
    UpdateIconPositions();
}

// 0x0019205C Out
void BsMenuBook::Trans_Out()
{
    BsMenuTab::s_Flags &= ~BsMenuTab::MENU_OUT;
    m_BaseLayout.BindAnimation(&m_BaseOutAnim, m_BaseLayout.FindGroup("G_inout"), false);
    m_BaseOutAnim.SetFrame(0.0f);
    m_TabControl.m_Flags |= ButtonActionControl::DISABLED;
    m_ScrollBar.SetFrozen(true);
    ButtonActionControl::DisableHandCursor();
    m_Content.Change(&ExplainBookContent::State_Out);
    if (m_IsMixAdded == true) {
        audio::bgm::GetTrackMixer()->RemoveMix(audio::bgm::TrackMixer::MIX_UNKNOWN_30);
        m_IsMixAdded = false;
    }
}

// 0x00192138 IconFadeIn
void BsMenuBook::State_IconFadeIn()
{
    s32 doneNum = 0;
    for (s32 i = 0; i < ICON_NUM; i++) {
        m_Icons[i].Update();
        if (m_Icons[i].GetState() != &BookIconBase::State_FadeIn &&
            m_Icons[i].GetState() != &BookIconBase::State_FadeOut) {
            doneNum++;
        }
    }
    if (doneNum == ICON_NUM) {
        Change(&BsMenuBook::State_Neutral);
    }
}

// 0x0019227C IconFadeIn
void BsMenuBook::Trans_IconFadeIn()
{
    const s32 pressed = m_TabControl.GetPressedIndex();
    if (pressed == BookIconBase::KIND_INSECT) {
        m_NewKind = BookIconBase::KIND_INSECT;
    } else if (pressed == BookIconBase::KIND_FISH) {
        m_NewKind = BookIconBase::KIND_FISH;
    } else if (pressed == BookIconBase::KIND_SEA_CREATURE) {
        m_NewKind = BookIconBase::KIND_SEA_CREATURE;
    }
    SetKind(m_NewKind);
    for (s32 i = 0; i < ICON_NUM; i++) {
        m_Icons[i].ChangeInline(&BookIconBase::State_FadeIn);
    }
}

// 0x00192410 IconFadeOut
void BsMenuBook::State_IconFadeOut()
{
    s32 doneNum = 0;
    for (s32 i = 0; i < ICON_NUM; i++) {
        m_Icons[i].Update();
        if (m_Icons[i].GetState() != &BookIconBase::State_FadeIn &&
            m_Icons[i].GetState() != &BookIconBase::State_FadeOut) {
            doneNum++;
        }
    }
    if (doneNum == ICON_NUM && m_Content.GetState() != &ExplainBookContent::State_Out) {
        Change(&BsMenuBook::State_IconFadeIn);
    }
}

// 0x00192594 IconFadeOut
void BsMenuBook::Trans_IconFadeOut()
{
    for (s32 i = 0; i < ICON_NUM; i++) {
        m_Icons[i].ChangeInline(&BookIconBase::State_FadeOut);
    }
    if (m_SelectedIndex != -1) {
        m_SelectedIndex = -1;
        SetFlagVisible(m_pSelectPane, false);
    }
    m_Content.Change(&ExplainBookContent::State_Out);
    if (m_SelectOkAnim.IsUnbound()) {
        m_BaseLayout.BindAnimation(&m_SelectOkAnim, m_BaseLayout.FindGroup("G_slct_00"), false);
    }
    m_SelectOkAnim.SetFrame(0.0f);
    m_BaseLayout.Animate();
    m_BaseLayout.UnbindAnimation(&m_SelectOkAnim, m_BaseLayout.FindGroup("G_slct_00"), false);
    SoundMgr::PlaySound(SE_SYS_BOOK_TAB_CHANGE, 0.0f);
}

// 0x001927B8 ExplainWindowIn
void BsMenuBook::State_ExplainWindowIn()
{
    if (m_Content.GetState() != &ExplainBookContent::State_In) {
        Change(&BsMenuBook::State_Neutral);
    }
}

// 0x00192818 PlaySelectAnime
void BsMenuBook::State_PlaySelectAnime()
{
    if (m_SelectOkAnim.IsDone()) {
        Change(&BsMenuBook::State_ExplainWindowIn);
        return;
    }
    m_SelectOkAnim.IncreaseFrame();
    m_BaseLayout.Animate();
}

// 0x00192868 ExplainWindowIn
void BsMenuBook::Trans_ExplainWindowIn()
{
    // the item of the chosen icon comes in (or fades in over the shown one)
    switch (m_Kind) {
    case BookIconBase::KIND_INSECT:
        m_Content.m_Item = SvFgName(static_cast<SvFgName::ID>(m_SelectedIndex + m_pRanges[BookIconBase::KIND_INSECT]->first - ROW_NUM));
        if (m_Content.m_IsShown) {
            m_Content.Change(&ExplainBookContent::State_FadeOut);
        } else {
            m_Content.Change(&ExplainBookContent::State_In);
        }
        break;
    case BookIconBase::KIND_FISH:
        m_Content.m_Item = SvFgName(static_cast<SvFgName::ID>(m_SelectedIndex + m_pRanges[BookIconBase::KIND_FISH]->first - ROW_NUM));
        if (m_Content.m_IsShown) {
            m_Content.Change(&ExplainBookContent::State_FadeOut);
        } else {
            m_Content.Change(&ExplainBookContent::State_In);
        }
        break;
    case BookIconBase::KIND_SEA_CREATURE:
        m_Content.m_Item =
            SvFgName(static_cast<SvFgName::ID>(m_SelectedIndex + m_pRanges[BookIconBase::KIND_SEA_CREATURE]->first - ROW_NUM));
        if (m_Content.m_IsShown) {
            m_Content.Change(&ExplainBookContent::State_FadeOut);
        } else {
            m_Content.Change(&ExplainBookContent::State_In);
        }
        break;
    }
    if (!m_IsMixAdded) {
        audio::bgm::GetTrackMixer()->AddMix(audio::bgm::TrackMixer::MIX_UNKNOWN_30);
        m_IsMixAdded = true;
    }
}

// 0x001929DC PlaySelectAnime
void BsMenuBook::Trans_PlaySelectAnime()
{
    if (m_SelectOkAnim.IsUnbound()) {
        m_BaseLayout.BindAnimation(&m_SelectOkAnim, m_BaseLayout.FindGroup("G_slct_00"), false);
    }
    m_SelectOkAnim.SetFrame(0.0f);
    if (m_pSelectPane->m_pParent != NULL) {
        m_pSelectPane->m_pParent->RemoveChild(m_pSelectPane);
    }
    SetFlagVisible(m_pSelectPane, true);
    BookIconBase& icon = m_Icons[m_SelectedIndex - m_ScrollBar.m_Scroll * ROW_NUM];
    icon.m_pAllPane->PrependChild(m_pSelectPane);
    icon.m_Layout.Animate();
}

// 0x00192AB4 slot 0x30
oml::framework::Result BsMenuBook::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_BaseLayout, true);
    for (s32 i = 0; i < ICON_NUM; i++) {
        if (m_Icons[i].m_pAllPane->IsVisible()) {
            ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Icons[i].m_Layout, true);
        }
    }
    if (m_Content.m_IsShown) {
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Content.m_Layout, false);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00192B48 slot 0x0C
oml::framework::Result BsMenuBook::Initialize()
{
    switch (m_InitStep) {
    case 0: {
        // the archives and the font
        if (!m_Reader.ReadArc("Layout/bookWin/m_book.arc")) {
            return oml::framework::RESULT_RETRY;
        }
        if (!m_IconReader.ReadArc("Layout/ItemWin/item_icon_tex.arc")) {
            return oml::framework::RESULT_RETRY;
        }
        font::Mgr* fonts = font::Mgr::s_pInstance;
        m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                        fonts->GetFont(font::GARDEN_MSG_16));
        break;
    }
    case 1:
        // the base layout
        m_BaseLayout.m_pArcReader = &m_Reader;
        m_BaseLayout.Build("m_book_base.bclyt", NULL, BASE_CMD_CACHE_SIZE);
        m_BaseLayout.m_Layer = LAYOUT_LAYER;
        m_BaseInAnim.Initialize("m_book_base_in.bclan", &m_Reader);
        m_BaseOutAnim.Initialize("m_book_base_out.bclan", &m_Reader);
        m_KindAnim.Initialize("m_book_base_kind.bclan", &m_Reader);
        m_SelectOkAnim.Initialize("m_book_base_select_ok.bclan", &m_Reader);
        break;
    case 2:
        // the icons (with the panes of the insects)
        for (s32 i = 0; i < ICON_NUM; i++) {
            BookIconBase& icon = m_Icons[i];
            icon.m_Layout.m_pArcReader = &m_Reader;
            icon.m_Layout.Build("m_book_icn.bclyt", NULL, ICON_CMD_CACHE_SIZE);
            icon.m_Layout.m_Layer = LAYOUT_LAYER;
            icon.m_FadeInAnim.Initialize("m_book_icn_fade_in.bclan", &m_Reader);
            icon.m_FadeOutAnim.Initialize("m_book_icn_fade_out.bclan", &m_Reader);
            icon.m_pKindPanes[BookIconBase::KIND_INSECT] = icon.m_Layout.FindPane("P__bug_00");
            icon.m_pKindGroups[BookIconBase::KIND_INSECT] = icon.m_Layout.FindGroup("G_bug00");
            icon.m_pKindPanes[BookIconBase::KIND_FISH] = icon.m_Layout.FindPane("P__fish_00");
            icon.m_pKindGroups[BookIconBase::KIND_FISH] = icon.m_Layout.FindGroup("G_fish_00");
            icon.m_pKindPanes[BookIconBase::KIND_SEA_CREATURE] = icon.m_Layout.FindPane("P_sea_00");
            icon.m_pKindGroups[BookIconBase::KIND_SEA_CREATURE] = icon.m_Layout.FindGroup("G_sea_00");
            icon.m_pIconPanes[BookIconBase::KIND_INSECT][0] = icon.m_Layout.FindPane("P_icnB_00");
            icon.m_pIconPanes[BookIconBase::KIND_FISH][0] = icon.m_Layout.FindPane("P_icnF_00");
            icon.m_pIconPanes[BookIconBase::KIND_SEA_CREATURE][0] = icon.m_Layout.FindPane("P_icnS_00");
            icon.m_pIconPanes[BookIconBase::KIND_INSECT][1] = icon.m_Layout.FindPane("P_icnB_sh_00");
            icon.m_pIconPanes[BookIconBase::KIND_FISH][1] = icon.m_Layout.FindPane("P_icnF_sh_00");
            icon.m_pIconPanes[BookIconBase::KIND_SEA_CREATURE][1] = icon.m_Layout.FindPane("P_icnS_sh_00");
            icon.m_pButtonPane = icon.m_Layout.FindPane("B_icn_00");
            icon.m_pAllPane = icon.m_Layout.FindPane("N_All");
            icon.SetupButton(&m_Reader);
            icon.m_pIcon = icon.m_pIconPanes[BookIconBase::KIND_INSECT][0];
            icon.m_pIconShadow = icon.m_pIconPanes[BookIconBase::KIND_INSECT][1];
            icon.m_pGroup = icon.m_pKindGroups[BookIconBase::KIND_INSECT];
            icon.Start("BookIconBase", BookIconBase::s_StateInfos, 4);
        }
        break;
    case 3:
        m_Content.Setup(&m_Reader);
        break;
    default: {
        // the tabs, the positions, the scroll bar and the first kind
        SetupTabs();
        for (s32 i = 0; i < ICON_NUM; i++) {
            g_FormatBuffer.format("%s_%02d", "N_pos", i);
            m_pPositions[i] = m_BaseLayout.FindPane(g_FormatBuffer.getCString());
        }
        m_pSelectPane = m_BaseLayout.FindPane("P_slct_00");
        UpdateIconPositions();
        SetupScrollBar();
        m_Kind = -1;
        m_NewKind = BookIconBase::KIND_INSECT;
        SetKind(BookIconBase::KIND_INSECT);
        ShowPressed(m_Tabs[m_Kind]);
        m_Tabs[m_Kind].m_IsActive = false;
        BsMenuTab::s_Flags |= BsMenuTab::MENU_IN_DONE;
        Start("BsMenuBook", s_StateInfos, 8);
        return oml::framework::RESULT_SUCCESS;
    }
    }
    m_InitStep++;
    return oml::framework::RESULT_RETRY;
}

// 0x00193164 slot 0x24
oml::framework::Result BsMenuBook::Calc()
{
    m_Content.Call();
    m_ScrollBar.Process();
    Call();
    for (s32 i = 0; i < ICON_NUM; i++) {
        m_Icons[i].m_Layout.Animate();
    }
    m_BaseLayout.Animate();
    return oml::framework::RESULT_SUCCESS;
}

// 0x001932B8 slot 0x18
oml::framework::Result BsMenuBook::Finalize()
{
    // the selection pane goes back to the base layout (it may hang on an icon)
    if (m_pSelectPane->m_pParent == NULL) {
        m_BaseLayout.GetRootPane()->AppendChild(m_pSelectPane);
    }
    m_Reader.Clear();
    m_BaseLayout.UnbindAllAnimation();
    for (s32 i = 0; i < ICON_NUM; i++) {
        m_Icons[i].m_Layout.UnbindAllAnimation();
    }
    m_Content.m_Layout.UnbindAllAnimation();
    m_ScrollBar.Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00193330 (name is ours)
void BsMenuBook::UpdateTabs()
{
    if (m_SelectedIcon != -1) {
        return;
    }
    m_TabControl.Update();
    if (m_TabControl.m_pCurrent != NULL) {
        m_BaseLayout.Animate();
    }
    if (!m_TabControl.IsSelectOkDone()) {
        return;
    }
    m_Tabs[m_Kind].Select(false);
    m_Tabs[m_Kind].m_IsActive = true;
    ButtonActionNode& tab = m_Tabs[m_TabControl.GetPressedIndex()];
    ShowPressed(tab);
    tab.m_IsActive = false;
    Change(&BsMenuBook::State_IconFadeOut);
}

// 0x0019344C
BsMenuBook::BsMenuBook()
    : m_pSelectPane(NULL), m_Kind(-1), m_NewKind(-1), m_InitStep(0), m_Unknown0x7884(0), m_SelectedIcon(-1),
      m_SelectedIndex(-1), m_IsMixAdded(false), m_ScrollBar(this)
{
    m_pRanges[BookIconBase::KIND_INSECT] = Func5360A8(item::KIND_INSECT);
    m_pRanges[BookIconBase::KIND_FISH] = Func5360A8(item::KIND_FISH);
    m_pRanges[BookIconBase::KIND_SEA_CREATURE] = Func5360A8(item::KIND_DIVE_FISH);
    // the columns of three (with the empty column before the first one)
    m_ColumnNums[BookIconBase::KIND_INSECT] = (m_pRanges[BookIconBase::KIND_INSECT]->count + 2) / ROW_NUM + 1;
    m_ColumnNums[BookIconBase::KIND_FISH] = (m_pRanges[BookIconBase::KIND_FISH]->count + 2) / ROW_NUM + 1;
    m_ColumnNums[BookIconBase::KIND_SEA_CREATURE] = (m_pRanges[BookIconBase::KIND_SEA_CREATURE]->count + 2) / ROW_NUM + 1;
}

// 0x00193644 slot 0x00
// 0x00193634 (deleting dtor)
// 0x00776DE8 (thunk)
// 0x00776DD4 (deleting thunk)
BsMenuBook::~BsMenuBook()
{
    // (only the members are destroyed)
}
