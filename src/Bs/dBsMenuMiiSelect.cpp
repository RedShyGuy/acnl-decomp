#include "Bs/dBsMenuMiiSelect.h"

#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "cfl/cfl_Api.h"
#include "cfl/dCfl.h"
#include "nn/gxlow/CTR/CTR_Api.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "nw/lyt/lyt_Material.h"
#include "Other/dControl2Button.h"
#include "Other/dPaneVisible.h"
#include "Other/dTouchState.h"
#include "script/dSys2DUiLabel.h"
#include "script/dWordCPtr.h"
#include "Sound/dSoundLabel.h"
#include "ssys/ma/dAllocator.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "ssys/ma/lyt/lyt_Api.h"

namespace {
// the command cache size of the layout
const u32 CMD_CACHE_SIZE = 0x5000;
// the layer of the menu
const u8 LAYER = 131;
// the cursor timer of the controls
const s32 CONTROL_CURSOR_TIMER = 7;
// the official Miis of CFL
const u16 OFFICIAL_MII_NUM = 100;
// the textures of the icons
const s32 ICON_TEXTURE_SIZE = 128;
} // namespace

// 0x00950DB4
const char* BsMenuMiiSelect::s_MiiButtonPanes[MII_NUM] = {
    "B_mii_frame_00", "B_mii_frame_01", "B_mii_frame_02", "B_mii_frame_03", "B_mii_frame_04",
    "B_mii_frame_05", "B_mii_frame_06", "B_mii_frame_07", "B_mii_frame_08", "B_mii_frame_09",
};
// 0x00950DDC
const char* BsMenuMiiSelect::s_MiiButtonGroups[MII_NUM] = {
    "G_mii_00", "G_mii_01", "G_mii_02", "G_mii_03", "G_mii_04",
    "G_mii_05", "G_mii_06", "G_mii_07", "G_mii_08", "G_mii_09",
};
// 0x00950E04
const char* BsMenuMiiSelect::s_RoomButtonPanes[ROOM_NUM] = {
    "B_room_00", "B_room_01", "B_room_02", "B_room_03", "B_room_04",
    "B_room_05", "B_room_06", "B_room_07", "B_room_08", "B_room_09",
};
// 0x00950E2C
const char* BsMenuMiiSelect::s_RoomButtonGroups[ROOM_NUM] = {
    "G_rbtn_00", "G_rbtn_01", "G_rbtn_02", "G_rbtn_03", "G_rbtn_04",
    "G_rbtn_05", "G_rbtn_06", "G_rbtn_07", "G_rbtn_08", "G_rbtn_09",
};
// 0x00950E54
const char* BsMenuMiiSelect::s_RoomIconGroups[ROOM_NUM] = {
    "G_mii_i_00", "G_mii_i_01", "G_mii_i_02", "G_mii_i_03", "G_mii_i_04",
    "G_mii_i_05", "G_mii_i_06", "G_mii_i_07", "G_mii_i_08", "G_mii_i_09",
};
// 0x00950E7C
const char* BsMenuMiiSelect::s_MiiPanes[MII_NUM] = {
    "P_mii_00", "P_mii_01", "P_mii_02", "P_mii_03", "P_mii_04",
    "P_mii_05", "P_mii_06", "P_mii_07", "P_mii_08", "P_mii_09",
};

// 0x00852A5C
const BsMenuMiiSelect::Info BsMenuMiiSelect::s_StateInfos[7] = {
    {"window In", &BsMenuMiiSelect::Trans_WindowIn, &BsMenuMiiSelect::State_WindowIn},
    {"window Out", &BsMenuMiiSelect::Trans_WindowOut, &BsMenuMiiSelect::State_WindowOut},
    {"button In", &BsMenuMiiSelect::Trans_ButtonIn, &BsMenuMiiSelect::State_ButtonIn},
    {"button Out", &BsMenuMiiSelect::Trans_ButtonOut, &BsMenuMiiSelect::State_ButtonOut},
    {"Select", &BsMenuMiiSelect::Trans_Select, &BsMenuMiiSelect::State_Select},
    {"Room change", &BsMenuMiiSelect::Trans_RoomChange, &BsMenuMiiSelect::State_RoomChange},
    {"待機", &BsMenuMiiSelect::Trans_Idle, &BsMenuMiiSelect::State_Idle},
};

