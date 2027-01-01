#include "Player/dPlayerApi.h"
#include "Player/dPlayerWork.h"
#include "ftr/dFtrApi.h"
#include "Ac/dAcPlayer.h"
#include "Ac/dAcPlayer_ActionPosition.h"
#include "Bs/dBsMenuItem.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Camera/camera_Api.h"

#include <new>

#include "Bs/dBsCharRoomViewMgr.h"
#include "Bs/dBsFtrMgr.h"
#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuBingoCard.h"
#include "Bs/dBsMenuBorrowThingList.h"
#include "Bs/dBsMenuItemExtern.h"
#include "Bs/dBsMenuLetterMgr.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuSantaBagView.h"
#include "Bs/dBsMenuSignList.h"
#include "Bs/dBsMenuTab.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsScene.h"
#include "Bs/dBsSvMgr.h"
#include "bg/bg_Extern.h"
#include "fgobj/dPlace.h"
#include "fgobj/fgobj_Extern.h"
#include "Item/dItemExtern.h"
#include "Item/dOutfitAccessor.h"
#include "Item/item_Api.h"
#include "Letter/dLetterDragItemWindow.h"
#include "netgame/dGameFunctions.h"
#include "netgame/netgame_Api.h"
#include "Other/dAddressSelectWindow.h"
#include "Other/dBlackToBtn.h"
#include "Player/player_Extern.h"
#include "script/dMgr.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DUiLabel.h"
#include "script/dSysErrorLabel.h"
#include "script/dTalkSystem.h"
#include "script/dWordFix.h"
#include "sead/seadHeap.h"
#include "sead/seadNew.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "Sound/sound_Extern.h"
#include "ssys/ma/dAllocator.h"
#include "ssys/ma/lyt/lyt_Api.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvShopZakkaExtern.h"

namespace {
// the actions of the timer (the data of its choices; index into s_TimerActions)
enum TimerAction
{
    TIMER_ACTION_3 = 0,
    TIMER_ACTION_5 = 1,
    TIMER_ACTION_10 = 2,
    TIMER_ACTION_15 = 3,
    TIMER_ACTION_CANCEL = 4,
};
// the kind of BsMenuMgr::OpenLetterMgr
const u8 LETTER_MGR_KIND = 69;
// the bags of bells: the id of n hundreds / thousands is base + n
const u16 HUNDREDS_BASE = SvFgName::NAME_100_BELLS - 1;
const u16 THOUSANDS_BASE = SvFgName::NAME_1_000_BELLS - 1;
// the stacks of turnips: the id of n tens is base + n
const u16 TURNIPS_BASE = SvFgName::NAME_10_TURNIPS - 1;
// the fruit in a basket / the papers in a stack
const u32 MT_FRUIT_MAX = 9;
const u32 PAPER_MAX = 4;
// the presents (NAME_PRESENT): the item groups and the parameters of the items
const s32 PRESENT_GROUP = 18;
const s32 OTHER_PRESENT_GROUP = 8;
const s32 RARE_PRESENT_GROUP = 180;
const u32 PARAM_ITEM_NUM = 0x172B;
// the item groups of the parameters
const u8 ITEM_GROUP_NUM = 185;

// (inline) fruit / fruit in a basket
inline bool IsFruit(const SvFgName& item)
{
    const item::Kind kind = item.GetKind();
    return kind == item::KIND_FRUIT || kind == item::KIND_GOOD_FRUIT;
}

inline bool IsMtFruit(const SvFgName& item)
{
    const item::Kind kind = item.GetKind();
    return kind == item::KIND_MT_FRUIT || kind == item::KIND_GOOD_MT_FRUIT;
}

// (inline) the number of fruits of the item
inline s32 GetFruitCount(const SvFgName& item)
{
    if (item.GetKind() == item::KIND_MT_FRUIT || item.GetKind() == item::KIND_GOOD_MT_FRUIT) {
        return item.Func76C9CC();
    }
    return 1;
}

// (inline) the id of the basket of the fruit / of one fruit of the basket
inline u16 GetBasketId(const SvFgName& item)
{
    const item::Kind kind = item.GetKind();
    if (kind == item::KIND_FRUIT || kind == item::KIND_GOOD_FRUIT) {
        const SvFgName copy(item);
        return Func76B5AC(copy);
    }
    if (kind == item::KIND_MT_FRUIT || kind == item::KIND_GOOD_MT_FRUIT) {
        return item.GetFgNameId();
    }
    return SvFgName::NAME_EMPTY;
}

inline u16 GetSingleFruitId(const SvFgName& item)
{
    const item::Kind kind = item.GetKind();
    if (kind == item::KIND_FRUIT || kind == item::KIND_GOOD_FRUIT) {
        return item.GetFgNameId();
    }
    if (kind == item::KIND_MT_FRUIT || kind == item::KIND_GOOD_MT_FRUIT) {
        return Func76A3EC(item.Copy());
    }
    return SvFgName::NAME_EMPTY;
}

// (inline) the item can be buried in a hole around the player (the unit of the hole into x and z)
inline bool CanBury(const SvFgName* item, s32* x, s32* z)
{
    return x != NULL && z != NULL && !item->IsEmpty() && stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) &&
           (Func76D49C(item) || item->Func769190()) && fgobj::FindHoleAroundPlayer(x, z);
}

// BsMenuTab::MENU_OUT as the number of its bit
const u32 MENU_OUT_BIT = 5;

// (inline) the flags the menus share (BsMenuTab::s_Flags)
inline void SetMenuFlags(u32 flags)
{
    BsMenuTab::s_Flags |= flags;
}

inline void ResetMenuFlags(u32 flags)
{
    BsMenuTab::s_Flags &= ~flags;
}

inline void ResetMenuFlagBit(u32 bit)
{
    BsMenuTab::s_Flags &= ~(1 << bit);
}

// (inline) the requests of the menus to write the letter again
inline void RequestRewrite(u8 tabRequest, u8 itemRequest)
{
    BsMenuMgr::s_Unknown950D24 = tabRequest;
    BsMenuMgr::s_Unknown950D27 = itemRequest;
    BsMenuMgr::s_Unknown950D28 = 6;
}
// (inline) the town is a Japanese one (the region code of the save data)
inline bool IsJapanRegion(const u8& region)
{
    return (region >> 4) == 0;
}
} // namespace

// 0x009509EC
BsMenuItem* BsMenuItem::s_pInstance = NULL;

// 0x009509FC
BsMenuItem::ActionFunc BsMenuItem::s_Actions[ACTION_NUM] = {
    &BsMenuItem::Action_PutDown,
    &BsMenuItem::Action_Plant,
    &BsMenuItem::Action_Bury,
    &BsMenuItem::Action_Wear,
    &BsMenuItem::Action_RemoveEquipment,
    &BsMenuItem::Action_RemoveWetSuit,
    &BsMenuItem::Action_RemoveHeadgear,
    &BsMenuItem::Action_RemoveAccessory,
    &BsMenuItem::Action_RemoveSocks,
    &BsMenuItem::Action_RemoveShoes,
    &BsMenuItem::Action_SpreadOnFloor,
    &BsMenuItem::Action_HangOnWall,
    &BsMenuItem::Action_PutAway,
    &BsMenuItem::Action_Grab,
    &BsMenuItem::Action_ShowOff,
    &BsMenuItem::Action_Release,
    &BsMenuItem::Action_Eat,
    &BsMenuItem::Action_Wrap,
    &BsMenuItem::Action_Open,
    &BsMenuItem::Action_OpenGift,
    &BsMenuItem::Action_OpenPresent,
    &BsMenuItem::Action_CheckSantaSack,
    &BsMenuItem::Action_Time,
    &BsMenuItem::Action_Stop,
    &BsMenuItem::Action_TakeMedicine,
    &BsMenuItem::Action_WearMannequin,
    &BsMenuItem::Action_CheckBingoCard,
    &BsMenuItem::Action_CheckRentalList,
    &BsMenuItem::Action_CheckSignatures,
    &BsMenuItem::Action_UseBingoCard,
    &BsMenuItem::Action_AllBells,
    &BsMenuItem::Action_100Bells,
    &BsMenuItem::Action_1000Bells,
    &BsMenuItem::Action_10000Bells,
    &BsMenuItem::Action_Read,
    &BsMenuItem::Action_TossLetter,
    &BsMenuItem::Action_TakePresent,
    &BsMenuItem::Action_WriteLetter,
    &BsMenuItem::Action_Rewrite,
    &BsMenuItem::Action_ChangeAddressee,
    &BsMenuItem::Action_BuryLetter,
    &BsMenuItem::Action_Quit,
    NULL,
};

// 0x00950B54
BsMenuItem::ActionFunc BsMenuItem::s_TimerActions[5] = {
    &BsMenuItem::Action_Timer3,  &BsMenuItem::Action_Timer5,      &BsMenuItem::Action_Timer10,
    &BsMenuItem::Action_Timer15, &BsMenuItem::Action_TimerCancel,
};

// 0x0084B628
const BsMenuItem::Info BsMenuItem::s_StateInfos[30] = {
    {"アイテムＩＮ", &BsMenuItem::Trans_ItemIn0, &BsMenuItem::State_ItemIn0},
    {"アイテムＩＮ", &BsMenuItem::Trans_ItemIn1, &BsMenuItem::State_ItemIn1},
    {"アイテムＩＮ", &BsMenuItem::Trans_ItemIn2, &BsMenuItem::State_ItemIn2},
    {"アイテムＯＵＴ", &BsMenuItem::Trans_ItemOut, &BsMenuItem::State_ItemOut},
    {"アイテム一時退避", &BsMenuItem::Trans_TempOut, &BsMenuItem::State_TempOut},
    {"処理待ち", &BsMenuItem::Trans_Main, &BsMenuItem::State_Main},
    {"アイテム選択処理待ち", &BsMenuItem::Trans_SelectWait, &BsMenuItem::State_SelectWait},
    {"待機", &BsMenuItem::Trans_Wait, &BsMenuItem::State_Wait},
    {"置く待ち", &BsMenuItem::Trans_PutWait, &BsMenuItem::State_PutWait},
    {"植える待ち", &BsMenuItem::Trans_PlantWait, &BsMenuItem::State_PlantWait},
    {"埋める待ち", &BsMenuItem::Trans_BuryWait, &BsMenuItem::State_BuryWait},
    {"埋める待ち(anm)", &BsMenuItem::Trans_BuryAnimWait, &BsMenuItem::State_BuryAnimWait},
    {"みせびらかすinit", &BsMenuItem::Trans_ShowOffInit, &BsMenuItem::State_ShowOffInit},
    {"みせびらかす", &BsMenuItem::Trans_ShowOff, &BsMenuItem::State_ShowOff},
    {"みせびらかすend", &BsMenuItem::Trans_ShowOffEnd, &BsMenuItem::State_ShowOffEnd},
    {"みるinit", &BsMenuItem::Trans_LookInit, &BsMenuItem::State_LookInit},
    {"みる", &BsMenuItem::Trans_Look, &BsMenuItem::State_Look},
    {"みるend", &BsMenuItem::Trans_LookEnd, &BsMenuItem::State_LookEnd},
    {"たべる待ち", &BsMenuItem::Trans_EatWait, &BsMenuItem::State_EatWait},
    {"アイテムアイコン", &BsMenuItem::Trans_ItemIcon, &BsMenuItem::State_ItemIcon},
    {"メニューウェイト", &BsMenuItem::Trans_MenuWait, &BsMenuItem::State_MenuWait},
    {"子メニュー終了", &BsMenuItem::Trans_ChildMenuEnd, &BsMenuItem::State_ChildMenuEnd},
    {"icon change wait", &BsMenuItem::Trans_IconChangeWait, &BsMenuItem::State_IconChangeWait},
    {"警告表示", &BsMenuItem::Trans_Warning, &BsMenuItem::State_Warning},
    {"open letter", &BsMenuItem::Trans_OpenLetter, &BsMenuItem::State_OpenLetter},
    {"close letter", &BsMenuItem::Trans_CloseLetter, &BsMenuItem::State_CloseLetter},
    {"letter 宛先 init", &BsMenuItem::Trans_AddresseeInit, &BsMenuItem::State_AddresseeInit},
    {"letter 宛先終了待ち", &BsMenuItem::Trans_AddresseeWait, &BsMenuItem::State_AddresseeWait},
    {"子メニュー表示待ち", &BsMenuItem::Trans_ChildMenuShowWait, &BsMenuItem::State_ChildMenuShowWait},
    {"タイマー時間選択待ち", &BsMenuItem::Trans_TimerSelectWait, &BsMenuItem::State_TimerSelectWait},
};

// 0x0018EF58 みせびらかす (armlink placed it in front of BlackToBtn::Open, into which it falls)
void BsMenuItem::Trans_ShowOff()
{
    m_pShowOff->Open();
}

