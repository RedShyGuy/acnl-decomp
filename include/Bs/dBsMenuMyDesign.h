#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "cfl/MiiIcon.h"
#include "Item/dItemSelectNameWindow.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "Other/dDragIconControl.h"
#include "Other/dDragIconGroup.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "Other/dMyDesignDragIconNode.h"
#include "script/dChoiceStandardItem.h"
#include "script/dITalkRecept.h"
#include "ssys/ma/dHeapAllocator.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

namespace nw {
namespace lyt {
class Picture;
} // namespace lyt
} // namespace nw

// The design menu of the pockets (m_design_scrn in Layout/mydsnWin/m_design.arc): the ten designs of the player as icons
// that can be dragged onto each other (swap, copy), the button of the player figure that puts the Mii mask on or off,
// and the choices of a design (wear, display in the room or on the wall, spread in the room, display on the ground,
// redesign, erase). Class name from the RTTI, the state names from the table, the choices after the texts of SYS_2D_UI,
// all other names are ours.
// RTTI 14BsMenuMyDesign @ 0x008CBBB0
// vtable 0x008EFD84 (vptr 0x008EFD8C), offset_to_top 0, 25 entries
// vtable 0x008EFDF0 (vptr 0x008EFDF8), offset_to_top -40, 63 entries
// vtable 0x008EFEF4 (vptr 0x008EFEFC), offset_to_top -164, 3 entries
class BsMenuMyDesign : public ::MenuBase, public ::script::ITalkRecept, public ::state::Mode<BsMenuMyDesign>
{
public:
    static const u32 DESIGN_NUM = 10;
    typedef void (BsMenuMyDesign::*ActionFunc)();

    BsMenuMyDesign(); // 0x0025B628 (name after the RTTI)
    // 0x0025B76C (deleting dtor)
    // 0x0025B76C (deleting dtor)
    // 0x00774C64 (thunk 164)
    // 0x0077724C (thunk 40)
    // 0x00777238 (deleting thunk 40)
    // 0x00774C50 (deleting thunk 164)
    virtual ~BsMenuMyDesign() // 0x0025B77C slot 0x00
    {
        // (only the members are destroyed)
    }
    oml::framework::Result Initialize(); // 0x0025AA14 slot 0x0C
    oml::framework::Result Finalize(); // 0x0025B0B0 slot 0x18
    oml::framework::Result Calc(); // 0x0025AEC0 slot 0x24
    oml::framework::Result Draw(); // 0x0025A9C4 slot 0x30
    void OnClose(); // 0x00257278 slot 0x44

private:
    // false (and the warning) while the private room has company: messageCompany when another player is in it,
    // messageExhibition in the exhibition room
    bool CheckPrivateRoom(s32 messageCompany, s32 messageExhibition); // 0x00259FA8
    // the choices of the design of slot / of a design dropped onto another one / of Wear / of Spread in Room / of
    // Display in Room / of Place on Wall (all true)
    bool BuildChoices(s32 slot); // 0x00258CF0
    bool BuildDropChoices(); // 0x00257C1C
    bool BuildWearChoices(); // 0x002584A0
    bool BuildSpreadChoices(); // 0x00259248
    bool BuildRoomDisplayChoices(); // 0x0025A368
    bool BuildWallDisplayChoices(); // 0x0025A4EC
    // the choice of Spread in Room is made (the items that come off go into the pockets)
    void DecideSpread(); // 0x00258848
    // the figure button (the Mii of the player or my_mde_mii.bclim) / the design icons
    void SetupFigure(); // 0x0025B120
    void SetupIcons(); // 0x0025B4B0

