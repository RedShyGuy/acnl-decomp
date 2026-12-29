#pragma once

#include "decomp.h"
#include "Item/dItemSelectNameWindow.h"
#include "Other/dComButton1Lyt.h"
#include "Other/dDragIconControl.h"
#include "Other/dDragIconGroup.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "Other/dPartsDragIconNode.h"
#include "Other/dReactionDragIconNode.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

class Control1Button;
class LytReactionButton;
struct SvPlayer;

// The reaction menu (Layout/Menu/react.arc): the 40 reactions of the player on two pages of 20 icons (they can be dragged
// onto each other to trade places), two page buttons (also by dragging an icon onto them), the name window of the
// touched reaction and the close button. A chosen reaction is done by the player. On the amiibo Camera stage the menu
// works with the objects of ModuleAmiiboCamera instead (its buttons LytReactionButton, a close button of its own, the
// reaction goes to the camera). Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 14BsMenuReaction @ 0x008CBBF8
// vtable 0x008EFF88 (vptr 0x008EFF90), offset_to_top 0, 25 entries
// vtable 0x008EFFF4 (vptr 0x008EFFFC), offset_to_top -40, 3 entries
class BsMenuReaction : public ::MenuBase, public ::state::Mode<BsMenuReaction>
{
public:
    static const s32 REACTION_NUM = 40;
    static const s32 PAGE_REACTION_NUM = 20;
    static const s32 PAGE_BUTTON_NUM = 2;

    BsMenuReaction(); // 0x0025F73C (name after the RTTI)
    // 0x0025F93C (deleting dtor)
    // 0x0025F93C (deleting dtor)
    // 0x007773A4 (thunk)
    // 0x00777390 (deleting thunk)
    virtual ~BsMenuReaction() // 0x0025F94C slot 0x00
    {
        // (only the members are destroyed)
    }
    oml::framework::Result Initialize(); // 0x0025E6E0 slot 0x0C
    oml::framework::Result Finalize(); // 0x0025F59C slot 0x18
    oml::framework::Result Calc(); // 0x0025F1E8 slot 0x24
    oml::framework::Result Draw(); // 0x0025E674 slot 0x30
    void OnClose(); // 0x0025D5A4 slot 0x44

    // (game code calls it through BsMenuMgr::m_pBsMenuReaction) no input; a drag is cancelled
    void SetLocked(bool locked); // 0x0025F574
    // (ModuleAmiiboCamera calls it) the name window and the buttons follow the reaction of the camera
    void UpdateFromCamera(); // 0x0025E510

    static BsMenuReaction* s_pInstance;

private:
    // the icons follow whether the reactions can be used now (PlayerCanUseReaction) and the state of the player (PlayerIsBusyForReaction)
    void UpdateEnabled(); // 0x0025D3B4
    // the name window of the touched (or, on the amiibo Camera stage, chosen) reaction
    void UpdateName(); // 0x0025E0E8
    // the player (or the camera) does the reaction of slot index
    bool React(s32 index); // 0x0025DFA0
    // DragIconControl::m_pCanDrop: nothing is dropped (the icons trade places by the result of the control)
    static bool CanDrop(s32 src, s32 dst); // 0x0025E49C
    // the player whose reactions are shown on the amiibo Camera stage
    static SvPlayer* GetCameraPlayer();

    // the states (names from the table)
    void State_In(); // 0x0025D28C 入場
    void Trans_In(); // 0x0025D330 入場
    void State_Out(); // 0x0025D5B8 退場
    void Trans_Out(); // 0x0025D654 退場
    void State_ButtonIn(); // 0x0025E3FC ボタン入場
    void Trans_ButtonIn(); // 0x0025E464 ボタン入場
    void State_ButtonOut(); // 0x0025E4A4 ボタン退場
    void Trans_ButtonOut(); // 0x0025E4D8 ボタン退場
    void State_Main(); // 0x0025D87C 監視処理
    void Trans_Main(); // 0x0025DF64 監視処理
    void State_PageChange(); // 0x0025D6B8 ページ切り替え
    void Trans_PageChange(); // 0x0025DEE4 ページ切り替え
    void State_None(); // 0x0025D6B4 何もしない
    void Trans_None(); // 0x0025DEE0 何もしない

