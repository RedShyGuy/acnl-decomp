#include "Bs/dBsMenuMyDesign.h"
#include "Player/dPlayerWork.h"
#include "ftr/dFtrApi.h"
#include "Player/dPlayerApi.h"
#include "Camera/camera_Api.h"

#include "Bs/dBsCharRoomViewMgr.h"
#include "Bs/dBsCommonDialog.h"
#include "Bs/dBsFtrMgr.h"
#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuItemExtern.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuMyDesignExtern.h"
#include "Bs/dBsMenuTab.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsSvMgr.h"
#include "bg/bg_Extern.h"
#include "cfl/dCfl.h"
#include "fgobj/dPlace.h"
#include "Item/dItemExtern.h"
#include "Item/dOutfitAccessor.h"
#include "netgame/netgame_Api.h"
#include "nn/gxlow/CTR/CTR_Api.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "nw/lyt/lyt_ArcResourceAccessor.h"
#include "nw/lyt/lyt_Material.h"
#include "nw/lyt/lyt_Picture.h"
#include "nw/lyt/lyt_TexMap.h"
#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "Player/player_Extern.h"
#include "script/dDesignWords.h"
#include "script/dMgr.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DUiLabel.h"
#include "script/dSysErrorLabel.h"
#include "script/dTalkSystem.h"
#include "sead/seadSafeStringBase.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/dAllocator.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "ssys/ma/lyt/lyt_Api.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvPlayer.h"
#include "Item/item_Api.h"

namespace {
// the actions of the choices (the data of the choices of BuildChoices; index into s_Actions)
enum Action
{
    ACTION_WEAR = 0,
    ACTION_PLACE_ON_WALL = 1,
    ACTION_DISPLAY_IN_ROOM = 2,
    ACTION_SPREAD_IN_ROOM = 3,
    ACTION_DISPLAY_ON_GROUND = 4,
    ACTION_REDESIGN = 5,
    ACTION_ERASE = 6,
    ACTION_QUIT = 7,
};
// the data of the choices of Wear (s_WearActions)
enum WearAction
{
    WEAR_CLOTHES = 0,
    WEAR_HAT = 1,
    WEAR_UMBRELLA = 2,
    WEAR_QUIT = 3,
};
// the data of the choices of Spread in Room (s_SpreadActions)
enum SpreadAction
{
    SPREAD_WALL = 0,
    SPREAD_WALL_ROTATED = 1,
    SPREAD_FLOOR = 2,
    SPREAD_FLOOR_ROTATED = 3,
    SPREAD_QUIT = 4,
};
// the data of the choices of Display in Room / Place on Wall (s_RoomActions, s_WallActions)
enum RoomAction
{
    ROOM_CLOTHES = 0,
    ROOM_HAT = 1,
    ROOM_UMBRELLA = 2,
    ROOM_PAINTING = 3,
    ROOM_QUIT = 4,
};
enum WallAction
{
    WALL_CLOTHES = 0,
    WALL_CANVAS = 1,
    WALL_QUIT = 2,
};
// the data of the choices of a dropped design (s_DropActions)
enum DropAction
{
    DROP_SWAP = 0,
    DROP_COPY = 1,
    DROP_QUIT = 2,
};

// the pattern types (SvMyDesign +0x69) that are not hung on a wall
const u8 PATTERN_TYPE_NO_WALL_FIRST = 6;
const u8 PATTERN_TYPE_NO_WALL_END = 9;
// what the Mii mask puts on (Func5C1F58)
const u32 MII_MASK_VALUE = 100;
// the command cache of the layout
const u32 CMD_CACHE_SIZE = 0x6000;
// the heap of the icon textures
const u32 ICON_HEAP_SIZE = 0x6400;
// the textures (the figure 64x64, the icons 32x32, RGBA4)
const s32 FIGURE_TEXTURE_SIZE = 64;
const s32 ICON_TEXTURE_SIZE = 32;
// the cursor timer of the figure button
const s32 BUTTON_CURSOR_TIMER = 11;

// the designs of the current player
inline SvPlayerDesigns* GetDesigns()
{
    return &PlayerGetOwnSvPlayer()->designs;
}

} // namespace

// 0x00852E00
const BsMenuMyDesign::Info BsMenuMyDesign::s_StateInfos[21] = {
    {"window in", &BsMenuMyDesign::Trans_WindowIn, &BsMenuMyDesign::State_WindowIn},
    {"window out", &BsMenuMyDesign::Trans_WindowOut, &BsMenuMyDesign::State_WindowOut},
    {"処理待ち", &BsMenuMyDesign::Trans_Main, &BsMenuMyDesign::State_Main},
    {"アイテム選択処理待ち", &BsMenuMyDesign::Trans_SelectWait, &BsMenuMyDesign::State_SelectWait},
    {"ドラッグ時選択処理待ち", &BsMenuMyDesign::Trans_DragSelectWait, &BsMenuMyDesign::State_DragSelectWait},
    {"1階層目選択終了待ち", &BsMenuMyDesign::Trans_Layer1End, &BsMenuMyDesign::State_Layer1End},
    {"プレイヤーマイデザイン脱衣", &BsMenuMyDesign::Trans_Undress, &BsMenuMyDesign::State_Undress},
    {"地面にはる待ち", &BsMenuMyDesign::Trans_GroundWait, &BsMenuMyDesign::State_GroundWait},
    {"みにつける2", &BsMenuMyDesign::Trans_Wear2, &BsMenuMyDesign::State_Wear2},
    {"かべにかざる2", &BsMenuMyDesign::Trans_WallDisplay2, &BsMenuMyDesign::State_WallDisplay2},
    {"へやにかざる2", &BsMenuMyDesign::Trans_RoomDisplay2, &BsMenuMyDesign::State_RoomDisplay2},
    {"へやにはる2", &BsMenuMyDesign::Trans_Spread2, &BsMenuMyDesign::State_Spread2},
    {"Mii装備", &BsMenuMyDesign::Trans_MiiEquip, &BsMenuMyDesign::State_MiiEquip},
    {"Mii装備待機", &BsMenuMyDesign::Trans_MiiEquipWait, &BsMenuMyDesign::State_MiiEquipWait},
    {"ProEdit?", &BsMenuMyDesign::Trans_ProEditConfirm, &BsMenuMyDesign::State_ProEditConfirm},
    {"ProEdit", &BsMenuMyDesign::Trans_ProEdit, &BsMenuMyDesign::State_ProEdit},
    {"Erase?", &BsMenuMyDesign::Trans_EraseConfirm, &BsMenuMyDesign::State_EraseConfirm},
    {"Erase", &BsMenuMyDesign::Trans_Erase, &BsMenuMyDesign::State_Erase},
    {"けすために脱ぐ", &BsMenuMyDesign::Trans_UndressForErase, &BsMenuMyDesign::State_UndressForErase},
    {"警告表示", &BsMenuMyDesign::Trans_Warning, &BsMenuMyDesign::State_Warning},
    {"待機", &BsMenuMyDesign::Trans_Wait, &BsMenuMyDesign::State_Wait},
};

// 0x00852FA4
const s32 BsMenuMyDesign::s_SpreadMessages[4] = {
    SYS_ERROR_WALLPAPER_COMPANY,
    SYS_ERROR_WALLPAPER_COMPANY,
    SYS_ERROR_CARPET_COMPANY,
    SYS_ERROR_CARPET_COMPANY,
};

// 0x00950EF8
BsMenuMyDesign::ActionFunc BsMenuMyDesign::s_Actions[8] = {
    &BsMenuMyDesign::Action_Wear,         &BsMenuMyDesign::Action_PlaceOnWall,
    &BsMenuMyDesign::Action_DisplayInRoom, &BsMenuMyDesign::Action_SpreadInRoom,
    &BsMenuMyDesign::Action_DisplayOnGround, &BsMenuMyDesign::Action_Redesign,
    &BsMenuMyDesign::Action_Erase,        &BsMenuMyDesign::Action_Quit,
};

// 0x00950F38
BsMenuMyDesign::ActionFunc BsMenuMyDesign::s_WearActions[4] = {
    &BsMenuMyDesign::Action_WearClothes,
    &BsMenuMyDesign::Action_WearHat,
    &BsMenuMyDesign::Action_WearUmbrella,
    &BsMenuMyDesign::Action_WearQuit,
};

// 0x00950F58
BsMenuMyDesign::ActionFunc BsMenuMyDesign::s_WallActions[5] = {
    &BsMenuMyDesign::Action_WallClothes,
    &BsMenuMyDesign::Action_WallCanvas,
    &BsMenuMyDesign::Action_WallQuit,
    NULL,
    NULL,
};

// 0x00950F80
BsMenuMyDesign::ActionFunc BsMenuMyDesign::s_RoomActions[5] = {
    &BsMenuMyDesign::Action_RoomClothes,  &BsMenuMyDesign::Action_RoomHat, &BsMenuMyDesign::Action_RoomUmbrella,
    &BsMenuMyDesign::Action_RoomPainting, &BsMenuMyDesign::Action_RoomQuit,
};

// 0x00950FA8
BsMenuMyDesign::ActionFunc BsMenuMyDesign::s_SpreadActions[5] = {
    &BsMenuMyDesign::Action_SpreadWall,         &BsMenuMyDesign::Action_SpreadWallRotated,
    &BsMenuMyDesign::Action_SpreadFloor,        &BsMenuMyDesign::Action_SpreadFloorRotated,
    &BsMenuMyDesign::Action_SpreadQuit,
};

