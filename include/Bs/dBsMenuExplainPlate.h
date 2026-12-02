#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "Other/dComButton1Lyt.h"
#include "Other/dExplainPlate.h"
#include "Other/dExplainPlateBase.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "script/dITalkRecept.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

class SvFgName;
namespace nw {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw

// (game code; names after the addresses) the number of the entries of the plate list of the current room (-1: none;
// the object 0x0094E77C) and the item of an entry
s32 Func2C4AA4(); // 0x002C4AA4
SvFgName Func2C4B10(s32 index); // 0x002C4B10

// The explanation plates of the museum (Layout/plate/plate.arc; MENU_EXPLAIN_PLATE_FISH / _INSECT): the fish or insects
// of the current room on plates of three rows (three items per row, the middle row has buttons), scrolled by a row with
// the side buttons; a chosen plate tells the explanation of the item (SYS_Museum_Insect / _Fish / _Diving) with its
// donor and the date of the donation (NPC_Obj_Common). Class name from the RTTI, the state names from the table, all
// other names are ours.
// RTTI 18BsMenuExplainPlate @ 0x008CC74C
// vtable 0x008F40D8 (vptr 0x008F40E0), offset_to_top 0, 26 entries
// vtable 0x008F4148 (vptr 0x008F4150), offset_to_top -40, 63 entries
// vtable 0x008F424C (vptr 0x008F4254), offset_to_top -164, 3 entries
class BsMenuExplainPlate : public ::MenuBase, public ::script::ITalkRecept, public ::state::Mode<BsMenuExplainPlate>
{
public:
    static const s32 PLATE_NUM = 9;
    static const s32 ROW_NUM = 3;

    BsMenuExplainPlate(); // 0x002D9E98 (name after the RTTI)
    // 0x002DA05C (deleting dtor)
    virtual ~BsMenuExplainPlate(); // 0x002DA06C slot 0x00
    oml::framework::Result Initialize() override; // 0x002D96C8 slot 0x0C
    oml::framework::Result Finalize() override; // 0x002D9E30 slot 0x18
    oml::framework::Result Calc() override; // 0x002D9D84 slot 0x24
    oml::framework::Result Draw() override; // 0x002D9630 slot 0x30
    // the explanation of the item after its first page (the donor and the date)
    void OnPageEnd(u8 value) override; // 0x002D7824 slot 0x64

private:
    // the plates follow the panes N_pos_nn and the scrolled base
    void UpdatePlatePositions(); // 0x002D7764
    // the items from m_Scroll on the plates
    void UpdatePlates(); // 0x002D80A0
    // the side buttons (B_btnL_00 / B_btnR_00)
    void SetupScrollButtons(); // 0x002D8348

    // the states (names from the table)
    void State_In(); // 0x002D84F8 In
    void Trans_In(); // 0x002D8614 In
    void State_Neutral(); // 0x002D7978 Neutral
    void Trans_Neutral(); // 0x002D809C Neutral
    void State_Out(); // 0x002D87BC Out
    void Trans_Out(); // 0x002D8950 Out
    void State_ScrollLeft(); // 0x002D8A70 ScrollLeft
    void Trans_ScrollLeft(); // 0x002D8BA8 ScrollLeft
    void State_ScrollRight(); // 0x002D8C20 ScrollRight
    void Trans_ScrollRight(); // 0x002D8D64 ScrollRight
    void State_ButtonLeftIn(); // 0x002D8E98 ButtonLeftIn
    void Trans_ButtonLeftIn(); // 0x002D8F1C ButtonLeftIn
    void State_ButtonRightIn(); // 0x002D9030 ButtonRightIn
    void Trans_ButtonRightIn(); // 0x002D9120 ButtonRightIn
    void State_ButtonLeftOut(); // 0x002D8F9C ButtonLeftOut
    void Trans_ButtonLeftOut(); // 0x002D90B4 ButtonLeftOut
    void State_ButtonRightOut(); // 0x002D91A0 ButtonRightOut
    void Trans_ButtonRightOut(); // 0x002D9234 ButtonRightOut
    void State_ButtonLeftInRightOut(); // 0x002D92A0 ButtonLeftInRightOut
    void Trans_ButtonLeftInRightOut(); // 0x002D9470 ButtonLeftInRightOut
    void State_ButtonRightInLeftOut(); // 0x002D9388 ButtonRightInLeftOut
    void Trans_ButtonRightInLeftOut(); // 0x002D9550 ButtonRightInLeftOut
    void State_Explain(); // 0x002D78E4 Explain
    void Trans_Explain(); // 0x002D7DF8 Explain
    void State_CommonButtonIn(); // 0x002D8DDC CommonButtonIn
    void Trans_CommonButtonIn(); // 0x002D8E40 CommonButtonIn
    void State_CommonButtonOut(); // 0x002D8E4C CommonButtonOut
    void Trans_CommonButtonOut(); // 0x002D8E8C CommonButtonOut
    void State_Idle(); // 0x002D781C Idle
    void Trans_Idle(); // 0x002D7820 Idle

