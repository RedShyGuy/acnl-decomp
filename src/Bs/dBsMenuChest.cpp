#include "Bs/dBsMenuChest.h"

#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuBg.h"
#include "Bs/dBsMenuItemExtern.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "Change/dChangeStockItem.h"
#include "Change/dChangeStockWarehouse.h"
#include "Item/dItemBundle.h"
#include "script/dChoiceStandard.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DUiLabel.h"
#include "script/dWordFix.h"
#include "sead/seadNew.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvMail.h"

extern const nn::math::VEC3 VEC3_ZERO;

namespace {
// the node indices: the pockets are 0..15, then the storage
const s32 STOCK_FIRST_INDEX = 16;
const u32 POCKET_SLOT_NUM = 16;
// the choices (ChoiceItem::m_Data = the index into s_Actions)
const s32 CHOICE_DIVIDE = 0;
const s32 CHOICE_CANCEL = 1;
// BsMenuMgr::m_HandGrabTimer after a choice
const u8 HAND_GRAB_TIMER_CHOICE = 7;
} // namespace

// 0x00950848
BsMenuChest::ActionFunc BsMenuChest::s_Actions[2] = {
    &BsMenuChest::Action_Divide,
    &BsMenuChest::Action_Cancel,
};

// 0x00849E00
const BsMenuChest::Info BsMenuChest::s_StateInfos[6] = {
    {"入場", &BsMenuChest::Trans_In, &BsMenuChest::State_In},
    {"退場", &BsMenuChest::Trans_Out, &BsMenuChest::State_Out},
    {"監視処理", &BsMenuChest::Trans_Main, &BsMenuChest::State_Main},
    {"上部基底監視", &BsMenuChest::Trans_UpperWatch, &BsMenuChest::State_UpperWatch},
    {"選択肢", &BsMenuChest::Trans_Choice, &BsMenuChest::State_Choice},
    {"何もしない", &BsMenuChest::Trans_None, &BsMenuChest::State_None},
};

// (inline) the storage and the window rest
DECOMP_ALWAYS_INLINE bool BsMenuChest::IsIdle()
{
    return m_pStock->IsIdle() && !m_Window.IsMoving();
}

// (inline) the node index of an empty slot on the side of a node index (-1: none)
DECOMP_ALWAYS_INLINE s32 BsMenuChest::FindEmptyIndex(s32 index)
{
    if (m_pStock->IsIconIndex(index)) {
        return m_pStock->GetEmptyIndex();
    }
    if (m_Window.IsPocketSlot(index)) {
        return m_Window.FindEmptySlot();
    }
    return -1;
}

// 0x001C2FEC 入場
void BsMenuChest::State_In()
{
    if (IsIdle()) {
        m_IsBusy = false;
        Change(&BsMenuChest::State_Main);
    }
}

// 0x001C3044 入場
void BsMenuChest::Trans_In()
{
    m_pStock->StartIn();
    m_Window.RequestItemWinIn();
    BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_ITEM);
    if (m_Arg == BsMenuMgr::MENU_CHEST_1) {
        SoundMgr::PlaySound(SE_SYS_GARAGE_SHUTTER_OPEN, 0.0f);
    }
}

// 0x001C309C (name is ours)
void BsMenuChest::BuildChoices(s32 index)
{
    script::ChoiceStandardItem* choice = &m_Choice;
    choice->m_Window.m_IsCursorRestored = true;
    nw::lyt::Pane* pane;
    if (m_pStock->IsIconIndex(index)) {
        pane = m_pStock->GetParentPane(index);
    } else if (m_Window.IsPocketSlot(index)) {
        pane = m_Window.GetIconParentPane(index);
    } else {
        pane = NULL;
    }
    choice->m_Window.m_pAttachPane = pane;
    nn::math::VEC3 position;
    m_Control.GetCurrentPosition(&position);
    choice->m_Window.m_AttachPosition = position;
    const SvFgName* item = GetItem(index);
    choice->m_Window.m_CanFlip = true;
    choice->SetTitle(item->GetName(NULL));
    const char file[12] = "SYS_2D_UI";
    script::ChoiceItemData choices[script::ChoiceStandardItem::ITEM_NUM];
    choices[0].SetLabel(file, IsMtFruit(item) ? SYS_2D_UI_GRAB_ONE : SYS_2D_UI_GRAB_TEN, 0, 0, CHOICE_DIVIDE,
                        script::ChoiceItem::KIND_SELECT_ITEM);
    choices[1].SetLabel(file, SYS_2D_UI_QUIT, 0, 0, CHOICE_CANCEL, script::ChoiceItem::KIND_CANCEL);
    choice->Start(2, 1);
    for (s32 i = 0; i < 2; i++) {
        choice->SetItem(i, &choices[i]);
    }
    choice->Stop();
    choice->CallBegin(NULL, NULL, NULL);
}

