#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "Other/dBase.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

namespace nw {
namespace lyt {
class Group;
class Pane;
} // namespace lyt
} // namespace nw

// The room menu of the own house (Layout/room/room.arc, rom_lgt.bclyt): the light switch of the room (touch the upper half
// to switch the light on, the lower half to switch it off) and two buttons, the secret storage room (rom_strg) and the
// house editor for the furniture (rom_chip, rom_chip_ng while a connection is busy or other players are in the room);
// BsMenuMain opens the chosen one. Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 21BsMenuRoomLightSwitch @ (see the vtable)
// vtable 0x008F60C4 (vptr 0x008F60CC), offset_to_top 0, 16 entries
class BsMenuRoomLightSwitch : public ::Base, public ::state::Mode<BsMenuRoomLightSwitch>
{
public:
    // a button of the room menu (no vtable; its code lies in another file, before 0x0018EC74)
    struct RoomButton
    {
        enum Kind
        {
            KIND_SECRET_STORAGE = 0, // rom_strg
            KIND_HOUSE_EDITOR = 1,   // rom_chip
            KIND_NUM = 2,
        };

        RoomButton(); // 0x0018EC44
        // (falls into Layout::~Layout)
        ~RoomButton(); // 0x005C01F4
        // the control with the animations of the kind (rom_chip_ng when the editor cannot be used now) and the button
        // B_btn_00 of the group G_btnA_00
        void Setup(ssys::ma::lyt::ArcResAccReader* reader); // 0x0018E9B4

        ::Layout m_Layout;               // 0x000 rom_strg / rom_chip
        nw::lyt::Pane* m_pPane;          // 0x14C the root pane (a child of N_btn_pos_nn)
        ButtonActionControl m_Control;   // 0x150
        ButtonActionNode m_Button;       // 0x234 B_btn_00
        u8 m_Kind;                       // 0x314 Kind
        s8 m_IsDisabled;                 // 0x315
        u8 _padding316[2];               // 0x316
    };

    // what happens with the chosen button (m_State)
    enum State
    {
        STATE_NONE = 0,
        STATE_OPEN = 1,       // the menu of the button opens (BsMenuMain)
        STATE_INTERRUPT = 2,  // g_pUnknown950D98 took the press
        STATE_DEMO = 3,       // a demo order of the player runs
    };

    static const s32 BUTTON_NUM = RoomButton::KIND_NUM;

    BsMenuRoomLightSwitch(); // 0x00328004 (name after the RTTI)
    // 0x003280E4 (deleting dtor)
    virtual ~BsMenuRoomLightSwitch(); // 0x00328160 slot 0x00
    oml::framework::Result Initialize(); // 0x00327D18 slot 0x0C
    oml::framework::Result Finalize(); // 0x00327F80 slot 0x18
    oml::framework::Result Calc(); // 0x00327E00 slot 0x24
    oml::framework::Result Draw(); // 0x00327CE8 slot 0x30

    // a button was chosen (inline; the copy is called by BsMenuMain)
    bool IsDecided() const // 0x0072586C
    {
        return m_Buttons[0].m_Control.IsSelectOkDone() || m_Buttons[1].m_Control.IsSelectOkDone();
    }

    // (inline) the menu goes out (BsMenuRoomMgr::Close; name is ours)
    void Close()
    {
        if (!IsState(&BsMenuRoomLightSwitch::State_Out)) {
            ChangeInline(&BsMenuRoomLightSwitch::State_Out);
        }
    }

    // (BsMenuRoomMgr::Close changes to State_Out)
    friend class BsMenuRoomMgr;

private:
    // the layout, the animations, the panes and the two buttons
    void Setup(); // 0x0032694C
    // the frame of the kind and the buttons the player has (BsMenuMain::m_IsFurnitureArrange: the editor is open)
    void UpdateButtons(); // 0x00326B3C

