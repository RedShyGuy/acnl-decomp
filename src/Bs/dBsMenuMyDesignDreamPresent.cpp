#include "Bs/dBsMenuMyDesignDreamPresent.h"
#include "event/event_Extern.h"
#include "Player/dPlayerApi.h"

#include "Bs/dBsMenuBg.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuMyDesignExtern.h"
#include "Bank/bank_Extern.h"
#include "Bs/dBsMenuTab.h"
#include "field/dField.h"
#include "field/field_Extern.h"
#include "font/dMgr.h"
#include "netgame/dGameFunctions.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "Other/dControl2Button.h"
#include "Other/dFormatBuffer.h"
#include "Other/dHeapInit.h"
#include "Other/dPaneVisible.h"
#include "script/dDesignWords.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DUiLabel.h"
#include "script/dWordNumDigit.h"
#include "sead/seadExpHeap.h"
#include "sead/seadSafeStringBase.h"
#include "sead/seadVector2.h"
#include "Sound/dSoundLabel.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvStrc.h"
#include "Sv/dSvTown.h"

extern const nn::math::VEC3 VEC3_ZERO;

namespace {
// the kind of the menu and the frame of the character icon of the title (ComTitle::Set)
const s32 TITLE_KIND = 94;
const s32 TITLE_ICON = 15;
// the command cache of the layouts
const u32 CMD_CACHE_SIZE = 0x5000;
// the heap and the textures of the icons (32x32, RGBA4)
const u32 ICON_HEAP_SIZE = 0xF000;
const s32 ICON_TEXTURE_SIZE = 32;
// the players of the town and the rooms of a house
const u32 TOWN_PLAYER_NUM = 4;
const u32 ROOM_NUM = 6;
const u32 DESIGN_STAND_NUM = 8;
const u32 ABLE_DISPLAY_NUM = 8;
const s32 VILLAGER_NUM = 10;
// the units of a room per layer
const s32 ROOM_UNITS_0 = 10;
const s32 ROOM_UNITS_1 = 8;
// a design stand without a place
const u32 NO_POSITION = 0xFFFFFFFF;

// the node looks pressed
DECOMP_ALWAYS_INLINE void ShowPressed(MyDesignDragIconNode& node)
{
    node.m_IsPressed = true;
    node.Animate(node.m_TouchOk, node.m_IsPressed);
    node.Animate(node.m_SelectOk, node.m_IsPressed);
}

} // namespace

// 0x00950FE8
u32 BsMenuMyDesignDreamPresent::s_DesignNum;
// 0x0099360C
const SvMyDesign* BsMenuMyDesignDreamPresent::s_Designs[BsMenuMyDesignDreamPresent::DESIGN_MAX];
// 0x00950FEC
const char* BsMenuMyDesignDreamPresent::s_ArrowPaneNames[2] = {"B_allo_T", "B_allo_B"};
// 0x00950FF4
const char* BsMenuMyDesignDreamPresent::s_ArrowGroupNames[2] = {"G_allo_T_00", "G_allo_B_00"};
// 0x0085305C
const u32 BsMenuMyDesignDreamPresent::s_ArrowInputs[2] = {BsMenuMgr::INPUT_DPAD_UP, BsMenuMgr::INPUT_DPAD_DOWN};

// 0x008530F8
const BsMenuMyDesignDreamPresent::Info BsMenuMyDesignDreamPresent::s_StateInfos[10] = {
    {"入場", &BsMenuMyDesignDreamPresent::Trans_SlotIn, &BsMenuMyDesignDreamPresent::State_SlotIn},
    {"退場", &BsMenuMyDesignDreamPresent::Trans_SlotOut, &BsMenuMyDesignDreamPresent::State_SlotOut},
    {"監視処理", &BsMenuMyDesignDreamPresent::Trans_SlotMain, &BsMenuMyDesignDreamPresent::State_SlotMain},
    {"入場", &BsMenuMyDesignDreamPresent::Trans_PresentIn, &BsMenuMyDesignDreamPresent::State_PresentIn},
    {"退場", &BsMenuMyDesignDreamPresent::Trans_PresentOut, &BsMenuMyDesignDreamPresent::State_PresentOut},
    {"監視処理", &BsMenuMyDesignDreamPresent::Trans_PresentMain, &BsMenuMyDesignDreamPresent::State_PresentMain},
    {"ページ切り替え", &BsMenuMyDesignDreamPresent::Trans_ChangePage, &BsMenuMyDesignDreamPresent::State_ChangePage},
    {"ボタン入場", &BsMenuMyDesignDreamPresent::Trans_ButtonIn, &BsMenuMyDesignDreamPresent::State_ButtonIn},
    {"ボタン退場", &BsMenuMyDesignDreamPresent::Trans_ButtonOut, &BsMenuMyDesignDreamPresent::State_ButtonOut},
    {"何もしない", &BsMenuMyDesignDreamPresent::Trans_None, &BsMenuMyDesignDreamPresent::State_None},
};

