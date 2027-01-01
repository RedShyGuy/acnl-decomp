// The records of the villagers and of the players around the requests of the villagers (Sv/dSvNpcRequests.h; all names
// are ours).

#include "Sv/dSvNpcRequests.h"

#include <string.h>
#include <new>

#include "Ac/dAcNpcNml.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Item/item_Api.h"
#include "Npc/dNpcId.h"
#include "Player/dPlayerWork.h"
#include "Other/dHelpers31.h"
#include "Search/dSearchCandXZ.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvPlayerActivity.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Bs/dBsSvDemo.h"
#include "Npc/dNpcFeeling.h"
#include "Npc/dNpcLetterPaper.h"
#include "Npc/dNpcVillager.h"
#include "Other/dHelpers30.h"
#include "Sv/dSvMail.h"
#include "Other/dMailLoadAdapt.h"
#include "Other/dHelpers2F.h"
#include "Ac/dAcNpcNml_TalkRcpt.h"
#include "field/dFdInfo.h"
#include "netgame/netgame_Api.h"
#include "script/dPhrase.h"
#include "script/dWordFix.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvNpcDay.h"
#include "Sv/dSvNpcMove.h"
#include "Sv/dSvNpcSickness.h"
#include "Sv/dSvProcExtern.h"
#include "event/event_Extern.h"
#include "fgobj/fgobj_Extern.h"
#include "netgame/dGameFunctions.h"
#include "sead/seadFixedSafeString.h"
#include "Sv/dSvPlayer.h"
#include "field/dField.h"
#include "field/field_Extern.h"
#include "script/dScriptExtern.h"
#include "stage/stage_Api.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "Sound/sound_Extern.h"
#include "Sv/dSvDayChangeB.h"
#include "Other/dDayHelpers.h"
#include "Sv/dSvNpcGifts2.h"
#include "Sv/dSvNpcGifts.h"
#include "math/dRandom.h"
#include "stage/stage_Extern.h"
#include "Other/dAddressBook.h"
#include "Other/dCatalogList.h"
#include "Sv/dSvShared.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvNpcRef.h"
#include "Sv/dSvPlayerInventory.h"
#include "netgame/dNetGameMgr.h"
#include "Sv/dSvTown.h"
#include "Ac/dAcFtr.h"
#include "Bs/dBsMenuItemExtern.h"
#include "decomp.h"
#include "event/dEventBase.h"
#include "field/dFieldAttribute.h"
#include "Sv/dSvFgName.h"

namespace {

// the lost item of a villager (kind KIND_LOST_QUEST) on the town field is removed (the first one found)
// (ARMCC embeds it in all three callers)
inline bool RemoveLostItemFromField()
{
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field != NULL) {
        for (s32 z = 16; z < 80; z++) {
            for (s32 x = 16; x < 96; x++) {
                const SvFgName* fg = field->GetFg(x, z, 0);
                if (fg != NULL && fg->GetKind() == item::KIND_LOST_QUEST) {
                    field->PlaceItem(SvFgName::s_Empty, x, z, 0);
                    return true;
                }
            }
        }
    }
    return false;
}

// the lost item in the pockets of a player becomes dust (KIND_LOST_QUEST_DUST) and the villager learns it from the player
inline void SpoilLostItemInPockets(SvNpcDataUnk1764E* data)
{
    SvPlayerData* players = &GetGardenData()->players;
    for (s32 i = 0; i < 4; i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player == NULL || !player->playerInfo.IsValid()) {
            continue;
        }
        for (u32 slot = 0; slot < 16; slot++) {
            SvFgName item(*player->inventory.GetItem(slot));
            if (item.GetKind() == item::KIND_LOST_QUEST) {
                if (item.ChangeKind(item::KIND_LOST_QUEST, item::KIND_LOST_QUEST_DUST)) {
                    Func2BFF98(&player->inventory, slot, &item, 0, 1);
                }
                SvNpc* npc = GetGardenData()->GetNpcData()->villagers.Func305AC0(data->villager);
                if (npc != NULL) {
                    npc->Func112FB0(-2, player, 1);
                }
                return;
            }
        }
    }
}

// no lost item (the state bytes of the record)
inline void ResetLostItem(SvNpcDataUnk1764E* data)
{
    data->unk_0x8 = 33;
    data->unk_0x9 = 1;
    data->villager = -1;
}
} // namespace

// 0x005BC7D4 (name is ours)
void SvNpcDataUnk173F0::Func5BC7D4(s32 days)
{
    if (days == 0) {
        if (unk_0x46.unk_0x8 < 33 && unk_0x46.unk_0x9 < 4) {
            ClearNpcDataUnk173F0();
        }
        return;
    }
    if (days > 0) {
        s32 value = static_cast<s8>(unk_0x59) + days;
        if (value < -2) {
            value = -2;
        } else if (value > 10) {
            value = 10;
        }
        unk_0x59 = value;
    }
    if (unk_0x46.unk_0x8 < 33) {
        ClearNpcDataUnk173F0();
    }
}

// 0x005BC830 (name is ours)
void SvNpcDataUnk173F0::Func5BC830(u32 index, u8 value)
{
    if (index < 3) {
        unk_0x56[index] = value;
    }
}

// 0x005BC840 (name is ours)
void SvNpcDataUnk173F0::Func5BC840(u32 index)
{
    if (index < 3) {
        unk_0x5A[1] |= 1 << index;
    }
}

// 0x005BC85C
SvNpcDataUnk173F0::SvNpcDataUnk173F0()
{
    this->ClearNpcDataUnk173F0();
    unk_0x59 = 0xFE;
    unk_0x46.unk_0x9 = 5;
}

// (inline) the request of the record is over and it has no villager
inline void ClearVillager(SvNpcDataUnk1764E* data)
{
    data->unk_0x8 = 33;
    data->villager = -1;
}

// 0x005BC8C8 (name is ours)
void SvNpcDataUnk1764E::Func5BC8C8()
{
    unk_0x8 = 33;
    time::SvTimeClear(&this->time);
    unk_0x9 = 0xFF;
    unk_0xA = 9;
    time::SvTimeSet(&this->time, *time::GetCurrentDate());
    ClearVillager(this);
    unk_0x9 = 2;
}

// 0x005BC914 (name is ours)
bool Func5BC914(SvNpcDataUnk1764E* /* data */)
{
    return RemoveLostItemFromField();
}

// 0x005BC9B0 (name is ours)
void SvNpcDataUnk1764E::Func5BC9B0()
{
    SpoilLostItemInPockets(this);
}

// 0x005BCAE0 (name is ours)
void SvNpcDataUnk1764E::Func5BCAE0(s32 villager)
{
    unk_0x8 = 33;
    unk_0x9 = 1;
    this->villager = -1;
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field == NULL) {
        return;
    }
    SearchCandXZ<16, 16> units;
    for (s32 i = 0; i < 4; i++) {
        units.Reset();
        s32 blockX = (Func2FF638(5) + 1) * 16;
        s32 blockZ = (Func2FF638(4) + 1) * 16;
        for (s32 z = 0; z < 16; z++) {
            for (s32 x = 0; x < 16; x++) {
                const SvFgName* fg = field->GetFg(x + blockX, z + blockZ, 0);
                if (!HasAttributeFlag02At(x + blockX, z + blockZ, FIELD_NAME_TOWN) || fg == NULL || !fg->IsEmpty()) {
                    units.Remove(z * units.m_Width + x);
                }
            }
        }
        s32 index = units.Pick();
        if (index >= 0) {
            s32 z = index / units.m_Width;
            s32 x = index % units.m_Width;
            unk_0x8 = 13;
            unk_0x9 = 0;
            const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
            if (now != NULL) {
                time::SvTimeSet(&this->time, *now);
            }
            unk_0xA = 3;
            this->villager = villager;
            SvFgNameSet set;
            set.Func302978(item::KIND_LOST_QUEST);
            SvFgName item = set.PickFgName();
            field->PlaceItem(item, x + blockX, z + blockZ, 0);
            return;
        }
    }
}

// 0x005BCFD0
SvNpcDataUnk1764E::SvNpcDataUnk1764E()
{
    unk_0x8 = 33;
    time::SvTimeClear(&time);
    unk_0x9 = 0xFF;
    unk_0xA = 9;
}

// 0x005BCCCC (name is ours)
void SvNpcDataUnk1764E::Func5BCCCC()
{
    nn::fnd::DateTimeParameters today = *time::GetCurrentDate();
    time::Func308EF0(&today);
    nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&this->time);
    time::Func308EF0(&date);
    s32 days = time::Func2FD4D8(&today, &date, true);
    if (villager == -1) {
        if (days < 0) {
            time::SvTimeSet(&this->time, today);
        }
        return;
    }
    if (days >= 2) {
        RemoveLostItemFromField();
        SpoilLostItemInPockets(this);
        ResetLostItem(this);
    } else if (days == 1) {
        if (RemoveLostItemFromField()) {
            ResetLostItem(this);
        }
    }
}

namespace {
// (the time capsules of the talk flow "Q03", the item NAME_TIME_CAPSULE; the letter of a buried capsule has
// SvMail::letterType 0x80 + the index)

// the time capsule of an index (0..7: player index * 2 + slot; others: the first)
inline svqst::TimeCapsule* CapsuleAt(SvTimeCapsuleList* capsules, u32 index)
{
    if (index < 8) {
        return &capsules->capsules[index >> 1][index & 1];
    }
    return capsules->capsules[0];
}

inline SvTimeCapsuleList* GetTimeCapsules()
{
    return &GetGardenData()->GetNpcData()->villagers.unk_0x17448;
}

// the time of the record becomes now (if there is a date)
inline void SetTimeNow(SvTime* time)
{
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    if (now != NULL) {
        time::SvTimeSet(time, *now);
    }
}
} // namespace

// 0x005BBCF0 (name is ours)
void SvTimeCapsuleList::Func5BBCF0(u32 saveNo)
{
    for (s32 i = 0; i < 2; i++) {
        capsules[saveNo][i].Func5BAB68();
    }
}

// 0x005BBD14 (name is ours)
svqst::TimeCapsule* Func5BBD14(SvTimeCapsuleList* capsules, SvPlayer* player)
{
    u32 index = GetGardenPlus()->data.players.GetIndex(player);
    if (index < 4) {
        for (s32 i = 0; i < 2; i++) {
            if (capsules->capsules[index][i].unk_0x8 >= 33) {
                return &capsules->capsules[index][i];
            }
        }
    }
    return NULL;
}

// 0x005BBD70 (name is ours)
svqst::TimeCapsule* Func5BBD70(SvTimeCapsuleList* capsules, u32 index)
{
    return CapsuleAt(capsules, index);
}

// 0x005BBD8C (name is ours)
void Func5BBD8C(SvTimeCapsuleList* capsules, s32 days)
{
    for (s32 i = 0; i < 4; i++) {
        for (s32 j = 0; j < 2; j++) {
            capsules->capsules[i][j].Func5BADA0(days);
        }
    }
}

// 0x005BBE6C
void BuryTimeCapsule(s32 index, s32 x, s32 z)
{
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return;
    }
    SvMail* letter = GetMailboxLetter(player->letters, index);
    if (letter == NULL || !(letter->letterType & 0x80)) {
        return;
    }
    svqst::TimeCapsule* capsule = CapsuleAt(GetTimeCapsules(), letter->letterType & 7);
    capsule->unitX = x;
    capsule->unitZ = z;
    ClearMailboxLetter(player->letters, index);
}

// 0x005BC160 (name is ours)
bool Func5BC160(const SvFgName* item)
{
    SvTimeCapsuleList* capsules = GetTimeCapsules();
    if (!item->IsName(SvFgName::NAME_TIME_CAPSULE)) {
        return false;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL || Func71E954(player->letters) < 0) {
        return false;
    }
    svqst::TimeCapsule* capsule = CapsuleAt(capsules, Func76BD80(item));
    capsule->Func5BA488(player);
    if (capsule->unk_0x9 == 6) {
        capsule->unk_0x9 = 10;
    } else {
        capsule->unitX = -1;
        capsule->unitZ = -1;
    }
    return true;
}