// 0x00950FD0
BsMenuMyDesign::ActionFunc BsMenuMyDesign::s_DropActions[3] = {
    &BsMenuMyDesign::Action_Swap,
    &BsMenuMyDesign::Action_Copy,
    &BsMenuMyDesign::Action_DropQuit,
};

// 0x00257278 slot 0x44
void BsMenuMyDesign::OnClose()
{
    Change(&BsMenuMyDesign::State_WindowOut);
}

// 0x00257294 待機
void BsMenuMyDesign::State_Wait()
{
    // empty (in the original too)
}

// 0x00257298 待機
void BsMenuMyDesign::Trans_Wait()
{
    // empty (in the original too)
}

// 0x002575BC window in
void BsMenuMyDesign::State_WindowIn()
{
    if (m_InAnim.IsDone()) {
        BsMenuTab::s_Flags |= BsMenuTab::MENU_IN_DONE;
        m_Layout.UnbindAnimation(&m_InAnim);
        m_IsBusy = false;
        Change(&BsMenuMyDesign::State_Main);
        return;
    }
    m_InAnim.IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
}

// 0x00257B20 window out
void BsMenuMyDesign::State_WindowOut()
{
    if (m_OutAnim.IsDone()) {
        BsMenuTab::s_Flags &= ~(BsMenuTab::MENU_IN | BsMenuTab::MENU_IN_DONE);
        m_Layout.UnbindAnimation(&m_OutAnim);
        StopSelf();
        Change(&BsMenuMyDesign::State_Wait);
        return;
    }
    m_OutAnim.IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
}

// 0x00257E20 処理待ち
void BsMenuMyDesign::State_Main()
{
    DragIconControl* control = &m_Control;
    // the name of the design under the cursor
    if (control->CanShowName()) {
        const s32 index = control->GetSelectedIndex();
        if (m_HoverSlot != index && m_NameWindow.IsWaiting()) {
            if (m_NameWindow.m_IsShown) {
                if (index != -1) {
                    m_NameWindow.Hide();
                } else {
                    m_NameWindow.Close();
                }
            } else {
                m_HoverSlot = index;
                if (index != -1) {
                    // 0x00993600 (guard 0x00950EF0)
                    static nn::math::VEC3 s_NameOffset(0.0f, 0.0f, 0.0f);
                    SvPlayerDesigns* designs = GetDesigns();
                    DesignWords words(
                        designs->GetDesign(designs->GetOrderedIndex(static_cast<u8>(control->GetSelectedIndex()))));
                    m_NameWindow.Open(&words.title, control->GetCurrentParentPane(), &s_NameOffset);
                }
            }
        }
    } else {
        if (m_NameWindow.m_IsShown) {
            m_NameWindow.Close();
        }
        m_HoverSlot = -1;
    }
    if (control->IsSelectOkDone()) {
        m_IsBusy = true;
        if (control->IsSelectOkDone() && control->m_pDropTarget != NULL) {
            // a design was dropped onto another one
            m_Choice.SetAttachPane(control->GetCurrentParentPane());
            nn::math::VEC3 position;
            control->GetCurrentPosition(&position);
            m_Choice.GetWindow()->m_AttachPosition = position;
            BuildDropChoices();
            Change(&BsMenuMyDesign::State_DragSelectWait);
            BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
            return;
        }
    } else if (control->IsSelectingOk()) {
        m_IsBusy = true;
        if (!((control->IsSelectOkDone() || control->IsSelectOkOngoing()) && control->m_pDropTarget != NULL)) {
            // a design was chosen
            control->UpdateItemWindow(&m_Choice);
            BuildChoices(control->GetSelectedIndex());
            Change(&BsMenuMyDesign::State_SelectWait);
            BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
            return;
        }
    }
    // the figure button
    const bool isDragging = control->m_IsDragging;
    ButtonActionControl* buttonControl = &m_ButtonControl;
    if (BsMenuTab::s_Flags & BsMenuTab::DO_NOT_UPDATE_BUTTONS) {
        if (!isDragging && !buttonControl->IsSelectOkDone() && !buttonControl->IsSelectOkOngoing()) {
            m_ClearsTabFlag = true;
        }
    } else if (isDragging == 1 || buttonControl->IsSelectOkDone() || buttonControl->IsSelectOkOngoing()) {
        BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    }
    if (buttonControl->IsSelectOkDone()) {
        m_IsBusy = true;
        Change(&BsMenuMyDesign::State_MiiEquip);
        BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    }
}

// 0x00258700 警告表示
void BsMenuMyDesign::State_Warning()
{
    if (GetOwner()->IsFinished()) {
        script::Mgr::s_pInstance->GetTalk()->ReleaseRecept();
        if (m_Choice.GetWindow()->m_HandMode != 1) {
            BsMenuMgr::Get()->m_pBsHandCursor->Disable();
        } else {
            BsMenuMgr::Get()->m_pBsHandCursor->Enable();
        }
        Change(&BsMenuMyDesign::State_Main);
    }
}

// 0x0025917C Mii装備待機
void BsMenuMyDesign::State_MiiEquipWait()
{
    if (!PlayerIsChangingOutfit()) {
        Change(&BsMenuMyDesign::State_Main);
    }
}

// 0x00259454 1階層目選択終了待ち
void BsMenuMyDesign::State_Layer1End()
{
    if (m_Choice.CallIsIdle()) {
        Change(&BsMenuMyDesign::State_Main);
    }
}

// 0x002595E4 ドラッグ時選択処理待ち
void BsMenuMyDesign::State_DragSelectWait()
{
    if (m_Choice.CallIsWindowClosed()) {
        Change(&BsMenuMyDesign::State_Undress);
    }
}

// 0x00257C00 (name is ours)
void BsMenuMyDesign::Action_Quit()
{
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x002583E4 (name is ours)
void BsMenuMyDesign::Action_SpreadWall()
{
    SvPlayer* player = SvGetCurrentPlayer();
    SvPlayerInventory* inventory = &player->inventory;
    SvRoom* room = Func6FA758(stage::GetCurrent());
    const SvFgName* wallpaper = room->GetWallpaper();
    if (!wallpaper->IsEmpty()) {
        Func2BFDE0(inventory, wallpaper, 0, 1);
    }
    SvPlayerDesigns* designs = &player->designs;
    SvFgName item(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_SHIRT));
    item.Func304EA0(0, 0, designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())));
    BsCharRoomViewMgr::SetWallpaper(&item, 0, true);
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x00258848 (name is ours)
void BsMenuMyDesign::DecideSpread()
{
    const script::ChoiceItem* item = m_SubChoice.CallGetChosenItem();
    m_SubChoice.CallGetCursor();
    if (item->GetData() != SPREAD_QUIT) {
        if (!CheckPrivateRoom(s_SpreadMessages[item->GetData()], SYS_ERROR_EXHIBITION_COMPANY)) {
            return;
        }
        SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
        SvRoom* room = Func6FA758(stage::GetCurrent());
        const SvFgName flooring(*room->GetFlooring());
        const SvFgName wallpaper(*room->GetWallpaper());
        if (inventory->FindEmptySlot() < 0) {
            // the item that comes off needs a free slot
            if (((item->GetData() == SPREAD_FLOOR || item->GetData() == SPREAD_FLOOR_ROTATED) && !flooring.IsEmpty() &&
                 !flooring.Func30F704()) ||
                ((item->GetData() == SPREAD_WALL || item->GetData() == SPREAD_WALL_ROTATED) && !wallpaper.IsEmpty() &&
                 !wallpaper.Func30F704())) {
                m_Message = SYS_ERROR_DESIGN_POCKETS_FULL;
                Change(&BsMenuMyDesign::State_Warning);
                return;
            }
        }
        camera::EndState();
    }
    (this->*s_SpreadActions[item->GetData()])();
}