// 0x0019A45C (name is ours)
SeID BsMenuItem::DropItem()
{
    SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
    if (m_pLetterWindow != NULL && m_pLetterWindow->IsLetterSlot(m_DropSlot)) {
        // the item is attached to the letter
        const SvFgName* item = m_ItemWindow.GetItem(m_Slot);
        if (!Func76A810(item)) {
            m_Message = SYS_ERROR_CANNOT_ATTACH;
            Change(&BsMenuItem::State_Warning);
            return static_cast<SeID>(0);
        }
        m_pLetterWindow->GetMail(m_DropSlot)->Func769154(*item, m_ItemWindow.GetAppearance(m_Slot));
        Func2BFF98(inventory, m_Slot, &SvFgName::s_Empty, 0, 1);
        m_pLetterWindow->UpdateLetterIcon(m_DropSlot);
        m_ItemWindow.UpdateIcon(m_Slot);
        return SE_SYS_ITEM_ATTACH_TO_LETTER;
    }
    const u32 slot = m_Slot;
    const u32 dropSlot = m_DropSlot;
    if (m_ItemWindow.IsPocketSlot(slot) && m_ItemWindow.IsPocketSlot(dropSlot)) {
        SvFgName a(*m_ItemWindow.GetItem(slot));
        SvFgName b(*m_ItemWindow.GetItem(dropSlot));
        if (a.GetKind() == item::KIND_MONEY && b.GetKind() == item::KIND_MONEY &&
            ((a.GetFgNameId() <= SvFgName::NAME_900_BELLS && b.GetFgNameId() <= SvFgName::NAME_900_BELLS) ||
             (a.GetFgNameId() >= SvFgName::NAME_1_000_BELLS && a.GetFgNameId() <= SvFgName::NAME_98_000_BELLS &&
              b.GetFgNameId() >= SvFgName::NAME_1_000_BELLS && b.GetFgNameId() <= SvFgName::NAME_98_000_BELLS))) {
            CombineMoney(m_Slot, m_DropSlot);
            return SE_SYS_ITEM_MONEY_BUNDLE;
        }
    }
    const SeID combineSound = SE_SYS_ITEM_BUNDLE;
    if (m_ItemWindow.IsPocketSlot(m_Slot) && m_ItemWindow.GetItem(m_Slot)->GetKind() == item::KIND_KABU &&
        m_ItemWindow.IsPocketSlot(m_DropSlot) && m_ItemWindow.GetItem(m_DropSlot)->GetKind() == item::KIND_KABU) {
        // turnips
        const u32 dst = m_DropSlot;
        const u32 src = m_Slot;
        SvPlayerInventory* pockets = &SvGetCurrentPlayer()->inventory;
        SvFgName a(*m_ItemWindow.GetItem(src));
        SvFgName b(*m_ItemWindow.GetItem(dst));
        const s32 sum = (a.GetFgNameId() - TURNIPS_BASE) + (b.GetFgNameId() - TURNIPS_BASE);
        if (sum > 10) {
            b.SetName(SvFgName::NAME_100_TURNIPS);
            a.SetName(static_cast<u16>(sum + TURNIPS_BASE - 10));
        } else {
            b.SetName(static_cast<u16>(sum + TURNIPS_BASE));
            a = SvFgName::s_Empty;
        }
        Func2BFF98(pockets, src, &a, 0, 1);
        Func2BFF98(pockets, dst, &b, 0, 1);
        m_ItemWindow.UpdateIcon(src);
        m_ItemWindow.UpdateIcon(dst);
        return combineSound;
    }
    if (CanCombineFruits(m_Slot, m_DropSlot)) {
        CombineFruits(m_Slot, m_DropSlot);
        return combineSound;
    }
    {
        SvFgName a(*m_ItemWindow.GetItem(m_Slot));
        SvFgName b(*m_ItemWindow.GetItem(m_DropSlot));
        // (the original tests the count of the first paper twice)
        if (a.GetKind() == item::KIND_PAPER && b.GetKind() == item::KIND_PAPER && item::GetIndex(a) == item::GetIndex(b) &&
            a.Func76C290() < PAPER_MAX && a.Func76C290() < PAPER_MAX) {
            const u32 dst = m_DropSlot;
            const u32 src = m_Slot;
            SvPlayerInventory* pockets = &SvGetCurrentPlayer()->inventory;
            SvFgName paperA(*m_ItemWindow.GetItem(src));
            SvFgName paperB(*m_ItemWindow.GetItem(dst));
            const u32 sum = paperA.Func76C290() + paperB.Func76C290();
            if (sum > PAPER_MAX) {
                paperB.SetPaperCount(PAPER_MAX);
                paperA.SetPaperCount(sum - PAPER_MAX);
            } else {
                paperB.SetPaperCount(sum);
                paperA = SvFgName::s_Empty;
            }
            Func2BFF98(pockets, src, &paperA, 0, 1);
            Func2BFF98(pockets, dst, &paperB, 0, 1);
            m_ItemWindow.UpdateIcon(src);
            m_ItemWindow.UpdateIcon(dst);
            return combineSound;
        }
    }
    if (m_ItemWindow.IsPocketSlot(m_DropSlot)) {
        inventory->Swap(m_Slot, m_DropSlot);
        m_ItemWindow.UpdateIcon(m_DropSlot);
        m_ItemWindow.UpdateIcon(m_Slot);
    } else if (m_DropSlot == ItemDragWindow::SLOT_WALLET) {
        PutBellsIntoWallet();
    }
    return SE_SYS_ITEM_ICON_SET;
}

// 0x0019968C slot 0x44 (the vtable of BsMenuItem; libgarden names it MenuBase::OnClose)
void BsMenuItem::OnClose()
{
    Change(&BsMenuItem::State_ItemOut);
}

// 0x001995E0 (name is ours)
void BsMenuItem::TakeBellsOut(u16 bagId)
{
    SvFgName bag(static_cast<SvFgName::ID>(bagId));
    SvPlayer* player = SvGetCurrentPlayer();
    const s32 slot = player->inventory.FindEmptySlot();
    if (slot >= 0) {
        Func2C02C8(&player->inventory, bag.GetItemPrice());
        Func2BFF98(&player->inventory, slot, &bag, 0, 1);
        m_ItemWindow.UpdateIcon(slot);
        Change(&BsMenuItem::State_Main);
    } else {
        m_Message = SYS_ERROR_POCKETS_FULL_BELLS;
        Change(&BsMenuItem::State_Warning);
    }
}

// 0x001996A8 (name is ours)
void BsMenuItem::CombineMoney(u32 src, u32 dst)
{
    SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
    SvFgName a(*m_ItemWindow.GetItem(src));
    SvFgName b(*m_ItemWindow.GetItem(dst));
    if (a.GetFgNameId() <= SvFgName::NAME_900_BELLS) {
        // bags of hundreds
        const s32 countA = a.GetFgNameId() - HUNDREDS_BASE;
        const s32 countB = b.GetFgNameId() - HUNDREDS_BASE;
        const s32 sum = countA + countB;
        if (sum > 10) {
            b.SetName(SvFgName::NAME_1_000_BELLS);
            a.SetName(static_cast<u16>(sum + HUNDREDS_BASE - 10));
        } else {
            b.SetName(static_cast<u16>(sum + HUNDREDS_BASE));
            a = SvFgName::s_Empty;
        }
    } else {
        // bags of thousands
        const s32 countA = a.GetFgNameId() - THOUSANDS_BASE;
        const s32 countB = b.GetFgNameId() - THOUSANDS_BASE;
        const s32 sum = countA + countB;
        if (sum > 99) {
            b.SetName(SvFgName::NAME_99_000_BELLS);
            a.SetName(static_cast<u16>(sum + THOUSANDS_BASE - 99));
        } else {
            b.SetName(static_cast<u16>(sum + THOUSANDS_BASE));
            a = SvFgName::s_Empty;
        }
    }
    Func2BFF98(inventory, src, &a, 0, 1);
    Func2BFF98(inventory, dst, &b, 0, 1);
    m_ItemWindow.UpdateIcon(src);
    m_ItemWindow.UpdateIcon(dst);
}

// 0x0019987C (name is ours)
void BsMenuItem::CombineFruits(u32 src, u32 dst)
{
    SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
    SvFgName a(*m_ItemWindow.GetItem(src));
    SvFgName b(*m_ItemWindow.GetItem(dst));
    const s32 countA = GetFruitCount(a);
    const s32 countB = GetFruitCount(b);
    b.SetName(GetBasketId(b));
    const s32 sum = countA + countB;
    if (sum > static_cast<s32>(MT_FRUIT_MAX)) {
        b.SetMtFruitCount(MT_FRUIT_MAX);
        if (sum == MT_FRUIT_MAX + 1) {
            a.SetName(GetSingleFruitId(a));
        } else {
            a.SetName(GetBasketId(b));
            a.SetMtFruitCount(sum - MT_FRUIT_MAX);
        }
    } else {
        b.SetMtFruitCount(sum);
        a = SvFgName::s_Empty;
    }
    Func2BFF98(inventory, src, &a, 0, 1);
    Func2BFF98(inventory, dst, &b, 0, 1);
    m_ItemWindow.UpdateIcon(src);
    m_ItemWindow.UpdateIcon(dst);
}

// 0x00199B84 待機
void BsMenuItem::State_Wait()
{
    // empty (in the original too)
}

// 0x00199B88 待機
void BsMenuItem::Trans_Wait()
{
    // empty (in the original too)
}

// 0x00199C20 (name is ours)
bool BsMenuItem::CanDrop(s32 src, s32 dst)
{
    BsMenuItem* instance = s_pInstance;
    if (instance == NULL) {
        return true;
    }
    if (src >= 16 || dst >= 16) {
        if (instance->m_pLetterWindow == NULL) {
            return true;
        }
        if (!instance->m_pLetterWindow->IsLetterSlot(src)) {
            return true;
        }
        if (s_pInstance->m_pLetterWindow->IsLetterSlot(dst)) {
            return false;
        }
        return true;
    }
    instance->m_ItemWindow.GetItem(src);
    s_pInstance->m_ItemWindow.GetItem(dst);
    return false;
}

// 0x00199CBC (name is ours)
bool BsMenuItem::CanCombineFruits(u32 a, u32 b)
{
    if (stage::GetCurrent() == stage::NAME_ISLAND_MAZE) {
        return false;
    }
    if (!m_ItemWindow.IsPocketSlot(a) || !m_ItemWindow.IsPocketSlot(b)) {
        return false;
    }
    SvFgName itemA(*m_ItemWindow.GetItem(a));
    SvFgName itemB(*m_ItemWindow.GetItem(b));
    if (IsMtFruit(itemA)) {
        if (itemA.Func76C9CC() >= MT_FRUIT_MAX) {
            return false;
        }
    } else if (!IsFruit(itemA)) {
        return false;
    }
    if (IsMtFruit(itemB)) {
        if (itemB.Func76C9CC() >= MT_FRUIT_MAX) {
            return false;
        }
    } else if (!IsFruit(itemB)) {
        return false;
    }
    if (GetSingleFruitId(itemA) != GetSingleFruitId(itemB)) {
        return false;
    }
    return true;
}

// 0x00199EE0 (name is ours)
void BsMenuItem::ShowChoices()
{
    m_Choice.GetWindow()->m_IsCursorRestored = true;
    DragIconControl* control = &m_ItemWindow.m_Control;
    m_Choice.SetAttachPane(control->GetCurrentParentPane());
    nn::math::VEC3 position;
    control->GetCurrentPosition(&position);
    m_Choice.GetWindow()->m_AttachPosition = position;
    if (m_ItemWindow.IsPocketSlot(m_Slot)) {
        BuildChoices(m_Slot);
    } else if (m_Slot == ItemDragWindow::SLOT_FIGURE) {
        BuildFigureChoices();
    } else if (m_Slot == ItemDragWindow::SLOT_WALLET) {
        BuildWalletChoices();
    } else if (m_pLetterWindow != NULL && m_pLetterWindow->IsLetterSlot(m_Slot)) {
        BuildLetterChoices(m_Slot);
    }
}

// 0x00199FD4 アイテムＩＮ
void BsMenuItem::State_ItemIn1()
{
    if (!m_ItemWindow.IsMoving()) {
        ResetMenuFlags(BsMenuTab::DO_NOT_UPDATE_BUTTONS);
        SetMenuFlags(BsMenuTab::MENU_IN_DONE);
        m_IsOut = false;
        Change(&BsMenuItem::State_Main);
    }
}

// 0x0019A02C アイテムＩＮ
void BsMenuItem::Trans_ItemIn1()
{
    BsMenuTab::s_Flags = (BsMenuTab::s_Flags & ~BsMenuTab::MENU_IN_DONE) | BsMenuTab::MENU_IN;
    m_ItemWindow.RequestItemWinIn();
}

// 0x0019AAD8 たべる待ち
void BsMenuItem::State_EatWait()
{
    if (PlayerIsThink(4)) {
        if (!m_UsedItem.IsEmpty()) {
            Func2BFF98(&SvGetCurrentPlayer()->inventory, m_Slot, &m_UsedItem, 0, 1);
            m_ItemWindow.UpdateIcon(m_Slot);
        }
        Change(&BsMenuItem::State_Main);
    }
}

// 0x0019AB9C みせびらかすend
void BsMenuItem::State_ShowOffEnd()
{
    if (m_pShowOff->m_IsShown != 1) {
        m_pShowOff->Finalize();
        delete m_pShowOff;
        m_pShowOff = NULL;
        m_IsShowOff = false;
        Change(&BsMenuItem::State_Main);
    }
}

// 0x0019AC00 たべる待ち
void BsMenuItem::Trans_EatWait()
{
    // empty (in the original too)
}

// 0x0019AC04 アイテムＯＵＴ
void BsMenuItem::Trans_ItemOut()
{
    camera::EndState();
    ResetMenuFlagBit(MENU_OUT_BIT);
    if (m_NameWindow.m_IsShown == 1) {
        m_NameWindow.Hide();
    }
    m_ItemWindow.RequestItemWinOut();
    m_IsOut = true;
}

// 0x0019AC5C みせびらかすend
void BsMenuItem::Trans_ShowOffEnd()
{
    // empty (in the original too)
}

// 0x0019AC60 (name is ours)
void BsMenuItem::Action_Timer3()
{
    BsTimeBelWindow::StartTimer(3);
    Change(&BsMenuItem::State_Main);
}

// 0x0019AC88 (name is ours)
void BsMenuItem::Action_Timer5()
{
    BsTimeBelWindow::StartTimer(5);
    Change(&BsMenuItem::State_Main);
}

// 0x0019AEEC (name is ours; a nop that falls into PutBellsIntoWallet)
void BsMenuItem::Action_PutAway()
{
    PutBellsIntoWallet();
}

// 0x0019AEF0 (name is ours)
bool BsMenuItem::PutBellsIntoWallet()
{
    const s32 value = m_ItemWindow.GetItem(m_Slot)->GetItemPrice();
    SvPlayer* player = SvGetCurrentPlayer();
    SvPlayerInventory* inventory = &player->inventory;
    const s32 rest = Func2C0284(inventory, player->pocketMoney.Get() + value);
    if (rest != 0) {
        u32 remainder;
        SvFgName bag = SvFgName::Func6BC580(rest, true, &remainder);
        if (rest + static_cast<s32>(remainder) == value) {
            // nothing fits into the wallet
            Func2C02C8(inventory, rest);
            m_Message = SYS_ERROR_WALLET_FULL;
            Change(&BsMenuItem::State_Warning);
            return false;
        }
        Func2C02C8(inventory, rest);
        Func2BFF98(inventory, m_Slot, &bag, 0, 1);
    } else {
        Func2BFF98(inventory, m_Slot, &SvFgName::s_Empty, 0, 1);
    }
    m_ItemWindow.UpdateIcon(m_Slot);
    Change(&BsMenuItem::State_Main);
    return true;
}

// 0x0019B330 (name is ours)
void BsMenuItem::Action_Timer10()
{
    BsTimeBelWindow::StartTimer(10);
    Change(&BsMenuItem::State_Main);
}

// 0x0019B358 (name is ours)
void BsMenuItem::Action_Timer15()
{
    BsTimeBelWindow::StartTimer(15);
    Change(&BsMenuItem::State_Main);
}

// 0x0019B380 (name is ours)
void BsMenuItem::Action_Quit()
{
    Change(&BsMenuItem::State_Main);
}

// 0x0019C4C4 植える待ち
void BsMenuItem::State_PlantWait()
{
    SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
    const fgobj::PlaceRequest::State state = fgobj::GetPlaceRequestState(m_PlaceHandle);
    if (state == fgobj::PlaceRequest::STATE_SUCCESS) {
        BsMenuMgr::CountPlanted(m_ItemWindow.GetItem(m_Slot));
        Func2BFF98(inventory, m_Slot, &SvFgName::s_Empty, 0, 1);
        m_ItemWindow.UpdateIcon(m_Slot);
        Change(&BsMenuItem::State_Main);
    } else if (state == fgobj::PlaceRequest::STATE_FAIL) {
        m_Message = SYS_ERROR_CANNOT_PLANT;
        Change(&BsMenuItem::State_Warning);
    }
}