// 0x007EFA94
template oml::framework::Process* oml::framework::Process::Create<BsMenuMiiSelect>();

// 0x00288904 (name from the table)
void BsMenuMiiSelect::State_Idle()
{
    // empty (in the original too)
}

// 0x00288908 (name from the table)
void BsMenuMiiSelect::Trans_Idle()
{
    // empty (in the original too)
}

// 0x0028890C (name is ours)
void BsMenuMiiSelect::SetupRoom(s32 room)
{
    const Room& miis = m_Rooms[room];
    for (s32 i = 0; i < MII_NUM; i++) {
        nw::lyt::Pane* pane = m_Layout.FindPane(s_MiiPanes[i]);
        f32 frame = 1.0f;
        bool isShown = true;
        if (miis.num <= i) {
            frame = 0.0f;
            isShown = false;
        } else {
            // the icon of the Mii is drawn into the texture of the pane
            const nw::gfx::res::ResImageTextureData* texture = m_Textures[i].ptr();
            const nw::gfx::res::ResImageData* image = texture->image.To<nw::gfx::res::ResImageData>();
            m_Icons[i].Set(reinterpret_cast<uptr>(image->data.ToPtr()), GL_RGBA4, texture->width, texture->height,
                           miis.indices[i]);
            cfl::AddIcon(&m_Icons[i]);
            nw::lyt::Material* material = pane->GetMaterial(0);
            nw::lyt::TexMap texMap = material->GetTexMapAry()[0];
            texture = m_Textures[i].ptr();
            texMap.m_Size = nw::lyt::TexSize(texture->width, texture->height);
            texMap.Update();
            texture = m_Textures[i].ptr();
            texMap.m_RealSize = nw::lyt::TexSize(texture->width, texture->height);
            texMap.Update();
            texMap.m_Bits.format = nw::lyt::TEXFORMAT_RGBA4;
            texMap.Update();
            image = m_Textures[i].ptr()->image.To<nw::gfx::res::ResImageData>();
            const void* address = image->pLocationAddress != NULL ? image->pLocationAddress : image->data.ToPtr();
            texMap.m_PhysicalAddress = nngxGetPhysicalAddr(reinterpret_cast<uptr>(address));
            material->GetTexMapAry()[0] = texMap;
            material->SetCacheDirty();
        }
        SetFlagVisible(pane, isShown);
        m_MiiNodes[i].m_IsActive = isShown;
        ssys::ma::lyt::Animation* anim = &m_NgAnims[i];
        m_Layout.BindAnimation(anim, m_Layout.FindGroup(s_MiiButtonGroups[i]), false);
        anim->SetFrame(frame);
        m_Layout.ssys::ma::lyt::Layout::Animate();
        m_Layout.UnbindAnimation(anim, m_Layout.FindGroup(s_MiiButtonGroups[i]), false);
    }
}

// 0x00288B74 (name from the table)
void BsMenuMiiSelect::State_ButtonIn()
{
    if (m_Button.m_Control.IsBusy()) {
        return;
    }
    BsMenuTab::s_Flags |= BsMenuTab::MENU_IN_DONE;
    m_RoomControl.m_Flags &= ~ButtonActionControl::DISABLED;
    m_MiiControl.m_Flags &= ~ButtonActionControl::DISABLED;
    m_NameMii = -1;
    m_NextNameMii = -1;
    Change(&BsMenuMiiSelect::State_Select);
}

// 0x00288BEC (name from the table)
void BsMenuMiiSelect::State_WindowIn()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
        Change(&BsMenuMiiSelect::State_ButtonIn);
        return;
    }
    m_InAnim.IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
}

// 0x00288C5C (name from the table)
void BsMenuMiiSelect::Trans_ButtonIn()
{
    ControlButtonBase& control = m_Button.m_Control;
    control.StartIn();
    control.SetButtonDisabled(Control2Button::BUTTON_RIGHT, m_IsConfirmDisabled);
}

