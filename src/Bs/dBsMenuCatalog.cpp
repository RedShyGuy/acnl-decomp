#include "Bs/dBsMenuCatalog.h"
#include "Bs/dBsTimeBelWindow.h"

#include "Audio/bgm/dBgmTrackMixer.h"
#include "Bs/dBsCommonDialog.h"
#include "Bs/dBsFtrMgr_Preview.h"
#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuBg.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "Bs/dBsSkb.h"
#include "Catalog/dCatalogSearch.h"
#include "Catalog/dClothesList.h"
#include "Catalog/dExcavateList.h"
#include "Catalog/dFtrList.h"
#include "Catalog/dLetterList.h"
#include "Catalog/dMusicList.h"
#include "Catalog/dSearchList.h"
#include "fgobj/fgobj_Extern.h"
#include "font/dMgr.h"
#include "g3d/g3d_System.h"
#include "List/dCatalogBase.h"
#include "List/dSelectBase.h"
#include "lyt/dTextArea.h"
#include "nw/lyt/lyt_TextBox.h"
#include "Other/dCatalogList.h"
#include "Other/dControl2Button.h"
#include "Other/dController.h"
#include "Other/dFormatBuffer.h"
#include "Other/dHeapInit.h"
#include "Other/dOrderList.h"
#include "Other/dPaneVisible.h"
#include "Other/dProcMgr.h"
#include "Other/dPWorkDeleteList.h"
#include "Other/dPWorkList.h"
#include "Other/dRegion.h"
#include "Other/dTicketList.h"
#include "script/dChip.h"
#include "script/dPhrase.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DDialogTextLabel.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordFix.h"
#include "script/dWordNumDigit.h"
#include "sead/seadExpHeap.h"
#include "sead/seadNew.h"
#include "sead/seadSafeStringBase.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvShared.h"
#include "sys/dSwkbd.h"

extern const ProcName PROC_BS_SKB;

namespace {
// the command caches of the layouts (Layout::Build)
const u32 BOOK_CMD_CACHE_SIZE = 0x3000;
const u32 LIST_CMD_CACHE_SIZE = 0x8000;
const u32 TOP_CMD_CACHE_SIZE = 0x2000;
// the layers of the layouts
const u8 BOOK_LAYER = 1;
const u8 LIST_LAYER = 2;
const u8 BUTTON_LAYER = 3;
// the book button of the search (the others open the lists of the same index)
const s32 BOOK_BUTTON_SEARCH = BsMenuCatalog::LIST_SEARCH;
// the frames of the upper screen (ctlg_T_kind) of the kinds
const f32 TOP_KIND_FRAME_CATALOG = 0.0f;
const f32 TOP_KIND_FRAME_PWORK = 1.0f;
const f32 TOP_KIND_FRAME_TICKET = 2.0f;
// the frames of the animations when the buttons change
const f32 LIST_IN_BUTTON_FRAME = 3.0f;
const f32 LIST_OUT_BUTTON_FRAME = 2.0f;
// the cursor timer of the book control
const s32 BOOK_CURSOR_TIMER = 7;
// the text position of the price (TextBox::SetTextPositionH: right)
const u8 PRICE_POSITION_RIGHT = 2;
// the digits of the price
const u32 PRICE_DIGITS = 10;
// the input of the confirm button (Control2Button::SetInput) with and without the hand cursor
const u32 CONFIRM_INPUT_BACK = 8;
const u32 CONFIRM_INPUT = 4;
// the parameters of the software keyboard of the search
const s32 SEARCH_KEYBOARD_ACCEPT_MODE = 2;
const u16 SEARCH_MAX_LENGTH = 12;
const u16 SEARCH_MAX_LENGTH_WIDE = 20;
// BsMenuCatalog::m_BookControl flag of the search (ButtonActionControl::m_Flags)
const u32 BOOK_FLAG_SEARCH = 0x100;
// the size and the alignment of CatalogSearch on the stage heap
const s32 SEARCH_ALIGNMENT = 4;
// the paper of the order letter
const SvFgName::ID ORDER_PAPER = static_cast<SvFgName::ID>(0x2257);
} // namespace

// 0x009507F0
BsMenuCatalog::Param BsMenuCatalog::s_Param = {KIND_NONE, false, 0, 0, NULL};
// 0x00950800
SvFgName BsMenuCatalog::s_OrderedItem;

// 0x00849B08
CatalogBase* (*const BsMenuCatalog::s_CreateLists[LIST_NUM])() = {
    &CatalogBase::Create<FtrList>,    &CatalogBase::Create<ClothesList>,     &CatalogBase::Create<LetterList>,
    &CatalogBase::Create<MusicList>,  &CatalogBase::Create<ExcavateList>,    &CatalogBase::Create<SearchList>,
    &CatalogBase::Create<PWorkList>,  &CatalogBase::Create<PWorkDeleteList>, &CatalogBase::Create<CatalogList>,
    &CatalogBase::Create<OrderList>,  &CatalogBase::Create<TicketList>,
};

// 0x00849994
const u8 BsMenuCatalog::s_OrderSenders[5] = {0x23, 0x15, 0x16, 0x17, 0x18};

// 0x00849C90
const f32 BsMenuCatalog::s_ListKindFrames[LIST_NUM] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 2.0f, 2.0f, 3.0f, 0.0f, 0.0f};

