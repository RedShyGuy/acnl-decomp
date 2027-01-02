#include "Item/dItemDragWindow.h"
#include "Player/dPlayerWork.h"
#include "Player/dPlayerApi.h"
#include "Camera/camera_Api.h"

#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Item/dItemExtern.h"
#include "Item/dOutfitAccessor.h"
#include "Item/item_Api.h"
#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "Player/player_Extern.h"
#include "script/dSys2DUiLabel.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "Sound/sound_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "font/dMgr.h"
#include "nw/lyt/lyt_Pane.h"
#include "nw/lyt/lyt_TextBox.h"
#include "script/dNumberFormat.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DMailLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordFix.h"
#include "sead/seadFixedSafeString.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"

namespace {
// the layer of the layouts of the window
const u8 WINDOW_LAYER = 131;
// the sizes of the command caches of the layouts
const u32 WINDOW_CMD_CACHE_SIZE = 0xF000;
const u32 CHARA_CMD_CACHE_SIZE = 0x3000;
// the number of pocket slots
const u32 SLOT_COUNT = 16;
// the indices of the buttons of the wallet, the figure (and its button) and the stage button
const s32 WALLET_INDEX = 16;
const s32 CHARA_INDEX = 17;
const s32 STAGE_INDEX = 18;
// the digits of the bells
const s32 BELL_DIGITS = 5;

// the sounds of a part of the window (the same stores as ItemDragIconNode::SetSounds)
inline void SetPartSounds(PartsDragIconNode* node, SeID se, SeID seOk)
{
    node->m_SeOk = seOk;
    node->m_OkSoundEnabled = true;
    node->m_Se = se;
    node->m_SoundEnabled = true;
    node->m_SoundMode = true;
}
} // namespace

// the animations of item_scrn per kind (in and out)
// 0x00954284 (name is ours)
const char* s_ItemDragWindowInAnims[10] = {
    "item_scrn_in.bclan",       "item_scrn_in.bclan",       "item_scrn_in_set.bclan",   "item_scrn_in_set.bclan",
    "item_scrn_in_set.bclan",   "item_scrn_in_title.bclan", "item_scrn_in_title.bclan", "item_scrn_in_title.bclan",
    "item_scrn_in_title.bclan", "item_scrn_in_with_ltr.bclan",
};
// 0x009542AC (name is ours)
const char* s_ItemDragWindowOutAnims[10] = {
    "item_scrn_out.bclan",       "item_scrn_out.bclan",       "item_scrn_out_set.bclan",   "item_scrn_out_set.bclan",
    "item_scrn_out_set.bclan",   "item_scrn_out_title.bclan", "item_scrn_out_title.bclan", "item_scrn_out_title.bclan",
    "item_scrn_out_title.bclan", "item_scrn_out.bclan",
};

// 0x0087A1EC
const ItemDragWindow::Info ItemDragWindow::s_StateInfos[8] = {
    {"待機", &ItemDragWindow::Trans_Wait, &ItemDragWindow::State_Wait},
    {"item win in", &ItemDragWindow::Trans_ItemWinIn, &ItemDragWindow::State_ItemWinIn},
    {"item win out", &ItemDragWindow::Trans_ItemWinOut, &ItemDragWindow::State_ItemWinOut},
    {"letter in", &ItemDragWindow::Trans_LetterIn, &ItemDragWindow::State_LetterIn},
    {"letter out", &ItemDragWindow::Trans_LetterOut, &ItemDragWindow::State_LetterOut},
    {"icon change", &ItemDragWindow::Trans_IconChange, &ItemDragWindow::State_IconChange},
    {"icon change1", &ItemDragWindow::Trans_IconChange1, &ItemDragWindow::State_IconChange1},
    {"icon change2", &ItemDragWindow::Trans_IconChange2, &ItemDragWindow::State_IconChange2},
};

inline void ItemDragWindow::SetPartsActive(bool active)
{
    m_Parts[0].m_IsDropTarget = active;
    m_Parts[0].m_IsActive = active;
    m_Parts[1].m_IsDropTarget = active;
    m_ButtonIcon.m_IsActive = active;
    m_Parts[2].m_IsDropTarget = active;
    m_Parts[2].m_IsActive = false;
}

// 0x0071975C (name is ours)
bool ItemDragWindow::IsPocketSlot(u32 slot) const
{
    bool result = false;
    if (slot <= 15) {
        result = true;
    }
    return result;
}

// 0x0071976C (name is ours)
bool ItemDragWindow::IsWaiting() const
{
    return IsState(&ItemDragWindow::State_Wait);
}

// 0x0026EB7C letter in
void ItemDragWindow::State_LetterIn()
{
    if (m_LetterInAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_LetterInAnim);
        Change(&ItemDragWindow::State_Wait);
        return;
    }
    m_LetterInAnim.IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
}

