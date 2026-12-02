#include "Bs/dBsMenuMapList.h"

#include "Bs/dBsMenuTab.h"
#include "demo/demo_Api.h"
#include "nw/lyt/lyt_Pane.h"
#include "nw/lyt/lyt_TextBox.h"
#include "Other/dFormatBuffer.h"
#include "Other/dLayout.h"
#include "Other/dPaneVisible.h"
#include "script/dChip.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "stage/stage_Api.h"

#include <cstdio>

namespace {
// the command cache size of the list layout
const u32 CMD_CACHE_SIZE = 0x4000;
// the layer of the list and its icons
const u8 LAYER = 129;
// the icon type of the entries of kind 8 starts here
const u8 KIND_SECOND_TYPES = 8;
const u8 SECOND_TYPES_FIRST = 15;
// the hand cursor of the controls
const s32 CONTROL_CURSOR_TIMER = 7;
// the frames of the disabled animations of the page buttons
const f32 PAGE_BUTTON_DISABLED = 0.0f;
const f32 PAGE_BUTTON_ENABLED = 1.0f;
// the sound pan of the page change
const f32 SCREEN_HALF_WIDTH = 160.0f;
// the rows below the last one still count as shown (see FindRow)
const f32 ROW_BOTTOM_MARGIN = 9.0f;
// a row without an entry
const u8 ROW_ID_NONE = 255;

// 0x0084C2BC
const SeID s_PageOkSounds[BsMenuMapList::PAGE_BUTTON_NUM] = {SE_SYS_PAGE_INC_S, SE_SYS_PAGE_DEC_S};

// (inline) the button looks pressed
DECOMP_ALWAYS_INLINE void ShowPressed(ButtonActionNode& node)
{
    node.m_IsPressed = true;
    node.Animate(node.m_TouchOk, node.m_IsPressed);
    node.Animate(node.m_SelectOk, node.m_IsPressed);
}

// (inline) a pane with a number
DECOMP_ALWAYS_INLINE nw::lyt::Pane* FindNumberedPane(::Layout* layout, const char* name, s32 index)
{
    g_FormatBuffer.format("%s_%02d", name, index);
    return layout->FindPane(g_FormatBuffer.getCString());
}
} // namespace

// 0x00950CAC
const char* BsMenuMapList::s_PageButtonPanes[PAGE_BUTTON_NUM] = {"B_listbtn_R", "B_listbtn_L"};
// 0x00950CB4
const char* BsMenuMapList::s_PageButtonGroups[PAGE_BUTTON_NUM] = {"G_list_btn_R", "G_list_btn_L"};
// 0x00950CBC
const char* BsMenuMapList::s_AnimNames[ANIM_NUM] = {"in", "ng", "ng", "in_list", "out_list", "out"};
// 0x00950CD4
const char* BsMenuMapList::s_AnimGroups[ANIM_NUM] = {"G_inout",      "G_list_btn_R", "G_list_btn_L",
                                                     "G_inout_list", "G_inout_list", "G_inout"};
// 0x00950CEC
const char* BsMenuMapList::s_RowGroups[ROW_NUM] = {"G_list_00", "G_list_01", "G_list_02", "G_list_03",
                                                   "G_list_04", "G_list_05", "G_list_06"};

// 0x002239EC (name is ours)
bool BsMenuMapList::Select(u8 kind, u32 id)
{
    if (m_SelectedKind == kind && m_SelectedId == static_cast<s32>(id)) {
        return false;
    }
    SetSelectedRow(m_SelectedRow, false);
    m_SelectedKind = kind;
    m_SelectedId = id;
    s32 i;
    for (i = 0; i < m_EntryNum; i++) {
        if (m_Entries[i].kind == kind && m_Entries[i].id == id) {
            break;
        }
    }
    m_Page = i / ROW_NUM;
    UpdatePageArrows();
    ResetRows();
    SetSelectedRow(i % ROW_NUM, true);
    ShowPressed(m_RowNodes[i % ROW_NUM]);
    return true;
}