// 0x002573C4 Mii装備
void BsMenuMyDesign::State_MiiEquip()
{
    if (!PlayerIsThink(4)) {
        Change(&BsMenuMyDesign::State_Main);
        return;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    if (!player->playerMii.hasMii) {
        return;
    }
    const SvFgName* hat = player->playerAppearance.playerOutfit.GetHat();
    const SvFgName* accessory = player->playerAppearance.playerOutfit.GetAccessory();
    const item::Kind kind = hat->GetKind();
    SvPlayerInventory* inventory = &player->inventory;
    if (!(hat->IsEmpty() | kind)) {
        // the Mii mask comes off
        camera::StartState2B();
        SetFlagVisible(m_pMiiLogo, false);
        SetFlagVisible(m_pMiiPicture, true);
        PlayerChangeHat(&SvFgName::s_Empty, 0);
        Change(&BsMenuMyDesign::State_MiiEquipWait);
        return;
    }
    // the hat and the accessory go into the pockets
    const u32 freeNum = inventory->Func72519C();
    u32 needed = 0;
    bool isHatKept;
    if (hat->IsEmpty()) {
        isHatKept = true;
    } else {
        isHatKept = hat->Func30F704();
    }
    const bool isAccessoryEmpty = accessory->IsEmpty();
    if (!isHatKept) {
        needed = 1;
    }
    if (!isAccessoryEmpty) {
        needed++;
    }
    if (freeNum < needed) {
        m_Message = SYS_ERROR_MII_MASK_POCKETS;
        Change(&BsMenuMyDesign::State_Warning);
        return;
    }
    if (!isHatKept) {
        Func2BFDE0(inventory, hat, 0, 1);
    }
    if (!isAccessoryEmpty) {
        Func2BFDE0(inventory, accessory, 0, 1);
    }
    camera::StartState2B();
    PlayerPutOnMiiMask(MII_MASK_VALUE);
    SetFlagVisible(m_pMiiLogo, true);
    SetFlagVisible(m_pMiiPicture, false);
    Change(&BsMenuMyDesign::State_MiiEquipWait);
}

// 0x00257638 Mii装備
void BsMenuMyDesign::Trans_MiiEquip()
{
    // empty (in the original too)
}

// 0x0025763C window in
void BsMenuMyDesign::Trans_WindowIn()
{
    BsMenuTab::s_Flags = (BsMenuTab::s_Flags & ~BsMenuTab::MENU_IN_DONE) | BsMenuTab::MENU_IN;
    m_Layout.BindAnimation(&m_InAnim);
    m_InAnim.SetFrame(0.0f);
    m_Layout.m_IsAnimationChanged = true;
}

// 0x00257B94 window out
void BsMenuMyDesign::Trans_WindowOut()
{
    camera::EndState();
    BsMenuTab::s_Flags &= ~BsMenuTab::MENU_OUT;
    if (m_NameWindow.m_IsShown == 1) {
        m_NameWindow.Hide();
    }
    m_IsBusy = true;
    m_Layout.BindAnimation(&m_OutAnim);
    m_OutAnim.SetFrame(0.0f);
    m_Layout.m_IsAnimationChanged = true;
}

// 0x00257C1C (name is ours)
bool BsMenuMyDesign::BuildDropChoices()
{
    SvPlayerDesigns* designs = GetDesigns();
    DesignWords words(designs->GetDesign(designs->GetOrderedIndex(static_cast<u8>(m_Control.GetDropTargetIndex()))));
    if (BsMenuMgr::Get()->m_HandMode != 0) {
        m_Choice.GetWindow()->SetNameVisible(false);
        m_Choice.GetWindow()->m_CanFlip = false;
    } else {
        m_Choice.GetWindow()->SetNameVisible(true);
        m_Choice.GetWindow()->m_CanFlip = false;
        m_Choice.SetTitle(words.title);
    }
    script::ChoiceItemData choices[3];
    choices[0].SetLabel("SYS_2D_UI", SYS_2D_UI_SWAP, 0, 0, DROP_SWAP, script::ChoiceItem::KIND_SELECT_ITEM);
    choices[1].SetLabel("SYS_2D_UI", SYS_2D_UI_COPY, 0, 0, DROP_COPY, script::ChoiceItem::KIND_COPY);
    choices[2].SetLabel("SYS_2D_UI", SYS_2D_UI_CANCEL, 0, 0, DROP_QUIT, script::ChoiceItem::KIND_CANCEL);
    m_Choice.Start(3, 2);
    for (u32 i = 0; i < 3; i++) {
        m_Choice.SetItem(i, &choices[i]);
    }
    m_Choice.Stop();
    m_Choice.CallBegin(NULL, NULL, NULL);
    return true;
}

// 0x00258214 処理待ち
void BsMenuMyDesign::Trans_Main()
{
    FUN_006ab3fc(false);
    m_ClearsTabFlag = true;
    m_HoverSlot = -1;
    m_Choice.GetWindow()->m_IsCursorRestored = true;
    if (m_Control.m_pFunc != &ButtonActionControl::State_Custom) {
        if (m_Control.IsSelectOkDone() && m_Control.m_pDropTarget != NULL) {
            m_Control.EndDrag(true, SE_SYS_ITEM_ICON_SET);
        } else {
            m_Control.Reset();
        }
    }
    if (!m_HasNoMii) {
        m_ButtonControl.ButtonActionControl::Reset();
        m_ButtonControl.UnselectActive();
        m_ButtonControl.m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_IsBusy = false;
}

// 0x002584A0 (name is ours)
bool BsMenuMyDesign::BuildWearChoices()
{
    OutfitAccessor accessor(&SvGetCurrentPlayer()->playerAppearance.playerOutfit);
    const bool isCovered = Func76B014(accessor.GetTops());
    m_SubChoice.GetWindow()->SetNameVisible(false);
    m_SubChoice.GetWindow()->m_CanFlip = false;
    const char file[12] = "SYS_2D_UI";
    s32 num = 0;
    script::ChoiceItemData choices[script::ChoiceStandardItem::ITEM_NUM];
    if (!isCovered) {
        choices[0].SetLabel(file, SYS_2D_UI_CLOTHES, 0, 0, WEAR_CLOTHES, script::ChoiceItem::KIND_SELECT_ITEM);
        num = 1;
    }
    choices[num].SetLabel(file, SYS_2D_UI_HAT, 0, 0, WEAR_HAT, script::ChoiceItem::KIND_SELECT_ITEM);
    num++;
    if (stage::IsOutdoorField() || stage::IsKind(stage::KIND_DOWNTOWN, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
        choices[num].SetLabel(file, SYS_2D_UI_UMBRELLA, 0, 0, WEAR_UMBRELLA, script::ChoiceItem::KIND_SELECT_ITEM);
        num++;
    }
    choices[num].SetLabel(file, SYS_2D_UI_CANCEL, 0, 0, WEAR_QUIT, script::ChoiceItem::KIND_CANCEL);
    const s32 count = num + 1;
    m_SubChoice.Start(count, num);
    for (s32 i = 0; i < count; i++) {
        m_SubChoice.SetItem(i, &choices[i]);
    }
    m_SubChoice.Stop();
    m_SubChoice.CallBegin(NULL, NULL, NULL);
    return true;
}

// 0x00258694 プレイヤーマイデザイン脱衣
void BsMenuMyDesign::State_Undress()
{
    if (!PlayerIsChangingOutfit()) {
        const script::ChoiceItem* item = m_Choice.CallGetChosenItem();
        m_Choice.CallGetCursor();
        const ActionFunc action = s_DropActions[item->GetData()];
        (this->*action)();
    }
}

// 0x0025878C プレイヤーマイデザイン脱衣
void BsMenuMyDesign::Trans_Undress()
{
    if (m_Choice.CallGetCursor() == DROP_COPY) {
        // the design that is overwritten comes off
        PlayerTakeOffDesign(GetDesigns()->GetOrderedIndex(static_cast<u8>(m_Control.GetDropTargetIndex())));
    }
}

// 0x002587DC 警告表示
void BsMenuMyDesign::Trans_Warning()
{
    SetFile(BsSvMgr::s_ErrorFile);
    SetNumberText(m_Message);
    script::TalkSystem* talk = script::Mgr::s_pInstance->GetTalk();
    talk->SetRecept(this);
    talk->SetOpenSound(2);
    GetOwner()->Next(true);
}

// 0x00258A2C (name is ours)
void BsMenuMyDesign::Action_Copy()
{
    DragIconControl* control = &m_Control;
    control->GetDropTargetIndex();
    control->GetCurrentIndex();
    SvPlayerDesigns* designs = &SvGetCurrentPlayer()->designs;
    SvMyDesign* target =
        static_cast<SvMyDesign*>(designs->GetDesign(designs->GetOrderedIndex(static_cast<u8>(control->GetDropTargetIndex()))));
    target->Assign(
        static_cast<SvMyDesign*>(designs->GetDesign(designs->GetOrderedIndex(static_cast<u8>(control->GetCurrentIndex())))));
    m_Nodes[control->GetDropTargetIndex()].Refresh();
    control->EndDrag(false, SE_SYS_ITEM_ICON_SET);
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x00258AF0 (name is ours)
void BsMenuMyDesign::Action_Swap()
{
    SvPlayerDesigns* designs = &SvGetCurrentPlayer()->designs;
    DragIconControl* control = &m_Control;
    const u8 current = control->GetCurrentIndex();
    designs->SwapOrder(static_cast<u8>(control->GetDropTargetIndex()), current);
    MyDesignDragIconNode* target = &m_Nodes[control->GetDropTargetIndex()];
    MyDesignDragIconNode* node = &m_Nodes[control->GetCurrentIndex()];
    SvMyDesign* design = target->m_pDesign;
    target->m_pDesign = node->m_pDesign;
    node->m_pDesign = design;
    target->Refresh();
    node->Refresh();
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x00258BA8 (name is ours)
void BsMenuMyDesign::Action_WearHat()
{
    SvPlayerDesigns* designs;
    designs = GetDesigns();
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL) {
        Func2BFDE0(&player->inventory, player->playerAppearance.playerOutfit.GetHat(), 0, 1);
    }
    PlayerWearDesignHat(designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())), SvMyDesign::PATTERN_TYPE_FROM_DESIGN);
    camera::StartState2B();
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x00258C34 (name is ours)
void BsMenuMyDesign::Action_SpreadFloor()
{
    SvPlayer* player = SvGetCurrentPlayer();
    SvPlayerInventory* inventory = &player->inventory;
    SvRoom* room = Func6FA758(stage::GetCurrent());
    const SvFgName* flooring = room->GetFlooring();
    if (!flooring->IsEmpty()) {
        Func2BFDE0(inventory, flooring, 0, 1);
    }
    SvPlayerDesigns* designs = &player->designs;
    SvFgName item(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_SHIRT));
    item.Func304EA0(0, 0, designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())));
    BsCharRoomViewMgr::SetFlooring(&item, 0, true);
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x00258CF0 (name is ours)
bool BsMenuMyDesign::BuildChoices(s32 slot)
{
    SvPlayer* player = SvGetCurrentPlayer();
    SvPlayerDesigns* designs = &player->designs;
    const SvMyDesign* design = designs->GetDesign(designs->GetOrderedIndex(static_cast<u8>(slot)));
    DesignWords words(design);
    OutfitAccessor accessor(&player->playerAppearance.playerOutfit);
    const bool isWetSuit = GetItemParamKind(accessor.GetTops()) == item::PARAM_KIND_WET_SUIT;
    const bool isPro = design->IsWearable();
    bool isTops = false;
    if (isPro) {
        const SvFgName item = PlayerMakeDesignItem(designs->GetOrderedIndex(static_cast<u8>(slot)));
        isTops = GetItemClothesPart(&item) == item::CLOTHES_PART_TOPS;
    }
    script::ChoiceStandardItem* choice = &m_Choice;
    if (BsMenuMgr::Get()->m_HandMode != 0) {
        choice->GetWindow()->SetNameVisible(false);
        choice->GetWindow()->m_CanFlip = false;
    } else {
        choice->GetWindow()->SetNameVisible(true);
        choice->GetWindow()->m_CanFlip = false;
        choice->SetTitle(words.title);
    }
    const char file[12] = "SYS_2D_UI";
    s32 num = 0;
    script::ChoiceItemData choices[script::ChoiceStandardItem::ITEM_NUM];
    if (!design->IsSpecial() && !((isPro & isTops) & isWetSuit)) {
        choices[0].SetLabel(file, SYS_2D_UI_WEAR_DESIGN, 0, 0, ACTION_WEAR, script::ChoiceItem::KIND_SELECT_ITEM);
        choice->GetWindow()->m_KeepCursorMask |= 1;
        num = 1;
    }
    if (stage::IsInOwnRoom()) {
        if (!design->IsSpecial()) {
            choices[num].SetLabel(file, SYS_2D_UI_DISPLAY_IN_ROOM, 0, 0, ACTION_DISPLAY_IN_ROOM,
                                  script::ChoiceItem::KIND_SELECT_ITEM);
            choice->GetWindow()->m_KeepCursorMask |= 1 << num;
            num++;
        }
        if (design->patternType >= PATTERN_TYPE_NO_WALL_END || design->patternType < PATTERN_TYPE_NO_WALL_FIRST) {
            choices[num].SetLabel(file, SYS_2D_UI_PLACE_ON_WALL, 0, 0, ACTION_PLACE_ON_WALL,
                                  script::ChoiceItem::KIND_SELECT_ITEM);
            choice->GetWindow()->m_KeepCursorMask |= 1 << num;
            num++;
        }
        choices[num].SetLabel(file, SYS_2D_UI_SPREAD_IN_ROOM, 0, 0, ACTION_SPREAD_IN_ROOM,
                              script::ChoiceItem::KIND_SELECT_ITEM);
        choice->GetWindow()->m_KeepCursorMask |= 1 << num;
        num++;
    } else if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) && PlayerIsOwnSaveValid()) {
        choices[num].SetLabel(file, SYS_2D_UI_DISPLAY_ON_GROUND, 0, 0, ACTION_DISPLAY_ON_GROUND,
                              script::ChoiceItem::KIND_SELECT_ITEM);
        num++;
    }
    s32 label = SYS_2D_UI_ERASE_DESIGN;
    s32 action = ACTION_ERASE;
    if (design->IsCreatedByCurrentPlayer()) {
        label = SYS_2D_UI_REDESIGN;
        action = ACTION_REDESIGN;
    }
    choices[num].SetLabel(file, label, 0, 0, action, script::ChoiceItem::KIND_SELECT_ITEM);
    choice->GetWindow()->m_KeepCursorMask |= 1 << num;
    num++;
    choices[num].SetLabel(file, SYS_2D_UI_QUIT, 0, 0, ACTION_QUIT, script::ChoiceItem::KIND_CANCEL);
    const s32 count = num + 1;
    choice->Start(count, num);
    for (s32 i = 0; i < count; i++) {
        choice->SetItem(i, &choices[i]);
    }
    choice->Stop();
    choice->CallBegin(NULL, NULL, NULL);
    return true;
}