// 0x00849B40
const BsMenuCatalog::Info BsMenuCatalog::s_StateInfos[15] = {
    {"待機処理", &BsMenuCatalog::Trans_Idle, &BsMenuCatalog::State_Idle},
    {"選択入場", &BsMenuCatalog::Trans_SelectIn, &BsMenuCatalog::State_SelectIn},
    {"選択退場", &BsMenuCatalog::Trans_SelectOut, &BsMenuCatalog::State_SelectOut},
    {"選択待機", &BsMenuCatalog::Trans_SelectWait, &BsMenuCatalog::State_SelectWait},
    {"list初期化", &BsMenuCatalog::Trans_ListInit, &BsMenuCatalog::State_ListInit},
    {"list入場", &BsMenuCatalog::Trans_ListIn, &BsMenuCatalog::State_ListIn},
    {"list退場", &BsMenuCatalog::Trans_ListOut, &BsMenuCatalog::State_ListOut},
    {"ボタン入場", &BsMenuCatalog::Trans_ButtonIn, &BsMenuCatalog::State_ButtonIn},
    {"ボタン退場", &BsMenuCatalog::Trans_ButtonOut, &BsMenuCatalog::State_ButtonOut},
    {"監視", &BsMenuCatalog::Trans_Main, &BsMenuCatalog::State_Main},
    {"検索内容入力", &BsMenuCatalog::Trans_SearchInput, &BsMenuCatalog::State_SearchInput},
    {"検索中", &BsMenuCatalog::Trans_Searching, &BsMenuCatalog::State_Searching},
    {"ヒットなし", &BsMenuCatalog::Trans_NoHit, &BsMenuCatalog::State_NoHit},
    {"購入確認", &BsMenuCatalog::Trans_OrderConfirm, &BsMenuCatalog::State_OrderConfirm},
    {"カタログ購入処理", &BsMenuCatalog::Trans_Order, &BsMenuCatalog::State_Order},
};

// (inline) whether the selected item can be ordered
DECOMP_ALWAYS_INLINE bool BsMenuCatalog::CanOrder()
{
    if (m_pList->GetSelectedId() == -1) {
        return false;
    }
    return m_Kind == KIND_DONORS || !m_pList->vf_0x28();
}

// 0x001E4DEC (name is ours; it lies in the code of another file)
void BsMenuCatalog::Order()
{
    CommonDialogArg& arg = g_CommonDialogArg;
    arg.kind = ComDialogA::KIND_ONE_BUTTON;
    arg.labels[3] = SYS_2D_UI_BUTTON_OK;
    arg.pFile = "SYS_2D_UI";
    arg.isCentered = true;
    arg.isLast = true;
    arg.isIconShown = false;
    SvPlayer* player = SvGetCurrentPlayer();
    const u32 price = m_pList->vf_0x2C();
    u32 spent = 0;
    if (m_Kind != KIND_TICKET && price > GetBellsInPockets(&player->inventory)) {
        arg.labels[0] = SYS_2D_UI_CATALOG_NOT_ENOUGH_BELLS;
        arg.openSound = CommonDialogArg::OPEN_SOUND_ERROR;
    } else if (m_Kind == KIND_TICKET &&
               reinterpret_cast<SvEncValue*>(&player->initiative.initiativeProgress[72])->Get() < price) {
        arg.labels[0] = SYS_2D_DIALOG_TEXT_COUPONS_NOT_ENOUGH;
        arg.pFile = "SYS_2D_Dialog_Text";
        arg.openSound = CommonDialogArg::OPEN_SOUND_ERROR;
    } else {
        switch (m_Kind) {
        case KIND_CATALOG: {
            SvFgName item(static_cast<SvFgName::ID>(static_cast<u16>(m_pList->GetSelectedId())));
            SvLetterPool* letters = &GetSharedData()->storageBox.letterPool;
            const s32 slot = letters->FindFreeLetter();
            if (slot == -1) {
                arg.labels[0] = SYS_2D_UI_CATALOG_DISTRIBUTION_FULL;
                arg.openSound = CommonDialogArg::OPEN_SOUND_ERROR;
            } else {
                Func2C02C8(&player->inventory, price);
                GetCensus()->AddBellsSpent(price);
                player->initiative.AddProgress(SvInitiative::ShipIt, 1);
                SvMail mail;
                SvFgName paper(ORDER_PAPER);
                s_OrderedItem = item;
                const u8 level = GetGardenPlus()->data.townData.shops.shopZakka.nooklingState;
                mail.LoadPlayer("Mail_SP_Kodanuki", level, &player->playerInfo, &paper, s_OrderSenders[level],
                                &BsMenuCatalog::OrderLetterCallback);
                mail.Func769154(item, 0);
                letters->SetLetter(slot, &mail);
                arg.labels[0] = SYS_2D_UI_CATALOG_ORDER_PLACED;
                spent = price;
                s_Param.isOrdered = true;
            }
            break;
        }
        case KIND_ORDER: {
            OrderList* list = static_cast<OrderList*>(m_pList);
            const SvFgName* item = list->m_Selected != -1 ? &list->m_Items[list->m_Selected] : &SvFgName::s_Empty;
            if (Func332DD4(&player->unk_0x9604, &player->playerInfo, item)) {
                Func2C02C8(&player->inventory, price);
                player->initiative.AddProgress(SvInitiative::ShipIt, 1);
                GetCensus()->AddBellsSpent(price);
                arg.labels[0] = SYS_2D_UI_CATALOG_ORDER_PLACED;
                s_Param.isOrdered = true;
                spent = price - item->GetItemPrice();
            } else {
                arg.labels[0] = SYS_2D_UI_CATALOG_SHOWCASE_LIMIT;
                arg.openSound = CommonDialogArg::OPEN_SOUND_ERROR;
            }
            break;
        }
        case KIND_TICKET: {
            if (stage::GetScene() == NULL) {
                break;
            }
            TicketList* list = static_cast<TicketList*>(m_pList);
            const SvFgName* item = list->m_Selected != -1 ? &list->m_Items[list->m_Selected] : &SvFgName::s_Empty;
            SvTownShops* shops = &GetGardenPlus()->data.townData.shops;
            arg.pFile = "SYS_2D_Dialog_Text";
            if (player->HasFreeCampgroundOrder()) {
                const u16 car = stage::GetCurrent() == stage::NAME_CAMPING_CAR_A ? shops->campground.campingCars[0]
                                                                                 : shops->campground.campingCars[1];
                player->AddCampgroundOrder(SvFgName(*item), car);
                GetCensus()->AddMeowCouponsSpent(price);
                arg.labels[0] = SYS_2D_DIALOG_TEXT_COUPON_ORDERED;
                s_Param.isOrdered = true;
                reinterpret_cast<SvEncValue*>(&player->initiative.initiativeProgress[72])->Sub(price);
            } else {
                arg.labels[0] = SYS_2D_DIALOG_TEXT_COUPON_ORDER_LIMIT;
                arg.openSound = CommonDialogArg::OPEN_SOUND_ERROR;
            }
            break;
        }
        }
    }
    GetGardenData()->townData.shops.shopZakka.AddBellsSpent(spent);
}

