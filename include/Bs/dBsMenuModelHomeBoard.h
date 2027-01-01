#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "Other/dComButton1Lyt.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "script/dRenderGarden.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

struct SvPlayer;
struct ModelHouseData;

// The board of a model home of the Happy Home Showcase (Layout/Menu/exb_doc.arc, BsMenuRoomMgr creates it): the owner,
// the town, the player, the HHA points and the date of the last update, the photo of the player and three buttons: the
// profile (passport), the furniture order (catalog) or the favorite mark, and the trash button that erases the player
// and the home or blocks the person. On the board at the house itself (m_HasCloseButton) a common button closes it.
// Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 20BsMenuModelHomeBoard @ 0x008CCACC
// vtable 0x008F5474 (vptr 0x008F547C), offset_to_top 0, 25 entries
// vtable 0x008F54E0 (vptr 0x008F54E8), offset_to_top -40, 3 entries
class BsMenuModelHomeBoard : public ::MenuBase, public ::state::Mode<BsMenuModelHomeBoard>
{
public:
    // the buttons (m_Nodes)
    enum Button
    {
        BUTTON_PROFILE = 0,
        BUTTON_ORDER = 1,       // the furniture order, or the favorite mark on the board at the house
        BUTTON_TRASH = 2,
        BUTTON_NUM = 3,
    };
    static const s32 INFO_TEXT_NUM = 5;

    // (inlined in Create<BsMenuModelHomeBoard> 0x007F1C8C)
    BsMenuModelHomeBoard()
        : m_pHouse(NULL), m_pPlayer(NULL), m_IsIn(0), m_IsShown(0), m_Unknown0x188A(0), m_IsFavorite(0),
          m_IsFavoriteOfOther(0), m_IsProfileRequested(0), m_HasPhotoTexture(0), m_IsMarking(0), m_HasCloseButton(false),
          m_Unknown0x1891(0), m_IsMenuBlocked(0), m_HouseIndex(0), m_Section(0), m_LeaveCount(0), m_DialogResult(0),
          m_DialogStep(0)
    {
        // (no code: always false here, but it decides the registers of the factory)
        m_IsShown = m_pHouse != NULL;
        m_DecideState = 0;
    }
    // 0x00319000 (deleting dtor)
    // 0x00777A50 (thunk)
    // 0x00777A3C (deleting thunk)
    ~BsMenuModelHomeBoard() // 0x00319010 slot 0x00
    {
        // (only the members are destroyed)
    }
    // 0x00319000 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize(); // 0x0031749C slot 0x0C
    oml::framework::Result Finalize(); // 0x00318AA8 slot 0x18
    oml::framework::Result Calc(); // 0x003183BC slot 0x24
    oml::framework::Result Draw(); // 0x00317458 slot 0x30

    // the board goes out (BsMenuRoomMgr::Close)
    void Close(); // 0x0031552C

private:
    // the house and its player, the texts, the photo and the buttons
    void SetupHouse(); // 0x00313B58
    void SetupInfoTexts(); // 0x00314BCC
    void SetupPhoto(); // 0x00318BFC

    // the states (names from the table)
    void State_BoardIn(); // 0x003156B0 Board in
    void Trans_BoardIn(); // 0x0031572C Board in
    void State_BoardOut(); // 0x00315840 Board out
    void Trans_BoardOut(); // 0x00315B48 Board out
    void State_ButtonIn(); // 0x0031594C Button in
    void Trans_ButtonIn(); // 0x00315D0C Button in
    void State_ButtonOut(); // 0x00316130 Button Out
    void Trans_ButtonOut(); // 0x0031627C Button Out
    void State_Wait(); // 0x00315D18 処理待ち
    void Trans_Wait(); // 0x003161C4 処理待ち
    // the favorite mark (ask, then the result)
    void State_FavoriteIn(); // 0x003166B8 DIALOG in
    void Trans_FavoriteIn(); // 0x00316AD4 DIALOG in
    void State_FavoriteWait(); // 0x0031709C DIALOG待ち
    void Trans_FavoriteWait(); // 0x00317450 DIALOG待ち
    void State_FavoriteOut(); // 0x00316DF4 DIALOG out
    void Trans_FavoriteOut(); // 0x00317098 DIALOG out
    // the trash button: erase the player and the home, or block the person (two questions each)
    void State_EraseIn(); // 0x0031634C DIALOG in
    void Trans_EraseIn(); // 0x00316378 DIALOG in
    void State_EraseWait(); // 0x00316598 DIALOG待ち
    void Trans_EraseWait(); // 0x00316AD0 DIALOG待ち
    void State_EraseOut(); // 0x003164DC DIALOG out
    void Trans_EraseOut(); // 0x00316594 DIALOG out
    // a favorite cannot be erased
    void State_CannotEraseIn(); // 0x00316AA4 DIALOG in
    void Trans_CannotEraseIn(); // 0x00316C78 DIALOG in
    void State_CannotEraseWait(); // 0x00317424 DIALOG待ち
    void Trans_CannotEraseWait(); // 0x00317454 DIALOG待ち
    // the catalog (注文 = order) and the passport (パス = pass)
    void State_CreateOrder(); // 0x00316164 注文生成
    void Trans_CreateOrder(); // 0x003162CC 注文生成
    void State_WaitOrder(); // 0x00316194 注文待ち
    void Trans_WaitOrder(); // 0x003162D0 注文待ち
    void State_CreatePass(); // 0x003162D4 パス生成
    void Trans_CreatePass(); // 0x00316344 パス生成
    void State_WaitPass(); // 0x0031630C パス待ち
    void Trans_WaitPass(); // 0x00316348 パス待ち