// (inline in Trans_PresentIn and Trans_ChangePage)
DECOMP_ALWAYS_INLINE void BsMenuMyDesignDreamPresent::UpdatePageTexts()
{
    script::WordNumDigit word;
    word.Func312CD4(m_Page, 10, 10, 4);
    m_PageText.SetText(&word);
    m_PageText.CommitText();
    word.Func312CD4(m_PageNum, 10, 10, 4);
    m_PageNumText.SetText(&word);
    m_PageNumText.CommitText();
}

// (inline in CollectHouseDesigns)
DECOMP_ALWAYS_INLINE void BsMenuMyDesignDreamPresent::AddItemDesign(const SvFgName* item)
{
    if (item->IsEmpty()) {
        return;
    }
    if (item->Func30F704()) {
        AddDesign(static_cast<const SvMyDesign*>(Func76AD48(item)));
        return;
    }
    if (!item->Func3132A8()) {
        return;
    }
    u8 isPlayer;
    u32 player;
    u32 slot;
    if (!item->Func76D2A4(&isPlayer, &player, &slot) || isPlayer == 0) {
        return;
    }
    const SvPlayer* owner = GetGardenPlus()->data.players.Get(static_cast<u8>(player));
    if (owner == NULL) {
        return;
    }
    AddDesign(owner->designs.GetDesign(slot));
}

// 0x0034024C 入場
void BsMenuMyDesignDreamPresent::State_SlotIn()
{
    if (!m_ScrnInAnim.IsDone() || m_Title.IsBusy()) {
        m_ScrnInAnim.IncreaseFrame();
        return;
    }
    m_ScrnLayout.UnbindAnimation(&m_ScrnInAnim);
    Change(&BsMenuMyDesignDreamPresent::State_ButtonIn);
}

// 0x003402B0 入場
void BsMenuMyDesignDreamPresent::State_PresentIn()
{
    if (!m_ChangeInAnim.IsDone() || m_Title.IsBusy()) {
        m_ChangeInAnim.IncreaseFrame();
        return;
    }
    m_ChangeLayout.UnbindAnimation(&m_ChangeInAnim);
    Change(&BsMenuMyDesignDreamPresent::State_ButtonIn);
}

// 0x00340314 入場
void BsMenuMyDesignDreamPresent::Trans_SlotIn()
{
    m_IsSlotScreen = true;
    m_ScrnLayout.BindAnimation(&m_ScrnInAnim);
    m_ScrnInAnim.SetFrame(0.0f);
    BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_DESIGN);
    m_Title.Set(TITLE_KIND, TITLE_ICON, SYS_2D_UI_TITLE_SAVE_WHERE);
    m_Title.StartIn();
    m_SlotControl.UnselectActive();
    m_SlotControl.Reset();
    m_SlotGroup.HideMarker();
    if (m_SelectedSlot != -1) {
        m_SlotNodes[m_SelectedSlot].Select(false, false);
        m_SlotNodes[m_SelectedSlot].m_IsActive = true;
        m_SelectedSlot = -1;
    }
}

// 0x00340408 入場
void BsMenuMyDesignDreamPresent::Trans_PresentIn()
{
    m_IsSlotScreen = false;
    m_SelectedNode = -1;
    m_ChangeLayout.BindAnimation(&m_ChangeInAnim);
    m_ChangeInAnim.SetFrame(0.0f);
    BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_DESIGN);
    m_Title.Set(TITLE_KIND, TITLE_ICON, SYS_2D_UI_TITLE_TAKE_DESIGN);
    m_Title.StartIn();
    m_SelectedDesign = -1;
    m_Page = 1;
    UpdatePageTexts();
    UpdatePage();
    m_PresentControl.UnselectActive();
    m_PresentControl.Reset();
    m_PresentGroup.HideMarker();
}