    static const Info s_StateInfos[15]; // 0x0084B26C

public:
    ssys::ma::lyt::ArcResAccReader m_Reader;                // 0x00C8 Layout/plate/plate.arc
    ssys::ma::lyt::ArcResAccReader m_IconReader;            // 0x0310 Layout/ItemWin/item_icon_tex.arc
    ::Layout m_BaseLayout;                                  // 0x0558 plt_base
    ssys::ma::lyt::Animation m_BaseInAnim;                  // 0x06A4 plt_base_in
    ssys::ma::lyt::Animation m_BaseOutAnim;                 // 0x06CC plt_base_out
    ssys::ma::lyt::Animation m_ScrollRightAnim;             // 0x06F4 plt_base_scrlR (ScrollLeft)
    ssys::ma::lyt::Animation m_ScrollLeftAnim;              // 0x071C plt_base_scrlL (ScrollRight)
    ssys::ma::lyt::Animation m_LoopAnim;                    // 0x0744 plt_base_loop (G_wave_00, G_grs_00)
    ::Layout m_ShadowLayout;                                // 0x076C plt_sh
    ssys::ma::lyt::Animation m_ShadowInAnim;                // 0x08B8 plt_sh_in
    ssys::ma::lyt::Animation m_ShadowOutAnim;               // 0x08E0 plt_sh_out
    ::Layout m_SideLayout;                                  // 0x0908 plt_side_btn
    ssys::ma::lyt::Animation m_SideInAnim;                  // 0x0A54 plt_side_btn_in
    ssys::ma::lyt::Animation m_SideOutAnim;                 // 0x0A7C plt_side_btn_out
    nw::lyt::Pane* m_pPositions[PLATE_NUM];                 // 0x0AA4 N_pos_nn
    nw::lyt::Pane* m_pLeftButtonPane;                       // 0x0AC8 N_btnL_00
    nw::lyt::Pane* m_pRightButtonPane;                      // 0x0ACC N_btnR_00
    u32 m_ItemNum;                                          // 0x0AD0 the items of the list (without the empty ones)
    s32 m_Scroll;                                           // 0x0AD4 the first shown item, by rows of three
    s32 m_SelectedIndex;                                    // 0x0AD8 the index of the chosen item in the list
    u8 m_ItemKind;                                          // 0x0ADC the kind of the chosen item (item::Kind)
    s32 m_ItemIndex;                                        // 0x0AE0 its index (item::GetIndex)
    bool m_IsFish;                                          // 0x0AE4 the fish panes (MENU_EXPLAIN_PLATE_FISH)
    bool m_IsHandCursorDisabled;                            // 0x0AE5 the explanation disabled the hand cursor
    ExplainPlateBase* m_pPlates[PLATE_NUM];                 // 0x0AE8 the plates by position (the middle row has buttons)
    ExplainPlateBase m_Plates[6];                           // 0x0B0C the top and the bottom row
    ExplainPlate m_ButtonPlates[ROW_NUM];                   // 0x17B4 the middle row
    ButtonActionNode m_ScrollButtons[2];                    // 0x2354 B_btnL_00 / B_btnR_00
    ButtonActionControl m_ScrollControl;                    // 0x2514
    ComButton1Lyt m_Button;                                 // 0x25F8 the close button
};
ASSERT_OFFSET(BsMenuExplainPlate, m_Reader, 0xC8);
ASSERT_OFFSET(BsMenuExplainPlate, m_BaseLayout, 0x558);
ASSERT_OFFSET(BsMenuExplainPlate, m_LoopAnim, 0x744);
ASSERT_OFFSET(BsMenuExplainPlate, m_ShadowLayout, 0x76C);
ASSERT_OFFSET(BsMenuExplainPlate, m_SideLayout, 0x908);
ASSERT_OFFSET(BsMenuExplainPlate, m_pPositions, 0xAA4);
ASSERT_OFFSET(BsMenuExplainPlate, m_ItemNum, 0xAD0);
ASSERT_OFFSET(BsMenuExplainPlate, m_ItemKind, 0xADC);
ASSERT_OFFSET(BsMenuExplainPlate, m_IsFish, 0xAE4);
ASSERT_OFFSET(BsMenuExplainPlate, m_pPlates, 0xAE8);
ASSERT_OFFSET(BsMenuExplainPlate, m_Plates, 0xB0C);
ASSERT_OFFSET(BsMenuExplainPlate, m_ButtonPlates, 0x17B4);
ASSERT_OFFSET(BsMenuExplainPlate, m_ScrollButtons, 0x2354);
ASSERT_OFFSET(BsMenuExplainPlate, m_ScrollControl, 0x2514);
ASSERT_OFFSET(BsMenuExplainPlate, m_Button, 0x25F8);
ASSERT_SIZE(BsMenuExplainPlate, 0x2FC0);