// 0x0026D494 (name is ours)
void ItemDragWindow::GetItemName(script::IWord* word, u32 slot)
{
    if (SvGetCurrentPlayer()->inventory.GetItem(slot)->Func769190()) {
        script::UiMgr* ui = script::UiMgr::s_pInstance;
        ui->Begin(NULL);
        ui->ReadWord(word, "SYS_2D_UI", SYS_2D_UI_ITEM_NAME_PRESENT, 0);
        ui->End(NULL);
        return;
    }
    switch (SvGetCurrentPlayer()->inventory.GetAppearance(slot)) {
    case SvPlayerInventory::ITEM_APPEARANCE_PRESENT:
        word->Copy(SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_PRESENT)).GetName(NULL));
        return;
    case SvPlayerInventory::ITEM_APPEARANCE_MAIL: {
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player != NULL) {
            SvPlayerUnk8D84* present = &player->unk_0x8D84;
            if (present->unk_0x6C.IsEmpty() ||
                !Func2FE704(SvGetCurrentPlayer()->inventory.GetItem(slot), &present->unk_0x6C)) {
                break;
            }
            script::UiMgr* ui = script::UiMgr::s_pInstance;
            ui->Begin(NULL);
            {
                script::WordFix<9> name;
                Func56E310(&name, present->GetMini(1));
                ui->m_System.m_pPhrase->SetWord2B8(name, 0);
            }
            ui->ReadWord(word, "SYS_2D_Mail", SYS_2D_MAIL_TO, 0);
            ui->End(NULL);
            return;
        }
    }
    // fall through
    case SvPlayerInventory::ITEM_APPEARANCE_WRAP_PRESENT: {
        script::UiMgr* ui = script::UiMgr::s_pInstance;
        ui->Begin(NULL);
        ui->ReadWord(word, "SYS_2D_UI", SYS_2D_UI_ITEM_NAME_WHAT_WAS_THIS, 0);
        ui->End(NULL);
        return;
    }
    default:
        break;
    }
    word->Copy(script::WordFix<33>(*SvGetCurrentPlayer()->inventory.GetItem(slot), NULL));
}

// 0x0026D7A4 (name is ours)
void ItemDragWindow::SetupChara()
{
    m_pCharaPane = m_Layout.FindPane("N_pos_chara");
    m_pCharaPane->AppendChild(m_CharaLayout.GetRootPane());
    m_pBellPane = m_Layout.FindPane("N_bell");
    m_pBellText = m_Layout.FindTextBox("T_bell_00");
    m_ShownBells = PlayerGetOwnSvPlayer()->pocketMoney.Get();
    m_Bells = m_ShownBells;
    {
        script::NumberFormat format;
        format.Format(&m_BellWord, m_ShownBells, BELL_DIGITS);
        m_pBellText->SetString(reinterpret_cast<const wchar_t*>(m_BellBuffer), 0);
    }
    m_CharaPoseAnim.Initialize(PlayerIsMale() ? "item_scrn_chara_boy.bclan" : "item_scrn_chara_girl.bclan", &m_Reader);
    UpdateCharaPose();
    m_CharaSet00Anim.Initialize("item_scrn_chara_set_00.bclan", &m_Reader);
    m_CharaSet01Anim.Initialize("item_scrn_chara_set_01.bclan", &m_Reader);
}

// 0x0026D8E4 (name is ours)
void ItemDragWindow::UpdateIcons()
{
    for (u32 i = 0; i < SLOT_COUNT; i++) {
        ItemDragIconNode* node = GetIconNode(i);
        const SvFgName* item = SvGetCurrentPlayer()->inventory.GetItem(i);
        if (item->IsEmpty()) {
            node->SetIconVisible(false);
            node->m_IsActive = false;
        } else {
            node->SetItem(*item, SvGetCurrentPlayer()->inventory.GetAppearance(i));
        }
    }
}

// 0x0026EBD4 item win in
void ItemDragWindow::State_ItemWinIn()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim);
        m_Control.SetFlags(ButtonActionControl::DISABLED, false);
        Change(&ItemDragWindow::State_Wait);
        return;
    }
    m_InAnim.IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
}

// 0x0026D9F4 (name is ours)
void ItemDragWindow::UpdateBells()
{
    const s32 bells = PlayerGetOwnSvPlayer()->pocketMoney.Get();
    if (m_Bells != bells) {
        m_Bells = bells;
        s32 difference = bells - m_ShownBells;
        if (difference < 0) {
            difference = -difference;
        }
        const s32 step = difference / 15;
        m_BellStep = step;
        if (step % 5 == 0) {
            m_BellStep = step - 1;
        }
        if (m_BellStep == 0) {
            m_BellStep = 1;
        }
        m_IsBellRolling = true;
    }
    if (m_IsBellRolling == true) {
        if (ssys::ma::Chase(&m_ShownBells, m_Bells, m_BellStep)) {
            m_IsBellRolling = false;
            SoundMgr::PlaySound(SE_SYS_MONEY_ROLL_F, 0.0f);
        } else {
            SoundMgr::SSetHeldSoundPan(SE_SYS_MONEY_ROLL, 0.0f);
        }
        {
            script::NumberFormat format;
            format.Format(&m_BellWord, m_ShownBells, BELL_DIGITS);
            m_pBellText->SetString(reinterpret_cast<const wchar_t*>(m_BellBuffer), 0);
        }
        m_Layout.m_IsAnimationChanged = true;
    }
}

// 0x0026DB6C (name is ours)
bool ItemDragWindow::IsFishOutdoors(const SvFgName* item)
{
    if (!stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        return false;
    }
    const item::Kind kind = item->GetKind();
    return kind == item::KIND_FISH || kind == item::KIND_DIVE_FISH;
}

// 0x0026ECF4 letter out
void ItemDragWindow::State_LetterOut()
{
    if (m_LetterOutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_LetterOutAnim);
        SetPartsActive(true);
        m_IsLetterShown = false;
        SetFlagVisible(m_pCharaPane, true);
        Change(&ItemDragWindow::State_Wait);
        return;
    }
    m_LetterOutAnim.IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
}

// 0x0026DBFC 待機
void ItemDragWindow::Trans_Wait()
{
    // empty (in the original too)
}