// 0x00340564 (name is ours)
void BsMenuMyDesignDreamPresent::CollectHouseDesigns()
{
    for (u32 i = 0; i < TOWN_PLAYER_NUM; i++) {
        SvPlayerHouse* house = GetGardenPlus()->data.townData.playerHouses.Get(static_cast<u8>(i));
        for (u32 r = 0; r < ROOM_NUM; r++) {
            void* room = Func30521C(house, static_cast<u8>(r));
            if (!Func305240(room)) {
                continue;
            }
            const SvFgName* wallpaper = static_cast<const SvRoom*>(room)->GetWallpaper();
            if (wallpaper->Func30F704()) {
                AddDesign(static_cast<const SvMyDesign*>(Func76AD48(wallpaper)));
            }
            const SvFgName* flooring = static_cast<const SvRoom*>(room)->GetFlooring();
            if (flooring->Func30F704()) {
                AddDesign(static_cast<const SvMyDesign*>(Func76AD48(flooring)));
            }
            for (s32 x = 0; x < ROOM_UNITS_0; x++) {
                for (s32 z = 0; z < ROOM_UNITS_0; z++) {
                    AddItemDesign(static_cast<const SvRoom*>(room)->Func721010(x, z, 0));
                }
            }
            for (s32 x = 0; x < ROOM_UNITS_1; x++) {
                for (s32 z = 0; z < ROOM_UNITS_1; z++) {
                    AddItemDesign(static_cast<const SvRoom*>(room)->Func721010(x, z, 1));
                }
            }
        }
    }
}

// 0x003407EC 退場
void BsMenuMyDesignDreamPresent::State_SlotOut()
{
    if (!m_ScrnOutAnim.IsDone() || m_Title.IsBusy()) {
        m_ScrnOutAnim.IncreaseFrame();
        return;
    }
    m_ScrnLayout.UnbindAnimation(&m_ScrnOutAnim);
    if (m_Buttons.m_Control.GetPressedIndex() != Control2Button::BUTTON_RIGHT) {
        Stop();
        BsMenuMgr::s_Result = 0;
        Change(&BsMenuMyDesignDreamPresent::State_None);
        return;
    }
    Change(&BsMenuMyDesignDreamPresent::State_PresentIn);
}

// 0x0034088C 退場
void BsMenuMyDesignDreamPresent::State_PresentOut()
{
    if (!m_ChangeOutAnim.IsDone() || m_Title.IsBusy()) {
        m_ChangeOutAnim.IncreaseFrame();
        return;
    }
    m_ChangeLayout.UnbindAnimation(&m_ChangeOutAnim);
    if (m_Buttons.m_Control.GetPressedIndex() != Control2Button::BUTTON_RIGHT) {
        Change(&BsMenuMyDesignDreamPresent::State_SlotIn);
        return;
    }
    Stop();
    BsMenuMgr::s_Result = 1;
    Change(&BsMenuMyDesignDreamPresent::State_None);
}

// 0x00340934 退場
void BsMenuMyDesignDreamPresent::Trans_SlotOut()
{
    BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_BACK);
    m_ScrnLayout.BindAnimation(&m_ScrnOutAnim);
    m_ScrnOutAnim.SetFrame(0.0f);
    m_Title.StartOut();
    if (m_NameWindow.m_IsShown) {
        m_NameWindow.Hide();
    }
    if (m_Buttons.m_Control.GetPressedIndex() != Control2Button::BUTTON_RIGHT) {
        ButtonActionControl::DisableHandCursor();
    }
}

// 0x003409B4 退場
void BsMenuMyDesignDreamPresent::Trans_PresentOut()
{
    m_ChangeLayout.BindAnimation(&m_ChangeOutAnim);
    m_ChangeOutAnim.SetFrame(0.0f);
    BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_BACK);
    m_Title.StartOut();
    if (m_NameWindow.m_IsShown) {
        m_NameWindow.Hide();
    }
    ButtonActionControl* buttons = &m_Buttons.m_Control;
    if (buttons->GetPressedIndex() == Control2Button::BUTTON_RIGHT) {
        // the design of the slot comes off if the player wears it
        PlayerTakeOffDesign(g_PlayerWork.own.pPlayer->designs.GetOrderedIndex(static_cast<u8>(m_SelectedSlot)));
    }
    if (buttons->GetPressedIndex() == Control2Button::BUTTON_RIGHT) {
        ButtonActionControl::DisableHandCursor();
    }
}

// 0x00340A7C (name is ours)
void BsMenuMyDesignDreamPresent::AddDesign(const SvMyDesign* design)
{
    if (design == NULL) {
        return;
    }
    for (u32 i = 0; i < TOWN_PLAYER_NUM; i++) {
        SvPlayer* player = netgame::Func3038EC(static_cast<u8>(i));
        if (player == NULL || !player->playerInfo.IsSamePersonalId(&design->creatorData)) {
            continue;
        }
        for (u32 j = 0; j < s_DesignNum; j++) {
            if (s_Designs[j] == design) {
                return;
            }
        }
        s_Designs[s_DesignNum] = design;
        s_DesignNum++;
        return;
    }
}