namespace {
// a villager (index) that has no move state (+0x250E is 0), no bit of Func30E90C with the arguments (2; 1, 0, 0) and no
// flag +0x250F, picked at random among them (-1: none)
inline s32 PickFreeVillager()
{
    s32 num = 0;
    s32 found = -1;
    SvNpc* npcs = GetGardenPlus()->data.npcData.villagers.npcs;
    for (s32 i = 0; i < 10; i++) {
        SvNpc* npc = static_cast<SvNpc*>(event::Func300928(npcs, i));
        if (npc == NULL || npc->unk_0x250E != 0) {
            continue;
        }
        Bits64 bits = SvVillagers::FromNpcs(npcs)->Func30E90C(npc, 2, 1, 0, 0);
        u32 count = 0;
        for (u32 bit = 0; bit < 33; bit++) {
            if (((reinterpret_cast<const u8*>(&bits)[bit >> 3] >> (bit & 7)) & 1) == 1) {
                count++;
            }
        }
        if (count != 0 || npc->unk_0x250F != 0) {
            continue;
        }
        num++;
        if (Func2FF638(num) == 0) {
            found = i;
        }
    }
    return found;
}
} // namespace

// 0x005BC218 (name is ours)
u32 Func5BC218()
{
    return PickFreeVillager();
}

// 0x005BC320 (name is ours)
void SvPlayerUnk8DFA::Func5BC320()
{
    if (unk_0xC >= 0) {
        return;
    }
    s32 villager = PickFreeVillager();
    if (static_cast<u32>(villager) < 10) {
        unk_0xC = villager;
    }
}

// 0x005BC43C (name is ours)
void SvPlayerUnk8DFA::Func5BC43C(u8 value)
{
    s8 old = unk_0xC;
    unk_0x8 = 33;
    time::SvTimeClear(&this->time);
    unk_0x9 = 0xFF;
    unk_0xA = 9;
    villager = -1;
    unk_0xC = old;
    if (Func51D8A4() == old) {
        Func2FE520(-1);
    }
    unk_0x8 = 4;
    unk_0x9 = 0;
    SetTimeNow(&this->time);
    unk_0xA = 3;
    villager = value;
}

// 0x005BC4C0
SvPlayerUnk8DFA::SvPlayerUnk8DFA()
{
    // (the head again after the constructor of SvNpcDataUnk1764E)
    unk_0x8 = 33;
    time::SvTimeClear(&time);
    unk_0x9 = 0xFF;
    unk_0xA = 9;
    villager = -1;
    unk_0xC = -1;
}

// 0x005BC51C
SvPlayerUnk8DFA::~SvPlayerUnk8DFA()
{
    // empty (in the original too)
}

// 0x005BC520 (name is ours)
bool SvNpcDataUnk173F0::Func5BC520(bool fromRecord, SvPlayer* player)
{
    // (a name that is built and not used: a removed debug output)
    sead::FixedSafeString<32> name(sead::SafeStringBase<char>("_%s_Q10"));
    SvNpc* npcs = GetGardenPlus()->data.npcData.villagers.npcs;
    SvNpc* npc;
    if (fromRecord) {
        npc = static_cast<SvNpc*>(event::Func300928(npcs, static_cast<s8>(unk_0x56[0])));
    } else {
        npc = Func119114(npcs, player->filledWithFF.villagerIds[4]);
    }
    if (npc == NULL) {
        return false;
    }
    SvMail mail;
    mail.Func30D044(npc->npc.villagerId, &player->playerInfo, 4,
               SvFgName::s_Empty, -1);
    u8 result;
    if (mail.Func2FF418(6, !fromRecord, &result)) {
        return true;
    }
    player->filledWithFF.Func30D960(4, npc->npc.villagerId, 0, 0);
    return false;
}

// 0x005BC708 (name is ours)
void SvNpcDataUnk173F0::Func5BC708(AcNpcNml* a, AcNpcNml* b, AcNpcNml* c, const SvPlayerId* player)
{
    ClearNpcDataUnk173F0();
    SvNpcDataUnk1764E* record = &unk_0x46;
    record->unk_0x8 = 18;
    record->unk_0x9 = 0;
    SetTimeNow(&record->time);
    record->unk_0xA = 9;
    unk_0x46.unk_0x9 = 0;
    if (a != NULL) {
        unk_0x56[0] = a->m_VillagerIndex;
    }
    if (b != NULL) {
        unk_0x56[1] = b->m_VillagerIndex;
    }
    if (c != NULL) {
        unk_0x56[2] = c->m_VillagerIndex;
    }
    netgame::AssignPlayerId(&unk_0x0, player);
    // (an empty loop over the three villagers: its body was removed)
    for (s32 i = 0; i < 3; i++) {
    }
    unk_0x5A[0] = GetRandom(2) * 5 + 10;
}

namespace {
// the empty head of a request record (the first eleven bytes: the time, the topic unk_0x8 (33: none), the state
// unk_0x9 and the kind unk_0xA); ARMCC inlines this into every clear and constructor
template <typename T>
inline void ClearRequestHead(T* data)
{
    data->unk_0x8 = 33;
    time::SvTimeClear(&data->time);
    data->unk_0x9 = 0xFF;
    data->unk_0xA = 9;
}

// a request record starts now with a topic (the state 0, the kind 3)
template <typename T>
inline void StartRequestHead(T* data, u8 topic)
{
    data->unk_0x8 = topic;
    data->unk_0x9 = 0;
    SetTimeNow(&data->time);
    data->unk_0xA = 3;
}

// the signature is set to the villager
inline void SetSignature(SvPetitionSignature* signature, const SvNpc* npc)
{
    signature->town.AssignTownId(&npc->npc.townData1);
    signature->villagerId = npc->npc.villagerId;
}

// the empty record SvNpcDataUnk173A4 (the appointments of the topics 14..17)
inline void ClearAppointment(SvNpcDataUnk173A4* data)
{
    data->unk_0x16.unk_0x8 = 33;
    time::SvTimeClear(&data->unk_0x16.time);
    data->unk_0x16.unk_0x9 = 0xFF;
    data->unk_0x16.unk_0xA = 9;
    netgame::ClearPlayerId(&data->unk_0x0);
    data->unk_0x16.villager = -1;
    data->unk_0x22 = 0;
    data->unk_0x23 = 0;
    data->unk_0x24 = 0;
}

inline void SendItemResult(const SvFgName* item, u8 value)
{
    ItemResultPayload payload;
    payload.itemId = item->GetFgNameId();
    payload.value = value;
    Func7D20C8(4, &payload);
}

// the group (0..11) of a topic: the first upper limit of s_RequestTopicLimits above it (12: none)
inline u32 GetTopicGroup(s32 topic)
{
    for (s32 i = 0; i < REQUEST_TOPIC_GROUP_NUM; i++) {
        if (topic < s_RequestTopicLimits[i]) {
            return static_cast<u8>(i);
        }
    }
    return REQUEST_TOPIC_GROUP_NUM;
}
} // namespace

// 0x005BA114 (name is ours)
bool Func5BA114(s32* value, u32 topic)
{
    // (true when the topic has a group; the callers do not read it)
    for (s32 i = 0; i < REQUEST_TOPIC_GROUP_NUM; i++) {
        if (static_cast<s32>(topic) < s_RequestTopicLimits[i]) {
            const u32 group = static_cast<u8>(i);
            if (group < REQUEST_TOPIC_GROUP_NUM) {
                *value = topic - s_RequestTopicStarts[group];
                return true;
            }
            return false;
        }
    }
    return false;
}

// 0x005BD6CC (name is ours)
void SvPlayerUnk8E08::Func5BD6CC(SvPlayer* player)
{
    unk_0x8 = 33;
    time::SvTimeClear(&this->time);
    unk_0x9 = 0xFF;
    unk_0xA = 9;
    time::SvTimeSet(&this->time, *time::GetCurrentDate());
    Func5BD8D4(player);
    unk_0x9 = 4;
}

// 0x005BD720 (name is ours)
bool Func5BD720(SvPlayer* player)
{
    const SvClubLol* club = &GetGardenPlus()->data.townData.shops.clubLol;
    if (club == NULL || club->unlockState < 2 || player == NULL) {
        return false;
    }
    if (!player->playerFlags.unk_0xC_6 && !player->playerFlags.unk_0xC_7) {
        return false;
    }
    SvPlayerUnk8E08* data = &player->unk_0x8E08;
    if (data->unk_0x8 < 33 && data->unk_0x9 < 3) {
        return false;
    }
    if (player->inventory.FindEmptySlot() < 0) {
        return false;
    }
    if (!time::SvTimeIsValid(&data->time) || data->unk_0x9 == 4) {
        return true;
    }
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&data->time);
    s32 days = time::Func2FD4D8(&date, now, true);
    if (days < 0) {
        days = -days;
    }
    return days > 3;
}

// 0x005BD81C (name is ours)
void SvPlayerUnk8E08::Func5BD81C(s32 days, SvPlayer* player)
{
    switch (unk_0x9) {
    case 0:
        if (days > 0) {
            if (Func7578D8(this, NULL)) {
                unk_0x9 = 2;
            }
        } else if (days != 0) {
            Func5BD8D4(player);
        }
        break;
    case 1:
        SvAddActivityOf(SV_ACTIVITY_VILLAGER_FAVOR, &player->playerInfo.playerData, 1);
        if (player != NULL) {
            player->badges.Func24BE64(22, 1);
        }
        // fall through
    case 2:
        if (days != 0) {
            Func5BD8D4(player);
        }
        break;
    }
}

// (inline) the place of a signature is free
inline void ClearSignature(SvPetitionSignature* signature)
{
    ClearTownId(&signature->town);
    signature->villagerId = 0xFFFF;
}

// 0x005BD8D4 (name is ours)
void SvPlayerUnk8E08::Func5BD8D4(SvPlayer* player)
{
    if (player != NULL && player->playerInfo.IsValid() && unk_0x8 < 33 && unk_0x9 < 3) {
        SvPlayerInventory* inventory = &player->inventory;
        for (u32 slot = 0; slot < 16; slot++) {
            SvFgName item(*inventory->GetItem(slot));
            if (item.GetKind() == item::KIND_SIGNATURE_QUEST &&
                item.ChangeKind(item::KIND_SIGNATURE_QUEST, item::KIND_SIGNATURE_QUEST_DUST)) {
                Func2BFF98(inventory, slot, &item, 0, 1);
            }
        }
    }
    unk_0x8 = 33;
    unk_0x9 = 3;
    SvPlayerUnk8E08* petition = this;
    ClearSignature(&petition->asker);
    for (u32 i = 0; i < 6; i++) {
        ClearSignature(&petition->signatures[i]);
    }
}

// 0x005BD9F4 (name is ours)
void SvPlayerUnk8E08::Func5BD9F4(SvPlayer* player, AcNpcNml* npc)
{
    Func5BD8D4(player);
    SvPlayerUnk8E08* petition = this;
    petition->unk_0xB4 = Func51DE28();
    SvNpc* svNpc = npc->m_pSvNpc;
    NpcNmlRecord* record = npc->m_pRecord;
    if (record != NULL && svNpc != NULL) {
        StartRequestHead(this, record->unk_0x24);
        SetSignature(&petition->asker, svNpc);
    }
}

// 0x005BDA70 (name is ours)
void SvPlayerUnk8E08::Func5BDA70(AcNpcNml* npc)
{
    if (npc->m_pSvNpc == NULL || !npc->m_pSvNpc->npc.Func302050()) {
        return;
    }
    SvPlayerUnk8E08* petition = this;
    for (u32 i = 0; i < 6; i++) {
        SvPetitionSignature* signature = &petition->signatures[i];
        if (!signature->town.IsValid()) {
            SetSignature(signature, npc->m_pSvNpc);
            return;
        }
    }
}

// 0x005BDAEC
SvPlayerUnk8E08::SvPlayerUnk8E08()
{
    // (only the base SvNpcDataUnk1764E is constructed)
}

// 0x005BDB28
SvPlayerUnk8E08::~SvPlayerUnk8E08()
{
    // empty (in the original too)
}

// 0x005BDB2C (name is ours)
void SvPlayerUnk8D4C::Func5BDB2C()
{
    ClearRequestHead(this);
    unk_0xC = 0;
    unk_0xE = 6;
    unk_0xF = 0xFF;
}

// 0x005BDB70 (name is ours)
void SvPlayerUnk8D4C::Func5BDB70(u8 kind, u32 value, s32 villager)
{
    if (kind >= 6) {
        return;
    }
    Func5BDB2C();
    StartRequestHead(this, 1);
    unk_0xE = kind;
    unk_0xF = villager;
    if ((kind == 2 && value >= 5) || (kind == 5 && value >= 2)) {
        Func5BDB2C();
        return;
    }
    unk_0xC = value;
}

