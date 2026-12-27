#pragma once

#include "decomp.h"
#include "Item/dItemDragWindow.h"
#include "Item/dItemSelectNameWindow.h"
#include "Other/dMenuBase.h"
#include "Sv/dSvFgName.h"
#include "nn/math/math_Vector3.h"
#include "script/dChoiceStandardItem.h"
#include "script/dITalkRecept.h"
#include "state/dMode.h"

class AddressSelectWindow;
class BlackToBtn;
class LetterDragItemWindow;

// The item menu (the pockets): the item window with the letters, the choices of an item (put down, plant, bury, wear,
// eat, show off, open ...), dragging items onto each other (money, turnips, fruit, papers), onto the player figure, the
// wallet, the stage button or a letter, the timer, the letters (read, write, change the addressee). Class name from the
// RTTI, the state names from the table, the choices after the texts of SYS_2D_UI, all other names are ours.
// RTTI 10BsMenuItem @ 0x008CAFE4
// vtable 0x008EBF3C (vptr 0x008EBF44), offset_to_top 0, 26 entries
// vtable 0x008EBFAC (vptr 0x008EBFB4), offset_to_top -40, 63 entries
// vtable 0x008EC0B0 (vptr 0x008EC0B8), offset_to_top -164, 3 entries
class BsMenuItem : public ::MenuBase, public ::script::ITalkRecept, public ::state::Mode<BsMenuItem>
{
public:
    // the actions of the choices (the data of the choices; index into s_Actions)
    enum Action
    {
        ACTION_PUT_DOWN = 0,          // Put on Ground / Place in Room / Display
        ACTION_PLANT = 1,
        ACTION_BURY = 2,
        ACTION_WEAR = 3,              // Wear / Hold
        ACTION_REMOVE_EQUIPMENT = 4,  // (the player figure)
        ACTION_REMOVE_WET_SUIT = 5,
        ACTION_REMOVE_HEADGEAR = 6,
        ACTION_REMOVE_ACCESSORY = 7,
        ACTION_REMOVE_SOCKS = 8,
        ACTION_REMOVE_SHOES = 9,
        ACTION_SPREAD_ON_FLOOR = 10,
        ACTION_HANG_ON_WALL = 11,
        ACTION_PUT_AWAY = 12,         // a money bag into the wallet
        ACTION_GRAB = 13,             // Grab 1 / Grab 10
        ACTION_SHOW_OFF = 14,
        ACTION_RELEASE = 15,          // Release / Toss
        ACTION_EAT = 16,
        ACTION_WRAP = 17,
        ACTION_OPEN = 18,
        ACTION_OPEN_GIFT = 19,        // a wrapped item
        ACTION_OPEN_PRESENT = 20,     // NAME_PRESENT
        ACTION_CHECK_SANTA_SACK = 21,
        ACTION_TIME = 22,
        ACTION_STOP = 23,
        ACTION_TAKE_MEDICINE = 24,
        ACTION_WEAR_MANNEQUIN = 25,   // (NAME_MANNEQUIN_1..4)
        ACTION_CHECK_BINGO_CARD = 26,
        ACTION_CHECK_RENTAL_LIST = 27,
        ACTION_CHECK_SIGNATURES = 28,
        ACTION_USE_BINGO_CARD = 29,
        ACTION_ALL_BELLS = 30,        // out of the wallet
        ACTION_100_BELLS = 31,
        ACTION_1000_BELLS = 32,
        ACTION_10000_BELLS = 33,
        ACTION_READ = 34,             // a letter
        ACTION_TOSS_LETTER = 35,
        ACTION_TAKE_PRESENT = 36,
        ACTION_WRITE_LETTER = 37,
        ACTION_REWRITE = 38,
        ACTION_CHANGE_ADDRESSEE = 39,
        ACTION_BURY_LETTER = 40,
        ACTION_QUIT = 41,
        ACTION_PLACE_ON_WALL = 42,    // (becomes ACTION_PUT_DOWN with m_IsOnWall)
        ACTION_NUM = 43
    };
    typedef void (BsMenuItem::*ActionFunc)();

