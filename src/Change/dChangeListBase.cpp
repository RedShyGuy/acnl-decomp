#include "Change/dChangeListBase.h"

#include "font/dMgr.h"
#include "nw/lyt/lyt_Pane.h"
#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "script/dWordNumDigit.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadSafeStringBase.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dLayoutMgr.h"

namespace {
// the command cache of the sub layout
const u32 SUB_CMD_CACHE_SIZE = 0x5000;
// the pad bits of the page buttons
const u32 INPUT_PREV_PAGE = 0x400;
const u32 INPUT_NEXT_PAGE = 0x800;
// the digits of the page numbers
const u32 PAGE_DIGITS = 10;

// (inline) a page after a step: 0 is the last page, one after the last page the first one
DECOMP_ALWAYS_INLINE u32 WrapPage(u32 page, u32 num)
{
    if (page < 1) {
        return num;
    }
    if (page > num) {
        return 1;
    }
    return page;
}
} // namespace

// 0x0087B14C
const SeID ChangeListBase::s_NodeSounds[NODE_NUM][2] = {
    {SE_SYS_CHEST_GROUP_BTN_ACTIVE, SE_SYS_CHEST_GROUP_BTN_SELECTED},
    {SE_SYS_CHEST_GROUP_BTN_ACTIVE, SE_SYS_CHEST_GROUP_BTN_SELECTED},
    {SE_SYS_CHEST_GROUP_BTN_ACTIVE, SE_SYS_CHEST_GROUP_BTN_SELECTED},
    {SE_SYS_CHEST_GROUP_BTN_ACTIVE, SE_SYS_CHEST_GROUP_BTN_SELECTED},
    {SE_SYS_CHEST_PAGE_BTN_ACTIVE, SE_SYS_CHEST_PAGE_BTN_SELECTED},
    {SE_SYS_CHEST_PAGE_BTN_ACTIVE, SE_SYS_CHEST_PAGE_BTN_SELECTED},
};

// 0x009543E0
const char* ChangeListBase::s_HolderGroups3[HOLDER_NUM] = {"G_btnA_00", "G_btnB_00", "G_btnC_00", NULL};

// 0x009543F0
const char* ChangeListBase::s_HolderGroups4[HOLDER_NUM] = {"G_btnA_00", "G_btnB_00", "G_btnC_00", "G_btnD_00"};

// 0x0087B1B8
const state::Mode<ChangeListBase>::Info ChangeListBase::s_StateInfos[3] = {
    {"基底実行", &ChangeListBase::Trans_Main, &ChangeListBase::State_Main},
    {"ホルダー切り替え", &ChangeListBase::Trans_Holder, &ChangeListBase::State_Holder},
    {"ページ切り替え", &ChangeListBase::Trans_Page, &ChangeListBase::State_Page},
};

// 0x00267744 (name is ours)
void ChangeListBase::UpdatePageTexts()
{
    script::WordNumDigit number;
    number.Func312CD4(m_Pages[m_Holder], PAGE_DIGITS, PAGE_DIGITS, 4);
    m_PageRender.SetText(&number);
    m_PageRender.CommitText();
    number.Func312CD4(m_PageNum, PAGE_DIGITS, PAGE_DIGITS, 4);
    m_PageCountRender.SetText(&number);
    m_PageCountRender.CommitText();
    // the page buttons sound with the pitch of the page they lead to
    m_Nodes[NODE_PREV_PAGE].m_SoundValue = WrapPage(m_Pages[m_Holder] - 1, m_PageNum) - 1;
    m_Nodes[NODE_NEXT_PAGE].m_SoundValue = WrapPage(m_Pages[m_Holder] + 1, m_PageNum) - 1;
}

// 0x0026786C ページ切り替え
void ChangeListBase::State_Page()
{
    if (m_pPageAnim->IsDone()) {
        m_SubLayout.UnbindAnimation(m_pPageAnim);
        m_Nodes[m_ChosenNode].Select(false);
        state::Mode<ChangeListBase>::Change(&ChangeListBase::State_Main);
        return;
    }
    if (m_pPageAnim->m_Frame == 0.0f) {
        UpdateList();
    }
    m_pPageAnim->IncreaseFrame();
}

