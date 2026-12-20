#include "Other/dShopUnitMap.h"
#include <cstring>
#include "Ac/dAcFtrExtern.h"
#include "Ac/dAcNpcSpShop.h"
#include "Ac/dAcNpcSpShopExtern.h"
#include "Bs/dBsSvMgr.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "netgame/dGameFunctions.h"
#include "netgame/dGameGlobals.h"
#include "netgame/dPacketId.h"
#include "netgame/netgame_Api.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvPlayerActivity.h"
#include "Sv/dSvTown.h"
#include "Sv/dSvTownFlags.h"

namespace {

// (inline in the original) the item is put on the current field at the unit x, z (not the empty item)
DECOMP_ALWAYS_INLINE void PlaceItemAt(const SvFgName& item, s32 x, s32 z)
{
    if (!item.IsEmpty()) {
        Field* field = FdInfo::GetCurrentField();
        if (field != NULL) {
            field->PlaceItem(item, 0, 0, x, z, 0);
        }
    }
}

// (inline in the original) the items first .. first + num - 1 of the shop are put at the free units of the kind
template <typename TShop>
DECOMP_ALWAYS_INLINE void PlaceItemsOfKind(const TShop* shop, u8 kind, s32 num, s32 first)
{
    for (s32 i = 0; i < num; i++) {
        s32 x;
        s32 z;
        if (FindFreeShopUnit(kind, &x, &z)) {
            SvFgName item = shop->GetDisplayItem(first + i);
            PlaceItemAt(item, x, z);
        }
    }
}

// (inline in the original) the item index of the shop is put at the free unit of the kind
template <typename TShop>
DECOMP_ALWAYS_INLINE void PlaceItemOfKind(const TShop* shop, u8 kind, s32 index)
{
    s32 x;
    s32 z;
    if (FindFreeShopUnit(kind, &x, &z)) {
        SvFgName item = shop->GetDisplayItem(index);
        PlaceItemAt(item, x, z);
    }
}

// (inline in the original) the n-th unit of the kind of the map of the current stage in the order of the map
DECOMP_ALWAYS_INLINE bool FindNthShopUnit(u8 kind, s32 n, s32* xOut, s32* zOut)
{
    const u8* map = GetShopUnitMap(stage::GetCurrent());
    s32 count = 0;
    for (s32 z = 0; z < 16; z++) {
        for (s32 x = 0; x < 16; x++) {
            if (map[z * 16 + x] != kind) {
                continue;
            }
            if (n != count) {
                count++;
                continue;
            }
            *xOut = x;
            *zOut = z;
            return true;
        }
    }
    return false;
}

// (inline in the original) the same town: the town id, the region and the name
DECOMP_ALWAYS_INLINE bool IsSameTownInline(const SvTownId& a, const SvTownId& b)
{
    return a.tid == b.tid && a.region == b.region && std::memcmp(a.dataTownName, b.dataTownName, 18) == 0;
}

// (inline in the original) in a net game with other players the bought item is sent to them (PACKET_SHOP_ITEM_BOUGHT)
DECOMP_ALWAYS_INLINE void SendShopItemBought(u8 stage, u8 index, u8 x, u8 z, u32 bells, const SvFgName* item, u8 saveNo)
{
    if (netgame::IsMultiPlayer() && netgame::GetPlayerCount() > 1) {
        ShopItemBoughtPacket packet;
        packet.index = index;
        packet.bells = bells;
        packet.x = x;
        packet.z = z;
        packet.stage = stage;
        packet.saveNo = saveNo;
        packet.item = *item;
        netgame::EnqueuePacket(netgame::PACKET_SHOP_ITEM_BOUGHT, netgame::PLAYER_NO_TARGET_ALL, &packet, sizeof(packet));
    }
}

// (inline in the original; the shop item is a temporary) the item is the same as the shop item (Func2FE704 / with the
// design, Func76BA20) / the item takes two units (Func76D5CC)
DECOMP_ALWAYS_INLINE bool IsSameItem(const SvFgName* item, const SvFgName& shopItem)
{
    return Func2FE704(item, &shopItem);
}
DECOMP_ALWAYS_INLINE bool IsSameDesignItem(const SvFgName* item, const SvFgName& shopItem)
{
    return Func76BA20(item, &shopItem);
}
DECOMP_ALWAYS_INLINE bool IsTwoUnitItem(const SvFgName& item)
{
    return Func76D5CC(&item);
}

} // namespace