    BsMenuItem(); // 0x001A02B4
    // 0x001A03E8 (deleting dtor)
    // 0x00774B98 (thunk 164)
    // 0x00774B00 (deleting thunk 164)
    // 0x00776F54 (thunk 40)
    // 0x00776EBC (deleting thunk 40)
    ~BsMenuItem() {} // 0x001A0480 slot 0x00
    oml::framework::Result Initialize(); // 0x0019F90C slot 0x0C
    oml::framework::Result Finalize(); // 0x0019FFEC slot 0x18
    oml::framework::Result Calc(); // 0x0019FCF8 slot 0x24
    oml::framework::Result Draw(); // 0x0019F884 slot 0x30
    void OnClose(); // 0x0019968C slot 0x44
    // the name of the item of the current slot
    void GetWord2C0(script::IWord* word, u32 index); // 0x0019EBBC slot 0x64

    // the callbacks of the DragIconControl (s_pInstance)
    static bool CanDrop(s32 src, s32 dst); // 0x00199C20
    static void OnDragStart(s32 index); // 0x0019B474

private:
    // a bag of bells out of the wallet into a free pocket slot
    void TakeBellsOut(u16 bagId); // 0x001995E0
    // the items of two slots are combined
    void CombineMoney(u32 src, u32 dst); // 0x001996A8
    void CombineFruits(u32 src, u32 dst); // 0x0019987C
    bool CanCombineFruits(u32 a, u32 b); // 0x00199CBC
    // the choices of the chosen icon are shown (by its slot)
    void ShowChoices(); // 0x00199EE0
    // an item was dropped on the player figure
    void DropOnFigure(); // 0x0019A04C
    // an item was dropped on another slot; the sound of it (0: a warning is shown instead)
    SeID DropItem(); // 0x0019A45C
    // a money bag dropped on the wallet; false: a warning is shown
    bool PutBellsIntoWallet(); // 0x0019AEF0
    // two letters change their places
    void SwapLetters(); // 0x0019B704
    // the choices of an item / of the wallet / of a letter / of the player figure
    bool BuildChoices(u32 slot); // 0x0019B840
    bool BuildWalletChoices(); // 0x0019C9F8
    bool BuildLetterChoices(u32 slot); // 0x0019D590
    bool BuildFigureChoices(); // 0x0019DAB8
    // furniture is put into the room
    void PlaceFurniture(const SvFgName* item); // 0x001A00DC

    // the actions (s_Actions)
    void Action_PutDown(); // 0x0019ADC0
    void Action_Plant(); // 0x0019AD34
    void Action_Bury(); // 0x0019A258
    void Action_Wear(); // 0x0019ACB0
    void Action_RemoveEquipment(); // 0x0019C854
    void Action_RemoveWetSuit(); // 0x0019E7F4
    void Action_RemoveHeadgear(); // 0x0019B39C
    void Action_RemoveAccessory(); // 0x0019C7B4
    void Action_RemoveSocks(); // 0x0019D3FC
    void Action_RemoveShoes(); // 0x0019D35C
    void Action_SpreadOnFloor(); // 0x0019E018
    void Action_HangOnWall(); // 0x0019C61C
    // (armlink removed the call: falls into PutBellsIntoWallet)
    void Action_PutAway(); // 0x0019AEEC
    void Action_Grab(); // 0x0019E620
    void Action_ShowOff(); // 0x0019A40C
    void Action_Release(); // 0x0019C940
    void Action_Eat(); // 0x00199B8C
    void Action_Wrap(); // 0x0019D49C
    void Action_Open(); // 0x0019EB1C
    void Action_OpenGift(); // 0x0019ED0C
    void Action_OpenPresent(); // 0x0019E348
    void Action_CheckSantaSack(); // 0x0019F1F8
    void Action_Time(); // 0x0019E894
    void Action_Stop(); // 0x0019E240
    void Action_TakeMedicine(); // 0x0019ED90
    void Action_WearMannequin(); // 0x0019F13C
    void Action_CheckBingoCard(); // 0x0019F1C8
    void Action_CheckRentalList(); // 0x0019F428
    void Action_CheckSignatures(); // 0x0019F710
    void Action_UseBingoCard(); // 0x0019E51C
    void Action_AllBells(); // 0x0019F0E4
    void Action_100Bells(); // 0x0019F0D8
    void Action_1000Bells(); // 0x0019F41C
    void Action_10000Bells(); // 0x0019F6F0
    void Action_Read(); // 0x0019D2C0
    void Action_TossLetter(); // 0x0019E5B0
    void Action_TakePresent(); // 0x0019F794
    void Action_WriteLetter(); // 0x0019E1B0
    void Action_Rewrite(); // 0x0019EC50
    void Action_ChangeAddressee(); // 0x0019F458
    void Action_BuryLetter(); // 0x0019F6FC
    void Action_Quit(); // 0x0019B380
    // the times of the timer (s_TimerActions)
    void Action_Timer3(); // 0x0019AC60
    void Action_Timer5(); // 0x0019AC88
    void Action_Timer10(); // 0x0019B330
    void Action_Timer15(); // 0x0019B358
    void Action_TimerCancel(); // 0x0019EF64