// 0x0026DC00 (name is ours)
void ItemDragWindow::UpdateIcon(u32 slot)
{
    ItemDragIconNode* node = GetIconNode(slot);
    const SvFgName* item = SvGetCurrentPlayer()->inventory.GetItem(slot);
    if (item->IsEmpty()) {
        node->SetIconVisible(false);
        node->m_IsActive = false;
        return;
    }
    node->SetItem(*item, SvGetCurrentPlayer()->inventory.GetAppearance(slot));
}

// 0x0026ED8C item win out
void ItemDragWindow::State_ItemWinOut()
{
    if (m_pOutAnim->IsDone()) {
        m_Layout.UnbindAnimation(m_pOutAnim);
        Change(&ItemDragWindow::State_Wait);
        return;
    }
    m_pOutAnim->IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
}

// 0x0026E80C (name is ours)
nw::lyt::Pane* ItemDragWindow::GetIconParentPane(u32 slot)
{
    return GetIconNode(slot)->GetParentPane();
}

// 0x0026E85C (name is ours)
bool ItemDragWindow::IsInsectOutdoors(const SvFgName* item)
{
    if (!stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        return false;
    }
    return item->GetKind() == item::KIND_INSECT;
}

// 0x0026E894 (name after the address)
bool ItemDragWindow::Func26E894(const SvFgName* item)
{
    bool result = false;
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()) && item->Func30B658()) {
        result = Func76B29C(item);
    }
    return result;
}

// 0x0026E8DC (name is ours)
void ItemDragWindow::SetIconSelected(u32 slot, bool selected)
{
    ItemDragIconNode* node = GetIconNode(slot);
    if (selected) {
        node->m_IsPressed = true;
        node->Animate(node->m_TouchOk, node->m_IsPressed);
        node->Animate(node->m_SelectOk, node->m_IsPressed);
        node->m_IsActive = false;
    } else {
        node->Select(false, false);
        node->m_IsActive = true;
    }
}

// 0x0026EE7C icon change
void ItemDragWindow::State_IconChange()
{
    if (PlayerIsChangeToolDone()) {
        Change(&ItemDragWindow::State_IconChange1);
    }
}

// 0x0026EEAC icon change1
void ItemDragWindow::State_IconChange1()
{
    if (m_CharaSet00Anim.IsDone()) {
        m_Layout.UnbindAnimation(&m_CharaSet00Anim, m_CharaLayout.FindGroup("G_chara"), false);
        UpdateCharaPose();
        Change(&ItemDragWindow::State_IconChange2);
        return;
    }
    m_CharaSet00Anim.IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
}

// 0x0026EA34 (name is ours)
void ItemDragWindow::UpdateCharaPose()
{
    // the frame of the pose after the held tool
    f32 frame = 0.0f;
    switch (PlayerGetOwnSvPlayer()->playerAppearance.playerOutfit.GetHeldItem()->GetKind()) {
    case item::KIND_WATERING_CAN:
        frame = 5.0f;
        break;
    case item::KIND_AXE:
        frame = 2.0f;
        break;
    case item::KIND_NET:
        frame = 3.0f;
        break;
    case item::KIND_ROD:
        frame = 4.0f;
        break;
    case item::KIND_SHOVEL:
        frame = 1.0f;
        break;
    case item::KIND_SLINGSHOT:
        frame = 7.0f;
        break;
    case item::KIND_HAMMER:
        frame = 9.0f;
        break;
    case item::KIND_MEGAPHONE:
        frame = 6.0f;
        break;
    case item::KIND_UMBRELLA:
    case item::KIND_MY_DESIGN_OBJECT:
        frame = 8.0f;
        break;
    default:
        break;
    }
    m_Layout.BindAnimation(&m_CharaPoseAnim, m_CharaLayout.FindGroup("G_chara"), false);
    m_CharaPoseAnim.SetFrame(frame);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_CharaPoseAnim, m_CharaLayout.FindGroup("G_chara"), false);
}

// 0x0026E9CC (name is ours)
void ItemDragWindow::StartItemWinInWithLetter()
{
    Change(&ItemDragWindow::State_ItemWinIn);
    SetPartsActive(false);
    m_IsLetterShown = true;
    SetFlagVisible(m_pCharaPane, false);
}

// 0x007197BC (name is ours)
bool ItemDragWindow::IsMoving() const
{
    return IsState(&ItemDragWindow::State_ItemWinOut) | IsState(&ItemDragWindow::State_ItemWinIn);
}

// 0x0026EC40 letter in
void ItemDragWindow::Trans_LetterIn()
{
    m_Layout.BindAnimation(&m_LetterInAnim);
    m_LetterInAnim.SetFrame(0.0f);
    m_Layout.m_IsAnimationChanged = true;
    SetPartsActive(false);
    m_IsLetterShown = true;
    SetFlagVisible(m_pCharaPane, false);
}

// 0x0026ECBC item win in
void ItemDragWindow::Trans_ItemWinIn()
{
    m_Layout.BindAnimation(&m_InAnim);
    m_InAnim.SetFrame(0.0f);
    m_Layout.m_IsAnimationChanged = true;
}

// 0x0026D9A0 (name is ours)
void ItemDragWindow::RequestLetterIn()
{
    if (IsState(&ItemDragWindow::State_Wait)) {
        Change(&ItemDragWindow::State_LetterIn);
    }
}

// 0x0026DBA8 (name is ours)
void ItemDragWindow::RequestLetterOut()
{
    if (IsState(&ItemDragWindow::State_Wait)) {
        Change(&ItemDragWindow::State_LetterOut);
    }
}