// 0x00223C7C (name is ours)
s32 BsMenuMapList::FindRow(u8 id)
{
    const f32 top = m_Names[0].m_BasePosition.y;
    const f32 bottom = m_Names[ROW_NUM - 1].m_BasePosition.y + ROW_BOTTOM_MARGIN;
    for (s32 i = 0; i < ROW_NUM; i++) {
        if (!m_Names[i].m_pPane->IsVisible()) {
            continue;
        }
        const f32 y = m_Names[i].m_BaseY;
        const u8 rowId = m_Names[i].m_Id;
        // the rows that slid past the top or the bottom do not count
        if (!(top > y) && m_EntryNum - 1 == rowId) {
            continue;
        }
        if (!(y > bottom) && rowId == 0) {
            continue;
        }
        if (rowId == id) {
            return i;
        }
    }
    return -1;
}

// 0x00223D34 (name is ours)
void BsMenuMapList::UnbindAnim(u32 index)
{
    m_pLayout->UnbindAnimation(&m_Anims[index], m_pLayout->FindGroup(s_AnimGroups[index]), false);
}

// 0x00223D7C (name is ours)
void BsMenuMapList::UpdateIconPositions()
{
    const nn::math::VEC3 position = m_pListPane->m_Translate;
    for (s32 i = 0; i < ROW_NUM; i++) {
        nw::lyt::Pane* pane = m_Icons[i].m_pAllPane;
        pane->SetTranslate(position);
        if (m_pScalePane != NULL) {
            pane->m_Alpha = m_pScalePane->m_Alpha;
            pane->SetScale(m_pScalePane->m_Scale);
        }
        m_Icons[i].MapIcon::Animate();
    }
}

// 0x00223E08 (name is ours)
void BsMenuMapList::HideIcons()
{
    for (s32 i = 0; i < ROW_NUM; i++) {
        m_Icons[i].SetVisible(false);
    }
}