// 0x00562C3C (name is ours)
void PlaceShopItems()
{
    switch (stage::GetCurrent()) {
    case stage::NAME_SHOP:
    case stage::NAME_CONVENIENCE_STORE:
    case stage::NAME_SUPERMARKET:
    case stage::NAME_HOME_CENTER:
    case stage::NAME_DEPARTMENT_STORE_2F:
        PlaceNooklingsItems();
        break;
    case stage::NAME_DEPARTMENT_STORE_1F:
        PlaceNooklingsItems();
        PlaceLeifItems();
        break;
    case stage::NAME_DEPARTMENT_STORE_3F: {
        if (GetGardenPlus()->data.townData.shops.gracie.Func302940()) {
            PlaceGracieBargainItems();
        } else {
            const SvGracieShop* gracie = &GetGardenPlus()->data.townData.shops.gracie;
            PlaceItemsOfKind(gracie, AcNpcSpShop::UNIT_KIND_UNKNOWN_16, 4, 0);
            PlaceItemOfKind(gracie, AcNpcSpShop::UNIT_KIND_UNKNOWN_17, 4);
            PlaceItemOfKind(gracie, AcNpcSpShop::UNIT_KIND_UNKNOWN_8, 5);
            PlaceItemOfKind(gracie, AcNpcSpShop::UNIT_KIND_UNKNOWN_9, 6);
            PlaceItemsOfKind(gracie, AcNpcSpShop::UNIT_KIND_UNKNOWN_31, 2, 7);
            PlaceItemsOfKind(gracie, AcNpcSpShop::UNIT_KIND_UNKNOWN_25, 2, 9);
            PlaceItemsOfKind(gracie, AcNpcSpShop::UNIT_KIND_UNKNOWN_27, 4, 11);
            PlaceItemsOfKind(gracie, AcNpcSpShop::UNIT_KIND_UNKNOWN_28, 2, 15);
        }
        // the two display mannequins
        for (s32 i = 0; i < 2; i++) {
            s32 x;
            s32 z;
            if (FindFreeShopUnit(AcNpcSpShop::UNIT_KIND_GRACIE_MANNEQUIN, &x, &z)) {
                SvFgName item(static_cast<SvFgName::ID>(SvFgName::NAME_GRACIE_DISPLAY_MANNEQUIN_1 + i));
                PlaceItemAt(item, x, z);
            }
        }
        break;
    }
    case stage::NAME_TAILOR: {
        const SvAbleSistersShop* able = &GetGardenPlus()->data.townData.shops.ableSisters;
        PlaceItemsOfKind(able, AcNpcSpShop::UNIT_KIND_UNKNOWN_27, 3, 0);
        PlaceItemsOfKind(able, AcNpcSpShop::UNIT_KIND_UNKNOWN_28, 2, 3);
        PlaceItemsOfKind(able, AcNpcSpShop::UNIT_KIND_UNKNOWN_29, 8, 5);
        break;
    }
    case stage::NAME_ACCESSORY_SHOP: {
        const SvLabelleShop* labelle = &GetGardenPlus()->data.townData.shops.labelle;
        PlaceItemsOfKind(labelle, AcNpcSpShop::UNIT_KIND_UNKNOWN_30, 3, 0);
        PlaceItemsOfKind(labelle, AcNpcSpShop::UNIT_KIND_UNKNOWN_31, 3, 3);
        PlaceItemOfKind(labelle, AcNpcSpShop::UNIT_KIND_UNKNOWN_32, 6);
        break;
    }
    case stage::NAME_SHOE_SHOP: {
        const SvKicksShop* kicks = &GetGardenPlus()->data.townData.shops.kicks;
        PlaceItemsOfKind(kicks, AcNpcSpShop::UNIT_KIND_UNKNOWN_25, 4, 0);
        PlaceItemsOfKind(kicks, AcNpcSpShop::UNIT_KIND_UNKNOWN_26, 2, 4);
        break;
    }
    case stage::NAME_FLORISTS:
    case stage::NAME_FLORISTS_HOME_IMPROVEMENT_CENTER:
        PlaceLeifItems();
        break;
    case stage::NAME_GALLERY: {
        const SvReddShop* redd = &GetGardenPlus()->data.townData.shops.redd;
        for (s32 i = 0; i < 4; i++) {
            s32 x;
            s32 z;
            if (!FindNthShopUnit(AcNpcSpShop::UNIT_KIND_REDD, i, &x, &z)) {
                continue;
            }
            // a piece of art that the player bought in another town (with an own town set) is taken off
            if (redd->buyers[i].IsSamePersonalId(&SvGetCurrentPlayer()->playerInfo) &&
                (!SvGetCurrentPlayer()->unk_0x8F12.IsValid() ||
                 !IsSameTownInline(SvGetCurrentPlayer()->unk_0x8F12, GetGardenPlus()->data.townData.townData1))) {
                const u8 index = i;
                const u8 unitX = x;
                const u8 unitZ = z;
                const u32 saveNo = SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO);
                ApplyShopItemBought(stage::NAME_GALLERY, index, unitX, unitZ, 0, &SvFgName::s_Empty, saveNo, true);
                SendShopItemBought(stage::NAME_GALLERY, index, unitX, unitZ, 0, &SvFgName::s_Empty, saveNo);
                continue;
            }
            SvFgName item = redd->GetDisplayItem(i);
            PlaceItemAt(item, x, z);
        }
        break;
    }
    case stage::NAME_RECYCLE_SHOP: {
        const SvReTailShop* reTail = &GetGardenPlus()->data.townData.shops.reTail;
        for (s32 i = 0; i < 8; i++) {
            s32 x;
            s32 z;
            if (FindFreeShopUnit(AcNpcSpShop::UNIT_KIND_RETAIL, &x, &z)) {
                SvFgName item = reTail->GetDisplayItem(i);
                if (Func76D5CC(&item)) {
                    z--;
                }
                PlaceItemAt(item, x, z);
            }
        }
        // the item on the counter (one per player): a giant item is shown by its box or its sign
        const SvTownShopsUnk13428* counter = &GetGardenPlus()->data.townData.shops.unk_0x13428;
        s32 x;
        s32 z;
        if (!FindFreeShopUnit(AcNpcSpShop::UNIT_KIND_COUNTER, &x, &z)) {
            break;
        }
        const u32 saveNo = SvGetPlayerSaveNo(netgame::PLAYER_NO_0);
        SvFgName item = counter->GetDisplayItem(saveNo);
        const u32 shape = item.GetFtrShape();
        if (shape == 3 || shape == 4) {
            if (counter->Func713BC4(saveNo)) {
                item = SvFgName(SvFgName::NAME_RETAIL_CUSTOMISE_GIANT_ITEM_BOX);
            } else {
                item = SvFgName(SvFgName::NAME_RETAIL_CUSTOMISE_GIANT_ITEM_SIGN);
            }
        }
        if (Func76D5CC(&item)) {
            z--;
        }
        PlaceItemAt(item, x, z);
        break;
    }
    case stage::NAME_REAL_ESTATE_AGENCY:
        PlaceItemsOfKind(&GetGardenPlus()->data.townData.shops.nooksHomes, AcNpcSpShop::UNIT_KIND_NOOKS_HOMES, 8, 0);
        break;
    case stage::NAME_MUSEUM_SHOP:
        PlaceItemsOfKind(&GetGardenPlus()->data.townData.shops.museumShop, AcNpcSpShop::UNIT_KIND_MUSEUM_SHOP, 3, 0);
        break;
    case stage::NAME_POLICE_BOX_A:
    case stage::NAME_POLICE_BOX_B: {
        // the lost and found: one item per unit of the kind in the order of the map (at most ten)
        const SvLostAndFound* lost = &GetGardenPlus()->data.townData.lostAndFound;
        if (FdInfo::GetCurrentField() == NULL) {
            break;
        }
        const u8* map = GetShopUnitMap(stage::GetCurrent());
        u32 n = 0;
        for (s32 z = 0; z < 16; z++) {
            for (s32 x = 0; x < 16; x++) {
                if (map[z * 16 + x] == AcNpcSpShop::UNIT_KIND_LOST_AND_FOUND) {
                    PlaceItemAt(*lost->GetDisplayItem(n), x, z);
                    if (++n >= 10) {
                        return;
                    }
                }
            }
        }
        break;
    }
    case stage::NAME_TOUR_DESK: {
        const netgame::Unknown954238::Items* items = &netgame::g_pUnknown954238->items;
        for (s32 i = 0; i < 4; i++) {
            s32 x;
            s32 z;
            if (FindFreeShopUnit(AcNpcSpShop::UNIT_KIND_ISLAND_SHOP, &x, &z)) {
                SvFgName item = items->GetIslandShopItem(i);
                PlaceItemAt(item, x, z);
            }
        }
        break;
    }
    case stage::NAME_AUTO_CAMP_L:
    case stage::NAME_AUTO_CAMP_R: {
        const SvCampground* campground = &GetGardenPlus()->data.townData.shops.campground;
        for (s32 i = 0; i < 2; i++) {
            s32 x;
            s32 z;
            if (FindFreeShopUnit(AcNpcSpShop::UNIT_KIND_CAMPGROUND, &x, &z)) {
                if (IsTwoUnitItem(campground->GetDisplayItem(i))) {
                    z--;
                }
                SvFgName item = campground->GetDisplayItem(i);
                PlaceItemAt(item, x, z);
            }
        }
        break;
    }
    default:
        break;
    }
}