// 0x00267908 ページ切り替え
void ChangeListBase::Trans_Page()
{
    SetFlagVisible(m_pParentPane, true);
    m_SubLayout.BindAnimation(m_pPageAnim);
    m_pPageAnim->SetFrame(0.0f);
    UpdatePageTexts();
}

// 0x0026795C 基底実行
void ChangeListBase::State_Main()
{
    m_Button.ControlButtonBase::Update();
    state::Mode<ChangeRentalBase>::Call();
}

// 0x002679F0 基底実行
void ChangeListBase::Trans_Main()
{
    // empty (in the original too)
}

// 0x002679F4 ホルダー切り替え
void ChangeListBase::State_Holder()
{
    if (m_ChangeAnim.IsDone()) {
        UpdateList();
        UpdatePageTexts();
        m_Layout.UnbindAnimation(&m_ChangeAnim);
        m_SubLayout.BindAnimation(&m_SubKindAnim);
        m_SubKindAnim.SetFrame(static_cast<f32>(static_cast<u32>(m_Holder)));
        m_SubLayout.Animate();
        m_SubLayout.UnbindAnimation(&m_SubKindAnim);
        m_Layout.BindAnimation(&m_KindAnim);
        m_KindAnim.SetFrame(static_cast<f32>(static_cast<u32>(m_Holder)));
        m_Layout.Animate();
        m_Layout.UnbindAnimation(&m_KindAnim);
        state::Mode<ChangeListBase>::Change(&ChangeListBase::State_Main);
        return;
    }
    m_ChangeAnim.IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
}

// 0x00267ADC ホルダー切り替え
void ChangeListBase::Trans_Holder()
{
    m_Layout.BindAnimation(&m_ChangeAnim);
    m_ChangeAnim.SetFrame(0.0f);
    m_Layout.m_IsAnimationChanged = true;
    SoundMgr::PlaySound(m_HolderSe, 0.0f);
}

// 0x00267B34 (name is ours)
bool ChangeListBase::ChangePage(s32 index)
{
    const s32 node = index - m_FirstIndex;
    m_ChosenNode = node;
    if (node == NODE_PREV_PAGE) {
        m_pPageAnim = &m_ScrollDownAnim;
        m_Pages[m_Holder] = WrapPage(m_Pages[m_Holder] - 1, m_PageNum);
    } else if (node == NODE_NEXT_PAGE) {
        m_pPageAnim = &m_ScrollUpAnim;
        m_Pages[m_Holder] = WrapPage(m_Pages[m_Holder] + 1, m_PageNum);
    } else {
        return false;
    }
    state::Mode<ChangeListBase>::Change(&ChangeListBase::State_Page);
    return true;
}

// 0x00267C38 (name is ours)
bool ChangeListBase::ChangeHolder(s32 index)
{
    const s32 node = index - m_FirstIndex;
    m_ChosenNode = node;
    if (node != 0 && node != 1 && node != 2 && node != 3) {
        return false;
    }
    m_Nodes[m_Holder].m_IsActive = true;
    m_Nodes[m_Holder].Select(false, false);
    m_Nodes[m_ChosenNode].DragIconNode::SetDropMarker(true);
    m_Nodes[m_ChosenNode].m_IsActive = false;
    m_Holder = m_ChosenNode;
    state::Mode<ChangeListBase>::Change(&ChangeListBase::State_Holder);
    return true;
}

// 0x00267D14 slot 0x1C
void ChangeListBase::Draw()
{
    m_SubLayout.Animate();
    m_Layout.Animate();
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
}

// 0x00267D88 slot 0x0C
void ChangeListBase::Finalize()
{
    m_pParentPane->RemoveChild(m_SubLayout.GetRootPane());
    m_SubLayout.UnbindAllAnimation();
    m_Reader.Clear();
    m_Button.Finalize();
    m_Layout.UnbindAllAnimation();
}