// 0x00223E3C (name is ours)
void BsMenuMapList::SetupControls()
{
    // the button that slides the list
    ButtonActionControl::Description desc = {m_pArcReader,
                                             m_pLayout,
                                             NULL,
                                             "list_00_touch.bclan",
                                             "list_00_select.bclan",
                                             "list_00_touch_ok.bclan",
                                             "list_00_select_ok.bclan",
                                             CONTROL_CURSOR_TIMER,
                                             NULL};
    m_SlideControl.Initialize(desc, NULL);
    ButtonActionNode::Info info = {m_pLayout->FindPane("B_list_slide"), m_pLayout->FindGroup("G_list"),
                                   nn::math::VEC2(0.0f, 0.0f), 0, 0, NULL};
    m_SlideNode.Initialize(info);
    m_SlideNode.m_Se = SE_SYS_MAP_LIST_ACTIVE;
    m_SlideNode.m_SoundEnabled = true;
    m_SlideNode.m_SoundMode = true;
    m_SlideNode.m_SeOk = SE_SYS_MAP_LIST_OPEN;
    m_SlideNode.m_OkSoundEnabled = true;
    m_SlideControl.AddNode(&m_SlideNode, true);
    m_SlideControl.m_Flags2 = ButtonActionControl::ENABLE_TOUCH;

    // the rows
    ButtonActionControl::Description rowDesc = {m_pArcReader,
                                                m_pLayout,
                                                NULL,
                                                "list_00_touch.bclan",
                                                "list_00_select.bclan",
                                                "list_00_touch_ok.bclan",
                                                "list_00_select_ok.bclan",
                                                CONTROL_CURSOR_TIMER,
                                                NULL};
    m_RowControl.Initialize(rowDesc, NULL);
    for (s32 i = 0; i < ROW_NUM; i++) {
        ButtonActionNode::Info rowInfo = {FindNumberedPane(m_pLayout, "B_name", i),
                                          m_pLayout->FindGroup(s_RowGroups[i]),
                                          nn::math::VEC2(0.0f, 0.0f),
                                          0,
                                          i,
                                          NULL};
        ButtonActionNode& node = m_RowNodes[i];
        node.Initialize(rowInfo);
        node.m_Se = SE_SYS_MAP_ICON_ACTIVE;
        node.m_SoundEnabled = true;
        node.m_SoundMode = true;
        node.m_SeOk = SE_SYS_MAP_ICON_SELECTED;
        node.m_OkSoundEnabled = true;
        m_RowControl.AddNode(&node, true);
    }
    m_RowControl.m_Flags2 = ButtonActionControl::ENABLE_TOUCH;

    // the page buttons
    ButtonActionControl::Description pageDesc = {m_pArcReader,
                                                 m_pLayout,
                                                 NULL,
                                                 "list_00_touch.bclan",
                                                 "list_00_select.bclan",
                                                 "list_00_touch_ok.bclan",
                                                 "list_00_select_ok.bclan",
                                                 CONTROL_CURSOR_TIMER,
                                                 NULL};
    m_PageControl.Initialize(pageDesc, NULL);
    for (s32 i = 0; i < PAGE_BUTTON_NUM; i++) {
        ButtonActionNode::Info pageInfo = {m_pLayout->FindPane(s_PageButtonPanes[i]),
                                           m_pLayout->FindGroup(s_PageButtonGroups[i]),
                                           nn::math::VEC2(0.0f, 0.0f),
                                           0,
                                           i,
                                           NULL};
        ButtonActionNode& node = m_PageNodes[i];
        node.Initialize(pageInfo);
        node.m_Se = SE_SYS_BTN_ACTIVE_S;
        node.m_SoundEnabled = true;
        node.m_SoundMode = true;
        node.m_SeOk = s_PageOkSounds[i];
        node.m_OkSoundEnabled = true;
        m_PageControl.AddNode(&node, true);
    }
    m_PageControl.m_Flags2 = ButtonActionControl::ENABLE_TOUCH;
    m_PageNodes[1].m_IsActive = false;
    SetAnimFrameOnce(ANIM_NG_PREV, PAGE_BUTTON_DISABLED);
    m_PageNodes[0].m_IsActive = false;
    SetAnimFrameOnce(ANIM_NG_NEXT, PAGE_BUTTON_DISABLED);
}

// 0x00224224 (name is ours)
void BsMenuMapList::ResetRows()
{
    m_RowControl.UnselectActive();
    m_RowControl.Reset();
    for (s32 i = 0; i < ROW_NUM; i++) {
        NameList& name = m_Names[i];
        const nn::math::VEC3 position = name.m_BasePosition;
        name.m_BaseY = position.y;
        name.m_pPane->SetTranslate(position);
        name.m_Id = ROW_ID_NONE;
    }
}

// 0x002242A8 (name is ours)
void BsMenuMapList::SetSelectedRow(s32 row, bool isSelected)
{
    nw::lyt::Pane* cursor = m_pLayout->FindPane("N_slct_00");
    if (isSelected) {
        m_SelectedRow = row;
        m_Icons[row].StartLoop();
        cursor->SetTranslate(FindNumberedPane(m_pLayout, "N_icon", m_SelectedRow)->m_Translate);
        SetFlagVisible(cursor, true);
        m_pLayout->FindPane("P_base_00")->m_Alpha = 255;
    } else {
        if (m_SelectedRow >= 0 && m_Icons[m_SelectedRow].m_IsLoop == 1) {
            m_Icons[m_SelectedRow].StopLoop();
        }
        SetFlagVisible(cursor, false);
        m_pLayout->FindPane("P_base_00")->m_Alpha = 0;
        m_SelectedRow = -1;
        m_SelectedId = -1;
    }
    m_pLayout->Animate();
}

