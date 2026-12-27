#include "Change/dChangeStockRental.h"

#include "Other/dFormatBuffer.h"
#include "sead/seadSafeStringBase.h"

// 0x002CCC48 (name is ours)
void ChangeStockRental::UpdateIcon(s32 index)
{
    GetIcon(index).SetItem(*GetItem(index), 0);
}

// 0x002CCD38 (name is ours)
nw::lyt::Pane* ChangeStockRental::GetParentPane(s32 index)
{
    return GetIcon(index).GetParentPane();
}

// 0x002CCD84 (name is ours)
bool ChangeStockRental::Setup(s32 firstIndex, ssys::ma::lyt::ArcResAccReader* reader)
{
    m_FirstIconIndex = firstIndex;
    if (m_IsSetUp) {
        return true;
    }
    if (!ChangeRentalBase::Initialize()) {
        return false;
    }
    ItemDragIconGroup::SetupArg arg = {&m_Reader, &m_Layout, NULL, NULL, "cng_rntl_on_itm_hole.bclan", NULL};
    arg.marker = m_Layout.FindPane("N_itm_crsl");
    arg.resAcc = reader;
    m_IconGroup.Setup(arg);
    m_IconGroup.m_IsTapEnabled = false;
    for (u32 i = 0; i < ICON_NUM; i++) {
        ItemDragIconNode* icon = &m_Icons[i];
        icon->ItemDragIconNode::Setup(m_FirstIconIndex + i, reader);
        icon->ItemDragIconNode::SetSounds(true);
        g_FormatBuffer.format("%s_%02d", "B_itm", i);
        m_IconGroup.AddNode(icon, m_Layout.FindPane(g_FormatBuffer.getCString()));
        UpdateIcon(m_FirstIconIndex + i);
    }
    m_IsSetUp = true;
    return true;
}

// 0x002CCFB0 (name is ours)
bool ChangeStockRental::SetItem(s32 index, const SvFgName* item)
{
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM || stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent())) {
        return Func2D5D4C(GetSlot(index), item);
    }
    return TourData::s_pInstance->Func6C4530(GetSlot(index), item);
}

// 0x002CD054 (name after the RTTI)
ChangeStockRental::ChangeStockRental() : m_FirstIconIndex(0), m_IsSetUp(false)
{
    m_pLayoutName = "cng_rntl";
}

// 0x002CD108 slot 0x00
// 0x002CD0BC (deleting dtor)
ChangeStockRental::~ChangeStockRental()
{
    // (only the members are destroyed)
}

// 0x0071FA48
bool ChangeStockRental::IsIconIndex(s32 index) const
{
    return m_FirstIconIndex <= index && index < m_FirstIconIndex + ICON_NUM;
}

// 0x0071FA70
const SvFgName* ChangeStockRental::GetItem(s32 index) const
{
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM || stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent())) {
        return Func2D5D3C(GetSlot(index));
    }
    return TourData::s_pInstance->Func76F648(GetSlot(index));
}
