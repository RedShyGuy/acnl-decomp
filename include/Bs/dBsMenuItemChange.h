#pragma once

#include "decomp.h"
#include "Item/dItemDragWindow.h"
#include "Item/dItemLetterLayout.h"
#include "Item/dItemSelectNameWindow.h"
#include "nn/math/math_Vector3.h"
#include "Other/dComButton1Lyt.h"
#include "Other/dMenuBase.h"
#include "script/dChoiceStandardItem.h"
#include "script/dITalkRecept.h"
#include "state/dMode.h"

// The pockets when the player gets an item that does not fit (BsMenuMgr::s_Item): a slot is chosen and the item there is
// swapped (put down), planted, buried, released (insects, fish, snowflakes) to make room (the menu kinds 73/74 cancel a pending place
// request of the game first); the new item takes the slot. The choices are like those of BsMenuItem. Class name from the
// RTTI, the state names from the table, all other names are ours.
// RTTI 16BsMenuItemChange @ 0x008CC1EC
// vtable 0x008F24BC (vptr 0x008F24C4), offset_to_top 0, 25 entries
// vtable 0x008F2528 (vptr 0x008F2530), offset_to_top -40, 63 entries
// vtable 0x008F262C (vptr 0x008F2634), offset_to_top -164, 3 entries
class BsMenuItemChange : public ::MenuBase, public ::script::ITalkRecept, public ::state::Mode<BsMenuItemChange>
{
public:
    // the actions of the choices (the data of the choices; index into s_Actions)
    enum Action
    {
        ACTION_SWAP = 0,      // "Swap": the old item is put down
        ACTION_PLANT = 1,
        ACTION_BURY = 2,
        ACTION_RELEASE = 3,   // "Release" / "Toss"
        ACTION_DISCARD = 4,   // the old item is gone (not among the choices)
        ACTION_QUIT = 5,      // "Cancel"
        ACTION_NUM = 6,
    };
    typedef void (BsMenuItemChange::*ActionFunc)();
    static const u32 SLOT_NUM = 16;

    BsMenuItemChange(); // 0x002AFEF4 (name after the RTTI)
    // 0x002B002C (deleting dtor)
    // 0x007776AC (deleting thunk 40)
    // 0x007776C0 (thunk 40)
    // 0x002B002C (deleting dtor)
    // 0x00774C88 (thunk 164)
    // 0x00774C74 (deleting thunk 164)
    ~BsMenuItemChange() // 0x002B003C slot 0x00
    {
        // (only the members are destroyed)
    }
    oml::framework::Result Initialize(); // 0x002AF794 slot 0x0C
    oml::framework::Result Finalize(); // 0x002AFC70 slot 0x18
    oml::framework::Result Calc(); // 0x002AFA78 slot 0x24
    oml::framework::Result Draw(); // 0x002AF758 slot 0x30

private:
    // the new item takes the chosen slot (BsMenuMgr::s_Result 1)
    void PutNewItem(); // 0x002AE840
    // the choices for the item of slot (always true)
    bool BuildChoices(u32 slot); // 0x002AE964
    // the slots whose item cannot be given up are disabled
    void SetupDisabledSlots(); // 0x002AFCC4

    // the actions (s_Actions)
    void Action_Swap(); // 0x002AEF14
    void Action_Plant(); // 0x002AEEA8
    void Action_Bury(); // 0x002AEE18
    void Action_Release(); // 0x002AF4B4
    void Action_Discard(); // 0x002AF61C
    void Action_Quit(); // 0x002AF188

    // the states (names from the table)
    void State_In(); // 0x002AEE50 In
    void Trans_In(); // 0x002AEE80 In
    void State_Out(); // 0x002AF0C4 Out
    void Trans_Out(); // 0x002AF15C Out
    void State_ButtonIn(); // 0x002AE8B0 Btn In
    void Trans_ButtonIn(); // 0x002AE8E4 Btn In
    void State_ButtonOut(); // 0x002AE8F0 Btn Out
    void Trans_ButtonOut(); // 0x002AE924 Btn Out
    void State_Wait(); // 0x002AF1A4 Wait
    void Trans_Wait(); // 0x002AF454 Wait
    void State_SelectWait(); // 0x002AF6E0 select Wait
    void Trans_SelectWait(); // 0x002AF754 select Wait
    void State_ThrowWait(); // 0x002AF100 throw wait
    void Trans_ThrowWait(); // 0x002AF184 throw wait
    void State_PlantWait(); // 0x002AF048 plant wait
    void Trans_PlantWait(); // 0x002AF158 plant wait
    void State_Warning(); // 0x002AF570 warning
    void Trans_Warning(); // 0x002AF5B8 warning
    void State_Idle(); // 0x002AE8A8 idle
    void Trans_Idle(); // 0x002AE8AC idle

    static const Info s_StateInfos[10]; // 0x0084B8DC
    static ActionFunc s_Actions[ACTION_NUM]; // 0x00950B7C

public:
    s32 m_Slot;                                // 0x00C8 the chosen slot (-1: none)
    s32 m_NameIndex;                           // 0x00CC
    s32 m_PlaceHandle;                         // 0x00D0 the request to put the old item down (fgobj)
    s32 m_Message;                             // 0x00D4 the warning (a message of BsSvMgr::s_ErrorFile)
    s32 m_PlantHandle;                         // 0x00D8
    bool m_CanRelease;                         // 0x00DC there is water for a fish
    u8 _paddingDD[3];                          // 0x00DD
    nn::math::VEC3 m_ReleasePosition;          // 0x00E0
    u16 m_DisabledMask;                        // 0x00EC
    u8 m_Unknown0xEE;                          // 0x00EE (only cleared)
    u8 _paddingEF;                             // 0x00EF
    s32 m_Unknown0xF0;                         // 0x00F0 (only set to -1)
    ItemDragWindow m_ItemWindow;               // 0x00F4
    ItemSelectNameWindow m_NameWindow;         // 0x855C
    script::ChoiceStandardItem m_Choice;       // 0x8A4C
    ComButton1Lyt m_Button;                    // 0x96B0 quit
    ItemLetterLayout m_LetterLayout;           // 0xA078
    bool m_IsDecided;                          // 0xA1C4 the icons and the button take no input
    u32 m_WindowKind;                          // 0xA1C8 the kind of ItemDragWindow (6, 7 on the island)
};
ASSERT_OFFSET(BsMenuItemChange, m_Slot, 0xC8);
ASSERT_OFFSET(BsMenuItemChange, m_ReleasePosition, 0xE0);
ASSERT_OFFSET(BsMenuItemChange, m_DisabledMask, 0xEC);
ASSERT_OFFSET(BsMenuItemChange, m_ItemWindow, 0xF4);
ASSERT_OFFSET(BsMenuItemChange, m_NameWindow, 0x855C);
ASSERT_OFFSET(BsMenuItemChange, m_Choice, 0x8A4C);
ASSERT_OFFSET(BsMenuItemChange, m_Button, 0x96B0);
ASSERT_OFFSET(BsMenuItemChange, m_LetterLayout, 0xA078);
ASSERT_OFFSET(BsMenuItemChange, m_IsDecided, 0xA1C4);
ASSERT_SIZE(BsMenuItemChange, 0xA1CC);