// 0x0021A854 (name is ours)
void BsMenuCatalog::SetupList()
{
    if (m_Kind != KIND_CATALOG) {
        m_ListKind = m_Kind + (LIST_PWORK - KIND_PWORK);
        m_pList = s_CreateLists[m_ListKind]();
        f32 frame = TOP_KIND_FRAME_CATALOG;
        if (m_Kind == KIND_PWORK_DELETE || m_Kind == KIND_PWORK) {
            frame = TOP_KIND_FRAME_PWORK;
        } else if (m_Kind == KIND_TICKET) {
            frame = TOP_KIND_FRAME_TICKET;
        }
        m_TopLayout.BindAnimation(&m_TopKindAnim);
        m_TopKindAnim.SetFrame(frame);
        m_TopLayout.Animate();
        m_TopLayout.UnbindAnimation(&m_TopKindAnim);
    } else {
        ButtonActionControl::Description desc = {
            NULL,
            NULL,
            NULL,
            "ctlg_book_touch.bclan",
            "ctlg_book_select.bclan",
            "ctlg_book_touch_ok.bclan",
            "ctlg_book_select_ok.bclan",
            BOOK_CURSOR_TIMER,
            NULL,
        };
        desc.resAcc = &m_Reader;
        desc.layout = &m_BookLayout;
        m_BookControl.Initialize(desc, NULL);
        m_BookControl.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;
        ButtonActionNode::Info info;
        info.pane = NULL;
        info.group = NULL;
        info.input = 0;
        info.index = 0;
        info.cursorCallback = NULL;
        for (s32 i = 0; i < BOOK_BUTTON_NUM; i++) {
            g_FormatBuffer.format("%s_%02d", "B_book", i);
            info.pane = m_BookLayout.FindPane(g_FormatBuffer.getCString());
            g_FormatBuffer.format("%s_%02d", "G_book", i);
            info.group = m_BookLayout.FindGroup(g_FormatBuffer.getCString());
            ButtonActionNode* node = &m_BookNodes[i];
            info.index = i;
            node->Initialize(info);
            node->m_Se = SE_SYS_CTLG_TOP_BTN_ACTIVE;
            node->m_SoundEnabled = true;
            node->m_SoundMode = true;
            node->m_SeOk = SE_SYS_CTLG_TOP_BTN_SELECTED;
            node->m_OkSoundEnabled = true;
            m_BookControl.AddNode(node, true);
        }
    }
    if (m_Kind != KIND_DONORS) {
        s_Param.isBgChanged = true;
        BsMenuMgr::Get()->m_pBsMenuBg->StartChange(BsMenuBg::TOP_KIND_SHOWN, 0);
    }
    m_SelectedId = -2;
}

// 0x0021AABC (name is ours)
void BsMenuCatalog::UpdateSelection()
{
    if (m_pList == NULL) {
        return;
    }
    if (m_pList->GetSelectedId() != m_SelectedId) {
        m_SelectedId = m_pList->GetSelectedId();
        if (m_SelectedId != -1) {
            if (m_Kind != KIND_ORDER && m_Kind != KIND_TICKET) {
                m_SelectedItem.SetName(static_cast<u16>(m_pList->GetSelectedId()));
            }
            const bool isNotForSale = m_pList->vf_0x28();
            SetFlagVisible(m_pPriceText, !isNotForSale);
            SetFlagVisible(m_pUnitText, !isNotForSale);
            SetFlagVisible(m_pNotForSaleText, isNotForSale);
            if (!isNotForSale) {
                script::WordNumDigit price;
                price.Func5E3D70(m_pList->vf_0x2C(), PRICE_DIGITS);
                m_PriceRender.SetText(&price);
                m_PriceRender.CommitText();
            }
        } else {
            SetFlagVisible(m_pPriceText, false);
            SetFlagVisible(m_pUnitText, false);
            SetFlagVisible(m_pNotForSaleText, false);
            if (GetFtrPreview()->m_pProcess != NULL) {
                GetFtrPreview()->Hide();
            }
        }
        m_NameRender.SetText(m_pList->GetSelectedWord());
        m_NameRender.CommitText();
        m_TopLayout.Animate();
    }
    if (m_Kind == KIND_CATALOG && m_SelectedId != -1) {
        GetFtrPreview()->Show(SvFgName(m_SelectedItem));
    }
}

// 0x0021ACE8 (name is ours)
void BsMenuCatalog::OrderDialogCallback()
{
    if (s_Param.pWord != NULL) {
        script::UiMgr::s_pInstance->m_System.m_pPhrase->SetWord2C0(*s_Param.pWord, 0);
    }
}

// 0x0021AD24 待機処理
void BsMenuCatalog::State_Idle()
{
    // empty (in the original too)
}

// 0x0021AD28 待機処理
void BsMenuCatalog::Trans_Idle()
{
    // empty (in the original too)
}

// 0x0021AD2C (name is ours)
void BsMenuCatalog::SetupAnims()
{
    g_FormatBuffer.format("%s_%s.bclan", "ctlg_book", "in");
    m_BookInAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "ctlg_book", "out");
    m_BookOutAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "ctlg_list", "in");
    m_ListInAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "ctlg_list", "out");
    m_ListOutAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "ctlg_list", "kind");
    m_ListKindAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "ctlg_T", "in");
    m_TopInAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "ctlg_T", "out");
    m_TopOutAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "ctlg_T", "kind");
    m_TopKindAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    // the upper screen starts at the first frame of its in animation
    m_TopLayout.BindAnimation(&m_TopInAnim);
    m_TopInAnim.SetFrame(0.0f);
    m_TopLayout.Animate();
    m_TopLayout.UnbindAnimation(&m_TopInAnim);
    m_pPriceText = m_TopLayout.FindTextBox("T_price_00");
    m_pUnitText = m_TopLayout.FindTextBox("T_bell_00");
    m_pNotForSaleText = m_TopLayout.FindTextBox("T_not_sale_00");
    m_NameRender.SetTextBoxes(m_TopLayout.FindTextBox("T_itm_00"), NULL);
    m_PriceRender.SetTextBoxes(m_pPriceText, NULL);
    script::WordFix<20> word;
    script::UiMgr* ui = script::UiMgr::s_pInstance;
    ui->Begin(NULL);
    m_NotForSaleRender.SetTextBoxes(m_TopLayout.FindTextBox("T_not_sale_00"), NULL);
    ui->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_CATALOG_NOT_FOR_SALE, 0);
    m_NotForSaleRender.SetText(&word);
    m_NotForSaleRender.CommitText();
    m_UnitRender.SetTextBoxes(m_TopLayout.FindTextBox("T_bell_00"), NULL);
    if (m_Kind == KIND_TICKET) {
        const f32 scale = script::Chip::CalcFitScale(m_pUnitText, &word);
        const nw::lyt::Size& size = m_pUnitText->m_FontSize;
        m_pUnitText->SetFontSize(nw::lyt::Size(size.width * scale, size.height * scale));
        ui->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_CATALOG_UNIT_COUPONS, 0);
    } else {
        ui->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_CATALOG_UNIT_BELLS, 0);
    }
    m_UnitRender.SetText(&word);
    m_UnitRender.CommitText();
    ui->End();
    m_pPriceText->SetTextPositionH(PRICE_POSITION_RIGHT);
}