// 0x00563F10 (name is ours)
void BuyShopItem(u8 stage, u8 index, u8 x, u8 z, u32 bells, const SvFgName* item)
{
    const u32 saveNo = SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO);
    ApplyShopItemBought(stage, index, x, z, bells, item, saveNo, true);
    SendShopItemBought(stage, index, x, z, bells, item, saveNo);
}

// 0x00563FD8 (name is ours)
void PlaceNooklingsItems()
{
    const SvShopZakka* zakka = &GetGardenPlus()->data.townData.shops.shopZakka;
    PlaceItemsOfKind(zakka, AcNpcSpShop::UNIT_KIND_UNKNOWN_6, 2, 0);
    PlaceItemsOfKind(zakka, AcNpcSpShop::UNIT_KIND_UNKNOWN_7, 2, 2);
    PlaceItemsOfKind(zakka, AcNpcSpShop::UNIT_KIND_UNKNOWN_8, 2, 4);
    PlaceItemsOfKind(zakka, AcNpcSpShop::UNIT_KIND_UNKNOWN_9, 2, 6);
    PlaceItemOfKind(zakka, AcNpcSpShop::UNIT_KIND_UNKNOWN_10, 8);
    PlaceItemsOfKind(zakka, AcNpcSpShop::UNIT_KIND_UNKNOWN_11, 2, 9);
    PlaceItemOfKind(zakka, AcNpcSpShop::UNIT_KIND_UNKNOWN_12, 11);
    PlaceItemOfKind(zakka, AcNpcSpShop::UNIT_KIND_UNKNOWN_13, 12);
    PlaceItemsOfKind(zakka, AcNpcSpShop::UNIT_KIND_UNKNOWN_14, 2, 13);
    PlaceItemsOfKind(zakka, AcNpcSpShop::UNIT_KIND_UNKNOWN_15, 2, 15);
    PlaceItemsOfKind(zakka, AcNpcSpShop::UNIT_KIND_UNKNOWN_17, 2, 17);
    PlaceItemsOfKind(zakka, AcNpcSpShop::UNIT_KIND_UNKNOWN_16, 5, 19);
}