// 0x005BDC5C (name is ours)
void SvPlayerUnk8D4C::Func5BDC5C(s32 days)
{
    if (days == 0) {
        if (!time::IsFlagBit3() || unk_0x8 >= 33 || unk_0x9 != 0) {
            return;
        }
        const nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&this->time);
        if (Func2FB6DC(*time::GetCurrentDate(), date)) {
            return;
        }
    }
    Func5BDB2C();
}

// 0x005BDD04
SvPlayerUnk8D4C::SvPlayerUnk8D4C()
{
    // (after the constructor of SvNpcDataUnk1764E the record is cleared)
    this->Func5BDB2C();
}

// 0x005BDD6C
SvPlayerUnk8D4C::~SvPlayerUnk8D4C()
{
    // empty (in the original too)
}

// 0x005BDD70 (name is ours)
void SvPlayerUnk8D5C::Func5BDD70()
{
    ClearRequestHead(this);
    unk_0xC = SvFgName::NAME_EMPTY;
    unk_0xE = 4;
    unk_0xF = 0xFF;
}

// 0x005BDDB8 (name is ours)
void SvPlayerUnk8D5C::Func5BDDB8(u8 kind, const SvFgName& item, s32 villager)
{
    if (kind >= 4) {
        return;
    }
    Func5BDD70();
    StartRequestHead(this, 2);
    unk_0xC = item.GetFgNameId();
    unk_0xE = kind;
    unk_0xF = villager;
}

// 0x005BDE58 (name is ours)
void SvPlayerUnk8D5C::Func5BDE58(s32 days)
{
    if (days == 0) {
        return;
    }
    if (unk_0x8 < 33 && days == 1 && unk_0x9 == 0) {
        unk_0x9 = 1;
        return;
    }
    Func5BDD70();
}

// 0x005BDECC
SvPlayerUnk8D5C::SvPlayerUnk8D5C()
{
    // (after the constructor of SvNpcDataUnk1764E the record is cleared)
    this->Func5BDD70();
}

// 0x005BDF38
SvPlayerUnk8D5C::~SvPlayerUnk8D5C()
{
    // empty (in the original too)
}

// 0x005BDF3C (name is ours)
void SvNpcDataUnk173A4::Func5BDF3C()
{
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    unk_0x22 = now->hour;
    unk_0x23 = now->minute;
}

// 0x005BDF5C (name is ours)
void SvNpcDataUnk173A4::Func5BDF5C(u8 topic, const SvPersonalId* player, s32 villagerIndex, u8 hour, u8 minute, const nn::fnd::DateTimeParameters* now)
{
    ClearAppointment(this);
    unk_0x16.unk_0x8 = topic;
    unk_0x16.unk_0x9 = 0;
    time::SvTimeSet(&unk_0x16.time, *now);
    unk_0x16.unk_0xA = 8;
    netgame::AssignPlayerId(&unk_0x0, &player->playerData);
    unk_0x16.villager = villagerIndex;
    if (topic == 15 || topic == 17) {
        // in an hour
        nn::fnd::DateTimeParameters date = *now;
        Func312848(&date, 0, 1, 0, 0);
        unk_0x22 = date.hour;
        unk_0x23 = date.minute;
        return;
    }
    NpcNmlRecord* record = Func2FE4A0(villagerIndex);
    if (record != NULL) {
        if (topic == 16) {
            record->unk_0x44 |= 4;
        } else if (topic == 14) {
            record->unk_0x44 |= 2;
        }
    }
    if (GetGardenData()->GetNpcData()->villagers.Func305AC0(villagerIndex) != NULL) {
        unk_0x22 = hour;
        unk_0x23 = minute;
        return;
    }
    ClearAppointment(this);
}

// 0x005BE0E4 (name is ours)
void SvNpcDataUnk173A4::Func5BE0E4()
{
    SvNpc* npc = GetGardenData()->GetNpcData()->villagers.Func305AC0(unk_0x16.villager);
    SvPlayer* player = GetGardenData()->players.Find(&unk_0x0);
    if (npc != NULL && player != NULL) {
        const u8 topic = unk_0x16.unk_0x8;
        bool isLate;
        if (topic == 14 || topic == 15) {
            isLate = unk_0x16.unk_0x9 < 2;
        } else if (topic == 16 || topic == 17) {
            isLate = unk_0x16.unk_0x9 < 3;
        } else {
            isLate = false;
        }
        if (isLate) {
            const u8 state = unk_0x16.unk_0x9;
            const bool isBit2 = (unk_0x24 >> 2) & 1;
            if (topic == 14 || topic == 15) {
                if (state == 1) {
                    npc->Func112FB0(-2, player, 1);
                } else if (!isBit2) {
                    npc->Func112FB0(-5, player, 1);
                }
            } else if (state == 1 || !isBit2) {
                npc->Func112FB0(-3, player, 1);
            }
        }
    }
    ClearAppointment(this);
}

// 0x005BE20C (name is ours)
void SvNpcDataUnk173A4::Func5BE20C(u32 bit)
{
    unk_0x24 |= 1 << bit;
}

// 0x005BE220 (name is ours)
void SvPlayerUnk8D6C::Func5BE220(u32 value)
{
    SendItemResult(&unk_0xC, value);
    unk_0x9 = value != 0 ? 1 : 2;
}

// 0x005BE25C (name is ours)
void SvPlayerUnk8D6C::Func5BE25C()
{
    if (unk_0x9 != 2) {
        return;
    }
    SvNpc* npc = GetGardenData()->GetNpcData()->villagers.Func305AC0(unk_0x14);
    if (npc != NULL) {
        const s32 index = unk_0x16;
        SvFgName item(unk_0xC);
        SvFgName old = npc->Func310880(index);
        if (!old.IsEmpty()) {
            npc->Func11262C(&old);
        }
        npc->Func112D48(index, &item, 1);
        npc->Func1138BC(index);
    }
    SendItemResult(&unk_0xC, 1);
    unk_0x9 = 1;
}

// 0x005BE334 (name is ours)
void SvPlayerUnk8D6C::Func5BE334()
{
    ClearRequestHead(this);
    unk_0xC = unk_0x10 = SvFgName::s_Empty;
    unk_0x14 = 0xFF;
    unk_0x15 = 7;
    unk_0x16 = -1;
}

// 0x005BE390 (name is ours)
void SvPlayerUnk8D6C::Func5BE390(s32 index)
{
    NpcNmlRecord* record = Func2FE4A0(index);
    if (record == NULL) {
        return;
    }
    Func5BE334();
    StartRequestHead(this, 5);
    unk_0x14 = index;
    unk_0x15 = record->unk_0x4D;
    unk_0x16 = record->unk_0x4C;
}

// 0x005BE444 (name is ours)
void SvPlayerUnk8D6C::Func5BE444()
{
    Func5BE25C();
    Func5BE334();
}

// 0x005BE570
SvPlayerUnk8D6C::SvPlayerUnk8D6C()
{
    // (after the constructor of SvNpcDataUnk1764E the record is cleared)
    this->Func5BE334();
}

// 0x005BE604 (name is ours)
u32 Func5BE604(u32 value)
{
    return GetTopicGroup(value);
}

// 0x005BE63C (name is ours)
u32 Func5BE63C(u32 villagerIndex)
{
    SvGardenPlus* plus = GetGardenPlus();
    SvNpc* npc = static_cast<SvNpc*>(event::Func300928(plus->data.npcData.villagers.npcs, villagerIndex));
    if (npc == NULL) {
        return 33;
    }
    // the topics 7..12 (the group 5 of the request SvPlayerUnk8D84)
    BitSet32 topics;
    topics.Init(7, true);
    topics.Remove(0);
    if (npc->unk_0x2516 == -1) {
        topics.Remove(2);
    }
    if (IsEventInDays(35, *time::GetCurrentDate(), -1, 0, 1)) {
        topics.Remove(5);
        topics.Remove(6);
    }
    return static_cast<u8>(topics.PickRandom() + 6);
}

// 0x005BE704 (name is ours)
s32 Func5BE704(u32 topic, AcNpcNml* npc)
{
    if (GetTopicGroup(topic) != 5 || GetTopicGroup(topic) >= REQUEST_TOPIC_GROUP_NUM) {
        return -1;
    }
    if (topic == 8) {
        if (npc->m_pSvNpc == NULL) {
            return -1;
        }
        const s32 index = npc->m_pSvNpc->unk_0x2516;
        if (static_cast<u32>(index) < 10) {
            return index;
        }
        return -1;
    }
    BitSet32 villagers;
    villagers.Init(10, true);
    const s32 sick = GetSickVillager(GetGardenData()->GetNpcData()->villagers.npcs, false);
    const s32 self = npc->m_VillagerIndex;
    for (s32 i = 0; i < 10; i++) {
        if (!Func51D530(i, sick, self)) {
            villagers.Remove(i);
        }
    }
    if (villagers.count == 0) {
        return -1;
    }
    return villagers.PickRandom();
}

// 0x005BE840 (name is ours)
bool SvPlayerUnk8D84::Func5BE840(AcNpc* npc, u32 value)
{
    // (true when the request is started; the callers do not read it)
    AcNpcNml* nml = static_cast<AcNpcNml*>(npc);
    Func5BEBCC();
    NpcNmlRecord* record = nml->m_pRecord;
    SvNpc* svNpc = nml->m_pSvNpc;
    if (record == NULL || svNpc == NULL) {
        return false;
    }
    u32 topic = record->unk_0x24;
    if (GetTopicGroup(topic) != 5) {
        return false;
    }
    const u32 group = GetTopicGroup(topic);
    if (group >= REQUEST_TOPIC_GROUP_NUM) {
        return false;
    }
    if (static_cast<s32>(topic) - s_RequestTopicStarts[group] == 0) {
        // the first topic of the group: one of the others at random
        topic = Func5BE63C(nml->m_VillagerIndex);
        if (GetTopicGroup(topic) >= REQUEST_TOPIC_GROUP_NUM) {
            return false;
        }
    }
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    // (by day: 5:00 to 21:59)
    const u8 kind = static_cast<u32>(now->hour - 5) < 17 ? 2 : 4;
    Func6148BC(&mini1, &svNpc->npc);
    SvGardenPlus* plus = GetGardenPlus();
    SvNpc* other = static_cast<SvNpc*>(event::Func300928(plus->data.npcData.villagers.npcs, value));
    if (other == NULL) {
        return false;
    }
    Func6148BC(&mini2, &other->npc);
    SvFgNameSet set;
    set.AddOfKind(item::KIND_TOPS, item::GROUP_CLOTHES, true, false);
    set.KeepClothesSex(item::CLOTHES_SEX_ANY);
    set.AddInteriorOfPick(SvFgNameSet::PICK_RANK_0, false, true, true, true);
    set.KeepPriceBelow(2000);
    set.KeepPriceAtLeast(1);
    if (topic != 9) {
        set.AddOfKind(item::KIND_FRUIT, 0, false);
    }
    SvFgName shirt(other->shirt);
    set.RemoveFgName(&shirt);
    unk_0x6C = set.PickFgName();
    unk_0x8 = topic;
    unk_0x9 = 0;
    time::SvTimeSet(&this->time, *now);
    unk_0xA = kind;
    return true;
}

// 0x005BEB3C (name is ours)
void SvPlayerUnk8D84::Func5BEB3C(SvPlayer* player)
{
    if (player != NULL) {
        SvPlayerInventory* inventory = &player->inventory;
        for (u32 slot = 0; slot < 16; slot++) {
            if (inventory->GetAppearance(slot) == SvPlayerInventory::ITEM_APPEARANCE_MAIL &&
                Func2FE704(inventory->GetItem(slot), &unk_0x6C)) {
                inventory->SetAppearance(slot, SvPlayerInventory::ITEM_APPEARANCE_WRAP_PRESENT);
                break;
            }
        }
    }
    Func5BEBCC();
}

// 0x005BEBCC (name is ours)
void SvPlayerUnk8D84::Func5BEBCC()
{
    ClearRequestHead(this);
    for (s32 i = 0; i < 2; i++) {
        (&(&mini1)[i])->Func30836C();
    }
    unk_0x6C = SvFgName::s_Empty;
    unk_0x74 = 0;
    unk_0x75 = 0;
}

// 0x005BEC34 (name is ours)
void SvPlayerUnk8D84::Func5BEC34(u32 bit)
{
    if (bit < 5) {
        unk_0x74 |= 1 << bit;
    }
}

