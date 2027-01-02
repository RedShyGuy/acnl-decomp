#include "Bs/dBsMenuCoolbox.h"
#include "ssys/ma/dVec3.h"

#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuBg.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "fgobj/fgobj_Extern.h"
#include "Item/dItemBundle.h"
#include "Item/item_Api.h"
#include "script/dChoiceStandard.h"
#include "script/dSys2DUiLabel.h"
#include "script/dScriptExtern.h"
#include "script/dWordFix.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvPlayer.h"

extern const nn::math::VEC3 VEC3_ZERO;

namespace {
// the node indices: the pockets are 0..15, then the island box
const s32 STOCK_FIRST_INDEX = 16;
const u32 POCKET_SLOT_NUM = 16;
// the choices (ChoiceItem::m_Data = the index into s_Actions)
const s32 CHOICE_DIVIDE = 0;
const s32 CHOICE_CANCEL = 1;
// BsMenuMgr::m_HandGrabTimer after a choice
const u8 HAND_GRAB_TIMER_CHOICE = 7;
} // namespace

// 0x00950858
BsMenuCoolbox* BsMenuCoolbox::s_pInstance;

// 0x0095085C
BsMenuCoolbox::ActionFunc BsMenuCoolbox::s_Actions[2] = {
    &BsMenuCoolbox::Action_Divide,
    &BsMenuCoolbox::Action_Cancel,
};

// 0x00849ED4
const BsMenuCoolbox::Info BsMenuCoolbox::s_StateInfos[6] = {
    {"入場", &BsMenuCoolbox::Trans_In, &BsMenuCoolbox::State_In},
    {"退場", &BsMenuCoolbox::Trans_Out, &BsMenuCoolbox::State_Out},
    {"監視処理", &BsMenuCoolbox::Trans_Main, &BsMenuCoolbox::State_Main},
    {"上部基底監視", &BsMenuCoolbox::Trans_UpperWatch, &BsMenuCoolbox::State_UpperWatch},
    {"選択待ち", &BsMenuCoolbox::Trans_Choice, &BsMenuCoolbox::State_Choice},
    {"何もしない", &BsMenuCoolbox::Trans_None, &BsMenuCoolbox::State_None},
};

// (inline) the stock and the window rest
inline bool BsMenuCoolbox::IsIdle()
{
    return m_Stock.IsIdle() && !m_Window.IsMoving();
}

// (inline) the node index of an empty slot on the side of a node index (-1: none)
inline s32 BsMenuCoolbox::FindEmptyIndex(s32 index)
{
    if (m_Stock.IsIconIndex(index)) {
        return m_Stock.GetEmptyIndex();
    }
    if (m_Window.IsPocketSlot(index)) {
        return m_Window.FindEmptySlot();
    }
    return -1;
}

// 0x0021D4CC 入場
void BsMenuCoolbox::State_In()
{
    if (IsIdle()) {
        m_IsBusy = false;
        Change(&BsMenuCoolbox::State_Main);
    }
}

// 0x0021D588 入場
void BsMenuCoolbox::Trans_In()
{
    m_Stock.StartIn();
    m_Window.RequestItemWinIn();
    BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_ITEM);
}

// 0x0021D5BC (name is ours)
void BsMenuCoolbox::BuildChoices(s32 index)
{
    script::ChoiceStandardItem* choice = &m_Choice;
    choice->GetWindow()->m_IsCursorRestored = true;
    nw::lyt::Pane* pane;
    if (m_Stock.IsIconIndex(index)) {
        pane = m_Stock.GetParentPane(index);
    } else if (m_Window.IsPocketSlot(index)) {
        pane = m_Window.GetIconParentPane(index);
    } else {
        pane = NULL;
    }
    choice->SetAttachPane(pane);
    ssys::ma::Vec3 position;
    m_Control.GetCurrentPosition(&position);
    choice->GetWindow()->m_AttachPosition = position;
    const SvFgName* item = GetItem(index);
    choice->GetWindow()->m_CanFlip = true;
    choice->SetTitle(script::WordFix<33>(*item, NULL));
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

// 0x0021D7CC 退場
void BsMenuCoolbox::State_Out()
{
    if (IsIdle()) {
        m_IsBusy = false;
        Stop();
        Change(&BsMenuCoolbox::State_None);
    }
}

// 0x0021D890 退場
void BsMenuCoolbox::Trans_Out()
{
    m_Stock.StartOut();
    m_Window.RequestItemWinOut();
    m_IsBusy = true;
    if (m_NameWindow.m_IsShown == true) {
        m_NameWindow.Hide();
    }
    BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_BACK);
}