// 0x00564674 (name is ours)
void ApplyShopItemBought(u8 stage, u8 index, u8 x, u8 z, u32 bells, const SvFgName* item, u32 saveNo,
                         bool isIgnoreMaster)
{
    switch (stage) {
    case stage::NAME_SHOP:
    case stage::NAME_CONVENIENCE_STORE:
    case stage::NAME_SUPERMARKET:
    case stage::NAME_HOME_CENTER:
    case stage::NAME_DEPARTMENT_STORE_2F: {
        SvShopZakka* zakka = &GetGardenData()->townData.shops.shopZakka;
        if (index != 255) {
            zakka->BuyItem(stage, index, x, z, isIgnoreMaster);
        }
        zakka->AddBellsSpent(bells);
        break;
    }
    case stage::NAME_DEPARTMENT_STORE_1F:
        // the ground floor: the Nooklings left (x below 8), Leif right
        if (x < 8) {
            SvShopZakka* zakka = &GetGardenData()->townData.shops.shopZakka;
            if (index != 255) {
                zakka->BuyItem(stage, index, x, z, isIgnoreMaster);
            }
            zakka->AddBellsSpent(bells);
            break;
        }
        // fallthrough
    case stage::NAME_FLORISTS:
    case stage::NAME_FLORISTS_HOME_IMPROVEMENT_CENTER: {
        SvLeifShop* leif = &GetGardenData()->townData.shops.leif;
        if (index != 255) {
            leif->SellItem(stage, index, x, z, isIgnoreMaster);
        }
        leif->AddBellsSpent(bells);
        break;
    }
    case stage::NAME_DEPARTMENT_STORE_3F:
        if (index != 255) {
            GetGardenData()->townData.shops.gracie.SellItem(stage, index, x, z, isIgnoreMaster);
        }
        break;
    case stage::NAME_TAILOR: {
        SvAbleSistersShop* able = &GetGardenData()->townData.shops.ableSisters;
        if (index != 255) {
            if (item->IsEmpty()) {
                able->SellItem(stage, index, x, z, isIgnoreMaster);
            } else {
                able->SetAbleSistersItem(stage, index, *item, x, z, isIgnoreMaster);
            }
        }
        able->AddBellsSpent(bells);
        break;
    }
    case stage::NAME_ACCESSORY_SHOP: {
        SvLabelleShop* labelle = &GetGardenData()->townData.shops.labelle;
        if (index != 255) {
            labelle->SellItem(stage, index, x, z, isIgnoreMaster);
        }
        labelle->AddBellsSpent(bells);
        break;
    }
    case stage::NAME_SHOE_SHOP: {
        SvKicksShop* kicks = &GetGardenData()->townData.shops.kicks;
        if (index != 255) {
            kicks->SellItem(stage, index, x, z, isIgnoreMaster);
        }
        kicks->AddBellsSpent(bells);
        break;
    }
    case stage::NAME_GALLERY: {
        // Redd: the item goes to the buyer (an empty item: it is taken off)
        SvReddShop* redd = &GetGardenData()->townData.shops.redd;
        if (index == 255) {
            break;
        }
        SvPlayer* buyer = netgame::Func3038EC(saveNo);
        if (buyer == NULL) {
            break;
        }
        if (item->IsEmpty()) {
            redd->RemoveItem(stage, index, x, z);
        } else {
            redd->SellItem(stage, index, x, z, isIgnoreMaster, &buyer->playerInfo);
        }
        break;
    }
    case stage::NAME_RECYCLE_SHOP:
        if (x <= 10) {
            // Re-Tail: bought (an empty item) or put up for sale by the player saveNo for the bells
            SvReTailShop* reTail = &GetGardenData()->townData.shops.reTail;
            if (index == 255) {
                break;
            }
            if (item->IsEmpty()) {
                reTail->SellItem(stage, index, x, z, bells, isIgnoreMaster);
            } else {
                reTail->SetPlayerItem(stage, index, item, saveNo, bells, isIgnoreMaster);
            }
        } else {
            // the counter
            SvTownShopsUnk13428* counter = &GetGardenData()->townData.shops.unk_0x13428;
            if (index == 255 || !item->IsEmpty()) {
                break;
            }
            counter->Func20D6C0(stage, index, x, z, isIgnoreMaster);
        }
        break;
    case stage::NAME_REAL_ESTATE_AGENCY:
        // (Nook's Homes: armlink removed the call of an empty function here)
        break;
    case stage::NAME_MUSEUM_SHOP:
        if (index != 255) {
            GetGardenData()->townData.shops.museumShop.SellItem(stage, index, x, z, isIgnoreMaster);
        }
        break;
    case stage::NAME_POLICE_BOX_A:
    case stage::NAME_POLICE_BOX_B:
        GetGardenData()->townData.lostAndFound.RemoveAt(index, x, z, isIgnoreMaster);
        break;
    case stage::NAME_AUTO_CAMP_L:
    case stage::NAME_AUTO_CAMP_R:
        if (index != 255) {
            GetGardenData()->townData.shops.campground.SellShopItem(stage, index, x, z, isIgnoreMaster);
        }
        break;
    case stage::NAME_TOUR_DESK:
    default:
        break;
    }
}