// 0x0021B28C ボタン入場
void BsMenuCatalog::State_ButtonIn()
{
    Control2Button* control = &m_Buttons.m_Control;
    if (control->IsBusy()) {
        return;
    }
    control->m_Flags &= ~ButtonActionControl::DISABLED;
    if (m_Kind != KIND_CATALOG) {
        if (m_Kind != KIND_DONORS) {
            g3d::BeginRender();
        }
        m_pList->m_IsScrollBarStopped = false;
        Change(&BsMenuCatalog::State_Main);
    } else {
        if (!m_IsSearch) {
            g3d::BeginRender();
        }
        Change(&BsMenuCatalog::State_SelectWait);
    }
}

// 0x0021B32C 監視
void BsMenuCatalog::State_Main()
{
    Control2Button* control = &m_Buttons.m_Control;
    if (m_Kind != KIND_DONORS) {
        // with the hand cursor B does not choose the confirm button
        if (BsMenuMgr::Get()->m_pBsHandCursor->m_IsEnabled == true) {
            control->SetInput(CONFIRM_INPUT_BACK, 0);
        } else {
            control->SetInput(CONFIRM_INPUT_BACK, CONFIRM_INPUT);
        }
    }
    const bool canOrder = CanOrder();
    if (m_CanOrder != canOrder) {
        m_CanOrder = !m_CanOrder;
        control->SetButtonDisabled(1, !m_CanOrder);
    }
    if (control->IsSelectOkDone()) {
        m_IsDecided = true;
        if (control->GetPressedIndex() != Control2Button::BUTTON_LEFT) {
            if (m_Kind == KIND_CATALOG || m_Kind == KIND_ORDER || m_Kind == KIND_TICKET) {
                Change(&BsMenuCatalog::State_OrderConfirm);
            } else {
                Change(&BsMenuCatalog::State_ButtonOut);
            }
        } else if (m_Kind == KIND_CATALOG) {
            Change(&BsMenuCatalog::State_ListOut);
        } else {
            Change(&BsMenuCatalog::State_ButtonOut);
        }
    }
    UpdateSelection();
    m_ListLayout.Animate();
}

// 0x0021B4D4 ボタン入場
void BsMenuCatalog::Trans_ButtonIn()
{
    Control2Button* control = &m_Buttons.m_Control;
    control->StartIn();
    if (m_Kind != KIND_CATALOG && m_Kind != KIND_DONORS) {
        control->SetButtonDisabled(1, true);
        control->AnimateButtons();
    }
}

// 0x0021B524 監視
void BsMenuCatalog::Trans_Main()
{
    Control2Button* control = &m_Buttons.m_Control;
    control->UnselectActive();
    control->Reset();
    m_IsDecided = false;
    m_CanOrder = CanOrder();
}

// 0x0021B5C4 ボタン退場
void BsMenuCatalog::State_ButtonOut()
{
    Control2Button* control = &m_Buttons.m_Control;
    if (control->IsBusy()) {
        return;
    }
    if (m_IsSearch || (m_Kind == KIND_CATALOG && control->GetPressedIndex() == Control2Button::BUTTON_LEFT)) {
        Change(&BsMenuCatalog::State_SelectOut);
    } else {
        Change(&BsMenuCatalog::State_ListOut);
    }
    if (m_Kind != KIND_DONORS && !m_IsSearch) {
        g3d::EndRender();
    }
}

// 0x0021B670 list入場
void BsMenuCatalog::State_ListIn()
{
    if (m_ListInAnim.IsDone() && !m_pList->m_IsAnimating) {
        m_ListLayout.UnbindAnimation(&m_ListInAnim);
        if (m_TopInAnim.m_IsBound) {
            m_TopLayout.UnbindAnimation(&m_TopInAnim);
        }
        m_Buttons.m_Layout.SetLayer(BUTTON_LAYER);
        if (m_Kind != KIND_CATALOG) {
            Change(&BsMenuCatalog::State_ButtonIn);
        } else {
            Change(&BsMenuCatalog::State_Main);
        }
        return;
    }
    m_ListInAnim.IncreaseFrame();
    m_ListLayout.Animate();
    if (m_Kind == KIND_CATALOG && m_ListInAnim.IsFramePassed(LIST_IN_BUTTON_FRAME)) {
        // the catalog: back and confirm come with the list
        m_Buttons.ShowBoth();
        Control2Button* control = &m_Buttons.m_Control;
        control->SetText(SYS_2D_UI_BUTTON_BACK, SYS_2D_UI_BUTTON_CONFIRM, "SYS_2D_UI");
        control->SetDecide(false, true);
        control->SetIn();
        control->SetButtonDisabled(1, true);
        control->AnimateButtons();
    }
    if (m_TopInAnim.m_IsBound) {
        m_TopInAnim.IncreaseFrame();
        m_TopLayout.Animate();
    }
}