// 0x0019C568 置く待ち
void BsMenuItem::State_PutWait()
{
    SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
    const fgobj::PlaceRequest::State state = fgobj::GetPlaceRequestState(m_PlaceHandle);
    if (state == fgobj::PlaceRequest::STATE_SUCCESS) {
        Func2BFF98(inventory, m_Slot, &SvFgName::s_Empty, 0, 1);
        m_ItemWindow.UpdateIcon(m_Slot);
        m_ItemWindow.m_Control.EndDrag(true, SE_SYS_ITEM_ICON_SET);
        Change(&BsMenuItem::State_Main);
        BsNpcMgr::Func117AD8();
    } else if (state == fgobj::PlaceRequest::STATE_FAIL) {
        m_Message = SYS_ERROR_NO_SPACE;
        Change(&BsMenuItem::State_Warning);
    }
}

// 0x0019C61C (name is ours)
void BsMenuItem::Action_HangOnWall()
{
    bool hasCompany = false;
    const bool isAlone = IsAloneInRoom();
    if (netgame::IsMultiPlayer() && stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()) && !isAlone) {
        hasCompany = true;
    }
    if (!isAlone || hasCompany) {
        m_Message = SYS_ERROR_WALLPAPER_COMPANY;
        Change(&BsMenuItem::State_Warning);
        return;
    }
    if (!stage::IsInOwnHouse()) {
        m_Message = SYS_ERROR_WALLPAPER_TENT;
        Change(&BsMenuItem::State_Warning);
        return;
    }
    const SvFgName* item = m_ItemWindow.GetItem(m_Slot);
    SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
    SvFgName old(*Func6FA758(stage::GetCurrent())->GetWallpaper());
    if (!BsCharRoomViewMgr::SetWallpaper(item, true)) {
        m_Message = SYS_ERROR_WALLPAPER_COMPANY;
        Change(&BsMenuItem::State_Warning);
        return;
    }
    if (!Func76BBF0(&old)) {
        Func2BFF98(inventory, m_Slot, &old, 0, 1);
    } else {
        Func2BFF98(inventory, m_Slot, &SvFgName::s_Empty, 0, 1);
    }
    m_ItemWindow.UpdateIcon(m_Slot);
    Change(&BsMenuItem::State_Main);
}

// 0x0019CBCC open letter
void BsMenuItem::State_OpenLetter()
{
    if (!m_ItemWindow.IsMoving() && !m_pLetterWindow->IsBusy()) {
        Change(&BsMenuItem::State_Main);
    }
}

// 0x0019CC14 処理待ち
void BsMenuItem::State_Main()
{
    DragIconControl* control = &m_ItemWindow.m_Control;
    const bool isNormal = control->m_pFunc == &ButtonActionControl::State_Normal;
    const u32 flags = BsMenuTab::s_Flags;
    if (flags & BsMenuTab::DO_NOT_UPDATE_BUTTONS) {
        if (!control->m_IsDragging && isNormal) {
            BsMenuTab::s_Flags = flags & ~BsMenuTab::DO_NOT_UPDATE_BUTTONS;
        }
    } else if (control->m_IsDragging || !isNormal) {
        BsMenuTab::s_Flags = flags | BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    }
    if (control->m_pFunc == &ButtonActionControl::State_Normal) {
        control->m_Flags &= ~ButtonActionControl::DISABLED;
    } else {
        control->m_Flags |= ButtonActionControl::DISABLED;
    }
    // the name of the item under the cursor
    if (control->CanShowName() &&
        (static_cast<u32>(control->GetSelectedIndex()) < 16 ||
         (m_pLetterWindow != NULL && m_pLetterWindow->IsLetterSlot(control->GetSelectedIndex())))) {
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
                    // 0x0098D328 (guard 0x009509F0)
                    static nn::math::VEC3 s_NameOffset(0.0f, 0.0f, 0.0f);
                    script::WordFix<40> name;
                    if (m_pLetterWindow != NULL && m_pLetterWindow->IsLetterSlot(m_HoverSlot)) {
                        m_pLetterWindow->GetNodeMail(m_HoverSlot)->GetSenderName(&name);
                    } else {
                        m_ItemWindow.GetItemName(&name, m_HoverSlot);
                    }
                    m_NameWindow.Open(&name, control->GetCurrentParentPane(), &s_NameOffset);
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
        m_Choice.GetWindow()->SetNameVisible(BsMenuMgr::Get()->m_HandMode == 0);
        if (control->IsSelectOkDone() && control->m_pDropTarget != NULL) {
            // an icon was dropped on another one
            SeID sound = SE_SYS_ITEM_ICON_SET;
            m_Slot = control->GetCurrentIndex();
            m_DropSlot = control->GetDropTargetIndex();
            switch (m_DropSlot) {
            case ItemDragWindow::SLOT_WALLET:
                if (!PutBellsIntoWallet()) {
                    return;
                }
                break;
            case ItemDragWindow::SLOT_FIGURE:
                DropOnFigure();
                return;
            case ItemDragWindow::SLOT_STAGE: {
                m_ItemWindow.GetItem(m_Slot);
                const SvFgName* item = m_ItemWindow.GetItem(m_Slot);
                const SvPlayerInventory::ItemAppearance appearance = m_ItemWindow.GetAppearance(m_Slot);
                if (stage::GetCurrent() != stage::NAME_ISLAND_TREASURE_HUNT &&
                    m_ItemWindow.Func26FEA0(item, appearance)) {
                    Action_PutDown();
                    return;
                }
                Action_Plant();
                return;
            }
            default:
                if (m_pLetterWindow != NULL && m_pLetterWindow->IsLetterSlot(m_Slot) &&
                    m_pLetterWindow->IsLetterSlot(m_DropSlot)) {
                    SwapLetters();
                } else {
                    sound = DropItem();
                    if (sound == 0) {
                        return;
                    }
                }
                break;
            }
            control->EndDrag(m_DropSlot != ItemDragWindow::SLOT_WALLET, sound);
            return;
        }
        m_Slot = control->GetPressedIndex();
        if (m_Slot == LetterDragItemWindow::BUTTON_SLOT) {
            if (m_pLetterWindow->m_IsOpen) {
                Change(&BsMenuItem::State_CloseLetter);
            } else {
                Change(&BsMenuItem::State_OpenLetter);
            }
            return;
        }
    } else {
        if (!control->IsSelectOkDone() && !control->IsSelectOkOngoing()) {
            return;
        }
        if (m_NameWindow.m_IsShown) {
            return;
        }
        m_Choice.GetWindow()->SetNameVisible(BsMenuMgr::Get()->m_HandMode == 0);
        BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
        if ((control->IsSelectOkDone() || control->IsSelectOkOngoing()) && control->m_pDropTarget != NULL) {
            return;
        }
        m_Slot = control->GetSelectedIndex();
        if (!(m_pLetterWindow != NULL && m_pLetterWindow->IsLetterSlot(m_Slot)) && !m_ItemWindow.IsPocketSlot(m_Slot)) {
            return;
        }
    }
    ShowChoices();
    Change(&BsMenuItem::State_SelectWait);
}

// 0x0019B01C 埋める待ち
void BsMenuItem::State_BuryWait()
{
    SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
    const fgobj::PlaceRequest::State state = fgobj::GetPlaceRequestState(m_PlaceHandle);
    if (state == fgobj::PlaceRequest::STATE_SUCCESS) {
        if (m_IsFromLetter == 1) {
            BuryTimeCapsule(m_pLetterWindow->GetLetterIndex(m_Slot), m_BuryX, m_BuryZ);
            m_pLetterWindow->UpdateLetterIcon(m_Slot);
            m_IsFromLetter = false;
        } else {
            const SvFgName* item = m_ItemWindow.GetItem(m_Slot);
            if (IsMtFruit(*item)) {
                SvFgName* basket = const_cast<SvFgName*>(m_ItemWindow.GetItem(m_Slot));
                // (a u32: the original compares the result with 1)
                const u32 isEmptied = basket->DecreaseMtFruitCount();
                if (isEmptied == 1) {
                    SvFgName fruit(static_cast<SvFgName::ID>(GetSingleFruitId(*basket)));
                    Func2BFF98(inventory, m_Slot, &fruit, 0, 1);
                }
            } else {
                BsMenuMgr::CountPlanted(item);
                Func2BFF98(inventory, m_Slot, &SvFgName::s_Empty, 0, 1);
            }
            m_ItemWindow.UpdateIcon(m_Slot);
        }
        Change(&BsMenuItem::State_BuryAnimWait);
    } else if (state == fgobj::PlaceRequest::STATE_FAIL) {
        m_Message = SYS_ERROR_CANNOT_BURY;
        Change(&BsMenuItem::State_Warning);
    }
}

// 0x0019B204 みせびらかすinit
void BsMenuItem::State_ShowOffInit()
{
    if (m_pShowOff->Setup(SYS_2D_UI_BUTTON_PUT_AWAY)) {
        m_IsShowOff = true;
        Change(&BsMenuItem::State_ShowOff);
    }
}

// 0x0019B250 みせびらかす
void BsMenuItem::State_ShowOff()
{
    if (PlayerIsMenuShowFinished()) {
        m_pShowOff->EnableButton();
        if (m_pShowOff->m_IsDecided == 1 && PlayerStartMenuShowOffPutAway(AcPlayer::ActionPutAway::NEXT_THINK)) {
            m_pShowOff->Close();
            Change(&BsMenuItem::State_ShowOffEnd);
        }
    }
}

// 0x0019B2F8 埋める待ち
void BsMenuItem::Trans_BuryWait()
{
    // empty (in the original too)
}

// 0x0019B2FC みせびらかすinit
void BsMenuItem::Trans_ShowOffInit()
{
    m_pShowOff = new (ssys::ma::lyt::GetAllocator()->m_pHeap, 4) BlackToBtn();
}

// 0x0019B32C アイテムＩＮ
void BsMenuItem::Trans_ItemIn0()
{
    // empty (in the original too)
}

// 0x0019B474 (name is ours)
void BsMenuItem::OnDragStart(s32 index)
{
    LetterDragItemWindow* letterWindow = s_pInstance->m_pLetterWindow;
    if (letterWindow != NULL && letterWindow->m_IsOpen) {
        // the letters are shown: an item can only be attached to a letter
        const bool isItem = !letterWindow->IsLetterSlot(index);
        if (isItem) {
            const SvFgName* item = s_pInstance->m_ItemWindow.GetItem(index);
            if (s_pInstance->m_ItemWindow.GetAppearance(index) != SvPlayerInventory::ITEM_APPEARANCE_DEFAULT ||
                item->Func3132A8()) {
                s_pInstance->m_pLetterWindow->SetDropEnabled(false);
            } else {
                s_pInstance->m_pLetterWindow->SetDropTargets(true);
            }
        } else {
            s_pInstance->m_pLetterWindow->SetDropTargets(false);
        }
        s_pInstance->m_ItemWindow.m_IconGroup.m_IsDropEnabled = isItem;
        s_pInstance->m_ItemWindow.m_Parts[0].m_IsDropTarget = false;
        s_pInstance->m_ItemWindow.m_Parts[1].m_IsDropTarget = false;
        s_pInstance->m_ItemWindow.m_Parts[2].m_IsDropTarget = false;
        return;
    }
    const SvFgName* item = s_pInstance->m_ItemWindow.GetItem(index);
    const bool isDefault = s_pInstance->m_ItemWindow.GetAppearance(index) == SvPlayerInventory::ITEM_APPEARANCE_DEFAULT;
    bool toWallet = false;
    bool toFigure = false;
    bool toStage = false;
    if (isDefault) {
        toWallet = item->GetKind() == item::KIND_MONEY;
        BsMenuItem* instance = s_pInstance;
        if (instance != NULL) {
            OutfitAccessor outfit(&SvGetCurrentPlayer()->playerAppearance.playerOutfit);
            if (instance->m_ItemWindow.CanEquip(item, &outfit) ||
                (stage::GetCurrent() != stage::NAME_ISLAND_MAZE && item->GetItemEatKind()) ||
                item->GetKind() == item::KIND_MEDICINE) {
                toFigure = true;
            }
        }
        BsMenuItem* instance2 = s_pInstance;
        const SvPlayerInventory::ItemAppearance appearance = instance2->m_ItemWindow.GetAppearance(index);
        if ((stage::GetCurrent() != stage::NAME_ISLAND_TREASURE_HUNT &&
             instance2->m_ItemWindow.Func26FEA0(item, appearance)) ||
            s_pInstance->m_ItemWindow.Func26FE64(item)) {
            toStage = true;
        }
    } else if (item->GetKind() == item::KIND_SANTA_SACK &&
               stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        toFigure = true;
    }
    s_pInstance->m_ItemWindow.m_IconGroup.m_IsDropEnabled = true;
    s_pInstance->m_ItemWindow.m_Parts[0].m_IsDropTarget = toWallet;
    s_pInstance->m_ItemWindow.m_Parts[1].m_IsDropTarget = toFigure;
    s_pInstance->m_ItemWindow.m_Parts[2].m_IsDropTarget = toStage;
}

// 0x0019B704 (name is ours)
void BsMenuItem::SwapLetters()
{
    SvMail* letters = SvGetCurrentPlayer()->letters;
    SvMail* dropMail = m_pLetterWindow->GetNodeMail(m_DropSlot);
    SvMail* mail = m_pLetterWindow->GetNodeMail(m_Slot);
    SvMail copy;
    copy = *dropMail;
    SetMailboxLetter(letters, m_pLetterWindow->GetLetterIndex(m_DropSlot), mail);
    SetMailboxLetter(letters, m_pLetterWindow->GetLetterIndex(m_Slot), &copy);
    m_pLetterWindow->UpdateLetterIcon(m_DropSlot);
    m_pLetterWindow->UpdateLetterIcon(m_Slot);
}