// 0x00340B54 何もしない
void BsMenuMyDesignDreamPresent::State_None()
{
    // empty (in the original too)
}

// 0x00340B58 ページ切り替え
void BsMenuMyDesignDreamPresent::State_ChangePage()
{
    if (m_pScrollAnim->IsDone() && m_PresentControl.IsSelectOkDone()) {
        m_ChangeLayout.UnbindAnimation(m_pScrollAnim);
        m_PresentControl.UnselectCurrent();
        m_PresentControl.Reset();
        Change(&BsMenuMyDesignDreamPresent::State_PresentMain);
        return;
    }
    // the designs change in the first frame
    if (m_pScrollAnim->m_Frame == 0.0f) {
        UpdatePage();
    }
    m_pScrollAnim->IncreaseFrame();
}

// 0x00340BE8 監視処理
void BsMenuMyDesignDreamPresent::State_SlotMain()
{
    DragIconControl* control = &m_SlotControl;
    if (control->UpdateNameWindow(&m_NameWindow, &m_NameIndex, &m_PendingNameIndex, &DragIconControl::GetNameIndex)) {
        DesignWords words(m_SlotNodes[m_NameIndex].m_pDesign);
        m_NameWindow.Open(&words.title, m_SlotNodes[m_NameIndex].GetParentPane(), &VEC3_ZERO);
    }
    ControlButtonBase* buttons = &m_Buttons.m_Control;
    if (control->IsSelectOkDone()) {
        m_SelectedSlot = control->GetPressedIndex();
        m_SlotNodes[m_SelectedSlot].m_IsActive = false;
        control->Reset();
        ShowPressed(m_SlotNodes[m_SelectedSlot]);
    } else if (control->IsSelectingOk()) {
        const s32 selected = control->GetSelectedIndex();
        if (m_SelectedSlot != -1) {
            m_SlotNodes[m_SelectedSlot].Select(false, false);
            m_SlotNodes[m_SelectedSlot].m_IsActive = true;
        }
        m_SlotNodes[selected].DragIconNode::SetDropMarker(true);
        buttons->SetButtonDisabled(Control2Button::BUTTON_RIGHT, false);
    }
    if (buttons->IsSelectOkDone()) {
        m_IsBusy = true;
        Change(&BsMenuMyDesignDreamPresent::State_ButtonOut);
    }
}

// 0x00340E5C 監視処理
void BsMenuMyDesignDreamPresent::State_PresentMain()
{
    DragIconControl* control = &m_PresentControl;
    if (control->UpdateNameWindow(&m_NameWindow, &m_NameIndex, &m_PendingNameIndex, &DragIconControl::GetNameIndex)) {
        DesignWords words(m_PresentNodes[m_NameIndex].m_pDesign);
        m_NameWindow.Open(&words.title, m_PresentNodes[m_NameIndex].GetParentPane(), &VEC3_ZERO);
    }
    ControlButtonBase* buttons = &m_Buttons.m_Control;
    if (control->IsSelectOkDone()) {
        m_SelectedNode = control->GetPressedIndex();
        m_PresentNodes[m_SelectedNode].m_IsActive = false;
        control->Reset();
        ShowPressed(m_PresentNodes[m_SelectedNode]);
    } else if (control->IsSelectingOk()) {
        const s32 selected = control->GetSelectedIndex();
        // the page arrows
        if (static_cast<u32>(selected) >= PAGE_SIZE) {
            Change(&BsMenuMyDesignDreamPresent::State_ChangePage);
            return;
        }
        if (m_SelectedNode != -1) {
            m_PresentNodes[m_SelectedNode].Select(false, false);
            m_PresentNodes[m_SelectedNode].m_IsActive = true;
        }
        m_PresentNodes[selected].DragIconNode::SetDropMarker(true);
        buttons->SetButtonDisabled(Control2Button::BUTTON_RIGHT, false);
        m_SelectedDesign = m_Page * PAGE_SIZE - PAGE_SIZE + selected;
    }
    if (buttons->IsSelectOkDone()) {
        m_IsBusy = true;
        Change(&BsMenuMyDesignDreamPresent::State_ButtonOut);
    }
}

// 0x003410F0 何もしない
void BsMenuMyDesignDreamPresent::Trans_None()
{
    // empty (in the original too)
}