// 0x0021B7F8 選択待機
void BsMenuCatalog::State_SelectWait()
{
    ButtonActionControl* control = &m_BookControl;
    if (control->IsSelectOkDone()) {
        m_IsDecided = true;
        if (control->GetPressedIndex() != BOOK_BUTTON_SEARCH) {
            Change(&BsMenuCatalog::State_ListInit);
        } else {
            if (m_pSearch != NULL) {
                m_pSearch->Reset();
            }
            m_IsSearch = true;
            Change(&BsMenuCatalog::State_ButtonOut);
        }
    } else if (m_Buttons.m_Control.IsSelectOkDone()) {
        m_IsDecided = true;
        Change(&BsMenuCatalog::State_ButtonOut);
    }
    if (m_BookControl.m_pCurrent != NULL) {
        m_BookLayout.Animate();
    }
}

// 0x0021B8E0 ボタン退場
void BsMenuCatalog::Trans_ButtonOut()
{
    Control2Button* control = &m_Buttons.m_Control;
    control->StartOut();
    control->m_Flags |= ButtonActionControl::DISABLED;
    if (m_Kind != KIND_CATALOG) {
        m_pList->m_IsScrollBarStopped = true;
    }
    ButtonActionControl::DisableHandCursor();
}

// 0x0021B934 list入場
void BsMenuCatalog::Trans_ListIn()
{
    if (m_Kind == KIND_CATALOG) {
        m_Buttons.m_Layout.SetLayer(BOOK_LAYER);
    }
    m_ListLayout.BindAnimation(&m_ListKindAnim);
    m_ListKindAnim.SetFrame(s_ListKindFrames[m_ListKind]);
    m_ListLayout.BindAnimation(&m_ListInAnim);
    m_ListInAnim.SetFrame(0.0f);
    m_ListLayout.Animate();
    m_ListLayout.UnbindAnimation(&m_ListKindAnim);
    m_pList->StartIn();
    if (m_Kind != KIND_DONORS) {
        UpdateSelection();
        m_TopLayout.BindAnimation(&m_TopInAnim);
        m_TopInAnim.SetFrame(0.0f);
        m_TopLayout.Animate();
    }
    SoundMgr::PlaySound(SE_SYS_CTLG_OPEN, 0.0f);
    if (m_Kind == KIND_ORDER) {
        BsTimeBelWindow::ShowMoney(BsTimeBelWindow::MONEY_KIND_INVENTORY);
    } else if (m_Kind == KIND_TICKET) {
        BsTimeBelWindow::ShowMoney(BsTimeBelWindow::MONEY_KIND_MEOW_COUPONS);
    }
}

// 0x0021BA78 選択待機
void BsMenuCatalog::Trans_SelectWait()
{
    if (m_pList != NULL) {
        m_pList->Finalize();
        delete m_pList;
        m_pList = NULL;
    }
    m_IsDecided = false;
    m_BookControl.UnselectCurrent();
    m_BookControl.ButtonActionControl::Reset();
    Control2Button* control = &m_Buttons.m_Control;
    control->UnselectActive();
    control->Reset();
}

// 0x0021BB0C list退場
void BsMenuCatalog::State_ListOut()
{
    Control2Button* control = &m_Buttons.m_Control;
    if (m_ListOutAnim.IsDone() && !m_pList->m_IsAnimating) {
        m_ListLayout.UnbindAnimation(&m_ListOutAnim);
        if (m_TopOutAnim.m_IsBound) {
            m_TopLayout.UnbindAnimation(&m_TopOutAnim);
        }
        m_Buttons.m_Layout.SetLayer(BUTTON_LAYER);
        if (m_IsSearch) {
            Change(&BsMenuCatalog::State_SelectIn);
        } else if (m_Kind != KIND_CATALOG) {
            BsMenuMgr::Get()->m_pBsMenuBg->StartChange(BsMenuBg::TOP_KIND_HIDDEN, BsMenuBg::TOP_FRAMES_MENU);
            Stop();
        } else if (control->GetPressedIndex() == Control2Button::BUTTON_LEFT) {
            Change(&BsMenuCatalog::State_SelectWait);
        } else {
            Change(&BsMenuCatalog::State_SelectOut);
        }
        if (GetFtrPreview()->m_pProcess != NULL) {
            GetFtrPreview()->Hide();
        }
        return;
    }
    m_ListOutAnim.IncreaseFrame();
    m_ListLayout.Animate();
    if (m_Kind == KIND_CATALOG && m_ListOutAnim.IsFramePassed(LIST_OUT_BUTTON_FRAME) &&
        control->GetPressedIndex() == Control2Button::BUTTON_LEFT) {
        // back to the book: only quit stays
        if (m_IsSearch) {
            control->SetOut();
        }
        m_Buttons.ShowOne(0);
        control->SetText(SYS_2D_UI_BUTTON_QUIT, SYS_2D_UI_BUTTON_QUIT, "SYS_2D_UI");
        control->SetDecide(false, false);
        control->SetButtonDisabled(1, false);
        control->AnimateButtons();
    }
    if (m_TopOutAnim.m_IsBound) {
        m_TopOutAnim.IncreaseFrame();
        m_TopLayout.Animate();
    }
}

// 0x0021BD48 list退場
void BsMenuCatalog::Trans_ListOut()
{
    if (m_Kind == KIND_CATALOG) {
        m_Buttons.m_Layout.SetLayer(BOOK_LAYER);
    }
    m_ListLayout.BindAnimation(&m_ListOutAnim);
    m_ListOutAnim.SetFrame(0.0f);
    m_pList->StartOut();
    if (m_Kind != KIND_DONORS) {
        m_TopLayout.BindAnimation(&m_TopOutAnim);
        m_TopOutAnim.SetFrame(0.0f);
        m_TopLayout.Animate();
        if (m_Kind == KIND_ORDER || m_Kind == KIND_TICKET) {
            BsTimeBelWindow::HideMoney();
        }
    }
    ButtonActionControl::DisableHandCursor();
}

// 0x0021BE04 list初期化
void BsMenuCatalog::State_ListInit()
{
    if (m_pList->Setup(&m_Reader, ssys::ma::lyt::GetAllocator()->m_pHeap)) {
        m_pList->m_ScrollBar.SetParent(m_ListLayout.FindPane("N_scrl_pos_00"));
        Change(&BsMenuCatalog::State_ListIn);
    }
}

// 0x0021BE74 ヒットなし
void BsMenuCatalog::State_NoHit()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        m_IsDialogOpen = true;
    } else if (m_IsDialogOpen) {
        Change(&BsMenuCatalog::State_SearchInput);
    }
}