// 0x002591A8 Mii装備待機
void BsMenuMyDesign::Trans_MiiEquipWait()
{
    // empty (in the original too)
}

// 0x002591AC (name is ours)
void BsMenuMyDesign::Action_SpreadQuit()
{
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x00259248 (name is ours)
bool BsMenuMyDesign::BuildSpreadChoices()
{
    m_SubChoice.GetWindow()->SetNameVisible(false);
    m_SubChoice.GetWindow()->m_CanFlip = false;
    const char file[12] = "SYS_2D_UI";
    script::ChoiceItemData choices[script::ChoiceStandardItem::ITEM_NUM];
    choices[0].SetLabel(file, SYS_2D_UI_WALL, 0, 0, SPREAD_WALL, script::ChoiceItem::KIND_SELECT_ITEM);
    choices[1].SetLabel(file, SYS_2D_UI_WALL_ROTATED, 0, 0, SPREAD_WALL_ROTATED, script::ChoiceItem::KIND_SELECT_ITEM);
    choices[2].SetLabel(file, SYS_2D_UI_FLOOR, 0, 0, SPREAD_FLOOR, script::ChoiceItem::KIND_SELECT_ITEM);
    choices[3].SetLabel(file, SYS_2D_UI_FLOOR_ROTATED, 0, 0, SPREAD_FLOOR_ROTATED,
                        script::ChoiceItem::KIND_SELECT_ITEM);
    choices[4].SetLabel(file, SYS_2D_UI_NEVER_MIND, 0, 0, SPREAD_QUIT, script::ChoiceItem::KIND_CANCEL);
    const s32 count = 5;
    m_SubChoice.Start(count, 4);
    for (s32 i = 0; i < count; i++) {
        m_SubChoice.SetItem(i, &choices[i]);
    }
    m_SubChoice.Stop();
    m_SubChoice.CallBegin(NULL, NULL, NULL);
    return true;
}

// 0x002593F8 地面にはる待ち
void BsMenuMyDesign::State_GroundWait()
{
    const fgobj::PlaceRequest::State state = fgobj::GetPlaceRequestState(m_PlaceHandle);
    if (state == fgobj::PlaceRequest::STATE_SUCCESS) {
        Change(&BsMenuMyDesign::State_Layer1End);
    } else if (state == fgobj::PlaceRequest::STATE_FAIL) {
        m_Message = SYS_ERROR_NO_DESIGN_SPACE;
        Change(&BsMenuMyDesign::State_Warning);
    }
}

// 0x00259488 Erase?
void BsMenuMyDesign::Trans_EraseConfirm()
{
    CommonDialogArg& arg = g_CommonDialogArg;
    arg.kind = 1;
    arg.labels[1] = SYS_2D_UI_ERASE_CONFIRM_NO;
    arg.labels[0] = SYS_2D_UI_ERASE_CONFIRM;
    arg.pFile = "SYS_2D_UI";
    arg.labels[3] = SYS_2D_UI_ERASE_CONFIRM_ERASE;
    arg.isCentered = true;
    arg.isLast = true;
    arg.isIconShown = false;
    arg.okSe = SE_SYS_DECIDE;
    arg.wordKind = m_Control.GetSelectedIndex();
    BsMenuMgr::Func6D406C(true);
}

// 0x00259504 地面にはる待ち
void BsMenuMyDesign::Trans_GroundWait()
{
    // empty (in the original too)
}

// 0x00259508 1階層目選択終了待ち
void BsMenuMyDesign::Trans_Layer1End()
{
    // empty (in the original too)
}

// 0x0025950C (name is ours)
void BsMenuMyDesign::Action_DropQuit()
{
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x00259528 (name is ours)
void BsMenuMyDesign::Action_SpreadWallRotated()
{
    SvPlayer* player = SvGetCurrentPlayer();
    SvPlayerInventory* inventory = &player->inventory;
    SvRoom* room = Func6FA758(stage::GetCurrent());
    const SvFgName* wallpaper = room->GetWallpaper();
    if (!wallpaper->IsEmpty()) {
        Func2BFDE0(inventory, wallpaper, 0, 1);
    }
    SvPlayerDesigns* designs = &player->designs;
    SvFgName item(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_SHIRT));
    item.Func304EA0(0, 0, designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())));
    BsCharRoomViewMgr::SetWallpaper(&item, 1, true);
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x00259618 ドラッグ時選択処理待ち
void BsMenuMyDesign::Trans_DragSelectWait()
{
    // empty (in the original too)
}