// 0x00267DC4 slot 0x18
bool ChangeListBase::Initialize()
{
    switch (m_InitStep) {
    case 0: {
        if (!ChangeRentalBase::Initialize()) {
            return false;
        }
        font::Mgr* fonts = font::Mgr::s_pInstance;
        m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                        fonts->GetFont(font::GARDEN_MSG_16));
        m_SubLayout.m_pArcReader = &m_Reader;
        g_FormatBuffer.format("%s.bclyt", m_pSubLayoutName);
        m_SubLayout.Build(g_FormatBuffer.getCString(), NULL, SUB_CMD_CACHE_SIZE);
        if (m_HasHolders) {
            g_FormatBuffer.format("%s_%s.bclan", m_pLayoutName, "change");
            m_ChangeAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
            g_FormatBuffer.format("%s_%s.bclan", m_pLayoutName, "kind");
            m_KindAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        }
        g_FormatBuffer.format("%s_%s.bclan", m_pLayoutName, "touch");
        m_TouchAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        g_FormatBuffer.format("%s_%s.bclan", m_pLayoutName, "select");
        m_SelectAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        g_FormatBuffer.format("%s_%s.bclan", m_pLayoutName, "touch_ok");
        m_TouchOkAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        g_FormatBuffer.format("%s_%s.bclan", m_pLayoutName, "select_ok");
        m_SelectOkAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        if (m_HasHolders) {
            g_FormatBuffer.format("%s_%s.bclan", m_pSubLayoutName, "kind");
            m_SubKindAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        }
        g_FormatBuffer.format("%s_%s.bclan", m_pSubLayoutName, "scrl_dwn_in");
        m_ScrollDownAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        g_FormatBuffer.format("%s_%s.bclan", m_pSubLayoutName, "scrl_up_in");
        m_ScrollUpAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        m_pParentPane = m_Layout.FindPane(m_pPaneName);
        m_pParentPane->AppendChild(m_SubLayout.GetRootPane());
        m_PageCountRender.SetTextBoxes(m_Layout.FindTextBox("T_page_B"), NULL);
        m_PageRender.SetTextBoxes(m_Layout.FindTextBox("T_page_T"), NULL);
        UpdatePageTexts();
        break;
    }
    case 1: {
        g_FormatBuffer.format("%s_%s.bclan", m_pLayoutName, "touch");
        const sead::FixedSafeString<64> touch(sead::SafeStringBase<char>(g_FormatBuffer.getCString()));
        g_FormatBuffer.format("%s_%s.bclan", m_pLayoutName, "select");
        const sead::FixedSafeString<64> select(sead::SafeStringBase<char>(g_FormatBuffer.getCString()));
        g_FormatBuffer.format("%s_%s.bclan", m_pLayoutName, "touch_ok");
        const sead::FixedSafeString<64> touchOk(sead::SafeStringBase<char>(g_FormatBuffer.getCString()));
        g_FormatBuffer.format("%s_%s.bclan", m_pLayoutName, "select_ok");
        const sead::FixedSafeString<64> selectOk(sead::SafeStringBase<char>(g_FormatBuffer.getCString()));
        DragIconGroup::SetupArg arg = {
            NULL,
            &m_Layout,
            NULL,
            NULL,
            NULL,
            &m_Reader,
            touch.getCString(),
            select.getCString(),
            touchOk.getCString(),
            selectOk.getCString(),
            NULL,
        };
        m_PageGroup.Setup(arg);
        m_PageGroup.m_IsDragEnabled = false;
        m_PageGroup.m_IsDropEnabled = false;
        if (m_HasHolders) {
            arg.markerResAcc = &m_Reader;
            arg.marker = m_Layout.FindPane("N_slct_00");
            arg.markerGroup = m_Layout.FindGroup("G_slct_00");
            arg.markerAnim = selectOk.getCString();
            m_HolderGroup.Setup(arg);
            m_HolderGroup.m_IsDragEnabled = false;
            m_HolderGroup.m_IsDropEnabled = false;
        }
        if (m_HasHolders) {
            for (u32 i = 0; i < HOLDER_NUM; i++) {
                if (m_ppGroupNames[i] == NULL) {
                    continue;
                }
                g_FormatBuffer.format("%s_%02d", "B_btn", i);
                nw::lyt::Pane* pane = m_Layout.FindPane(g_FormatBuffer.getCString());
                ButtonActionNode::Info info = {pane, NULL, nn::math::VEC2(0.0f, 0.0f), 0, 0, NULL};
                info.group = m_Layout.FindGroup(m_ppGroupNames[i]);
                info.pos = nn::math::VEC2(0.0f, 0.0f);
                info.index = m_FirstIndex + i;
                m_Nodes[i].Initialize(info);
                m_HolderGroup.AddNode(&m_Nodes[i], pane);
            }
            PartsDragIconNode* first = &m_Nodes[0];
            first->m_IsPressed = true;
            first->Animate(first->m_TouchOk, true);
            first->Animate(first->m_SelectOk, first->m_IsPressed);
            first->DragIconNode::SetDropMarker(true);
            first->m_IsActive = false;
        }
        {
            nw::lyt::Pane* pane = m_Layout.FindPane("B_allo_T");
            ButtonActionNode::Info info = {pane, NULL, nn::math::VEC2(0.0f, 0.0f), 0, 0, NULL};
            info.group = m_Layout.FindGroup("G_allo_T_00");
            info.pos = nn::math::VEC2(0.0f, 0.0f);
            info.index = m_FirstIndex + NODE_PREV_PAGE;
            m_Nodes[NODE_PREV_PAGE].Initialize(info);
            m_PageGroup.AddNode(&m_Nodes[NODE_PREV_PAGE], pane);
        }
        m_Nodes[NODE_PREV_PAGE].m_Input = INPUT_PREV_PAGE;
        {
            nw::lyt::Pane* pane = m_Layout.FindPane("B_allo_B");
            ButtonActionNode::Info info = {pane, NULL, nn::math::VEC2(0.0f, 0.0f), 0, 0, NULL};
            info.group = m_Layout.FindGroup("G_allo_B_00");
            info.pos = nn::math::VEC2(0.0f, 0.0f);
            info.index = m_FirstIndex + NODE_NEXT_PAGE;
            m_Nodes[NODE_NEXT_PAGE].Initialize(info);
            m_PageGroup.AddNode(&m_Nodes[NODE_NEXT_PAGE], pane);
        }
        m_Nodes[NODE_NEXT_PAGE].m_Input = INPUT_NEXT_PAGE;
        for (u32 i = 0; i < NODE_NUM; i++) {
            m_Nodes[i].m_SeOk = s_NodeSounds[i][1];
            m_Nodes[i].m_OkSoundEnabled = true;
            m_Nodes[i].m_Se = s_NodeSounds[i][0];
            m_Nodes[i].m_SoundEnabled = true;
            m_Nodes[i].m_SoundMode = true;
        }
        m_Nodes[0].m_SoundValue = 0;
        m_Nodes[1].m_SoundValue = 1;
        m_Nodes[2].m_SoundValue = 2;
        m_Nodes[3].m_SoundValue = 3;
        state::Mode<ChangeListBase>::Start("ChangeListBase", s_StateInfos, 3);
        break;
    }
    default:
        return true;
    }
    m_InitStep++;
    return false;
}

