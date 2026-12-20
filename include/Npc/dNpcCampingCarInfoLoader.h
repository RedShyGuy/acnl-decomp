#pragma once

#include "decomp.h"
#include "ssys/ma/dLoadSplit.h"
#include "Sv/dSvFgBlock.h"
#include "Sv/dSvFgName.h"

namespace sead {
class Heap;
} // namespace sead

// (only dNpcCampingCarInfoLoader.cpp sets it to DECOMP_EMIT_COPY: the copies of the getters lie in the collection area
// 0x725254..0x725824 and are only used through the member function pointer tables 0x881B54..0x882094 of the item
// accessors in Other/dTicketList.h)
#ifndef NPC_CAMPING_CAR_INFO_EMIT_COPY
#define NPC_CAMPING_CAR_INFO_EMIT_COPY
#endif

// The data of a camping car info file "NpcCampingCarInfo/camp_<model>.bin" (256 bytes; names are ours). The item
// accessors (GetOtherItem: an item of the second list with its item bits; GetPlacement: a placed item with its unit and
// layer, FgPlacement) read the fields through one getter per element, which they call through local tables of member
// function pointers (16 or 24 entries per table, copied from 0x00881B54..0x00882094).
struct NpcCampingCarInfo {
    static const u32 OTHER_ITEM_NUM = 16;
    static const u32 PLACED_ITEM_NUM = 24;

    // (names are ours; copies in the shared area) the placed item index with its unit (x + 7, z + 9) and layer (the
    // item 0x7FFE at 0, 0 for index >= 24) / the item index of the second list with its item bits (the empty item for
    // index >= 16) / the wallpaper, the carpet and the song as items
    FgPlacement GetPlacement(u32 index) const; // 0x0071FF94
    SvFgName GetOtherItem(u32 index) const; // 0x00720184
    SvFgName GetWallpaper() const; // 0x002FCC0C (falls into the constructor of SvFgName)
    SvFgName GetCarpet() const; // 0x007202FC
    SvFgName GetSong() const; // 0x00720324