    // the states (names from the table)
    void State_In(); // 0x00327740 In
    void Trans_In(); // 0x003278F4 In
    void State_Neutral(); // 0x00326D5C Neutral
    void Trans_Neutral(); // 0x00327720 Neutral
    void State_Out(); // 0x00327B8C Out
    void Trans_Out(); // 0x00327BFC Out
    void State_Interrupt(); // 0x00327C98 Interruput
    void Trans_Interrupt(); // 0x00327CE4 Interruput
    void State_Idle(); // 0x00326B34 Idle
    void Trans_Idle(); // 0x00326B38 Idle

    static const Info s_StateInfos[5]; // 0x00853DBC

public:
    static BsMenuRoomLightSwitch* s_pInstance; // 0x00951030

    ::Layout m_Layout;                                  // 0x038 rom_lgt
    ssys::ma::lyt::ArcResAccReader m_Reader;            // 0x184 Layout/room/room.arc
    ssys::ma::lyt::Animation m_InAnim;                  // 0x3CC rom_lgt_in
    ssys::ma::lyt::Animation m_SwitchAnim;              // 0x3F4 rom_lgt_swich (frame 1: the light is on)
    ssys::ma::lyt::Animation m_OutAnim;                 // 0x41C rom_lgt_out
    ssys::ma::lyt::Animation m_KindAnim;                // 0x444 rom_lgt_kind (the buttons the player has)
    nw::lyt::Pane* m_pSwitchTop;                        // 0x46C B_btnT_00 (on)
    nw::lyt::Pane* m_pSwitchBottom;                     // 0x470 B_btnB_00 (off)
    nw::lyt::Pane* m_pAngle;                            // 0x474 N_angl_00
    nw::lyt::Pane* m_pSwitch;                           // 0x478 N_swich_00
    nw::lyt::Pane* m_pButtonPositions[BUTTON_NUM];      // 0x47C N_btn_pos_00 / 01
    nw::lyt::Group* m_pInOutGroup;                      // 0x484 G_inout_00
    nw::lyt::Group* m_pSwitchGroup;                     // 0x488 G_swich_00
    RoomButton m_Buttons[BUTTON_NUM];                   // 0x48C secret storage, house editor
    bool m_IsVisible;                                   // 0xABC the switch or the editor is there
    u8 m_IsSwitchTouched;                               // 0xABD the touch began on the switch
    bool m_IsAngleVisible;                              // 0xABE (a stage of kind 0x100)
    bool m_IsIn;                                        // 0xABF
    u8 m_Unknown0xAC0;                                  // 0xAC0 (only cleared)
    u8 m_IsEditorNg;                                    // 0xAC1 the editor cannot be used now
    u8 _paddingAC2[2];                                  // 0xAC2
    s32 m_DemoRetries;                                  // 0xAC4 the think orders of the player that are tried
    s32 m_Selected;                                     // 0xAC8 the chosen button (-1: none)
    u8 m_State;                                         // 0xACC State
    u8 _paddingACD[3];                                  // 0xACD
};
ASSERT_OFFSET(BsMenuRoomLightSwitch, m_Layout, 0x38);
ASSERT_OFFSET(BsMenuRoomLightSwitch, m_Reader, 0x184);
ASSERT_OFFSET(BsMenuRoomLightSwitch, m_InAnim, 0x3CC);
ASSERT_OFFSET(BsMenuRoomLightSwitch, m_pSwitchTop, 0x46C);
ASSERT_OFFSET(BsMenuRoomLightSwitch, m_Buttons, 0x48C);
ASSERT_OFFSET(BsMenuRoomLightSwitch, m_IsVisible, 0xABC);
ASSERT_OFFSET(BsMenuRoomLightSwitch, m_DemoRetries, 0xAC4);
ASSERT_OFFSET(BsMenuRoomLightSwitch, m_State, 0xACC);
ASSERT_SIZE(BsMenuRoomLightSwitch, 0xAD0);
ASSERT_OFFSET(BsMenuRoomLightSwitch::RoomButton, m_Control, 0x150);
ASSERT_OFFSET(BsMenuRoomLightSwitch::RoomButton, m_Button, 0x234);
ASSERT_OFFSET(BsMenuRoomLightSwitch::RoomButton, m_Kind, 0x314);
ASSERT_SIZE(BsMenuRoomLightSwitch::RoomButton, 0x318);
