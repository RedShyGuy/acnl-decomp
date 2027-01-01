#include "Other/dDayHelpers2.h"

#include "Item/item_Api.h"
#include "netgame/netgame_Api.h"
#include "Npc/dNpcId.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvTown.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "Other/dHeapInit.h"
#include "sead/seadFileDevice.h"
#include "sead/seadMainFileDevice.h"
#include "sead/seadNew.h"
#include "script/dScriptExtern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"
#include "Player/dPlayerWork.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "field/field_Extern.h"
#include "stage/stage_Extern.h"
#include "weather/weather_Api.h"
#include "Other/dAddressBook.h"
#include "Other/dFriendList.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvShared.h"
#include "Sv/dSvPlayerInventory.h"
#include "fgobj/fgobj_Extern.h"
#include "script/dIWord.h"
#include "Bank/bank_Extern.h"
#include "nn/friends/CTR/detail/detail_Api.h"
#include "Ac/dAcFtr.h"
#include "Ac/dAcFtrExtern.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "event/event_Extern.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvNpcRequests.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Other/dHelpers30.h"
#include "Sv/dSvTownShopsDay.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Other/dCatalogList.h"
#include "Bs/dBsMenuItemExtern.h"
#include "Other/dHelpers31.h"
#include "Sv/dSvFgNameExtern.h"
#include "ftr/dRemakeTexLoader.h"
#include "env/dEnvironment.h"
#include "Sv/dSvMuseum.h"
#include "stage/stage_Api.h"
#include "Sv/dSvNpcRef.h"
#include "Sv/dSvPersonalId.h"
#include "netgame/dPacketId.h"
#include <string.h>

// Game helpers reached from the day change of the town (list E3; names are ours unless noted).

// ---------------------------------------------------------------------------------------------------------------------
// Small helpers

namespace {
const u32 ENC_VALUE_KEY = 0x8F187432;

// (inline) the check byte of an obfuscated word
inline u8 GetEncCheck(u32 word)
{
    return word + (word >> 24) + ((word >> 16) + (word >> 8)) + 186;
}

} // namespace

// 0x006148C4 (name is ours)
// bit 0 of SvPlayer::hasTpcPic is set: the picture behind it is valid (photo::Mgr::CaptureTpcPicture 0x5B3594 ends
// with this as a tail call on its argument)
void SetTpcPictureValid(u32* hasTpcPic)
{
    *hasTpcPic |= 1;
}

// (an item of the 40 items of the island box; s_Empty for 40 or more and for the other items)
// 0x00720E88
const SvFgName* Func720E88(const SvFgName* islandBox, u32 index)
{
    if (index < 40) {
        const SvFgName* item = &islandBox[index];
        if (item->IsEmpty() || item->IsUsual() || item->Func769190()) {
            return item;
        }
    }
    return &SvFgName::s_Empty;
}

// ---------------------------------------------------------------------------------------------------------------------
// Items

namespace {
// (inline) the kind of an item (KIND_DEFAULT when it has none)
inline u8 GetKindInline(const SvFgName& item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(item);
    if (entry == NULL || entry->kind >= item::KIND_END) {
        return item::KIND_DEFAULT;
    }
    return entry->kind;
}

// (inline) item::GetIndex
inline s32 GetIndexInline(const SvFgName& item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(item);
    if (entry == NULL) {
        return -1;
    }
    const s32 name = item.id & ~0x8000;
    const u8 kind = entry->kind < item::KIND_END ? entry->kind : static_cast<u8>(item::KIND_DEFAULT);
    return name - Func5360A8(kind)->first;
}

// (inline) the item of a kind with the same index as another item
inline u16 GetItemOfKind(const SvFgName& item, u8 kind)
{
    const s32 index = GetIndexInline(item);
    const ItemNameRange* range = Func5360A8(kind);
    if (static_cast<u32>(index) < range->count) {
        return range->first + index;
    }
    return SvFgName::NAME_EMPTY;
}

} // namespace

// (the single fruit of a basket of fruit: the same index in the kind KIND_FRUIT / KIND_GOOD_FRUIT; NAME_EMPTY for other
// items)
// 0x0076A3EC
u16 Func76A3EC(const SvFgName& item)
{
    const u8 kind = GetKindInline(item);
    if (kind == item::KIND_MT_FRUIT) {
        return GetItemOfKind(item, item::KIND_FRUIT);
    }
    if (kind == item::KIND_GOOD_MT_FRUIT) {
        return GetItemOfKind(item, item::KIND_GOOD_FRUIT);
    }
    return SvFgName::NAME_EMPTY;
}

// (the basket of a single fruit: the same index in the kind KIND_MT_FRUIT / KIND_GOOD_MT_FRUIT; NAME_EMPTY for other
// items)
// 0x0076B5AC
u16 Func76B5AC(const SvFgName& item)
{
    const u8 kind = GetKindInline(item);
    if (kind == item::KIND_FRUIT) {
        return GetItemOfKind(item, item::KIND_MT_FRUIT);
    }
    if (kind == item::KIND_GOOD_FRUIT) {
        return GetItemOfKind(item, item::KIND_GOOD_MT_FRUIT);
    }
    return SvFgName::NAME_EMPTY;
}

// (only called by the CRO modules; meaning of the values unknown) 97 in the dream town; in the hours 6..22 (early bird
// ordinance), 2..8 and 9..23 (night owl ordinance) or 9..22: 20 when the own player has not finished the first day,
// else -1; outside of them 15 (early bird), 16 (night owl) or 14
// 0x007188D4
s32 Func7188D4()
{
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return 97;
    }
    const s8 hour = time::GetCurrentDate()->hour;
    if (GetGardenPlus()->data.townData.shops.shopZakka.IsEarlyBirdOrdinance()) {
        if (static_cast<u32>(hour - 6) < 17) {
            goto open;
        }
    } else if (GetGardenPlus()->data.townData.shops.shopZakka.IsNightOwlOrdinance()) {
        if (static_cast<u32>(hour - 2) >= 7) {
            goto open;
        }
    } else if (static_cast<u32>(hour - 9) < 14) {
        goto open;
    }
    if (GetGardenPlus()->data.townData.shops.shopZakka.IsEarlyBirdOrdinance()) {
        return 15;
    }
    return GetGardenPlus()->data.townData.shops.shopZakka.IsNightOwlOrdinance() ? 16 : 14;
open:
    if (PlayerGetOwnSvPlayer() != NULL && !PlayerGetOwnSvPlayer()->playerFlags.finishedFirstDay) {
        return 20;
    }
    return -1;
}

// 0x007D20C8
void Func7D20C8(u8 target, const ItemResultPayload* data)
{
    if (!netgame::IsMultiPlayer()) {
        return;
    }
#pragma pack(push, 1)
    struct Packet {
        u8 kind;
        ItemResultPayload payload;
    };
#pragma pack(pop)
    Packet packet;
    // (NpcPacketKind 18, not named yet)
    packet.kind = 18;
    packet.payload = *data;
    netgame::EnqueuePacket(netgame::PACKET_UNKNOWN_65, static_cast<netgame::PlayerNo>(target), &packet, sizeof(packet));
}
