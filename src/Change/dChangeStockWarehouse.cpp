#include "Change/dChangeStockWarehouse.h"

#include "Bs/dBsNpcMgrExtern.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvProcExtern.h"
#include "Other/dFormatBuffer.h"
#include "sead/seadSafeStringBase.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"

// 0x0031D2BC slot 0x20
void ChangeStockWarehouse::UpdateList()
{
    m_PageNum = PAGE_NUM;
    for (u32 i = 0; i < ICON_NUM; i++) {
        UpdateIcon(m_FirstIconIndex + i);
    }
}

// 0x0031D0BC slot 0x24
bool ChangeStockWarehouse::Setup(s32 firstIndex, ssys::ma::lyt::ArcResAccReader* reader)
{
    m_FirstIndex = firstIndex;
    m_FirstIconIndex = firstIndex + NODE_NUM;
    if (m_IsSetUp) {
        return true;
    }
    if (!ChangeListBase::Initialize()) {
        return false;
    }
    ItemDragIconGroup::SetupArg arg = {&m_Reader, &m_SubLayout, NULL, NULL, "cng_strg_itm_on_itm_hole.bclan", NULL};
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

// 0x007248E8 slot 0x28
s32 ChangeStockWarehouse::GetSlot(s32 index)
{
    if (IsIconIndex(index)) {
        return index - m_FirstIconIndex;
    }
    return -1;
}

// 0x007248BC slot 0x2C
bool ChangeStockWarehouse::IsIconIndex(s32 index)
{
    return m_FirstIconIndex <= index && index < m_FirstIconIndex + ICON_NUM;
}

// 0x0031D018 slot 0x30
void ChangeStockWarehouse::UpdateIcon(s32 index)
{
    GetIcon(GetSlot(index)).SetItem(*GetItem(index), 0);
}

// 0x00724920 slot 0x34
const SvFgName* ChangeStockWarehouse::GetItem(s32 index)
{
    const s32 slot = GetSlot(index);
    SvSecretStorage* storage = GetSecretStorage(&GetGardenPlus()->sharedData, SvGetPlayerSaveNo(static_cast<netgame::PlayerNo>(4)));
    return GetSecretStorageItem(storage, m_Holder, m_Pages[m_Holder] - 1, slot);
}

// 0x0031D240 slot 0x38
void ChangeStockWarehouse::SetItem(s32 index, const SvFgName* item)
{
    const s32 slot = GetSlot(index);
    SvSecretStorage* storage = GetSecretStorage(GetSharedData(), SvGetPlayerSaveNo(static_cast<netgame::PlayerNo>(4)));
    storage->Func6CDAC0(m_Holder, m_Pages[m_Holder] - 1, slot, item);
}

// 0x0031D078 slot 0x3C
nw::lyt::Pane* ChangeStockWarehouse::GetParentPane(s32 index)
{
    const s32 slot = GetSlot(index);
    return GetIcon(slot).GetParentPane();
}

// 0x0031CFB0 slot 0x40
s32 ChangeStockWarehouse::GetEmptyIndex()
{
    SvSecretStorage* storage = GetSecretStorage(&GetGardenPlus()->sharedData, SvGetPlayerSaveNo(static_cast<netgame::PlayerNo>(4)));
    s32 slot = Func76FFE4(storage, m_Holder, m_Pages[m_Holder] - 1);
    if (slot >= 0) {
        slot += m_FirstIconIndex;
    }
    return slot;
}

// 0x0031D308 (name after the RTTI)
ChangeStockWarehouse::ChangeStockWarehouse()
{
    m_pSubLayoutName = "cng_strg_itm";
    m_ppGroupNames = s_HolderGroups4;
    m_pPaneName = "N_itm_pos_00";
    m_pLayoutName = "cng_strg_base";
}

// 0x0031D424 slot 0x00
// 0x0031D3D4 (deleting dtor)
// 0x007762B0 (thunk)
// 0x00776260 (deleting thunk)
ChangeStockWarehouse::~ChangeStockWarehouse()
{
    // (only the members are destroyed)
}