// 0x0026EDDC letter out
void ItemDragWindow::Trans_LetterOut()
{
    m_Layout.BindAnimation(&m_LetterOutAnim);
    m_LetterOutAnim.SetFrame(0.0f);
    m_Layout.m_IsAnimationChanged = true;
}

// 0x0026EE0C item win out
void ItemDragWindow::Trans_ItemWinOut()
{
    m_pOutAnim = m_IsLetterShown ? &m_OutWithLetterAnim : &m_OutAnim;
    m_Layout.BindAnimation(m_pOutAnim);
    m_pOutAnim->SetFrame(0.0f);
    m_Control.SetFlags(ButtonActionControl::DISABLED, true);
    m_Layout.m_IsAnimationChanged = true;
}

// 0x0026DCA0 (name is ours)
bool ItemDragWindow::Equip(u32 slot, OutfitAccessor* outfit, bool isMenuUpdate, bool isOtherMessage)
{
    SvFgName item(*SvGetCurrentPlayer()->inventory.GetItem(slot));
    item.GetKind(); // (the result is not used)
    const item::ParamKind itemKind = GetItemParamKind(&item);
    const item::ClothesPart part = GetItemClothesPart(&item);
    SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
    switch (part) {
    case item::CLOTHES_PART_TOOL:
        // a tool
        if (!Func76BA8C(&item)) {
            return false;
        }
        if (!Func2BFF98(inventory, slot, outfit->GetHeldItem(), 0, 1)) {
            Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, 1);
        }
        if (outfit->m_pOutfit != NULL) {
            PlayerStartChangeTool(&item, 0);
            PlayerSetPocketSlot(&g_PlayerWork.pocketSlot, slot);
            Change(&ItemDragWindow::State_IconChange);
            UpdateIcon(slot);
            return true;
        }
        break;
    case item::CLOTHES_PART_ACCESSORY: {
        // the accessory (a hat that does not go with it comes off)
        const SvFgName* accessory = outfit->GetAccessory();
        const SvFgName* hat = outfit->GetHat();
        SvFgName newHat(*outfit->GetHat());
        bool isHatOff = false;
        if (!accessory->IsEmpty()) {
            if (!Func2BFF98(inventory, slot, accessory, 0, 1)) {
                Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, 1);
            }
        } else if (hat->IsEmpty() || hat->Func303238()) {
            Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, 1);
        } else {
            if (!Func2BFF98(inventory, slot, hat, 0, 1)) {
                Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, 1);
            }
            newHat = SvFgName::s_Empty;
            isHatOff = true;
        }
        if (outfit->m_pOutfit != NULL) {
            if (isHatOff) {
                PlayerChangeHatAndAccessory(&newHat, &item, 0);
            } else {
                PlayerChangeAccessory(&item, 0);
            }
        } else {
            outfit->SetHat(newHat);
            outfit->SetAccessory(item);
        }
        break;
    }
    case item::CLOTHES_PART_HAT: {
        // the hat (an accessory that does not go with it comes off)
        const SvFgName* hat = outfit->GetHat();
        const SvFgName* accessory = outfit->GetAccessory();
        SvFgName newAccessory(*outfit->GetAccessory());
        bool isAccessoryOff = false;
        if (item.Func303238()) {
            if (!Func2BFF98(inventory, slot, hat, 0, 1)) {
                Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, 1);
            }
        } else if (accessory->IsEmpty()) {
            if (!Func2BFF98(inventory, slot, hat, 0, 1)) {
                Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, 1);
            }
        } else {
            // the hat and the accessory both go into the pockets
            s32 needed = 1;
            const s32 free = inventory->Func72519C() + 1;
            if (!hat->IsEmpty() && !hat->Func30F704()) {
                needed = 2;
            }
            if (free < needed) {
                m_Message = isOtherMessage ? 24 : 5;
                return false;
            }
            s32 accessorySlot = inventory->FindEmptySlot();
            if (accessorySlot < 0 || hat->IsEmpty() || hat->Func30F704()) {
                accessorySlot = slot;
            }
            if (!hat->IsEmpty()) {
                if (hat->Func30F704() || !Func2BFF98(inventory, slot, hat, 0, 1)) {
                    Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, 1);
                }
            }
            if (!Func2BFF98(inventory, accessorySlot, accessory, 0, 1)) {
                Func2BFF98(inventory, accessorySlot, &SvFgName::s_Empty, 0, 1);
            }
            UpdateIcon(accessorySlot);
            newAccessory = SvFgName::s_Empty;
            isAccessoryOff = true;
        }
        if (outfit->m_pOutfit != NULL) {
            if (isAccessoryOff) {
                PlayerChangeHatAndAccessory(&item, &newAccessory, 0);
            } else {
                PlayerChangeHat(&item, 0);
            }
        } else {
            outfit->SetHat(item);
            outfit->SetAccessory(newAccessory);
        }
        break;
    }
    case item::CLOTHES_PART_TOPS:
        // the tops (a bottom that does not go with them comes off)
        if (itemKind == item::PARAM_KIND_WET_SUIT) {
            const SvFgName* tops = outfit->GetTops();
            if (tops->GetKind() != item::KIND_TOPS_WET_SUIT || !Func2BFF98(inventory, slot, tops, 0, 1)) {
                Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, 1);
            }
            if (outfit->m_pOutfit != NULL) {
                PlayerChangeTopWear(&item, 0);
            } else {
                outfit->SetTops(item);
            }
        } else {
            SvFgName oldTops(*outfit->GetTops());
            const SvFgName* bottom = outfit->GetBottom();
            SvFgName newBottom(*outfit->GetBottom());
            bool isBottomOff = false;
            if (Func76A68C(&oldTops) || oldTops.IsEmpty() || Func76BEB0(&oldTops)) {
                if (Func76B4D8(&item)) {
                    s32 bottomSlot = inventory->FindEmptySlot();
                    if (bottomSlot < 0 && (oldTops.IsEmpty() || oldTops.Func30F704() || bottom->IsEmpty())) {
                        bottomSlot = slot;
                    }
                    if (Func76BD8C(outfit->GetBottom()) && bottomSlot < 0) {
                        m_Message = isOtherMessage ? 24 : 4;
                        return false;
                    }
                    if (oldTops.IsEmpty() || oldTops.Func30F704()) {
                        if (bottom->IsEmpty()) {
                            Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, 1);
                            goto apply;
                        }
                        oldTops = *bottom;
                        newBottom = SvFgName::s_Empty;
                        isBottomOff = true;
                    } else if (!bottom->IsEmpty()) {
                        if (!Func2BFF98(inventory, bottomSlot, bottom, 0, 1)) {
                            Func2BFF98(inventory, bottomSlot, &SvFgName::s_Empty, 0, 1);
                        }
                        UpdateIcon(bottomSlot);
                        newBottom = SvFgName::s_Empty;
                        isBottomOff = true;
                    }
                }
            } else if (Func76B4D8(&oldTops) || oldTops.Func30F704()) {
                if (Func76A68C(&item)) {
                    newBottom = SvFgName::s_Empty;
                }
            }
            if (!Func2BFF98(inventory, slot, &oldTops, 0, 1)) {
                Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, 1);
            }
        apply:
            if (outfit->m_pOutfit != NULL) {
                if (isBottomOff) {
                    PlayerStartChangeTopAndBottom(&item, &newBottom, 0);
                } else {
                    PlayerChangeTopWear(&item, 0);
                }
            } else {
                outfit->SetTops(item);
                outfit->SetBottom(newBottom);
            }
        }
        break;
    case item::CLOTHES_PART_BOTTOMS: {
        // the bottom (tops of one piece come off)
        const SvFgName* tops = outfit->GetTops();
        if (Func76B4D8(tops)) {
            if (!Func2BFF98(inventory, slot, tops, 0, 1)) {
                Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, 1);
            }
            if (outfit->m_pOutfit != NULL) {
                PlayerStartChangeTopAndBottom(&SvFgName::s_Empty, &item, 0);
                break;
            }
            outfit->SetTops(SvFgName::s_Empty);
        } else {
            if (!Func2BFF98(inventory, slot, outfit->GetBottom(), 0, 1)) {
                Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, 1);
            }
            if (outfit->m_pOutfit != NULL) {
                PlayerChangeBottomWear(&item, 0);
                break;
            }
        }
        outfit->SetBottom(item);
        break;
    }
    case item::CLOTHES_PART_SOCKS:
        // the socks
        if (!Func2BFF98(inventory, slot, outfit->GetSocks(), 0, 1)) {
            Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, 1);
        }
        if (outfit->m_pOutfit != NULL) {
            PlayerChangeSocks(&item, 0);
        } else {
            outfit->SetSocks(item);
        }
        break;
    case item::CLOTHES_PART_SHOES:
        // the shoes
        if (!Func2BFF98(inventory, slot, outfit->GetShoes(), 0, 1)) {
            Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, 1);
        }
        if (outfit->m_pOutfit != NULL) {
            PlayerChangeShoes(&item, 0);
        } else {
            outfit->SetShoes(item);
        }
        break;
    case item::CLOTHES_PART_NONE:
        return false;
    default:
        break;
    }
    UpdateIcon(slot);
    if (isMenuUpdate) {
        camera::StartState2B();
    }
    return true;
}