// 0x003410F4 ページ切り替え
void BsMenuMyDesignDreamPresent::Trans_ChangePage()
{
    // the upper arrow (index PAGE_SIZE) goes back
    if (m_PresentControl.GetSelectedIndex() != PAGE_SIZE) {
        m_pScrollAnim = &m_ScrollUpAnim;
        m_Page++;
    } else {
        m_pScrollAnim = &m_ScrollDownAnim;
        m_Page--;
    }
    if (m_Page < 1) {
        m_Page = m_PageNum;
    } else if (m_Page > m_PageNum) {
        m_Page = 1;
    }
    m_ChangeLayout.BindAnimation(m_pScrollAnim);
    m_pScrollAnim->SetFrame(0.0f);
    UpdatePageTexts();
    m_PresentGroup.HideMarker();
}

// 0x00341264 監視処理
void BsMenuMyDesignDreamPresent::Trans_SlotMain()
{
    m_IsBusy = false;
}

// 0x00341278 監視処理
void BsMenuMyDesignDreamPresent::Trans_PresentMain()
{
    m_IsBusy = false;
    if (m_NameWindow.IsWaiting()) {
        m_PendingNameIndex = -1;
        m_NameIndex = -1;
        if (m_NameWindow.m_IsShown == true) {
            m_NameWindow.Hide();
        }
    }
}

// 0x003412E0 ボタン入場
void BsMenuMyDesignDreamPresent::State_ButtonIn()
{
    if (m_Buttons.m_Control.IsBusy()) {
        return;
    }
    m_NameIndex = -1;
    m_PendingNameIndex = -1;
    if (m_IsSlotScreen) {
        Change(&BsMenuMyDesignDreamPresent::State_SlotMain);
    } else {
        Change(&BsMenuMyDesignDreamPresent::State_PresentMain);
    }
}

// 0x00341354 ボタン入場
void BsMenuMyDesignDreamPresent::Trans_ButtonIn()
{
    Control2Button* buttons = &m_Buttons.m_Control;
    buttons->StartIn();
    if (m_IsSlotScreen) {
        buttons->SetText(SYS_2D_UI_BACK, SYS_2D_UI_BUTTON_NEXT, "SYS_2D_UI");
        buttons->SetDecide(false, true);
        buttons->SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE);
    } else {
        buttons->SetText(SYS_2D_UI_BUTTON_BACK, SYS_2D_UI_BUTTON_CONFIRM, "SYS_2D_UI");
        buttons->SetDecide(false, true);
        buttons->SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
    }
    buttons->SetButtonDisabled(Control2Button::BUTTON_RIGHT, true);
    buttons->AnimateButtons();
}

// 0x0034141C ボタン退場
void BsMenuMyDesignDreamPresent::State_ButtonOut()
{
    if (m_Buttons.m_Control.IsBusy()) {
        return;
    }
    if (m_IsSlotScreen) {
        Change(&BsMenuMyDesignDreamPresent::State_SlotOut);
    } else {
        Change(&BsMenuMyDesignDreamPresent::State_PresentOut);
    }
}

// 0x0034147C ボタン退場
void BsMenuMyDesignDreamPresent::Trans_ButtonOut()
{
    m_Buttons.m_Control.StartOut();
}

// 0x00341488 (name is ours)
void BsMenuMyDesignDreamPresent::CollectDesigns()
{
    s_DesignNum = 0;
    AddDesign(&GetGardenData()->townData.townFlag);
    for (u32 i = 0; i < TOWN_PLAYER_NUM; i++) {
        AddDesign(PlayerGetTopWearDesign(static_cast<PlayerSaveNumber>(static_cast<u8>(i))));
        AddDesign(PlayerGetHatDesign(static_cast<PlayerSaveNumber>(static_cast<u8>(i))));
        AddDesign(PlayerGetHeldItemDesign(static_cast<PlayerSaveNumber>(static_cast<u8>(i))));
    }
    SvDesignStand* stands = GetGardenPlus()->data.strcData.stands;
    for (u32 i = 0; i < DESIGN_STAND_NUM; i++) {
        SvDesignStand* stand = &stands[i];
        AddDesign(stand->xCoord != NO_POSITION && stand->yCoord != NO_POSITION ? &stand->pattern : NULL);
    }
    SvAbleDisplays* displays = &GetGardenPlus()->data.townData.shops.ableSisters.displays;
    for (u32 i = 0; i < ABLE_DISPLAY_NUM; i++) {
        AddDesign(displays->GetDesign(i));
    }
    CollectHouseDesigns();
    // the designs on the field
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field != NULL) {
        const u32 width = field->GetUnitWidth();
        const u32 height = field->GetUnitHeight();
        for (u32 z = 0; z < height; z++) {
            for (u32 x = 0; x < width; x++) {
                const SvFgName* item = field->GetFg(x, z, 0);
                if (item != NULL && item->Func30F704()) {
                    AddDesign(static_cast<const SvMyDesign*>(Func76AD48(item)));
                }
            }
        }
    }
    // the shirts of the villagers
    u8* npcs = reinterpret_cast<u8*>(GetGardenPlus()->data.npcData.villagers.npcs);
    for (s32 i = 0; i < VILLAGER_NUM; i++) {
        SvNpc* npc = static_cast<SvNpc*>(event::Func300928(npcs, i));
        if (npc == NULL) {
            continue;
        }
        const SvFgName shirt(npc->shirt);
        if (!shirt.IsEmpty() && shirt.Func30F704()) {
            AddDesign(static_cast<const SvMyDesign*>(Func76AD48(&shirt)));
        }
    }
}