    // (the getters of the element i: the order of the copies in the original is not the order of the fields)
    /* 0x00 */ u16 unk_0x0;
    /* 0x02 */ u16 wallpaper; // SvFgName::Name (TicketList: the group of the wallpapers)
    /* 0x04 */ u16 carpet; // SvFgName::Name (TicketList: the group of the carpets)
    /* 0x06 */ u16 otherItems[OTHER_ITEM_NUM]; // SvFgName::Name (GetOtherItem)
    // a placed item (GetPlacement): the name and the flags of the SvFgName
    struct PlacedItem {
        /* 0x0 */ u16 id;
        /* 0x2 */ u16 flags;
    };
    /* 0x26 */ PlacedItem placedItems[PLACED_ITEM_NUM];
    /* 0x86 */ u16 song; // an item (GetSong)
    /* 0x88 */ u8 model; // 0 or 1 (GetCampingCarInfoModel)
    /* 0x89 */ s8 texture; // (GetCampingCarInfoTexture)
    /* 0x8A */ u8 unk_0x8A[4];
    // the item bits of otherItems: [0] high, [1] low (SvFgName::Func6BAC1C with Func7694C0)
    /* 0x8E */ s8 otherItemBits[16][2];
    // the unit of placedItems: [0] x, [1] z (GetPlacement adds 7 and 9)
    /* 0xAE */ s8 placedItemUnits[24][2];
    /* 0xDE */ char modelName[5]; // the model of the character, e.g. "wol04" (without a null character in the file)
    /* 0xE3 */ char modelNameEnd; // (GetCampingCarInfoModelName writes the null character here)
    // the layer of placedItems: two bits each, the first item in the high bits of a byte
    /* 0xE4 */ u8 placedItemLayers[6];
    /* 0xEA */ u8 unk_0xEA[0x16];

    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetOtherItem0() const { return otherItems[0]; } // 0x00725254
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetOtherItem1() const { return otherItems[1]; } // 0x0072525C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetOtherItem2() const { return otherItems[2]; } // 0x00725264
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetOtherItem3() const { return otherItems[3]; } // 0x0072526C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetOtherItem4() const { return otherItems[4]; } // 0x00725274
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetOtherItem5() const { return otherItems[5]; } // 0x0072527C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetOtherItem6() const { return otherItems[6]; } // 0x00725284
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetOtherItem7() const { return otherItems[7]; } // 0x0072528C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetOtherItem8() const { return otherItems[8]; } // 0x00725294
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetOtherItem9() const { return otherItems[9]; } // 0x0072529C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem0() const { return placedItems[0].id; } // 0x007252A4
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem1() const { return placedItems[1].id; } // 0x007252AC
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem2() const { return placedItems[2].id; } // 0x007252B4
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem3() const { return placedItems[3].id; } // 0x007252BC
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem4() const { return placedItems[4].id; } // 0x007252C4
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem5() const { return placedItems[5].id; } // 0x007252CC
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem6() const { return placedItems[6].id; } // 0x007252D4
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem7() const { return placedItems[7].id; } // 0x007252DC
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem8() const { return placedItems[8].id; } // 0x007252E4
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem9() const { return placedItems[9].id; } // 0x007252EC
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetOtherItem10() const { return otherItems[10]; } // 0x007252F4
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetOtherItem11() const { return otherItems[11]; } // 0x007252FC
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetOtherItem12() const { return otherItems[12]; } // 0x00725304
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetOtherItem13() const { return otherItems[13]; } // 0x0072530C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetOtherItem14() const { return otherItems[14]; } // 0x00725314
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetOtherItem15() const { return otherItems[15]; } // 0x0072531C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem10() const { return placedItems[10].id; } // 0x00725324
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem11() const { return placedItems[11].id; } // 0x0072532C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem12() const { return placedItems[12].id; } // 0x00725334
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem13() const { return placedItems[13].id; } // 0x0072533C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem14() const { return placedItems[14].id; } // 0x00725344
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem15() const { return placedItems[15].id; } // 0x0072534C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem16() const { return placedItems[16].id; } // 0x00725354
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem17() const { return placedItems[17].id; } // 0x0072535C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem18() const { return placedItems[18].id; } // 0x00725364
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem19() const { return placedItems[19].id; } // 0x0072536C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem20() const { return placedItems[20].id; } // 0x00725374
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem21() const { return placedItems[21].id; } // 0x0072537C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem22() const { return placedItems[22].id; } // 0x00725384
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItem23() const { return placedItems[23].id; } // 0x0072538C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX0() const { return placedItemUnits[0][0]; } // 0x00725394
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX1() const { return placedItemUnits[1][0]; } // 0x0072539C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX2() const { return placedItemUnits[2][0]; } // 0x007253A4
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX3() const { return placedItemUnits[3][0]; } // 0x007253AC
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX4() const { return placedItemUnits[4][0]; } // 0x007253B4
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX5() const { return placedItemUnits[5][0]; } // 0x007253BC
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX6() const { return placedItemUnits[6][0]; } // 0x007253C4
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX7() const { return placedItemUnits[7][0]; } // 0x007253CC
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX8() const { return placedItemUnits[8][0]; } // 0x007253D4
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX9() const { return placedItemUnits[9][0]; } // 0x007253DC
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ0() const { return placedItemUnits[0][1]; } // 0x007253E4
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ1() const { return placedItemUnits[1][1]; } // 0x007253EC
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ2() const { return placedItemUnits[2][1]; } // 0x007253F4
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ3() const { return placedItemUnits[3][1]; } // 0x007253FC
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ4() const { return placedItemUnits[4][1]; } // 0x00725404
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ5() const { return placedItemUnits[5][1]; } // 0x0072540C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ6() const { return placedItemUnits[6][1]; } // 0x00725414
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ7() const { return placedItemUnits[7][1]; } // 0x0072541C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ8() const { return placedItemUnits[8][1]; } // 0x00725424
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ9() const { return placedItemUnits[9][1]; } // 0x0072542C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX10() const { return placedItemUnits[10][0]; } // 0x00725434
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX11() const { return placedItemUnits[11][0]; } // 0x0072543C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX12() const { return placedItemUnits[12][0]; } // 0x00725444
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX13() const { return placedItemUnits[13][0]; } // 0x0072544C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX14() const { return placedItemUnits[14][0]; } // 0x00725454
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX15() const { return placedItemUnits[15][0]; } // 0x0072545C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX16() const { return placedItemUnits[16][0]; } // 0x00725464
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX17() const { return placedItemUnits[17][0]; } // 0x0072546C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX18() const { return placedItemUnits[18][0]; } // 0x00725474
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX19() const { return placedItemUnits[19][0]; } // 0x0072547C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX20() const { return placedItemUnits[20][0]; } // 0x00725484
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX21() const { return placedItemUnits[21][0]; } // 0x0072548C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX22() const { return placedItemUnits[22][0]; } // 0x00725494
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemX23() const { return placedItemUnits[23][0]; } // 0x0072549C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ10() const { return placedItemUnits[10][1]; } // 0x007254A4
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ11() const { return placedItemUnits[11][1]; } // 0x007254AC
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ12() const { return placedItemUnits[12][1]; } // 0x007254B4
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ13() const { return placedItemUnits[13][1]; } // 0x007254BC
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ14() const { return placedItemUnits[14][1]; } // 0x007254C4
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ15() const { return placedItemUnits[15][1]; } // 0x007254CC
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ16() const { return placedItemUnits[16][1]; } // 0x007254D4
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ17() const { return placedItemUnits[17][1]; } // 0x007254DC
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ18() const { return placedItemUnits[18][1]; } // 0x007254E4
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ19() const { return placedItemUnits[19][1]; } // 0x007254EC
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ20() const { return placedItemUnits[20][1]; } // 0x007254F4
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ21() const { return placedItemUnits[21][1]; } // 0x007254FC
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ22() const { return placedItemUnits[22][1]; } // 0x00725504
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetPlacedItemZ23() const { return placedItemUnits[23][1]; } // 0x0072550C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags0() const { return placedItems[0].flags; } // 0x00725514
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags1() const { return placedItems[1].flags; } // 0x0072551C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags2() const { return placedItems[2].flags; } // 0x00725524
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags3() const { return placedItems[3].flags; } // 0x0072552C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags4() const { return placedItems[4].flags; } // 0x00725534
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags5() const { return placedItems[5].flags; } // 0x0072553C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags6() const { return placedItems[6].flags; } // 0x00725544
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags7() const { return placedItems[7].flags; } // 0x0072554C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags8() const { return placedItems[8].flags; } // 0x00725554
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags9() const { return placedItems[9].flags; } // 0x0072555C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags10() const { return placedItems[10].flags; } // 0x00725564
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags11() const { return placedItems[11].flags; } // 0x0072556C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags12() const { return placedItems[12].flags; } // 0x00725574
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags13() const { return placedItems[13].flags; } // 0x0072557C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags14() const { return placedItems[14].flags; } // 0x00725584
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags15() const { return placedItems[15].flags; } // 0x0072558C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags16() const { return placedItems[16].flags; } // 0x00725594
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags17() const { return placedItems[17].flags; } // 0x0072559C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags18() const { return placedItems[18].flags; } // 0x007255A4
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags19() const { return placedItems[19].flags; } // 0x007255AC
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags20() const { return placedItems[20].flags; } // 0x007255B4
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags21() const { return placedItems[21].flags; } // 0x007255BC
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags22() const { return placedItems[22].flags; } // 0x007255C4
    NPC_CAMPING_CAR_INFO_EMIT_COPY u16 GetPlacedItemFlags23() const { return placedItems[23].flags; } // 0x007255CC
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer0() const { return placedItemLayers[0] >> 6; } // 0x007255D4
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer1() const { return (placedItemLayers[0] >> 4) & 3; } // 0x007255E0
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer2() const { return (placedItemLayers[0] >> 2) & 3; } // 0x007255F0
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer3() const { return placedItemLayers[0] & 3; } // 0x00725600
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer4() const { return placedItemLayers[1] >> 6; } // 0x0072560C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer5() const { return (placedItemLayers[1] >> 4) & 3; } // 0x00725618
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer6() const { return (placedItemLayers[1] >> 2) & 3; } // 0x00725628
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer7() const { return placedItemLayers[1] & 3; } // 0x00725638
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer8() const { return placedItemLayers[2] >> 6; } // 0x00725644
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer9() const { return (placedItemLayers[2] >> 4) & 3; } // 0x00725650
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer10() const { return (placedItemLayers[2] >> 2) & 3; } // 0x00725660
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer11() const { return placedItemLayers[2] & 3; } // 0x00725670
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer12() const { return placedItemLayers[3] >> 6; } // 0x0072567C
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer13() const { return (placedItemLayers[3] >> 4) & 3; } // 0x00725688
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer14() const { return (placedItemLayers[3] >> 2) & 3; } // 0x00725698
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer15() const { return placedItemLayers[3] & 3; } // 0x007256A8
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer16() const { return placedItemLayers[4] >> 6; } // 0x007256B4
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer17() const { return (placedItemLayers[4] >> 4) & 3; } // 0x007256C0
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer18() const { return (placedItemLayers[4] >> 2) & 3; } // 0x007256D0
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer19() const { return placedItemLayers[4] & 3; } // 0x007256E0
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer20() const { return placedItemLayers[5] >> 6; } // 0x007256EC
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer21() const { return (placedItemLayers[5] >> 4) & 3; } // 0x007256F8
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer22() const { return (placedItemLayers[5] >> 2) & 3; } // 0x00725708
    NPC_CAMPING_CAR_INFO_EMIT_COPY u8 GetPlacedItemLayer23() const { return placedItemLayers[5] & 3; } // 0x00725718
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsHigh0() const { return otherItemBits[0][0]; } // 0x00725724
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsHigh1() const { return otherItemBits[1][0]; } // 0x0072572C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsHigh2() const { return otherItemBits[2][0]; } // 0x00725734
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsHigh3() const { return otherItemBits[3][0]; } // 0x0072573C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsHigh4() const { return otherItemBits[4][0]; } // 0x00725744
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsHigh5() const { return otherItemBits[5][0]; } // 0x0072574C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsHigh6() const { return otherItemBits[6][0]; } // 0x00725754
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsHigh7() const { return otherItemBits[7][0]; } // 0x0072575C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsHigh8() const { return otherItemBits[8][0]; } // 0x00725764
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsHigh9() const { return otherItemBits[9][0]; } // 0x0072576C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsHigh10() const { return otherItemBits[10][0]; } // 0x00725774
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsHigh11() const { return otherItemBits[11][0]; } // 0x0072577C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsHigh12() const { return otherItemBits[12][0]; } // 0x00725784
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsHigh13() const { return otherItemBits[13][0]; } // 0x0072578C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsHigh14() const { return otherItemBits[14][0]; } // 0x00725794
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsHigh15() const { return otherItemBits[15][0]; } // 0x0072579C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsLow0() const { return otherItemBits[0][1]; } // 0x007257A4
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsLow1() const { return otherItemBits[1][1]; } // 0x007257AC
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsLow2() const { return otherItemBits[2][1]; } // 0x007257B4
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsLow3() const { return otherItemBits[3][1]; } // 0x007257BC
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsLow4() const { return otherItemBits[4][1]; } // 0x007257C4
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsLow5() const { return otherItemBits[5][1]; } // 0x007257CC
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsLow6() const { return otherItemBits[6][1]; } // 0x007257D4
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsLow7() const { return otherItemBits[7][1]; } // 0x007257DC
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsLow8() const { return otherItemBits[8][1]; } // 0x007257E4
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsLow9() const { return otherItemBits[9][1]; } // 0x007257EC
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsLow10() const { return otherItemBits[10][1]; } // 0x007257F4
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsLow11() const { return otherItemBits[11][1]; } // 0x007257FC
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsLow12() const { return otherItemBits[12][1]; } // 0x00725804
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsLow13() const { return otherItemBits[13][1]; } // 0x0072580C
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsLow14() const { return otherItemBits[14][1]; } // 0x00725814
    NPC_CAMPING_CAR_INFO_EMIT_COPY s8 GetOtherItemBitsLow15() const { return otherItemBits[15][1]; } // 0x0072581C
};
ASSERT_OFFSET(NpcCampingCarInfo, otherItems, 0x06);
ASSERT_OFFSET(NpcCampingCarInfo, placedItems, 0x26);
ASSERT_OFFSET(NpcCampingCarInfo, song, 0x86);
ASSERT_OFFSET(NpcCampingCarInfo, otherItemBits, 0x8E);
ASSERT_OFFSET(NpcCampingCarInfo, placedItemUnits, 0xAE);
ASSERT_OFFSET(NpcCampingCarInfo, modelName, 0xDE);
ASSERT_OFFSET(NpcCampingCarInfo, placedItemLayers, 0xE4);
ASSERT_SIZE(NpcCampingCarInfo, 0x100);