// 0x002243F4 (name is ours)
void BsMenuMapList::UpdatePageArrows()
{
    f32 next = PAGE_BUTTON_ENABLED;
    f32 prev = PAGE_BUTTON_ENABLED;
    s32 lastPage;
    if (m_EntryNum > 0 && (lastPage = (m_EntryNum - 1) / ROW_NUM) != 0) {
        if (m_Page == lastPage) {
            next = PAGE_BUTTON_DISABLED;
            m_PageNodes[0].m_IsActive = false;
            m_PageNodes[1].m_IsActive = true;
        } else {
            m_PageNodes[0].m_IsActive = true;
            if (m_Page == 0) {
                prev = PAGE_BUTTON_DISABLED;
                m_PageNodes[1].m_IsActive = false;
            } else {
                m_PageNodes[1].m_IsActive = true;
            }
        }
    } else {
        next = PAGE_BUTTON_DISABLED;
        prev = PAGE_BUTTON_DISABLED;
        m_PageNodes[0].m_IsActive = false;
        m_PageNodes[1].m_IsActive = false;
    }
    SetAnimFrameOnce(ANIM_NG_NEXT, next);
    SetAnimFrameOnce(ANIM_NG_PREV, prev);
}

// 0x002244C0 (name is ours)
bool BsMenuMapList::ProcessPageButtons()
{
    if (!m_PageControl.IsSelectOkDone()) {
        return false;
    }
    const s32 index = m_PageControl.GetPressedIndex();
    m_PageControl.UnselectActive();
    m_PageControl.Reset();
    if (index == 0) {
        const s32 lastPage = (m_EntryNum + ROW_NUM - 1) / ROW_NUM - 1;
        if (m_Page < lastPage) {
            m_Page++;
            f32 frame = PAGE_BUTTON_ENABLED;
            if (m_Page == lastPage) {
                frame = PAGE_BUTTON_DISABLED;
                m_PageNodes[0].m_IsActive = false;
            }
            SetAnimFrameOnce(ANIM_NG_NEXT, frame);
            m_PageNodes[1].m_IsActive = true;
            SetAnimFrameOnce(ANIM_NG_PREV, PAGE_BUTTON_ENABLED);
            ResetRows();
        }
    } else if (index == 1) {
        if (m_Page > 0) {
            m_Page--;
            f32 frame = PAGE_BUTTON_ENABLED;
            if (m_Page == 0) {
                frame = PAGE_BUTTON_DISABLED;
                m_PageNodes[1].m_IsActive = false;
            }
            SetAnimFrameOnce(ANIM_NG_PREV, frame);
            m_PageNodes[0].m_IsActive = true;
            SetAnimFrameOnce(ANIM_NG_NEXT, PAGE_BUTTON_ENABLED);
            ResetRows();
        }
    }
    const f32 x = m_pLayout->FindPane("N_list")->m_Translate.x;
    SoundMgr::PlaySound(SE_SYS_MAP_LIST_PAGE_CHANGE,
                        (x + m_pLayout->FindPane("W_list_win_00")->m_Translate.x) / SCREEN_HALF_WIDTH);
    return true;
}

// 0x0022466C (name is ours)
void BsMenuMapList::SetupIcons()
{
    for (s32 i = 0; i < ROW_NUM; i++) {
        MapIcon& icon = m_Icons[i];
        icon.MapIcon::Setup(m_pArcReader, m_IconKind, false);
        icon.m_Layout.m_Layer = LAYER;
        icon.SetType(0);
        icon.m_IsVillager = false;
        icon.m_pBoundingPane = NULL;
        NameList& name = m_Names[i];
        nw::lyt::Pane* pane = FindNumberedPane(m_pLayout, "N_icon", i);
        name.m_pPane = pane;
        name.m_BasePosition = pane->m_Translate;
        name.m_BaseY = pane->m_Translate.y;
        g_FormatBuffer.format("%s_%02d", "T_msg", i);
        name.m_Text.SetTextBoxes(m_pLayout->FindTextBox(g_FormatBuffer.getCString()), NULL);
    }
    m_FontSize = m_Names[0].m_Text.m_pTextBox->GetFontSize();
}

