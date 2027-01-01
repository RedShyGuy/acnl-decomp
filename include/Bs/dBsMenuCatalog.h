#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "Other/dComButton2Lyt.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "script/dRenderGarden.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvItemKindList.h"

class BsSkb;
class CatalogBase;
class CatalogSearch;
namespace nw {
namespace lyt {
class TextBox;
} // namespace lyt
} // namespace nw
namespace script {
class IWord;
class Phrase;
} // namespace script

// The catalog menu (Layout/catalog/catalogue.arc; BsMenuMgr::OpenCatalog): one of the lists of CatalogBase on ctlg_list
// with the name, the price or "Not for sale" of the selected item on the upper screen (ctlg_T). The Nook catalog
// (KIND_CATALOG) first shows the book (ctlg_book) with six buttons: the five catalog lists and the search (the text of the
// software keyboard BsSkb is searched by CatalogSearch, the results are a SearchList); an item can be ordered (the
// letter with the item comes by mail). The other kinds show one list: the public works projects, the projects to be
// removed, the donors of the museum, the orders of the Happy Home Showcase and the MEOW coupons of the campground. Class
// name from the RTTI, the state names from the table, all other names are ours.
// RTTI 13BsMenuCatalog @ 0x008CB8CC
// vtable 0x008EED44 (vptr 0x008EED4C), offset_to_top 0, 25 entries
// vtable 0x008EEDB0 (vptr 0x008EEDB8), offset_to_top -40, 3 entries
class BsMenuCatalog : public ::MenuBase, public ::state::Mode<BsMenuCatalog>
{
public:
    // the kinds of the menu (BsMenuMgr::OpenCatalog; the list of a kind is s_CreateLists[kind + 5])
    enum Kind
    {
        KIND_CATALOG = 0,       // the Nook catalog (the book, the lists 0..5)
        KIND_PWORK = 1,         // PWorkList: the public works projects
        KIND_PWORK_DELETE = 2,  // PWorkDeleteList: the projects that can be removed
        KIND_DONORS = 3,        // CatalogList: the donors of the museum
        KIND_ORDER = 4,         // OrderList: the orders of the Happy Home Showcase
        KIND_TICKET = 5,        // TicketList: the MEOW coupons of the campground
        KIND_NONE = 6,
    };
    // the lists (s_CreateLists): the buttons of the book, then the lists of the other kinds
    enum ListKind
    {
        LIST_FURNITURE = 0,
        LIST_CLOTHES = 1,
        LIST_PAPER = 2,
        LIST_MUSIC = 3,
        LIST_EXCAVATE = 4,
        LIST_SEARCH = 5,
        LIST_PWORK = 6,
        LIST_PWORK_DELETE = 7,
        LIST_DONORS = 8,
        LIST_ORDER = 9,
        LIST_TICKET = 10,
        LIST_NUM = 11,
    };
    static const s32 BOOK_BUTTON_NUM = 6;

    // the parameter of the menu (set by the opener; names are ours)
    struct Param
    {
        u8 kind;                     // 0x00 Kind
        bool isBgChanged;            // 0x01 the menu background was changed (StartChange)
        s8 isOrdered;                // 0x02 an item was ordered
        u8 _padding3;                // 0x03
        const script::IWord* pWord;  // 0x04 the item of the order dialog
    };

    BsMenuCatalog(); // 0x0021D160 (name after the RTTI)
    // 0x0021D370 (deleting dtor)
    // 0x0021D370 (deleting dtor)
    // 0x0077718C (thunk)
    // 0x00777178 (deleting thunk)
    virtual ~BsMenuCatalog() // 0x0021D380 slot 0x00
    {
        // (only the members are destroyed)
    }
    oml::framework::Result Initialize(); // 0x0021C82C slot 0x0C
    oml::framework::Result Finalize(); // 0x0021CFE0 slot 0x18
    oml::framework::Result Calc(); // 0x0021CCD0 slot 0x24
    oml::framework::Result Draw(); // 0x0021C764 slot 0x30
    // (copy in the common area) the list is set up
    bool FUN_00767b30() // 0x00713F88 slot 0x60
    {
        return !::state::Mode<BsMenuCatalog>::IsState(&BsMenuCatalog::State_ListInit);
    }