// 0x001C32B8 退場
void BsMenuChest::State_Out()
{
    if (IsIdle()) {
        m_IsBusy = false;
        Stop();
        Change(&BsMenuChest::State_None);
    }
}

// 0x001C3318 退場
void BsMenuChest::Trans_Out()
{
    if (m_Arg == BsMenuMgr::MENU_CHEST_1) {
        SoundMgr::PlaySound(SE_SYS_GARAGE_SHUTTER_CLOSE, 0.0f);
    }
    m_pStock->StartOut();
    m_Window.RequestItemWinOut();
    m_IsBusy = true;
    if (m_NameWindow.m_IsShown == true) {
        m_NameWindow.Hide();
    }
    BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_BACK);
}

// 0x001C3394 何もしない
void BsMenuChest::State_None()
{
    // empty (in the original too)
}

// 0x001C3398 監視処理
void BsMenuChest::State_Main()
{
    DragIconControl* control = &m_Control;
    // the name of the item under the cursor (a stack that can be divided keeps its name while it is chosen)
    DragIconControl::NameIndexFunc nameIndexFunc = &DragIconControl::GetNameIndex;
    const s32 selected = control->GetSelectedIndex();
    if (selected >= 0 && IsDivisible(GetItem(selected)) && FindEmptyIndex(selected) != -1) {
        nameIndexFunc = &DragIconControl::GetNameIndexSimple;
    }
    if (control->UpdateNameWindow(&m_NameWindow, &m_NameIndex, &m_PendingNameIndex, nameIndexFunc)) {
        if (m_pStock->IsIconIndex(m_NameIndex) || m_Window.IsPocketSlot(m_NameIndex)) {
            const SvFgName* item = GetItem(m_NameIndex);
            const s32 index = m_NameIndex;
            nw::lyt::Pane* pane;
            if (m_pStock->IsIconIndex(index)) {
                pane = m_pStock->GetParentPane(index);
            } else if (m_Window.IsPocketSlot(index)) {
                pane = m_Window.GetIconParentPane(index);
            } else {
                pane = NULL;
            }
            const script::WordFix<33> name = item->GetName(NULL);
            m_NameWindow.Open(&name, pane, &VEC3_ZERO);
        } else {
            m_PendingNameIndex = -1;
            m_NameIndex = -1;
        }
    }
    if (control->IsSelectOkDone()) {
        if (control->IsSelectOkDone() && control->m_pDropTarget != NULL) {
            // an item was dropped onto another one: bundled or swapped
            const s32 src = control->GetCurrentIndex();
            const s32 dst = control->GetDropTargetIndex();
            SvFgName a(*GetItem(src));
            SvFgName b(*GetItem(dst));
            SeID se;
            bool isBundled = true;
            if (CanBundleMoneyBags(&a, &b)) {
                BundleMoneyBags(&a, &b);
                se = SE_SYS_ITEM_MONEY_BUNDLE;
            } else if (CanBundleTurnips(&a, &b)) {
                BundleTurnips(&a, &b);
                se = SE_SYS_ITEM_BUNDLE;
            } else if (CanBundleFruit(&a, &b)) {
                BundleFruit(&a, &b);
                se = SE_SYS_ITEM_BUNDLE;
            } else if (CanBundlePapers(&a, &b)) {
                BundlePapers(&a, &b);
                se = SE_SYS_ITEM_BUNDLE;
            } else {
                isBundled = false;
                se = SE_SYS_ITEM_ICON_SET;
            }
            if (isBundled) {
                SetItem(src, &a);
                SetItem(dst, &b);
            } else {
                SetItem(src, &b);
                SetItem(dst, &a);
            }
            control->EndDrag(true, se);
        } else {
            const s32 pressed = control->GetPressedIndex();
            if (m_pStock->ChangePage(pressed)) {
                Change(&BsMenuChest::State_UpperWatch);
                return;
            }
            if (IsDivisible(GetItem(pressed)) && FindEmptyIndex(pressed) != -1) {
                BuildChoices(pressed);
                Change(&BsMenuChest::State_Choice);
                return;
            }
            control->UnselectCurrent();
            control->Reset();
            return;
        }
    } else if (control->IsSelectingOk()) {
        if (!((control->IsSelectOkDone() || control->IsSelectOkOngoing()) && control->m_pDropTarget != NULL)) {
            if (m_pStock->ChangeHolder(control->GetSelectedIndex())) {
                Change(&BsMenuChest::State_UpperWatch);
            }
            return;
        }
    }
    if (m_pStock->m_Button.IsSelectOkDone()) {
        BsHandCursor* cursor = BsMenuMgr::Get()->m_pBsHandCursor;
        cursor->m_Unknown0x4D7 = true;
        cursor->Disable();
        Change(&BsMenuChest::State_Out);
    }
}