// 0x00564C4C (name is ours)
s32 FindShopItemIndex(s32 x, s32 z)
{
    if (static_cast<u32>(x) >= 16 || static_cast<u32>(z) >= 16) {
        return -1;
    }
    SvFgName item = Func6FABF0(x, z);
    if (item.IsEmpty()) {
        return -1;
    }
    switch (stage::GetCurrent()) {
    case stage::NAME_SHOP:
    case stage::NAME_CONVENIENCE_STORE:
    case stage::NAME_SUPERMARKET:
    case stage::NAME_HOME_CENTER:
    case stage::NAME_DEPARTMENT_STORE_2F:
        for (s32 i = 0; i < 24; i++) {
            if (IsSameItem(&item, GetGardenPlus()->data.townData.shops.shopZakka.GetDisplayItem(i))) {
                return i;
            }
        }
        break;
    case stage::NAME_DEPARTMENT_STORE_1F:
        for (s32 i = 0; i < 24; i++) {
            if (IsSameItem(&item, GetGardenPlus()->data.townData.shops.shopZakka.GetDisplayItem(i))) {
                return i;
            }
        }
        for (s32 i = 0; i < 11; i++) {
            if (IsSameItem(&item, GetGardenPlus()->data.townData.shops.leif.GetDisplayItem(i))) {
                return i;
            }
        }
        break;
    case stage::NAME_FLORISTS:
    case stage::NAME_FLORISTS_HOME_IMPROVEMENT_CENTER:
        for (s32 i = 0; i < 11; i++) {
            if (IsSameItem(&item, GetGardenPlus()->data.townData.shops.leif.GetDisplayItem(i))) {
                return i;
            }
        }
        break;
    case stage::NAME_DEPARTMENT_STORE_3F:
        if (GetGardenData()->townData.shops.gracie.Func302940()) {
            for (s32 i = 0; i < 18; i++) {
                if (IsSameItem(&item, GetGardenPlus()->data.townData.shops.gracie.GetDisplayItem(i))) {
                    return i;
                }
            }
        } else {
            for (s32 i = 0; i < 17; i++) {
                if (IsSameItem(&item, GetGardenPlus()->data.townData.shops.gracie.GetDisplayItem(i))) {
                    return i;
                }
            }
        }
        break;
    case stage::NAME_SHOE_SHOP:
        for (s32 i = 0; i < 6; i++) {
            if (IsSameItem(&item, GetGardenPlus()->data.townData.shops.kicks.GetDisplayItem(i))) {
                return i;
            }
        }
        break;
    case stage::NAME_TAILOR:
        if (item.Func30F704()) {
            // a design: only the design items, compared with their design
            for (s32 i = 5; i < 13; i++) {
                if (IsSameDesignItem(&item, GetGardenPlus()->data.townData.shops.ableSisters.GetDisplayItem(i))) {
                    return i;
                }
            }
        } else {
            for (s32 i = 0; i < 13; i++) {
                if (IsSameItem(&item, GetGardenPlus()->data.townData.shops.ableSisters.GetDisplayItem(i))) {
                    return i;
                }
            }
        }
        break;
    case stage::NAME_ACCESSORY_SHOP:
        for (s32 i = 0; i < 7; i++) {
            if (IsSameItem(&item, GetGardenPlus()->data.townData.shops.labelle.GetDisplayItem(i))) {
                return i;
            }
        }
        break;
    case stage::NAME_GALLERY:
        for (s32 i = 0; i < 4; i++) {
            if (IsSameItem(&item, GetGardenPlus()->data.townData.shops.redd.GetDisplayItem(i))) {
                return i;
            }
        }
        break;
    case stage::NAME_RECYCLE_SHOP: {
        if (x < 11) {
            const s32 index = GetShopUnitIndex(AcNpcSpShop::UNIT_KIND_RETAIL, x, z);
            if (index < 0) {
                return -1;
            }
            return index;
        }
        if (GetShopUnitIndex(AcNpcSpShop::UNIT_KIND_COUNTER, x, z) < 0) {
            return -1;
        }
        return SvGetPlayerSaveNo(netgame::PLAYER_NO_0);
    }
    case stage::NAME_REAL_ESTATE_AGENCY:
        for (s32 i = 0; i < 8; i++) {
            if (IsSameItem(&item, GetGardenPlus()->data.townData.shops.nooksHomes.GetDisplayItem(i))) {
                return i;
            }
        }
        // fallthrough (as in the original)
    case stage::NAME_MUSEUM_SHOP:
        for (s32 i = 0; i < 3; i++) {
            if (IsSameItem(&item, GetGardenPlus()->data.townData.shops.museumShop.GetDisplayItem(i))) {
                return i;
            }
        }
        // fallthrough (as in the original)
    case stage::NAME_POLICE_BOX_A:
    case stage::NAME_POLICE_BOX_B:
        return GetShopUnitIndex(AcNpcSpShop::UNIT_KIND_LOST_AND_FOUND, x, z);
    case stage::NAME_TOUR_DESK:
        return GetShopUnitIndex(AcNpcSpShop::UNIT_KIND_ISLAND_SHOP, x, z);
    case stage::NAME_AUTO_CAMP_L:
    case stage::NAME_AUTO_CAMP_R:
        return GetShopUnitIndex(AcNpcSpShop::UNIT_KIND_CAMPGROUND, x, z);
    default:
        break;
    }
    return -1;
}