// 0x0021D8EC 何もしない
void BsMenuCoolbox::State_None()
{
    // empty (in the original too)
}

// 0x0021D8F0 監視処理
void BsMenuCoolbox::State_Main()
{
    DragIconControl* control = &m_Control;
    // the name of the item under the cursor (a stack that can be divided keeps its name while it is chosen)
    DragIconControl::NameIndexFunc nameIndexFunc = &DragIconControl::GetNameIndex;
    const s32 selected = control->GetSelectedIndex();
    if (selected >= 0 && IsDivisible(GetItem(selected)) && FindEmptyIndex(selected) != -1) {
        nameIndexFunc = &DragIconControl::GetNameIndexSimple;
    }
    if (control->UpdateNameWindow(&m_NameWindow, &m_NameIndex, &m_PendingNameIndex, nameIndexFunc)) {
        if (m_Stock.IsIconIndex(m_NameIndex) || m_Window.IsPocketSlot(m_NameIndex)) {
            script::WordFix<40> name;
            if (m_Stock.IsIconIndex(m_NameIndex)) {
                static_cast<script::IWord&>(name).Copy(script::WordFix<33>(*m_Stock.GetItem(m_NameIndex), NULL));
            } else {
                m_Window.GetItemName(&name, m_NameIndex);
            }
            const s32 index = m_NameIndex;
            nw::lyt::Pane* pane;
            if (m_Stock.IsIconIndex(index)) {
                pane = m_Stock.GetParentPane(index);
            } else if (m_Window.IsPocketSlot(index)) {
                pane = m_Window.GetIconParentPane(index);
            } else {
                pane = NULL;
            }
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
            const u32 appearance = m_Window.IsPocketSlot(src) ? m_Window.GetAppearance(src) : 0;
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
                SetItem(src, &a, appearance);
                SetItem(dst, &b, m_Window.IsPocketSlot(dst) ? m_Window.GetAppearance(dst) : 0);
            } else {
                SetItem(src, &b, m_Window.IsPocketSlot(dst) ? m_Window.GetAppearance(dst) : 0);
                SetItem(dst, &a, appearance);
            }
            SoundMgr::PlaySound(se, control->GetCurrentPan());
            control->EndDrag(true, SE_SYS_ITEM_ICON_SET);
            if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) && m_Stock.IsIconIndex(src)) {
                SvPlayer* player = SvGetCurrentPlayer();
                if (player != NULL) {
                    u32 count = 1;
                    if (a.GetKind() == item::KIND_MT_FRUIT || a.GetKind() == item::KIND_GOOD_MT_FRUIT) {
                        count = a.Func76C9CC();
                    }
                    player->AddInitiativeProgress(SvInitiative::IslandImport, count);
                }
            }
        } else {
            const s32 pressed = control->GetPressedIndex();
            if (m_Stock.ChangePage(pressed)) {
                Change(&BsMenuCoolbox::State_UpperWatch);
                return;
            }
            if (IsDivisible(GetItem(pressed)) && FindEmptyIndex(pressed) != -1) {
                BuildChoices(pressed);
                Change(&BsMenuCoolbox::State_Choice);
                return;
            }
            control->UnselectCurrent();
            control->Reset();
            return;
        }
    } else if (control->IsSelectingOk()) {
        if (!((control->IsSelectOkDone() || control->IsSelectOkOngoing()) && control->m_pDropTarget != NULL)) {
            if (m_Stock.ChangeHolder(control->GetSelectedIndex())) {
                Change(&BsMenuCoolbox::State_UpperWatch);
            }
            return;
        }
    }
    if (m_Stock.m_Button.IsSelectOkDone()) {
        BsHandCursor* cursor = BsMenuMgr::Get()->m_pBsHandCursor;
        cursor->m_IsLocked = true;
        cursor->Disable();
        Change(&BsMenuCoolbox::State_Out);
    }
}

// 0x0021DFF0 何もしない
void BsMenuCoolbox::Trans_None()
{
    // empty (in the original too)
}

// 0x0021DFF4 監視処理
void BsMenuCoolbox::Trans_Main()
{
    if (m_NameWindow.IsWaiting()) {
        m_PendingNameIndex = -1;
        m_NameIndex = -1;
        if (m_NameWindow.m_IsShown == true) {
            m_NameWindow.Hide();
        }
    }
}

// 0x0021E048 (name is ours)
bool BsMenuCoolbox::CanDrop(s32, s32)
{
    return false;
}