    // the actions of the choices (s_Actions and the other tables, index = the data of the choice)
    void Action_Wear(); // 0x0025768C
    void Action_PlaceOnWall(); // 0x00259C74
    void Action_DisplayInRoom(); // 0x00259A6C
    void Action_SpreadInRoom(); // 0x00258318
    void Action_DisplayOnGround(); // 0x002591C8
    void Action_Redesign(); // 0x0025729C
    void Action_Erase(); // 0x00257A94
    void Action_Quit(); // 0x00257C00
    void Action_WearClothes(); // 0x00259F1C
    void Action_WearHat(); // 0x00258BA8
    void Action_WearUmbrella(); // 0x0025A200
    void Action_WearQuit(); // 0x002596A4
    void Action_WallClothes(); // 0x0025A740
    void Action_WallCanvas(); // 0x0025A7D0
    void Action_WallQuit(); // 0x0025A858
    void Action_RoomClothes(); // 0x0025A630
    void Action_RoomHat(); // 0x0025961C
    void Action_RoomUmbrella(); // 0x0025A6B8
    void Action_RoomPainting(); // 0x0025A178
    void Action_RoomQuit(); // 0x0025A34C
    void Action_SpreadWall(); // 0x002583E4
    void Action_SpreadWallRotated(); // 0x00259528
    void Action_SpreadFloor(); // 0x00258C34
    void Action_SpreadFloorRotated(); // 0x002596C0
    void Action_SpreadQuit(); // 0x002591AC
    void Action_Swap(); // 0x00258AF0
    void Action_Copy(); // 0x00258A2C
    void Action_DropQuit(); // 0x0025950C

    // the states (names from the table)
    void State_Wait(); // 0x00257294 待機
    void Trans_Wait(); // 0x00257298 待機
    void State_MiiEquip(); // 0x002573C4 Mii装備
    void State_WindowIn(); // 0x002575BC window in
    void Trans_MiiEquip(); // 0x00257638 Mii装備
    void Trans_WindowIn(); // 0x0025763C window in
    void State_WindowOut(); // 0x00257B20 window out
    void Trans_WindowOut(); // 0x00257B94 window out
    void State_Main(); // 0x00257E20 処理待ち
    void Trans_Main(); // 0x00258214 処理待ち
    void State_Undress(); // 0x00258694 プレイヤーマイデザイン脱衣
    void State_Warning(); // 0x00258700 警告表示
    void Trans_Undress(); // 0x0025878C プレイヤーマイデザイン脱衣
    void Trans_Warning(); // 0x002587DC 警告表示
    void State_MiiEquipWait(); // 0x0025917C Mii装備待機
    void Trans_MiiEquipWait(); // 0x002591A8 Mii装備待機
    void State_EraseConfirm(); // 0x002593CC Erase?
    void State_GroundWait(); // 0x002593F8 地面にはる待ち
    void State_Layer1End(); // 0x00259454 1階層目選択終了待ち
    void Trans_EraseConfirm(); // 0x00259488 Erase?
    void Trans_GroundWait(); // 0x00259504 地面にはる待ち
    void Trans_Layer1End(); // 0x00259508 1階層目選択終了待ち
    void State_DragSelectWait(); // 0x002595E4 ドラッグ時選択処理待ち
    void Trans_DragSelectWait(); // 0x00259618 ドラッグ時選択処理待ち
    void State_Wear2(); // 0x0025977C みにつける2
    void State_Erase(); // 0x0025995C Erase
    void State_ProEditConfirm(); // 0x002599C4 ProEdit?
    void Trans_Wear2(); // 0x002599F0 みにつける2
    void Trans_Erase(); // 0x002599F4 Erase
    void Trans_ProEditConfirm(); // 0x002599F8 ProEdit?
    void State_SelectWait(); // 0x0025A008 アイテム選択処理待ち
    void State_UndressForErase(); // 0x0025A0A4 けすために脱ぐ
    void Trans_SelectWait(); // 0x0025A13C アイテム選択処理待ち
    void Trans_UndressForErase(); // 0x0025A140 けすために脱ぐ
    void State_ProEdit(); // 0x0025A280 ProEdit
    void State_Spread2(); // 0x0025A318 へやにはる2
    void Trans_ProEdit(); // 0x0025A344 ProEdit
    void Trans_Spread2(); // 0x0025A348 へやにはる2
    void State_RoomDisplay2(); // 0x0025A874 へやにかざる2
    void State_WallDisplay2(); // 0x0025A918 かべにかざる2
    void Trans_RoomDisplay2(); // 0x0025A9BC へやにかざる2
    void Trans_WallDisplay2(); // 0x0025A9C0 かべにかざる2