// 0x005652BC (name is ours)
u8 GetShopUnitKind(s32 x, s32 z)
{
    if (static_cast<u32>(x) >= 16 || static_cast<u32>(z) >= 16) {
        return 0;
    }
    return GetShopUnitMap(stage::GetCurrent())[z * 16 + x];
}

// 0x005652EC (name is ours)
s32 GetShopUnitIndex(u8 kind, s32 x, s32 z)
{
    if (FdInfo::GetCurrentField() == NULL) {
        return -1;
    }
    const u8* map = GetShopUnitMap(stage::GetCurrent());
    if (map[z * 16 + x] != kind) {
        return -1;
    }
    s32 index = 0;
    for (s32 row = 0; row < 16; row++) {
        for (s32 column = 0; column < 16; column++) {
            if (map[row * 16 + column] != kind) {
                continue;
            }
            if (x == column && z == row) {
                return index;
            }
            index++;
        }
    }
    return -1;
}

// 0x00565378 (name is ours)
void PlaceLeifItems()
{
    const SvLeifShop* leif = &GetGardenPlus()->data.townData.shops.leif;
    // (not while the shop is being renovated with the Nooklings: the town flag and the level 4)
    if (GetGardenPlus()->data.townData.townFlags.unk_0xA_6 && GetGardenPlus()->data.townData.shops.leif.unlockStatus == 4) {
        return;
    }
    PlaceItemOfKind(leif, AcNpcSpShop::UNIT_KIND_UNKNOWN_18, 0);
    PlaceItemsOfKind(leif, AcNpcSpShop::UNIT_KIND_UNKNOWN_19, 2, 1);
    PlaceItemsOfKind(leif, AcNpcSpShop::UNIT_KIND_UNKNOWN_20, 2, 3);
    PlaceItemOfKind(leif, AcNpcSpShop::UNIT_KIND_UNKNOWN_21, 5);
    PlaceItemsOfKind(leif, AcNpcSpShop::UNIT_KIND_UNKNOWN_22, 2, 6);
    PlaceItemsOfKind(leif, AcNpcSpShop::UNIT_KIND_UNKNOWN_23, 2, 8);
    PlaceItemOfKind(leif, AcNpcSpShop::UNIT_KIND_UNKNOWN_24, 10);
}