// 0x00288C90 (name from the table)
void BsMenuMiiSelect::Trans_WindowIn()
{
    m_RoomNodes[m_Room].Select(true);
    m_RoomNodes[m_Room].m_IsActive = false;
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
    m_InAnim.SetFrame(0.0f);
    m_Layout.BindAnimation(&m_ColorAnim, m_Layout.FindGroup("G_color"), false);
    m_ColorAnim.SetFrame(m_Room);
    m_Layout.ssys::ma::lyt::Layout::Animate();
    m_Layout.UnbindAnimation(&m_ColorAnim, m_Layout.FindGroup("G_color"), false);
}

// 0x00288D74 (name from the table)
void BsMenuMiiSelect::State_ButtonOut()
{
    if (!m_Button.m_Control.IsBusy()) {
        Change(&BsMenuMiiSelect::State_WindowOut);
    }
}

// 0x00288DA8 (name from the table)
void BsMenuMiiSelect::State_WindowOut()
{
    if (m_OutAnim.IsDone()) {
        BsMenuTab::s_Flags &= ~BsMenuTab::MENU_IN_DONE;
        m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
        StopSelf();
        Change(&BsMenuMiiSelect::State_Idle);
        return;
    }
    m_OutAnim.IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
}

// 0x00288E3C (name from the table)
void BsMenuMiiSelect::Trans_ButtonOut()
{
    m_RoomControl.m_Flags |= ButtonActionControl::DISABLED;
    m_MiiControl.m_Flags |= ButtonActionControl::DISABLED;
    if (m_NameWindow.m_IsShown) {
        m_NameWindow.Hide();
    }
    if (BsMenuMgr::Get()->m_HandMode == 1) {
        BsMenuMgr::Get()->m_pBsHandCursor->Disable();
        BsMenuMgr::Get()->m_HandMode = 0;
    }
    BsMenuTab::s_Flags &= ~BsMenuTab::MENU_OUT;
    m_Button.m_Control.StartOut();
}

// 0x00288EBC (name from the table)
void BsMenuMiiSelect::Trans_WindowOut()
{
    m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
    m_OutAnim.SetFrame(0.0f);
    m_Layout.ssys::ma::lyt::Layout::Animate();
}

// 0x00288F14 (name from the table)
void BsMenuMiiSelect::State_RoomChange()
{
    if (m_RoomControl.IsSelectOkDone()) {
        m_RoomControl.m_Flags &= ~ButtonActionControl::DISABLED;
        m_RoomControl.Reset();
        m_NameMii = -1;
        m_NextNameMii = -1;
        Change(&BsMenuMiiSelect::State_Select);
    }
}