    static const Info s_StateInfos[7]; // 0x00853BB8

public:
    ssys::ma::lyt::ArcResAccReader m_Reader;        // 0x004C Layout/Menu/react.arc
    ::Layout m_Layout;                              // 0x0294 react
    ssys::ma::lyt::Animation m_KindAnim;            // 0x03E0 react_icon_kind (the frame of a reaction, for the icons)
    ssys::ma::lyt::Animation m_InAnim;              // 0x0408 react_in
    ssys::ma::lyt::Animation m_OutAnim;             // 0x0430 react_out
    ssys::ma::lyt::Animation m_ToRightAnim;         // 0x0458 react_to_R (to the second page)
    ssys::ma::lyt::Animation m_ToLeftAnim;          // 0x0480 react_to_L (to the first page)
    ssys::ma::lyt::Animation* m_pPageAnim;          // 0x04A8
    ReactionDragIconNode m_Nodes[REACTION_NUM];     // 0x04AC B_pos_L_nn / B_pos_R_nn
    PartsDragIconNode m_PageButtons[PAGE_BUTTON_NUM]; // 0x694C B_btn_L / B_btn_R (indices 40 and 41)
    DragIconGroup m_IconGroup;                      // 0x6BAC
    DragIconGroup m_PageGroup;                      // 0x6CEC
    DragIconControl m_Control;                      // 0x6E2C
    ItemSelectNameWindow m_NameWindow;              // 0x6F44
    ComButton1Lyt m_Button;                         // 0x7434 the close button
    LytReactionButton* m_pCameraButtons;            // 0x7DFC (amiibo Camera)
    Control1Button* m_pCameraControl;               // 0x7E00 the close button on the buttons of the camera
    s32 m_NameTimer;                                // 0x7E04 the frames the name window is shown
    s32 m_NameTime;                                 // 0x7E08 60: then it closes (not on the amiibo Camera stage)
    bool m_IsFirstPage;                             // 0x7E0C
    bool m_IsBusy;                                  // 0x7E0D a page changes or the menu goes out (no input)
    bool m_IsLocked;                                // 0x7E0E SetLocked
    bool m_IsButtonHidden;                          // 0x7E0F the close button is not used
    bool m_IsClosed;                                // 0x7E10 the menu is to go out
    bool m_IsReacting;                              // 0x7E11 a reaction was chosen; the icons wait
    bool m_IsGroupAnimRewound;                      // 0x7E12 UpdateEnabled (ReactionDragIconNode::SetGroupAnimation)
    bool m_IsChosen;                                // 0x7E13 a reaction was chosen (UpdateEnabled stops)
    bool m_IsEnabled;                               // 0x7E14 the reactions can be used
    bool m_IsCamera;                                // 0x7E15 the menu is on the amiibo Camera stage
    bool m_HasCameraReaction;                       // 0x7E16 the camera has a reaction (LytReactionButton::Func14FFB0)
    s32 m_PageRepeat;                               // 0x7E18 the frames a dragged icon waits on a page button
    s32 m_PageButton;                               // 0x7E1C the page button that is pressed by a drag (-1: none)
    s32 m_NameIndex;                                // 0x7E20 the reaction of the name window (-1: none)
    s32 m_PendingNameIndex;                         // 0x7E24
    u32 m_InitStep;                                 // 0x7E28
};
ASSERT_OFFSET(BsMenuReaction, m_Reader, 0x4C);
ASSERT_OFFSET(BsMenuReaction, m_Layout, 0x294);
ASSERT_OFFSET(BsMenuReaction, m_KindAnim, 0x3E0);
ASSERT_OFFSET(BsMenuReaction, m_pPageAnim, 0x4A8);
ASSERT_OFFSET(BsMenuReaction, m_Nodes, 0x4AC);
ASSERT_OFFSET(BsMenuReaction, m_PageButtons, 0x694C);
ASSERT_OFFSET(BsMenuReaction, m_IconGroup, 0x6BAC);
ASSERT_OFFSET(BsMenuReaction, m_PageGroup, 0x6CEC);
ASSERT_OFFSET(BsMenuReaction, m_Control, 0x6E2C);
ASSERT_OFFSET(BsMenuReaction, m_NameWindow, 0x6F44);
ASSERT_OFFSET(BsMenuReaction, m_Button, 0x7434);
ASSERT_OFFSET(BsMenuReaction, m_pCameraButtons, 0x7DFC);
ASSERT_OFFSET(BsMenuReaction, m_IsFirstPage, 0x7E0C);
ASSERT_OFFSET(BsMenuReaction, m_PageRepeat, 0x7E18);
ASSERT_OFFSET(BsMenuReaction, m_InitStep, 0x7E28);
ASSERT_SIZE(BsMenuReaction, 0x7E2C);
