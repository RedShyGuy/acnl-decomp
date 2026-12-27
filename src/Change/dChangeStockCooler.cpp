#include "Change/dChangeStockCooler.h"

#include "Other/dFormatBuffer.h"
#include "sead/seadSafeStringBase.h"

// 0x00A1977C
const char* ChangeStockCooler::s_NoHolderGroups[HOLDER_NUM];

// 0x002CC188 slot 0x24
s32 ChangeStockCooler::GetEmptyIndex()
{
    s32 slot = Func720DB4(SvGetCurrentPlayer()->islandBox, m_Pages[m_Holder] - 1);
    if (slot >= 0) {
        slot += m_FirstIconIndex;
    }
    return slot;
}

// 0x002CC1DC (name is ours)
void ChangeStockCooler::UpdateIcon(s32 index)
{
    GetIcon(index).SetItem(*GetItem(index), 0);
}

// 0x002CC298 (name is ours)
nw::lyt::Pane* ChangeStockCooler::GetParentPane(s32 index)
{
    return GetIcon(index).GetParentPane();
}

// 0x002CC2EC (name is ours)
bool ChangeStockCooler::Setup(s32 firstIndex, ssys::ma::lyt::ArcResAccReader* reader)
{
    m_FirstIndex = firstIndex;
    m_FirstIconIndex = firstIndex + NODE_NUM;
    if (m_IsSetUp) {
        return true;
    }
    if (!ChangeListBase::Initialize()) {
        return false;
    }
    ItemDragIconGroup::SetupArg arg = {&m_Reader, &m_SubLayout, NULL, NULL, "cng_cool_itm_on_itm_hole.bclan", NULL};
    arg.marker = m_SubLayout.FindPane("N_itm_crsl");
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

// 0x002CC470 (name is ours)
bool ChangeStockCooler::SetItem(s32 index, const SvFgName* item)
{
    return Func2D4FA4(SvGetCurrentPlayer()->islandBox, GetSlot(index) + (m_Pages[m_Holder] - 1) * ICON_NUM, *item);
}

// 0x002CC4EC slot 0x20
void ChangeStockCooler::UpdateList()
{
    m_PageNum = m_Holder == 0 ? 4 : 2;
    for (u32 i = 0; i < ICON_NUM; i++) {
        UpdateIcon(m_FirstIconIndex + i);
    }
}

// 0x002CC5D8 (name after the RTTI)
ChangeStockCooler::ChangeStockCooler() : m_FirstIconIndex(0), m_IsSetUp(false)
{
    m_pSubLayoutName = "cng_cool_itm";
    m_pLayoutName = "cng_cool_base";
    m_ppGroupNames = s_NoHolderGroups;
    m_pPaneName = "N_itm_pos_00";
}

// 0x002CC6E4 slot 0x00
// 0x002CC694 (deleting dtor)
// 0x007761CC (thunk)
// 0x0077617C (deleting thunk)
ChangeStockCooler::~ChangeStockCooler()
{
    // (only the members are destroyed)
}

// 0x0071F97C
bool ChangeStockCooler::IsIconIndex(s32 index) const
{
    return m_FirstIconIndex <= index && index < m_FirstIconIndex + ICON_NUM;
}

// 0x0071F9A8
const SvFgName* ChangeStockCooler::GetItem(s32 index)
{
    return Func720E88(PlayerGetOwnSvPlayer()->islandBox, GetSlot(index) + (m_Pages[m_Holder] - 1) * ICON_NUM);
}