// 0x0019B840 (name is ours)
bool BsMenuItem::BuildChoices(u32 slot)
{
    const SvFgName* item = m_ItemWindow.GetItem(slot);
    const SvPlayerInventory::ItemAppearance appearance = m_ItemWindow.GetAppearance(slot);
    m_Choice.GetWindow()->m_CanFlip = true;
    {
        script::WordFix<40> title;
        m_ItemWindow.GetItemName(&title, slot);
        m_Choice.SetTitle(title);
    }
    const char file[12] = "SYS_2D_UI";
    s32 num = 0;
    script::ChoiceItemData choices[script::ChoiceStandardItem::ITEM_NUM];
    const u16 id = item->GetFgNameId();
    switch (appearance) {
    case SvPlayerInventory::ITEM_APPEARANCE_DEFAULT:
        if (m_ItemWindow.Func26FE64(item)) {
            choices[0].SetLabel(file, SYS_2D_UI_PLANT, 0, 0, ACTION_PLANT, script::ChoiceItem::KIND_SELECT_ITEM);
            num = 1;
        }
        {
            OutfitAccessor outfit(&SvGetCurrentPlayer()->playerAppearance.playerOutfit);
            if (m_ItemWindow.CanEquip(item, &outfit)) {
                choices[num].SetLabel(file, item->Func30BB68() ? SYS_2D_UI_HOLD : SYS_2D_UI_WEAR, 0, 0, ACTION_WEAR,
                                      script::ChoiceItem::KIND_SELECT_ITEM);
                num++;
            }
        }
        if (!item->IsEmpty()) {
            const item::Kind kind = item->GetKind();
            if ((stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) &&
                 (kind == item::KIND_INSECT || kind == item::KIND_FISH || kind == item::KIND_DIVE_FISH ||
                  kind == item::KIND_SNOW_CRYSTAL)) ||
                kind == item::KIND_AMULET || kind == item::KIND_SMP) {
                choices[num].SetLabel(file, SYS_2D_UI_SHOW_OFF, 0, 0, ACTION_SHOW_OFF,
                                      script::ChoiceItem::KIND_SELECT_ITEM);
                m_Choice.GetWindow()->m_KeepCursorMask |= 1 << num;
                num++;
            }
        }
        if (item->GetKind() == item::KIND_PAPER || item->GetKind() == item::KIND_MELODY_PAPER) {
            choices[num].SetLabel(file, SYS_2D_UI_WRITE_LETTER, 0, 0, ACTION_WRITE_LETTER,
                                  script::ChoiceItem::KIND_SELECT_ITEM);
            m_Choice.GetWindow()->m_KeepCursorMask |= 1 << num;
            num++;
            if (Func71E954(SvGetCurrentPlayer()->letters) < 0) {
                m_IsLetterFull = true;
                m_HandMode = BsMenuMgr::Get()->m_HandMode;
            }
        }
        if (item->GetKind() == item::KIND_MONEY) {
            choices[num].SetLabel(file, SYS_2D_UI_PUT_AWAY, 0, 0, ACTION_PUT_AWAY,
                                  script::ChoiceItem::KIND_SELECT_ITEM);
            num++;
        }
        if (item->GetKind() == item::KIND_TIMER) {
            if (BsTimeBelWindow::s_State.mode == 2 && BsTimeBelWindow::s_State.isEnded == 0) {
                choices[num].SetLabel(file, SYS_2D_UI_STOP, 0, 0, ACTION_STOP, script::ChoiceItem::KIND_SELECT_ITEM);
            } else {
                choices[num].SetLabel(file, SYS_2D_UI_TIME, 0, 0, ACTION_TIME, script::ChoiceItem::KIND_SELECT_ITEM);
            }
            num++;
        }
        if (item->GetKind() == item::KIND_MEDICINE) {
            choices[num].SetLabel(file, SYS_2D_UI_TAKE_MEDICINE, 0, 0, ACTION_TAKE_MEDICINE,
                                  script::ChoiceItem::KIND_SELECT_ITEM);
            num++;
        }
        if (!item->IsEmpty() && item->Func769190()) {
            choices[num].SetLabel(file, SYS_2D_UI_OPEN, 0, 0, ACTION_OPEN, script::ChoiceItem::KIND_SELECT_ITEM);
            num++;
        }
        if (id == SvFgName::NAME_PRESENT) {
            choices[num].SetLabel(file, SYS_2D_UI_OPEN, 0, 0, ACTION_OPEN_PRESENT,
                                  script::ChoiceItem::KIND_SELECT_ITEM);
            num++;
        }
        if (item->GetKind() == item::KIND_RENTAL_LIST) {
            choices[num].SetLabel(file, SYS_2D_UI_CHECK, 0, 0, ACTION_CHECK_RENTAL_LIST,
                                  script::ChoiceItem::KIND_SELECT_ITEM);
            num++;
        }
        if (m_ItemWindow.IsInsectOutdoors(item)) {
            choices[num].SetLabel(file, id == SvFgName::NAME_CICADA_SHELL ? SYS_2D_UI_TOSS : SYS_2D_UI_RELEASE, 0, 0,
                                  ACTION_RELEASE, script::ChoiceItem::KIND_SELECT_ITEM);
            num++;
        }
        if (m_ItemWindow.IsFishOutdoors(item) && PlayerFindReleaseWater(&m_ReleasePosition)) {
            choices[num].SetLabel(file,
                                  (id == SvFgName::NAME_SEAWEED || id == SvFgName::NAME_SEA_GRAPES) ? SYS_2D_UI_TOSS
                                                                                                     : SYS_2D_UI_RELEASE,
                                  0, 0, ACTION_RELEASE, script::ChoiceItem::KIND_SELECT_ITEM);
            num++;
        }
        if (!item->IsEmpty() && stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) &&
            item->GetKind() == item::KIND_SNOW_CRYSTAL) {
            choices[num].SetLabel(file, SYS_2D_UI_TOSS, 0, 0, ACTION_RELEASE, script::ChoiceItem::KIND_SELECT_ITEM);
            num++;
        }
        {
            const bool isMtFruit = IsMtFruit(*item);
            if (CanBury(item, &m_BuryX, &m_BuryZ)) {
                choices[num].SetLabel(file, isMtFruit ? SYS_2D_UI_BURY_ONE : SYS_2D_UI_BURY, 0, 0, ACTION_BURY,
                                      script::ChoiceItem::KIND_SELECT_ITEM);
                num++;
            }
            const stage::Name stageName = stage::GetCurrent();
            if (stage::IsOwnHouseRoom(stageName) || stage::IsOwnShowroom(stageName)) {
                switch (item->GetKind()) {
                case item::KIND_CARPET:
                    choices[num].SetLabel(file, SYS_2D_UI_SPREAD_ON_FLOOR, 0, 0, ACTION_SPREAD_ON_FLOOR,
                                          script::ChoiceItem::KIND_SELECT_ITEM);
                    num++;
                    break;
                case item::KIND_DUMMY_WALL:
                    choices[num].SetLabel(file, SYS_2D_UI_HANG_ON_WALL, 0, 0, ACTION_HANG_ON_WALL,
                                          script::ChoiceItem::KIND_SELECT_ITEM);
                    num++;
                    break;
                default:
                    break;
                }
            }
            if (stage::GetCurrent() != stage::NAME_ISLAND_TREASURE_HUNT && m_ItemWindow.Func26FEA0(item, appearance)) {
                if (m_ItemWindow.Func26E894(item)) {
                    choices[num].SetLabel(file, SYS_2D_UI_DISPLAY, 0, 0, ACTION_PUT_DOWN,
                                          script::ChoiceItem::KIND_SELECT_ITEM);
                    num++;
                    choices[num].SetLabel(file, SYS_2D_UI_PLACE_ON_WALL, 0, 0, ACTION_PLACE_ON_WALL,
                                          script::ChoiceItem::KIND_SELECT_ITEM);
                    num++;
                } else {
                    s32 label = SYS_2D_UI_PUT_ON_GROUND;
                    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
                        if (!item->Func30B658()) {
                            label = SYS_2D_UI_PLACE_IN_ROOM;
                        } else if (!item->Func303BD4()) {
                            label = SYS_2D_UI_DISPLAY;
                        } else {
                            label = SYS_2D_UI_PLACE_ON_WALL;
                        }
                    }
                    choices[num].SetLabel(file, label, 0, 0, ACTION_PUT_DOWN, script::ChoiceItem::KIND_SELECT_ITEM);
                    num++;
                }
            }
            if ((item->GetKind() == item::KIND_KABU && item->GetFgNameId() != SvFgName::NAME_10_TURNIPS) ||
                IsMtFruit(*item)) {
                if (SvGetCurrentPlayer()->inventory.FindEmptySlot() >= 0) {
                    choices[num].SetLabel(file, isMtFruit ? SYS_2D_UI_GRAB_ONE : SYS_2D_UI_GRAB_TEN, 0, 0, ACTION_GRAB,
                                          script::ChoiceItem::KIND_SELECT_ITEM);
                    num++;
                }
            }
        }
        if (stage::GetCurrent() != stage::NAME_ISLAND_MAZE && item->GetItemEatKind()) {
            choices[num].SetLabel(file, SYS_2D_UI_EAT, 0, 0, ACTION_EAT, script::ChoiceItem::KIND_SELECT_ITEM);
            num++;
        }
        if (!item->IsEmpty() && item->GetKind() == item::KIND_WRAPPING_PAPER) {
            choices[num].SetLabel(file, SYS_2D_UI_WRAP, 0, 0, ACTION_WRAP, script::ChoiceItem::KIND_SELECT_ITEM);
            num++;
        }
        break;
    case SvPlayerInventory::ITEM_APPEARANCE_PRESENT:
    case SvPlayerInventory::ITEM_APPEARANCE_WRAP_PRESENT:
        choices[0].SetLabel(file, SYS_2D_UI_OPEN, 0, 0, ACTION_OPEN_GIFT, script::ChoiceItem::KIND_SELECT_ITEM);
        num = 1;
        break;
    case SvPlayerInventory::ITEM_APPEARANCE_MAIL:
        if (item->GetKind() == item::KIND_SANTA_SACK) {
            if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
                choices[0].SetLabel(file, SYS_2D_UI_HOLD, 0, 0, ACTION_WEAR, script::ChoiceItem::KIND_SELECT_ITEM);
                num = 1;
            }
            choices[num].SetLabel(file, SYS_2D_UI_CHECK, 0, 0, ACTION_CHECK_SANTA_SACK,
                                  script::ChoiceItem::KIND_SELECT_ITEM);
            num++;
        } else if (item->GetKind() == item::KIND_BINGO_CARD) {
            choices[0].SetLabel(file, SYS_2D_UI_CHECK, 0, 0, ACTION_CHECK_BINGO_CARD,
                                script::ChoiceItem::KIND_SELECT_ITEM);
            num = 1;
        } else if (item->GetKind() == item::KIND_SIGNATURE_QUEST || item->GetKind() == item::KIND_SIGNATURE_SISYO) {
            choices[0].SetLabel(file, SYS_2D_UI_CHECK, 0, 0, ACTION_CHECK_SIGNATURES,
                                script::ChoiceItem::KIND_SELECT_ITEM);
            num = 1;
        } else {
            SvPlayer* player = PlayerGetOwnSvPlayer();
            if (player != NULL && !player->unk_0x8D84.unk_0x6C.IsEmpty() &&
                Func2FE704(item, &player->unk_0x8D84.unk_0x6C)) {
                choices[0].SetLabel(file, SYS_2D_UI_OPEN, 0, 0, ACTION_OPEN_GIFT, script::ChoiceItem::KIND_SELECT_ITEM);
                num = 1;
            }
        }
        break;
    default:
        break;
    }
    choices[num].SetLabel(file, SYS_2D_UI_QUIT, 0, 0, ACTION_QUIT, script::ChoiceItem::KIND_CANCEL);
    const s32 count = num + 1;
    m_Choice.Start(count, num);
    for (s32 i = 0; i < count; i++) {
        m_Choice.SetItem(i, &choices[i]);
    }
    m_Choice.Stop();
    m_Choice.CallBegin(NULL, NULL, NULL);
    return true;
}

// 0x0019C614 植える待ち
void BsMenuItem::Trans_PlantWait()
{
    // empty (in the original too)
}

// 0x0019C618 置く待ち
void BsMenuItem::Trans_PutWait()
{
    // empty (in the original too)
}

// 0x0019C9F8 (name is ours)
bool BsMenuItem::BuildWalletChoices()
{
    camera::EndState();
    m_Choice.GetWindow()->SetNameVisible(false);
    m_Choice.GetWindow()->m_CanFlip = false;
    const char file[12] = "SYS_2D_UI";
    s32 num = 0;
    script::ChoiceItemData choices[script::ChoiceStandardItem::ITEM_NUM];
    const s32 bells = SvGetCurrentPlayer()->pocketMoney.Get();
    if (bells >= 100) {
        choices[0].SetLabel(file, SYS_2D_UI_ALL_BELLS, 0, 0, ACTION_ALL_BELLS, script::ChoiceItem::KIND_SELECT_ITEM);
        choices[1].SetLabel(file, SYS_2D_UI_100_BELLS, 0, 0, ACTION_100_BELLS, script::ChoiceItem::KIND_SELECT_ITEM);
        num = 2;
    }
    if (bells >= 1000) {
        choices[num].SetLabel(file, SYS_2D_UI_1000_BELLS, 0, 0, ACTION_1000_BELLS,
                              script::ChoiceItem::KIND_SELECT_ITEM);
        num++;
    }
    if (bells >= 10000) {
        choices[num].SetLabel(file, SYS_2D_UI_10000_BELLS, 0, 0, ACTION_10000_BELLS,
                              script::ChoiceItem::KIND_SELECT_ITEM);
        num++;
    }
    choices[num].SetLabel(file, SYS_2D_UI_QUIT, 0, 0, ACTION_QUIT, script::ChoiceItem::KIND_CANCEL);
    const s32 count = num + 1;
    m_Choice.Start(count, num);
    for (s32 i = 0; i < count; i++) {
        m_Choice.SetItem(i, &choices[i]);
    }
    m_Choice.Stop();
    m_Choice.CallBegin(NULL, NULL, NULL);
    return true;
}

// 0x0019D268 open letter
void BsMenuItem::Trans_OpenLetter()
{
    camera::EndState();
    m_ItemWindow.RequestLetterIn();
    m_pLetterWindow->RequestOpen();
    BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_ALL_TOP_TABS_OUT;
}

// 0x0019D2A0 処理待ち
void BsMenuItem::Trans_Main()
{
    m_ItemWindow.EndDrag();
    m_Slot = -1;
    m_HoverSlot = -1;
}

// 0x0019D49C (name is ours)
void BsMenuItem::Action_Wrap()
{
    SvGetCurrentPlayer();
    m_DisabledSlots = 0;
    for (u32 i = 0; i < SvPlayerInventory::SIZE; i++) {
        // the item itself, items that cannot be wrapped and presents
        if (i == static_cast<u32>(m_Slot) ||
            (m_ItemWindow.GetItem(i), !Func76A1EC(m_ItemWindow.GetItem(i))) ||
            m_ItemWindow.GetAppearance(i) != SvPlayerInventory::ITEM_APPEARANCE_DEFAULT) {
            m_DisabledSlots |= 1 << i;
        }
    }
    BsMenuMgr::s_Unknown950D48 = m_Slot;
    BsMenuMgr::s_DisabledPocketSlots = m_DisabledSlots;
    BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_ALL_TOP_TABS_OUT;
    BsMenuMgr::s_Unknown950D27 = 2;
    Change(&BsMenuItem::State_ItemOut);
}