// 0x003416B4 slot 0x30
oml::framework::Result BsMenuMyDesignDreamPresent::Draw()
{
    DragIconControl* control;
    if (m_IsSlotScreen) {
        m_ScrnLayout.Animate();
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_ScrnLayout, true);
        control = &m_SlotControl;
    } else {
        m_ChangeLayout.Animate();
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_ChangeLayout, true);
        control = &m_PresentControl;
    }
    control->DrawDraggedIcons();
    m_Buttons.Draw();
    m_Title.Draw();
    m_NameWindow.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00341744 slot 0x0C
oml::framework::Result BsMenuMyDesignDreamPresent::Initialize()
{
    bool isRead = m_Reader.ReadArc("Layout/mydsnWin/m_design.arc");
    isRead &= m_Title.ReadArchive();
    isRead &= m_Buttons.ReadArchive();
    if (!(m_NameWindow.ReadArchive() & isRead)) {
        return oml::framework::RESULT_RETRY;
    }
    switch (m_InitStep) {
    case 0: {
        font::Mgr* fonts = font::Mgr::s_pInstance;
        m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                        fonts->GetFont(font::GARDEN_MSG_16));
        m_ChangeLayout.m_pArcReader = &m_Reader;
        g_FormatBuffer.format("%s.bclyt", "m_design_change");
        m_ChangeLayout.Build(g_FormatBuffer.getCString(), NULL, CMD_CACHE_SIZE);
        break;
    }
    case 1:
        m_ScrnLayout.m_pArcReader = &m_Reader;
        g_FormatBuffer.format("%s.bclyt", "m_design_scrn");
        m_ScrnLayout.Build(g_FormatBuffer.getCString(), NULL, CMD_CACHE_SIZE);
        SetFlagVisible(m_ScrnLayout.FindPane("N_Mii"), false);
        break;
    case 2:
        m_Title.Setup();
        m_NameWindow.Setup(NULL);
        m_Buttons.Setup();
        break;
    case 3: {
        InitializeAnimations();
        m_PresentControl.InitializeDrag();
        m_PresentControl.m_IsDragEnabled = false;
        m_SlotControl.InitializeDrag();
        m_SlotControl.m_IsDragEnabled = false;
        DragIconGroup::SetupArg presentArg = {
            &m_Reader,
            &m_ChangeLayout,
            m_ChangeLayout.FindPane("N_dsgn_crsl"),
            NULL,
            "m_design_change_on_itm_hole.bclan",
            &m_Reader,
            "m_design_icon_touch.bclan",
            "m_design_icon_select.bclan",
            "m_design_icon_touch_ok.bclan",
            "m_design_icon_select_ok.bclan",
            "m_design_icon_catch.bclan",
        };
        m_PresentGroup.Setup(presentArg);
        DragIconGroup::SetupArg slotArg = {
            &m_Reader,
            &m_ScrnLayout,
            m_ScrnLayout.FindPane("N_dsgn_crsl"),
            NULL,
            "m_design_scrn_on_itm_hole.bclan",
            &m_Reader,
            "m_design_icon_touch.bclan",
            "m_design_icon_select.bclan",
            "m_design_icon_touch_ok.bclan",
            "m_design_icon_select_ok.bclan",
            "m_design_icon_catch.bclan",
        };
        m_SlotGroup.Setup(slotArg);
        DragIconGroup::SetupArg arrowArg = {
            &m_Reader,
            &m_ChangeLayout,
            NULL,
            NULL,
            NULL,
            &m_Reader,
            "m_design_change_touch.bclan",
            "m_design_change_select.bclan",
            "m_design_change_touch_ok.bclan",
            "m_design_change_select_ok.bclan",
            NULL,
        };
        m_ArrowGroup.Setup(arrowArg);
        m_ArrowGroup.m_IsDragEnabled = false;
        m_ArrowGroup.m_IsDropEnabled = false;
        break;
    }
    case 4: {
        const sead::SafeStringBase<char> name("BsMenuMyDesignDreamPresent");
        m_Allocator.CreateExpHeap(ICON_HEAP_SIZE, HeapInit::s_pStageHeap, name, sead::Heap::HEAP_DIRECTION_FORWARD,
                                  false);
        nw::gfx::res::ResImageTexture::DynamicDescription description;
        description.height = ICON_TEXTURE_SIZE;
        description.width = ICON_TEXTURE_SIZE;
        description.mipmapLevels = 1;
        description.locationFlag = nw::gfx::res::ResTexture::LOCATION_VRAM_A;
        description.pLocationAddress = NULL;
        description.format = nw::gfx::res::ResTexture::FORMAT_RGBA4;
        description.isCleared = false;
        description.isAllocated = true;
        for (u32 i = 0; i < SLOT_NUM; i++) {
            MyDesignDragIconNode* node = &m_SlotNodes[i];
            node->Setup(i, &m_Reader);
            node->m_Texture = nw::gfx::res::ResImageTexture::CreateDynamic(description, &m_Allocator);
            SvPlayerDesigns* designs = &g_PlayerWork.own.pPlayer->designs;
            node->m_pDesign = designs->GetDesign(designs->GetOrderedIndex(static_cast<u8>(i)));
            node->Refresh();
            node->MyDesignDragIconNode::SetSounds(false);
            g_FormatBuffer.format("%s_%02d", "B_dsgn", i);
            m_SlotGroup.AddNode(static_cast<DragIconNode*>(node), m_ScrnLayout.FindPane(g_FormatBuffer.getCString()));
        }
        m_SlotControl.AddGroup(&m_SlotGroup);
        break;
    }
    case 5: {
        m_Page = 1;
        m_PageNum = 1 + (s_DesignNum - 1) / PAGE_SIZE;
        nw::gfx::res::ResImageTexture::DynamicDescription description;
        description.height = ICON_TEXTURE_SIZE;
        description.width = ICON_TEXTURE_SIZE;
        description.mipmapLevels = 1;
        description.locationFlag = nw::gfx::res::ResTexture::LOCATION_VRAM_A;
        description.pLocationAddress = NULL;
        description.format = nw::gfx::res::ResTexture::FORMAT_RGBA4;
        description.isCleared = false;
        description.isAllocated = true;
        for (u32 i = 0; i < PAGE_SIZE; i++) {
            MyDesignDragIconNode* node = &m_PresentNodes[i];
            node->Setup(i, &m_Reader);
            node->m_Texture = nw::gfx::res::ResImageTexture::CreateDynamic(description, &m_Allocator);
            const u32 index = m_Page * PAGE_SIZE - PAGE_SIZE + i;
            node->m_pDesign = index < s_DesignNum ? const_cast<SvMyDesign*>(s_Designs[index]) : NULL;
            node->Refresh();
            node->MyDesignDragIconNode::SetSounds(false);
            g_FormatBuffer.format("%s_%02d", "B_dsgn", i);
            m_PresentGroup.AddNode(static_cast<DragIconNode*>(node),
                                   m_ChangeLayout.FindPane(g_FormatBuffer.getCString()));
        }
        m_PresentControl.AddGroup(&m_PresentGroup);
        if (s_DesignNum > PAGE_SIZE) {
            for (u32 i = 0; i < 2; i++) {
                ButtonActionNode::Info info;
                info.pane = m_ChangeLayout.FindPane(s_ArrowPaneNames[i]);
                info.group = m_ChangeLayout.FindGroup(s_ArrowGroupNames[i]);
                info.pos.x = sead::Vector2<f32>::zero.x;
                info.pos.y = sead::Vector2<f32>::zero.y;
                info.input = s_ArrowInputs[i];
                info.index = i + PAGE_SIZE;
                info.cursorCallback = NULL;
                m_Arrows[i].Initialize(info);
                m_ArrowGroup.AddNode(&m_Arrows[i], NULL);
            }
        } else {
            SetFlagVisible(m_ChangeLayout.FindPane("N_allo_B"), false);
            SetFlagVisible(m_ChangeLayout.FindPane("N_allo_T"), false);
        }
        m_PresentControl.AddGroup(&m_ArrowGroup);
        m_PresentControl.m_Flags |= ButtonActionControl::ENABLE_BUTTON_SHORTCUT;
        m_PageNumText.SetTextBoxes(m_ChangeLayout.FindTextBox("T_page_B"), NULL);
        m_PageText.SetTextBoxes(m_ChangeLayout.FindTextBox("T_page_T"), NULL);
        Start("BsMenuMyDesignDreamPresent", s_StateInfos, 10);
        m_InitStep++;
        return oml::framework::RESULT_SUCCESS;
    }
    default:
        return oml::framework::RESULT_SUCCESS;
    }
    m_InitStep++;
    return oml::framework::RESULT_RETRY;
}

