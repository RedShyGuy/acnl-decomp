#include "Other/dSantaBagWindow.h"
#include "ssys/ma/dVec3.h"

#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuMgr.h"
#include "font/dMgr.h"
#include "nn/math/math_ARMv6.h"
#include "nw/lyt/lyt_Pane.h"
#include "Other/dController.h"
#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "sead/seadSafeStringBase.h"
#include "Sound/dSoundLabel.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"

namespace {
// the command caches of the layouts (Layout::Build)
const u32 WINDOW_CMD_CACHE_SIZE = 0x2800;
const u32 ICON_CMD_CACHE_SIZE = 0x1000;
// the layers of the layouts
const u8 WINDOW_LAYER = 147;
const u8 ICON_LAYER = 148;
// the font of the icon texts
const font::FontID ICON_FONT = static_cast<font::FontID>(3);
} // namespace

// 0x0088852C
const SantaBagWindow::Info SantaBagWindow::s_StateInfos[4] = {
    {"Idle", &SantaBagWindow::Trans_Idle, &SantaBagWindow::State_Idle},
    {"In", &SantaBagWindow::Trans_In, &SantaBagWindow::State_In},
    {"Neutral", &SantaBagWindow::Trans_Neutral, &SantaBagWindow::State_Neutral},
    {"Out", &SantaBagWindow::Trans_Out, &SantaBagWindow::State_Out},
};

// 0x00274D10 (name is ours)
bool SantaBagWindow::ReadArchive()
{
    m_NameWindow.ReadArchive();
    if (BsMenuMgr::s_pIconReader != NULL) {
        m_IsExternalReader = true;
        m_pIconReader = BsMenuMgr::s_pIconReader;
    } else {
        m_IsExternalReader = false;
        m_IconReader.ReadArc("Layout/ItemWin/item_icon.arc");
    }
    return m_Reader.ReadArc("Layout/santaBag/santa_bag.arc");
}

// 0x00274DC0 Idle
void SantaBagWindow::State_Idle()
{
    // empty (in the original too)
}

// 0x00274DC4 Idle
void SantaBagWindow::Trans_Idle()
{
    // empty (in the original too)
}

// 0x00274DC8 (name is ours)
void SantaBagWindow::SetIconsDisabled(bool disabled)
{
    for (s32 i = 0; i < ITEM_NUM; i++) {
        ButtonActionControl* control = &m_Icons[i].m_Control;
        if (disabled) {
            control->SetFlags(ButtonActionControl::DISABLED, true);
        } else {
            control->SetFlags(ButtonActionControl::DISABLED, false);
        }
    }
}