// 0x002247C0 (name is ours)
void BsMenuMapList::AddEntry(s32 index, u32 id, u8 kind, u8 type)
{
    (void)index;
    if (m_EntryNum < ENTRY_NUM) {
        m_Entries[m_EntryNum].id = id;
        m_Entries[m_EntryNum].type = type;
        m_Entries[m_EntryNum].kind = kind;
        m_EntryNum++;
    }
}

// 0x00224828 (name is ours)
void BsMenuMapList::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(m_pLayout, true);
    for (s32 i = 0; i < ROW_NUM; i++) {
        if (m_Icons[i].IsVisible()) {
            m_Icons[i].MapIcon::Draw();
        }
    }
}

// 0x00224874 (name is ours)
void BsMenuMapList::Setup(::Layout* layout, ssys::ma::lyt::ArcResAccReader* reader, u8 iconKind)
{
    char name[64];
    m_pLayout = layout;
    m_pArcReader = reader;
    layout->m_pArcReader = reader;
    m_pLayout->Build("list_00.bclyt", NULL, CMD_CACHE_SIZE);
    m_pLayout->m_Layer = LAYER;
    m_pListPane = m_pLayout->FindPane("N_list");
    // the amiibo camera has its own in and out animations
    const bool isIrregular = stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA;
    for (u32 i = 0; i < ANIM_NUM; i++) {
        if (i == ANIM_IN && isIrregular) {
            m_Anims[ANIM_IN].Initialize("list_00_in_irre_00.bclan", m_pArcReader);
        } else if (i == ANIM_OUT && isIrregular) {
            m_Anims[ANIM_OUT].Initialize("list_00_out_irre_00.bclan", m_pArcReader);
        } else {
            std::sprintf(name, "list_00_%s.bclan", s_AnimNames[i]);
            m_Anims[i].Initialize(name, m_pArcReader);
        }
    }
    m_IconKind = iconKind;
    SetFlagVisible(m_pLayout->FindPane("N_slct_00"), false);
    m_BasePosition = nn::math::VEC3(0.0f, 0.0f, 0.0f);
    m_Page = 0;
    m_EntryNum = 0;
    m_SelectedKind = 0;
    m_SelectedId = -1;
}

// 0x00224A60 (name is ours)
void BsMenuMapList::SetOffset(const nn::math::VEC2& offset)
{
    m_pListPane->SetTranslate(
        nn::math::VEC3(m_BasePosition.x + offset.x, m_BasePosition.y + offset.y, m_BasePosition.z));
}

// 0x00224A98 (name is ours)
void BsMenuMapList::Update()
{
    if ((!demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false) &&
         !stage::IsKind(stage::KIND_SCREEN, stage::GetCurrent()) && !BsMenuTab::s_WasBackPressed) ||
        stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA) {
        if (stage::GetCurrent() != stage::NAME_AMIIBO_CAMERA) {
            m_SlideControl.ButtonActionControl::Update();
        }
        m_PageControl.ButtonActionControl::Update();
        m_RowControl.ButtonActionControl::Update();
    }
    if ((!demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false) &&
         !stage::IsKind(stage::KIND_SCREEN, stage::GetCurrent())) ||
        stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA) {
        for (s32 i = 0; i < ROW_NUM; i++) {
            if (m_Icons[i].IsVisible()) {
                m_Icons[i].MapIcon::Update();
                const nn::math::VEC3 window = m_pLayout->FindPane("W_list_win_00")->m_Translate;
                const nn::math::VEC3 offset = FindNumberedPane(m_pLayout, "N_icon", i)->m_Translate;
                m_Icons[i].SetPosition(nn::math::VEC3(offset.x + window.x, offset.y + window.y, offset.z + window.z));
                m_Icons[i].MapIcon::Animate();
            }
        }
    }
}

