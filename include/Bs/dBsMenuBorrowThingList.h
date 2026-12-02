#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "script/dRenderGarden.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The list of the Scavenger Tour (Layout/event/event.arc, event_list): the title and the items the player has to find,
// each checked when it is in the pockets. Class name from the RTTI, the state names from the table, all other names are
// ours.
// RTTI 21BsMenuBorrowThingList @ 0x008CCC80
// vtable 0x008F6044 (vptr 0x008F604C), offset_to_top 0, 25 entries
// vtable 0x008F60B0 (vptr 0x008F60B8), offset_to_top -40, 3 entries
class BsMenuBorrowThingList : public ::MenuBase, public ::state::Mode<BsMenuBorrowThingList>
{
public:
    static const s32 ROW_NUM = 6;
    // the items of the tour (the list has rows for six)
    static const s32 ITEM_NUM = 3;

    BsMenuBorrowThingList(); // 0x003267B8
    ~BsMenuBorrowThingList() override; // 0x003268D4 slot 0x00
    // 0x00326858 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x003262DC slot 0x0C
    oml::framework::Result Finalize() override; // 0x003265AC slot 0x18
    oml::framework::Result Calc() override; // 0x0032651C slot 0x24
    oml::framework::Result Draw() override; // 0x003262BC slot 0x30

    // the menu goes out / it is open
    void RequestClose(); // 0x00325C90
    static bool IsOpen(); // 0x003267A0

private:
    // the title and the names of the items
    void SetupTexts(); // 0x003265DC

    // the states (names from the table)
    void State_In(); // 0x00325DB8 In
    void Trans_In(); // 0x00325F2C In
    void State_Neutral(); // 0x00325DB0 Neutral
    void Trans_Neutral(); // 0x00325DB4 Neutral
    void State_Out(); // 0x003260C8 Out
    void Trans_Out(); // 0x0032624C Out
    void State_Idle(); // 0x00325DA8 Idle
    void Trans_Idle(); // 0x00325DAC Idle

    static const Info s_StateInfos[4]; // 0x008497EC

public:
    static BsMenuBorrowThingList* s_pInstance; // 0x00950724
    static const char* s_ItemTextBoxes[ROW_NUM]; // 0x00950728
    static const char* s_CheckGroups[ITEM_NUM]; // 0x00950740

    ::Layout m_Layout;                              // 0x04C event_list
    ssys::ma::lyt::ArcResAccReader m_Reader;        // 0x198 Layout/event/event.arc
    ssys::ma::lyt::Animation m_InAnim;              // 0x3E0 event_list_in
    ssys::ma::lyt::Animation m_OutAnim;             // 0x408 event_list_out
    ssys::ma::lyt::Animation m_CheckAnim;           // 0x430 event_list_change (frame 1: found)
    script::RenderGarden m_Title;                   // 0x458 T_title_00
    script::RenderGardenItem m_Items[ROW_NUM];      // 0x51C T_itm_NN
};
ASSERT_OFFSET(BsMenuBorrowThingList, m_Layout, 0x4C);
ASSERT_OFFSET(BsMenuBorrowThingList, m_Reader, 0x198);
ASSERT_OFFSET(BsMenuBorrowThingList, m_Title, 0x458);
ASSERT_OFFSET(BsMenuBorrowThingList, m_Items, 0x51C);
ASSERT_SIZE(BsMenuBorrowThingList, 0x9B4);