// 0x00341F5C slot 0x24
oml::framework::Result BsMenuMyDesignDreamPresent::Calc()
{
    DragIconControl* control = m_IsSlotScreen ? &m_SlotControl : &m_PresentControl;
    ButtonActionControl* buttons = &m_Buttons.m_Control;
    const bool isBusy = m_IsBusy || buttons->IsSelectOkDone() || buttons->IsSelectOkOngoing();
    if (isBusy) {
        control->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        control->m_Flags &= ~ButtonActionControl::DISABLED;
    }
    control->Update();
    const bool isDisabled = m_IsBusy || control->IsSelectOkDone() || control->IsSelectOkOngoing() ||
                            control->m_IsDragging;
    if (isDisabled) {
        buttons->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        buttons->m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_Buttons.Update();
    Call();
    m_Title.Update();
    m_NameWindow.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x003420F4 slot 0x18
oml::framework::Result BsMenuMyDesignDreamPresent::Finalize()
{
    m_ChangeLayout.UnbindAllAnimation();
    m_ScrnLayout.UnbindAllAnimation();
    if (BsMenuMgr::s_Result == 1) {
        // the chosen design is copied into the slot
        SvPlayerDesigns* designs = &SvGetCurrentPlayer()->designs;
        designs->SetDesign(designs->GetOrderedIndex(static_cast<u8>(m_SelectedSlot)), s_Designs[m_SelectedDesign]);
    }
    for (u32 i = 0; i < PAGE_SIZE; i++) {
        m_PresentNodes[i].m_Texture.DestroyDynamic();
    }
    for (u32 i = 0; i < SLOT_NUM; i++) {
        m_SlotNodes[i].m_Texture.DestroyDynamic();
    }
    m_PresentControl.Finalize();
    m_SlotControl.Finalize();
    m_Title.Finalize();
    m_NameWindow.Finalize();
    m_Buttons.Finalize();
    m_Allocator.DestroyHeap();
    m_Reader.Clear();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00342210 (name is ours)
void BsMenuMyDesignDreamPresent::InitializeAnimations()
{
    g_FormatBuffer.format("%s_%s.bclan", "m_design_change", "in");
    m_ChangeInAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "m_design_change", "out");
    m_ChangeOutAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "m_design_change", "scrl_up_in");
    m_ScrollUpAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "m_design_change", "scrl_dwn_in");
    m_ScrollDownAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "m_design_scrn", "in_title");
    m_ScrnInAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "m_design_scrn", "out_title");
    m_ScrnOutAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
}