    // an item was ordered in the last menu (no caller in the main program)
    static s8 IsOrdered(); // 0x0021D150

    static Param s_Param; // 0x009507F0
    // the item of the order letter (OrderLetterCallback)
    static SvFgName s_OrderedItem; // 0x00950800

private:
    // the list of the kind (KIND_CATALOG: the book buttons)
    void SetupList(); // 0x0021A854
    // the name, the price and "Not for sale" follow the selected item (with the furniture preview of the catalog)
    void UpdateSelection(); // 0x0021AABC
    // the animations and the texts of the upper screen
    void SetupAnims(); // 0x0021AD2C
    // the order: the bells or coupons are paid, the item comes by mail (the message of the result in g_CommonDialogArg)
    void Order(); // 0x001E4DEC
    // whether the selected item can be ordered
    bool CanOrder();
    // (inline) the buttons and the list of the menu do not react (or do again)
    void SetControlsDisabled(bool isDisabled);
    // the callbacks of the dialogs: the item of the order dialog / the item of the order letter
    static void OrderDialogCallback(); // 0x0021ACE8
    static void OrderLetterCallback(script::Phrase* phrase); // 0x0021CF8C

    // the states (names from the table)
    void State_Idle(); // 0x0021AD24 待機処理
    void Trans_Idle(); // 0x0021AD28 待機処理
    void State_SelectIn(); // 0x0021BEC8 選択入場 (the book comes in)
    void Trans_SelectIn(); // 0x0021BFE0 選択入場
    void State_SelectOut(); // 0x0021C270 選択退場 (the book goes out)
    void Trans_SelectOut(); // 0x0021C4F0 選択退場
    void State_SelectWait(); // 0x0021B7F8 選択待機 (waiting for a book button)
    void Trans_SelectWait(); // 0x0021BA78 選択待機
    void State_ListInit(); // 0x0021BE04 list初期化
    void Trans_ListInit(); // 0x0021BF34 list初期化
    void State_ListIn(); // 0x0021B670 list入場
    void Trans_ListIn(); // 0x0021B934 list入場
    void State_ListOut(); // 0x0021BB0C list退場
    void Trans_ListOut(); // 0x0021BD48 list退場
    void State_ButtonIn(); // 0x0021B28C ボタン入場
    void Trans_ButtonIn(); // 0x0021B4D4 ボタン入場
    void State_ButtonOut(); // 0x0021B5C4 ボタン退場
    void Trans_ButtonOut(); // 0x0021B8E0 ボタン退場
    void State_Main(); // 0x0021B32C 監視
    void Trans_Main(); // 0x0021B524 監視
    void State_SearchInput(); // 0x0021C040 検索内容入力 (typing the search)
    void Trans_SearchInput(); // 0x0021C30C 検索内容入力
    void State_Searching(); // 0x0021C11C 検索中
    void Trans_Searching(); // 0x0021C448 検索中
    void State_NoHit(); // 0x0021BE74 ヒットなし (nothing found)
    void Trans_NoHit(); // 0x0021BF78 ヒットなし
    void State_OrderConfirm(); // 0x0021C56C 購入確認 (confirming the order)
    void Trans_OrderConfirm(); // 0x0021C650 購入確認
    void State_Order(); // 0x0021C5FC カタログ購入処理 (the order)
    void Trans_Order(); // 0x0021C73C カタログ購入処理