// 0x0019D590 (name is ours)
bool BsMenuItem::BuildLetterChoices(u32 slot)
{
    const char file[12] = "SYS_2D_UI";
    s32 num = 0;
    script::ChoiceItemData choices[script::ChoiceStandardItem::ITEM_NUM];
    SvMail* mail = m_pLetterWindow->GetNodeMail(slot);
    m_Choice.GetWindow()->m_CanFlip = true;
    {
        script::WordFix<33> title;
        mail->GetSenderName(&title);
        m_Choice.SetTitle(title);
    }
    const SvFgName* attached = &mail->attachedItem;
    bool canBury = false;
    if ((mail->letterType & 0x80) && !(mail->letterType & 8) && !(mail->letterType & 0x10) &&
        mail->GetStatus() == SvMail::STATUS_UNREAD &&
        (!netgame::IsMultiPlayer() || netgame::IsHost())) {
        SvFgName paper = mail->GetTimeCapsuleItem();
        canBury = CanBury(&paper, &m_BuryX, &m_BuryZ);
    }
    if (canBury) {
        choices[num].SetLabel(file, SYS_2D_UI_BURY, 0, 0, ACTION_BURY_LETTER, script::ChoiceItem::KIND_SELECT_ITEM);
        num++;
    }
    if (mail->GetStatus() == SvMail::STATUS_UNREAD || mail->GetStatus() == SvMail::STATUS_UNKNOWN_2) {
        choices[num].SetLabel(file, SYS_2D_UI_READ, 0, 0, ACTION_READ, script::ChoiceItem::KIND_SELECT_ITEM);
        m_Choice.GetWindow()->m_KeepCursorMask |= 1 << num;
        num++;
    }
    if (mail->GetStatus() == SvMail::STATUS_UNKNOWN_3) {
        choices[num].SetLabel(file, SYS_2D_UI_REWRITE, 0, 0, ACTION_REWRITE, script::ChoiceItem::KIND_SELECT_ITEM);
        m_Choice.GetWindow()->m_KeepCursorMask |= 1 << num;
        num++;
        if (netgame::GetNetgameType() != netgame::TYPE_DREAM) {
            choices[num].SetLabel(file, SYS_2D_UI_CHANGE_ADDRESSEE, 0, 0, ACTION_CHANGE_ADDRESSEE,
                                  script::ChoiceItem::KIND_SELECT_ITEM);
            m_Choice.GetWindow()->m_KeepCursorMask |= 1 << num;
            num++;
        }
    }
    // a letter without a present can be tossed (a time capsule only after it was opened)
    if (((mail->letterType & 0x80) == 0 && mail->GetStatus() != SvMail::STATUS_UNREAD && attached->IsEmpty()) ||
        ((mail->letterType & 0x80) != 0 && attached->IsEmpty() && (mail->letterType & 8) != 0)) {
        if (!stage::IsInPrivateRoom()) {
            choices[num].SetLabel(file, SYS_2D_UI_TOSS, 0, 0, ACTION_TOSS_LETTER, script::ChoiceItem::KIND_SELECT_ITEM);
            num++;
        }
    }
    if (!attached->IsEmpty() && ((mail->letterType & 0x80) == 0 || mail->GetStatus() != SvMail::STATUS_UNREAD)) {
        choices[num].SetLabel(file, SYS_2D_UI_PRESENT, 0, 0, ACTION_TAKE_PRESENT, script::ChoiceItem::KIND_SELECT_ITEM);
        num++;
    }
    choices[num].SetLabel(file, SYS_2D_UI_QUIT, 0, 0, ACTION_QUIT, script::ChoiceItem::KIND_CANCEL);
    const s32 count = num + 1;
    m_Choice.Start(count, num);
    for (s32 i = 0; i < count; i++) {
        m_Choice.SetItem(i, &choices[i]);
    }
    m_Choice.Stop();
    m_Choice.CallBegin(NULL, NULL, NULL);
    return true;
}

// 0x0019DAB8 (name is ours)
bool BsMenuItem::BuildFigureChoices()
{
    m_Choice.GetWindow()->SetNameVisible(false);
    m_Choice.GetWindow()->m_CanFlip = true;
    SvPlayerOutfit* outfit = &SvGetCurrentPlayer()->playerAppearance.playerOutfit;
    const char file[12] = "SYS_2D_UI";
    s32 num = 0;
    script::ChoiceItemData choices[script::ChoiceStandardItem::ITEM_NUM];
    if (static_cast<BsScene*>(BsScene::s_ChangeRequest.pScene)->vf_0x40() == oml::framework::RESULT_SUCCESS &&
        stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) && !outfit->GetHeldItem()->IsEmpty()) {
        choices[0].SetLabel(file, SYS_2D_UI_REMOVE_EQUIPMENT, 0, 0, ACTION_REMOVE_EQUIPMENT,
                            script::ChoiceItem::KIND_SELECT_ITEM);
        num = 1;
    }
    if (outfit->GetTopWear()->GetKind() == item::KIND_TOPS_WET_SUIT) {
        choices[num].SetLabel(file, SYS_2D_UI_REMOVE_WET_SUIT, 0, 0, ACTION_REMOVE_WET_SUIT,
                              script::ChoiceItem::KIND_SELECT_ITEM);
        num++;
    }
    if (!outfit->GetHat()->IsEmpty()) {
        choices[num].SetLabel(file, SYS_2D_UI_REMOVE_HEADGEAR, 0, 0, ACTION_REMOVE_HEADGEAR,
                              script::ChoiceItem::KIND_SELECT_ITEM);
        num++;
    }
    if (!outfit->GetAccessory()->IsEmpty()) {
        choices[num].SetLabel(file, SYS_2D_UI_REMOVE_ACCESSORY, 0, 0, ACTION_REMOVE_ACCESSORY,
                              script::ChoiceItem::KIND_SELECT_ITEM);
        num++;
    }
    if (!outfit->GetShownSocks()->IsEmpty()) {
        choices[num].SetLabel(file, SYS_2D_UI_REMOVE_SOCKS, 0, 0, ACTION_REMOVE_SOCKS,
                              script::ChoiceItem::KIND_SELECT_ITEM);
        num++;
    }
    if (!outfit->GetShoes()->IsEmpty()) {
        choices[num].SetLabel(file, SYS_2D_UI_REMOVE_SHOES, 0, 0, ACTION_REMOVE_SHOES,
                              script::ChoiceItem::KIND_SELECT_ITEM);
        num++;
    }
    choices[num].SetLabel(file, SYS_2D_UI_QUIT, 0, 0, ACTION_QUIT, script::ChoiceItem::KIND_CANCEL);
    const s32 count = num + 1;
    m_Choice.Start(count, num);
    for (s32 i = 0; i < count; i++) {
        m_Choice.SetItem(i, &choices[i]);
    }
    m_Choice.Stop();
    m_Choice.CallBegin(NULL, NULL, NULL);
    return true;
}

// 0x0019DDA0 close letter
void BsMenuItem::State_CloseLetter()
{
    if (!m_ItemWindow.IsMoving() && !m_pLetterWindow->IsBusy()) {
        Change(&BsMenuItem::State_Main);
    }
}

// 0x0019DDE8 アイテムアイコン
void BsMenuItem::State_ItemIcon()
{
    if (m_ItemWindow.GetIconNode(m_Slot)->IsAnimationDone()) {
        Change(&BsMenuItem::State_Main);
    }
}

// 0x0019DE58 警告表示
void BsMenuItem::State_Warning()
{
    if (GetOwner()->IsFinished()) {
        m_ItemWindow.m_Control.EndDrag(true, SE_SYS_ITEM_ICON_SET);
        script::Mgr::s_pInstance->GetTalk()->ReleaseRecept();
        if (m_HandMode == 1) {
            BsMenuMgr::Get()->m_pBsHandCursor->Enable();
            BsMenuMgr::Get()->m_HandMode = 1;
        } else {
            BsMenuMgr::Get()->m_pBsHandCursor->Disable();
        }
        m_IsLetterFull = false;
        Change(&BsMenuItem::State_Main);
    }
}

// 0x0019DF14 close letter
void BsMenuItem::Trans_CloseLetter()
{
    m_ItemWindow.RequestLetterOut();
    m_pLetterWindow->RequestClose();
    BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_ALL_TOP_TABS_IN;
}

// 0x0019DF48 アイテムアイコン
void BsMenuItem::Trans_ItemIcon()
{
    // empty (in the original too)
}

// 0x0019DF4C アイテム一時退避
void BsMenuItem::Trans_TempOut()
{
    if (m_NameWindow.m_IsShown == 1) {
        m_NameWindow.Hide();
    }
    m_ItemWindow.RequestItemWinOut();
    m_IsOut = true;
}

// 0x0019DF88 警告表示
void BsMenuItem::Trans_Warning()
{
    SetFile(BsSvMgr::s_ErrorFile);
    SetNumberText(m_Message);
    script::TalkSystem* talk = script::Mgr::s_pInstance->GetTalk();
    talk->SetRecept(this);
    talk->SetOpenSound(2);
    GetOwner()->Next(true);
    m_HandMode = BsMenuMgr::Get()->m_HandMode;
    BsMenuMgr::Get()->m_pBsHandCursor->Disable();
    BsMenuMgr::Get()->m_HandMode = 0;
}

// 0x0019E018 (name is ours)
void BsMenuItem::Action_SpreadOnFloor()
{
    bool hasCompany = false;
    const bool isAlone = IsAloneInRoom();
    if (netgame::IsMultiPlayer() && stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()) && !isAlone) {
        hasCompany = true;
    }
    if (!isAlone || hasCompany) {
        m_Message = SYS_ERROR_CARPET_COMPANY;
        Change(&BsMenuItem::State_Warning);
        return;
    }
    if (!stage::IsInOwnHouse()) {
        m_Message = SYS_ERROR_CARPET_TENT;
        Change(&BsMenuItem::State_Warning);
        return;
    }
    const SvFgName* item = m_ItemWindow.GetItem(m_Slot);
    SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
    SvFgName old(*Func6FA758(stage::GetCurrent())->GetFlooring());
    if (!BsCharRoomViewMgr::SetFlooring(item, true)) {
        m_Message = SYS_ERROR_CARPET_COMPANY;
        Change(&BsMenuItem::State_Warning);
        return;
    }
    if (!Func76BBF0(&old)) {
        Func2BFF98(inventory, m_Slot, &old, 0, 1);
    } else {
        Func2BFF98(inventory, m_Slot, &SvFgName::s_Empty, 0, 1);
    }
    m_ItemWindow.UpdateIcon(m_Slot);
    Change(&BsMenuItem::State_Main);
}

// 0x0019E240 (name is ours)
void BsMenuItem::Action_Stop()
{
    BsTimeBelWindow::StopTimer();
    Change(&BsMenuItem::State_Main);
}

// 0x0019E264 アイテムＩＮ (with the letters)
void BsMenuItem::State_ItemIn2()
{
    if (!m_ItemWindow.IsMoving()) {
        ResetMenuFlags(BsMenuTab::DO_NOT_UPDATE_BUTTONS);
        SetMenuFlags(BsMenuTab::MENU_IN_DONE);
        m_IsOut = false;
        Change(&BsMenuItem::State_Main);
    }
}

// 0x0019E2BC メニューウェイト
void BsMenuItem::State_MenuWait()
{
    if (PlayerIsThink(4)) {
        m_ItemWindow.m_Control.EndDrag(true, SE_SYS_ITEM_ICON_SET);
        Change(&BsMenuItem::State_Main);
    }
}

// 0x0019E304 アイテムＩＮ (with the letters)
void BsMenuItem::Trans_ItemIn2()
{
    BsMenuTab::s_Flags = (BsMenuTab::s_Flags & ~BsMenuTab::MENU_IN_DONE) | BsMenuTab::MENU_IN;
    camera::EndState();
    m_ItemWindow.StartItemWinInWithLetter();
    m_pLetterWindow->ShowOpen();
}

// 0x0019E344 メニューウェイト
void BsMenuItem::Trans_MenuWait()
{
    // empty (in the original too)
}

// 0x0019E51C (name is ours)
void BsMenuItem::Action_UseBingoCard()
{
    SvPlayer* player = SvGetCurrentPlayer();
    SvPlayerInventory* inventory = &player->inventory;
    if (m_ItemWindow.GetItem(m_Slot)->GetKind() == item::KIND_BINGO_CARD) {
        Func24C24C(&player->specialMail);
    }
    Func2BFF98(inventory, m_Slot, &SvFgName::s_Empty, 0, 1);
    m_ItemWindow.UpdateIcon(m_Slot);
    SoundMgr::PlaySound(SE_SYS_ERASE, m_ItemWindow.m_Control.GetCurrentPan());
    Change(&BsMenuItem::State_Main);
}

// 0x0019E5B0 (name is ours)
void BsMenuItem::Action_TossLetter()
{
    SvMail* mail = m_pLetterWindow->GetMail(m_Slot);
    if (mail->letterType & 0x80) {
        mail->Func5BBEFC();
    }
    mail->Clear();
    SoundMgr::PlaySound(SE_SYS_ERASE, m_ItemWindow.m_Control.GetCurrentPan());
    m_pLetterWindow->UpdateLetterIcon(m_Slot);
    Change(&BsMenuItem::State_Main);
}

// 0x0019E620 (name is ours)
void BsMenuItem::Action_Grab()
{
    SvFgName* item = const_cast<SvFgName*>(m_ItemWindow.GetItem(m_Slot));
    SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
    bool isLast = false;
    const s32 empty = inventory->FindEmptySlot();
    if (empty != -1) {
        u16 id;
        const u32 slot = m_Slot;
        if (m_ItemWindow.IsPocketSlot(slot) && m_ItemWindow.GetItem(slot)->GetKind() == item::KIND_KABU) {
            id = SvFgName::NAME_10_TURNIPS;
            if (!item->ToSmallerTurnipStack()) {
                isLast = true;
            }
        } else {
            const SvFgName& basket = *item;
            id = GetSingleFruitId(basket);
            const u32 isEmptied = item->DecreaseMtFruitCount();
            if (isEmptied == 1) {
                isLast = true;
            }
        }
        SvFgName one(static_cast<SvFgName::ID>(id));
        Func2BFF98(inventory, empty, &one, 0, 1);
        if (isLast) {
            Func2BFF98(inventory, m_Slot, &one, 0, 1);
        } else {
            Func2BFF98(inventory, m_Slot, item, 0, 1);
        }
        SoundMgr::PlaySound(SE_SYS_ITEM_DIVIDE, m_ItemWindow.m_Control.GetCurrentPan());
        m_ItemWindow.UpdateIcon(empty);
        m_ItemWindow.UpdateIcon(m_Slot);
    }
    Change(&BsMenuItem::State_Main);
}

// 0x0019EBBC slot 0x64 (name is ours)
// 0x00776E58 (thunk)
void BsMenuItem::GetWord2C0(script::IWord* word, u32 /* index */)
{
    const script::IWord& name = script::WordFix<33>(*m_ItemWindow.GetItem(m_Slot), NULL);
    word->Copy(name);
}

// 0x0019EC4C 子メニュー表示待ち
void BsMenuItem::Trans_ChildMenuShowWait()
{
    // empty (in the original too)
}

