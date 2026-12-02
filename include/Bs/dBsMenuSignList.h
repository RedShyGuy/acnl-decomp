#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "script/dRenderGarden.h"
#include "script/dRenderRubySet.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The list of the signatures of a petition (Layout/event/event.arc, event_sign): the names of up to six villagers with
// a pen each and the title, either of the petition of a villager (menu kind 109, STR_Q12_Signature_<personality>) or
// of the petition for the live venue. Class name from the RTTI, the state names from the table, all other names are
// ours.
// RTTI 14BsMenuSignList @ 0x008CBC18
// vtable 0x008F0008 (vptr 0x008F0010), offset_to_top 0, 25 entries
// vtable 0x008F0074 (vptr 0x008F007C), offset_to_top -40, 3 entries
class BsMenuSignList : public ::MenuBase, public ::state::Mode<BsMenuSignList>
{
public:
    static const s32 NAME_NUM = 6;

    BsMenuSignList(); // 0x00260AD8
    ~BsMenuSignList() override; // 0x00260BEC slot 0x00
    // 0x00260B78 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x00260748 slot 0x0C
    oml::framework::Result Finalize() override; // 0x00260A84 slot 0x18
    oml::framework::Result Calc() override; // 0x002609F4 slot 0x24
    oml::framework::Result Draw() override; // 0x00260728 slot 0x30

    // the menu goes out / it is open
    void RequestClose(); // 0x0025FB28
    static bool IsOpen(); // 0x00260AC0

private:
    // the pens of the first num names are shown
    void SetPensVisible(s32 num); // 0x0025FC48
    // the title of the petition of a villager (kind: the personality)
    void SetVillagerTitle(u32 kind, u32 index); // 0x0025FCFC
    // the names and the title of the petition of a villager / of the live venue
    void SetupVillagerPetition(); // 0x0025FF2C
    void SetupLiveVenuePetition(); // 0x00260098

    // the states (names from the table)
    void State_In(); // 0x00260324 In
    void Trans_In(); // 0x00260498 In
    void State_Neutral(); // 0x0026031C Neutral
    void Trans_Neutral(); // 0x00260320 Neutral
    void State_Out(); // 0x00260534 Out
    void Trans_Out(); // 0x002606B8 Out
    void State_Idle(); // 0x0025FC40 Idle
    void Trans_Idle(); // 0x0025FC44 Idle

    static const Info s_StateInfos[4]; // 0x00854624
    // the personalities of the villagers in the names of the message files
    static const char* const s_PersonalityCodes[8]; // 0x00882170

public:
    static BsMenuSignList* s_pInstance; // 0x00951060

    ssys::ma::lyt::ArcResAccReader m_Reader;        // 0x04C Layout/event/event.arc
    ::Layout m_Layout;                              // 0x294 event_sign
    ssys::ma::lyt::Animation m_InAnim;              // 0x3E0 event_list_in
    ssys::ma::lyt::Animation m_OutAnim;             // 0x408 event_list_out
    script::RenderGardenName m_Names[NAME_NUM];     // 0x430 T_sgn_NN
    script::RenderRubySet m_Title;                  // 0x8C8 T_title_00 (with RT_title_00 in Japan)
};
ASSERT_OFFSET(BsMenuSignList, m_Reader, 0x4C);
ASSERT_OFFSET(BsMenuSignList, m_Layout, 0x294);
ASSERT_OFFSET(BsMenuSignList, m_Names, 0x430);
ASSERT_OFFSET(BsMenuSignList, m_Title, 0x8C8);