    static const Info s_StateInfos[21]; // 0x00852E00
    // the warnings of CheckPrivateRoom for the choices of Spread in Room
    static const s32 s_SpreadMessages[4]; // 0x00852FA4

public:
    static ActionFunc s_Actions[8]; // 0x00950EF8
    static ActionFunc s_WearActions[4]; // 0x00950F38
    static ActionFunc s_WallActions[5]; // 0x00950F58
    static ActionFunc s_RoomActions[5]; // 0x00950F80
    static ActionFunc s_SpreadActions[5]; // 0x00950FA8
    static ActionFunc s_DropActions[3]; // 0x00950FD0

    ssys::ma::lyt::ArcResAccReader m_Reader;                 // 0x00C8 m_design.arc
    ::Layout m_Layout;                                       // 0x0310 m_design_scrn
    ssys::ma::HeapAllocator m_Allocator;                     // 0x045C the textures of the icons
    DragIconControl m_Control;                               // 0x0464
    DragIconGroup m_Group;                                   // 0x057C
    MyDesignDragIconNode m_Nodes[DESIGN_NUM];                // 0x06BC B_dsgn_NN
    ButtonActionControl m_ButtonControl;                     // 0x205C
    ButtonActionNode m_Button;                               // 0x2140 B_chara_00 (the Mii mask on or off)
    nw::lyt::Picture* m_pMiiPicture;                         // 0x2220 P_Mii_texture
    nw::lyt::Picture* m_pMiiLogo;                            // 0x2224 P_Mii_logo
    cfl::MiiIcon m_MiiIcon;                                  // 0x2228
    nw::gfx::res::ResImageTexture m_MiiTexture;              // 0x224C the texture of the Mii icon
    ssys::ma::lyt::Animation m_InAnim;                       // 0x2250 m_design_scrn_in
    ssys::ma::lyt::Animation m_OutAnim;                      // 0x2278 m_design_scrn_out
    u32 m_Unknown0x22A0;                                     // 0x22A0 (only cleared)
    u32 m_Unknown0x22A4;                                     // 0x22A4 (only cleared)
    s32 m_HoverSlot;                                         // 0x22A8 the slot whose name is shown
    s32 m_PlaceHandle;                                       // 0x22AC the request of fgobj (Display on Ground)
    s32 m_Message;                                           // 0x22B0 the warning (SYS_Error)
    script::ChoiceStandardItem m_Choice;                     // 0x22B4
    script::ChoiceStandardItem m_SubChoice;                  // 0x2F18
    ItemSelectNameWindow m_NameWindow;                       // 0x3B7C
    bool m_HasNoMii;                                         // 0x406C the player has no Mii (the button is disabled)
    bool m_IsBusy;                                           // 0x406D the icons do not take input
    bool m_ClearsTabFlag;                                    // 0x406E Calc clears DO_NOT_UPDATE_BUTTONS once
    s32 m_InitStep;                                          // 0x4070
};
ASSERT_OFFSET(BsMenuMyDesign, m_Reader, 0xC8);
ASSERT_OFFSET(BsMenuMyDesign, m_Allocator, 0x45C);
ASSERT_OFFSET(BsMenuMyDesign, m_Nodes, 0x6BC);
ASSERT_OFFSET(BsMenuMyDesign, m_ButtonControl, 0x205C);
ASSERT_OFFSET(BsMenuMyDesign, m_MiiIcon, 0x2228);
ASSERT_OFFSET(BsMenuMyDesign, m_InAnim, 0x2250);
ASSERT_OFFSET(BsMenuMyDesign, m_Message, 0x22B0);
ASSERT_OFFSET(BsMenuMyDesign, m_Choice, 0x22B4);
ASSERT_OFFSET(BsMenuMyDesign, m_SubChoice, 0x2F18);
ASSERT_OFFSET(BsMenuMyDesign, m_NameWindow, 0x3B7C);
ASSERT_OFFSET(BsMenuMyDesign, m_HasNoMii, 0x406C);
ASSERT_SIZE(BsMenuMyDesign, 0x4074);