// 0x0019EC50 (name is ours)
void BsMenuItem::Action_Rewrite()
{
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        m_Message = SYS_ERROR_LETTER_DREAM;
        Change(&BsMenuItem::State_Warning);
        return;
    }
    RequestRewrite(BsMenuTab::REQUEST_ALL_TOP_TABS_OUT, 4);
    BsMenuMgr::SetPocketSlot(m_Slot);
    BsMenuMgr::s_pInstance->m_pMail = m_pLetterWindow->GetMail(m_Slot);
    Change(&BsMenuItem::State_ItemOut);
    BsMenuMgr::Get()->m_pBsHandCursor->Disable();
    BsMenuMgr::Get()->m_HandMode = 0;
}

// 0x0019ED90 (name is ours)
void BsMenuItem::Action_TakeMedicine()
{
    if (PlayerStartUseMedicine(true)) {
        Func2BFF98(&SvGetCurrentPlayer()->inventory, m_Slot, &SvFgName::s_Empty, 0, 1);
        m_ItemWindow.UpdateIcon(m_Slot);
        Change(&BsMenuItem::State_Main);
    }
}

// 0x0019EDF4 埋める待ち(anm)
void BsMenuItem::State_BuryAnimWait()
{
    if (PlayerIsBuryAnimEnded()) {
        Change(&BsMenuItem::State_Main);
    }
}

// 0x0019EE20 アイテム選択処理待ち
void BsMenuItem::State_SelectWait()
{
    if (m_Choice.GetWindow()->IsWaiting()) {
        const script::ChoiceItem* item = m_Choice.CallGetChosenItem();
        m_Choice.CallGetCursor();
        m_IsOnWall = false;
        s32 action = item->GetData();
        if (action == ACTION_PLACE_ON_WALL) {
            m_IsOnWall = true;
            action = ACTION_PUT_DOWN;
        }
        if (PlayerIsThink(4)) {
            (this->*s_Actions[action])();
            return;
        }
        Change(&BsMenuItem::State_Main);
    } else if (m_Choice.CallIsWindowClosed()) {
        const s32 action = m_Choice.CallGetChosenItem()->GetData();
        if (action == ACTION_CHECK_BINGO_CARD || action == ACTION_CHECK_RENTAL_LIST ||
            action == ACTION_CHECK_SIGNATURES) {
            m_Choice.GetWindow()->m_IsCursorRestored = false;
        }
    }
}

// 0x0019EF28 icon change wait
void BsMenuItem::State_IconChangeWait()
{
    if (m_ItemWindow.IsWaiting()) {
        Change(&BsMenuItem::State_Main);
    }
}

// 0x0019EF58 埋める待ち(anm)
void BsMenuItem::Trans_BuryAnimWait()
{
    // empty (in the original too)
}

// 0x0019EF5C アイテム選択処理待ち
void BsMenuItem::Trans_SelectWait()
{
    // empty (in the original too)
}

// 0x0019EF60 icon change wait
void BsMenuItem::Trans_IconChangeWait()
{
    // empty (in the original too)
}

// 0x0019EF64 (name is ours)
void BsMenuItem::Action_TimerCancel()
{
    Change(&BsMenuItem::State_Main);
}

// 0x0019EF80 みるend
void BsMenuItem::State_LookEnd()
{
    if (m_pShowOff != NULL) {
        if (m_pShowOff->m_IsShown != 1) {
            m_pShowOff->Finalize();
            delete m_pShowOff;
            m_pShowOff = NULL;
            m_IsShowOff = false;
        }
    }
    if (!m_pWaitFunc() && m_pShowOff == NULL) {
        m_pWaitFunc = NULL;
        Change(&BsMenuItem::State_Main);
    }
}

// 0x0019F008 タイマー時間選択待ち
void BsMenuItem::State_TimerSelectWait()
{
    script::ChoiceStandardItem* choice = &m_TimerChoice;
    if (choice->GetWindow()->IsWaiting()) {
        const script::ChoiceItem* item = choice->CallGetChosenItem();
        choice->CallGetCursor();
        m_IsOnWall = false;
        s32 action = item->GetData();
        if (action == ACTION_PLACE_ON_WALL) {
            m_IsOnWall = true;
            action = ACTION_PUT_DOWN;
        }
        if (PlayerIsThink(4)) {
            (this->*s_TimerActions[action])();
            return;
        }
        Change(&BsMenuItem::State_Main);
    }
}

// 0x0019F0D0 みるend
void BsMenuItem::Trans_LookEnd()
{
    // empty (in the original too)
}

// 0x0019F0D4 タイマー時間選択待ち
void BsMenuItem::Trans_TimerSelectWait()
{
    // empty (in the original too)
}

// 0x0019F0D8 (name is ours)
void BsMenuItem::Action_100Bells()
{
    TakeBellsOut(SvFgName::NAME_100_BELLS);
}

// 0x0019F0E4 (name is ours)
void BsMenuItem::Action_AllBells()
{
    const u32 bells = SvGetCurrentPlayer()->pocketMoney.Get();
    u16 id;
    if (bells >= 1000) {
        id = bells / 1000 + THOUSANDS_BASE;
    } else {
        id = bells / 100 + HUNDREDS_BASE;
    }
    TakeBellsOut(id);
}

// 0x0019F13C (name is ours)
void BsMenuItem::Action_WearMannequin()
{
    const SvFgName* item = m_ItemWindow.GetItem(m_Slot);
    u32 index = 0;
    switch (item->GetFgNameId() - SvFgName::NAME_MANNEQUIN_1) {
    case 0:
        break;
    case 1:
        index = 1;
        break;
    case 2:
        index = 2;
        break;
    case 3:
        index = 3;
        break;
    default:
        break;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    SvPlayerOutfit* outfit = &player->playerAppearance.playerOutfit;
    outfit->SwapWithMannequin(player->mannequins.Get(index), true);
    Change(&BsMenuItem::State_Main);
}

// 0x0019F23C みるinit
void BsMenuItem::State_LookInit()
{
    if (!m_IsShowOff) {
        if (!m_pShowOff->Setup(SYS_2D_UI_BUTTON_PUT_AWAY)) {
            return;
        }
        m_IsShowOff = true;
        m_pShowOff->Open();
    }
    if (m_pWaitFunc() && m_pShowOff->IsChecking()) {
        m_pWaitFunc = NULL;
        m_pShowOff->EnableButton();
        Change(&BsMenuItem::State_Look);
    }
}

// 0x0019F2D4 みる
void BsMenuItem::State_Look()
{
    if (m_pShowOff->m_IsDecided == 1) {
        const item::Kind kind = m_ItemWindow.GetItem(m_Slot)->GetKind();
        if (kind == item::KIND_BINGO_CARD) {
            BsMenuBingoCard::s_pInstance->RequestClose();
            m_pWaitFunc = &BsMenuBingoCard::IsOpen;
        } else if (kind == item::KIND_RENTAL_LIST) {
            BsMenuBorrowThingList::s_pInstance->RequestClose();
            m_pWaitFunc = &BsMenuBorrowThingList::IsOpen;
        } else {
            BsMenuSignList::s_pInstance->RequestClose();
            m_pWaitFunc = &BsMenuSignList::IsOpen;
        }
        m_pShowOff->Close();
        Change(&BsMenuItem::State_LookEnd);
    }
}

// 0x0019EC1C 子メニュー表示待ち
void BsMenuItem::State_ChildMenuShowWait()
{
    if (m_pWaitFunc()) {
        Change(&BsMenuItem::State_ChildMenuEnd);
    }
}

// 0x0019ADC0 (name is ours)
void BsMenuItem::Action_PutDown()
{
    if (stage::IsInPrivateRoom() && !stage::IsAloneInPrivateRoom()) {
        if (stage::GetPrivateRoomState() == 2) {
            m_Message = SYS_ERROR_PLACE_COMPANY;
        } else if (stage::GetPrivateRoomState() == 3) {
            m_Message = SYS_ERROR_EXHIBITION_COMPANY;
        }
        Change(&BsMenuItem::State_Warning);
        return;
    }
    const SvFgName* item = m_ItemWindow.GetItem(m_Slot);
    if (stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, stage::GetCurrent()) && !Func769230(item) && !item->Func769190()) {
        m_Message = SYS_ERROR_EXHIBITION_ITEM;
        Change(&BsMenuItem::State_Warning);
        return;
    }
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()) && item->Func30B658()) {
        PlaceFurniture(item);
        return;
    }
    m_PlaceHandle = fgobj::RequestThrow(item);
    if (m_PlaceHandle == -1) {
        m_Message = SYS_ERROR_NO_SPACE;
        Change(&BsMenuItem::State_Warning);
        return;
    }
    camera::EndState();
    Change(&BsMenuItem::State_PutWait);
}

// 0x0019AD34 (name is ours)
void BsMenuItem::Action_Plant()
{
    if (fgobj::FindHoleAroundPlayer(&m_BuryX, &m_BuryZ)) {
        Action_Bury();
        return;
    }
    m_PlaceHandle = fgobj::RequestPlant(m_ItemWindow.GetItem(m_Slot));
    if (m_PlaceHandle != -1) {
        camera::EndState();
        Change(&BsMenuItem::State_PlantWait);
    } else {
        m_Message = SYS_ERROR_CANNOT_PLANT;
        Change(&BsMenuItem::State_Warning);
    }
}

// 0x0019A258 (name is ours)
void BsMenuItem::Action_Bury()
{
    SvFgName item;
    if (m_IsFromLetter == 1) {
        item = m_pLetterWindow->GetMail(m_Slot)->GetTimeCapsuleItem();
    } else if (IsMtFruit(*m_ItemWindow.GetItem(m_Slot))) {
        // one fruit of a basket
        const SvFgName fruit(static_cast<SvFgName::ID>(GetSingleFruitId(*m_ItemWindow.GetItem(m_Slot))));
        item = fruit;
    } else {
        item = *m_ItemWindow.GetItem(m_Slot);
    }
    const SvFgName& buried = item;
    m_PlaceHandle = fgobj::RequestBury(buried, m_BuryX, m_BuryZ);
    if (m_PlaceHandle != -1) {
        camera::EndState();
        Change(&BsMenuItem::State_BuryWait);
    } else {
        m_Message = SYS_ERROR_CANNOT_BURY;
        Change(&BsMenuItem::State_Warning);
    }
}

// 0x0019ACB0 (name is ours)
void BsMenuItem::Action_Wear()
{
    OutfitAccessor outfit(&SvGetCurrentPlayer()->playerAppearance.playerOutfit);
    const bool isWorn = m_ItemWindow.Equip(m_Slot, &outfit, true, false);
    if (isWorn) {
        Change(&BsMenuItem::State_MenuWait);
    } else {
        m_Message = m_ItemWindow.m_Message;
        Change(&BsMenuItem::State_Warning);
    }
}

// 0x0019B39C (name is ours)
void BsMenuItem::Action_RemoveHeadgear()
{
    SvPlayer* player = SvGetCurrentPlayer();
    const SvFgName* headgear = player->playerAppearance.playerOutfit.GetHat();
    if (headgear->Func30F704()) {
        PlayerChangeHat(&SvFgName::s_Empty, 0);
        camera::StartState2B();
        Change(&BsMenuItem::State_MenuWait);
        return;
    }
    SvPlayerInventory* inventory = &player->inventory;
    const s32 slot = inventory->FindEmptySlot();
    if (slot >= 0) {
        camera::StartState2B();
        Func2BFF98(inventory, slot, headgear, 0, 1);
        PlayerChangeHat(&SvFgName::s_Empty, 0);
        m_ItemWindow.UpdateIcon(slot);
        Change(&BsMenuItem::State_MenuWait);
        return;
    }
    m_Message = SYS_ERROR_POCKETS_FULL;
    Change(&BsMenuItem::State_Warning);
}

// 0x0019C7B4 (name is ours)
void BsMenuItem::Action_RemoveAccessory()
{
    SvPlayer* player = SvGetCurrentPlayer();
    SvPlayerInventory* inventory = &player->inventory;
    const SvPlayerOutfit* outfit = &player->playerAppearance.playerOutfit;
    const s32 slot = inventory->FindEmptySlot();
    if (slot >= 0) {
        camera::StartState2B();
        Func2BFF98(inventory, slot, outfit->GetAccessory(), 0, 1);
        PlayerChangeAccessory(&SvFgName::s_Empty, 0);
        m_ItemWindow.UpdateIcon(slot);
        Change(&BsMenuItem::State_MenuWait);
        return;
    }
    m_Message = SYS_ERROR_POCKETS_FULL;
    Change(&BsMenuItem::State_Warning);
}

// 0x0019C854 (name is ours)
void BsMenuItem::Action_RemoveEquipment()
{
    SvPlayer* player = SvGetCurrentPlayer();
    const SvFgName* equipment = player->playerAppearance.playerOutfit.GetHeldItem();
    if (equipment->Func30F704()) {
        PlayerStartChangeTool(&SvFgName::s_Empty, 0);
        m_ItemWindow.RequestIconChange();
        Change(&BsMenuItem::State_IconChangeWait);
        return;
    }
    SvPlayerInventory* inventory = &player->inventory;
    const s32 slot = inventory->FindEmptySlot();
    if (slot >= 0) {
        Func2BFF98(inventory, slot, equipment, 0, 1);
        PlayerStartChangeTool(&SvFgName::s_Empty, 0);
        m_ItemWindow.UpdateIcon(slot);
        m_ItemWindow.RequestIconChange();
        Change(&BsMenuItem::State_IconChangeWait);
        return;
    }
    m_Message = SYS_ERROR_POCKETS_FULL;
    Change(&BsMenuItem::State_Warning);
}

// 0x0019A40C (name is ours)
void BsMenuItem::Action_ShowOff()
{
    const bool isStarted = PlayerStartMenuShowOff(m_ItemWindow.GetItem(m_Slot));
    if (isStarted) {
        Change(&BsMenuItem::State_ShowOffInit);
    } else {
        Change(&BsMenuItem::State_Main);
    }
}

// 0x00199B8C (name is ours)
void BsMenuItem::Action_Eat()
{
    const SvFgName* item = m_ItemWindow.GetItem(m_Slot);
    item->GetKind();
    m_UsedItem = SvFgName::s_Empty;
    if (PlayerStartEatItem(item, &m_UsedItem, 0)) {
        Func2BFF98(&SvGetCurrentPlayer()->inventory, m_Slot, &SvFgName::s_Empty, 0, 1);
        m_ItemWindow.UpdateIcon(m_Slot);
    }
    Change(&BsMenuItem::State_EatWait);
}

