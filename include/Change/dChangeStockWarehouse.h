#pragma once

#include "decomp.h"
#include "Other/dCabinet.h"

// The secret storage of the player as a list (cng_strg_base with the sub layout cng_strg_itm): four holders of nine pages of ten items. Class name from the RTTI, all other names are ours.
// RTTI 20ChangeStockWarehouse @ 0x008CCB64
// vtable 0x008F57B4 (vptr 0x008F57BC), offset_to_top 0, 17 entries
// vtable 0x008F5800 (vptr 0x008F5808), offset_to_top -2624, 3 entries
class ChangeStockWarehouse : public ::Cabinet
{
public:
    static const u32 PAGE_NUM = 9;

    ChangeStockWarehouse(); // 0x0031D308 (name after the RTTI)
    // 0x0031D3D4 (deleting dtor)
    ~ChangeStockWarehouse() override; // 0x0031D424 slot 0x00
    void UpdateList() override; // 0x0031D2BC slot 0x20
    bool Setup(s32 firstIndex, ssys::ma::lyt::ArcResAccReader* reader) override; // 0x0031D0BC slot 0x24
    // (copies in the common area: GetSlot, IsIconIndex, GetItem)
    s32 GetSlot(s32 index) override; // 0x007248E8 slot 0x28
    bool IsIconIndex(s32 index) override; // 0x007248BC slot 0x2C
    // the item of the icon
    void UpdateIcon(s32 index) override; // 0x0031D018 slot 0x30
    const SvFgName* GetItem(s32 index) override; // 0x00724920 slot 0x34
    void SetItem(s32 index, const SvFgName* item) override; // 0x0031D240 slot 0x38
    nw::lyt::Pane* GetParentPane(s32 index) override; // 0x0031D078 slot 0x3C
    s32 GetEmptyIndex() override; // 0x0031CFB0 slot 0x40
};
ASSERT_SIZE(ChangeStockWarehouse, 0x3CA8);