// 0x0021E050 上部基底監視
void BsMenuCoolbox::State_UpperWatch()
{
    if (m_Stock.IsMainState() &&
        m_Control.IsSelectOkDone()) {
        m_Control.Reset();
        Change(&BsMenuCoolbox::State_Main);
    }
}

// 0x0021E0D0 上部基底監視
void BsMenuCoolbox::Trans_UpperWatch()
{
    // empty (in the original too)
}

// 0x0021E0D4 (name is ours)
void BsMenuCoolbox::Action_Cancel()
{
    m_Control.UnselectCurrent();
    m_Control.Reset();
    Change(&BsMenuCoolbox::State_Main);
}

// 0x0021E10C (name is ours)
void BsMenuCoolbox::OnDragStart(s32 index)
{
    const bool isPocket = s_pInstance->m_Window.IsPocketSlot(index);
    const bool isStock = s_pInstance->m_Stock.IsIconIndex(index);
    for (u32 i = 0; i < POCKET_SLOT_NUM; i++) {
        bool canBundle = false;
        if (isStock) {
            canBundle = CanBundleFruit(s_pInstance->GetItem(index), s_pInstance->GetItem(i));
        }
        bool isDropTarget;
        if (canBundle || isPocket) {
            isDropTarget = true;
        } else {
            isDropTarget = s_pInstance->GetItem(i)->IsEmpty();
        }
        s_pInstance->m_Window.GetIconNode(i)->m_IsDropTarget = isDropTarget;
    }
}

// 0x0021E2BC 選択待ち
void BsMenuCoolbox::State_Choice()
{
    script::ChoiceStandardItem* choice = &m_Choice;
    if (choice->GetWindow()->IsWaiting()) {
        const script::ChoiceItem* item = choice->CallGetChosenItem();
        choice->CallGetCursor();
        (this->*s_Actions[item->GetData()])();
        BsMenuMgr::s_pInstance->m_HandGrabTimer = HAND_GRAB_TIMER_CHOICE;
    }
}

// 0x0021E34C 選択待ち
void BsMenuCoolbox::Trans_Choice()
{
    // empty (in the original too)
}

// 0x0021E350 (name is ours)
void BsMenuCoolbox::Action_Divide()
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
        SetItem(empty, &piece, m_Window.IsPocketSlot(empty) ? m_Window.GetAppearance(empty) : 0);
        if (isLast) {
            SetItem(index, &piece, m_Window.IsPocketSlot(index) ? m_Window.GetAppearance(index) : 0);
        } else {
            SetItem(index, item, m_Window.IsPocketSlot(index) ? m_Window.GetAppearance(index) : 0);
        }
        SoundMgr::PlaySound(SE_SYS_ITEM_DIVIDE, control->GetCurrentPan());
    }
    control->UnselectCurrent();
    control->Reset();
    Change(&BsMenuCoolbox::State_Main);
}

