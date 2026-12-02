#include "Bs/dBsMenuRentalHaniwa.h"

#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuBg.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "netgame/netgame_Api.h"
#include "script/dScriptExtern.h"
#include "script/dWordFix.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "Sv/dSvPlayer.h"

extern const nn::math::VEC3 VEC3_ZERO;

namespace {
// the node indices: the pockets are 0..15, then the box
const s32 STOCK_FIRST_INDEX = 16;
const u32 POCKET_SLOT_NUM = 16;
} // namespace

// 0x0095102C
BsMenuRentalHaniwa* BsMenuRentalHaniwa::s_pInstance;

// 0x00853CD8
const BsMenuRentalHaniwa::Info BsMenuRentalHaniwa::s_StateInfos[4] = {
    {"入場", &BsMenuRentalHaniwa::Trans_In, &BsMenuRentalHaniwa::State_In},
    {"退場", &BsMenuRentalHaniwa::Trans_Out, &BsMenuRentalHaniwa::State_Out},
    {"監視処理", &BsMenuRentalHaniwa::Trans_Main, &BsMenuRentalHaniwa::State_Main},
    {"何もしない", &BsMenuRentalHaniwa::Trans_None, &BsMenuRentalHaniwa::State_None},
};

// (inline) the box and the window rest
DECOMP_ALWAYS_INLINE bool BsMenuRentalHaniwa::IsIdle()
{
    return m_Stock.GetState() == &ChangeRentalBase::State_Idle && !m_Window.IsMoving();
}

// (inline) the item is put into the slot of a node index and its icon is drawn again
DECOMP_ALWAYS_INLINE void BsMenuRentalHaniwa::SetItem(s32 index, const SvFgName* item)
{
    if (m_Stock.IsIconIndex(index)) {
        m_Stock.SetItem(index, item);
        m_Stock.UpdateIcon(index);
        return;
    }
    if (m_Window.IsPocketSlot(index)) {
        m_Window.SetPocketItem(index, item, 0);
        m_Window.UpdateIcon(index);
    }
}

// 0x002DD0C8 入場
void BsMenuRentalHaniwa::State_In()
{
    if (IsIdle()) {
        m_IsBusy = false;
        ChangeInline(&BsMenuRentalHaniwa::State_Main);
    }
}

// 0x002DD244 入場
void BsMenuRentalHaniwa::Trans_In()
{
    m_Stock.StartIn();
    m_Window.RequestItemWinIn();
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_ITEM);
    } else {
        BsMenuBg::s_pInstance->ChangeBg(BsMenuBg::KIND_ISLAND_PATTERN);
    }
}

// 0x002DD294 退場
void BsMenuRentalHaniwa::State_Out()
{
    if (IsIdle()) {
        m_IsBusy = false;
        Stop();
        ChangeInline(&BsMenuRentalHaniwa::State_None);
    }
}

// 0x002DD414 退場
void BsMenuRentalHaniwa::Trans_Out()
{
    m_Stock.StartOut();
    m_Window.RequestItemWinOut();
    m_IsBusy = true;
    if (m_NameWindow.m_IsShown == true) {
        m_NameWindow.Hide();
    }
    BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_BACK);
}

// 0x002DD470 何もしない
void BsMenuRentalHaniwa::State_None()
{
    // empty (in the original too)
}