// 0x0025961C (name is ours)
void BsMenuMyDesign::Action_RoomHat()
{
    SvPlayerDesigns* designs = GetDesigns();
    BsFtrMgr::CreateFtrArg arg;
    BsFtrMgr::FindPlaceOfMyDesign(&arg, SvFgName::NAME_CUSTOM_DESIGN_FEMALE_HAT,
                                  designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())), 1, false);
    BsFtrMgr::CreateFtrActor(arg);
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x002596A4 (name is ours)
void BsMenuMyDesign::Action_WearQuit()
{
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x002596C0 (name is ours)
void BsMenuMyDesign::Action_SpreadFloorRotated()
{
    SvPlayer* player = SvGetCurrentPlayer();
    SvPlayerInventory* inventory = &player->inventory;
    SvRoom* room = Func6FA758(stage::GetCurrent());
    const SvFgName* flooring = room->GetFlooring();
    if (!flooring->IsEmpty()) {
        Func2BFDE0(inventory, flooring, 0, 1);
    }
    SvPlayerDesigns* designs = &player->designs;
    SvFgName item(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_SHIRT));
    item.Func304EA0(0, 0, designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())));
    BsCharRoomViewMgr::SetFlooring(&item, 1, true);
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x0025977C みにつける2
void BsMenuMyDesign::State_Wear2()
{
    if (!m_SubChoice.CallIsIdle()) {
        return;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    SvPlayerInventory* inventory = &player->inventory;
    const SvPlayerOutfit* outfit = &player->playerAppearance.playerOutfit;
    bool isReplaced = false;
    switch (m_SubChoice.CallGetChosenItem()->GetData()) {
    case WEAR_CLOTHES:
        isReplaced = !outfit->GetTopWear()->IsEmpty() && Func76BD8C(outfit->GetTopWear());
        break;
    case WEAR_HAT:
        isReplaced = !outfit->GetHat()->IsEmpty() && Func76BD8C(outfit->GetHat());
        break;
    case WEAR_UMBRELLA:
        isReplaced = !outfit->GetHeldItem()->IsEmpty() && Func76BD8C(outfit->GetHeldItem());
        break;
    default:
        break;
    }
    if (isReplaced && inventory->FindEmptySlot() < 0) {
        m_Message = SYS_ERROR_DESIGN_POCKETS_FULL;
        Change(&BsMenuMyDesign::State_Warning);
        return;
    }
    const script::ChoiceItem* item = m_SubChoice.CallGetChosenItem();
    m_SubChoice.CallGetCursor();
    if (item->GetData() == WEAR_UMBRELLA || item->GetData() == WEAR_QUIT) {
        camera::EndState();
    }
    (this->*s_WearActions[item->GetData()])();
}

// 0x002599C4 ProEdit?
void BsMenuMyDesign::State_ProEditConfirm()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        Change(&BsMenuMyDesign::State_ProEdit);
    }
}

// 0x002593CC Erase?
void BsMenuMyDesign::State_EraseConfirm()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        Change(&BsMenuMyDesign::State_Erase);
    }
}

// 0x0025995C Erase
void BsMenuMyDesign::State_Erase()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        return;
    }
    g_CommonDialogArg.wordKind = CommonDialogArg::WORD_KIND_NONE;
    if (BsMenuMgr::s_Result) {
        Change(&BsMenuMyDesign::State_UndressForErase);
        return;
    }
    Change(&BsMenuMyDesign::State_Main);
}

// 0x002599F0 みにつける2
void BsMenuMyDesign::Trans_Wear2()
{
    // empty (in the original too)
}

// 0x002599F4 Erase
void BsMenuMyDesign::Trans_Erase()
{
    // empty (in the original too)
}

// 0x002599F8 ProEdit?
void BsMenuMyDesign::Trans_ProEditConfirm()
{
    CommonDialogArg& arg = g_CommonDialogArg;
    arg.kind = 1;
    arg.labels[3] = SYS_2D_UI_PRO_EDIT_CONFIRM_YES;
    arg.labels[1] = SYS_2D_UI_PRO_EDIT_CONFIRM_NO;
    arg.pFile = "SYS_2D_UI";
    arg.labels[0] = SYS_2D_UI_PRO_EDIT_CONFIRM;
    arg.isCentered = true;
    arg.isLast = true;
    arg.isIconShown = false;
    arg.okSe = SE_SYS_DECIDE;
    arg.wordKind = CommonDialogArg::WORD_KIND_NONE;
    BsMenuMgr::Func6D406C(true);
}

// 0x0025768C (name is ours)
void BsMenuMyDesign::Action_Wear()
{
    SvPlayer* player = SvGetCurrentPlayer();
    SvPlayerDesigns* designs = &player->designs;
    if (!designs->GetDesign(designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())))->IsWearable()) {
        // the choices where to wear it
        m_SubChoice.SetAttachPane(m_Control.GetCurrentParentPane());
        nn::math::VEC3 position;
        m_Control.GetCurrentPosition(&position);
        m_SubChoice.GetWindow()->m_AttachPosition = position;
        BuildWearChoices();
        Change(&BsMenuMyDesign::State_Wear2);
        return;
    }
    // a pro design: its clothes item is worn
    const SvFgName item = PlayerMakeDesignItem(designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())));
    const item::ClothesPart part = GetItemClothesPart(&item);
    SvPlayerOutfit* outfit = &player->playerAppearance.playerOutfit;
    SvPlayerInventory* inventory = &player->inventory;
    u32 freeNum;
    if (part == item::CLOTHES_PART_TOPS) {
        const SvFgName* tops = outfit->GetTopWear();
        if (!tops->IsEmpty() && Func76BD8C(tops) && !tops->Func30F704()) {
            goto replace;
        }
        freeNum = inventory->Func72519C();
    } else if (part == item::CLOTHES_PART_HAT) {
        const SvFgName* hat = outfit->GetHat();
        if (!hat->IsEmpty() && Func76BD8C(hat) && !hat->Func30F704()) {
            goto replace;
        }
        freeNum = inventory->Func72519C();
    } else {
        freeNum = inventory->Func72519C();
    }
    goto wear;
replace:
    // the worn item goes into the pockets
    freeNum = inventory->Func72519C();
    if (static_cast<s32>(freeNum) <= 0) {
        m_Message = SYS_ERROR_DESIGN_POCKETS_FULL;
        Change(&BsMenuMyDesign::State_Warning);
        return;
    }
wear:
    bool isBottomOff = false;
    if (part == item::CLOTHES_PART_TOPS) {
        const SvFgName* tops = outfit->GetTopWear();
        const SvFgName* bottom = outfit->GetShownBottomWear();
        if (Func76A68C(tops) || tops->IsEmpty()) {
            if (Func76B4D8(&item)) {
                // the design covers the bottoms: they come off as well
                s32 needed = bottom->IsEmpty() ? 1 : 2;
                if (tops->Func30F704() || tops->IsEmpty()) {
                    needed--;
                }
                if (Func76BD8C(outfit->GetShownBottomWear()) && needed > static_cast<s32>(freeNum)) {
                    m_Message = SYS_ERROR_DESIGN_POCKETS_FULL;
                    Change(&BsMenuMyDesign::State_Warning);
                    return;
                }
                if (!bottom->IsEmpty()) {
                    const s32 slot = inventory->FindEmptySlot();
                    if (!Func2BFF98(inventory, slot, bottom, 0, 1)) {
                        Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, 1);
                    }
                }
                isBottomOff = true;
            }
        } else if (Func76B4D8(tops) && Func76A68C(&item)) {
            isBottomOff = true;
        }
        Func2BFDE0(inventory, outfit->GetTopWear(), 0, 1);
    } else if (part == item::CLOTHES_PART_HAT) {
        Func2BFDE0(inventory, outfit->GetHat(), 0, 1);
    }
    camera::StartState2B();
    PlayerWearDesign(designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())), isBottomOff);
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x00259C74 (name is ours)
void BsMenuMyDesign::Action_PlaceOnWall()
{
    if (!CheckPrivateRoom(SYS_ERROR_PATTERN_VISITOR, SYS_ERROR_EXHIBITION_COMPANY)) {
        return;
    }
    const u8 index = SvGetCurrentPlayer()->designs.GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex()));
    BsFtrMgr::CreateFtrArg arg;
    switch (BsFtrMgr::FindPlaceOfMyDesign(&arg, SvFgName::NAME_PATTERN_WALL_CANVAS, index, 1, true)) {
    case BsFtrMgr::PLACE_RESULT_CANNOT_HANG:
        m_Message = SYS_ERROR_CANNOT_HANG;
        Change(&BsMenuMyDesign::State_Warning);
        break;
    case BsFtrMgr::PLACE_RESULT_TENT_WALL:
        m_Message = SYS_ERROR_DESIGN_HANG_TENT;
        Change(&BsMenuMyDesign::State_Warning);
        break;
    case BsFtrMgr::PLACE_RESULT_WALL_FULL:
        m_Message = SYS_ERROR_NO_HANG_SPACE;
        Change(&BsMenuMyDesign::State_Warning);
        break;
    case BsFtrMgr::PLACE_RESULT_NO_FURNITURE_SPACE:
        m_Message = SYS_ERROR_FURNITURE_FULL;
        Change(&BsMenuMyDesign::State_Warning);
        break;
    case BsFtrMgr::PLACE_RESULT_OK: {
        SvPlayerDesigns* designs = GetDesigns();
        if (designs->GetDesign(designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())))->IsWearable()) {
            // a pro design: shown on the wall
            ftr::AddWallClothesInitiative(&arg.item);
            designs = GetDesigns();
            BsFtrMgr::CreateFtrArg proArg;
            BsFtrMgr::FindPlaceOfMyDesign(&proArg, SvFgName::NAME_IKADA_TROPHY,
                                          designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())), 1, true);
            BsFtrMgr::CreateFtrActor(proArg);
            Change(&BsMenuMyDesign::State_Layer1End);
        } else if (CheckPrivateRoom(SYS_ERROR_PLACE_COMPANY, SYS_ERROR_EXHIBITION_COMPANY)) {
            BsNpcMgr::Func117AD8();
            camera::EndState();
            m_SubChoice.SetAttachPane(m_Control.GetCurrentParentPane());
            nn::math::VEC3 position;
            m_Control.GetCurrentPosition(&position);
            m_SubChoice.GetWindow()->m_AttachPosition = position;
            BuildWallDisplayChoices();
            Change(&BsMenuMyDesign::State_WallDisplay2);
        }
        break;
    }
    default:
        break;
    }
}