// 0x00565794 (name is ours)
bool FindFreeShopUnit(u8 kind, s32* xOut, s32* zOut)
{
    const Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return false;
    }
    const u8* map = GetShopUnitMap(stage::GetCurrent());
    for (s32 z = 0; z < 16; z++) {
        for (s32 x = 0; x < 16; x++) {
            if (map[z * 16 + x] != kind) {
                continue;
            }
            if (kind == AcNpcSpShop::UNIT_KIND_RETAIL || kind == AcNpcSpShop::UNIT_KIND_COUNTER ||
                kind == AcNpcSpShop::UNIT_KIND_CAMPGROUND) {
                // the items there may take two units: the unit behind must be free, too
                if (!field->GetFg(0, 0, x, z, 0)->IsEmpty() || !field->GetFg(0, 0, x, z - 1, 0)->IsEmpty()) {
                    continue;
                }
            } else if (!field->GetFg(0, 0, x, z, 0)->IsEmpty()) {
                continue;
            }
            *xOut = x;
            *zOut = z;
            return true;
        }
    }
    return false;
}

// 0x005658AC (name is ours)
void CountBellsSpent(u32 bells)
{
    AddBadgeValue(SV_BADGE_VALUE_BELLS_SPENT, bells);
    SvAddActivity(SV_ACTIVITY_BELLS_SPENT, bells);
    if (SvGetInitiativeInfo(SvInitiative::RetailTherapy)->goal <= bells) {
        SvGetCurrentPlayer()->initiative.AddProgress(SvInitiative::RetailTherapy,
                                                     SvGetInitiativeInfo(SvInitiative::RetailTherapy)->goal);
    }
}

