#pragma once

#include "decomp.h"
#include "Other/dCabinet.h"

// The dressers of the player as a list (cng_base with the sub layout cng_itm): three holders of six pages of ten items (SvPlayer::dressers). Class name from the RTTI, all other names are ours.
// RTTI 15ChangeStockItem @ 0x008CC00C
// vtable 0x008F1850 (vptr 0x008F1858), offset_to_top 0, 17 entries
// vtable 0x008F189C (vptr 0x008F18A4), offset_to_top -2624, 3 entries
class ChangeStockItem : public ::Cabinet
{
public:
    ChangeStockItem(); // 0x00297CE0 (name after the RTTI)
    // 0x00297DA0 (deleting dtor)
    ~ChangeStockItem() override; // 0x00297DF0 slot 0x00
    void UpdateList() override; // 0x00297CA4 slot 0x20
    bool Setup(s32 firstIndex, ssys::ma::lyt::ArcResAccReader* reader) override; // 0x00297A84 slot 0x24
    // (copies in the common area: GetSlot, IsIconIndex, GetItem)
    s32 GetSlot(s32 index) override; // 0x0071B8CC slot 0x28
    bool IsIconIndex(s32 index) override; // 0x0071B8A0 slot 0x2C
    // (armlink moved it in front of ItemDragIconNode::SetItem, into which it falls)
    void UpdateIcon(s32 index) override; // 0x002B8F58 slot 0x30
    const SvFgName* GetItem(s32 index) override; // 0x0071B904 slot 0x34
    void SetItem(s32 index, const SvFgName* item) override; // 0x00297C2C slot 0x38
    nw::lyt::Pane* GetParentPane(s32 index) override; // 0x00297A40 slot 0x3C
    s32 GetEmptyIndex() override; // 0x002979EC slot 0x40
};
ASSERT_SIZE(ChangeStockItem, 0x3CA8);
