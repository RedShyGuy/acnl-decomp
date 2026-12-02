#pragma once

#include "decomp.h"
#include "Change/dChangeRentalBase.h"
#include "Item/dItemDragIconGroup.h"
#include "Item/dItemDragIconNode.h"
#include "netgame/netgame_Api.h"
#include "Other/dTourData.h"
#include "stage/stage_Api.h"

class SvFgName;
namespace ssys {
namespace ma {
namespace lyt {
class ArcResAccReader;
} // namespace lyt
} // namespace ma
} // namespace ssys

// (game code, not decompiled yet; names are ours) the 8 slots of the box of the rental tools: on the island and in a dream
// (0x00986A10), otherwise of the tour (TourData +0xEC); the setters accept only rental tools (IsRentalItem) and the empty
// item (false otherwise)
const SvFgName* Func2D5D3C(u32 slot); // 0x002D5D3C
bool Func2D5D4C(u32 slot, const SvFgName* item); // 0x002D5D4C

// The window of the box of the rental tools (cng_rntl in change.arc, the menu BsMenuRentalHaniwa): 8 item icons B_itm_NN.
// Class name from the RTTI, all other names are ours.
// RTTI 17ChangeStockRental @ 0x008CC51C
// vtable 0x008F37B4 (vptr 0x008F37BC), offset_to_top 0, 7 entries
class ChangeStockRental : public ::ChangeRentalBase
{
public:
    static const s32 ICON_NUM = 8;

    ChangeStockRental(); // 0x002CD054 (name after the RTTI)
    // 0x002CD0BC (deleting dtor)
    ~ChangeStockRental() override; // 0x002CD108 slot 0x00

    // the icon of a node index is drawn again / its parent pane
    void UpdateIcon(s32 index); // 0x002CCC48
    nw::lyt::Pane* GetParentPane(s32 index); // 0x002CCD38
    // the layout and the icons (once; the icons get the node indices from firstIndex; true: done)
    bool Setup(s32 firstIndex, ssys::ma::lyt::ArcResAccReader* reader); // 0x002CCD84
    // the item is put into the slot of a node index (false: it cannot be stored)
    bool SetItem(s32 index, const SvFgName* item); // 0x002CCFB0
    // (inline copies) the node index is one of the icons / the item of a node index
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsIconIndex(s32 index) const // 0x0071FA48
    {
        return m_FirstIconIndex <= index && index < m_FirstIconIndex + ICON_NUM;
    }
    // (inline copy) the item of a node index
    DECOMP_EMIT_COPY DECOMP_NOINLINE const SvFgName* GetItem(s32 index) const // 0x0071FA70
    {
        if (netgame::GetNetgameType() == netgame::TYPE_DREAM || stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent())) {
            return Func2D5D3C(GetSlot(index));
        }
        return TourData::s_pInstance->Func76F648(GetSlot(index));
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

    ItemDragIconNode m_Icons[ICON_NUM];           // 0x0A40
    ItemDragIconGroup m_IconGroup;                // 0x25A0
    s32 m_FirstIconIndex;                         // 0x2780 the index of the first icon in the control
    bool m_IsSetUp;                               // 0x2784
};
ASSERT_OFFSET(ChangeStockRental, m_Icons, 0xA40);
ASSERT_OFFSET(ChangeStockRental, m_IconGroup, 0x25A0);
ASSERT_OFFSET(ChangeStockRental, m_FirstIconIndex, 0x2780);
ASSERT_OFFSET(ChangeStockRental, m_IsSetUp, 0x2784);
ASSERT_SIZE(ChangeStockRental, 0x2788);