// 0x0026EEA8 icon change
void ItemDragWindow::Trans_IconChange()
{
    // empty (in the original too)
}

// 0x0026E978 (name is ours)
void ItemDragWindow::RequestIconChange()
{
    if (IsState(&ItemDragWindow::State_Wait)) {
        Change(&ItemDragWindow::State_IconChange);
    }
}

// 0x0026EF24 icon change2
void ItemDragWindow::State_IconChange2()
{
    if (m_CharaSet01Anim.IsDone()) {
        m_Layout.UnbindAnimation(&m_CharaSet01Anim, m_CharaLayout.FindGroup("G_chara"), false);
        Change(&ItemDragWindow::State_Wait);
        return;
    }
    m_CharaSet01Anim.IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
}

// 0x0026EF9C icon change1
void ItemDragWindow::Trans_IconChange1()
{
    m_Layout.BindAnimation(&m_CharaSet00Anim, m_CharaLayout.FindGroup("G_chara"), false);
    m_CharaSet00Anim.SetFrame(0.0f);
    m_Layout.m_IsAnimationChanged = true;
}

// 0x0026EFEC icon change2
void ItemDragWindow::Trans_IconChange2()
{
    m_Layout.BindAnimation(&m_CharaSet01Anim, m_CharaLayout.FindGroup("G_chara"), false);
    m_CharaSet01Anim.SetFrame(0.0f);
    m_Layout.m_IsAnimationChanged = true;
}

// 0x0026F044 (name is ours)
void ItemDragWindow::Draw()
{
    m_Layout.Animate();
    ::Layout& charaLayout = m_CharaLayout;
    if (charaLayout.m_IsAnimationChanged) {
        charaLayout.Animate();
    }
    m_Control.DrawDraggedIcons();
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
}