// 0x00224C48 (name is ours)
void BsMenuMapList::SetRow(s32 row, u32 entry, const script::IWord* text, bool isVisible)
{
    NameList& name = m_Names[row];
    SetFlagVisible(name.m_pPane, isVisible);
    name.m_Text.SetText(text);
    name.m_Text.CommitText();
    // the font is narrowed until the name fits
    name.m_Text.m_pTextBox->SetFontSize(m_FontSize);
    const f32 scale = script::Chip::CalcFitScale(name.m_Text.m_pTextBox, text);
    name.m_Text.m_pTextBox->SetFontSize(nw::lyt::Size(m_FontSize.width * scale, m_FontSize.height));
    name.m_Id = m_Entries[entry].id;
    name.m_Kind = m_Entries[entry].kind;
    m_RowNodes[row].m_IsActive = isVisible;
    MapIcon& icon = m_Icons[row];
    icon.SetType(m_Entries[entry].type + (m_Entries[entry].kind == KIND_SECOND_TYPES ? SECOND_TYPES_FIRST : 0));
    const nn::math::VEC3 window = m_pLayout->FindPane("W_list_win_00")->m_Translate;
    const nn::math::VEC3 offset = FindNumberedPane(m_pLayout, "N_icon", row)->m_Translate;
    icon.SetPosition(nn::math::VEC3(offset.x + window.x, offset.y + window.y, offset.z + window.z));
    icon.m_pBoundingPane = NULL;
    icon.SetVisible(isVisible);
}

// 0x00224EA8 (name is ours)
void BsMenuMapList::Finalize()
{
    if (m_pLayout != NULL) {
        m_pLayout->UnbindAllAnimation();
    }
    for (s32 i = 0; i < ROW_NUM; i++) {
        m_Icons[i].m_Layout.UnbindAllAnimation();
    }
    for (s32 i = 0; i < ROW_NUM; i++) {
        m_Names[i].m_Text.Clear();
    }
}

// 0x00224F0C (name is ours)
void BsMenuMapList::SetListInDone()
{
    SetAnimFrameOnce(ANIM_IN_LIST, m_Anims[ANIM_IN_LIST].m_FrameCount - 1.0f);
    SetFlagVisible(m_pLayout->FindPane("P_list_arrow_00"), false);
}

// 0x00224F58 (name is ours)
void BsMenuMapList::SetAlpha(u8 alpha)
{
    // 0x00950CA8 (guard 0x00950CA4)
    static nw::lyt::Pane* s_pAllPane = m_pLayout->FindPane("N_All");
    s_pAllPane->m_Alpha = alpha;
}

// 0x00224FB4 (name is ours)
void BsMenuMapList::SetScale(const nn::math::VEC2& scale)
{
    m_pListPane->SetScale(scale);
}

// 0x00224FD8 (name is ours)
void BsMenuMapList::SetAnimFrame(u32 index, f32 frame)
{
    m_pLayout->BindAnimation(&m_Anims[index], m_pLayout->FindGroup(s_AnimGroups[index]), false);
    m_Anims[index].ssys::ma::lyt::FrameCtrl::SetFrame(frame);
}

// 0x00225038 (name is ours)
void BsMenuMapList::SetAnimFrameOnce(u32 index, f32 frame)
{
    m_pLayout->BindAnimation(&m_Anims[index], m_pLayout->FindGroup(s_AnimGroups[index]), false);
    m_Anims[index].ssys::ma::lyt::FrameCtrl::SetFrame(frame);
    m_pLayout->Animate();
    m_pLayout->UnbindAnimation(&m_Anims[index], m_pLayout->FindGroup(s_AnimGroups[index]), false);
}

// 0x002250CC (name after the RTTI)
BsMenuMapList::BsMenuMapList()
    : m_pLayout(NULL), m_pArcReader(NULL), m_pListPane(NULL), m_pScalePane(NULL),
      m_BasePosition(0.0f, 0.0f, 0.0f), m_FontSize(1.0f, 1.0f), m_IconKind(0), m_Page(0), m_EntryNum(0),
      m_SelectedRow(-1), m_SelectedKind(0), m_SelectedId(-1)
{
}

// 0x002252D0 (name after the RTTI)
// 0x002251FC (deleting dtor)
BsMenuMapList::~BsMenuMapList()
{
    // (only the members are destroyed)
}