// 0x005BEC50 (name is ours)
void SvPlayerUnk8D84::Func5BEC50(u32 bit)
{
    if (bit < 6) {
        unk_0x75 |= 1 << bit;
    }
}

// 0x005BEC6C
SvPlayerUnk8D84::SvPlayerUnk8D84()
{
    // (after the constructor of SvNpcDataUnk1764E the record is cleared)
    this->Func5BEBCC();
}

// 0x005BECC4 (name is ours)
void SvPlayerUnk8EBE::Func5BECC4(SvPlayer* player, u8 index, s32 days)
{
    if (player == NULL) {
        return;
    }
    const SvPersonalId* person = &player->playerInfo;
    if (!person->IsValid() || index >= 11) {
        return;
    }
    SvPlayerUnk8EBE* letters = this;
    u16* villager = &letters->villagerIds[index];
    if (*villager == 0xFFFF) {
        return;
    }
    const bool isFirst = letters->flags[index] & 1;
    u32 sendValue;
    if (isFirst) {
        sendValue = 0;
    } else {
        sendValue = days == 0 ? 2 : 1;
    }
    SvFgName present(SvFgName::s_Empty);
    s32 value = -1;
    u32 sendKind;
    u32 mailKind;
    bool isFromNpc = true;
    switch (index) {
    case 0:
        sendKind = 6;
        mailKind = 0;
        break;
    case 1:
    case 5:
        value = (letters->flags[index] >> 1) & 3;
        sendKind = 1;
        mailKind = index;
        if (!isFirst && days <= 0) {
            return;
        }
        break;
    case 2:
    case 3:
        if (days <= 0) {
            return;
        }
        value = (letters->flags[index] >> 1) & 0xF;
        sendKind = 5;
        mailKind = index;
        break;
    case 4:
        sendKind = 6;
        mailKind = 4;
        break;
    case 6:
        if (isFirst && days <= 0) {
            return;
        }
        value = (letters->flags[6] >> 1) & 3;
        sendKind = 3;
        mailKind = 7;
        break;
    case 7:
        sendKind = 3;
        mailKind = 8;
        if (letters->flags[7] & 2) {
            value = Func2FF638(3) + 3;
            present = SvFgName(static_cast<SvFgName::ID>(letters->villagerIds[7] + SvFgName::NAME_PIC_OF_CYRANO));
        } else {
            value = Func2FF638(3);
        }
        isFromNpc = false;
        break;
    case 8:
        sendKind = 3;
        mailKind = 9;
        switch ((letters->flags[8] >> 1) & 3) {
        case 0:
            present = SvFgName(SvFgName::NAME_CHOCOLATE_HEART);
            value = Func2FF638(3);
            break;
        case 1:
            present = SvFgName(SvFgName::NAME_PURPLE_ROSES_2947);
            value = Func2FF638(3) + 3;
            break;
        default:
            present = SvFgName(SvFgName::NAME_PINK_ROSES_2945);
            value = Func2FF638(3) + 6;
            break;
        }
        break;
    case 9: {
        // the letter of Blanca (see SendMysteryCatLetter)
        SvMail mail;
        // (the paper is the picture too)
        SvFgName paper(SvFgName::NAME_PIC_OF_BLANCA);
        mail.Func306374("Mail_SP_Mysterycat", 1, person, &paper, 25, NULL);
        mail.Func769154(SvFgName(SvFgName::NAME_PIC_OF_BLANCA), 1);
        if (mail.Func2FF418(3, 1, NULL)) {
            letters->villagerIds[9] = 0xFFFF;
        }
        return;
    }
    case 10: {
        // the letter of a villager who did not move in ("Mail_MoveCancel")
        const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(letters->villagerIds[10]);
        if (entry != NULL) {
            SvMail mail;
            u8 personality = entry->kinds >> 4;
            SvNpcRef npc;
            npc.SetNpcRef(&letters->villagerIds[10], &personality, &GetGardenPlus()->data.townData.townData1);
            SvFgName paper = Func30DE0C(personality);
            mail.Func30DFEC("Mail_MoveCancel", personality + 1, &npc, person, &paper, NULL);
            if (!mail.Func2FF418(3, 1, NULL)) {
                return;
            }
        }
        letters->villagerIds[10] = 0xFFFF;
        return;
    }
    default:
        return;
    }
    bool isSent;
    u8 result;
    if (isFromNpc) {
        SvNpc* npc = GetGardenData()->GetNpcData()->villagers.FindNpcByVillagerId(*villager);
        if (npc == NULL) {
            return;
        }
        SvMail mail;
        mail.Func30D044(npc->npc.villagerId, person, mailKind, present, value);
        isSent = npc->Func30D88C(&mail, person, sendKind, sendValue, &result);
    } else {
        SvMail mail;
        mail.Func30D044(letters->villagerIds[7], person, mailKind, present, value);
        isSent = mail.Func2FF418(sendKind, sendValue, &result);
    }
    letters->flags[index] &= ~1;
    if (isSent || result >= 3) {
        *villager = 0xFFFF;
    }
}

// 0x005BF314 (name is ours)
void SvPlayerUnk8EBE::Func5BF314(u16 villagerId)
{
    for (u32 i = 0; i < 11; i++) {
        if (villagerIds[i] == villagerId) {
            villagerIds[i] = 0xFFFF;
        }
    }
}

// 0x005BF34C (name is ours)
void SvPlayerUnk8EBE::Func5BF34C()
{
    for (s32 i = 0; i < 11; i++) {
        villagerIds[i] = 0xFFFF;
    }
}

// 0x005BF390
SvPlayerUnk8EBE::SvPlayerUnk8EBE()
{
    for (u32 i = 0; i < 11; i++) {
        villagerIds[i] = 0xFFFF;
    }
}

// 0x005BF3D4
SvPlayerUnk8EBE::~SvPlayerUnk8EBE()
{
    // empty (in the original too)
}

// ---- the time capsules (the talk flow "Q03") ----

// the delegate of the letters of the time capsules (the object is the capsule, the method OnPhrase; ARMCC loads the
// method from 0x0089032C)
// 0x00AD6670
sead::Delegate1<svqst::TimeCapsule, script::Phrase*> g_TimeCapsuleLetterDelegate;

namespace {
// the index of a time capsule (Func757774: player index * 2 + slot)
inline u32 GetCapsuleIndex(const svqst::TimeCapsule* capsule)
{
    return Func757774(&GetGardenPlus()->data.npcData.villagers.unk_0x17448, capsule);
}

// the time capsule to its empty state (as the constructor)
inline void ResetCapsule(svqst::TimeCapsule* capsule)
{
    capsule->unk_0x8 = 33;
    time::SvTimeClear(&capsule->time);
    capsule->unk_0x9 = 0xFF;
    capsule->unk_0xA = 9;
    capsule->npc.Func30836C();
    capsule->unitZ = -1;
    capsule->unitX = -1;
    capsule->days = 14;
}
} // namespace

// 0x005BA178 (name is ours)
void svqst::TimeCapsule::Func5BA178(const SvPersonalId* person)
{
    SvNpc* npcs = GetGardenData()->GetNpcData()->villagers.npcs;
    SvNpc* npc = SvVillagers::FromNpcs(npcs)->Func305AC0(SvVillagers::FromNpcs(npcs)->Func118CB4(&this->npc));
    if (npc != NULL) {
        SvMail mail;
        mail.Func30D044(npc->npc.villagerId, person, 0, SvFgName::s_Empty, -1);
        if (!npc->Func30D88C(&mail, person, 6, 0, NULL)) {
            SvPlayer* player = GetGardenData()->players.Find(&person->playerData);
            if (player != NULL) {
                SvPlayerUnk8EBE* record = &player->filledWithFF;
                record->Func30D960(0, npc->npc.villagerId, 0, 0);
            }
        }
    }
    unk_0x9 = 9;
}

// 0x005BA264 (name is ours)
bool svqst::TimeCapsule::Func5BA264(s32* outX, s32* outZ)
{
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field == NULL) {
        return false;
    }
    svqst::TimeCapsule* capsule = this;
    bool isBuried = false;
    s32 num = 0;
    s32 pickX = -1;
    s32 pickZ = -1;
    GroundKind ground = GetGroundKind(capsule->unitX, capsule->unitZ, FIELD_NAME_TOWN);
    if (ground != GROUND_KIND_SOIL && ground != GROUND_KIND_SAND) {
        ground = GROUND_KIND_SOIL;
    }
    // the rings around the place of the villager (radius 0..3)
    for (s32 radius = 0; radius < 4; radius++) {
        const s32 left = capsule->unitX - radius;
        const s32 right = capsule->unitX + radius;
        const s32 top = capsule->unitZ - radius;
        const s32 bottom = capsule->unitZ + radius;
        for (s32 z = top; z <= bottom; z++) {
            for (s32 x = left; x <= right; x++) {
                if (x != left && x != right && z != top && z != bottom) {
                    continue;
                }
                const SvFgName* fg = field->GetFg(x, z, 0);
                if (fg == NULL || FdInfo::IsAttribute02_03_04_A2_A5_F8(x, z, FIELD_NAME_TOWN) || !fg->IsEmpty()) {
                    continue;
                }
                const GroundKind here = GetGroundKind(x, z, FIELD_NAME_TOWN);
                if (ground != here || (here != GROUND_KIND_SOIL && here != GROUND_KIND_SAND)) {
                    continue;
                }
                if (Func2FF638(++num) == 0) {
                    pickX = x;
                    pickZ = z;
                }
            }
        }
        if (pickX != -1 && pickZ != -1) {
            SvFgName item(SvFgName::NAME_TIME_CAPSULE);
            item.SetBuried();
            item.Func6BB828(Func757774(&GetGardenPlus()->data.npcData.villagers.unk_0x17448, this));
            field->PlaceItem(item, pickX, pickZ, 0);
            *outX = pickX;
            isBuried = true;
            *outZ = pickZ;
            break;
        }
    }
    return isBuried;
}

// 0x005BA488 (name is ours)
void svqst::TimeCapsule::Func5BA488(SvPlayer* player)
{
    svqst::TimeCapsule* capsule = this;
    SvMail* letters = player->letters;
    Func71E954(letters);
    const u32 personality = Func2FE510(&capsule->npc);
    SvFgName paper = GetLetterPaperOfPersonality(personality);
    SvFgName present;
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_RANK_0, false);
        set.AddOfKind(item::KIND_TOPS, item::GROUP_CLOTHES, false);
        set.KeepPriceBelow(2000);
        set.KeepPriceAtLeast(1);
        present = set.PickFgName();
    }
    SvMail mail;
    sead::FixedSafeString<32> name;
    name.format("_%s_Q03", AcNpcNml::TalkRcpt::s_PersonalityCodes[personality]);
    s32 label;
    if (present.GetKind() == item::KIND_DUMMY_FTR) {
        label = Func2FF638(5) + 3;
    } else {
        label = Func2FF638(5) + 8;
    }
    g_TimeCapsuleLetterDelegate.mObject = capsule;
    g_TimeCapsuleLetterDelegate.mMethod = &svqst::TimeCapsule::OnPhrase;
    mail.Func30DFEC(name.getCString(), label, &capsule->npc, &player->playerInfo, &paper, &g_TimeCapsuleLetterDelegate);
    mail.Func769154(present, 0);
    const u32 index = GetCapsuleIndex(this);
    const u8 state = capsule->unk_0x9;
    bool isDue;
    if (state == 2 || state == 6) {
        isDue = true;
    } else if (state < 3 || state >= 9) {
        isDue = false;
    } else if (state >= 4) {
        isDue = true;
    } else {
        nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&capsule->time);
        event::AddDays(&date, capsule->days);
        isDue = event::IsNotBefore(*time::GetCurrentDate(), date);
    }
    bool isEarly;
    if (capsule->unk_0x9 <= 1) {
        isEarly = true;
    } else if (capsule->unk_0x9 == 3) {
        isEarly = capsule->time.Func75A6C8(1);
    } else {
        isEarly = false;
    }
    u8 type = 0x80 | (index & 7) | (isDue ? 8 : 0) | (!isEarly ? 0x10 : 0);
    mail.letterType = type;
    if (capsule->unk_0x9 == 6) {
        mail.letterType = type | 0x20;
    }
    mail.FinishWriting();
    AddMailboxLetter(letters, &mail);
}

