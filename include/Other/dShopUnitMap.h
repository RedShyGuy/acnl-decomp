#pragma once

// The sales places of the shops (game code; all names are ours). Every shop stage has a map of 16 x 16 units: a byte per
// unit with its kind (AcNpcSpShop::UnitKind; the tables in src/Other/dShopUnitMapTable.cpp). When a shop is entered, the
// items of its stock are put on the field at the free units of their kind (PlaceShopItems); buying an item turns its place
// into a sold-out sign, also for the other players of a net game (BuyShopItem, PACKET_SHOP_ITEM_BOUGHT).

#include "decomp.h"
#include "Sv/dSvFgName.h"

// the packet of a bought item (PACKET_SHOP_ITEM_BOUGHT; netgame::packet::OnShopItemBought applies it)
struct ShopItemBoughtPacket
{
    /* 0x0 */ u32 index : 8; // the sales place
    /* 0x0 */ u32 bells : 24; // the bells spent
    /* 0x4 */ u8 x; // the unit of the place
    /* 0x5 */ u8 z;
    /* 0x6 */ u8 stage; // the shop (stage::Name)
    /* 0x7 */ u8 saveNo; // the buyer (SvGetPlayerSaveNo)
    /* 0x8 */ SvFgName item; // the item that takes the place (the empty item: the sold-out sign)
};
ASSERT_SIZE(ShopItemBoughtPacket, 0xC);

// the unit map of the stage (a table of 16 x 16 bytes; a stage that is no shop has an empty one)
const u8* GetShopUnitMap(u32 stage); // 0x00565F84
// the kind of the unit of the current stage (0 outside the map)
u8 GetShopUnitKind(s32 x, s32 z); // 0x005652BC
// the first unit of the kind whose place on the current field is empty (for the kinds of the big items the unit behind
// it, z - 1, must be empty, too; false: none)
bool FindFreeShopUnit(u8 kind, s32* x, s32* z); // 0x00565794
// the number of the unit x, z among the units of its kind in the order of the map (-1: the unit is not of the kind)
s32 GetShopUnitIndex(u8 kind, s32 x, s32 z); // 0x005652EC
// the sales place of the item on the field at the unit x, z of the current shop (-1: none)
s32 FindShopItemIndex(s32 x, s32 z); // 0x00564C4C

// the items of the stock of the current shop are put on the field
void PlaceShopItems(); // 0x00562C3C
// (the parts of PlaceShopItems) the items of the Nooklings / of Leif / of the bargain room of Gracie
void PlaceNooklingsItems(); // 0x00563FD8
void PlaceLeifItems(); // 0x00565378
void PlaceGracieBargainItems(); // 0x0056590C

// an item of the shop on the stage was bought: the shop marks the place index as sold (or, with an item that is not
// empty, puts it there) and gets the bells spent; saveNo is the buyer (Redd)
void ApplyShopItemBought(u8 stage, u8 index, u8 x, u8 z, u32 bells, const SvFgName* item, u32 saveNo,
                         bool isIgnoreMaster); // 0x00564674
// the same for the own player, sent to the other players of a net game
void BuyShopItem(u8 stage, u8 index, u8 x, u8 z, u32 bells, const SvFgName* item); // 0x00563F10
// (only called by the CRO modules) an item was bought for the bells: the badge and the activity of the bells spent go up,
// and the initiative Retail Therapy is completed when the bells reach its goal
void CountBellsSpent(u32 bells); // 0x005658AC

// the unit maps of the stages (src/Other/dShopUnitMapTable.cpp; DepartmentStore3FBargain: Gracie with the bargain room,
// None: every other stage)
extern const u8 g_ShopUnitMapShop[16 * 16];
extern const u8 g_ShopUnitMapConvenienceStore[16 * 16];
extern const u8 g_ShopUnitMapSupermarket[16 * 16];
extern const u8 g_ShopUnitMapHomeCenter[16 * 16];
extern const u8 g_ShopUnitMapDepartmentStore1F[16 * 16];
extern const u8 g_ShopUnitMapDepartmentStore2F[16 * 16];
extern const u8 g_ShopUnitMapDepartmentStore3F[16 * 16];
extern const u8 g_ShopUnitMapDepartmentStore3FBargain[16 * 16];
extern const u8 g_ShopUnitMapFlorists[16 * 16];
extern const u8 g_ShopUnitMapFloristsHomeImprovementCenter[16 * 16];
extern const u8 g_ShopUnitMapShoeShop[16 * 16];
extern const u8 g_ShopUnitMapTailor[16 * 16];
extern const u8 g_ShopUnitMapAccessoryShop[16 * 16];
extern const u8 g_ShopUnitMapGallery[16 * 16];
extern const u8 g_ShopUnitMapRecycleShop[16 * 16];
extern const u8 g_ShopUnitMapRealEstateAgency[16 * 16];
extern const u8 g_ShopUnitMapMuseumShop[16 * 16];
extern const u8 g_ShopUnitMapPoliceBox[16 * 16];
extern const u8 g_ShopUnitMapTourDesk[16 * 16];
extern const u8 g_ShopUnitMapAutoCampL[16 * 16];
extern const u8 g_ShopUnitMapAutoCampR[16 * 16];
extern const u8 g_ShopUnitMapNone[16 * 16];