// 0x0026F098 (name is ours)
void ItemDragWindow::EndDrag()
{
    if (m_Control.m_pFunc != &ButtonActionControl::State_Custom) {
        if (m_Control.IsSelectOkDone() && m_Control.m_pDropTarget != NULL) {
            m_Control.EndDrag(true, SE_SYS_ITEM_ICON_SET);
        } else {
            m_Control.Reset();
        }
    }
    m_Control.SetFlags(ButtonActionControl::DISABLED, false);
}

// 0x0026F128 (name is ours)
void ItemDragWindow::SetIconDisabled(u32 slot, bool disabled)
{
    if (GetIconNode(slot)->IsIconVisible()) {
        GetIconNode(slot)->SetDisabled(disabled);
    }
}

// 0x0026F190 (name is ours)
bool ItemDragWindow::Setup(u8 kind, bool isMulti)
{
    if (m_IsSetUp == true) {
        return true;
    }
    if (m_SetupSlot == 0) {
        m_Kind = kind;
        m_IsMulti = isMulti;
        m_HasChara = kind == KIND_POCKETS || kind == KIND_POCKETS_ISLAND || kind == KIND_CHANGE ||
                     kind == KIND_CHANGE_ISLAND || kind == KIND_LETTERS;
        m_Reader.GetResourceAccessorVRAM()->RegistFont(
            font::Mgr::s_pInstance->GetFontName(font::GARDEN_MSG_16)->getCString(),
            font::Mgr::s_pInstance->GetFont(font::GARDEN_MSG_16));
        m_Reader.GetResourceAccessorVRAM()->RegistFont(
            font::Mgr::s_pInstance->GetFontName(font::GARDEN_NO_F16)->getCString(),
            font::Mgr::s_pInstance->GetFont(font::GARDEN_NO_F16));
        m_Layout.SetArcResAccReader(&m_Reader);
        m_Layout.Build("item_scrn.bclyt", NULL, WINDOW_CMD_CACHE_SIZE);
        m_Layout.SetLayer(WINDOW_LAYER);
        if (m_HasChara) {
            m_CharaLayout.SetArcResAccReader(&m_Reader);
            m_CharaLayout.Build("item_scrn_chara.bclyt", NULL, CHARA_CMD_CACHE_SIZE);
            m_CharaLayout.SetLayer(WINDOW_LAYER);
            m_LetterInAnim.Initialize("item_scrn_in_ltr.bclan", &m_Reader);
            m_LetterOutAnim.Initialize("item_scrn_out_ltr.bclan", &m_Reader);
        }
        m_InAnim.Initialize(s_ItemDragWindowInAnims[m_Kind], &m_Reader);
        m_OutAnim.Initialize(s_ItemDragWindowOutAnims[m_Kind], &m_Reader);
        g_FormatBuffer.format("%s_%s.bclan", "item_scrn", "out_with_ltr");
        m_OutWithLetterAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        m_pCursorPane = m_Layout.FindPane("N_itm_crsl");
        m_Layout.Animate();
        m_IconReader.GetResourceAccessorVRAM()->RegistFont(
            font::Mgr::s_pInstance->GetFontName(font::GARDEN_NO_F16)->getCString(),
            font::Mgr::s_pInstance->GetFont(font::GARDEN_NO_F16));
        if (m_IsMulti) {
            const ItemMultiDragIconGroup::SetupArg arg = {&m_IconReader};
            m_MultiIconGroup.Setup(arg);
        } else if (m_Kind == KIND_CHANGE || m_Kind == KIND_CHANGE_ISLAND) {
            const ItemDragIconGroup::SetupArg arg = {NULL, &m_Layout, NULL, NULL, NULL, &m_IconReader};
            m_IconGroup.Setup(arg);
        } else {
            const ItemDragIconGroup::SetupArg arg = {
                &m_Reader,
                &m_Layout,
                m_Layout.FindPane("N_itm_crsl_00"),
                m_Layout.FindGroup("G_itm_crsl"),
                "item_scrn_on_itm_hole.bclan",
                &m_IconReader,
            };
            m_IconGroup.Setup(arg);
        }
        if (m_HasChara) {
            const DragIconGroup::SetupArg bellArg = {
                &m_Reader,
                &m_Layout,
                m_Layout.FindPane("P_slct_crsl_01"),
                m_Layout.FindGroup("G_bell"),
                "item_scrn_on_itm_hole.bclan",
                &m_Reader,
                "item_scrn_touch.bclan",
                "item_scrn_select.bclan",
                "item_scrn_touch_ok.bclan",
                "item_scrn_select_ok.bclan",
                NULL,
            };
            m_BellGroup.Setup(bellArg);
            m_BellGroup.m_IsDragEnabled = false;
            const DragIconGroup::SetupArg charaArg = {
                NULL,
                &m_CharaLayout,
                NULL,
                NULL,
                NULL,
                &m_Reader,
                "item_scrn_chara_touch.bclan",
                "item_scrn_chara_select.bclan",
                NULL,
                "item_scrn_chara_select_ok.bclan",
                NULL,
            };
            m_CharaGroup.Setup(charaArg);
            m_CharaGroup.m_IsDragEnabled = false;
        }
    }

    // one slot per call
    if (m_IsMulti) {
        m_MultiIcons[m_SetupSlot].Setup(m_SetupSlot, &m_IconReader);
        g_FormatBuffer.format("%s_%02d", "B_itm", m_SetupSlot);
        m_MultiIconGroup.AddNode(&m_MultiIcons[m_SetupSlot], m_Layout.FindPane(g_FormatBuffer.getCString()));
    } else {
        m_Icons[m_SetupSlot].Setup(m_SetupSlot, &m_IconReader);
        g_FormatBuffer.format("%s_%02d", "B_itm", m_SetupSlot);
        m_IconGroup.AddNode(&m_Icons[m_SetupSlot], m_Layout.FindPane(g_FormatBuffer.getCString()));
    }
    UpdateIcon(m_SetupSlot);
    const u16 disabledSlots = BsMenuMgr::s_DisabledPocketSlots;
    if (disabledSlots & (1 << m_SetupSlot)) {
        GetIconNode(m_SetupSlot)->SetDisabled(true);
        GetIconNode(m_SetupSlot)->m_IsActive = false;
    }
    if (m_Kind == KIND_POCKETS || m_Kind == KIND_POCKETS_ISLAND || m_Kind == KIND_CHEST || m_Kind == KIND_STORAGE_3 ||
        m_Kind == KIND_STORAGE_4 || m_Kind == KIND_CHANGE || m_Kind == KIND_CHANGE_ISLAND ||
        m_Kind == KIND_LETTERS) {
        GetIconNode(m_SetupSlot)->SetSounds(true);
    } else {
        GetIconNode(m_SetupSlot)->SetSounds(false);
    }
    m_SetupSlot++;
    if (m_SetupSlot < SLOT_COUNT) {
        return false;
    }

    if (m_HasChara) {
        // the wallet
        ButtonActionNode::Info walletInfo = {0};
        walletInfo.index = WALLET_INDEX;
        walletInfo.pane = m_Layout.FindPane("B_itm_00_00");
        walletInfo.pos.x = 0.0f;
        walletInfo.pos.y = 0.0f;
        m_Parts[0].Initialize(walletInfo);
        m_BellGroup.AddNode(&m_Parts[0], NULL);
        SetPartSounds(&m_Parts[0], SE_SYS_ITEM_WALLET_ACTIVE, SE_SYS_ITEM_WALLET_SELECTED);

        // the figure, its button and the stage button
        ButtonActionNode::Info charaInfo = {0};
        charaInfo.index = CHARA_INDEX;
        charaInfo.pane = m_CharaLayout.FindPane("B_chara_00");
        charaInfo.group = m_CharaLayout.FindGroup("G_chara");
        charaInfo.pos.x = 0.0f;
        charaInfo.pos.y = 0.0f;
        m_Parts[1].Initialize(charaInfo);
        m_CharaGroup.AddNode(&m_Parts[1], NULL);
        SetPartSounds(&m_Parts[1], SE_SYS_ITEM_PLAYERVIEW_ACTIVE, SE_SYS_ITEM_PLAYERVIEW_SELECTED);
        m_Parts[1].m_IsActive = false;
        charaInfo.pane = m_CharaLayout.FindPane("B_btn_00");
        m_ButtonIcon.Initialize(charaInfo);
        m_CharaGroup.AddNode(&m_ButtonIcon, NULL);
        SetPartSounds(&m_ButtonIcon, SE_SYS_ITEM_PLAYERVIEW_ACTIVE, SE_SYS_ITEM_PLAYERVIEW_SELECTED);
        m_ButtonIcon.m_IsDropTarget = false;
        charaInfo.pane = m_CharaLayout.FindPane("B_stage_00");
        charaInfo.group = m_CharaLayout.FindGroup("G_stage");
        charaInfo.index = STAGE_INDEX;
        m_Parts[2].Initialize(charaInfo);
        m_Parts[2].m_IsActive = false;
        m_CharaGroup.AddNode(&m_Parts[2], NULL);
        const u16 disabled = BsMenuMgr::s_DisabledPocketSlots;
        if (m_Kind == KIND_CHANGE || m_Kind == KIND_CHANGE_ISLAND || disabled != 0) {
            m_BellGroup.m_IsEnabled = false;
            m_CharaGroup.m_IsEnabled = false;
        }
    }
    SetupTour();
    m_Control.InitializeDrag();
    m_Control.SetFlags(ButtonActionControl::ENABLE_BUTTON_SHORTCUT, true);
    if (m_IsDragEnabled) {
        if (m_IsMulti) {
            m_Control.AddGroup(&m_MultiIconGroup);
        } else {
            m_Control.AddGroup(&m_IconGroup);
        }
    }
    if (m_HasChara) {
        m_Control.AddGroup(&m_BellGroup);
        m_Control.AddGroup(&m_CharaGroup);
    }
    Start("ItemDragWindow", s_StateInfos, 8);
    m_IsSetUp = true;
    return true;
}