// 0x005BA798 (name is ours)
bool svqst::TimeCapsule::Func5BA798(s32* outX, s32* outZ)
{
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field == NULL) {
        return false;
    }
    svqst::TimeCapsule* capsule = this;
    const u32 index = GetCapsuleIndex(this);
    SvFgName item(SvFgName::NAME_TIME_CAPSULE);
    for (s32 z = 16; z < 80; z++) {
        for (s32 x = 16; x < 96; x++) {
            const SvFgName* fg = field->GetFg(x, z, 0);
            if (fg != NULL && Func2FE704(fg, &item) && Func76BD80(fg) == index && fg->IsBuried()) {
                field->PlaceItem(SvFgName::s_Empty, x, z, 0);
                *outX = x;
                *outZ = z;
                return true;
            }
        }
    }
    if (capsule->unitX != -1 && capsule->unitZ != -1) {
        *outX = capsule->unitX;
        *outZ = capsule->unitZ;
        return true;
    }
    return false;
}

// 0x005BA900 (name is ours)
void svqst::TimeCapsule::OnPhrase(script::Phrase* phrase)
{
    script::WordFix<9> name;
    Func56E310(&name, &npc);
    phrase->SetWord2B8(name, 0);
}

// 0x005BA9B0 (name is ours)
void svqst::TimeCapsule::Func5BA9B0()
{
    svqst::TimeCapsule* capsule = this;
    SvTimeCapsuleList* capsules = &GetGardenData()->GetNpcData()->villagers.unk_0x17448;
    SvNpc* npcs = GetGardenData()->GetNpcData()->villagers.npcs;
    s32 owner = -1;
    for (s32 i = 0; i < 4; i++) {
        if (&capsules->capsules[i][0] == this || &capsules->capsules[i][1] == this) {
            owner = i;
            break;
        }
    }
    SvPlayer* player = GetGardenData()->players.Get(static_cast<u8>(owner));
    if (player != NULL) {
        SvNpc* npc = FindNpc(npcs, &capsule->npc);
        if (npc != NULL) {
            npc->Func112FB0(-4, player, 1);
        }
        const u32 index = GetCapsuleIndex(this);
        SvMail* letters = player->letters;
        for (s32 i = 0; i < 10; i++) {
            const SvMail* letter = GetMailboxLetter(letters, i);
            if (letter != NULL && (letter->letterType & 0x80) && !(letter->letterType & 0x20) &&
                (letter->letterType & 7) == index) {
                if (i != -1) {
                    SvMail* found = GetMailboxLetter(letters, i);
                    if (found != NULL && (found->letterType & 0x80)) {
                        found->letterType |= 0x28;
                    }
                }
                break;
            }
        }
    }
    Func5BAB68();
}

// (inline)
inline void SetCapsuleState(svqst::TimeCapsule* capsule, u8 state)
{
    capsule->unk_0x9 = state;
}

// 0x005BAAFC (name is ours)
void Func5BAAFC(SvTimeCapsuleList* capsules, u32 index)
{
    svqst::TimeCapsule* capsule = CapsuleAt(capsules, index);
    switch (capsule->unk_0x9) {
    case 0:
    case 1:
        SetCapsuleState(capsule, 3);
        break;
    case 4:
        SetCapsuleState(capsule, 7);
        break;
    case 5:
        capsule->unk_0x9 = 8;
        return;
    case 6:
        capsule->Func5BAB68();
        break;
    }
}

// 0x005BAB68 (name is ours)
void svqst::TimeCapsule::Func5BAB68()
{
    svqst::TimeCapsule* capsule = this;
    const u32 index = GetCapsuleIndex(this);
    SvPlayerData* players = &GetGardenData()->players;
    const u8 type = (index & 7) | 0xB0;
    for (u32 i = 0; i < 4; i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player == NULL || !player->playerInfo.IsValid()) {
            continue;
        }
        SvMail* letters = player->letters;
        for (u32 j = 0; j < 10; j++) {
            SvMail* letter = GetMailboxLetter(letters, j);
            if (letter != NULL && (letter->letterType & 0x80) && !(letter->letterType & 0x20) &&
                (letter->letterType & 7) == index) {
                if (capsule->unk_0x9 == 6) {
                    letter->letterType = type;
                }
                break;
            }
        }
    }
    switch (capsule->unk_0x9) {
    case 0:
    case 1:
    case 4:
    case 5:
    case 6: {
        Field* field = stage::GetField(FIELD_NAME_TOWN);
        if (field != NULL) {
            const SvFgName* fg = field->GetFg(capsule->unitX, capsule->unitZ, 0);
            if (fg != NULL && fg->IsName(SvFgName::NAME_TIME_CAPSULE) && Func76BD80(fg) == index) {
                field->PlaceItem(SvFgName::s_Empty, capsule->unitX, capsule->unitZ, 0);
            }
        }
        break;
    }
    }
    capsule->unk_0x8 = 33;
    capsule->unk_0x9 = 11;
    capsule->unitZ = -1;
    capsule->unitX = -1;
}

// 0x005BAD04 (name is ours)
void svqst::TimeCapsule::Func5BAD04(AcNpc* npc)
{
    svqst::TimeCapsule* capsule = this;
    Func5BAB68();
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    time::Func308EF0(&date);
    capsule->unk_0x8 = 3;
    capsule->unk_0x9 = 0;
    time::SvTimeSet(&capsule->time, date);
    capsule->unk_0xA = 7;
    // (the villager without the last byte)
    std::memcpy(&capsule->npc, static_cast<AcNpcNml*>(npc)->m_pSvNpc, sizeof(SvNpcRef) - 1);
    const s32 random = Func2FF638(3);
    if (random == 0) {
        capsule->days = 14;
    } else {
        capsule->days = random == 1 ? 21 : 30;
    }
}

// 0x005BADA0 (name is ours)
void svqst::TimeCapsule::Func5BADA0(s32 days)
{
    svqst::TimeCapsule* capsule = this;
    s32 x;
    s32 z;
    switch (capsule->unk_0x9) {
    case 0:
    case 1:
        if (Func5BA798(&x, &z)) {
            if (days > 0) {
                capsule->unk_0x9 = 3;
            }
            capsule->unitX = x;
            capsule->unitZ = z;
            const s32 index = GetCapsuleIndex(this);
            if (index >= 0 && (index >> 1) >= 0) {
                GetCensus()->AddUnk0x564ForSlot(index >> 1, 1);
            }
        }
        if (capsule->unk_0x9 > 1) {
            goto check_date;
        }
        if (days <= 0) {
            if (days != 0) {
                goto check_date;
            }
            SvPlayer* player = PlayerGetOwnSvPlayer();
            SvTimeCapsuleList* capsules = &GetGardenPlus()->data.npcData.villagers.unk_0x17448;
            if (player != NULL &&
                Func318ED4(capsules, &capsule->npc, player) == this &&
                Func5BA264(&x, &z)) {
                capsule->unitX = x;
                capsule->unitZ = z;
            }
            return;
        }
        if (days != 1) {
            Func5BA9B0();
            return;
        }
        {
            capsule->unk_0x9 = 2;
            SvPlayerData* players = &GetGardenData()->players;
            const u32 index = GetCapsuleIndex(this);
            for (u32 i = 0; i < 4; i++) {
                SvPlayer* player = players->Get(static_cast<u8>(i));
                if (player == NULL || !player->playerInfo.IsValid()) {
                    continue;
                }
                SvMail* letters = player->letters;
                for (u32 j = 0; j < 10; j++) {
                    SvMail* letter = GetMailboxLetter(letters, j);
                    if (letter != NULL && (letter->letterType & 0x80) && !(letter->letterType & 0x20) &&
                        (letter->letterType & 7) == index) {
                        letter->letterType |= 8;
                        break;
                    }
                }
            }
        }
    check_date: {
        const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
        nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&capsule->time);
        time::Func308EF0(&date);
        if (!event::IsNotBefore(*now, date)) {
            Func5BA9B0();
            return;
        }
        if (capsule->unk_0x9 == 2) {
            return;
        }
        goto host;
    }
    case 2:
        if (days != 0) {
            Func5BA9B0();
        }
        return;
    case 3:
    case 4:
    case 5:
    host: {
        if (!netgame::IsHost()) {
            return;
        }
        SvPlayer* player = PlayerGetOwnSvPlayer();
        SvTimeCapsuleList* capsules = &GetGardenPlus()->data.npcData.villagers.unk_0x17448;
        const bool isFound = Func5BA798(&x, &z);
        if (player == NULL ||
            Func318ED4(capsules, &capsule->npc, player) != this) {
            return;
        }
        if (!isFound) {
            const u32 index = GetCapsuleIndex(this);
            for (s32 i = 0; i < 10; i++) {
                const SvMail* letter = GetMailboxLetter(player->letters, i);
                if (letter != NULL && (letter->letterType & 0x80) && !(letter->letterType & 0x20) &&
                    (letter->letterType & 7) == index) {
                    if (i != -1) {
                        return;
                    }
                    break;
                }
            }
        }
        const u8 state = capsule->unk_0x9;
        if (state < 3 || state >= 9) {
            return;
        }
        if (state < 4) {
            nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&capsule->time);
            event::AddDays(&date, capsule->days);
            if (!event::IsNotBefore(*time::GetCurrentDate(), date)) {
                return;
            }
        }
        if (!Func5BA264(&x, &z)) {
            return;
        }
        capsule->unitX = x;
        capsule->unitZ = z;
        if (GetGardenPlus()->data.npcData.villagers.Func118CB4(&capsule->npc) >= 0) {
            if (capsule->unk_0x9 == 3) {
                capsule->unk_0x9 = 4;
            }
            return;
        }
        // the villager has moved away: a letter of the capsule goes to its owner
        s32 owner;
        for (owner = 0; owner < 4; owner++) {
            if (&capsules->capsules[owner][0] == this || &capsules->capsules[owner][1] == this) {
                break;
            }
        }
        if (owner >= 4) {
            Func5BAB68();
            return;
        }
        SvPlayer* ownerPlayer = Func302030(&GetGardenPlus()->data.players, static_cast<u8>(owner));
        if (ownerPlayer == NULL) {
            Func5BAB68();
            return;
        }
        SvMail mail;
        sead::FixedSafeString<32> name("_%s_Q03");
        name.format(name.getCString(), AcNpcNml::TalkRcpt::s_PersonalityCodes[Func2FE510(&capsule->npc)]);
        SvFgName paper = Func30DE0C(Func2FE510(&capsule->npc));
        const s32 label = Func2FF638(2) + 1;
        mail.Func30DFEC(name.getCString(), label, &capsule->npc, &ownerPlayer->playerInfo, &paper, NULL);
        if (mail.Func2FF418(1, 1, NULL)) {
            capsule->unk_0x9 = 6;
        }
        return;
    }
    case 9:
    case 10:
        Func5BAB68();
        return;
    }
}

// 0x005BB450 (name is ours)
void svqst::TimeCapsule::Func5BB450()
{
    if (unk_0x9 == 4) {
        unk_0x9 = 5;
    }
}

// 0x005BB464
svqst::TimeCapsule::TimeCapsule()
{
    // (the base SvNpcDataUnk1764E is constructed first)
    ResetCapsule(this);
}

namespace {
// the value unk_0xB9_1 of the record of a player at a villager (0 without a record; the original tests it for < 0)
inline s32 GetHistoryValueB9(const SvNpcHomeHistory* history)
{
    return history != NULL ? static_cast<s32>(history->unk_0xB9_1) : 0;
}

// the record starts with the player (unk_0x0); the original passes it also for a NULL record
inline const SvPersonalId* GetHistoryPlayer(const SvNpcHomeHistory* history)
{
    return reinterpret_cast<const SvPersonalId*>(history);
}

// the photo of a villager (NAME_PIC_OF_CYRANO + the villager id) with the chance value * 4 in 10000
inline bool IsPictureChance(s32 value)
{
    return static_cast<s32>(Func2FF638(10000)) < value * 4;
}

// the furniture, walls and carpets of the rarest town group, the featured furniture, the wall furniture and the group 28
inline void AddRareInteriorItems(SvFgNameSet* set)
{
    set->AddInteriorOfPick(SvFgNameSet::PICK_RANK_3, false, true, true, true);
    set->SetupFgNameSet(item::GROUP_FEATURED_FURNITURE);
    set->Func2FC32C();
    set->SetupFgNameSet(item::GROUP_UNKNOWN_28);
}
} // namespace

