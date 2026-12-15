#pragma once

#include "decomp.h"
#include "Change/dChangeListBase.h"
#include "Item/dItemDragIconGroup.h"
#include "Item/dItemDragIconNode.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"

namespace ssys {
namespace ma {
namespace lyt {
class ArcResAccReader;
} // namespace lyt
} // namespace ma
} // namespace ssys

// The island box of the player as a list (cng_cool_base with the sub layout cng_cool_itm, the menu BsMenuCoolbox): four
// pages of ten items (SvPlayer::islandBox), shown as item icons; there are no holders. Class name from the RTTI, all other
// names are ours.
// RTTI 17ChangeStockCooler @ 0x008CC4F0
// vtable 0x008F371C (vptr 0x008F3724), offset_to_top 0, 10 entries
// vtable 0x008F374C (vptr 0x008F3754), offset_to_top -2624, 3 entries
class ChangeStockCooler : public ::ChangeListBase
{
public:
    static const s32 ICON_NUM = 10;

    ChangeStockCooler(); // 0x002CC5D8 (name after the RTTI)
    // 0x002CC694 (deleting dtor)
    ~ChangeStockCooler() override; // 0x002CC6E4 slot 0x00
    // the items of the current page
    void UpdateList() override; // 0x002CC4EC slot 0x20
    // the node index of the first empty slot of the current page (-1: none)
    virtual s32 GetEmptyIndex(); // 0x002CC188 slot 0x24

    // the list and the icons (once; the icons get the node indices from firstIndex + 6)
    bool Setup(s32 firstIndex, ssys::ma::lyt::ArcResAccReader* reader); // 0x002CC2EC
    // the icon of a node index is drawn again / its parent pane
    void UpdateIcon(s32 index); // 0x002CC1DC
    nw::lyt::Pane* GetParentPane(s32 index); // 0x002CC298
    // the item is put into the slot of a node index (false: it cannot be stored)
    bool SetItem(s32 index, const SvFgName* item); // 0x002CC470
    // (inline copies) the node index is one of the icons / the item of a node index
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsIconIndex(s32 index) const // 0x0071F97C
    {
        return m_FirstIconIndex <= index && index < m_FirstIconIndex + ICON_NUM;
    }
    DECOMP_EMIT_COPY DECOMP_NOINLINE const SvFgName* GetItem(s32 index) // 0x0071F9A8
    {
        return Func720E88(g_PlayerWork.own.pPlayer->islandBox, GetSlot(index) + (m_Pages[m_Holder] - 1) * ICON_NUM);
    }
    // (inline) the slot of a node index (-1: not an icon)
    s32 GetSlot(s32 index) const
    {
        if (m_FirstIconIndex <= index && index < m_FirstIconIndex + ICON_NUM) {
            return index - m_FirstIconIndex;
        }
        return -1;
    }
    // (inline) the icon of a node index (the first one when it is not an icon)
    ItemDragIconNode& GetIcon(s32 index)
    {
        s32 slot = GetSlot(index);
        if (slot < 0) {
            slot = 0;
        }
        return m_Icons[slot];
    }

    // the holder groups (m_ppGroupNames): none
    static const char* s_NoHolderGroups[HOLDER_NUM]; // 0x00A1977C

    ItemDragIconNode m_Icons[ICON_NUM];            // 0x1888
    ItemDragIconGroup m_IconGroup;                 // 0x3AC0
    s32 m_FirstIconIndex;                          // 0x3CA0 the index of the first icon in the control
    bool m_IsSetUp;                                // 0x3CA4
};
ASSERT_OFFSET(ChangeStockCooler, m_Icons, 0x1888);
ASSERT_OFFSET(ChangeStockCooler, m_IconGroup, 0x3AC0);
ASSERT_OFFSET(ChangeStockCooler, m_FirstIconIndex, 0x3CA0);
ASSERT_OFFSET(ChangeStockCooler, m_IsSetUp, 0x3CA4);
ASSERT_SIZE(ChangeStockCooler, 0x3CA8);