// 0x0026FC64 (name is ours)
void ItemDragWindow::RequestItemWinIn()
{
    if (IsState(&ItemDragWindow::State_Wait)) {
        Change(&ItemDragWindow::State_ItemWinIn);
    }
}

// 0x0026FCB8 (name is ours)
bool ItemDragWindow::Finalize()
{
    if (m_pCharaPane != NULL) {
        m_pCharaPane->RemoveChild(m_CharaLayout.GetRootPane());
    }
    m_Reader.Clear();
    m_IconReader.Clear();
    m_Layout.UnbindAllAnimation();
    m_CharaLayout.UnbindAllAnimation();
    m_Control.Finalize();
    return true;
}

// 0x0026FD10 (name is ours)
void ItemDragWindow::Update()
{
    m_Layout.m_IsAnimationChanged = false;
    m_CharaLayout.m_IsAnimationChanged = false;
    if (m_Kind == KIND_POCKETS || m_Kind == KIND_POCKETS_ISLAND || m_Kind == KIND_LETTERS) {
        UpdateBells();
    }
    Call();
}

// 0x0026FDC4 (name is ours)
bool ItemDragWindow::CanEquip(const SvFgName* item, OutfitAccessor* outfit)
{
    if (item->IsEmpty()) {
        return false;
    }
    const item::ClothesPart part = GetItemClothesPart(item);
    const item::Kind kind = item->GetKind();
    SvGetCurrentPlayer(); // (the result is not used)
    const item::Kind topsKind = outfit->GetTops()->GetKind();
    if (part == item::CLOTHES_PART_NONE) {
        return false;
    }
    if (part == item::CLOTHES_PART_TOOL) {
        if (!Func76BA8C(item)) {
            return false;
        }
        return true;
    }
    if (topsKind == item::KIND_TOPS_WET_SUIT) {
        if (kind == item::KIND_TOPS_WET_SUIT) {
            return true;
        }
        if (part == item::CLOTHES_PART_TOPS || part == item::CLOTHES_PART_BOTTOMS ||
            part == item::CLOTHES_PART_SOCKS) {
            return false;
        }
    }
    return true;
}