// 0x0019A04C (name is ours)
void BsMenuItem::DropOnFigure()
{
    SvFgName item(*m_ItemWindow.GetItem(m_Slot));
    OutfitAccessor outfit(&SvGetCurrentPlayer()->playerAppearance.playerOutfit);
    if (m_ItemWindow.CanEquip(&item, &outfit) || item.GetKind() == item::KIND_SANTA_SACK) {
        OutfitAccessor playerOutfit(&SvGetCurrentPlayer()->playerAppearance.playerOutfit);
        if (m_ItemWindow.Equip(m_Slot, &playerOutfit, true, false)) {
            Change(&BsMenuItem::State_MenuWait);
        } else {
            m_Message = m_ItemWindow.m_Message;
            Change(&BsMenuItem::State_Warning);
        }
    } else if (stage::GetCurrent() != stage::NAME_ISLAND_MAZE && item.GetItemEatKind()) {
        const SvFgName* pocket = m_ItemWindow.GetItem(m_Slot);
        pocket->GetKind();
        m_UsedItem = SvFgName::s_Empty;
        if (PlayerStartEatItem(pocket, &m_UsedItem, 0)) {
            Func2BFF98(&SvGetCurrentPlayer()->inventory, m_Slot, &SvFgName::s_Empty, 0, 1);
            m_ItemWindow.UpdateIcon(m_Slot);
        }
        Change(&BsMenuItem::State_EatWait);
    } else if (item.GetKind() == item::KIND_MEDICINE && PlayerStartUseMedicine(true)) {
        Func2BFF98(&SvGetCurrentPlayer()->inventory, m_Slot, &SvFgName::s_Empty, 0, 1);
        m_ItemWindow.UpdateIcon(m_Slot);
        Change(&BsMenuItem::State_Main);
    }
}

// 0x0019C940 (name is ours)
void BsMenuItem::Action_Release()
{
    const SvFgName* item = m_ItemWindow.GetItem(m_Slot);
    const item::Kind kind = item->GetKind();
    bool isReleased = false;
    if (kind == item::KIND_FISH || kind == item::KIND_DIVE_FISH) {
        isReleased = PlayerStartThrowInsectfish(item, &m_ReleasePosition, true);
    } else if (kind == item::KIND_INSECT || kind == item::KIND_SNOW_CRYSTAL) {
        isReleased = PlayerStartReleaseInsect(item, true);
    }
    if (isReleased) {
        Func2BFF98(&SvGetCurrentPlayer()->inventory, m_Slot, &SvFgName::s_Empty, 0, 1);
        m_ItemWindow.UpdateIcon(m_Slot);
    }
    Change(&BsMenuItem::State_MenuWait);
}

// 0x0019D35C (name is ours)
void BsMenuItem::Action_RemoveShoes()
{
    SvPlayer* player = SvGetCurrentPlayer();
    SvPlayerInventory* inventory = &player->inventory;
    const SvPlayerOutfit* outfit = &player->playerAppearance.playerOutfit;
    const s32 slot = inventory->FindEmptySlot();
    if (slot >= 0) {
        camera::StartState2B();
        Func2BFF98(inventory, slot, outfit->GetShoes(), 0, 1);
        PlayerChangeShoes(&SvFgName::s_Empty, 0);
        m_ItemWindow.UpdateIcon(slot);
        Change(&BsMenuItem::State_MenuWait);
        return;
    }
    m_Message = SYS_ERROR_POCKETS_FULL;
    Change(&BsMenuItem::State_Warning);
}

// 0x0019D3FC (name is ours)
void BsMenuItem::Action_RemoveSocks()
{
    SvPlayer* player = SvGetCurrentPlayer();
    SvPlayerInventory* inventory = &player->inventory;
    const SvPlayerOutfit* outfit = &player->playerAppearance.playerOutfit;
    const s32 slot = inventory->FindEmptySlot();
    if (slot >= 0) {
        camera::StartState2B();
        Func2BFF98(inventory, slot, outfit->GetShownSocks(), 0, 1);
        PlayerChangeSocks(&SvFgName::s_Empty, 0);
        m_ItemWindow.UpdateIcon(slot);
        Change(&BsMenuItem::State_MenuWait);
        return;
    }
    m_Message = SYS_ERROR_POCKETS_FULL;
    Change(&BsMenuItem::State_Warning);
}

// 0x0019E348 (name is ours)
void BsMenuItem::Action_OpenPresent()
{
    SvPlayer* player = SvGetCurrentPlayer();
    SvPlayerInventory* inventory = &player->inventory;
    // whether the player has every item of the present group in the catalog
    SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* param = item::GetParamItemEntry(first);
    SvPlayerUnlockedItems* unlocked = &player->unlockedItems;
    const bool isAnyRegion = IsJapanRegion(GetGardenData()->townData.region);
    bool isAllOwned = true;
    for (u32 i = 0; i < PARAM_ITEM_NUM; i++, param++) {
        if (param->group < ITEM_GROUP_NUM && param->group == PRESENT_GROUP &&
            (isAnyRegion || !(param->unk_0x1B[0] & 1))) {
            SvFgName id(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN + i));
            const bool isMissing = !unlocked->IsUnlocked(id);
            if (isMissing) {
                isAllOwned = false;
            }
        }
    }
    SvFgNameSet set;
    if (isAllOwned) {
        const s32 random = GetRandom(100);
        if (random >= 95) {
            set.SetupFgNameSet(RARE_PRESENT_GROUP);
        } else if (random >= 50) {
            set.SetupFgNameSet(OTHER_PRESENT_GROUP);
        } else {
            set.SetupFgNameSet(PRESENT_GROUP);
        }
    } else {
        set.SetupFgNameSet(PRESENT_GROUP);
    }
    SvFgName present = set.PickFgName();
    Func2BFF98(inventory, m_Slot, &present, 0, 1);
    m_ItemWindow.GetIconNode(m_Slot)->Func2B8E78(0, &present);
    Change(&BsMenuItem::State_ItemIcon);
}

// 0x0019D2C0 (name is ours)
void BsMenuItem::Action_Read()
{
    BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    SvMail* mail = m_pLetterWindow->GetMail(m_Slot);
    if (mail->GetStatus() == SvMail::STATUS_UNREAD) {
        mail->MarkOpened();
        m_pLetterWindow->UpdateLetterIcon(m_Slot);
    }
    m_HandMode = BsMenuMgr::Get()->m_HandMode;
    BsMenuMgr::OpenLetterMgr(mail, 1, LETTER_MGR_KIND);
    m_pWaitFunc = &BsMenuLetterMgr::IsOpen;
    Change(&BsMenuItem::State_ChildMenuShowWait);
}

// 0x0019E7F4 (name is ours)
void BsMenuItem::Action_RemoveWetSuit()
{
    SvPlayer* player = SvGetCurrentPlayer();
    SvPlayerInventory* inventory = &player->inventory;
    const SvPlayerOutfit* outfit = &player->playerAppearance.playerOutfit;
    const s32 slot = inventory->FindEmptySlot();
    if (slot >= 0) {
        camera::StartState2B();
        Func2BFF98(inventory, slot, outfit->GetTopWear(), 0, 1);
        PlayerChangeTopWear(&SvFgName::s_Empty, 0);
        m_ItemWindow.UpdateIcon(slot);
        Change(&BsMenuItem::State_MenuWait);
        return;
    }
    m_Message = SYS_ERROR_POCKETS_FULL;
    Change(&BsMenuItem::State_Warning);
}

// 0x0019E894 (name is ours)
void BsMenuItem::Action_Time()
{
    s32 message;
    if (GetGardenPlus()->data.npcData.villagers.unk_0x173EC.unk_0x46.unk_0x9 < 4) {
        // hide-and-seek
        if (netgame::IsMultiPlayer() && !netgame::IsHost()) {
            message = SYS_ERROR_STOPWATCH_HIDE_AND_SEEK_OTHER;
        } else {
            message = SYS_ERROR_STOPWATCH_HIDE_AND_SEEK;
        }
    } else if (BsTimeBelWindow::IsWeeding()) {
        message = SYS_ERROR_STOPWATCH_WEEDS;
    } else if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        message = SYS_ERROR_STOPWATCH_DREAM;
    } else {
        script::ChoiceStandardItem* choice = &m_TimerChoice;
        choice->GetWindow()->SetNameVisible(BsMenuMgr::Get()->m_HandMode == 0);
        DragIconControl* control = &m_ItemWindow.m_Control;
        choice->SetAttachPane(control->GetCurrentParentPane());
        nn::math::VEC3 position;
        control->GetCurrentPosition(&position);
        choice->GetWindow()->m_AttachPosition = position;
        choice->GetWindow()->SetNameVisible(false);
        const char file[12] = "SYS_2D_UI";
        script::ChoiceItemData choices[script::ChoiceStandardItem::ITEM_NUM];
        choices[0].SetLabel(file, SYS_2D_UI_3_MINUTES, 0, 0, TIMER_ACTION_3, script::ChoiceItem::KIND_SELECT_ITEM);
        choices[1].SetLabel(file, SYS_2D_UI_5_MINUTES, 0, 0, TIMER_ACTION_5, script::ChoiceItem::KIND_SELECT_ITEM);
        choices[2].SetLabel(file, SYS_2D_UI_10_MINUTES, 0, 0, TIMER_ACTION_10, script::ChoiceItem::KIND_SELECT_ITEM);
        choices[3].SetLabel(file, SYS_2D_UI_15_MINUTES, 0, 0, TIMER_ACTION_15, script::ChoiceItem::KIND_SELECT_ITEM);
        choices[4].SetLabel(file, SYS_2D_UI_CANCEL, 0, 0, TIMER_ACTION_CANCEL, script::ChoiceItem::KIND_CANCEL);
        choice->Start(5, 4);
        for (s32 i = 0; i < 5; i++) {
            choice->SetItem(i, &choices[i]);
        }
        choice->Stop();
        choice->CallBegin(NULL, NULL, NULL);
        Change(&BsMenuItem::State_TimerSelectWait);
        return;
    }
    m_Message = message;
    Change(&BsMenuItem::State_Warning);
}

// 0x0019EB1C (name is ours)
void BsMenuItem::Action_Open()
{
    SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
    SvFgName item(*m_ItemWindow.GetItem(m_Slot));
    if (item.Unwrap()) {
        Func2BFF98(inventory, m_Slot, &item, 0, 1);
        PlayerUpdateCensusPicturesReceived();
    }
    m_ItemWindow.GetIconNode(m_Slot)->Func2B8E78(2, &item);
    Change(&BsMenuItem::State_ItemIcon);
}

// 0x0019ED0C (name is ours)
void BsMenuItem::Action_OpenGift()
{
    SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
    const SvPlayerInventory::ItemAppearance appearance = inventory->GetAppearance(m_Slot);
    inventory->SetAppearance(m_Slot, SvPlayerInventory::ITEM_APPEARANCE_DEFAULT);
    const u32 isOther = appearance != SvPlayerInventory::ITEM_APPEARANCE_PRESENT;
    const u32 slot = m_Slot;
    const SvFgName* item = m_ItemWindow.GetItem(slot);
    m_ItemWindow.GetIconNode(slot)->Func2B8E78(isOther, item);
    Change(&BsMenuItem::State_ItemIcon);
}

// 0x0019F1C8 (name is ours)
void BsMenuItem::Action_CheckBingoCard()
{
    BsMenuMgr::OpenNextBingoCard();
    m_pWaitFunc = &BsMenuBingoCard::IsOpen;
    Change(&BsMenuItem::State_LookInit);
}

// 0x0019E1B0 (name is ours)
void BsMenuItem::Action_WriteLetter()
{
    camera::EndState();
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        m_Message = SYS_ERROR_LETTER_DREAM;
        Change(&BsMenuItem::State_Warning);
    } else {
        // (0 without a free slot for the letter, else 1)
        s32 hasSlot = Func71E954(SvGetCurrentPlayer()->letters) < 0 ? -1 : 0;
        hasSlot += 1;
        if (hasSlot != 0) {
            m_IsChangeAddressee = false;
            Change(&BsMenuItem::State_AddresseeInit);
        } else {
            m_Message = SYS_ERROR_MAIL_FULL;
            Change(&BsMenuItem::State_Warning);
        }
    }
}

// 0x0019F1F8 (name is ours)
void BsMenuItem::Action_CheckSantaSack()
{
    BsMenuMgr::s_pIconReader = &m_ItemWindow.m_IconReader;
    BsMenuMgr::OpenNextSantaBagView();
    m_pWaitFunc = &BsMenuSantaBagView::IsOpen;
    Change(&BsMenuItem::State_ChildMenuShowWait);
}

// 0x0019F38C 子メニュー終了
void BsMenuItem::State_ChildMenuEnd()
{
    if (!m_pWaitFunc()) {
        m_pWaitFunc = NULL;
        if (m_HandMode == 1) {
            BsMenuMgr::Get()->m_pBsHandCursor->Enable();
        }
        Change(&BsMenuItem::State_Main);
    }
}

// 0x0019F3E4 みるinit
void BsMenuItem::Trans_LookInit()
{
    m_pShowOff = new (ssys::ma::lyt::GetAllocator()->m_pHeap, 4) BlackToBtn();
}

// 0x0019F414 みる
void BsMenuItem::Trans_Look()
{
    // empty (in the original too)
}

// 0x0019F418 子メニュー終了
void BsMenuItem::Trans_ChildMenuEnd()
{
    // empty (in the original too)
}

// 0x0019F41C (name is ours)
void BsMenuItem::Action_1000Bells()
{
    TakeBellsOut(SvFgName::NAME_1_000_BELLS);
}

// 0x0019F428 (name is ours)
void BsMenuItem::Action_CheckRentalList()
{
    BsMenuMgr::OpenNextBorrowThingList();
    m_pWaitFunc = &BsMenuBorrowThingList::IsOpen;
    Change(&BsMenuItem::State_LookInit);
}

// 0x0019F458 (name is ours)
void BsMenuItem::Action_ChangeAddressee()
{
    m_IsChangeAddressee = true;
    Change(&BsMenuItem::State_AddresseeInit);
}

// 0x0019F484 letter 宛先 init
void BsMenuItem::State_AddresseeInit()
{
    m_IsAddressWindowShown = m_pAddressWindow->ReadArchive();
    if (m_IsAddressWindowShown) {
        m_pAddressWindow->Setup();
        m_pAddressWindow->m_HandMode = m_Choice.GetWindow()->m_HandMode;
        m_pAddressWindow->Open(m_ItemWindow.m_Control.GetCurrentParentPane());
        Change(&BsMenuItem::State_AddresseeWait);
    }
}

// 0x0019B2B0 アイテムＩＮ
void BsMenuItem::State_ItemIn0()
{
    if (m_IsWithLetters == 1) {
        Change(&BsMenuItem::State_ItemIn2);
    } else {
        Change(&BsMenuItem::State_ItemIn1);
    }
}

// 0x0019AB50 アイテムＯＵＴ
void BsMenuItem::State_ItemOut()
{
    if (!m_ItemWindow.IsMoving()) {
        BsMenuTab::s_Flags &= ~(BsMenuTab::MENU_IN | BsMenuTab::MENU_IN_DONE);
        StopSelf();
        Change(&BsMenuItem::State_Wait);
    }
}

