#include "Sv/dSvNpcMove.h"

#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvNpcDay.h"
#include "Sv/dSvPlayer.h"
#include "Npc/dNpcVillager.h"
#include "event/event_Extern.h"
#include "field/field_Extern.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "Other/dTicketList.h"
#include "Npc/npc_Extern.h"
#include "Sv/dSvNpcRequests.h"
#include "Ac/dAcNpcNmlExtern.h"
#include "Bs/dBsGrowUpExtern.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Other/dHelpers30.h"
#include "Other/dHelpers31.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvNpcSickness.h"
#include "Sv/dSvPersonalId.h"
#include "Other/dRegion.h"
#include "event/dEventBase.h"
#include "script/dPhrase.h"
#include "script/dWordNumDigit.h"
#include "netgame/netgame_Api.h"
#include "script/dScriptExtern.h"
#include "script/dStrCommonLabel.h"
#include "script/dStrMgr.h"
#include "script/dWordPtrSv.h"
#include "Bs/dBsSvDemo.h"
#include "Sv/dSvHouse.h"
#include "sead/seadCheckedArray.h"
#include "Npc/dNpcFeeling.h"
#include "Other/dFriendList.h"
#include "Sound/sound_Extern.h"
#include "event/event_Api.h"
#include "Ac/dAcNpcNml_TalkRcpt.h"
#include "sead/seadFixedSafeString.h"
#include "Other/dMailLoadAdapt.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "stage/stage_Api.h"
#include "script/dItemFilters.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Sv/dSvHolder.h"
#include "Bs/dBsNpcMgr.h"
#include "Ac/dAcNpcSpShopExtern.h"
#include "field/dFieldBuilderUtil.h"
#include "sead/seadRandom.h"
#include "Other/dTourData.h"
#include "Sv/dSvFgBlock.h"
#include "Sv/dSvProcExtern.h"
#include "Sv/dSvNpcGifts2.h"
#include <string.h>

// The ARM part of the daily functions of the villagers (Sv/dSvNpcMove.h; all names are ours unless noted).

// one bit per letter of a villager (set by Func1138BC)
// 0x00AD655C
u16 g_UnknownAD655C[10];

// (the static initializer 0x00784E40 builds the globals of several files; TODO(merge): the method 0x00113704)
// 0x00AD6584
sead::Delegate1<SvNpc, script::Phrase*> g_NpcPhraseDelegate;

// the Thumb part of the file
#pragma thumb

// The Thumb part of the daily functions of the villagers (Sv/dSvNpcMove.h; all names are ours unless noted).

namespace {
// (inline, like BitSet32::Add/Remove) a place of the set is set / cleared
inline void AddBit(BitSet32* set, u32 index)
{
    if (index < set->num && !(set->bits & (1 << index))) {
        set->bits |= 1 << index;
        set->count++;
    }
}
inline void RemoveBit(BitSet32* set, u32 index)
{
    if (index < set->num && (set->bits & (1 << index))) {
        set->bits &= ~(1 << index);
        set->count--;
    }
}

} // namespace

// ---- the villagers of the town ----

// (the items of the room of the villager in its hut of the tour) the first ten items of the room layout give the places
// and orientations (ids 0x6000..0x6003) of the ten furniture items of the villager entry; usual furniture (not the kinds
// 36, 39, 40, no parameter kind) is put rotated into layer 0; on the level 0 of the tour they are taken out at random
// until at most five are left; the items left are remembered for the hut. The original returns false (an unknown
// villager or place id) or true.
// 0x00112300 (name is ours)
bool Func112300(const FgDataItem* items, SvFgBlock* layer0, SvFgBlock* layer1, sead::Random* random, u16 villager,
                u32 hut, bool isLevel0)
{
    (void)layer1;
    const UnknownA8449CEntry* entry = GetVillagerTableEntry(&g_UnknownA8449C, villager);
    if (entry == NULL) {
        return false;
    }
    const SvFgName* furniture = reinterpret_cast<const SvFgName*>(entry->furniture);
    SvFgName item;
    SvFgName rotated;
    SvFgName placed[10];
    BitSet32 set;
    set.num = 10;
    set.bits = 0;
    set.count = 0;
    for (u32 i = 0; i < 10; i++) {
        placed[i] = SvFgName::s_Empty;
        u32 orientation;
        switch (items[i].id - 0x6000) {
        case 0:
            orientation = 1;
            break;
        case 1:
            orientation = 3;
            break;
        case 2:
            orientation = 0;
            break;
        case 3:
            orientation = 2;
            break;
        default:
            return false;
        }
        item = furniture[i];
        if (item.IsEmpty()) {
            continue;
        }
        const item::Kind kind = item.GetKind();
        if (kind == 36 || kind == 39 || kind == 40) {
            continue;
        }
        // (the original calls GetItemParamKind twice and tests the second result)
        GetItemParamKind(&item);
        if (GetItemParamKind(&item) != 0) {
            continue;
        }
        rotated.Func311860(item, orientation);
        layer0->SetFg(rotated, items[i].x, items[i].z);
        AddBit(&set, i);
        placed[i] = rotated;
    }
    if (isLevel0) {
        u32 num = set.count;
        while (num > 5) {
            u32 n = random->getU32(num);
            if (static_cast<u32>(set.count) <= n) {
                continue;
            }
            // (inline, like BitSet32::GetNth) the set index of the rank n
            u32 index;
            for (index = 0; static_cast<s32>(index) < static_cast<s32>(set.num); index++) {
                if (set.bits & (1 << index)) {
                    if (n == 0) {
                        break;
                    }
                    n--;
                }
            }
            if (static_cast<s32>(index) >= static_cast<s32>(set.num) || index >= 10) {
                continue;
            }
            RemoveBit(&set, index);
            layer0->SetFg(SvFgName::s_Empty, items[index].x, items[index].z);
            placed[index] = SvFgName::s_Empty;
            num--;
        }
    }
    for (u32 i = 0; i < 10; i++) {
        if (!placed[i].IsEmpty()) {
            Func6C59BC(&TourData::s_pInstance->m_Seed, &placed[i], hut);
        }
    }
    return true;
}

// ---- the villager table entries ----

// ---- the villagers ----

// an item of some kinds (furniture, clothing, umbrellas, bugs, fish, fossils, gyroids, plants, art) is put at the front
// of a list of eight items (SvNpcHomeHistory::unk_0x62 / unk_0x82); the last one drops out, other kinds are ignored
// 0x0011438C (name is ours)
void Func11438C(SvFgName* items, const SvFgName* item)
{
    switch (item->GetKind()) {
    case item::KIND_DUMMY_WALL:
    case item::KIND_CARPET:
    case item::KIND_DUMMY_FTR:
    case item::KIND_TOPS:
    case item::KIND_CAP:
    case item::KIND_ACCE:
    case item::KIND_UMBRELLA:
    case item::KIND_INSECT:
    case item::KIND_FISH:
    case item::KIND_FOSSIL:
    case item::KIND_HANIWA:
    case item::KIND_SEED:
    case item::KIND_SEEDLING:
    case item::KIND_SEEDLING_BUSH:
    case item::KIND_FLOWER:
    case item::KIND_PICTURE:
    case item::KIND_FAKE_PICTURE:
    case item::KIND_SCULPTURE:
    case item::KIND_FAKE_SCULPTURE:
        for (u32 i = 7; i > 0; i--) {
            items[i] = items[i - 1];
        }
        items[0] = *item;
        break;
    default:
        break;
    }
}

#pragma arm