// 0x0026FE64 (name after the address)
bool ItemDragWindow::Func26FE64(const SvFgName* item)
{
    if (item->IsEmpty()) {
        return false;
    }
    if (!stage::IsOutdoorField()) {
        return false;
    }
    return Func76D5AC(item) != 0;
}

// 0x0026FEA0 (name after the address)
bool ItemDragWindow::Func26FEA0(const SvFgName* item, bool isLocked)
{
    if (item->IsEmpty()) {
        return false;
    }
    if (isLocked) {
        return false;
    }
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()) && !stage::IsInPrivateRoom()) {
        return false;
    }
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) && item->Func3132A8()) {
        return false;
    }
    return Func76B814(item);
}

// 0x0026FF2C (name is ours)
void ItemDragWindow::RequestItemWinOut()
{
    if (IsState(&ItemDragWindow::State_Wait)) {
        Change(&ItemDragWindow::State_ItemWinOut);
    }
}

// 0x0026FF80 (name is ours)
bool ItemDragWindow::ReadArchives(u8 kind)
{
    bool result;
    if (kind == KIND_POCKETS || kind == KIND_POCKETS_ISLAND || kind == KIND_CHANGE || kind == KIND_CHANGE_ISLAND ||
        kind == KIND_LETTERS) {
        result = m_Reader.ReadArc("Layout/ItemWin/item_scrn.arc");
    } else {
        result = m_Reader.ReadArc("Layout/ItemWin/item_scrn_sel.arc");
    }
    const bool iconResult = m_IconReader.ReadArc("Layout/ItemWin/item_icon.arc");
    return result & iconResult;
}

// 0x00270048 (name is ours)
bool ItemDragWindow::SetPocketItem(u32 slot, const SvFgName* item, u32 appearance)
{
    return Func2BFF98(&SvGetCurrentPlayer()->inventory, slot, item, appearance, 1);
}

// 0x002700B0 (name is ours)
void ItemDragWindow::SetupTour()
{
    f32 frame = 0.0f;
    if (stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent()) || stage::IsKind(stage::KIND_TOUR, stage::GetCurrent())) {
        frame = 1.0f;
    }
    ssys::ma::lyt::Animation anim;
    anim.Initialize("item_scrn_tour.bclan", &m_Reader);
    m_Layout.BindAnimation(&anim, m_Layout.FindGroup("G_tour"), false);
    anim.SetFrame(frame);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&anim, m_Layout.FindGroup("G_tour"), false);
    anim.Finalize();
    if (m_HasChara) {
        SetupChara();
    } else {
        m_pBellPane = m_Layout.FindPane("N_bell");
        SetFlagVisible(m_pBellPane, false);
    }
}

// 0x00270208 (name after the RTTI)
ItemDragWindow::ItemDragWindow()
    : m_pOutAnim(NULL), m_pCursorPane(NULL), m_pCharaPane(NULL), m_pBellPane(NULL), m_pBellText(NULL),
      m_Kind(KIND_NONE), m_IsSetUp(false), m_SetupSlot(0), m_Message(-1), m_ShownBells(0), m_Bells(0), m_BellStep(0),
      m_IsBellRolling(false), m_IsMulti(false), m_HasChara(false), m_IsDragEnabled(true), m_IsLetterShown(false),
      m_BellWord(m_BellBuffer, 19)
{
}

// 0x002703F8
// 0x002703E8 (deleting dtor)
ItemDragWindow::~ItemDragWindow()
{
    // (only the members are destroyed)
}

// 0x0029BCA8 待機 (armlink moved it in front of DragIconControl::Update, into which it falls)
void ItemDragWindow::State_Wait()
{
    m_Control.Update();
}

// 0x007250B8
const SvFgName* ItemDragWindow::GetItem(u32 slot)
{
    return SvGetCurrentPlayer()->inventory.GetItem(slot);
}

// 0x00725210
SvPlayerInventory::ItemAppearance ItemDragWindow::GetAppearance(u32 slot)
{
    return SvGetCurrentPlayer()->inventory.GetAppearance(slot);
}

// 0x00270080
// 0x00719858 (copy)
ItemDragIconNode* ItemDragWindow::GetIconNode(u32 slot)
{
    if (m_IsMulti) {
        return &m_MultiIcons[slot];
    }
    return &m_Icons[slot];
}

// 0x00724E50
s32 ItemDragWindow::FindEmptySlot()
{
    return SvGetCurrentPlayer()->inventory.FindEmptySlot();
}