// 0x002DD474 監視処理
void BsMenuRentalHaniwa::State_Main()
{
    DragIconControl* control = &m_Control;
    // the name of the item under the cursor
    if (control->UpdateNameWindow(&m_NameWindow, &m_NameIndex, &m_PendingNameIndex, &DragIconControl::GetNameIndex)) {
        if (m_Stock.IsIconIndex(m_NameIndex) || m_Window.IsPocketSlot(m_NameIndex)) {
            const SvFgName* item = GetItem(m_NameIndex);
            const s32 index = m_NameIndex;
            nw::lyt::Pane* pane;
            if (m_Stock.IsIconIndex(index)) {
                pane = m_Stock.GetParentPane(index);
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
    if (control->IsSelectOkDone() && control->IsSelectOkDone() && control->m_pDropTarget != NULL) {
        // an item was dropped onto another one: they are swapped
        const SvFgName a(*GetItem(control->GetCurrentIndex()));
        const s32 src = control->GetCurrentIndex();
        const SvFgName* b = GetItem(control->GetDropTargetIndex());
        SetItem(src, b);
        SetItem(control->GetDropTargetIndex(), &a);
        SoundMgr::PlaySound(SE_SYS_ITEM_ICON_SET, control->GetCurrentPan());
        control->EndDrag(true, SE_SYS_ITEM_ICON_SET);
    }
    if (m_Stock.m_Button.IsSelectOkDone()) {
        BsHandCursor* cursor = BsMenuMgr::Get()->m_pBsHandCursor;
        cursor->m_Unknown0x4D7 = true;
        cursor->Disable();
        ChangeInline(&BsMenuRentalHaniwa::State_Out);
    }
}

// 0x002DD8A8 何もしない
void BsMenuRentalHaniwa::Trans_None()
{
    // empty (in the original too)
}

// 0x002DD8AC 監視処理
void BsMenuRentalHaniwa::Trans_Main()
{
    if (m_NameWindow.IsWaiting()) {
        m_PendingNameIndex = -1;
        m_NameIndex = -1;
        if (m_NameWindow.m_IsShown == true) {
            m_NameWindow.Hide();
        }
    }
}

// 0x002DD900 (name is ours)
bool BsMenuRentalHaniwa::CanDrop(s32, s32)
{
    return false;
}

// 0x002DD908 (name is ours)
void BsMenuRentalHaniwa::OnDragStart(s32 index)
{
    const SvFgName* item = s_pInstance->GetItem(index);
    s_pInstance->m_Stock.m_IconGroup.m_IsDropEnabled = IsRentalItem(item);
    const bool isStock = s_pInstance->m_Stock.IsIconIndex(index);
    for (u32 i = 0; i < POCKET_SLOT_NUM; i++) {
        BsMenuRentalHaniwa* menu = s_pInstance;
        const SvFgName* pocket;
        if (menu->m_Stock.IsIconIndex(i)) {
            pocket = menu->m_Stock.GetItem(i);
        } else if (menu->m_Window.IsPocketSlot(i)) {
            pocket = menu->m_Window.GetItem(i);
        } else {
            pocket = &SvFgName::s_Empty;
        }
        const bool accepts = !isStock || pocket->IsEmpty() || IsRentalItem(pocket);
        s_pInstance->m_Window.GetIconNode(i)->m_IsDropTarget = accepts;
    }
}

// 0x002DDA10 slot 0x30
oml::framework::Result BsMenuRentalHaniwa::Draw()
{
    m_NameWindow.Draw();
    m_Window.Draw();
    m_Stock.Draw();
    m_Control.DrawDraggedIcons();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DDA4C slot 0x0C
oml::framework::Result BsMenuRentalHaniwa::Initialize()
{
    bool isRead = m_Stock.ReadArchive();
    isRead &= m_Window.ReadArchives(ItemDragWindow::KIND_STORAGE_4);
    if (!(m_NameWindow.ReadArchive() & isRead)) {
        return oml::framework::RESULT_RETRY;
    }
    switch (m_InitStep) {
    case 0:
        m_Window.m_IsDragEnabled = false;
        if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
            if (!m_Window.Setup(ItemDragWindow::KIND_STORAGE_3, false)) {
                return oml::framework::RESULT_RETRY;
            }
        } else {
            if (!m_Window.Setup(ItemDragWindow::KIND_STORAGE_4, false)) {
                return oml::framework::RESULT_RETRY;
            }
        }
        m_InitStep++;
        return oml::framework::RESULT_RETRY;
    case 1:
        if (!m_Stock.Setup(STOCK_FIRST_INDEX, &m_Window.m_IconReader)) {
            return oml::framework::RESULT_RETRY;
        }
        m_InitStep++;
        // fall through
    case 2:
        m_NameWindow.Setup(NULL);
        m_Control.InitializeDrag();
        m_Control.m_pCanDrop = &BsMenuRentalHaniwa::CanDrop;
        m_Control.m_pOnDragStart = &BsMenuRentalHaniwa::OnDragStart;
        m_Window.m_IconGroup.m_IsTapEnabled = false;
        m_Control.AddGroup(&m_Window.m_IconGroup);
        m_Control.AddGroup(&m_Stock.m_IconGroup);
        // the tools in the box at the start
        m_ToolsInBox = 0;
        for (u32 i = 0; i < ChangeStockRental::ICON_NUM; i++) {
            const SvFgName* item = GetItem(STOCK_FIRST_INDEX + i);
            if (!item->IsEmpty()) {
                switch (GetFgNameId(item)) {
                case SvFgName::NAME_RENTAL_WET_SUIT:
                    m_ToolsInBox |= TOOL_WET_SUIT;
                    break;
                case SvFgName::NAME_RENTAL_AXE:
                    m_ToolsInBox |= TOOL_AXE;
                    break;
                case SvFgName::NAME_RENTAL_NET:
                    m_ToolsInBox |= TOOL_NET;
                    break;
                case SvFgName::NAME_RENTAL_ROD:
                    m_ToolsInBox |= TOOL_ROD;
                    break;
                case SvFgName::NAME_RENTAL_SHOVEL:
                    m_ToolsInBox |= TOOL_SHOVEL;
                    break;
                case SvFgName::NAME_RENTAL_CAN:
                    m_ToolsInBox |= TOOL_CAN;
                    break;
                case SvFgName::NAME_RENTAL_SLINGSHOT:
                    m_ToolsInBox |= TOOL_SLINGSHOT;
                    break;
                }
            }
        }
        Start("BsMenuRentalHaniwa", s_StateInfos, 4);
        s_pInstance = this;
        m_InitStep++;
        // fall through
    default:
        return oml::framework::RESULT_SUCCESS;
    }
}

// 0x002DDD94 slot 0x24
oml::framework::Result BsMenuRentalHaniwa::Calc()
{
    ButtonActionControl* button = &m_Stock.m_Button;
    const bool isBusy = m_IsBusy || button->IsSelectOkDone() || button->IsSelectOkOngoing();
    DragIconControl* control = &m_Control;
    if (isBusy) {
        control->m_Flags |= ButtonActionControl::DISABLED;
    } else {
        control->m_Flags &= ~ButtonActionControl::DISABLED;
    }
    control->DragIconControl::Update();
    m_Window.Update();
    const bool isButtonDisabled = m_IsBusy || control->IsSelectOkDone() || control->IsSelectOkOngoing() ||
                                  control->m_IsDragging;
    if (isButtonDisabled) {
        m_Stock.m_Button.m_Flags |= ButtonActionControl::DISABLED;
    } else {
        m_Stock.m_Button.m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_Stock.Update();
    Call();
    m_NameWindow.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DDF1C slot 0x18
oml::framework::Result BsMenuRentalHaniwa::Finalize()
{
    m_Control.Finalize();
    m_Stock.Finalize();
    m_Window.Finalize();
    m_NameWindow.Finalize();
    // the tools still in the box
    for (u32 i = 0; i < ChangeStockRental::ICON_NUM; i++) {
        const SvFgName* item = GetItem(STOCK_FIRST_INDEX + i);
        if (!item->IsEmpty()) {
            switch (GetFgNameId(item)) {
            case SvFgName::NAME_RENTAL_WET_SUIT:
                m_ToolsInBox &= ~TOOL_WET_SUIT;
                break;
            case SvFgName::NAME_RENTAL_AXE:
                m_ToolsInBox &= ~TOOL_AXE;
                break;
            case SvFgName::NAME_RENTAL_NET:
                m_ToolsInBox &= ~TOOL_NET;
                break;
            case SvFgName::NAME_RENTAL_ROD:
                m_ToolsInBox &= ~TOOL_ROD;
                break;
            case SvFgName::NAME_RENTAL_SHOVEL:
                m_ToolsInBox &= ~TOOL_SHOVEL;
                break;
            case SvFgName::NAME_RENTAL_CAN:
                m_ToolsInBox &= ~TOOL_CAN;
                break;
            case SvFgName::NAME_RENTAL_SLINGSHOT:
                m_ToolsInBox &= ~TOOL_SLINGSHOT;
                break;
            }
        }
    }
    BsMenuMgr::s_Result = m_ToolsInBox != 0 ? 1 : 0;
    BsMenuMgr::Get()->m_pBsHandCursor->m_Unknown0x4D7 = false;
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DE0C8 (name after the RTTI)
BsMenuRentalHaniwa::BsMenuRentalHaniwa()
    : m_NameIndex(-1), m_PendingNameIndex(-1), m_ToolsInBox(0), m_InitStep(0), m_IsBusy(true)
{
}

// 0x002DE178 slot 0x00
// 0x00777998 (deleting thunk)
// 0x007779AC (thunk)
// 0x002DE168 (deleting dtor)
BsMenuRentalHaniwa::~BsMenuRentalHaniwa()
{
    // (only the members are destroyed)
}

// 0x007F1380
template oml::framework::Process* oml::framework::Process::Create<BsMenuRentalHaniwa>();
