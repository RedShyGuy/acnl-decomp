#pragma once

#include "decomp.h"
#include "lyt/dTourList.h"
#include "Other/dComButton2Lyt.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "script/dRenderGarden.h"
#include "script/dRenderRubySet.h"
#include "script/dWordFix.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

namespace lyt {
// (the tours of the game code, not decompiled; names are ours) the difficulty (stars) / the minutes of a tour (0: the
// default time "5-8 mins.")
u32 Func76FCEC(void* manager, u32 index); // 0x0076FCEC
u32 Func76FDD0(void* manager, u32 index); // 0x0076FDD0
} // namespace lyt

// The choice of a tour of the island (Layout/TourList/tour_list.arc): the list of the tours on the lower screen (lyt::
// TourList), the name, description (SYS_Tour_Promotion), difficulty stars and time of the selected tour on the upper
// screen (tour_list_T). Confirm puts the tour into BsMenuMgr::s_Unknown950D48 and s_Result 1. Class name from the RTTI,
// the state names from the table, all other names are ours.
// RTTI 16BsMenuTourSelect @ 0x008CC294
// vtable 0x008F281C (vptr 0x008F2824), offset_to_top 0, 25 entries
// vtable 0x008F2888 (vptr 0x008F2890), offset_to_top -40, 3 entries
class BsMenuTourSelect : public ::MenuBase, public ::state::Mode<BsMenuTourSelect>
{
public:
    // the difficulty stars P_star_01/02
    static const u32 STAR_NUM = 2;

    BsMenuTourSelect(); // 0x002B6148 (name after the RTTI)
    // 0x002B6420 (deleting dtor)
    // 0x00777750 (thunk)
    // 0x0077773C (deleting thunk)
    ~BsMenuTourSelect() // 0x002B6430 slot 0x00
    {
        // (only the members are destroyed)
    }
    // 0x002B6420 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize(); // 0x002B5970 slot 0x0C
    oml::framework::Result Finalize(); // 0x002B60BC slot 0x18
    oml::framework::Result Calc(); // 0x002B5EA4 slot 0x24
    oml::framework::Result Draw(); // 0x002B5928 slot 0x30

private:
    // the texts of the selected tour on the upper screen (isWindowIn: the stars are opaque, else the fade shows them)
    void SetupDescription(bool isWindowIn); // 0x002B5190
    // the animations of both layouts
    void InitializeAnimations(); // 0x002B5514

    // the states (names from the table)
    void State_In(); // 0x002B4FAC 入場処理
    void Trans_In(); // 0x002B5014 入場処理
    void State_ButtonIn(); // 0x002B5680 ボタン入場処理
    void Trans_ButtonIn(); // 0x002B571C ボタン入場処理
    void State_ButtonOut(); // 0x002B579C ボタン退場処理
    void Trans_ButtonOut(); // 0x002B5828 ボタン退場処理
    void State_Out(); // 0x002B5074 退場処理
    void Trans_Out(); // 0x002B5118 退場処理
    void State_Wait(); // 0x002B5430 待機処理
    void Trans_Wait(); // 0x002B5510 待機処理
    void State_WindowIn(); // 0x002B56C4 ウィンドウ入場
    void Trans_WindowIn(); // 0x002B5744 ウィンドウ入場
    void State_DescriptionOut(); // 0x002B5898 説明文退場処理
    void Trans_DescriptionOut(); // 0x002B58F0 説明文退場処理
    void State_DescriptionIn(); // 0x002B57D0 説明文入場処理
    void Trans_DescriptionIn(); // 0x002B5854 説明文入場処理
    void State_None(); // 0x002B542C 無処理
    void Trans_None(); // 0x002B550C 無処理

    static const Info s_StateInfos[9]; // 0x00854AEC

public:
    ssys::ma::lyt::ArcResAccReader m_Reader;        // 0x004C Layout/TourList/tour_list.arc
    ::Layout m_Layout;                              // 0x0294 tour_list (lower screen)
    ::Layout m_TopLayout;                           // 0x03E0 tour_list_T (upper screen)
    ssys::ma::lyt::Animation m_InAnim;              // 0x052C tour_list_in
    ssys::ma::lyt::Animation m_OutAnim;             // 0x0554 tour_list_out
    ssys::ma::lyt::Animation m_TopInAnim;           // 0x057C tour_list_T_in
    ssys::ma::lyt::Animation m_TopOutAnim;          // 0x05A4 tour_list_T_out
    ssys::ma::lyt::Animation m_TopFadeInAnim;       // 0x05CC tour_list_T_fade_in
    ssys::ma::lyt::Animation m_TopFadeOutAnim;      // 0x05F4 tour_list_T_fade_out
    nw::lyt::Pane* m_pStars[STAR_NUM];              // 0x061C P_star_01/02
    u32 m_Unknown0x624;                             // 0x0624 (only cleared)
    u32 m_Unknown0x628;                             // 0x0628 (only cleared)
    script::RenderRubySet m_Title;                  // 0x062C T_title_00 / RT_title_00
    script::RenderRubySet m_Message;                // 0x072C T_msg_00 / RT_msg_00
    script::RenderGarden m_Level;                   // 0x082C T_lv_00 ("Difficulty")
    script::RenderGarden m_Time;                    // 0x08F0 T_time_00
    ComButton2Lyt m_Button;                         // 0x09B4 quit / confirm
    lyt::TourList m_List;                           // 0x1894
    script::WordFix<16> m_LevelWord;                // 0x5460
    script::WordFix<11> m_TimeWord;                 // 0x5498
    s32 m_SelectedTour;                             // 0x54C8 (-1: none)
    u32 m_InitStep;                                 // 0x54CC
    bool m_IsDecided;                               // 0x54D0 the buttons take no input
};
ASSERT_OFFSET(BsMenuTourSelect, m_TopLayout, 0x3E0);
ASSERT_OFFSET(BsMenuTourSelect, m_pStars, 0x61C);
ASSERT_OFFSET(BsMenuTourSelect, m_Title, 0x62C);
ASSERT_OFFSET(BsMenuTourSelect, m_Level, 0x82C);
ASSERT_OFFSET(BsMenuTourSelect, m_Button, 0x9B4);
ASSERT_OFFSET(BsMenuTourSelect, m_List, 0x1894);
ASSERT_OFFSET(BsMenuTourSelect, m_LevelWord, 0x5460);
ASSERT_OFFSET(BsMenuTourSelect, m_TimeWord, 0x5498);
ASSERT_OFFSET(BsMenuTourSelect, m_SelectedTour, 0x54C8);
ASSERT_SIZE(BsMenuTourSelect, 0x54D4);
