#pragma once

#include "decomp.h"
#include "Other/dBingoMassCenter.h"
#include "Other/dBingoMassNormal.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The bingo card (Layout/event/event.arc, event_bng_base / event_bng_scrn): 5 x 5 fields with the numbers of the card of
// the player; the field of the drawn number can be punched (the center is free and punched first), then the lines are
// counted. Menu kind 104 on the lower screen, 105 (MENU_BINGO_CARD_1) on the upper screen. Class name from the RTTI, the
// state names from the table, all other names are ours.
// RTTI 15BsMenuBingoCard @ 0x008CBF28
// vtable 0x008F13B8 (vptr 0x008F13C0), offset_to_top 0, 25 entries
// vtable 0x008F1424 (vptr 0x008F142C), offset_to_top -40, 3 entries
class BsMenuBingoCard : public ::MenuBase, public ::state::Mode<BsMenuBingoCard>
{
public:
    // the fields: 5 x 5, by rows
    static const s32 MASS_NUM = 25;
    static const s32 LINE_LENGTH = 5;
    static const s32 CENTER = 12;
    // m_ActiveMass: none
    static const s32 NO_MASS = MASS_NUM;

    BsMenuBingoCard(); // 0x002880C4
    // 0x002881F8 (deleting dtor)
    // 0x007775F0 (thunk)
    // 0x007775DC (deleting thunk)
    ~BsMenuBingoCard() // 0x00288208 slot 0x00
    {
        // (only the members are destroyed)
    }
    // 0x002881F8 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize(); // 0x00287AF4 slot 0x0C
    oml::framework::Result Finalize(); // 0x00288050 slot 0x18
    oml::framework::Result Calc(); // 0x00287F20 slot 0x24
    oml::framework::Result Draw(); // 0x00287A30 slot 0x30

    // the menu goes out / it is open
    void RequestClose(); // 0x00286C24
    static bool IsOpen(); // 0x002880AC

private:
    // the buttons of the fields (one field at a time while its button is chosen); the field of the drawn number is
    // punched when chosen
    void UpdateMasses(); // 0x002868C8
    // the layouts of the fields follow their panes N_pos_NN of the card
    void UpdateMassPositions(); // 0x00286A6C
    // the lines with four punched fields
    s32 CountReaches(); // 0x00286B14
    // the lines with five punched fields; their fields start the loop animation
    s32 CountBingos(); // 0x00286C48

    // the states (names from the table)
    void State_In(); // 0x00287494 In
    void Trans_In(); // 0x002875B8 In
    void State_WaitDecideNumber(); // 0x00287948 WaitDecideNumber
    void Trans_WaitDecideNumber(); // 0x00287A2C WaitDecideNumber
    void State_PushHole(); // 0x002873F0 PushHole
    void Trans_PushHole(); // 0x00287570 PushHole
    void State_PushHoleCenter(); // 0x002878E8 PushHoleCenter
    void Trans_PushHoleCenter(); // 0x0028791C PushHoleCenter
    void State_Out(); // 0x0028772C Out
    void Trans_Out(); // 0x00287804 Out
    void State_Bingo(); // 0x002872E4 Bingo
    void Trans_Bingo(); // 0x00287348 Bingo
    void State_Idle(); // 0x00286C40 Idle
    void Trans_Idle(); // 0x00286C44 Idle

    static const Info s_StateInfos[7]; // 0x00849228

public:
    // the index of the drawn number on the card (12: the center)
    static u32 s_DrawnIndex; // 0x0095071C
    static BsMenuBingoCard* s_pInstance; // 0x00950720

    ssys::ma::lyt::ArcResAccReader m_Reader;          // 0x004C Layout/event/event.arc
    ::Layout m_BaseLayout;                            // 0x0294 event_bng_base
    ssys::ma::lyt::Animation m_BaseInAnim;            // 0x03E0
    ssys::ma::lyt::Animation m_BaseOutAnim;           // 0x0408
    ssys::ma::lyt::Animation m_BaseLoopAnim;          // 0x0430 (bingo)
    ::Layout m_ScreenLayout;                          // 0x0458 event_bng_scrn
    ssys::ma::lyt::Animation m_ScreenInAnim;          // 0x05A4
    ssys::ma::lyt::Animation m_ScreenOutAnim;         // 0x05CC
    ssys::ma::lyt::Animation m_ScreenLoopAnim;        // 0x05F4 (bingo)
    BingoMassBase* m_Masses[MASS_NUM];                // 0x061C
    BingoMassNormal m_Normals[MASS_NUM - 1];          // 0x0680
    BingoMassCenter m_Center;                         // 0x7E20
    nw::lyt::Pane* m_pPositionPanes[MASS_NUM];        // 0x831C N_pos_NN
    s32 m_ActiveMass;                                 // 0x8380 the field whose button is chosen (NO_MASS: none)
    u32 m_Unknown0x8384;                              // 0x8384 (only cleared)
    s32 m_ReachNum;                                   // 0x8388
};
ASSERT_OFFSET(BsMenuBingoCard, m_Reader, 0x4C);
ASSERT_OFFSET(BsMenuBingoCard, m_BaseLayout, 0x294);
ASSERT_OFFSET(BsMenuBingoCard, m_ScreenLayout, 0x458);
ASSERT_OFFSET(BsMenuBingoCard, m_Masses, 0x61C);
ASSERT_OFFSET(BsMenuBingoCard, m_Normals, 0x680);
ASSERT_OFFSET(BsMenuBingoCard, m_Center, 0x7E20);
ASSERT_OFFSET(BsMenuBingoCard, m_pPositionPanes, 0x831C);
ASSERT_SIZE(BsMenuBingoCard, 0x838C);