// 0x00274E00 Neutral
void SantaBagWindow::State_Neutral()
{
    for (s32 i = 0; i < ITEM_NUM; i++) {
        SantaBagIcon* icon = &m_Icons[i];
        if (icon->m_IsEmpty != true) {
            icon->m_Control.ButtonActionControl::Update();
            if (icon->m_SelectAnim.m_IsBound == true) {
                icon->m_SelectAnim.IncreaseFrame();
            }
            icon->m_Layout.Animate();
        }
        if (icon->m_Control.IsSelectOkDone()) {
            // the item is chosen (or not any more)
            if (m_SelectedIndex != -1) {
                SantaBagIcon* selected = &m_Icons[m_SelectedIndex];
                SetFlagVisible(selected->m_Layout.FindPane("im_slctCircle_00"), false);
                selected->m_Layout.UnbindAnimation(&selected->m_SelectAnim,
                                                   selected->m_Layout.FindGroup("G_item_slct"), false);
                m_Icons[m_SelectedIndex].m_Node.m_SeOk = SE_SYS_ITEM_ICON_MARKING_ON;
                m_Icons[m_SelectedIndex].m_Node.m_OkSoundEnabled = true;
            }
            if (m_SelectedIndex == i) {
                if (!BsMenuMgr::Get()->m_pBsHandCursor->m_IsEnabled) {
                    m_NameWindow.Close();
                }
                m_SelectedIndex = -1;
            } else {
                m_SelectedIndex = i;
                SetFlagVisible(icon->m_Layout.FindPane("im_slctCircle_00"), false);
                icon->m_Layout.BindAnimation(&icon->m_SelectAnim, icon->m_Layout.FindGroup("G_item_slct"), false);
                icon->m_SelectAnim.SetFrame(0.0f);
                m_Icons[m_SelectedIndex].m_Node.m_SeOk = SE_SYS_ITEM_ICON_MARKING_OFF;
                m_Icons[m_SelectedIndex].m_Node.m_OkSoundEnabled = true;
            }
            BsMenuMgr::s_SantaBagIndex = m_SelectedIndex;
            icon->m_Control.UnselectCurrent();
            icon->m_Control.Reset();
            SetIconsDisabled(false);
            if (!BsMenuMgr::Get()->m_pBsHandCursor->m_IsEnabled) {
                m_CursorIndex = -1;
            } else {
                icon->m_Control.SelectNode(0, true);
            }
            m_IsSelecting = false;
        }
        if (icon->m_Control.IsSelectingOk()) {
            m_IsSelecting = true;
            SetIconsDisabled(true);
            break;
        }
    }
    // the name of the item under the cursor
    s32 index;
    for (index = 0; index < ITEM_NUM; index++) {
        if (m_Icons[index].m_Control.IsCurrentPressed()) {
            break;
        }
    }
    if (index == ITEM_NUM) {
        index = -1;
    }
    if (index != -1) {
        if (m_CursorIndex != index && m_SelectedIndex != index) {
            m_NameWindow.Close();
            m_NameWindow.Open(SvGetSantaBagItem(m_pItems, index), m_pItemPanes[index]);
        }
        if (!m_NameWindow.m_IsShown) {
            m_NameWindow.Open(SvGetSantaBagItem(m_pItems, index), m_pItemPanes[index]);
        }
    } else if (BsMenuMgr::Get()->m_pBsHandCursor->m_IsEnabled == true || Controller::IsHold(Controller::TOUCH)) {
        m_NameWindow.Close();
    }
    m_CursorIndex = index;
}

// 0x002751B8 Neutral
void SantaBagWindow::Trans_Neutral()
{
    SetIconsDisabled(false);
}

// 0x002751E8 In
void SantaBagWindow::State_In()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
        if (!m_Kind) {
            m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_fade_00"), false);
        }
        Change(&SantaBagWindow::State_Neutral);
        return;
    }
    m_InAnim.IncreaseFrame();
    m_Layout.Animate();
    UpdatePositions();
}

// 0x002753A0 In
void SantaBagWindow::Trans_In()
{
    m_SelectedIndex = -1;
    m_CursorIndex = -1;
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
    if (!m_Kind) {
        m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_fade_00"), false);
    }
    m_InAnim.SetFrame(0.0f);
    for (s32 i = 0; i < ITEM_NUM; i++) {
        bool isVisible = true;
        if (SvIsSantaBagSlotEmpty(m_pItems, i)) {
            isVisible = false;
            m_Icons[i].m_IsEmpty = true;
        } else if (m_IsExternalReader == true) {
            m_Icons[i].SetItem(m_pIconReader, SvGetSantaBagItem(m_pItems, i));
        } else {
            m_Icons[i].SetItem(&m_IconReader, SvGetSantaBagItem(m_pItems, i));
        }
        SetFlagVisible(m_Icons[i].m_pRootPane, isVisible);
        m_Icons[i].m_Layout.Animate();
    }
    SetIconsDisabled(true);
    BsMenuMgr::s_SantaBagIndex = -1;
}

// 0x00275564 Out
void SantaBagWindow::State_Out()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
        if (!m_Kind) {
            m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("G_fade_00"), false);
        }
        Change(&SantaBagWindow::State_Idle);
        return;
    }
    m_OutAnim.IncreaseFrame();
    m_Layout.Animate();
    UpdatePositions();
}

// 0x0027571C Out
void SantaBagWindow::Trans_Out()
{
    m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
    if (!m_Kind) {
        m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("G_fade_00"), false);
    }
    m_OutAnim.SetFrame(0.0f);
    SetIconsDisabled(true);
    m_NameWindow.Close();
}

// 0x002757EC (name is ours)
void SantaBagWindow::UpdatePositions()
{
    const nn::math::VEC2 scale = m_Layout.FindPane("N_itm_00")->m_Scale;
    for (s32 i = 0; i < ITEM_NUM; i++) {
        nn::math::MTX34 mtx;
        nn::math::ARMv6::MTX34MultAsm(&mtx, &m_InvViewMtx, &m_pItemPanes[i]->m_GlbMtx);
        m_Icons[i].m_pRootPane->SetTranslate(ssys::ma::Vec3(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]));
        m_Icons[i].m_pRootPane->SetScale(scale);
        m_Icons[i].m_Layout.Animate();
    }
}