// 0x00259A6C (name is ours)
void BsMenuMyDesign::Action_DisplayInRoom()
{
    if (!CheckPrivateRoom(SYS_ERROR_PLACE_COMPANY, SYS_ERROR_EXHIBITION_COMPANY)) {
        return;
    }
    const u8 index = SvGetCurrentPlayer()->designs.GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex()));
    BsFtrMgr::CreateFtrArg arg;
    switch (BsFtrMgr::FindPlaceOfMyDesignCanvas(&arg, index, false)) {
    case BsFtrMgr::PLACE_RESULT_OK: {
        SvPlayerDesigns* designs = GetDesigns();
        if (designs->GetDesign(designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())))->IsWearable()) {
            // a pro design: shown on a mannequin
            designs = GetDesigns();
            BsFtrMgr::CreateFtrArg proArg;
            BsFtrMgr::FindPlaceOfMyDesign(&proArg, SvFgName::NAME_IKADA_TROPHY,
                                          designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())), 1, false);
            BsFtrMgr::CreateFtrActor(proArg);
            Change(&BsMenuMyDesign::State_Layer1End);
        } else {
            m_SubChoice.SetAttachPane(m_Control.GetCurrentParentPane());
            nn::math::VEC3 position;
            m_Control.GetCurrentPosition(&position);
            m_SubChoice.GetWindow()->m_AttachPosition = position;
            BuildRoomDisplayChoices();
            Change(&BsMenuMyDesign::State_RoomDisplay2);
        }
        break;
    }
    case 1:
        m_Message = SYS_ERROR_FURNITURE_FULL;
        Change(&BsMenuMyDesign::State_Warning);
        break;
    case 4:
        m_Message = SYS_ERROR_NO_ROOM;
        Change(&BsMenuMyDesign::State_Warning);
        break;
    default:
        break;
    }
}

// 0x00258318 (name is ours)
void BsMenuMyDesign::Action_SpreadInRoom()
{
    if (!CheckPrivateRoom(SYS_ERROR_WALL_FLOOR_COMPANY, SYS_ERROR_EXHIBITION_COMPANY)) {
        return;
    }
    if (!stage::IsInOwnHouse()) {
        m_Message = SYS_ERROR_SPREAD_TENT;
        Change(&BsMenuMyDesign::State_Warning);
        return;
    }
    m_SubChoice.SetAttachPane(m_Control.GetCurrentParentPane());
    nn::math::VEC3 position;
    m_Control.GetCurrentPosition(&position);
    m_SubChoice.GetWindow()->m_AttachPosition = position;
    BuildSpreadChoices();
    Change(&BsMenuMyDesign::State_Spread2);
}

// 0x002591C8 (name is ours)
void BsMenuMyDesign::Action_DisplayOnGround()
{
    const s32 handle =
        fgobj::RequestDisplayPattern(GetDesigns()->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())), 4);
    m_PlaceHandle = handle;
    if (handle == -1) {
        m_Message = SYS_ERROR_NO_DESIGN_SPACE;
        Change(&BsMenuMyDesign::State_Warning);
        return;
    }
    Change(&BsMenuMyDesign::State_GroundWait);
}

// 0x0025729C (name is ours)
void BsMenuMyDesign::Action_Redesign()
{
    m_Choice.GetWindow()->m_IsCursorRestored = false;
    if (stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent())) {
        m_Message = SYS_ERROR_DESIGN_ISLAND;
    } else if (netgame::IsMultiPlayer()) {
        m_Message = netgame::IsMultiplePlayer() ? SYS_ERROR_COMMUNICATION : SYS_ERROR_STATION_GATE;
    } else {
        SvPlayerDesigns* designs = GetDesigns();
        if (designs->GetDesign(designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())))->IsWearable()) {
            Change(&BsMenuMyDesign::State_ProEditConfirm);
            return;
        }
        designs = GetDesigns();
        BsMenuMgr::s_Unknown950DB0 = designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex()));
        BsMenuMgr::s_Unknown950D26 = 1;
        Change(&BsMenuMyDesign::State_WindowOut);
        return;
    }
    Change(&BsMenuMyDesign::State_Warning);
}

// 0x00257A94 (name is ours)
void BsMenuMyDesign::Action_Erase()
{
    m_Choice.GetWindow()->m_IsCursorRestored = false;
    const s32 index = m_Control.GetPressedIndex();
    SvPlayerDesigns* designs = GetDesigns();
    if (designs->GetDesign(designs->GetOrderedIndex(static_cast<u8>(index)))->IsCreatedByCurrentPlayer()) {
        Change(&BsMenuMyDesign::State_UndressForErase);
        return;
    }
    Change(&BsMenuMyDesign::State_EraseConfirm);
}

// 0x00259F1C (name is ours)
void BsMenuMyDesign::Action_WearClothes()
{
    SvPlayerDesigns* designs;
    designs = GetDesigns();
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL) {
        Func2BFDE0(&player->inventory, player->playerAppearance.playerOutfit.GetTopWear(), 0, 1);
    }
    PlayerWearDesignClothes(designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())), SvMyDesign::PATTERN_TYPE_FROM_DESIGN);
    camera::StartState2B();
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x00259FA8 (name is ours)
bool BsMenuMyDesign::CheckPrivateRoom(s32 messageCompany, s32 messageExhibition)
{
    if (stage::IsAloneInPrivateRoom()) {
        return true;
    }
    if (stage::GetPrivateRoomState() == 2) {
        m_Message = messageCompany;
    } else if (stage::GetPrivateRoomState() == 3) {
        m_Message = messageExhibition;
    }
    Change(&BsMenuMyDesign::State_Warning);
    return false;
}

// 0x0025A008 アイテム選択処理待ち
void BsMenuMyDesign::State_SelectWait()
{
    if (m_Choice.CallIsIdle()) {
        const script::ChoiceItem* item = m_Choice.CallGetChosenItem();
        m_Choice.CallGetCursor();
        if (item->GetData() == ACTION_DISPLAY_ON_GROUND || item->GetData() == ACTION_REDESIGN) {
            camera::EndState();
        }
        (this->*s_Actions[item->GetData()])();
    }
}

// 0x0025A0A4 けすために脱ぐ
void BsMenuMyDesign::State_UndressForErase()
{
    if (PlayerIsChangingOutfit()) {
        return;
    }
    DragIconControl* control = &m_Control;
    const s32 index = control->GetSelectedIndex();
    SvPlayerDesigns* designs = &SvGetCurrentPlayer()->designs;
    const_cast<SvMyDesign*>(static_cast<const SvPlayerDesigns*>(designs)->GetDesign(designs->GetOrderedIndex(static_cast<u8>(index))))
        ->InitNew();
    m_Nodes[control->GetSelectedIndex()].Refresh();
    SoundMgr::PlaySound(SE_SYS_ERASE, control->GetCurrentPan());
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x0025A13C アイテム選択処理待ち
void BsMenuMyDesign::Trans_SelectWait()
{
    // empty (in the original too)
}

// 0x0025A140 けすために脱ぐ
void BsMenuMyDesign::Trans_UndressForErase()
{
    PlayerTakeOffDesign(GetDesigns()->GetOrderedIndex(static_cast<u8>(m_Control.GetSelectedIndex())));
}

// 0x0025A178 (name is ours)
void BsMenuMyDesign::Action_RoomPainting()
{
    SvPlayerDesigns* designs = GetDesigns();
    BsFtrMgr::CreateFtrArg arg;
    BsFtrMgr::FindPlaceOfMyDesign(&arg, SvFgName::NAME_PATTERN_EASEL,
                                  designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())), 1, false);
    BsFtrMgr::CreateFtrActor(arg);
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x0025A200 (name is ours)
void BsMenuMyDesign::Action_WearUmbrella()
{
    SvPlayerDesigns* designs;
    designs = GetDesigns();
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL) {
        Func2BFDE0(&player->inventory, player->playerAppearance.playerOutfit.GetHeldItem(), 0, 1);
    }
    PlayerTakeDesignUmbrella(designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())));
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x0025A280 ProEdit
void BsMenuMyDesign::State_ProEdit()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        return;
    }
    if (BsMenuMgr::s_Result) {
        BsMenuMgr::s_Unknown950DB0 = GetDesigns()->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex()));
        BsMenuMgr::s_Unknown950D26 = 1;
        Change(&BsMenuMyDesign::State_WindowOut);
        return;
    }
    Change(&BsMenuMyDesign::State_Main);
}

// 0x0025A318 へやにはる2
void BsMenuMyDesign::State_Spread2()
{
    if (m_SubChoice.CallIsIdle()) {
        DecideSpread();
    }
}