// 0x0056590C (name is ours)
void PlaceGracieBargainItems()
{
    const SvGracieShop* gracie = &GetGardenPlus()->data.townData.shops.gracie;
    PlaceItemsOfKind(gracie, AcNpcSpShop::UNIT_KIND_UNKNOWN_16, 2, 0);
    PlaceItemOfKind(gracie, AcNpcSpShop::UNIT_KIND_UNKNOWN_17, 2);
    PlaceItemOfKind(gracie, AcNpcSpShop::UNIT_KIND_UNKNOWN_8, 3);
    PlaceItemsOfKind(gracie, AcNpcSpShop::UNIT_KIND_UNKNOWN_31, 2, 4);
    PlaceItemsOfKind(gracie, AcNpcSpShop::UNIT_KIND_UNKNOWN_25, 2, 6);
    PlaceItemsOfKind(gracie, AcNpcSpShop::UNIT_KIND_UNKNOWN_27, 2, 8);
    PlaceItemOfKind(gracie, AcNpcSpShop::UNIT_KIND_UNKNOWN_28, 10);
    PlaceItemsOfKind(gracie, AcNpcSpShop::UNIT_KIND_UNKNOWN_33, 2, 11);
    PlaceItemOfKind(gracie, AcNpcSpShop::UNIT_KIND_UNKNOWN_34, 13);
    PlaceItemOfKind(gracie, AcNpcSpShop::UNIT_KIND_UNKNOWN_35, 14);
    PlaceItemsOfKind(gracie, AcNpcSpShop::UNIT_KIND_UNKNOWN_36, 2, 15);
    PlaceItemOfKind(gracie, AcNpcSpShop::UNIT_KIND_UNKNOWN_37, 17);
}

// 0x00565F84 (name is ours)
const u8* GetShopUnitMap(u32 stage)
{
    switch (stage) {
    case stage::NAME_SHOP:
        return g_ShopUnitMapShop;
    case stage::NAME_CONVENIENCE_STORE:
        return g_ShopUnitMapConvenienceStore;
    case stage::NAME_SUPERMARKET:
        return g_ShopUnitMapSupermarket;
    case stage::NAME_HOME_CENTER:
        return g_ShopUnitMapHomeCenter;
    case stage::NAME_DEPARTMENT_STORE_1F:
        return g_ShopUnitMapDepartmentStore1F;
    case stage::NAME_DEPARTMENT_STORE_2F:
        return g_ShopUnitMapDepartmentStore2F;
    case stage::NAME_DEPARTMENT_STORE_3F:
        if (GetGardenData()->townData.shops.gracie.Func302940()) {
            return g_ShopUnitMapDepartmentStore3FBargain;
        }
        return g_ShopUnitMapDepartmentStore3F;
    case stage::NAME_FLORISTS:
        return g_ShopUnitMapFlorists;
    case stage::NAME_FLORISTS_HOME_IMPROVEMENT_CENTER:
        return g_ShopUnitMapFloristsHomeImprovementCenter;
    case stage::NAME_SHOE_SHOP:
        return g_ShopUnitMapShoeShop;
    case stage::NAME_TAILOR:
        return g_ShopUnitMapTailor;
    case stage::NAME_ACCESSORY_SHOP:
        return g_ShopUnitMapAccessoryShop;
    case stage::NAME_GALLERY:
        return g_ShopUnitMapGallery;
    case stage::NAME_RECYCLE_SHOP:
        return g_ShopUnitMapRecycleShop;
    case stage::NAME_REAL_ESTATE_AGENCY:
        return g_ShopUnitMapRealEstateAgency;
    case stage::NAME_MUSEUM_SHOP:
        return g_ShopUnitMapMuseumShop;
    case stage::NAME_POLICE_BOX_A:
    case stage::NAME_POLICE_BOX_B:
        return g_ShopUnitMapPoliceBox;
    case stage::NAME_TOUR_DESK:
        return g_ShopUnitMapTourDesk;
    case stage::NAME_AUTO_CAMP_L:
        return g_ShopUnitMapAutoCampL;
    case stage::NAME_AUTO_CAMP_R:
        return g_ShopUnitMapAutoCampR;
    default:
        return g_ShopUnitMapNone;
    }
}