// 0x002758B4 (name is ours)
void SantaBagWindow::Setup(u8 kind)
{
    font::Mgr* fonts = font::Mgr::s_pInstance;
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                    fonts->GetFont(font::GARDEN_MSG_16));
    m_Layout.SetArcResAccReader(&m_Reader);
    m_Layout.Build("snt_bag.bclyt", NULL, WINDOW_CMD_CACHE_SIZE);
    m_Layout.SetLayer(WINDOW_LAYER);
    m_Kind = kind;
    if (kind == KIND_VIEW) {
        m_InAnim.Initialize("snt_bag_in.bclan", &m_Reader);
        m_OutAnim.Initialize("snt_bag_out.bclan", &m_Reader);
    } else if (kind == KIND_TITLE) {
        m_InAnim.Initialize("snt_bag_in_title.bclan", &m_Reader);
        m_OutAnim.Initialize("snt_bag_out_title.bclan", &m_Reader);
        SetFlagVisible(m_Layout.FindPane("P_black"), false);
    }
    m_pItems = SvGetCurrentPlayer()->santaBagInv;
    ssys::ma::lyt::ArcResAccReader* reader;
    if (m_IsExternalReader == true) {
        reader = m_pIconReader;
    } else {
        reader = &m_IconReader;
    }
    reader->GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(ICON_FONT)->getCString(),
                                                   fonts->GetFont(ICON_FONT));
    nn::math::ARMv6::MTX34InverseAsm(&m_InvViewMtx, &m_Layout.m_DrawInfo.m_ViewMtx);
    for (s32 i = 0; i < ITEM_NUM; i++) {
        SantaBagIcon* icon = &m_Icons[i];
        icon->m_Layout.SetArcResAccReader(reader);
        icon->m_Layout.Build("item_icon.bclyt", NULL, ICON_CMD_CACHE_SIZE);
        icon->m_SelectAnim.Initialize("item_icon_in_Select.bclan", reader);
        icon->m_pGroup = icon->m_Layout.FindGroup("G_All");
        icon->m_pRootPane = icon->m_Layout.GetRootPane();
        SetFlagVisible(icon->m_Layout.FindPane("T_number_00"), false);
        SetFlagVisible(icon->m_pRootPane, false);
        icon->m_Layout.Animate();
        icon->SetupButton(reader);
        icon->m_Layout.SetLayer(ICON_LAYER);
    }
    m_NameWindow.Setup(NULL);
    for (s32 i = 0; i < ITEM_NUM; i++) {
        g_FormatBuffer.format("%s_%02d", "P_itm", i);
        m_pItemPanes[i] = m_Layout.FindPane(g_FormatBuffer.getCString());
    }
    Start("SantaBagWindow", s_StateInfos, 4);
}

// 0x00275D54 (name is ours)
void SantaBagWindow::Finalize()
{
    m_Reader.Clear();
    if (!m_IsExternalReader) {
        m_IconReader.Clear();
    }
    m_Layout.UnbindAllAnimation();
    ButtonActionControl::DisableHandCursor();
    for (s32 i = 0; i < ITEM_NUM; i++) {
        m_Icons[i].m_Layout.UnbindAllAnimation();
    }
    m_NameWindow.Finalize();
}

// 0x00275DC4 (name after the RTTI)
SantaBagWindow::SantaBagWindow()
    : m_pItems(NULL), m_pIconReader(NULL), m_SelectedIndex(-1), m_CursorIndex(-1), m_Kind(KIND_VIEW),
      m_IsSelecting(false), m_IsExternalReader(false)
{
}

// 0x00719948
s8 SantaBagWindow::IsSelecting() const
{
    return m_IsSelecting;
}

// 0x0031EE44 (name is ours)
void SantaBagWindow::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
    for (s32 i = 0; i < ITEM_NUM; i++) {
        if (m_Icons[i].m_IsEmpty != true) {
            ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Icons[i].m_Layout, true);
        }
    }
    m_NameWindow.Draw();
}

// 0x0031F140 (name is ours)
void SantaBagWindow::Update()
{
    Call();
    m_Layout.Animate();
    m_NameWindow.Update();
}