// 0x0025A344 ProEdit
void BsMenuMyDesign::Trans_ProEdit()
{
    // empty (in the original too)
}

// 0x0025A348 へやにはる2
void BsMenuMyDesign::Trans_Spread2()
{
    // empty (in the original too)
}

// 0x0025A34C (name is ours)
void BsMenuMyDesign::Action_RoomQuit()
{
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x0025A368 (name is ours)
bool BsMenuMyDesign::BuildRoomDisplayChoices()
{
    m_SubChoice.GetWindow()->SetNameVisible(false);
    m_SubChoice.GetWindow()->m_CanFlip = false;
    const char file[12] = "SYS_2D_UI";
    script::ChoiceItemData choices[script::ChoiceStandardItem::ITEM_NUM];
    choices[0].SetLabel(file, SYS_2D_UI_CLOTHES, 0, 0, ROOM_CLOTHES, script::ChoiceItem::KIND_SELECT_ITEM);
    choices[1].SetLabel(file, SYS_2D_UI_HAT, 0, 0, ROOM_HAT, script::ChoiceItem::KIND_SELECT_ITEM);
    choices[2].SetLabel(file, SYS_2D_UI_UMBRELLA, 0, 0, ROOM_UMBRELLA, script::ChoiceItem::KIND_SELECT_ITEM);
    choices[3].SetLabel(file, SYS_2D_UI_PAINTING, 0, 0, ROOM_PAINTING, script::ChoiceItem::KIND_SELECT_ITEM);
    choices[4].SetLabel(file, SYS_2D_UI_NEVER_MIND, 0, 0, ROOM_QUIT, script::ChoiceItem::KIND_CANCEL);
    const s32 count = 5;
    m_SubChoice.Start(count, 4);
    for (s32 i = 0; i < count; i++) {
        m_SubChoice.SetItem(i, &choices[i]);
    }
    m_SubChoice.Stop();
    m_SubChoice.CallBegin(NULL, NULL, NULL);
    return true;
}

// 0x0025A4EC (name is ours)
bool BsMenuMyDesign::BuildWallDisplayChoices()
{
    m_SubChoice.GetWindow()->SetNameVisible(false);
    m_SubChoice.GetWindow()->m_CanFlip = false;
    const char file[12] = "SYS_2D_UI";
    script::ChoiceItemData choices[script::ChoiceStandardItem::ITEM_NUM];
    choices[0].SetLabel(file, SYS_2D_UI_CLOTHES, 0, 0, WALL_CLOTHES, script::ChoiceItem::KIND_SELECT_ITEM);
    choices[1].SetLabel(file, SYS_2D_UI_CANVAS, 0, 0, WALL_CANVAS, script::ChoiceItem::KIND_SELECT_ITEM);
    choices[2].SetLabel(file, SYS_2D_UI_NEVER_MIND, 0, 0, WALL_QUIT, script::ChoiceItem::KIND_CANCEL);
    const s32 count = 3;
    m_SubChoice.Start(count, 2);
    for (s32 i = 0; i < count; i++) {
        m_SubChoice.SetItem(i, &choices[i]);
    }
    m_SubChoice.Stop();
    m_SubChoice.CallBegin(NULL, NULL, NULL);
    return true;
}

// 0x0025A630 (name is ours)
void BsMenuMyDesign::Action_RoomClothes()
{
    SvPlayerDesigns* designs = GetDesigns();
    BsFtrMgr::CreateFtrArg arg;
    BsFtrMgr::FindPlaceOfMyDesign(&arg, SvFgName::NAME_CUSTOM_DESIGN_T_SHIRT,
                                  designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())), 1, false);
    BsFtrMgr::CreateFtrActor(arg);
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x0025A6B8 (name is ours)
void BsMenuMyDesign::Action_RoomUmbrella()
{
    SvPlayerDesigns* designs = GetDesigns();
    BsFtrMgr::CreateFtrArg arg;
    BsFtrMgr::FindPlaceOfMyDesign(&arg, SvFgName::NAME_CUSTOM_DESIGN_UMBRELLA,
                                  designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())), 1, false);
    BsFtrMgr::CreateFtrActor(arg);
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x0025A740 (name is ours)
void BsMenuMyDesign::Action_WallClothes()
{
    SvPlayerDesigns* designs = GetDesigns();
    BsFtrMgr::CreateFtrArg arg;
    BsFtrMgr::FindPlaceOfMyDesign(&arg, SvFgName::NAME_CUSTOM_DESIGN_T_SHIRT_WALL,
                                  designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())), 1, false);
    ftr::AddWallClothesInitiative(&arg.item);
    BsFtrMgr::CreateFtrActor(arg);
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x0025A7D0 (name is ours)
void BsMenuMyDesign::Action_WallCanvas()
{
    SvPlayerDesigns* designs = GetDesigns();
    BsFtrMgr::CreateFtrArg arg;
    BsFtrMgr::FindPlaceOfMyDesign(&arg, SvFgName::NAME_PATTERN_WALL_CANVAS,
                                  designs->GetOrderedIndex(static_cast<u8>(m_Control.GetPressedIndex())), 1, false);
    BsFtrMgr::CreateFtrActor(arg);
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x0025A858 (name is ours)
void BsMenuMyDesign::Action_WallQuit()
{
    Change(&BsMenuMyDesign::State_Layer1End);
}

// 0x0025A874 へやにかざる2
void BsMenuMyDesign::State_RoomDisplay2()
{
    if (!m_SubChoice.CallIsIdle()) {
        return;
    }
    const script::ChoiceItem* item = m_SubChoice.CallGetChosenItem();
    m_SubChoice.CallGetCursor();
    if (item->GetData() != ROOM_QUIT) {
        if (!CheckPrivateRoom(SYS_ERROR_PLACE_COMPANY, SYS_ERROR_EXHIBITION_COMPANY)) {
            return;
        }
        BsNpcMgr::Func117AD8();
        camera::EndState();
    }
    (this->*s_RoomActions[item->GetData()])();
}

// 0x0025A918 かべにかざる2
void BsMenuMyDesign::State_WallDisplay2()
{
    if (!m_SubChoice.CallIsIdle()) {
        return;
    }
    const script::ChoiceItem* item = m_SubChoice.CallGetChosenItem();
    m_SubChoice.CallGetCursor();
    // (the quit choice has the data 2; the original tests 4 like the room displays)
    if (item->GetData() != ROOM_QUIT) {
        if (!CheckPrivateRoom(SYS_ERROR_PLACE_COMPANY, SYS_ERROR_EXHIBITION_COMPANY)) {
            return;
        }
        BsNpcMgr::Func117AD8();
        camera::EndState();
    }
    (this->*s_WallActions[item->GetData()])();
}

// 0x0025A9BC へやにかざる2
void BsMenuMyDesign::Trans_RoomDisplay2()
{
    // empty (in the original too)
}

// 0x0025A9C0 かべにかざる2
void BsMenuMyDesign::Trans_WallDisplay2()
{
    // empty (in the original too)
}

// 0x0025A9C4 slot 0x30
oml::framework::Result BsMenuMyDesign::Draw()
{
    m_NameWindow.Draw();
    m_Choice.Draw();
    m_SubChoice.Draw();
    m_Control.DrawDraggedIcons();
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
    return oml::framework::RESULT_SUCCESS;
}

// 0x0025AA14 slot 0x0C
oml::framework::Result BsMenuMyDesign::Initialize()
{
    switch (m_InitStep) {
    case 0: {
        const bool isNameRead = m_NameWindow.ReadArchive();
        if (!(m_Reader.ReadArc("Layout/mydsnWin/m_design.arc") & isNameRead)) {
            break;
        }
        m_InitStep++;
    }
        // fallthrough
    case 1:
        m_NameWindow.Setup(NULL);
        m_InitStep++;
        break;
    case 2:
        m_Choice.SetupTextBoxes(m_NameWindow.m_IsArchiveRead ? &m_NameWindow.m_Reader : NULL);
        m_InitStep++;
        break;
    case 3:
        m_SubChoice.SetupTextBoxes(m_NameWindow.m_IsArchiveRead ? &m_NameWindow.m_Reader : NULL);
        m_SubChoice.GetWindow()->m_IsCursorRestored = false;
        m_InitStep++;
        break;
    case 4: {
        m_Layout.m_pArcReader = &m_Reader;
        g_FormatBuffer.format("%s.bclyt", "m_design_scrn");
        m_Layout.Build(g_FormatBuffer.getCString(), NULL, CMD_CACHE_SIZE);
        DragIconGroup::SetupArg arg = {
            &m_Reader,
            &m_Layout,
            NULL,
            NULL,
            "m_design_scrn_on_itm_hole.bclan",
            NULL,
            "m_design_icon_touch.bclan",
            "m_design_icon_select.bclan",
            "m_design_icon_touch_ok.bclan",
            "m_design_icon_select_ok.bclan",
            "m_design_icon_catch.bclan",
        };
        arg.marker = m_Layout.FindPane("N_dsgn_crsl");
        arg.resAcc = &m_Reader;
        m_Group.Setup(arg);
        SetupIcons();
        m_InitStep++;
        break;
    }
    case 5: {
        m_Control.InitializeDrag();
        m_Control.AddGroup(&m_Group);
        ButtonActionControl::Description desc = {
            &m_Reader,
            &m_Layout,
            NULL,
            "m_design_scrn_touch.bclan",
            "m_design_scrn_select.bclan",
            "m_design_scrn_touch_ok.bclan",
            "m_design_scrn_select_ok.bclan",
            BUTTON_CURSOR_TIMER,
            NULL,
        };
        m_ButtonControl.Initialize(desc, NULL);
        ButtonActionNode::Info info = {
            m_Layout.FindPane("B_chara_00"), m_Layout.FindGroup("G_Mii"), nn::math::VEC2(0.0f, 0.0f), 0, 0, NULL,
        };
        m_Button.Initialize(info);
        m_ButtonControl.AddNode(&m_Button, true);
        m_ButtonControl.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR_PERMANENT |
                                   ButtonActionControl::ENABLE_NODE_SHORTCUT;
        m_ButtonControl.m_Flags &= ~ButtonActionControl::FLAG_80;
        g_FormatBuffer.format("%s_%s.bclan", "m_design_scrn", "in");
        m_InAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        g_FormatBuffer.format("%s_%s.bclan", "m_design_scrn", "out");
        m_OutAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        SetupFigure();
        Start("BsMenuMyDesign", s_StateInfos, 21);
        m_IsBusy = true;
        m_InitStep++;
        return oml::framework::RESULT_SUCCESS;
    }
    default:
        return oml::framework::RESULT_SUCCESS;
    }
    return oml::framework::RESULT_RETRY;
}

// 0x0025AEC0 slot 0x24
oml::framework::Result BsMenuMyDesign::Calc()
{
    if (BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) {
        Change(&BsMenuMyDesign::State_WindowOut);
    }
    if (m_ClearsTabFlag) {
        BsMenuTab::s_Flags &= ~BsMenuTab::DO_NOT_UPDATE_BUTTONS;
        m_ClearsTabFlag = false;
    }
    ButtonActionControl* buttonControl = &m_ButtonControl;
    const bool isBusy = m_IsBusy || buttonControl->IsSelectOkDone() || buttonControl->IsSelectOkOngoing();
    if (isBusy) {
        m_Control.m_Flags |= ButtonActionControl::DISABLED;
    } else {
        m_Control.m_Flags &= ~ButtonActionControl::DISABLED;
    }
    DragIconControl* control = &m_Control;
    control->DragIconControl::Update();
    const bool isDisabled = m_HasNoMii || m_IsBusy || control->IsSelectOkDone() || control->IsSelectOkOngoing() ||
                            m_Control.m_IsDragging;
    if (isDisabled) {
        buttonControl->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        buttonControl->m_Flags &= ~ButtonActionControl::DISABLED;
    }
    buttonControl->ButtonActionControl::Update();
    Call();
    m_NameWindow.Update();
    m_Choice.Run();
    m_SubChoice.Run();
    m_Layout.Animate();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0025B0B0 slot 0x18
oml::framework::Result BsMenuMyDesign::Finalize()
{
    BsMenuTab::s_Flags &= ~BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    m_Layout.UnbindAllAnimation();
    m_MiiTexture.DestroyDynamic();
    m_NameWindow.Finalize();
    m_Choice.Finalize();
    m_SubChoice.Finalize();
    m_Control.Finalize();
    m_Reader.Clear();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0025B120 (name is ours)
void BsMenuMyDesign::SetupFigure()
{
    SvPlayer* player = SvGetCurrentPlayer();
    const bool hasMii = player->playerMii.hasMii != 0;
    nw::gfx::res::ResImageTexture::DynamicDescription description;
    description.height = FIGURE_TEXTURE_SIZE;
    description.width = FIGURE_TEXTURE_SIZE;
    description.mipmapLevels = 1;
    description.locationFlag = nw::gfx::res::ResTexture::LOCATION_VRAM_A;
    description.pLocationAddress = NULL;
    description.format = nw::gfx::res::ResTexture::FORMAT_RGBA4;
    description.isCleared = true;
    description.isAllocated = true;
    m_MiiTexture = nw::gfx::res::ResImageTexture::CreateDynamic(description, ssys::ma::lyt::GetDeviceAllocator());
    m_pMiiPicture = m_Layout.FindPicture("P_Mii_texture");
    m_pMiiLogo = m_Layout.FindPicture("P_Mii_logo");
    nw::lyt::Material* material = m_pMiiPicture->GetMaterial(0);
    if (hasMii) {
        SetFlagVisible(m_Layout.FindPane("N_Mii"), true);
        const SvMiiData* mii = Func753C84(&player->playerMii);
        const nw::gfx::res::ResImageTextureData* texture = m_MiiTexture.ptr();
        const nw::gfx::res::ResImageData* image = texture->image.To<nw::gfx::res::ResImageData>();
        m_MiiIcon.Set(reinterpret_cast<uptr>(image->data.ToPtr()), GL_RGBA4, texture->width, texture->height,
                      mii);
        cfl::AddIcon(&m_MiiIcon);
        nw::lyt::TexMap texMap = material->GetTexMapAry()[0];
        texture = m_MiiTexture.ptr();
        texMap.m_Size = nw::lyt::TexSize(texture->width, texture->height);
        texMap.Update();
        texture = m_MiiTexture.ptr();
        texMap.m_RealSize = nw::lyt::TexSize(texture->width, texture->height);
        texMap.Update();
        texMap.m_Bits.format = nw::lyt::TEXFORMAT_RGBA4;
        texMap.Update();
        image = m_MiiTexture.ptr()->image.To<nw::gfx::res::ResImageData>();
        const void* address = image->pLocationAddress != NULL ? image->pLocationAddress : image->data.ToPtr();
        texMap.m_PhysicalAddress = nngxGetPhysicalAddr(reinterpret_cast<uptr>(address));
        material->GetTexMapAry()[0] = texMap;
        material->SetCacheDirty();
        m_HasNoMii = false;
        const SvFgName* hat = player->playerAppearance.playerOutfit.GetHat();
        if (hat->IsEmpty() || hat->GetKind() != item::KIND_MII) {
            SetFlagVisible(m_pMiiLogo, false);
        } else {
            SetFlagVisible(m_pMiiPicture, false);
        }
    } else {
        SetFlagVisible(m_Layout.FindPane("N_Mii"), false);
        m_HasNoMii = true;
        const nw::lyt::TextureInfo info =
            m_Reader.GetResourceAccessorVRAM()->nw::lyt::ArcResourceAccessor::GetTexture("my_mde_mii.bclim");
        if (info.physicalAddress != 0) {
            material->GetTexMapAry()[0].Set(info);
            material->SetCacheDirty();
        }
    }
    m_Button.SetSeOk(SE_SYS_ITEM_MII_SELECTED);
    m_Button.SetOkSoundEnabled(true);
    m_Button.SetSe(SE_SYS_ITEM_MII_ACTIVE);
    m_Button.m_SoundEnabled = true;
    m_Button.m_SoundMode = true;
    if (m_HasNoMii) {
        m_ButtonControl.m_Flags |= ButtonActionControl::DISABLED;
    } else {
        m_ButtonControl.m_Flags &= ~ButtonActionControl::DISABLED;
    }
}

// 0x0025B4B0 (name is ours)
void BsMenuMyDesign::SetupIcons()
{
    const sead::SafeStringBase<char> name("BsMenuMyDesign");
    m_Allocator.CreateExpHeap(ICON_HEAP_SIZE, ssys::ma::lyt::GetAllocator()->m_pHeap, name,
                              sead::Heap::HEAP_DIRECTION_FORWARD, false);
    nw::gfx::res::ResImageTexture::DynamicDescription description;
    description.height = ICON_TEXTURE_SIZE;
    description.width = ICON_TEXTURE_SIZE;
    description.mipmapLevels = 1;
    description.locationFlag = nw::gfx::res::ResTexture::LOCATION_VRAM_A;
    description.pLocationAddress = NULL;
    description.format = nw::gfx::res::ResTexture::FORMAT_RGBA4;
    description.isCleared = false;
    description.isAllocated = true;
    SvPlayerDesigns* designs = GetDesigns();
    for (u32 i = 0; i < DESIGN_NUM; i++) {
        MyDesignDragIconNode* node = &m_Nodes[i];
        node->Setup(i, &m_Reader);
        node->m_Texture = nw::gfx::res::ResImageTexture::CreateDynamic(description, &m_Allocator);
        node->m_pDesign = const_cast<SvMyDesign*>(
            static_cast<const SvPlayerDesigns*>(designs)->GetDesign(designs->GetOrderedIndex(static_cast<u8>(i))));
        node->Refresh();
        node->MyDesignDragIconNode::SetSounds(true);
        g_FormatBuffer.format("%s_%02d", "B_dsgn", i);
        m_Group.AddNode(static_cast<DragIconNode*>(node), m_Layout.FindPane(g_FormatBuffer.getCString()));
    }
}

// 0x0025B628 (name after the RTTI)
BsMenuMyDesign::BsMenuMyDesign()
    : m_pMiiPicture(NULL), m_pMiiLogo(NULL), m_MiiTexture(NULL), m_Unknown0x22A0(0), m_Unknown0x22A4(0),
      m_HoverSlot(-1), m_PlaceHandle(-1), m_Message(-1), m_HasNoMii(false), m_IsBusy(false), m_ClearsTabFlag(false),
      m_InitStep(0)
{
}