// the model name of the camping car info (modelName as a string: the byte behind it is set to the null character)
char* GetCampingCarInfoModelName(NpcCampingCarInfo* info); // 0x00725244

// Loads the camping car info of a character, "NpcCampingCarInfo/camp_<model>.bin" (the items and the layout of its
// camping car; "wol04" when the character has none). Only the class name is from the RTTI; all other names are ours.
// RTTI 23NpcCampingCarInfoLoader @ 0x008CCF2C
// vtable 0x008F72CC (vptr 0x008F72D4), offset_to_top 0, 4 entries
class NpcCampingCarInfoLoader : public ::ssys::ma::LoadSplit
{
public:
    enum State : u8
    {
        STATE_NONE = 0,
        STATE_FOUND = 1,    // the file of the character exists (an empty path when Load is called again)
        STATE_FALLBACK = 2, // the file of the character is missing: "wol04"
        STATE_LOADING = 3,  // Read was called
    };

    DECOMP_EMIT_COPY DECOMP_NOINLINE NpcCampingCarInfoLoader() : m_InfoState(STATE_NONE) {} // 0x00335A80
    virtual ~NpcCampingCarInfoLoader(); // 0x00335AB0 slot 0x00
    // 0x00335AA0 slot 0x04 (deleting dtor)

    // stops the loading (true: nothing to wait for)
    bool Cancel(); // 0x003358DC
    // starts loading the info of the model model (in heap, the stage heap if NULL; true: started or nothing to do;
    // the last argument is not used)
    bool Load(const char* model, sead::Heap* heap, u32 unused); // 0x00335914
    // the same for the character npcId
    bool LoadForNpc(u16 npcId, sead::Heap* heap, u32 unused); // 0x00335A28

    // the loaded data
    DECOMP_EMIT_COPY const void* GetData() const { return m_pData; } // 0x00726628

    u8 m_InfoState; // 0xEB State (in the tail padding of LoadSplit)
};
ASSERT_OFFSET(NpcCampingCarInfoLoader, m_InfoState, 0xEB);
ASSERT_SIZE(NpcCampingCarInfoLoader, 0xEC);
