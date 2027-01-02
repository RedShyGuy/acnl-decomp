#include "Change/dChangeStockItem.h"
#include "Player/dPlayerWork.h"

#include "Bs/dBsNpcMgrExtern.h"
#include "Other/dFormatBuffer.h"
#include "sead/seadSafeStringBase.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"

// 0x00297CA4 slot 0x20
void ChangeStockItem::UpdateList()
{
    for (u32 i = 0; i < ICON_NUM; i++) {
        UpdateIcon(m_FirstIconIndex + i);
    }
}

// 0x00297A84 slot 0x24
bool ChangeStockItem::Setup(s32 firstIndex, ssys::ma::lyt::ArcResAccReader* reader)
{
    m_FirstIndex = firstIndex;
    m_FirstIconIndex = firstIndex + NODE_NUM;
    if (m_IsSetUp) {
        return true;
    }
    if (!ChangeListBase::Initialize()) {
        return false;
    }
    ItemDragIconGroup::SetupArg arg = {&m_Reader, &m_SubLayout, NULL, NULL, "cng_itm_on_itm_hole.bclan", NULL};
    arg.marker = m_SubLayout.FindPane("N_itm_crsl");
    arg.markerGroup = m_SubLayout.FindGroup("G_itm_crsl_00");
    arg.resAcc = reader;
    m_IconGroup.Setup(arg);
    m_IconGroup.m_IsTapEnabled = false;
    for (u32 i = 0; i < ICON_NUM; i++) {
        ItemDragIconNode* icon = &m_Icons[i];
        icon->ItemDragIconNode::Setup(m_FirstIconIndex + i, reader);
        icon->ItemDragIconNode::SetSounds(true);
        g_FormatBuffer.format("%s_%02d", "B_itm", i);
        m_IconGroup.AddNode(icon, m_SubLayout.FindPane(g_FormatBuffer.getCString()));
    }
    UpdateList();
    UpdatePageTexts();
    m_IsSetUp = true;
    return true;
}

// 0x0071B8CC slot 0x28
s32 ChangeStockItem::GetSlot(s32 index)
{
    if (IsIconIndex(index)) {
        return index - m_FirstIconIndex;
    }
    return -1;
}

// 0x0071B8A0 slot 0x2C
bool ChangeStockItem::IsIconIndex(s32 index)
{
    return m_FirstIconIndex <= index && index < m_FirstIconIndex + ICON_NUM;
}

// 0x002B8F58 slot 0x30
void ChangeStockItem::UpdateIcon(s32 index)
{
    GetIcon(GetSlot(index)).SetItem(*GetItem(index), 0);
}

// 0x0071B904 slot 0x34
const SvFgName* ChangeStockItem::GetItem(s32 index)
{
    return Func76FEE0(PlayerGetOwnSvPlayer()->dressers, m_Holder, m_Pages[m_Holder] - 1, GetSlot(index));
}

// 0x00297C2C slot 0x38
void ChangeStockItem::SetItem(s32 index, const SvFgName* item)
{
    SvPlayer* player = SvGetCurrentPlayer();
    Func6CD864(player->dressers, m_Holder, m_Pages[m_Holder] - 1, GetSlot(index), item);
}

// 0x00297A40 slot 0x3C
nw::lyt::Pane* ChangeStockItem::GetParentPane(s32 index)
{
    const s32 slot = GetSlot(index);
    return GetIcon(slot).GetParentPane();
}

// 0x002979EC slot 0x40
s32 ChangeStockItem::GetEmptyIndex()
{
    s32 slot = Func76FE90(SvGetCurrentPlayer()->dressers, m_Holder, m_Pages[m_Holder] - 1);
    if (slot >= 0) {
        slot += m_FirstIconIndex;
    }
    return slot;
}

// 0x00297CE0 (name after the RTTI)
ChangeStockItem::ChangeStockItem()
{
    m_pSubLayoutName = "cng_itm";
    m_ppGroupNames = s_HolderGroups3;
    m_pPaneName = "N_itm_pos_00";
    m_pLayoutName = "cng_base";
}

// 0x00297DF0 slot 0x00
// 0x00297DA0 (deleting dtor)
// 0x00776130 (thunk)
// 0x007760E0 (deleting thunk)
ChangeStockItem::~ChangeStockItem()
{
    // (only the members are destroyed)
}