    // the states (names from the table)
    void State_ItemIn0(); // 0x0019B2B0 アイテムＩＮ
    void Trans_ItemIn0(); // 0x0019B32C
    void State_ItemIn1(); // 0x00199FD4 アイテムＩＮ
    void Trans_ItemIn1(); // 0x0019A02C
    void State_ItemIn2(); // 0x0019E264 アイテムＩＮ (with the letters)
    void Trans_ItemIn2(); // 0x0019E304
    void State_ItemOut(); // 0x0019AB50 アイテムＯＵＴ
    void Trans_ItemOut(); // 0x0019AC04
    void State_TempOut(); // 0x0019DE20 アイテム一時退避
    void Trans_TempOut(); // 0x0019DF4C
    void State_Main(); // 0x0019CC14 処理待ち
    void Trans_Main(); // 0x0019D2A0
    void State_SelectWait(); // 0x0019EE20 アイテム選択処理待ち
    void Trans_SelectWait(); // 0x0019EF5C
    void State_Wait(); // 0x00199B84 待機
    void Trans_Wait(); // 0x00199B88
    void State_PutWait(); // 0x0019C568 置く待ち
    void Trans_PutWait(); // 0x0019C618
    void State_PlantWait(); // 0x0019C4C4 植える待ち
    void Trans_PlantWait(); // 0x0019C614
    void State_BuryWait(); // 0x0019B01C 埋める待ち
    void Trans_BuryWait(); // 0x0019B2F8
    void State_BuryAnimWait(); // 0x0019EDF4 埋める待ち(anm)
    void Trans_BuryAnimWait(); // 0x0019EF58
    void State_ShowOffInit(); // 0x0019B204 みせびらかすinit
    void Trans_ShowOffInit(); // 0x0019B2FC
    void State_ShowOff(); // 0x0019B250 みせびらかす
    // (armlink placed it in front of BlackToBtn::Open, into which it falls)
    void Trans_ShowOff(); // 0x0018EF58 みせびらかす
    void State_ShowOffEnd(); // 0x0019AB9C みせびらかすend
    void Trans_ShowOffEnd(); // 0x0019AC5C
    void State_LookInit(); // 0x0019F23C みるinit
    void Trans_LookInit(); // 0x0019F3E4
    void State_Look(); // 0x0019F2D4 みる
    void Trans_Look(); // 0x0019F414
    void State_LookEnd(); // 0x0019EF80 みるend
    void Trans_LookEnd(); // 0x0019F0D0
    void State_EatWait(); // 0x0019AAD8 たべる待ち
    void Trans_EatWait(); // 0x0019AC00
    void State_ItemIcon(); // 0x0019DDE8 アイテムアイコン
    void Trans_ItemIcon(); // 0x0019DF48
    void State_MenuWait(); // 0x0019E2BC メニューウェイト
    void Trans_MenuWait(); // 0x0019E344
    void State_ChildMenuEnd(); // 0x0019F38C 子メニュー終了
    void Trans_ChildMenuEnd(); // 0x0019F418
    void State_IconChangeWait(); // 0x0019EF28 icon change wait
    void Trans_IconChangeWait(); // 0x0019EF60
    void State_Warning(); // 0x0019DE58 警告表示
    void Trans_Warning(); // 0x0019DF88
    void State_OpenLetter(); // 0x0019CBCC open letter
    void Trans_OpenLetter(); // 0x0019D268
    void State_CloseLetter(); // 0x0019DDA0 close letter
    void Trans_CloseLetter(); // 0x0019DF14
    void State_AddresseeInit(); // 0x0019F484 letter 宛先 init
    void Trans_AddresseeInit(); // 0x0019F684
    void State_AddresseeWait(); // 0x0019F4FC letter 宛先終了待ち
    void Trans_AddresseeWait(); // 0x0019F6EC
    void State_ChildMenuShowWait(); // 0x0019EC1C 子メニュー表示待ち
    void Trans_ChildMenuShowWait(); // 0x0019EC4C
    void State_TimerSelectWait(); // 0x0019F008 タイマー時間選択待ち
    void Trans_TimerSelectWait(); // 0x0019F0D4