// 0x00288F78 (name from the table)
void BsMenuMiiSelect::State_Select()
{
    // the Mii whose name the window shows: under the hand cursor, none while touching, else the chosen one
    ButtonActionControl& miiControl = m_MiiControl;
    s32 index;
    if (BsMenuMgr::Get()->m_HandMode == 1) {
        index = miiControl.GetCursorHoverIndex();
    } else if (g_TouchState.isTouch) {
        index = -1;
    } else if (miiControl.IsSelectOkDone()) {
        index = miiControl.GetPressedIndex();
    } else if (miiControl.IsSelectOkDone() || miiControl.IsSelectOkOngoing()) {
        index = miiControl.GetSelectedIndex();
    } else {
        index = m_NextNameMii;
        if (index == -1) {
            index = m_NameMii;
        }
    }
    if (m_NameMii != index) {
        if (!m_NameWindow.IsWaiting()) {
            m_NextNameMii = -1;
        } else if (m_NameWindow.m_IsShown) {
            // the window goes first
            m_NameMii = -1;
            m_NextNameMii = index;
            if (index == -1) {
                m_NameWindow.Close();
            } else {
                m_NameWindow.Hide();
            }
        } else {
            m_NameMii = index;
            m_NextNameMii = -1;
            if (index != -1) {
                nw::lyt::Pane* pane = m_Layout.FindPane(s_MiiButtonPanes[index]);
                script::WordCPtr name(reinterpret_cast<const char16*>(m_Rooms[m_Room].infos[index].name),
                                      CFL_NAME_LENGTH + 1);
                const nn::math::VEC3 offset(0.0f, 0.0f, 0.0f);
                m_NameWindow.Open(&name, pane, &offset);
            }
        }
    }

    ControlButtonBase& buttons = m_Button.m_Control;
    if (buttons.IsSelectingOk()) {
        m_RoomControl.m_Flags |= ButtonActionControl::DISABLED;
        m_MiiControl.m_Flags |= ButtonActionControl::DISABLED;
    } else if (m_RoomControl.IsSelectingOk()) {
        // another room
        const s32 room = m_RoomControl.GetSelectedIndex();
        if (m_Room != room) {
            if (m_NameWindow.m_IsShown) {
                m_NameWindow.Hide();
            }
            m_RoomNodes[m_Room].m_IsActive = true;
            MyButtonActionNode& node = m_RoomNodes[m_Room];
            node.ResetSelect();
            node.m_IsPressed = false;
            m_Room = room;
            SetFlagVisible(m_pCursorPane, false);
            Change(&BsMenuMiiSelect::State_RoomChange);
        }
    } else if (miiControl.IsSelectingOk()) {
        // another Mii gets the cursor
        const s32 mii = miiControl.GetSelectedIndex();
        if (m_SelectedMii != mii) {
            if (m_SelectedMii != -1) {
                m_MiiNodes[m_SelectedMii].m_IsActive = true;
                MyButtonActionNode& node = m_MiiNodes[m_SelectedMii];
                node.ResetSelect();
                node.m_IsPressed = false;
            }
            m_SelectedMii = mii;
            m_pCursorPane->SetTranslate(m_Layout.FindPane(s_MiiButtonPanes[mii])->m_Translate);
            SetFlagVisible(m_pCursorPane, true);
            m_HoleAnim.SetFrame(0.0f);
            m_MiiNodes[m_SelectedMii].m_IsActive = false;
        }
    } else if (miiControl.IsSelectOkDone()) {
        m_MiiNodes[m_SelectedMii].m_IsActive = false;
        miiControl.Reset();
    } else if (buttons.IsSelectOkDone()) {
        if (buttons.GetDecidedIndex() == Control2Button::BUTTON_RIGHT) {
            BsMenuMgr::s_SelectedSlot = m_Rooms[m_Room].indices[m_SelectedMii];
        }
        BsMenuMgr::s_Result = buttons.GetDecidedIndex();
        Change(&BsMenuMiiSelect::State_ButtonOut);
    }

    // Confirm only with a Mii
    if (m_SelectedMii != -1) {
        if (m_IsConfirmDisabled) {
            m_IsConfirmDisabled = false;
            buttons.SetButtonDisabled(Control2Button::BUTTON_RIGHT, false);
        }
    } else if (m_IsConfirmDisabled != true) {
        m_IsConfirmDisabled = true;
        buttons.SetButtonDisabled(Control2Button::BUTTON_RIGHT, true);
    }
    // (the original tests the out animation here)
    if (m_pCursorPane->IsVisible() && !m_OutAnim.IsDone()) {
        m_HoleAnim.IncreaseFrame();
        m_Layout.m_IsAnimationChanged = true;
    }
}

// 0x002894D0 (name from the table)
void BsMenuMiiSelect::Trans_RoomChange()
{
    m_Layout.BindAnimation(&m_ColorAnim, m_Layout.FindGroup("G_color"), false);
    m_ColorAnim.SetFrame(m_Room);
    m_Layout.ssys::ma::lyt::Layout::Animate();
    m_Layout.UnbindAnimation(&m_ColorAnim, m_Layout.FindGroup("G_color"), false);
    SetupRoom(m_Room);
    m_MiiControl.Reset();
    m_MiiControl.ResetSelectAll();
    m_SelectedMii = -1;
    m_RoomNodes[m_Room].m_IsActive = false;
}

// 0x00289594 (name from the table)
void BsMenuMiiSelect::Trans_Select()
{
    // empty (in the original too)
}

// 0x00289598 (name after the RTTI)
oml::framework::Result BsMenuMiiSelect::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
    m_NameWindow.Draw();
    m_Button.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002895D0 (name after the RTTI)
