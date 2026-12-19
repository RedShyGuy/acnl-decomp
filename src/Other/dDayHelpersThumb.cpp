// The Thumb part of the helpers of the day change (Other/dDayHelpers.h; names are ours unless noted).

#include "Other/dDayHelpers.h"

#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Sc/dScStageExtern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvNpcDay.h"
#include "Sv/dSvNpcMove.h"
#include "Sv/dSvNpcRef.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "stage/stage_Api.h"

namespace {
// the villagers of the town
const u32 VILLAGER_NUM = 10;
// the room of a villager: 16 x 16 spots in two layers
const s32 ROOM_SIZE = 16;
const u32 ROOM_LAYER_NUM = 2;
// the items of the room layout that Func319CC8 looks at / the places of their indices
const s32 ROOM_ITEM_NUM = 10;
const s32 ROOM_ITEM_PLACE_NUM = 4;
// the values of Func3054B8 are below this one (0..2)
const u32 ITEM_VALUE_NONE = 3;
} // namespace

// 0x00319650
void Func319650(const SvNpcRef* npc, bool isOn)
{
    const u32 villager = FindVillagerIndex(npc, GetGardenPlus()->data.npcData.npcs, VILLAGER_NUM);
    if (villager >= VILLAGER_NUM) {
        return;
    }
    u32* bits = &g_NpcDayState.unk_0x8;
    const u32 bit = 1 << villager;
    if (((*bits & bit) != 0) == isOn) {
        return;
    }
    for (s32 z = 0; z < ROOM_SIZE; z++) {
        for (s32 x = 0; x < ROOM_SIZE; x++) {
            for (u32 layer = 0; layer < ROOM_LAYER_NUM; layer++) {
                Func319770(x, z, layer, true, stage::GetCurrent());
            }
        }
    }
    if (isOn) {
        *bits |= bit;
    } else {
        *bits &= ~bit;
    }
    g_UnknownAD655C[villager] = 0;
}

// 0x00319CC8 (the index-th of the first four items of the room layout of the villager that pass Func30B658 and Func3196E0;
// when all of them have the same value of Func3054B8 and it is not 0, the index 2 and 3 take the item before; -1: none)
s32 Func319CC8(SvNpc* npc, s32 index)
{
    if (static_cast<u32>(index) >= ROOM_ITEM_PLACE_NUM) {
        return -1;
    }
    s32 places[ROOM_ITEM_PLACE_NUM];
    for (s32 i = 0; i < ROOM_ITEM_PLACE_NUM; i++) {
        places[i] = -1;
    }
    bool isSame = true;
    u32 value = ITEM_VALUE_NONE;
    s32 count = 0;
    SvFgName item;
    if (npc->status.isBoxed) {
        return -1;
    }
    for (s32 i = 0; i < ROOM_ITEM_NUM; i++) {
        item = Func30B5A8(npc, i);
        if (!Func30B658(&item) || !Func3196E0(&item)) {
            continue;
        }
        const u32 itemValue = Func3054B8(&item);
        if (value >= ITEM_VALUE_NONE) {
            value = itemValue;
        } else if (value != itemValue) {
            isSame = false;
        }
        places[count++] = i;
        if (count >= ROOM_ITEM_PLACE_NUM) {
            break;
        }
    }
    if (count == 0) {
        return -1;
    }
    if (!isSame || value == 0) {
        return places[index];
    }
    if (index < 2) {
        return places[0];
    }
    return places[index - 1];
}