// 0x0019DE20 アイテム一時退避
void BsMenuItem::State_TempOut()
{
    if (!m_ItemWindow.IsMoving()) {
        StopSelf();
        Change(&BsMenuItem::State_Wait);
    }
}

// 0x0019F4FC letter 宛先終了待ち
void BsMenuItem::State_AddresseeWait()
{
    if (!m_pAddressWindow->IsClosed()) {
        return;
    }
    if (!m_pAddressWindow->m_IsCanceled) {
        if (!m_IsChangeAddressee) {
            // a new letter: the letter menu writes it
            BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_ALL_TOP_TABS_OUT;
            BsMenuMgr::s_Unknown950D27 = 4;
            BsMenuMgr::s_Unknown950D28 = 5;
            BsMenuMgr::SetPocketSlot(m_Slot);
            Change(&BsMenuItem::State_ItemOut);
            BsMenuMgr::Get()->m_HandMode = 0;
            BsMenuMgr::Get()->m_pBsHandCursor->Disable();
            return;
        }
        SvMail* mail = m_pLetterWindow->GetMail(m_Slot);
        const s32 entry = AddressSelectWindow::s_SelectedEntry;
        if (entry >= AddressSelectWindow::ENTRY_VILLAGER) {
            mail->SetReceiverNpc(entry - AddressSelectWindow::ENTRY_VILLAGER);
        } else if (entry >= AddressSelectWindow::ENTRY_PLAYER) {
            mail->SetReceiverPlayer(entry - AddressSelectWindow::ENTRY_PLAYER, false);
        } else {
            mail->SetReceiverFuture();
        }
        m_pLetterWindow->UpdateLetterIcon(m_Slot);
        BsMenuTab::s_Flags &= ~BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    }
    BsMenuMgr::Get()->m_HandMode = 0;
    m_pAddressWindow->Finalize();
    delete m_pAddressWindow;
    m_pAddressWindow = NULL;
    ResetMenuFlags(BsMenuTab::MENU_IN_DONE);
    Change(&BsMenuItem::State_Main);
}

// 0x0019F684 letter 宛先 init
void BsMenuItem::Trans_AddresseeInit()
{
    m_pAddressWindow = new (ssys::ma::lyt::GetAllocator()->m_pHeap, 4) AddressSelectWindow();
    SetMenuFlags(BsMenuTab::DO_NOT_UPDATE_BUTTONS | BsMenuTab::MENU_IN_DONE);
    m_pAddressWindow->m_IsChangeAddressee = m_IsChangeAddressee;
    m_IsAddressWindowShown = m_pAddressWindow->ReadArchive();
}

// 0x0019F6EC letter 宛先終了待ち
void BsMenuItem::Trans_AddresseeWait()
{
    // empty (in the original too)
}

// 0x0019F6F0 (name is ours)
void BsMenuItem::Action_10000Bells()
{
    TakeBellsOut(SvFgName::NAME_10_000_BELLS);
}

// 0x0019F6FC (name is ours)
void BsMenuItem::Action_BuryLetter()
{
    m_IsFromLetter = true;
    Action_Bury();
}

// 0x0019F710 (name is ours)
void BsMenuItem::Action_CheckSignatures()
{
    if (m_ItemWindow.GetItem(m_Slot)->GetKind() == item::KIND_SIGNATURE_QUEST) {
        BsMenuMgr::OpenNextMenu(BsMenuMgr::MENU_SIGN_LIST_VILLAGER);
    } else if (netgame::IsMultiPlayer() && !netgame::IsHost()) {
        m_Message = SYS_ERROR_CANNOT_VIEW;
        Change(&BsMenuItem::State_Warning);
        return;
    } else {
        BsMenuMgr::OpenNextMenu(BsMenuMgr::MENU_SIGN_LIST_LIVE_VENUE);
    }
    m_pWaitFunc = &BsMenuSignList::IsOpen;
    Change(&BsMenuItem::State_LookInit);
}

// 0x0019F794 (name is ours)
void BsMenuItem::Action_TakePresent()
{
    SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
    const s32 slot = inventory->FindEmptySlot();
    if (slot == -1) {
        m_Message = SYS_ERROR_POCKETS_FULL_PRESENT;
        Change(&BsMenuItem::State_Warning);
        return;
    }
    SvMail* mail = m_pLetterWindow->GetMail(m_Slot);
    Func2BFF98(inventory, slot, mail->Func311B8C(), 0, 1);
    PlayerUpdateCensusPicturesReceived();
    inventory->SetAppearance(slot, static_cast<SvPlayerInventory::ItemAppearance>(mail->Func759134() & 0xFF));
    mail->Func769154(SvFgName::s_Empty, 0);
    m_ItemWindow.UpdateIcon(slot);
    m_pLetterWindow->UpdateLetterIcon(m_Slot);
    SoundMgr::PlaySound(SE_SYS_ITEM_DETACH_FROM_LETTER, m_ItemWindow.m_Control.GetCurrentPan());
    Change(&BsMenuItem::State_Main);
}

// 0x0019F884 slot 0x30
oml::framework::Result BsMenuItem::Draw()
{
    m_ItemWindow.Draw();
    m_NameWindow.Draw();
    if (m_pLetterWindow != NULL) {
        m_pLetterWindow->Draw();
    }
    m_Choice.Draw();
    m_TimerChoice.Draw();
    if (m_pShowOff != NULL && m_IsShowOff == 1) {
        m_pShowOff->Draw();
    }
    if (m_pAddressWindow != NULL && m_IsAddressWindowShown == 1) {
        m_pAddressWindow->Draw();
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0019F90C slot 0x0C
oml::framework::Result BsMenuItem::Initialize()
{
    u8 kind = ItemDragWindow::KIND_POCKETS;
    if (stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_ISLAND_HUT, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_TOUR, stage::GetCurrent())) {
        kind = ItemDragWindow::KIND_POCKETS_ISLAND;
    } else if (BsMenuMgr::s_Unknown950D27 == 6) {
        kind = ItemDragWindow::KIND_LETTERS;
    }
    const bool isNameRead = m_NameWindow.ReadArchive();
    const bool isWindowRead = m_ItemWindow.ReadArchives(kind);
    bool isRead = isNameRead & isWindowRead;
    if (kind == ItemDragWindow::KIND_POCKETS || kind == ItemDragWindow::KIND_LETTERS) {
        if (m_pLetterWindow == NULL) {
            m_pLetterWindow = new (ssys::ma::lyt::GetAllocator()->m_pHeap, 4) LetterDragItemWindow();
        }
        isRead &= m_pLetterWindow->ReadArchive();
    }
    if (isNameRead) {
        switch (m_InitStep) {
        case 0:
            m_Choice.SetupTextBoxes(m_NameWindow.m_IsArchiveRead ? &m_NameWindow.m_Reader : NULL);
            m_InitStep++;
            return oml::framework::RESULT_RETRY;
        case 1:
            m_TimerChoice.SetupTextBoxes(m_NameWindow.m_IsArchiveRead ? &m_NameWindow.m_Reader : NULL);
            m_InitStep++;
            return oml::framework::RESULT_RETRY;
        case 2:
            m_NameWindow.Setup(NULL);
            m_InitStep++;
            return oml::framework::RESULT_RETRY;
        default:
            break;
        }
    }
    DragIconControl* control = &m_ItemWindow.m_Control;
    if (isWindowRead && m_InitStep == 3) {
        while (!m_ItemWindow.Setup(kind, false)) {
        }
        control->m_pCanDrop = &BsMenuItem::CanDrop;
        control->m_pOnDragStart = &BsMenuItem::OnDragStart;
        control->m_Flags |= ButtonActionControl::DISABLED;
        m_InitStep++;
    }
    if (!isRead) {
        return oml::framework::RESULT_RETRY;
    }
    if (m_InitStep == 4) {
        if (kind == ItemDragWindow::KIND_POCKETS || kind == ItemDragWindow::KIND_LETTERS) {
            while (!m_pLetterWindow->Setup(&m_ItemWindow.m_Reader)) {
            }
            m_pLetterWindow->SetParentPane(m_ItemWindow.m_Layout.FindPane("N_pos_ltr"));
            m_pLetterWindow->m_pOwnerLayout = &m_ItemWindow.m_Layout;
            control->AddGroup(&m_pLetterWindow->m_ButtonGroup);
            control->AddGroup(&m_pLetterWindow->m_Group);
            if (BsMenuMgr::s_DisabledPocketSlots != 0) {
                m_pLetterWindow->m_ButtonGroup.m_IsEnabled = false;
                m_pLetterWindow->m_Group.m_IsEnabled = false;
            }
            m_InitStep++;
        } else {
            m_InitStep = 5;
        }
    }
    m_DisabledSlots = BsMenuMgr::s_DisabledPocketSlots;
    if (BsMenuMgr::s_Unknown950D27 == 6) {
        m_IsWithLetters = true;
    }
    Start("BsMenuItem", s_StateInfos, 30);
    s_pInstance = this;
    BsMenuMgr::Get()->m_HandMode = 0;
    BsMenuTab::s_Flags &= ~BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    return oml::framework::RESULT_SUCCESS;
}

// 0x0019FCF8 slot 0x24
oml::framework::Result BsMenuItem::Calc()
{
    if (BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) {
        Change(&BsMenuItem::State_ItemOut);
    }
    DragIconControl* control = &m_ItemWindow.m_Control;
    // the tab bar is busy
    bool isBusy;
    if (BsMenuTab::s_WasBackPressed) {
        isBusy = true;
    } else {
        ButtonActionControl* tabControl = &BsMenuMgr::s_pInstance->m_pBsMenuTab->m_ButtonControl1;
        isBusy = tabControl->IsSelectOkDone() || tabControl->IsSelectOkOngoing();
    }
    if (isBusy) {
        control->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        bool isDisabled;
        if (m_IsOut) {
            isDisabled = true;
        } else if (m_pLetterWindow == NULL) {
            isDisabled = false;
        } else {
            DragIconControl* letterControl = &m_pLetterWindow->m_Control;
            isDisabled = letterControl->IsSelectOkDone() || letterControl->IsSelectOkOngoing() ||
                         letterControl->m_IsDragging;
        }
        if (isDisabled) {
            control->m_Flags |= ButtonActionControl::DISABLED;
        } else {
            control->m_Flags &= ~ButtonActionControl::DISABLED;
        }
    }
    m_ItemWindow.Update();
    if (m_pLetterWindow != NULL) {
        DragIconControl* letterControl = &m_pLetterWindow->m_Control;
        if (isBusy) {
            letterControl->m_Flags |= ButtonActionControl::DISABLED;
        } else {
            const bool isDisabled = m_IsOut || control->IsSelectOkDone() || control->IsSelectOkOngoing() ||
                                    m_ItemWindow.m_Control.m_IsDragging;
            if (isDisabled) {
                letterControl->m_Flags |= ButtonActionControl::DISABLED;
            } else {
                letterControl->m_Flags &= ~ButtonActionControl::DISABLED;
            }
        }
        m_pLetterWindow->Update();
    }
    if (!isBusy) {
        if (m_pAddressWindow != NULL && m_IsAddressWindowShown == 1) {
            m_pAddressWindow->Update();
        }
        m_Choice.Run();
        m_TimerChoice.Run();
    }
    m_NameWindow.Update();
    if (!isBusy && m_pShowOff != NULL && m_IsShowOff == 1) {
        m_pShowOff->Update();
    }
    Call();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0019FFEC slot 0x18
oml::framework::Result BsMenuItem::Finalize()
{
    m_ItemWindow.Finalize();
    if (m_pLetterWindow != NULL) {
        m_pLetterWindow->Finalize();
        delete m_pLetterWindow;
        m_pLetterWindow = NULL;
    }
    if (m_pAddressWindow != NULL) {
        m_pAddressWindow->Finalize();
        delete m_pAddressWindow;
        m_pAddressWindow = NULL;
    }
    m_NameWindow.Finalize();
    m_Choice.Finalize();
    m_TimerChoice.Finalize();
    if (m_pShowOff != NULL) {
        if (!m_pShowOff->IsReady()) {
            return oml::framework::RESULT_RETRY;
        }
        m_pShowOff->Finalize();
        delete m_pShowOff;
        m_pShowOff = NULL;
    }
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x001A00DC (name is ours)
void BsMenuItem::PlaceFurniture(const SvFgName* item)
{
    SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
    SvFgName furniture(*item);
    if (m_IsOnWall == 1) {
        furniture.ConvertToWall();
    }
    BsFtrMgr::CreateFtrArg arg;
    SvFgName copy(furniture);
    switch (BsFtrMgr::FindPlaceOfPlayer(&arg, &copy, 1)) {
    case BsFtrMgr::PLACE_RESULT_OK:
        camera::EndState();
        ftr::AddWallClothesInitiative(&furniture);
        BsFtrMgr::CreateFtrActor(arg);
        Func2BFF98(inventory, m_Slot, &SvFgName::s_Empty, 0, 1);
        m_ItemWindow.UpdateIcon(m_Slot);
        m_ItemWindow.m_Control.EndDrag(true, SE_SYS_ITEM_ICON_SET);
        Change(&BsMenuItem::State_Main);
        BsNpcMgr::Func117AD8();
        break;
    case BsFtrMgr::PLACE_RESULT_NO_FURNITURE_SPACE:
        m_Message = SYS_ERROR_FURNITURE_FULL;
        Change(&BsMenuItem::State_Warning);
        break;
    case BsFtrMgr::PLACE_RESULT_TENT_WALL:
        m_Message = SYS_ERROR_HANG_TENT;
        Change(&BsMenuItem::State_Warning);
        break;
    case BsFtrMgr::PLACE_RESULT_CANNOT_HANG:
        m_Message = SYS_ERROR_CANNOT_HANG;
        Change(&BsMenuItem::State_Warning);
        break;
    case BsFtrMgr::PLACE_RESULT_NO_ROOM:
        m_Message = SYS_ERROR_NO_ROOM;
        Change(&BsMenuItem::State_Warning);
        break;
    case BsFtrMgr::PLACE_RESULT_WALL_FULL:
        m_Message = SYS_ERROR_WALL_FULL;
        Change(&BsMenuItem::State_Warning);
        break;
    default:
        break;
    }
}

// 0x001A02B4 (name after the RTTI)
BsMenuItem::BsMenuItem()
    : m_pWaitFunc(NULL), m_Slot(-1), m_HoverSlot(-1), m_PlaceHandle(-1), m_Message(-1), m_IsShowOff(false),
      m_IsAddressWindowShown(false), m_IsChangeAddressee(false), m_IsOut(true), m_IsOnWall(false),
      m_IsFromLetter(false), m_IsLetterFull(false), m_HandMode(0), m_IsWithLetters(false), m_BuryX(0), m_BuryZ(0),
      m_DisabledSlots(0), m_pLetterWindow(NULL), m_pShowOff(NULL), m_pAddressWindow(NULL), m_InitStep(0)
{
}
