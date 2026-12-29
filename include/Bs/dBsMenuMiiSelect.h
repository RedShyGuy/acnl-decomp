#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "cfl/MiiIcon.h"
#include "cfl/cfl_Types.h"
#include "Item/dItemSelectNameWindow.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "Other/dComButton2Lyt.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "Other/dMyButtonActionControl.h"
#include "Other/dMyButtonActionNode.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The choice of a Mii of the Mii Maker (Layout/Menu/mii.arc, mii_select_00): the ten rooms (pages of CFL) with up to ten
// official Miis each as icons, the name of the Mii under the cursor in an ItemSelectNameWindow, the buttons Quit and
// Confirm. Confirm puts the CFL index of the Mii into BsMenuMgr::s_SelectedSlot, BsMenuMgr::s_Result is the button.
// Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 15BsMenuMiiSelect @ 0x008CBF68
// vtable 0x008F14B8 (vptr 0x008F14C0), offset_to_top 0, 25 entries
// vtable 0x008F1524 (vptr 0x008F152C), offset_to_top -40, 3 entries
class BsMenuMiiSelect : public ::MenuBase, public ::state::Mode<BsMenuMiiSelect>
{
public:
    // the rooms of the Mii Maker and the Miis of a room
    static const s32 ROOM_NUM = 10;
    static const s32 MII_NUM = 10;

    // the official Miis of a room (CFLAdditionalInfo::pageIndex)
    struct Room
    {
        u16 num;                          // 0x00
        u16 indices[MII_NUM];             // 0x02 in the database of CFL
        CFLAdditionalInfo infos[MII_NUM]; // 0x18
    };
    ASSERT_SIZE(Room, 0x2C0);

    BsMenuMiiSelect(); // 0x00289F3C
    // 0x0028A108 (deleting dtor)
    // 0x00777678 (thunk)
    // 0x00777664 (deleting thunk)
    ~BsMenuMiiSelect() // 0x0028A118 slot 0x00
    {
        // (only the members are destroyed)
    }
    // 0x0028A108 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize(); // 0x002895D0 slot 0x0C
    oml::framework::Result Finalize(); // 0x00289890 slot 0x18
    oml::framework::Result Calc(); // 0x002897AC slot 0x24
    oml::framework::Result Draw(); // 0x00289598 slot 0x30

private:
    // the icons of the Miis of room
    void SetupRoom(s32 room); // 0x0028890C
    // the buttons, the textures of the icons and the Miis of the rooms
    void Setup(); // 0x002898F0

    // the states (names from the table)
    void State_WindowIn(); // 0x00288BEC window In
    void Trans_WindowIn(); // 0x00288C90 window In
    void State_WindowOut(); // 0x00288DA8 window Out
    void Trans_WindowOut(); // 0x00288EBC window Out
    void State_ButtonIn(); // 0x00288B74 button In
    void Trans_ButtonIn(); // 0x00288C5C button In
    void State_ButtonOut(); // 0x00288D74 button Out
    void Trans_ButtonOut(); // 0x00288E3C button Out
    void State_Select(); // 0x00288F78 Select
    void Trans_Select(); // 0x00289594 Select
    void State_RoomChange(); // 0x00288F14 Room change
    void Trans_RoomChange(); // 0x002894D0 Room change
    void State_Idle(); // 0x00288904 待機
    void Trans_Idle(); // 0x00288908 待機

    static const Info s_StateInfos[7]; // 0x00852A5C

public:
    static const char* s_MiiButtonPanes[MII_NUM]; // 0x00950DB4
    static const char* s_MiiButtonGroups[MII_NUM]; // 0x00950DDC
    static const char* s_RoomButtonPanes[ROOM_NUM]; // 0x00950E04
    static const char* s_RoomButtonGroups[ROOM_NUM]; // 0x00950E2C
    static const char* s_RoomIconGroups[ROOM_NUM]; // 0x00950E54
    static const char* s_MiiPanes[MII_NUM]; // 0x00950E7C

    ssys::ma::lyt::ArcResAccReader m_Reader;            // 0x004C Layout/Menu/mii.arc
    ::Layout m_Layout;                                  // 0x0294 mii_select_00
    ssys::ma::lyt::Animation m_InAnim;                  // 0x03E0 mii_select_00_in
    ssys::ma::lyt::Animation m_OutAnim;                 // 0x0408 mii_select_00_out
    ssys::ma::lyt::Animation m_ColorAnim;               // 0x0430 mii_select_00_color (frame: the room)
    ssys::ma::lyt::Animation m_IconAnim;                // 0x0458 mii_select_00_kind_mii_icon (frame: the Miis of a room)
    ssys::ma::lyt::Animation m_HoleAnim;                // 0x0480 mii_select_00_on_itm_hole (the cursor)
    ssys::ma::lyt::Animation m_NgAnims[MII_NUM];        // 0x04A8 mii_select_00_ng (frame 1: a Mii, 0: none)
    ItemSelectNameWindow m_NameWindow;                  // 0x0638
    MyButtonActionControl m_RoomControl;                // 0x0B28
    MyButtonActionControl m_MiiControl;                 // 0x0C0C
    MyButtonActionNode m_RoomNodes[ROOM_NUM];           // 0x0CF0 B_room_NN
    MyButtonActionNode m_MiiNodes[MII_NUM];             // 0x15B0 B_mii_frame_NN
    ComButton2Lyt m_Button;                             // 0x1E70 quit / confirm
    nw::lyt::Pane* m_pCursorPane;                       // 0x2D50 P_mii_crsl
    s32 m_Room;                                         // 0x2D54
    s32 m_SelectedMii;                                  // 0x2D58 the Mii with the cursor (-1: none)
    s32 m_NameMii;                                      // 0x2D5C the Mii whose name is shown (-1: none)
    s32 m_NextNameMii;                                  // 0x2D60 the Mii whose name comes after the window is hidden
    bool m_IsConfirmDisabled;                           // 0x2D64
    Room m_Rooms[ROOM_NUM];                             // 0x2D68
    cfl::MiiIcon m_Icons[MII_NUM];                      // 0x48E8
    nw::gfx::res::ResImageTexture m_Textures[MII_NUM];  // 0x4A50 the icons of the shown room
};
ASSERT_OFFSET(BsMenuMiiSelect, m_Reader, 0x4C);
ASSERT_OFFSET(BsMenuMiiSelect, m_Layout, 0x294);
ASSERT_OFFSET(BsMenuMiiSelect, m_NgAnims, 0x4A8);
ASSERT_OFFSET(BsMenuMiiSelect, m_NameWindow, 0x638);
ASSERT_OFFSET(BsMenuMiiSelect, m_RoomControl, 0xB28);
ASSERT_OFFSET(BsMenuMiiSelect, m_RoomNodes, 0xCF0);
ASSERT_OFFSET(BsMenuMiiSelect, m_MiiNodes, 0x15B0);
ASSERT_OFFSET(BsMenuMiiSelect, m_Button, 0x1E70);
ASSERT_OFFSET(BsMenuMiiSelect, m_pCursorPane, 0x2D50);
ASSERT_OFFSET(BsMenuMiiSelect, m_Rooms, 0x2D68);
ASSERT_OFFSET(BsMenuMiiSelect, m_Icons, 0x48E8);
ASSERT_OFFSET(BsMenuMiiSelect, m_Textures, 0x4A50);
ASSERT_SIZE(BsMenuMiiSelect, 0x4A78);