// 0x0021BEC8 選択入場
void BsMenuCatalog::State_SelectIn()
{
    if (m_BookInAnim.IsDone()) {
        m_BookLayout.UnbindAnimation(&m_BookInAnim);
        m_BookControl.m_Flags &= ~ButtonActionControl::DISABLED;
        Change(&BsMenuCatalog::State_SelectWait);
        return;
    }
    m_BookInAnim.IncreaseFrame();
    m_BookLayout.Animate();
}

// 0x0021BF34 list初期化
void BsMenuCatalog::Trans_ListInit()
{
    m_ListKind = m_BookControl.GetPressedIndex();
    m_pList = s_CreateLists[m_ListKind]();
}

// 0x0021BF78 ヒットなし
void BsMenuCatalog::Trans_NoHit()
{
    CommonDialogArg& arg = g_CommonDialogArg;
    arg.kind = ComDialogA::KIND_ONE_BUTTON;
    arg.labels[3] = SYS_2D_UI_BUTTON_OK;
    arg.pFile = "SYS_2D_UI";
    arg.labels[0] = SYS_2D_UI_CATALOG_SEARCH_NOT_FOUND;
    arg.isCentered = true;
    arg.isLast = true;
    arg.isIconShown = false;
    BsMenuMgr::Func6D406C(true);
    m_IsDialogOpen = false;
}

// 0x0021BFE0 選択入場
void BsMenuCatalog::Trans_SelectIn()
{
    m_BookLayout.BindAnimation(&m_BookInAnim);
    m_BookInAnim.SetFrame(0.0f);
    m_BookLayout.Animate();
    if (!m_IsSearch) {
        BsTimeBelWindow::ShowMoney(BsTimeBelWindow::MONEY_KIND_INVENTORY);
    }
    m_IsSearch = false;
}

// 0x0021C040 検索内容入力
void BsMenuCatalog::State_SearchInput()
{
    if (BsSkb::s_pInstance != NULL || m_pSkb != NULL) {
        if (m_pSkb != NULL && sys::g_IsFinished) {
            m_pSkb->OnClose();
            m_pSkb = NULL;
        }
        return;
    }
    if (sys::g_KeyboardParam.result == sys::KEYBOARD_RESULT_CANCEL || Controller::IsTrig(Controller::B)) {
        ButtonActionControl* control = &m_BookControl;
        control->UnselectCurrent();
        control->ButtonActionControl::Reset();
        Change(&BsMenuCatalog::State_SelectIn);
        control->m_Flags &= ~BOOK_FLAG_SEARCH;
    } else {
        Change(&BsMenuCatalog::State_Searching);
    }
}

// 0x0021C11C 検索中
void BsMenuCatalog::State_Searching()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        m_IsDialogOpen = true;
    } else if (!m_IsDialogOpen) {
        return;
    }
    if (BsCommonDialog::GetInstance() != NULL) {
        // the search ends while the dialog is shown
        if (BsCommonDialog::GetInstance() != NULL && BsCommonDialog::GetInstance()->IsIdleOrWaiting() &&
            m_IsDialogOpen && !m_IsSearchDone && m_pSearch != NULL && m_pSearch->IsDone()) {
            m_IsSearchDone = true;
            BsCommonDialog::GetInstance()->CloseLater();
        }
        return;
    }
    if (!m_IsSearchDone) {
        // cancelled
        Change(&BsMenuCatalog::State_SearchInput);
        return;
    }
    if (m_pSearch == NULL || m_pSearch->GetResultNum() != 0) {
        Change(&BsMenuCatalog::State_ListInit);
        m_BookControl.m_Flags &= ~BOOK_FLAG_SEARCH;
    } else {
        Change(&BsMenuCatalog::State_NoHit);
    }
}

// 0x0021C270 選択退場
void BsMenuCatalog::State_SelectOut()
{
    if (m_BookOutAnim.IsDone()) {
        m_BookLayout.UnbindAnimation(&m_BookOutAnim);
        if (m_IsSearch) {
            Change(&BsMenuCatalog::State_SearchInput);
            return;
        }
        BsMenuMgr::Get()->m_pBsMenuBg->StartChange(BsMenuBg::TOP_KIND_HIDDEN, BsMenuBg::TOP_FRAMES_MENU);
        ButtonActionControl::DisableHandCursor();
        Stop();
        return;
    }
    m_BookOutAnim.IncreaseFrame();
    m_BookLayout.Animate();
}

// 0x0021C30C 検索内容入力
void BsMenuCatalog::Trans_SearchInput()
{
    m_BookNodes[BOOK_BUTTON_SEARCH].ButtonActionNode::ResetSelect();
    if (m_pSkb != NULL) {
        lyt::g_Unknown95F1A4 = 0;
        sys::SetFinished(false, sys::KEYBOARD_RESULT_NONE);
    } else {
        sys::KeyboardParam& param = sys::g_KeyboardParam;
        param._unknown0x004 = 1;
        param._unknown0x115[5] = 1;
        param._unknown0x115[6] = 1;
        param._unknown0x115[7] = 1;
        param.acceptMode = SEARCH_KEYBOARD_ACCEPT_MODE;
        param.flags = 0;
        param.isNewlineAllowed = false;
        param.isFullWidthMask = false;
        param.maxLength = GetRegionIndex() == REGION_INDEX_AMERICAS || GetRegionIndex() == REGION_INDEX_EUROPE
                              ? SEARCH_MAX_LENGTH_WIDE
                              : SEARCH_MAX_LENGTH;
        sys::g_KeyboardKind = sys::KEYBOARD_KIND_SEARCH;
        wchar_t* text = m_pSearch != NULL ? m_pSearch->GetText() : NULL;
        sys::g_pInitialText = text;
        sys::g_pTextBuffer = text;
        sys::g_IsBufferOwned = false;
        m_pSkb = static_cast<BsSkb*>(ProcMgr::Create(PROC_BS_SKB, this, 0, static_cast<ProcType>(0)));
        if (m_pSkb != NULL) {
            m_pSkb->m_IsResultUsed = false;
        }
    }
    m_BookControl.m_Flags |= BOOK_FLAG_SEARCH;
    ButtonActionControl::DisableHandCursor();
}