// 0x001C38E0 何もしない
void BsMenuChest::Trans_None()
{
    // empty (in the original too)
}

// 0x001C38E4 監視処理
void BsMenuChest::Trans_Main()
{
    if (m_NameWindow.IsWaiting()) {
        m_PendingNameIndex = -1;
        m_NameIndex = -1;
        if (m_NameWindow.m_IsShown == true) {
            m_NameWindow.Hide();
        }
    }
}

// 0x001C393C (name is ours)
bool BsMenuChest::CanDrop(s32, s32)
{
    return false;
}

// 0x001C3944 上部基底監視
void BsMenuChest::State_UpperWatch()
{
    if (m_pStock->::state::Mode<ChangeListBase>::GetState() == &ChangeListBase::State_Main &&
        m_Control.IsSelectOkDone()) {
        m_Control.Reset();
        Change(&BsMenuChest::State_Main);
    }
}

// 0x001C39C8 上部基底監視
void BsMenuChest::Trans_UpperWatch()
{
    // empty (in the original too)
}

// 0x001C39CC (name is ours)
void BsMenuChest::Action_Cancel()
{
    m_Control.UnselectCurrent();
    m_Control.Reset();
    Change(&BsMenuChest::State_Main);
}

// 0x001C3A04 選択肢
void BsMenuChest::State_Choice()
{
    script::ChoiceStandardItem* choice = &m_Choice;
    if (choice->m_Window.IsWaiting()) {
        const script::ChoiceItem* item = choice->CallGetChosenItem();
        choice->CallGetCursor();
        (this->*s_Actions[item->m_Data])();
        BsMenuMgr::s_pInstance->m_HandGrabTimer = HAND_GRAB_TIMER_CHOICE;
    }
}

// 0x001C3A94 選択肢
void BsMenuChest::Trans_Choice()
{
    // empty (in the original too)
}

// 0x001C3A98 (name is ours)
void BsMenuChest::Action_Divide()
{
    DragIconControl* control = &m_Control;
    const s32 index = control->GetPressedIndex();
    SvFgName* item = const_cast<SvFgName*>(GetItem(index));
    bool isLast = false;
    const s32 empty = FindEmptyIndex(index);
    if (empty != -1) {
        u16 id;
        if (IsTurnips(GetItem(index))) {
            id = SvFgName::NAME_10_TURNIPS;
            if (!item->ToSmallerTurnipStack()) {
                isLast = true;
            }
        } else {
            id = GetSingleFruitId(item);
            if (item->DecreaseMtFruitCount() == true) {
                isLast = true;
            }
        }
        SvFgName piece(static_cast<SvFgName::ID>(id));
        SetItem(empty, &piece);
        if (isLast) {
            SetItem(index, &piece);
        } else {
            SetItem(index, item);
        }
        SoundMgr::PlaySound(SE_SYS_ITEM_DIVIDE, control->GetCurrentPan());
    }
    control->UnselectCurrent();
    control->Reset();
    Change(&BsMenuChest::State_Main);
}