// (a present of a villager of a kind (0..14); kinds 7 and 13 take the villager id in the high and a value in the low
// half of villager: 7 the bonus of the photo chance in steps of 50, 13 an item that is not given; the items of the lists
// unk_0x62/unk_0x82 of the record are not given)
// 0x005BB4D0 (name is ours)
SvFgName PickVillagerGift(u32 kind, const SvNpcHomeHistory* history, u32 villager)
{
    SvFgNameSet set;
    switch (kind) {
    case 0: {
        const s32 value = GetHistoryValueB9(history);
        if (value < 0) {
            break;
        }
        if (Func1141BC(value) <= 1 && IsPictureChance(value)) {
            SvFgName picture(static_cast<SvFgName::ID>(villager + SvFgName::NAME_PIC_OF_CYRANO));
            if (picture.GetKind() == item::KIND_BROMIDE) {
                set.Func302F80(&picture);
                break;
            }
        }
        AddRareInteriorItems(&set);
        if (!set.RemoveUnlocked(GetGardenPlus()->data.players.Find(&GetHistoryPlayer(history)->playerData))) {
            set.Clear();
            AddRareInteriorItems(&set);
            set.KeepPriceAtLeast(2000);
        }
        break;
    }
    case 1:
        set.AddInteriorOfPick(SvFgNameSet::PICK_RANK_1, false, true, true, true);
        set.AddInteriorOfPick(SvFgNameSet::PICK_RANK_2, false, true, true, true);
        set.Func2FC32C();
        set.KeepPriceBelow(3000);
        break;
    case 2:
        set.AddInteriorOfPick(SvFgNameSet::PICK_RANK_0, false, true, true, true);
        set.AddOfKind(item::KIND_TOPS, item::GROUP_CLOTHES, true, false);
        set.KeepPriceBelow(2000);
        set.KeepPriceAtLeast(1);
        break;
    case 5: {
        const s32 value = GetHistoryValueB9(history);
        if (value < 0) {
            return SvFgName(SvFgName::s_Empty);
        }
        if (Func1141BC(value) == 0 && IsPictureChance(value)) {
            SvFgName picture(static_cast<SvFgName::ID>(villager + SvFgName::NAME_PIC_OF_CYRANO));
            if (picture.GetKind() == item::KIND_BROMIDE) {
                set.Func302F80(&picture);
                break;
            }
        }
        if (static_cast<s32>(Func2FF638(100)) < 10) {
            set.AddOfKind(item::KIND_FRUIT, 0, false);
        } else {
            set.AddInteriorOfPick(SvFgNameSet::PICK_BY_SHARE, false, true, true, true);
            set.AddOfKind(item::KIND_TOPS, item::GROUP_CLOTHES, true, false);
        }
        break;
    }
    case 6:
        set.AddOfKind(item::KIND_FRUIT, 0, false);
        set.AddOfKind(item::KIND_CANDY, item::GROUP_CANDY, false);
        break;
    case 7: {
        const s32 value = GetHistoryValueB9(history);
        if (Func1141BC(value) <= 2 &&
            static_cast<s32>(Func2FF638(10000)) < value * 4 + static_cast<u16>(villager) * 50) {
            SvFgName picture(static_cast<SvFgName::ID>((villager >> 16) + SvFgName::NAME_PIC_OF_CYRANO));
            if (picture.GetKind() == item::KIND_BROMIDE) {
                return picture;
            }
        }
        return PickInteriorItemForHistory(history);
    }
    case 8: {
        SvFgName item(SvFgName::s_Empty);
        if (static_cast<s32>(Func2FF638(100)) < 70 && history != NULL) {
            item = PickInteriorItemForHistory(history);
        } else {
            item = PickVillagerGift(6, NULL, 0);
        }
        return item;
    }
    case 9:
        set.AddFurnitureOfType(1);
        set.AddFurnitureOfType(2);
        set.Func302A90(SvFgNameSet::PICK_RANK_0);
        break;
    case 10:
        set.AddTownFurniture(1, SvFgNameSet::PICK_RANK_1);
        set.AddTownFurniture(2, SvFgNameSet::PICK_RANK_1);
        set.AddTownFurniture(1, SvFgNameSet::PICK_RANK_2);
        set.AddTownFurniture(2, SvFgNameSet::PICK_RANK_2);
        break;
    case 11:
        set.AddFurnitureOfType(0);
        set.AddFurnitureOfType(1);
        set.AddFurnitureOfType(2);
        set.AddFurnitureOfType(3);
        set.AddFurnitureOfType(4);
        set.Func302A90(SvFgNameSet::PICK_RANK_0);
        break;
    case 12:
        set.SetupFgNameSet(item::GROUP_WALL_FURNITURE);
        break;
    case 13: {
        const s32 value = GetHistoryValueB9(history);
        if (value < 0) {
            return SvFgName(SvFgName::s_Empty);
        }
        if (Func1141BC(value) == 0 && IsPictureChance(value)) {
            SvFgName picture(static_cast<SvFgName::ID>((villager >> 16) + SvFgName::NAME_PIC_OF_CYRANO));
            if (picture.GetKind() == item::KIND_BROMIDE) {
                return picture;
            }
        } else {
            set.AddInteriorOfPick(SvFgNameSet::PICK_BY_SHARE, false, true, true, true);
            if (!set.RemoveUnlocked(GetGardenPlus()->data.players.Find(&GetHistoryPlayer(history)->playerData))) {
                set.KeepPriceAtLeast(2000);
            }
            const SvFgName excluded(static_cast<SvFgName::ID>(static_cast<u16>(villager)));
            set.RemoveFgName(&excluded);
        }
        break;
    }
    case 14:
        set.AddInteriorOfPick(SvFgNameSet::PICK_RANK_0, false, true, true, true);
        set.KeepPriceBelow(2000);
        set.KeepPriceAtLeast(1);
        break;
    default:
        break;
    }
    if (history != NULL) {
        for (s32 j = 0; j < 2; j++) {
            const SvFgName* list = j != 0 ? history->unk_0x82 : history->unk_0x62;
            for (u32 i = 0; i < 8; i++) {
                if (list[i].IsEmpty()) {
                    break;
                }
                set.RemoveFgName(&list[i]);
            }
        }
    }
    return set.PickFgName();
}

// 0x005BBDCC
SvTimeCapsuleList::SvTimeCapsuleList()
{
    for (u32 i = 0; i < 4; i++) {
        for (u32 j = 0; j < 2; j++) {
            ResetCapsule(&capsules[i][j]);
        }
    }
    unk_0x200 = -1;
}

// ---------------------------------------------------------------------------------------------------------------------
// small villager setters

// 0x005B7B28 (name is ours)
u8* SvNpcDataUnk1767A::Func5B7B28()
{
    return unk_0xF50;
}

// ---------------------------------------------------------------------------------------------------------------------
// the replies of the villagers to the letters of the players

namespace {

// the reply with its present goes to the player (the villager learns it with Func112FB0; true: sent)
inline bool SendLetterReply(SvMail* mail, const SvFgName& present, SvNpc* npc, SvPlayer* player,
                                          SvPersonalId* id)
{
    if (!present.IsEmpty()) {
        mail->Func769154(present, 1);
    }
    npc->Func112FB0(2, player, 0);
    return npc->Func30D88C(mail, id, 2, 1, NULL);
}

// the names of a copy of the item and of the other one are the same (Func2FE704)
inline bool IsSameItemName(SvFgName item, const SvFgName* other)
{
    return Func2FE704(&item, other);
}
} // namespace

// (the day change of the letters of a player to a villager: the days of the letters run down; the villager answers one
// of the letters with the most days ("Mail_<code>_Re"), all four together ("ReMax", by a chance of twice the sum of the
// days in percent) or none (false); band: Func1141BC of unk_0xB9_1 of the record; days below 0 drop the letters)
// 0x005B9310 (name is ours)
bool AnswerPlayerLetters(SvNpcPlayerLetter* letters, s32 days, u8 band, SvNpc* npc, SvPlayer* player)
{
    if (days <= 0) {
        if (days < 0) {
            ClearPlayerLetters(letters);
        }
        return false;
    }
    if (player == NULL) {
        return false;
    }
    SvPersonalId* id = &player->playerInfo;
    if (!id->IsValid()) {
        return false;
    }
    const s32 passed = days - 1;
    for (s32 i = 0; i < 4; i++) {
        if (letters[i].days <= passed) {
            letters[i].SetWord(g_Unknown88FC64.GetWord());
        } else {
            letters[i].days -= passed;
        }
    }
    if (static_cast<u8>(letters[0].kind) == SvNpcPlayerLetter::KIND_NONE) {
        return false;
    }
    const s8 firstDays = letters[0].days;
    s32 chosen = -1;
    sead::FixedSafeString<32> toFile;
    toFile.format("Mail_%s_Re", AcNpcNml::TalkRcpt::s_PersonalityCodes[Func2FE510(npc)]);
    s32 num = 0;
    s32 daySum = 0;
    s32 itemNum = 0;
    s32 sameNum = 0;
    for (u32 i = 0; i < 4; i++) {
        const SvNpcPlayerLetter* letter = &letters[i];
        if (static_cast<u8>(letter->kind) == SvNpcPlayerLetter::KIND_NONE) {
            continue;
        }
        if (letter->days == firstDays) {
            sameNum++;
            if (math::GetRandomF32(static_cast<f32>(sameNum)) < 1.0f) {
                chosen = i;
            }
        }
        num++;
        daySum += letter->days;
        if (letter->item != SvFgName::NAME_EMPTY) {
            itemNum++;
        }
    }

    if (num >= 4 && static_cast<s32>(Func2FF638(100)) < daySum * 2) {
        // all four letters are answered together
        s32 label = Func2FF638(3) + 1;
        SvFgName present(SvFgName::s_Empty);
        if (itemNum >= 2) {
            present = PickReplyPresent(&SvFgName::s_Empty);
        } else {
            label += 3;
        }
        SvFgName paper = Func30DE0C(Func2FE510(npc));
        sead::FixedSafeString<32> bodyFile;
        bodyFile.format("Mail_%s_ReMax", AcNpcNml::TalkRcpt::s_PersonalityCodes[Func2FE510(npc)]);
        SvMail mail;
        mail.LoadNpc(toFile.getCString(), label, bodyFile.getCString(), label, toFile.getCString(), label, npc, id, &paper, NULL);
        return SendLetterReply(&mail, present, npc, player, id);
    }

    SvFgName paper = Func30DE0C(Func2FE510(npc));
    sead::FixedSafeString<32> bodyFile;
    SvFgName present(SvFgName::s_Empty);
    const SvNpcPlayerLetter* letter = &letters[chosen];
    SvFgName item(static_cast<SvFgName::ID>(letter->item));
    s32 label = 0;
    const bool hasItem = !item.IsEmpty();
    switch (letter->kind) {
    case SvNpcPlayerLetter::KIND_BD:
    case SvNpcPlayerLetter::KIND_MOVEIN:
    case SvNpcPlayerLetter::KIND_WINTER:
    case SvNpcPlayerLetter::KIND_LONG:
    case SvNpcPlayerLetter::KIND_RND:
        if (hasItem && static_cast<s32>(Func2FF638(100)) < s_ReplyPresentChances[0][band]) {
            present = PickReplyPresent(&item);
        }
        break;
    case SvNpcPlayerLetter::KIND_SP: {
        // the body label after the attached item
        const u32 kind = item.GetKind();
        label = kind;
        if (kind == item::KIND_TOPS) {
            label = Func2FF638(3) + 1;
            if (label != 3) {
                SvFgNameSet set;
                set.AddOfKind(item::KIND_TOPS, item::GROUP_CLOTHES, false);
                set.RemoveFgName(&item);
                present = set.PickFgName();
            }
        } else if (item.GetItemEatKind()) {
            label = 8;
        } else if (kind == item::KIND_PICTURE) {
            label = 14;
        } else if (kind == item::KIND_FOSSIL) {
            label = 18;
        } else if (kind == item::KIND_BEFORE_FOSSIL) {
            label = 19;
        } else if (kind == item::KIND_PAPER) {
            label = 15;
            paper = item;
        } else if (item.Func30B658()) {
            if (item::GetParamItemEntry(item) == NULL) {
                label = 7;
            } else if (item.Func303BD4()) {
                label = 20;
            } else if (npc->HasNpcItem(&item)) {
                label = 7;
            } else {
                label = Func2FF638(3) + 4;
                if (label != 6) {
                    SvFgNameSet set;
                    set.AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_BY_SHARE, false);
                    set.RemoveFgName(&item);
                    present = set.PickFgName();
                }
            }
        } else if (kind == item::KIND_SEED) {
            label = 9;
        } else if (kind == item::KIND_SEEDLING || kind == item::KIND_SEEDLING_BUSH) {
            label = 10;
        } else if (kind == item::KIND_MONEY) {
            label = 11;
        } else if (kind == item::KIND_MUSIC) {
            label = 12;
        } else if (item.Func30BB68()) {
            label = 13;
        } else if (kind == item::KIND_CARPET && !IsSameItemName(npc->carpet, &item)) {
            label = 17;
        } else if (kind == item::KIND_DUMMY_WALL && !IsSameItemName(npc->wallpaper, &item)) {
            label = 16;
        } else {
            label = 20;
        }
        if (present.IsEmpty()) {
            present = PickReplyPresent(&item);
        }
        break;
    }
    case SvNpcPlayerLetter::KIND_SHORT:
        if (!item.IsEmpty() && static_cast<s32>(Func2FF638(100)) < s_ReplyPresentChances[1][band]) {
            present = PickReplyPresent(&item);
        }
        break;
    case SvNpcPlayerLetter::KIND_BLANK:
        label = Func2FF638(3) + 1;
        break;
    default:
        return false;
    }

    const bool hasPresent = !present.IsEmpty();
    switch (letter->kind) {
    case SvNpcPlayerLetter::KIND_BD:
    case SvNpcPlayerLetter::KIND_MOVEIN:
    case SvNpcPlayerLetter::KIND_WINTER:
    case SvNpcPlayerLetter::KIND_SHORT:
    case SvNpcPlayerLetter::KIND_LONG:
        if (hasItem && hasPresent) {
            label = Func2FF638(3) + 1;
        } else {
            label = Func2FF638(3) + 4;
        }
        break;
    default:
        break;
    }

    const char* code = AcNpcNml::TalkRcpt::s_PersonalityCodes[Func2FE510(npc)];
    const s32 toLabel = Func2FF638(5) + 1;
    const s32 fromLabel = Func2FF638(5) + 1;
    switch (letter->kind) {
    case SvNpcPlayerLetter::KIND_BD:
        bodyFile.format("Mail_%s_ReBD", code);
        break;
    case SvNpcPlayerLetter::KIND_MOVEIN:
        bodyFile.format("Mail_%s_ReMovein", code);
        break;
    case SvNpcPlayerLetter::KIND_WINTER:
        bodyFile.format("Mail_%s_ReWinter", code);
        break;
    case SvNpcPlayerLetter::KIND_SP:
        bodyFile.format("Mail_%s_ReSP", code);
        break;
    case SvNpcPlayerLetter::KIND_SHORT:
        bodyFile.format("Mail_%s_ReShort", code);
        break;
    case SvNpcPlayerLetter::KIND_BLANK:
        bodyFile.format("Mail_%s_ReBlank", code);
        break;
    case SvNpcPlayerLetter::KIND_LONG:
        bodyFile.format("Mail_%s_ReLong", code);
        break;
    case SvNpcPlayerLetter::KIND_RND: {
        // a letter of three random parts
        s32 partNum;
        if (hasItem && hasPresent) {
            bodyFile.format("Mail_%s_ReRND1", code);
            partNum = 5;
        } else {
            bodyFile.format("Mail_%s_ReRND2", code);
            partNum = 10;
        }
        toFile.format("Mail_%s_ReRND", AcNpcNml::TalkRcpt::s_PersonalityCodes[Func2FE510(npc)]);
        const s32 labelA = Func2FF638(partNum) + 1;
        const s32 labelB = Func2FF638(partNum) + 1;
        const s32 labelC = Func2FF638(partNum) + 1;
        SvMail mail;
        mail.LoadNpcRandom(toFile.getCString(), toLabel, bodyFile.getCString(), labelA, labelB, labelC, toFile.getCString(), fromLabel, npc,
                           id, &paper, NULL);
        return SendLetterReply(&mail, present, npc, player, id);
    }
    default:
        break;
    }
    SvMail mail;
    mail.LoadNpc(toFile.getCString(), toLabel, bodyFile.getCString(), label, toFile.getCString(), fromLabel, npc, id, &paper, NULL);
    return SendLetterReply(&mail, present, npc, player, id);
}