// 0x0026879C slot 0x10
void ChangeListBase::Update()
{
    state::Mode<ChangeListBase>::Call();
}

// 0x0026882C slot 0x20
void ChangeListBase::UpdateList()
{
    for (u32 i = 0; i < HOLDER_NUM; i++) {
        m_Nodes[i].m_IsActive = static_cast<u32>(m_Holder) != i;
    }
}

// 0x00268868 (name after the RTTI)
ChangeListBase::ChangeListBase()
    : m_pSubLayoutName(NULL), m_ppGroupNames(NULL), m_pPaneName(NULL), m_pPageAnim(NULL), m_Unknown0xD28(0),
      m_Unknown0xD2C(0), m_pParentPane(NULL), m_PageCountRender(2), m_PageRender(2), m_Holder(0), m_PageNum(6),
      m_FirstIndex(0), m_HolderSe(SE_SYS_CHEST_GROUP_CHANGE), m_ChosenNode(0), m_HasHolders(true), m_Unknown0x1884(0)
{
    m_Pages[0] = 1;
    m_Pages[1] = 1;
    m_Pages[2] = 1;
    m_Pages[3] = 1;
}

// 0x00268A7C slot 0x00
ChangeListBase::~ChangeListBase()
{
    // (only the members are destroyed)
}

// 0x00719520 slot 0x14
bool ChangeListBase::IsIdle() const
{
    return state::Mode<ChangeListBase>::GetState() == &ChangeListBase::State_Main &&
           state::Mode<ChangeRentalBase>::GetState() == &ChangeRentalBase::State_Idle;
}