// 0x001C3C24 slot 0x30
oml::framework::Result BsMenuChest::Draw()
{
    m_NameWindow.Draw();
    m_Window.Draw();
    m_pStock->Draw();
    m_Control.DrawDraggedIcons();
    m_Choice.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x001C3C70 slot 0x0C
oml::framework::Result BsMenuChest::Initialize()
{
    if (m_pStock == NULL) {
        if (m_Arg == BsMenuMgr::MENU_CHEST) {
            m_pStock = new (std::nothrow) ChangeStockItem();
        } else if (m_Arg == BsMenuMgr::MENU_CHEST_1) {
            m_pStock = new (std::nothrow) ChangeStockWarehouse();
        } else {
            m_pStock = new (std::nothrow) ChangeStockItem();
        }
    }
    bool isRead = m_pStock->ReadArchive();
    isRead &= m_Window.ReadArchives(ItemDragWindow::KIND_CHEST);
    if (!(m_NameWindow.ReadArchive() & isRead)) {
        return oml::framework::RESULT_RETRY;
    }
    switch (m_InitStep) {
    case 0:
        m_Window.m_IsDragEnabled = false;
        if (!m_Window.Setup(ItemDragWindow::KIND_CHEST, false)) {
            return oml::framework::RESULT_RETRY;
        }
        break;
    case 1:
        if (!m_pStock->Setup(STOCK_FIRST_INDEX, &m_Window.m_IconReader)) {
            return oml::framework::RESULT_RETRY;
        }
        // the pockets with items that cannot be stored are disabled
        for (u32 i = 0; i < POCKET_SLOT_NUM; i++) {
            const SvFgName* item = GetItem(i);
            if ((!item->IsEmpty() && !Func769230(item) && !Func769190(item)) || m_Window.GetAppearance(i) != 0) {
                m_Window.SetIconDisabled(i, true);
            }
        }
        break;
    case 2:
        m_NameWindow.Setup(NULL);
        m_Choice.SetupTextBoxes(m_NameWindow.m_IsArchiveRead ? &m_NameWindow.m_Reader : NULL);
        m_Control.InitializeDrag();
        m_Control.m_pCanDrop = &BsMenuChest::CanDrop;
        m_Window.m_IconGroup.m_IsTapEnabled = true;
        m_pStock->m_IconGroup.m_IsTapEnabled = true;
        m_Control.AddGroup(&m_Window.m_IconGroup);
        m_Control.AddGroup(&m_pStock->m_HolderGroup);
        m_Control.AddGroup(&m_pStock->m_PageGroup);
        m_Control.AddGroup(&m_pStock->m_IconGroup);
        Start("BsMenuChest", s_StateInfos, 6);
        m_InitStep++;
        // fall through
    default:
        return oml::framework::RESULT_SUCCESS;
    }
    m_InitStep++;
    return oml::framework::RESULT_RETRY;
}

// 0x001C3FF8 slot 0x24
oml::framework::Result BsMenuChest::Calc()
{
    if ((BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) && !FUN_006ab450()) {
        Change(&BsMenuChest::State_Out);
        FUN_006ab3f4(true);
    }
    ButtonActionControl* button = &m_pStock->m_Button;
    const bool isBusy = m_IsBusy || button->IsSelectOkDone() || button->IsSelectOkOngoing();
    DragIconControl* control = &m_Control;
    if (isBusy) {
        control->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        control->m_Flags &= ~ButtonActionControl::DISABLED;
    }
    control->DragIconControl::Update();
    const bool isWindowDisabled = m_IsBusy || control->IsSelectOkDone() || control->IsSelectOkOngoing() ||
                                  control->m_IsDragging;
    if (isWindowDisabled) {
        m_Window.m_Control.m_Flags |= ButtonActionControl::DISABLED;
    } else {
        m_Window.m_Control.m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_Window.Update();
    const bool isButtonDisabled = m_IsBusy || control->IsSelectOkDone() || control->IsSelectOkOngoing() ||
                                  control->m_IsDragging;
    ButtonActionControl* stockButton = &m_pStock->m_Button;
    if (isButtonDisabled) {
        stockButton->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        stockButton->m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_pStock->Update();
    Call();
    m_NameWindow.Update();
    m_Choice.Run();
    return oml::framework::RESULT_SUCCESS;
}

// 0x001C424C slot 0x18
oml::framework::Result BsMenuChest::Finalize()
{
    m_Control.Finalize();
    m_Window.Finalize();
    m_NameWindow.Finalize();
    m_Choice.Finalize();
    if (m_pStock != NULL) {
        m_pStock->Finalize();
        delete m_pStock;
        m_pStock = NULL;
    }
    BsMenuMgr::s_Result = true;
    BsMenuMgr::Get()->m_pBsHandCursor->m_Unknown0x4D7 = false;
    return oml::framework::RESULT_SUCCESS;
}

// 0x001C42DC (name is ours)
void BsMenuChest::SetItem(s32 index, const SvFgName* item)
{
    if (m_pStock->IsIconIndex(index)) {
        m_pStock->SetItem(index, item);
        m_pStock->UpdateIcon(index);
        return;
    }
    if (m_Window.IsPocketSlot(index)) {
        m_Window.SetPocketItem(index, item, 0);
        m_Window.UpdateIcon(index);
    }
}

// 0x001C4378 (name after the RTTI)
BsMenuChest::BsMenuChest() : m_pStock(NULL), m_NameIndex(-1), m_PendingNameIndex(-1), m_IsBusy(true), m_InitStep(0)
{
}

// 0x001C44AC slot 0x00
// 0x001C4424 (deleting dtor)
// 0x00777070 (thunk)
// 0x00776FE8 (deleting thunk)
BsMenuChest::~BsMenuChest()
{
    // (only the members are destroyed)
}

// 0x007EC7B0
template oml::framework::Process* oml::framework::Process::Create<BsMenuChest>();