oml::framework::Result BsMenuMiiSelect::Initialize()
{
    bool isRead = m_Reader.ReadArc("Layout/Menu/mii.arc");
    isRead &= m_NameWindow.ReadArchive();
    if (!(m_Button.ReadArchive() & isRead)) {
        return oml::framework::RESULT_RETRY;
    }
    m_NameWindow.Setup(NULL);
    m_Button.Setup();
    m_Layout.m_pArcReader = &m_Reader;
    m_Layout.Build("mii_select_00.bclyt", NULL, CMD_CACHE_SIZE);
    m_Layout.m_Layer = LAYER;
    m_InAnim.Initialize("mii_select_00_in.bclan", &m_Reader);
    m_OutAnim.Initialize("mii_select_00_out.bclan", &m_Reader);
    for (s32 i = 0; i < MII_NUM; i++) {
        m_NgAnims[i].Initialize("mii_select_00_ng.bclan", &m_Reader);
    }
    Setup();
    Start("BsMenuMiiSelect", s_StateInfos, 7);
    return oml::framework::RESULT_SUCCESS;
}

// 0x002897AC (name after the RTTI)
oml::framework::Result BsMenuMiiSelect::Calc()
{
    m_Layout.m_IsAnimationChanged = false;
    Call();
    m_RoomControl.Update();
    m_MiiControl.Update();
    m_NameWindow.Update();
    m_Button.Update();
    if (m_Layout.m_IsAnimationChanged) {
        m_Layout.Animate();
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00289890 (name after the RTTI)
oml::framework::Result BsMenuMiiSelect::Finalize()
{
    for (s32 i = 0; i < MII_NUM; i++) {
        m_Textures[i].DestroyDynamic();
    }
    m_Button.Finalize();
    m_Reader.Clear();
    m_Layout.UnbindAllAnimation();
    m_NameWindow.Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002898F0 (name is ours)
void BsMenuMiiSelect::Setup()
{
    Control2Button& buttons = m_Button.m_Control;
    buttons.SetDecide(false, true);
    buttons.SetText(SYS_2D_UI_BUTTON_QUIT, SYS_2D_UI_BUTTON_CONFIRM, "SYS_2D_UI");
    buttons.SetInput(BsMenuMgr::INPUT_B, 0);
    buttons.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR |
                       ButtonActionControl::ENABLE_NODE_SHORTCUT;
    BsMenuMgr::s_Result = BsMenuMgr::RESULT_NONE;

    // the rooms
    ButtonActionControl::Description roomDesc = {&m_Reader,
                                                 &m_Layout,
                                                 NULL,
                                                 "mii_select_00_touch.bclan",
                                                 "mii_select_00_select.bclan",
                                                 "mii_select_00_touch_ok.bclan",
                                                 "mii_select_00_select_ok.bclan",
                                                 CONTROL_CURSOR_TIMER,
                                                 NULL};
    m_RoomControl.Initialize(roomDesc, NULL);
    for (s32 i = 0; i < ROOM_NUM; i++) {
        ButtonActionNode::Info info = {m_Layout.FindPane(s_RoomButtonPanes[i]),
                                       m_Layout.FindGroup(s_RoomButtonGroups[i]), nn::math::VEC2(0.0f, 0.0f), 0, i,
                                       NULL};
        MyButtonActionNode& node = m_RoomNodes[i];
        node.Initialize(info);
        node.m_Se = SE_SYS_MII_PAGE_BTN_ACTIVE;
        node.m_SoundEnabled = true;
        node.m_SoundMode = false;
        node.m_SeOk = SE_SYS_MII_PAGE_BTN_SELECTED;
        node.m_OkSoundEnabled = true;
        m_RoomControl.AddNode(&node, true);
    }
    m_RoomControl.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;

    // the Miis of a room
    ButtonActionControl::Description miiDesc = {&m_Reader,
                                                &m_Layout,
                                                NULL,
                                                "mii_select_00_touch.bclan",
                                                "mii_select_00_select.bclan",
                                                "mii_select_00_touch_ok.bclan",
                                                "mii_select_00_select_ok.bclan",
                                                CONTROL_CURSOR_TIMER,
                                                NULL};
    m_MiiControl.Initialize(miiDesc, NULL);
    for (s32 i = 0; i < MII_NUM; i++) {
        ButtonActionNode::Info info = {m_Layout.FindPane(s_MiiButtonPanes[i]),
                                       m_Layout.FindGroup(s_MiiButtonGroups[i]), nn::math::VEC2(0.0f, 0.0f), 0, i,
                                       NULL};
        MyButtonActionNode& node = m_MiiNodes[i];
        node.Initialize(info);
        node.m_Se = SE_SYS_MII_ICON_ACTIVE;
        node.m_SoundEnabled = true;
        node.m_SoundMode = false;
        node.m_SeOk = SE_SYS_MII_ICON_MARKING_ON;
        node.m_OkSoundEnabled = true;
        m_MiiControl.AddNode(&node, true);
    }
    m_MiiControl.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;

    m_ColorAnim.Initialize("mii_select_00_color.bclan", &m_Reader);
    m_HoleAnim.Initialize("mii_select_00_on_itm_hole.bclan", &m_Reader);
    m_IconAnim.Initialize("mii_select_00_kind_mii_icon.bclan", &m_Reader);

    // the textures of the icons
    for (s32 i = 0; i < ROOM_NUM; i++) {
        m_Rooms[i].num = 0;
        nw::gfx::res::ResImageTexture::DynamicDescription description;
        description.height = ICON_TEXTURE_SIZE;
        description.width = ICON_TEXTURE_SIZE;
        description.mipmapLevels = 1;
        description.locationFlag = nw::gfx::res::ResTexture::LOCATION_VRAM_A;
        description.pLocationAddress = NULL;
        description.format = nw::gfx::res::ResTexture::FORMAT_RGBA4;
        description.isCleared = true;
        description.isAllocated = true;
        m_Textures[i] =
            nw::gfx::res::ResImageTexture::CreateDynamic(description, ssys::ma::lyt::GetDeviceAllocator());
    }

    // the official Miis go to their rooms
    for (u16 index = 0; index < OFFICIAL_MII_NUM; index++) {
        if (!cfl::IsAvailableOfficialData(index)) {
            continue;
        }
        CFLAdditionalInfo info;
        if (CFL_GetAdditionalInfo(&info, 0, NULL, index, false) != 0) {
            continue;
        }
        m_Rooms[info.pageIndex].indices[m_Rooms[info.pageIndex].num] = index;
        m_Rooms[info.pageIndex].infos[m_Rooms[info.pageIndex].num] = info;
        m_Rooms[info.pageIndex].num++;
    }
    // the room buttons show how many Miis they have
    for (s32 i = 0; i < ROOM_NUM; i++) {
        m_Layout.BindAnimation(&m_IconAnim, m_Layout.FindGroup(s_RoomIconGroups[i]), false);
        m_IconAnim.SetFrame(static_cast<u32>(m_Rooms[i].num));
        m_Layout.ssys::ma::lyt::Layout::Animate();
        m_Layout.UnbindAnimation(&m_IconAnim, m_Layout.FindGroup(s_RoomIconGroups[i]), false);
    }

    m_pCursorPane = m_Layout.FindPane("P_mii_crsl");
    SetFlagVisible(m_pCursorPane, false);
    m_Layout.BindAnimation(&m_HoleAnim, m_Layout.FindGroup("G_slct"), false);
    m_HoleAnim.SetFrame(0.0f);
    m_Room = 0;
    m_SelectedMii = -1;
    SetupRoom(0);
    BsMenuMgr::Get()->m_pBsHandCursor->Disable();
}

// 0x00289F3C (name after the RTTI)
BsMenuMiiSelect::BsMenuMiiSelect()
    : m_pCursorPane(NULL), m_Room(0), m_SelectedMii(-1), m_NameMii(-1), m_NextNameMii(-1), m_IsConfirmDisabled(true)
{
}

// 0x0028A118 (name after the RTTI)
// 0x0028A108 (deleting dtor)
// 0x00777678 (thunk)
// 0x00777664 (deleting thunk)
BsMenuMiiSelect::~BsMenuMiiSelect()
{
    // (only the members are destroyed)
}