    static const Info s_StateInfos[17]; // 0x00852B78

public:
    static u8 s_IsCloseRequested; // 0x00950EA4
    static const char* s_ButtonPanes[BUTTON_NUM]; // 0x00950EAC
    static const char* s_ButtonGroups[BUTTON_NUM]; // 0x00950EB8
    static const char* s_IconGroups[BUTTON_NUM]; // 0x00950EC4
    static const char* s_ButtonTextBoxes[BUTTON_NUM]; // 0x00950ED0
    static const char* s_InfoTextBoxes[INFO_TEXT_NUM]; // 0x00950EDC
    // the photo of the player (RGB8, 64 x 128)
    static u8 s_PhotoBuffer[0x6000]; // 0x0098D600

    ::Layout m_Layout;                                  // 0x004C exb_doc
    ssys::ma::lyt::ArcResAccReader m_Reader;            // 0x0198 Layout/Menu/exb_doc.arc
    ssys::ma::lyt::Animation m_InAnim;                  // 0x03E0 exb_doc_in
    ssys::ma::lyt::Animation m_OutAnim;                 // 0x0408 exb_doc_out
    ssys::ma::lyt::Animation m_IconAnims[2];            // 0x0430 exb_doc_kind_icon (gender, favorite)
    ssys::ma::lyt::Animation m_PositionAnim;            // 0x0480 exb_doc_pos_btn
    ssys::ma::lyt::Animation m_NgAnim;                  // 0x04A8 exb_doc_ng (the buttons look disabled)
    nw::gfx::res::ResImageTexture m_PhotoTexture;       // 0x04D0
    script::RenderGardenFit m_InfoTexts[INFO_TEXT_NUM]; // 0x04D4 owner, town, player, HHA points, update
    script::RenderGardenFit m_ButtonTexts[BUTTON_NUM];  // 0x08D0
    ButtonActionControl m_Control;                      // 0x0B34
    ButtonActionNode m_Nodes[BUTTON_NUM];               // 0x0C18
    ComButton1Lyt m_Button;                             // 0x0EB8 the close button
    const ModelHouseData* m_pHouse;                     // 0x1880 the model home in the showcase data
    const SvPlayer* m_pPlayer;                          // 0x1884 its player
    u8 m_IsIn;                                          // 0x1888 the board is in (until it has gone out)
    u8 m_IsShown;                                       // 0x1889
    u8 m_Unknown0x188A;                                 // 0x188A
    u8 m_IsFavorite;                                    // 0x188B marked as favorite by this player
    u8 m_IsFavoriteOfOther;                             // 0x188C marked as favorite by another player of the town
    u8 m_IsProfileRequested;                            // 0x188D the board went out for the passport
    u8 m_HasPhotoTexture;                               // 0x188E
    u8 m_IsMarking;                                     // 0x188F the favorite dialog adds (1) or removes (0)
    bool m_HasCloseButton;                              // 0x1890 (BsMenuMgr::s_Unknown950D3F)
    u8 m_Unknown0x1891;                                 // 0x1891
    u8 m_IsMenuBlocked;                                 // 0x1892 BsMenuMgr::CanOpenMenuThink was false
    u32 m_HouseIndex;                                   // 0x1894 (BsMenuMgr::s_Unknown950D80)
    u8 m_Section;                                       // 0x1898 (BsMenuMgr::s_Unknown950D40)
    u32 m_LeaveCount;                                   // 0x189C demo::MakeOrderIslandForceLeaveThink tries
    u8 m_DialogResult;                                  // 0x18A0 BsMenuMgr::s_Result
    u8 m_DialogStep;                                    // 0x18A1
    u8 m_DecideState;                                   // 0x18A2 0: not checked, 1: wait, 2: a demo runs
};
ASSERT_OFFSET(BsMenuModelHomeBoard, m_Layout, 0x4C);
ASSERT_OFFSET(BsMenuModelHomeBoard, m_PhotoTexture, 0x4D0);
ASSERT_OFFSET(BsMenuModelHomeBoard, m_Control, 0xB34);
ASSERT_OFFSET(BsMenuModelHomeBoard, m_Button, 0xEB8);
ASSERT_OFFSET(BsMenuModelHomeBoard, m_pHouse, 0x1880);
ASSERT_OFFSET(BsMenuModelHomeBoard, m_HasCloseButton, 0x1890);
ASSERT_OFFSET(BsMenuModelHomeBoard, m_LeaveCount, 0x189C);
ASSERT_SIZE(BsMenuModelHomeBoard, 0x18A4);