    static const Info s_StateInfos[15]; // 0x00849B40
    // the lists (CatalogBase::Create<T>)
    static CatalogBase* (*const s_CreateLists[LIST_NUM])(); // 0x00849B08
    // the sender string of the order letter (SvMail::LoadPlayer) for each level of the Nookling store
    static const u8 s_OrderSenders[5]; // 0x00849994
    // the frame of ctlg_list_kind of each list
    static const f32 s_ListKindFrames[LIST_NUM]; // 0x00849C90

public:
    u32 m_InitStep;                               // 0x004C
    ssys::ma::lyt::ArcResAccReader m_Reader;      // 0x0050 Layout/catalog/catalogue.arc
    ::Layout m_BookLayout;                        // 0x0298 ctlg_book
    ::Layout m_ListLayout;                        // 0x03E4 ctlg_list
    ::Layout m_TopLayout;                         // 0x0530 ctlg_T (the upper screen)
    ssys::ma::lyt::Animation m_BookInAnim;        // 0x067C
    ssys::ma::lyt::Animation m_BookOutAnim;       // 0x06A4
    ssys::ma::lyt::Animation m_ListInAnim;        // 0x06CC
    ssys::ma::lyt::Animation m_ListOutAnim;       // 0x06F4
    ssys::ma::lyt::Animation m_ListKindAnim;      // 0x071C
    ssys::ma::lyt::Animation m_TopInAnim;         // 0x0744
    ssys::ma::lyt::Animation m_TopOutAnim;        // 0x076C
    ssys::ma::lyt::Animation m_TopKindAnim;       // 0x0794
    script::RenderGarden m_NameRender;            // 0x07BC T_itm_00
    script::RenderGarden m_PriceRender;           // 0x0880 T_price_00
    script::RenderGarden m_NotForSaleRender;      // 0x0944 T_not_sale_00
    script::RenderGarden m_UnitRender;            // 0x0A08 T_bell_00 (Bells or Coupons)
    nw::lyt::TextBox* m_pPriceText;               // 0x0ACC
    nw::lyt::TextBox* m_pUnitText;                // 0x0AD0
    nw::lyt::TextBox* m_pNotForSaleText;          // 0x0AD4
    ButtonActionNode m_BookNodes[BOOK_BUTTON_NUM];  // 0x0AD8 B_book_NN
    ButtonActionControl m_BookControl;            // 0x1018
    ComButton2Lyt m_Buttons;                      // 0x10FC quit/back and confirm
    CatalogBase* m_pList;                         // 0x1FDC
    s32 m_SelectedId;                             // 0x1FE0 the selected item of the list (-2: not yet)
    SvItemKindList m_ItemIdList;                  // 0x1FE4 a list of item indices (only cleared)
    SvFgName m_SelectedItem;                      // 0x3B9C (the catalog: shown by the furniture preview)
    u8 m_ListKind;                                // 0x3BA0 ListKind
    u8 m_Kind;                                    // 0x3BA1 Kind
    s8 m_CanOrder;                                // 0x3BA2 the confirm button is enabled
    u8 _padding3BA3;                              // 0x3BA3
    BsSkb* m_pSkb;                                // 0x3BA4 the software keyboard of the search
    bool m_IsDialogOpen;                          // 0x3BA8 the common dialog was open
    bool m_IsSearchDone;                          // 0x3BA9 the search has ended (the dialog closes)
    bool m_IsDecided;                             // 0x3BAA a button was chosen (the controls wait)
    bool m_IsSearch;                              // 0x3BAB the search button was chosen
    CatalogSearch* m_pSearch;                     // 0x3BAC (only in the Nookling stores)
};
ASSERT_OFFSET(BsMenuCatalog, m_InitStep, 0x4C);
ASSERT_OFFSET(BsMenuCatalog, m_BookLayout, 0x298);
ASSERT_OFFSET(BsMenuCatalog, m_TopLayout, 0x530);
ASSERT_OFFSET(BsMenuCatalog, m_BookInAnim, 0x67C);
ASSERT_OFFSET(BsMenuCatalog, m_NameRender, 0x7BC);
ASSERT_OFFSET(BsMenuCatalog, m_UnitRender, 0xA08);
ASSERT_OFFSET(BsMenuCatalog, m_pPriceText, 0xACC);
ASSERT_OFFSET(BsMenuCatalog, m_BookNodes, 0xAD8);
ASSERT_OFFSET(BsMenuCatalog, m_BookControl, 0x1018);
ASSERT_OFFSET(BsMenuCatalog, m_Buttons, 0x10FC);
ASSERT_OFFSET(BsMenuCatalog, m_pList, 0x1FDC);
ASSERT_OFFSET(BsMenuCatalog, m_ItemIdList, 0x1FE4);
ASSERT_OFFSET(BsMenuCatalog, m_SelectedItem, 0x3B9C);
ASSERT_OFFSET(BsMenuCatalog, m_ListKind, 0x3BA0);
ASSERT_OFFSET(BsMenuCatalog, m_pSkb, 0x3BA4);
ASSERT_OFFSET(BsMenuCatalog, m_pSearch, 0x3BAC);
ASSERT_SIZE(BsMenuCatalog, 0x3BB0);