// 0x0021C448 検索中
void BsMenuCatalog::Trans_Searching()
{
    CommonDialogArg& arg = g_CommonDialogArg;
    arg.kind = ComDialogA::KIND_ONE_BUTTON;
    arg.pFile = "SYS_2D_UI";
    arg.labels[0] = SYS_2D_UI_CATALOG_SEARCHING;
    arg.labels[3] = SYS_2D_UI_CATALOG_SEARCH_QUIT;
    arg.okSe = SE_SYS_CANCEL;
    arg.isCentered = true;
    arg.isLast = true;
    arg.isIconShown = true;
    arg.input = true;
    BsMenuMgr::Func6D406C(true);
    g_Unknown952674 = SE_SYS_WAITING_PROCESS;
    m_IsDialogOpen = false;
    m_IsSearchDone = false;
    if (m_pSearch != NULL) {
        m_pSearch->Start();
    }
}

// 0x0021C4F0 選択退場
void BsMenuCatalog::Trans_SelectOut()
{
    m_BookLayout.BindAnimation(&m_BookOutAnim);
    m_BookOutAnim.SetFrame(0.0f);
    m_BookLayout.Animate();
    m_BookControl.m_Flags |= ButtonActionControl::DISABLED;
    if (!m_IsSearch && m_Kind != KIND_CATALOG) {
        BsTimeBelWindow::HideMoney();
    }
}

// 0x0021C56C 購入確認
void BsMenuCatalog::State_OrderConfirm()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        m_IsDialogOpen = true;
    } else if (m_IsDialogOpen) {
        s_Param.pWord = NULL;
        if (BsMenuMgr::s_Result) {
            Change(&BsMenuCatalog::State_Order);
        } else {
            Change(&BsMenuCatalog::State_Main);
        }
    }
}

// 0x0021C5FC カタログ購入処理
void BsMenuCatalog::State_Order()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        m_IsDialogOpen = true;
    } else if (m_IsDialogOpen) {
        Change(&BsMenuCatalog::State_ButtonOut);
    }
}

// 0x0021C650 購入確認
void BsMenuCatalog::Trans_OrderConfirm()
{
    BsMenuMgr::Func6D32D0();
    CommonDialogArg& arg = g_CommonDialogArg;
    arg.kind = ComDialogA::KIND_TWO_BUTTONS;
    arg.labels[1] = SYS_2D_UI_CATALOG_BUTTON_CANCEL;
    arg.labels[3] = SYS_2D_UI_CATALOG_BUTTON_ORDER;
    if (m_Kind != KIND_TICKET) {
        arg.pFile = "SYS_2D_UI";
        arg.labels[0] = SYS_2D_UI_CATALOG_ORDER_CONFIRM;
    } else {
        arg.pFile = "SYS_2D_Dialog_Text";
        arg.labels[0] = SYS_2D_DIALOG_TEXT_COUPON_ORDER_CONFIRM;
    }
    arg.isCentered = true;
    arg.okSe = SE_SYS_DECIDE_L;
    arg.callback = &BsMenuCatalog::OrderDialogCallback;
    s_Param.pWord = m_pList->GetSelectedWord();
    BsMenuMgr::Func6D406C(true);
    m_IsDialogOpen = false;
}

// 0x0021C73C カタログ購入処理
void BsMenuCatalog::Trans_Order()
{
    Order();
    BsMenuMgr::Func6D406C(true);
    m_IsDialogOpen = false;
}

// 0x0021C764 slot 0x30
oml::framework::Result BsMenuCatalog::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_TopLayout, false);
    if (m_Kind == KIND_CATALOG) {
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_BookLayout, true);
    }
    if (m_pList != NULL && ::state::Mode<BsMenuCatalog>::GetState() != &BsMenuCatalog::State_ListInit) {
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_ListLayout, true);
        m_pList->Draw();
    }
    m_Buttons.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0021C82C slot 0x0C
oml::framework::Result BsMenuCatalog::Initialize()
{
    bool isRead = m_Reader.ReadArc("Layout/catalog/catalogue.arc");
    isRead &= m_Buttons.ReadArchive();
    if (!(SelectBase::LoadSortTable() & isRead)) {
        return oml::framework::RESULT_RETRY;
    }
    switch (m_InitStep) {
    case 0: {
        font::Mgr* fonts = font::Mgr::s_pInstance;
        m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                        fonts->GetFont(font::GARDEN_MSG_16));
        m_Reader.LoadTextures();
        m_BookLayout.SetArcResAccReader(&m_Reader);
        g_FormatBuffer.format("%s.bclyt", "ctlg_book");
        m_BookLayout.Build(g_FormatBuffer.getCString(), NULL, BOOK_CMD_CACHE_SIZE);
        m_BookLayout.SetLayer(BOOK_LAYER);
        break;
    }
    case 1:
        m_ListLayout.SetArcResAccReader(&m_Reader);
        g_FormatBuffer.format("%s.bclyt", "ctlg_list");
        m_ListLayout.Build(g_FormatBuffer.getCString(), NULL, LIST_CMD_CACHE_SIZE);
        m_ListLayout.SetLayer(LIST_LAYER);
        m_TopLayout.SetArcResAccReader(&m_Reader);
        g_FormatBuffer.format("%s.bclyt", "ctlg_T");
        m_TopLayout.Build(g_FormatBuffer.getCString(), NULL, TOP_CMD_CACHE_SIZE);
        break;
    case 2:
        m_Kind = s_Param.kind;
        SetupAnims();
        m_Buttons.Setup();
        m_Buttons.m_Layout.SetLayer(BUTTON_LAYER);
        break;
    case 3:
        Start("BsMenuCatalog", s_StateInfos, 15);
        break;
    case 4: {
        Control2Button* control = &m_Buttons.m_Control;
        control->m_pLayout = &m_ListLayout;
        m_CanOrder = false;
        if (m_Kind != KIND_DONORS && m_Kind != KIND_CATALOG) {
            control->SetText(SYS_2D_UI_BUTTON_QUIT, SYS_2D_UI_BUTTON_CONFIRM, "SYS_2D_UI");
            control->SetDecide(false, true);
        } else {
            m_Buttons.ShowOne(m_Kind == KIND_DONORS);
            control->SetDecide(false, false);
            if (m_Kind == KIND_DONORS) {
                control->SetText(SYS_2D_UI_BUTTON_CLOSE, SYS_2D_UI_BUTTON_CLOSE, "SYS_2D_UI");
            } else {
                control->SetText(SYS_2D_UI_BUTTON_QUIT, SYS_2D_UI_BUTTON_QUIT, "SYS_2D_UI");
            }
        }
        SetupList();
        break;
    }
    default:
        if (m_pList != NULL) {
            if (!m_pList->Setup(&m_Reader, ssys::ma::lyt::GetAllocator()->m_pHeap)) {
                return oml::framework::RESULT_RETRY;
            }
            m_pList->m_ScrollBar.SetParent(m_ListLayout.FindPane("N_scrl_pos_00"));
        }
        if (m_Kind != KIND_CATALOG) {
            Change(&BsMenuCatalog::State_ListIn);
        } else {
            Change(&BsMenuCatalog::State_SelectIn);
        }
        s_Param.isOrdered = false;
        BsMenuMgr::Get()->m_pBsHandCursor->Disable();
        if (m_pSearch == NULL && stage::IsNooklingStore(stage::GetCurrent())) {
            m_pSearch = new (HeapInit::s_pStageHeap, SEARCH_ALIGNMENT) CatalogSearch();
        }
        return oml::framework::RESULT_SUCCESS;
    }
    m_InitStep++;
    return oml::framework::RESULT_RETRY;
}