    static const Info s_StateInfos[30]; // 0x0084B628

public:
    static BsMenuItem* s_pInstance; // 0x009509EC
    static ActionFunc s_Actions[ACTION_NUM]; // 0x009509FC
    static ActionFunc s_TimerActions[5]; // 0x00950B54

    bool (*m_pWaitFunc)();                     // 0x00C8 the menu that is opened from here is done (false)
    s32 m_Slot;                                // 0x00CC the chosen slot
    s32 m_DropSlot;                            // 0x00D0 the slot it was dropped on
    s32 m_HoverSlot;                           // 0x00D4 the slot whose name is shown
    s32 m_PlaceHandle;                         // 0x00D8 the request of fgobj (put down, plant, bury)
    s32 m_Message;                             // 0x00DC the warning (SYS_Error)
    script::ChoiceStandardItem m_Choice;       // 0x00E0
    script::ChoiceStandardItem m_TimerChoice;  // 0x0D44
    ItemSelectNameWindow m_NameWindow;         // 0x19A8
    bool m_IsShowOff;                          // 0x1E98 m_pShowOff is shown
    bool m_IsAddressWindowShown;               // 0x1E99
    bool m_IsChangeAddressee;                  // 0x1E9A (else a new letter)
    bool m_IsOut;                              // 0x1E9B the window is out
    bool m_IsOnWall;                           // 0x1E9C (ACTION_PLACE_ON_WALL)
    bool m_IsFromLetter;                       // 0x1E9D the item to bury is the paper of a letter
    bool m_IsLetterFull;                       // 0x1E9E (Write a Letter while the mailbox is full)
    u8 m_HandMode;                             // 0x1E9F the saved BsMenuMgr::m_HandMode
    bool m_IsWithLetters;                      // 0x1EA0 the window comes in with the letters
    u8 _unknown0x1EA1[3];                      // 0x1EA1
    nn::math::VEC3 m_ReleasePosition;          // 0x1EA4 (where a fish is released)
    s32 m_BuryX;                               // 0x1EB0 the unit of a hole around the player
    s32 m_BuryZ;                               // 0x1EB4
    u16 m_DisabledSlots;                       // 0x1EB8
    SvFgName m_UsedItem;                       // 0x1EBA what is left of an eaten item
    ItemDragWindow m_ItemWindow;               // 0x1EC0
    LetterDragItemWindow* m_pLetterWindow;     // 0xA328
    BlackToBtn* m_pShowOff;                    // 0xA32C
    AddressSelectWindow* m_pAddressWindow;     // 0xA330
    u8 m_InitStep;                             // 0xA334
};
ASSERT_OFFSET(BsMenuItem, m_pWaitFunc, 0xC8);
ASSERT_OFFSET(BsMenuItem, m_Choice, 0xE0);
ASSERT_OFFSET(BsMenuItem, m_TimerChoice, 0xD44);
ASSERT_OFFSET(BsMenuItem, m_NameWindow, 0x19A8);
ASSERT_OFFSET(BsMenuItem, m_IsShowOff, 0x1E98);
ASSERT_OFFSET(BsMenuItem, m_ReleasePosition, 0x1EA4);
ASSERT_OFFSET(BsMenuItem, m_UsedItem, 0x1EBA);
ASSERT_OFFSET(BsMenuItem, m_ItemWindow, 0x1EC0);
ASSERT_OFFSET(BsMenuItem, m_InitStep, 0xA334);
ASSERT_SIZE(BsMenuItem, 0xA338);