// 0x00342378 (name is ours)
void BsMenuMyDesignDreamPresent::UpdatePage()
{
    m_SelectedNode = -1;
    for (u32 i = 0; i < PAGE_SIZE; i++) {
        const u32 index = m_Page * PAGE_SIZE - PAGE_SIZE + i;
        MyDesignDragIconNode* node = &m_PresentNodes[i];
        node->m_pDesign = index < s_DesignNum ? const_cast<SvMyDesign*>(s_Designs[index]) : NULL;
        node->Refresh();
        if (node->m_pDesign == NULL) {
            continue;
        }
        if (static_cast<s32>(m_Page * PAGE_SIZE - PAGE_SIZE + i) == m_SelectedDesign) {
            ShowPressed(*node);
            node->m_IsActive = false;
            node->DragIconNode::SetDropMarker(true);
            m_SelectedNode = i;
        } else {
            node->Select(false, false);
            node->m_IsActive = true;
        }
    }
}

// 0x003424B4 (name after the RTTI)
BsMenuMyDesignDreamPresent::BsMenuMyDesignDreamPresent()
    : m_pScrollAnim(NULL), m_PageNumText(2), m_PageText(2), m_Page(0), m_PageNum(0), m_NameIndex(-1),
      m_PendingNameIndex(-1), m_SelectedSlot(-1), m_SelectedNode(-1), m_SelectedDesign(-1), m_InitStep(0),
      m_IsSlotScreen(true), m_IsBusy(true)
{
}

// 0x00342794 slot 0x00
// 0x00342784 (deleting dtor)
// 0x00778008 (thunk)
// 0x00777FF4 (deleting thunk)
BsMenuMyDesignDreamPresent::~BsMenuMyDesignDreamPresent()
{
    // (only the members are destroyed)
}

// 0x007F2BC0
template oml::framework::Process* oml::framework::Process::Create<BsMenuMyDesignDreamPresent>();