// 0x0021CCD0 slot 0x24
oml::framework::Result BsMenuCatalog::Calc()
{
    if (BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) {
        Stop();
        return oml::framework::RESULT_SUCCESS;
    }
    Control2Button* control = &m_Buttons.m_Control;
    CatalogBase* list = m_pList;
    if (list != NULL && ::state::Mode<BsMenuCatalog>::GetState() != &BsMenuCatalog::State_ListInit) {
        // the list and the buttons do not take input at the same time
        const bool isBusy = list->IsDeciding() || list->m_IsListFading || m_IsDecided;
        if (isBusy) {
            control->m_Flags |= ButtonActionControl::DISABLED;
        } else {
            control->m_Flags &= ~ButtonActionControl::DISABLED;
        }
        m_Buttons.Update();
        m_pList->m_IsScrollBarStopped = control->IsSelectOkDone() || control->IsSelectOkOngoing() || m_IsDecided;
        m_pList->Update();
        if (m_pList->m_ScrollBar.m_IsPadModeEntered == true && !control->IsSelectOkDone() &&
            !control->IsSelectOkOngoing()) {
            control->UnselectCurrent();
        }
    } else {
        ButtonActionControl* book = &m_BookControl;
        const bool isBusy = book->IsSelectOkDone() || book->IsSelectOkOngoing() || m_IsDecided;
        if (isBusy) {
            control->m_Flags |= ButtonActionControl::DISABLED;
        } else {
            control->m_Flags &= ~ButtonActionControl::DISABLED;
        }
        m_Buttons.Update();
        const bool isBookBusy = control->IsSelectOkDone() || control->IsSelectOkOngoing() || m_IsDecided;
        if (isBookBusy) {
            book->m_Flags |= ButtonActionControl::DISABLED;
        } else {
            book->m_Flags &= ~ButtonActionControl::DISABLED;
        }
        book->ButtonActionControl::Update();
    }
    Call();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0021CF8C (name is ours)
void BsMenuCatalog::OrderLetterCallback(script::Phrase* phrase)
{
    phrase->SetWord2C0(s_OrderedItem.GetName(NULL), 0);
}

// 0x0021CFE0 slot 0x18
oml::framework::Result BsMenuCatalog::Finalize()
{
    if (m_Buttons.m_Control.GetPressedIndex() == 1) {
        BsMenuMgr::s_Unknown950D48 = m_pList->GetSelectedId();
        BsMenuMgr::s_Result = true;
    } else {
        BsMenuMgr::s_Unknown950D48 = -1;
        BsMenuMgr::s_Result = false;
    }
    m_BookLayout.UnbindAllAnimation();
    m_ListLayout.UnbindAllAnimation();
    m_TopLayout.UnbindAllAnimation();
    BsMenuMgr::s_Unknown950D23 = 1;
    if (m_pList != NULL) {
        m_pList->Finalize();
        delete m_pList;
        m_pList = NULL;
    }
    m_Buttons.Finalize();
    SelectBase::UnloadSortTable();
    if (m_pSearch != NULL) {
        m_pSearch->Finalize();
    }
    if (m_pSearch != NULL) {
        delete m_pSearch;
        m_pSearch = NULL;
    }
    if (g3d::IsRendering() == true) {
        g3d::EndRender();
    }
    BsMenuBg* bg = BsMenuBg::GetInstance();
    bg->m_TopKind = 0;
    bg->m_IsTopShown = false;
    audio::bgm::GetTrackMixer()->RemoveMix(audio::bgm::TrackMixer::MIX_UNKNOWN_30);
    s_Param.isBgChanged = false;
    return oml::framework::RESULT_SUCCESS;
}

// 0x0021D150 (name is ours)
s8 BsMenuCatalog::IsOrdered()
{
    return s_Param.isOrdered;
}

// 0x0021D160 (name after the RTTI)
BsMenuCatalog::BsMenuCatalog()
    : m_InitStep(0), m_NameRender(38), m_PriceRender(10), m_NotForSaleRender(15), m_UnitRender(12), m_pPriceText(NULL),
      m_pUnitText(NULL), m_pNotForSaleText(NULL), m_pList(NULL), m_SelectedId(-2), m_ListKind(LIST_NUM),
      m_Kind(KIND_NONE), m_CanOrder(0), m_pSkb(NULL), m_IsDialogOpen(false), m_IsSearchDone(false), m_IsDecided(true),
      m_IsSearch(false), m_pSearch(NULL)
{
    m_ItemIdList.Clear();
}

// 0x0021D380 slot 0x00
// 0x0021D370 (deleting dtor)
// 0x0077718C (thunk)
// 0x00777178 (deleting thunk)
BsMenuCatalog::~BsMenuCatalog()
{
    // (only the members are destroyed)
}

// 0x007EE028
template oml::framework::Process* oml::framework::Process::Create<BsMenuCatalog>();