// 0x0021E544 slot 0x30
oml::framework::Result BsMenuCoolbox::Draw()
{
    m_NameWindow.Draw();
    m_Window.Draw();
    m_Stock.ChangeListBase::Draw();
    m_Control.DrawDraggedIcons();
    m_Choice.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0021E58C slot 0x0C
oml::framework::Result BsMenuCoolbox::Initialize()
{
    m_ItemKind = m_Kind == BsMenuMgr::MENU_COOLBOX_1 ? ItemDragWindow::KIND_STORAGE_4 : ItemDragWindow::KIND_STORAGE_3;
    bool isRead = m_Stock.ReadArchive();
    isRead &= m_Window.ReadArchives(m_ItemKind);
    if (!(m_NameWindow.ReadArchive() & isRead)) {
        return oml::framework::RESULT_RETRY;
    }
    switch (m_InitStep) {
    case 0:
        m_Window.m_IsDragEnabled = false;
        if (!m_Window.Setup(m_ItemKind, false)) {
            return oml::framework::RESULT_RETRY;
        }
        m_Stock.m_HasHolders = false;
        break;
    case 1:
        if (!m_Stock.Setup(STOCK_FIRST_INDEX, &m_Window.m_IconReader)) {
            return oml::framework::RESULT_RETRY;
        }
        if (m_ItemKind == ItemDragWindow::KIND_STORAGE_4) {
            // the pockets with items that cannot be stored are disabled
            for (u32 i = 0; i < POCKET_SLOT_NUM; i++) {
                if (IsRentalItem(GetItem(i))) {
                    m_Window.SetIconDisabled(i, true);
                }
            }
        }
        break;
    case 2:
        m_NameWindow.Setup(NULL);
        m_Choice.SetupTextBoxes(m_NameWindow.m_IsArchiveRead ? &m_NameWindow.m_Reader : NULL);
        m_Control.InitializeDrag();
        m_Control.m_pCanDrop = &BsMenuCoolbox::CanDrop;
        if (m_ItemKind == ItemDragWindow::KIND_STORAGE_3) {
            m_Control.m_pOnDragStart = &BsMenuCoolbox::OnDragStart;
        }
        m_Window.m_IconGroup.m_IsTapEnabled = true;
        m_Stock.m_IconGroup.m_IsDropEnabled = m_ItemKind == ItemDragWindow::KIND_STORAGE_4;
        m_Stock.m_IconGroup.m_IsTapEnabled = true;
        m_Control.AddGroup(&m_Window.m_IconGroup);
        m_Control.AddGroup(&m_Stock.m_PageGroup);
        m_Control.AddGroup(&m_Stock.m_IconGroup);
        Start("BsMenuCoolbox", s_StateInfos, 6);
        s_pInstance = this;
        m_InitStep++;
        // fall through
    default:
        return oml::framework::RESULT_SUCCESS;
    }
    m_InitStep++;
    return oml::framework::RESULT_RETRY;
}

// 0x0021E878 slot 0x24
oml::framework::Result BsMenuCoolbox::Calc()
{
    ButtonActionControl* button = &m_Stock.m_Button;
    const bool isBusy = m_IsBusy || button->IsSelectOkDone() || button->IsSelectOkOngoing();
    DragIconControl* control = &m_Control;
    if (isBusy) {
        control->SetFlags(ButtonActionControl::DISABLED, true);
    } else {
        control->SetFlags(ButtonActionControl::DISABLED, false);
    }
    control->DragIconControl::Update();
    m_Window.Update();
    const bool isWindowDisabled = m_IsBusy || control->IsSelectOkDone() || control->IsSelectOkOngoing() ||
                                  control->m_IsDragging;
    if (isWindowDisabled) {
        m_Window.m_Control.SetFlags(ButtonActionControl::DISABLED, true);
    } else {
        m_Window.m_Control.SetFlags(ButtonActionControl::DISABLED, false);
    }
    const bool isButtonDisabled = m_IsBusy || control->IsSelectOkDone() || control->IsSelectOkOngoing() ||
                                  control->m_IsDragging;
    if (isButtonDisabled) {
        button->SetFlags(ButtonActionControl::DISABLED, true);
    } else {
        button->SetFlags(ButtonActionControl::DISABLED, false);
    }
    m_Stock.ChangeListBase::Update();
    Call();
    m_NameWindow.Update();
    m_Choice.Run();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0021EA68 slot 0x18
oml::framework::Result BsMenuCoolbox::Finalize()
{
    m_Control.Finalize();
    m_Stock.ChangeListBase::Finalize();
    m_Window.Finalize();
    m_NameWindow.Finalize();
    m_Choice.Finalize();
    BsMenuMgr::s_Result = true;
    BsMenuMgr::Get()->m_pBsHandCursor->m_IsLocked = false;
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x0021EADC (name is ours)
void BsMenuCoolbox::SetItem(s32 index, const SvFgName* item, u32 appearance)
{
    if (m_Stock.IsIconIndex(index)) {
        m_Stock.SetItem(index, item);
        m_Stock.UpdateIcon(index);
        return;
    }
    if (m_Window.IsPocketSlot(index)) {
        m_Window.SetPocketItem(index, item, appearance);
        m_Window.UpdateIcon(index);
    }
}

// 0x0021EB68 (name after the RTTI)
BsMenuCoolbox::BsMenuCoolbox()
    : m_NameIndex(-1), m_PendingNameIndex(-1), m_IsBusy(true), m_InitStep(0), m_ItemKind(ItemDragWindow::KIND_NONE)
{
}

// 0x0021EC20 slot 0x00
// 0x0021EC10 (deleting dtor)
// 0x007771B0 (thunk)
// 0x0077719C (deleting thunk)
BsMenuCoolbox::~BsMenuCoolbox()
{
    // (only the members are destroyed)
}

// 0x00713FDC
const SvFgName* BsMenuCoolbox::GetItem(s32 index)
{
    if (m_Stock.IsIconIndex(index)) {
        return m_Stock.GetItem(index);
    }
    if (m_Window.IsPocketSlot(index)) {
        return m_Window.GetItem(index);
    }
    return &SvFgName::s_Empty;
}