// ---------------------------------------------------------------------------------------------------------------------
// flags of the modules ModuleVillage/ModuleIncSave

// a word of 9 characters that nothing in code.bin writes (built by the static initializer 0x0079B440, which builds no
// other global; read by Func5BA0A8; meaning unknown)
// 0x00AD6594
script::WordFix<9> g_UnknownAD6594;

// the static initializer of g_UnknownAD6594
// 0x0079B440 (static initializer)

// 0x005BA0A8 (name is ours)
void Func5BA0A8(script::IWord* word)
{
    word->Copy(g_UnknownAD6594);
}

// 0x0095D2D8
s8 g_Unknown95D2D8[4] = {0, 0, 0, 0};

// 0x005BA0BC (name is ours)
s8 Func5BA0BC()
{
    return g_Unknown95D2D8[0];
}

// 0x005BA0CC (name is ours)
s8 Func5BA0CC()
{
    return g_Unknown95D2D8[1];
}

// 0x005BA0DC (name is ours)
void Func5BA0DC()
{
    g_Unknown95D2D8[0] = 0;
}

// 0x005BA0F0 (name is ours)
s8 Func5BA0F0()
{
    return g_Unknown95D2D8[3];
}

// 0x005BA100 (name is ours)
void Func5BA100()
{
    g_Unknown95D2D8[3] = 0;
}

// ---------------------------------------------------------------------------------------------------------------------
// the villagers who move in and out

namespace {
// the players of the town
const u32 TOWN_PLAYER_NUM = 4;

// (IsSameTownId 0x002FF684, which ARMCC inlines here)
inline bool IsSameTownIdInline(const SvTownId* town, const SvTownId* other)
{
    return town->tid == other->tid && town->region == other->region &&
           std::memcmp(town->dataTownName, other->dataTownName, sizeof(town->dataTownName)) == 0;
}

// (inline) the group of a request topic (index of the first limit above it; 12: none)
inline u8 GetRequestTopicGroup(u32 topic)
{
    if (topic < 33) {
        for (s32 i = 0; i < REQUEST_TOPIC_GROUP_NUM; i++) {
            if (static_cast<s32>(topic) < s_RequestTopicLimits[i]) {
                return i;
            }
        }
    }
    return REQUEST_TOPIC_GROUP_NUM;
}

// a mail item of the inventory that is the item of the record becomes a wrapped present
inline void WrapRecordItem(SvPlayerUnk8D84* data, SvPlayerInventory* inventory)
{
    for (u32 i = 0; i < 16; i++) {
        if (inventory->GetAppearance(i) == SvPlayerInventory::ITEM_APPEARANCE_MAIL
            && Func2FE704(inventory->GetItem(i), &data->unk_0x6C)) {
            inventory->SetAppearance(i, SvPlayerInventory::ITEM_APPEARANCE_WRAP_PRESENT);
            break;
        }
    }
}

inline void ChangeMinis(SvPlayerUnk8D84* data, SvPlayer* player)
{
    SvNpc* npcs = GetGardenData()->GetNpcData()->villagers.npcs;
    SvNpc* npc = SvVillagers::FromNpcs(npcs)->FindNpcByVillagerId(data->mini1.villagerId);
    if (npc != NULL) {
        npc->Func112FB0(-7, player, 1);
    }
    npc = SvVillagers::FromNpcs(npcs)->FindNpcByVillagerId(data->mini2.villagerId);
    if (npc != NULL) {
        npc->Func112FB0(-1, player, 1);
    }
}

// (inline) the kinds of unk_0x16 (unk_0x8) the bit 2 of unk_0x24 belongs to: 14 with unk_0x9 below 2, 16 with unk_0x9
// below 3 (15 and 17 pass the first tests, but not the last)
inline bool IsKind14Or16(const SvNpcDataUnk173A4* data, u8 kind)
{
    if (kind >= 33) {
        return false;
    }
    if (kind == 14 || kind == 15) {
        if (data->unk_0x16.unk_0x9 >= 2) {
            return false;
        }
        if (kind == 14) {
            return true;
        }
    } else if (kind == 16 || kind == 17) {
        if (data->unk_0x16.unk_0x9 >= 3) {
            return false;
        }
    } else {
        return false;
    }
    return kind == 16;
}

// (inline; like Func30A834) the request is cleared
inline void ClearRequest(SvPlayerUnk8DFA* data)
{
    data->unk_0x8 = 33;
    time::SvTimeClear(&data->time);
    data->unk_0x9 = 0xFF;
    data->unk_0xA = 9;
    data->villager = -1;
    data->unk_0xC = -1;
}
} // namespace

// 0x00112E48 (name is ours)
void SvPlayerUnk8DFA::Func112E48(s32 days, s32 player)
{
    const u8 state = unk_0x9;
    if (state == 11) {
        ClearRequest(this);
        return;
    }
    if (days != 0) {
        if (state < 3) {
            SvNpc* npc = GetGardenData()->GetNpcData()->villagers.Func305AC0(villager);
            if (npc != NULL) {
                npc->Func112FB0(-2, NULL, 1);
            }
        }
        ClearRequest(this);
        return;
    }
    if (time::IsFlagBit3() && unk_0x8 < 33 && unk_0x9 != 3) {
        nn::fnd::DateTimeParameters end = time::SvTimeToParameters(&this->time);
        if (!Func2FB6DC(*time::GetCurrentDate(), end)) {
            ClearRequest(this);
            return;
        }
    }
    if (state == 1) {
        unk_0x9 = 6;
        SvNpc* npc = GetGardenData()->GetNpcData()->villagers.Func305AC0(unk_0xC);
        if (npc != NULL) {
            npc->Func112FB0(-1, NULL, 1);
        }
    }
}

// 0x003097A8 (name is ours)
bool SvNpcDataUnk1764E::Func3097A8() const
{
    return Func309DC8() && unk_0x9 != 3;
}

// 0x003097CC
bool SvNpcDataUnk173A4::Func3097CC() const
{
    switch (unk_0x16.unk_0x8) {
    case 14:
    case 15:
        return unk_0x16.unk_0x9 >= 2;
    case 16:
    case 17:
        return unk_0x16.unk_0x9 >= 3;
    default:
        return true;
    }
}

// 0x00309DC8
bool SvNpcDataUnk1764E::Func309DC8() const
{
    return unk_0x8 < 33;
}

// 0x00309DDC
bool SvNpcDataUnk173A4::Func309DDC()
{
    const SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL || !IsSamePlayer(&player->playerInfo.playerData, &unk_0x0)) {
        return false;
    }
    const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
    if (!Func75863C(date, static_cast<u32>(-15))) {
        return false;
    }
    return !Func75863C(date, 15);
}

// 0x0030A834
void SvPlayerUnk8DFA::Func30A834()
{
    unk_0x8 = 33;
    time::SvTimeClear(&this->time);
    unk_0x9 = 0xFF;
    unk_0xA = 9;
    villager = -1;
    unk_0xC = -1;
}

// 0x0030AAE4 (name is ours)
void SvNpcDataUnk173A4::Func30AAE4(bool flag)
{
    SvNpcDataUnk1764E* entry = &unk_0x16;
    if (entry->unk_0x8 >= 33) {
        return;
    }
    if (entry->unk_0x9 == 3 || (unk_0x24 & 1)) {
        Func5BE0E4();
        return;
    }
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    if (!Func2FB6DC(*now, time::SvTimeToParameters(&entry->time))
        || FindBirthdayVillager(unk_0x16.villager) >= 0) {
        Func5BE0E4();
        return;
    }
    if (Func75863C(time::GetCurrentDate(), 15)) {
        if (flag) {
            Func5BE0E4();
            return;
        }
        switch (entry->unk_0x8) {
        case 14:
        case 15:
            if (entry->unk_0x9 < 2) {
                Func30B944(0);
            }
            break;
        case 16:
        case 17:
            if (entry->unk_0x9 < 3) {
                Func30B944(0);
            }
            break;
        }
    } else {
        unk_0x24 &= ~4;
    }
    if (((entry->unk_0x8 == 14 || entry->unk_0x8 == 15) && entry->unk_0x9 == 1)
        || ((entry->unk_0x8 == 16 || entry->unk_0x8 == 17) && entry->unk_0x9 == 1)) {
        Func30B944(0);
    }
}

// 0x0030AC84 (name is ours)
void SvPlayerUnk8D84::Func30AC84(SvPlayer* player, s32 days)
{
    if (days == 0) {
        return;
    }
    u8 state = unk_0x9;
    if (state >= 5) {
        return;
    }
    if (days < 0) {
        if (player != NULL) {
            WrapRecordItem(this, &player->inventory);
        }
        if (state == 0) {
            ChangeMinis(this, player);
        }
    } else {
        SvTime now(netgame::GetClock());
        if (!Func758858(&now)) {
            return;
        }
        if (state == 0 && player != NULL) {
            WrapRecordItem(this, &player->inventory);
            SvTime time = this->time;
            time::SvTimeNormalize(&time);
            time::SvTimeAdd(&time, 0, 18, 0, 0);
            if (unk_0xA == 4) {
                time::SvTimeAdd(&time, 1, 0, 0, 0);
            }
            nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&time);
            time::Func308EF0(&date);
            time::Func30A5AC(&date, 1, 0, 0, 0);
            if (!Func2FB6DC(*time::GetCurrentDate(), date)) {
                return;
            }
            ChangeMinis(this, player);
        }
    }
    Func5BEBCC();
}

// 0x0030B260 (name is ours)
void SvNpcDataUnk173F0::ClearNpcDataUnk173F0()
{
    netgame::ClearPlayerId(&unk_0x0);
    unk_0x16.Func30836C();
    unk_0x46.unk_0x8 = 33;
    time::SvTimeClear(&unk_0x46.time);
    unk_0x46.unk_0x9 = 0xFF;
    unk_0x46.unk_0xA = 9;
    for (s32 i = 0; i < 3; i++) {
        if (static_cast<u8>(i) < 3) {
            unk_0x56[static_cast<u8>(i)] = 0xFF;
        }
    }
    unk_0x5A[0] = 0;
    unk_0x59 = 0;
    unk_0x5A[1] = 0;
    unk_0x52 = SvFgName::s_Empty;
}

// 0x0030B3B4 (name is ours)
void SvNpcDataUnk173A4::Func30B3B4()
{
    if (!IsKind14Or16(this, unk_0x16.unk_0x8)) {
        return;
    }
    if (Func75863C(time::GetCurrentDate(), 0)) {
        Func30B944(0);
        return;
    }
    unk_0x24 |= 4;
}

// 0x0030B4E8 (name is ours)
void SvNpcDataUnk173A4::Func30B4E8()
{
    if (!IsKind14Or16(this, unk_0x16.unk_0x8)) {
        return;
    }
    unk_0x24 &= ~4;
}

// 0x0030B8DC (name is ours)
void SvNpcDataUnk173A4::ClearNpcDataUnk173A4()
{
    unk_0x16.unk_0x8 = 33;
    time::SvTimeClear(&unk_0x16.time);
    unk_0x16.unk_0x9 = 0xFF;
    unk_0x16.unk_0xA = 9;
    netgame::ClearPlayerId(&unk_0x0);
    unk_0x16.villager = -1;
    unk_0x22 = 0;
    unk_0x23 = 0;
    unk_0x24 = 0;
}

// 0x0030B92C (name is ours)
bool SvNpcDataUnk173A4::IsNpcDataUnk173A4Bit(u32 bit) const
{
    if (bit < 8) {
        return (unk_0x24 >> bit) & 1;
    }
    return false;
}

// 0x0030B944 (name is ours)
void SvNpcDataUnk173A4::Func30B944(s32 value)
{
    if (value != 0) {
        if (value == 1) {
            unk_0x24 |= 4;
        } else {
            const SvPlayerId* player = &unk_0x0;
            SvAddActivityOf(15, player, 1);
            SvPlayer* found = GetGardenData()->players.Find(player);
            if (found != NULL) {
                found->badges.Func24BE64(22, 1);
            }
            unk_0x24 &= ~8;
        }
    }
    NpcNmlRecord* record = Func2FE4A0(unk_0x16.villager);
    if (record != NULL) {
        if (unk_0x16.unk_0x8 == 16) {
            record->unk_0x44 &= ~4;
        } else if (unk_0x16.unk_0x8 == 14) {
            record->unk_0x44 &= ~2;
        }
    }
    unk_0x16.unk_0x9 = 3;
}

// 0x0030C538 (name is ours)
void SvNpcDataUnk173F0::ResetNpcDataUnk173F0()
{
    ClearNpcDataUnk173F0();
    unk_0x59 = 0xFE;
    unk_0x46.unk_0x9 = 5;
}

// 0x0030C55C (name is ours)
void ClearNpcDataUnk1744C(SvTimeCapsuleList* list)
{
    for (s32 i = 0; i < 4; i++) {
        for (s32 j = 0; j < 2; j++) {
            svqst::TimeCapsule* entry = &list->capsules[i][j];
            entry->unk_0x8 = 33;
            time::SvTimeClear(&entry->time);
            entry->unk_0x9 = 0xFF;
            entry->unk_0xA = 9;
            entry->npc.Func30836C();
            entry->unitZ = -1;
            entry->unitX = -1;
            entry->days = 14;
        }
    }
    list->unk_0x200 = -1;
}

// 0x0030C5E4 (name is ours)
void SvNpcDataUnk1764E::Func30C5E4()
{
    unk_0x8 = 33;
    unk_0x9 = 1;
    villager = -1;
}

// (a present of the villager is kept for the player: the villager id of the kind and the byte of the kind (bit 0 value,
// from bit 1 the present: 4 bits for the kinds 2/3, 2 bits for 1/5/6/8, 1 bit for 7))
// 0x0030D960 (name is ours)
void SvPlayerUnk8EBE::Func30D960(u32 kind, u16 villagerId, u32 present, u32 value)
{
    u8* flags = this->flags;
    villagerIds[kind] = villagerId;
    switch (kind) {
    case 2:
    case 3:
        flags[kind] = (((flags[kind] & ~1) | value) & ~0x1E) | ((present << 1) & 0x1E);
        break;
    case 1:
    case 5:
    case 6:
    case 8:
        flags[kind] = (((flags[kind] & ~1) | value) & ~6) | ((present << 1) & 6);
        break;
    case 7:
        flags[kind] = (((flags[kind] & ~1) | value) & ~2) | ((present << 1) & 2);
        break;
    default:
        flags[kind] = (flags[kind] & ~1) | value;
        break;
    }
}

// 0x0030E498 (name is ours)
bool SvNpcDataUnk1764E::Func30E498()
{
    return Func309DC8() && unk_0x9 == 0;
}

// 0x0030E4C4 (name is ours)
bool SvNpcDataUnk1764E::Func30E4C4()
{
    return Func309DC8() && unk_0x9 < 2;
}

// 0x0030E838 (name is ours)
bool SvNpcDataUnk1764E::Func30E838()
{
    return Func309DC8() && unk_0x9 < 3;
}

// (the villager who asked for the signatures of the petition)
// 0x0030E864 (name is ours)
bool SvPlayerUnk8E08::IsVillagerOfPlayerUnk8E08(const SvNpcRef* npc) const
{
    const SvPetitionSignature* asker = &this->asker;
    if (npc->townData1.tid == asker->town.tid && npc->townData1.region == asker->town.region &&
        memcmp(npc->townData1.dataTownName, asker->town.dataTownName, sizeof(asker->town.dataTownName)) == 0 &&
        npc->villagerId == asker->villagerId) {
        return true;
    }
    return false;
}

// 0x00318A5C
u8 SvNpcDataUnk1764E::Func318A5C() const
{
    const u8 value = unk_0x8;
    for (s32 i = 0; i < REQUEST_TOPIC_GROUP_NUM; i++) {
        if (value < s_RequestTopicLimits[i]) {
            return i;
        }
    }
    return REQUEST_TOPIC_GROUP_NUM;
}

// 0x00318A94
s8 SvNpcDataUnk173F0::Func318A94(u32 index) const
{
    if (index < 3) {
        return static_cast<s8>(unk_0x56[index]);
    }
    return -1;
}

// 0x00318ED4 (the time capsule of the player for the villager; NULL: none)
svqst::TimeCapsule* Func318ED4(SvTimeCapsuleList* capsules, const SvNpcRef* npc, SvPlayer* player)
{
    const u32 index = GetGardenPlus()->data.players.GetIndex(player);
    if (index < TOWN_PLAYER_NUM) {
        for (s32 i = 0; i < 2; i++) {
            svqst::TimeCapsule* capsule = &capsules->capsules[index][i];
            const SvNpcRef* ref = &capsule->npc;
            if (ref->villagerId == npc->villagerId && IsSameTownIdInline(&ref->townData1, &npc->townData1) &&
                IsSameTownIdInline(&ref->townData2, &npc->townData2)) {
                return capsule;
            }
        }
    }
    return NULL;
}

// 0x00318FB4
bool svqst::TimeCapsule::Func318FB4() const
{
    if (unk_0x9 <= 1) {
        return true;
    }
    if (unk_0x9 != 3) {
        return false;
    }
    return time.Func75A6C8(1);
}

// (the date is at least value minutes after the time of the data at the hour unk_0x22 and minute unk_0x23; with bit 0 of
// unk_0x24 a day later if that hour is before the time)
// 0x0075863C
bool SvNpcDataUnk173A4::Func75863C(const nn::fnd::DateTimeParameters* date, u32 value)
{
    const nn::fnd::DateTimeParameters base = time::SvTimeToParameters(&unk_0x16.time);
    nn::fnd::DateTimeParameters start =
        time::MakeDate(base.year, base.month, base.day, unk_0x22, unk_0x23, base.second);
    if ((unk_0x24 & 1) && !Func2FB6DC(start, base)) {
        event::AddDays(&start, 1);
    }
    nn::fnd::DateTimeParameters end = start;
    time::AddMinutes(&end, value);
    return Func2FB6DC(*date, end);
}

// (true unless the topic is of group 5 with an item unk_0x6C and the time is still before 18:00 of the day of unk_0x0
// (with unk_0xA 4 a day later))
// 0x00758858
bool SvPlayerUnk8D84::Func758858(const SvTime* time)
{
    if (GetRequestTopicGroup(unk_0x8) != 5 || unk_0x6C.IsEmpty()) {
        return true;
    }
    SvTime limit = this->time;
    time::SvTimeNormalize(&limit);
    time::SvTimeAdd(&limit, 0, 18, 0, 0);
    if (unk_0xA == 4) {
        time::SvTimeAdd(&limit, 1, 0, 0, 0);
    }
    const nn::fnd::DateTimeParameters limitDate = time::SvTimeToParameters(&limit);
    const nn::fnd::DateTimeParameters date = time::SvTimeToParameters(time);
    return Func2FB6DC(date, limitDate);
}

// 0x00758A74
SvNpcRef* SvPlayerUnk8D84::GetMini(u32 index)
{
    return &mini1 + index;
}

// The records of the villagers and of the players around the requests of the villagers (Sv/dSvNpcRequests.h; all names
// are ours). The Thumb part.
#pragma thumb

// 0x001141E8 (name is ours)
SvNpcDataUnk19574::SvNpcDataUnk19574()
{
    // (only the date is built)
}

// 0x0030816C (name is ours)
void SvNpcDataUnk1767A::ClearNpcDataUnk1767A()
{
    unk_0x0.Func30836C();
    for (u32 i = 0; i < 16; i++) {
        unk_0x30[i].ClearNpcHomeHistory();
    }
    netgame::ClearPlayerId(&unk_0xF66);
}

// 0x0030E320 (name is ours)
void Func30E320(void* unused, SvNpcDataUnk173A4* data)
{
    SvNpcDataUnk1764E* state = &data->unk_0x16;
    if (!state->Func309DC8()) {
        return;
    }
    if (!Func2FF70C(&GetGardenData()->players, &data->unk_0x0)) {
        data->ClearNpcDataUnk173A4();
        return;
    }
    switch (state->unk_0x8) {
    case 14:
        if (state->unk_0x9 == 0 && (data->IsNpcDataUnk173A4Bit(0) || data->IsNpcDataUnk173A4Bit(1))) {
            data->Func30B944(2);
        }
        break;
    case 15:
        if (state->unk_0x9 != 1) {
            data->ClearNpcDataUnk173A4();
        }
        break;
    case 16:
        if (state->unk_0x9 == 0 && (data->IsNpcDataUnk173A4Bit(0) || data->IsNpcDataUnk173A4Bit(1))) {
            data->Func30B944(2);
        }
        break;
    case 17:
        if (state->unk_0x9 != 1) {
            data->ClearNpcDataUnk173A4();
        }
        break;
    }
}

#pragma arm
