// The records of the villagers and of the players around the requests of the villagers (Sv/dSvNpcRequests.h; all names
// are ours).

#include "Sv/dSvNpcRequests.h"

#include <cstring>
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

namespace {

// the lost item of a villager (kind KIND_LOST_QUEST) on the town field is removed (the first one found)
// (ARMCC embeds it in all three callers)
DECOMP_ALWAYS_INLINE bool RemoveLostItemFromField()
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
DECOMP_ALWAYS_INLINE void SpoilLostItemInPockets(SvNpcDataUnk1764E* data)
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
                SvNpc* npc = Func305AC0(GetGardenData()->GetNpcData()->npcs, data->villager);
                if (npc != NULL) {
                    Func112FB0(npc, -2, player, 1);
                }
                return;
            }
        }
    }
}

// no lost item (the state bytes of the record)
DECOMP_ALWAYS_INLINE void ResetLostItem(SvNpcDataUnk1764E* data)
{
    data->unk_0x8 = 33;
    data->unk_0x9 = 1;
    data->villager = -1;
}
} // namespace

// 0x005BC7D4 (name is ours)
void Func5BC7D4(SvNpcDataUnk173F0* data, s32 days)
{
    if (days == 0) {
        if (data->unk_0x46.unk_0x8 < 33 && data->unk_0x46.unk_0x9 < 4) {
            ClearNpcDataUnk173F0(data);
        }
        return;
    }
    if (days > 0) {
        s32 value = static_cast<s8>(data->unk_0x59) + days;
        if (value < -2) {
            value = -2;
        } else if (value > 10) {
            value = 10;
        }
        data->unk_0x59 = value;
    }
    if (data->unk_0x46.unk_0x8 < 33) {
        ClearNpcDataUnk173F0(data);
    }
}

// 0x005BC830 (name is ours)
void Func5BC830(SvNpcDataUnk173F0* data, u32 index, u8 value)
{
    if (index < 3) {
        data->unk_0x56[index] = value;
    }
}

// 0x005BC840 (name is ours)
void Func5BC840(SvNpcDataUnk173F0* data, u32 index)
{
    if (index < 3) {
        data->unk_0x5A[1] |= 1 << index;
    }
}

// 0x005BC85C
SvNpcDataUnk173F0::SvNpcDataUnk173F0()
{
    ClearNpcDataUnk173F0(this);
    unk_0x59 = 0xFE;
    unk_0x46.unk_0x9 = 5;
}

// 0x005BC8C8 (name is ours)
void Func5BC8C8(SvNpcDataUnk1764E* data)
{
    data->unk_0x8 = 33;
    time::SvTimeClear(&data->time);
    data->unk_0x9 = 0xFF;
    data->unk_0xA = 9;
    time::SvTimeSet(&data->time, *time::GetCurrentDate());
    data->unk_0x8 = 33;
    data->villager = -1;
    data->unk_0x9 = 2;
}

// 0x005BC914 (name is ours)
bool Func5BC914(SvNpcDataUnk1764E* /* data */)
{
    return RemoveLostItemFromField();
}

// 0x005BC9B0 (name is ours)
void Func5BC9B0(SvNpcDataUnk1764E* data)
{
    SpoilLostItemInPockets(data);
}

// 0x005BCAE0 (name is ours)
void Func5BCAE0(SvNpcDataUnk1764E* record, s32 villager)
{
    record->unk_0x8 = 33;
    record->unk_0x9 = 1;
    record->villager = -1;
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
            record->unk_0x8 = 13;
            record->unk_0x9 = 0;
            const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
            if (now != NULL) {
                time::SvTimeSet(&record->time, *now);
            }
            record->unk_0xA = 3;
            record->villager = villager;
            SvFgNameSet set;
            Func302978(&set, item::KIND_LOST_QUEST);
            SvFgName item = PickFgName(&set);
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
void Func5BCCCC(SvNpcDataUnk1764E* data)
{
    nn::fnd::DateTimeParameters today = *time::GetCurrentDate();
    time::Func308EF0(&today);
    nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&data->time);
    time::Func308EF0(&date);
    s32 days = time::Func2FD4D8(&today, &date, true);
    if (data->villager == -1) {
        if (days < 0) {
            time::SvTimeSet(&data->time, today);
        }
        return;
    }
    if (days >= 2) {
        RemoveLostItemFromField();
        SpoilLostItemInPockets(data);
        ResetLostItem(data);
    } else if (days == 1) {
        if (RemoveLostItemFromField()) {
            ResetLostItem(data);
        }
    }
}

namespace {
// (the time capsules of the talk flow "Q03", the item NAME_TIME_CAPSULE; the letter of a buried capsule has
// SvMail::letterType 0x80 + the index)

// the time capsule of an index (0..7: player index * 2 + slot; others: the first)
DECOMP_ALWAYS_INLINE svqst::TimeCapsule* CapsuleAt(SvTimeCapsuleList* capsules, u32 index)
{
    if (index < 8) {
        return &capsules->capsules[index >> 1][index & 1];
    }
    return capsules->capsules[0];
}

DECOMP_ALWAYS_INLINE SvTimeCapsuleList* GetTimeCapsules()
{
    return &GetGardenData()->GetNpcData()->unk_0x1744C;
}

// the time of the record becomes now (if there is a date)
DECOMP_ALWAYS_INLINE void SetTimeNow(SvTime* time)
{
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    if (now != NULL) {
        time::SvTimeSet(time, *now);
    }
}
} // namespace

// 0x005BBCF0 (name is ours)
void Func5BBCF0(SvTimeCapsuleList* data, u32 saveNo)
{
    for (s32 i = 0; i < 2; i++) {
        Func5BAB68(&data->capsules[saveNo][i]);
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
            Func5BADA0(&capsules->capsules[i][j], days);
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
    Func2C0608(player->letters, index);
}

// 0x005BBEFC (name is ours)
void Func5BBEFC(SvMail* mail)
{
    if (mail->letterType & 0x20) {
        return;
    }
    SvNpcData* npcData = GetGardenData()->GetNpcData();
    SvTimeCapsuleList* capsules = &npcData->unk_0x1744C;
    svqst::TimeCapsule* capsule = CapsuleAt(capsules, mail->letterType & 7);
    if (!(mail->letterType & 8) || !(mail->letterType & 0x20)) {
        u8 state = capsule->unk_0x9;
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
    }
    s32 owner = -1;
    for (s32 i = 0; i < 4; i++) {
        if (&capsules->capsules[i][0] == capsule || &capsules->capsules[i][1] == capsule) {
            owner = i;
            break;
        }
    }
    if (GetGardenPlus()->data.players.GetIndex(g_PlayerWork.own.pPlayer) == static_cast<u32>(owner)) {
        SvNpc* npc = FindNpc(npcData->npcs, &capsule->npc);
        if (npc != NULL) {
            Func112FB0(npc, -4, NULL, 1);
        }
    }
    Func5BAB68(capsule);
}

// 0x005BC064 (name is ours)
void SendMysteryCatLetter(SvPlayer* player)
{
    SvMail mail;
    SvFgName paper(SvFgName::NAME_BUTTERFLY_PAPER);
    mail.Func306374("Mail_SP_Mysterycat", 1, &player->playerInfo, &paper, 25, NULL);
    mail.Func769154(SvFgName(SvFgName::NAME_PIC_OF_BLANCA), 1);
    if (!mail.Func2FF418(3, 0, NULL)) {
        // (399: no villager)
        Func30D960(&player->filledWithFF, 9, NPC_ID_VILLAGER_NUM, 0, 0);
    }
}

// 0x005BC13C
SvFgName GetTimeCapsuleItem(const SvMail* mail)
{
    SvFgName item(SvFgName::NAME_TIME_CAPSULE);
    item.Func6BB828(mail->letterType & 7);
    return item;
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
    Func5BA488(capsule, player);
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
DECOMP_ALWAYS_INLINE s32 PickFreeVillager()
{
    s32 num = 0;
    s32 found = -1;
    SvNpc* npcs = GetGardenPlus()->data.npcData.npcs;
    for (s32 i = 0; i < 10; i++) {
        SvNpc* npc = static_cast<SvNpc*>(event::Func300928(npcs, i));
        if (npc == NULL || npc->unk_0x250E != 0) {
            continue;
        }
        Bits64 bits = Func30E90C(npcs, npc, 2, 1, 0, 0);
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
void Func5BC320(SvPlayerUnk8DFA* data)
{
    if (data->unk_0xC >= 0) {
        return;
    }
    s32 villager = PickFreeVillager();
    if (static_cast<u32>(villager) < 10) {
        data->unk_0xC = villager;
    }
}

// 0x005BC43C (name is ours)
void Func5BC43C(SvPlayerUnk8DFA* data, u8 value)
{
    s8 old = data->unk_0xC;
    data->unk_0x8 = 33;
    time::SvTimeClear(&data->time);
    data->unk_0x9 = 0xFF;
    data->unk_0xA = 9;
    data->villager = -1;
    data->unk_0xC = old;
    if (Func51D8A4() == old) {
        Func2FE520(-1);
    }
    data->unk_0x8 = 4;
    data->unk_0x9 = 0;
    SetTimeNow(&data->time);
    data->unk_0xA = 3;
    data->villager = value;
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
bool Func5BC520(SvNpcDataUnk173F0* data, bool fromRecord, SvPlayer* player)
{
    // (a name that is built and not used: a removed debug output)
    sead::FixedSafeString<32> name(sead::SafeStringBase<char>("_%s_Q10"));
    SvNpc* npcs = GetGardenPlus()->data.npcData.npcs;
    SvNpc* npc;
    if (fromRecord) {
        npc = static_cast<SvNpc*>(event::Func300928(npcs, static_cast<s8>(data->unk_0x56[0])));
    } else {
        npc = Func119114(npcs, player->filledWithFF.villagerIds[4]);
    }
    if (npc == NULL) {
        return false;
    }
    SvMail mail;
    Func30D044(&mail, npc->npc.villagerId, &player->playerInfo, 4,
               SvFgName::s_Empty, -1);
    u8 result;
    if (mail.Func2FF418(6, !fromRecord, &result)) {
        return true;
    }
    Func30D960(&player->filledWithFF, 4, npc->npc.villagerId, 0, 0);
    return false;
}

// 0x005BC708 (name is ours)
void Func5BC708(SvNpcDataUnk173F0* data, AcNpcNml* a, AcNpcNml* b, AcNpcNml* c, const SvPlayerId* player)
{
    ClearNpcDataUnk173F0(data);
    SvNpcDataUnk1764E* record = &data->unk_0x46;
    record->unk_0x8 = 18;
    record->unk_0x9 = 0;
    SetTimeNow(&record->time);
    record->unk_0xA = 9;
    data->unk_0x46.unk_0x9 = 0;
    if (a != NULL) {
        data->unk_0x56[0] = a->m_VillagerIndex;
    }
    if (b != NULL) {
        data->unk_0x56[1] = b->m_VillagerIndex;
    }
    if (c != NULL) {
        data->unk_0x56[2] = c->m_VillagerIndex;
    }
    netgame::AssignPlayerId(&data->unk_0x0, player);
    // (an empty loop over the three villagers: its body was removed)
    for (s32 i = 0; i < 3; i++) {
    }
    data->unk_0x5A[0] = GetRandom(2) * 5 + 10;
}

namespace {
// the empty head of a request record (the first eleven bytes: the time, the topic unk_0x8 (33: none), the state
// unk_0x9 and the kind unk_0xA); ARMCC inlines this into every clear and constructor
template <typename T>
DECOMP_ALWAYS_INLINE void ClearRequestHead(T* data)
{
    data->unk_0x8 = 33;
    time::SvTimeClear(&data->time);
    data->unk_0x9 = 0xFF;
    data->unk_0xA = 9;
}

// a request record starts now with a topic (the state 0, the kind 3)
template <typename T>
DECOMP_ALWAYS_INLINE void StartRequestHead(T* data, u8 topic)
{
    data->unk_0x8 = topic;
    data->unk_0x9 = 0;
    SetTimeNow(&data->time);
    data->unk_0xA = 3;
}

// the signature is set to the villager
DECOMP_ALWAYS_INLINE void SetSignature(SvPetitionSignature* signature, const SvNpc* npc)
{
    AssignTownId(&signature->town, &npc->npc.townData1);
    signature->villagerId = npc->npc.villagerId;
}

// the empty record SvNpcDataUnk173A4 (the appointments of the topics 14..17)
DECOMP_ALWAYS_INLINE void ClearAppointment(SvNpcDataUnk173A4* data)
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

DECOMP_ALWAYS_INLINE void SendItemResult(const SvFgName* item, u8 value)
{
    ItemResultPayload payload;
    payload.itemId = GetFgNameId(item);
    payload.value = value;
    Func7D20C8(4, &payload);
}

// the group (0..11) of a topic: the first upper limit of s_RequestTopicLimits above it (12: none)
DECOMP_ALWAYS_INLINE u32 GetTopicGroup(s32 topic)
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
void Func5BD6CC(SvPlayerUnk8E08* data, SvPlayer* player)
{
    data->unk_0x8 = 33;
    time::SvTimeClear(&data->time);
    data->unk_0x9 = 0xFF;
    data->unk_0xA = 9;
    time::SvTimeSet(&data->time, *time::GetCurrentDate());
    Func5BD8D4(data, player);
    data->unk_0x9 = 4;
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
void Func5BD81C(SvPlayerUnk8E08* data, s32 days, SvPlayer* player)
{
    switch (data->unk_0x9) {
    case 0:
        if (days > 0) {
            if (Func7578D8(data, NULL)) {
                data->unk_0x9 = 2;
            }
        } else if (days != 0) {
            Func5BD8D4(data, player);
        }
        break;
    case 1:
        SvAddActivityOf(SV_ACTIVITY_VILLAGER_FAVOR, &player->playerInfo.playerData, 1);
        if (player != NULL) {
            Func24BE64(&player->badges, 22, 1);
        }
        // fall through
    case 2:
        if (days != 0) {
            Func5BD8D4(data, player);
        }
        break;
    }
}

// 0x005BD8D4 (name is ours)
void Func5BD8D4(SvPlayerUnk8E08* data, SvPlayer* player)
{
    if (player != NULL && player->playerInfo.IsValid() && data->unk_0x8 < 33 && data->unk_0x9 < 3) {
        SvPlayerInventory* inventory = &player->inventory;
        for (u32 slot = 0; slot < 16; slot++) {
            SvFgName item(*inventory->GetItem(slot));
            if (item.GetKind() == item::KIND_SIGNATURE_QUEST &&
                item.ChangeKind(item::KIND_SIGNATURE_QUEST, item::KIND_SIGNATURE_QUEST_DUST)) {
                Func2BFF98(inventory, slot, &item, 0, 1);
            }
        }
    }
    data->unk_0x8 = 33;
    data->unk_0x9 = 3;
    SvPlayerUnk8E08* petition = data;
    ClearTownId(&petition->asker.town);
    petition->asker.villagerId = 0xFFFF;
    for (u32 i = 0; i < 6; i++) {
        SvPetitionSignature* signature = &petition->signatures[i];
        ClearTownId(&signature->town);
        signature->villagerId = 0xFFFF;
    }
}

// 0x005BD9F4 (name is ours)
void Func5BD9F4(SvPlayerUnk8E08* data, SvPlayer* player, AcNpcNml* npc)
{
    Func5BD8D4(data, player);
    SvPlayerUnk8E08* petition = data;
    petition->unk_0xB4 = Func51DE28();
    SvNpc* svNpc = npc->m_pSvNpc;
    NpcNmlRecord* record = npc->m_pRecord;
    if (record != NULL && svNpc != NULL) {
        StartRequestHead(data, record->unk_0x24);
        SetSignature(&petition->asker, svNpc);
    }
}

// 0x005BDA70 (name is ours)
void Func5BDA70(SvPlayerUnk8E08* data, AcNpcNml* npc)
{
    if (npc->m_pSvNpc == NULL || !Func302050(&npc->m_pSvNpc->npc)) {
        return;
    }
    SvPlayerUnk8E08* petition = data;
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
void Func5BDB2C(SvPlayerUnk8D4C* data)
{
    ClearRequestHead(data);
    data->unk_0xC = 0;
    data->unk_0xE = 6;
    data->unk_0xF = 0xFF;
}

// 0x005BDB70 (name is ours)
void Func5BDB70(SvPlayerUnk8D4C* data, u8 kind, u32 value, s32 villager)
{
    if (kind >= 6) {
        return;
    }
    Func5BDB2C(data);
    StartRequestHead(data, 1);
    data->unk_0xE = kind;
    data->unk_0xF = villager;
    if ((kind == 2 && value >= 5) || (kind == 5 && value >= 2)) {
        Func5BDB2C(data);
        return;
    }
    data->unk_0xC = value;
}

// 0x005BDC5C (name is ours)
void Func5BDC5C(SvPlayerUnk8D4C* data, s32 days)
{
    if (days == 0) {
        if (!time::IsFlagBit3() || data->unk_0x8 >= 33 || data->unk_0x9 != 0) {
            return;
        }
        const nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&data->time);
        if (Func2FB6DC(*time::GetCurrentDate(), date)) {
            return;
        }
    }
    Func5BDB2C(data);
}

// 0x005BDD04
SvPlayerUnk8D4C::SvPlayerUnk8D4C()
{
    // (after the constructor of SvNpcDataUnk1764E the record is cleared)
    Func5BDB2C(this);
}

// 0x005BDD6C
SvPlayerUnk8D4C::~SvPlayerUnk8D4C()
{
    // empty (in the original too)
}

// 0x005BDD70 (name is ours)
void Func5BDD70(SvPlayerUnk8D5C* data)
{
    ClearRequestHead(data);
    data->unk_0xC = SvFgName::NAME_EMPTY;
    data->unk_0xE = 4;
    data->unk_0xF = 0xFF;
}

// 0x005BDDB8 (name is ours)
void Func5BDDB8(SvPlayerUnk8D5C* data, u8 kind, const SvFgName& item, s32 villager)
{
    if (kind >= 4) {
        return;
    }
    Func5BDD70(data);
    StartRequestHead(data, 2);
    data->unk_0xC = GetFgNameId(&item);
    data->unk_0xE = kind;
    data->unk_0xF = villager;
}

// 0x005BDE58 (name is ours)
void Func5BDE58(SvPlayerUnk8D5C* data, s32 days)
{
    if (days == 0) {
        return;
    }
    if (data->unk_0x8 < 33 && days == 1 && data->unk_0x9 == 0) {
        data->unk_0x9 = 1;
        return;
    }
    Func5BDD70(data);
}

// 0x005BDECC
SvPlayerUnk8D5C::SvPlayerUnk8D5C()
{
    // (after the constructor of SvNpcDataUnk1764E the record is cleared)
    Func5BDD70(this);
}

// 0x005BDF38
SvPlayerUnk8D5C::~SvPlayerUnk8D5C()
{
    // empty (in the original too)
}

// 0x005BDF3C (name is ours)
void Func5BDF3C(SvNpcDataUnk173A4* data)
{
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    data->unk_0x22 = now->hour;
    data->unk_0x23 = now->minute;
}

// 0x005BDF5C (name is ours)
void Func5BDF5C(SvNpcDataUnk173A4* data, u8 topic, const SvPersonalId* player, s32 villagerIndex, u8 hour, u8 minute,
                const nn::fnd::DateTimeParameters* now)
{
    ClearAppointment(data);
    data->unk_0x16.unk_0x8 = topic;
    data->unk_0x16.unk_0x9 = 0;
    time::SvTimeSet(&data->unk_0x16.time, *now);
    data->unk_0x16.unk_0xA = 8;
    netgame::AssignPlayerId(&data->unk_0x0, &player->playerData);
    data->unk_0x16.villager = villagerIndex;
    if (topic == 15 || topic == 17) {
        // in an hour
        nn::fnd::DateTimeParameters date = *now;
        Func312848(&date, 0, 1, 0, 0);
        data->unk_0x22 = date.hour;
        data->unk_0x23 = date.minute;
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
    if (Func305AC0(GetGardenData()->GetNpcData()->npcs, villagerIndex) != NULL) {
        data->unk_0x22 = hour;
        data->unk_0x23 = minute;
        return;
    }
    ClearAppointment(data);
}

// 0x005BE0E4 (name is ours)
void Func5BE0E4(SvNpcDataUnk173A4* data)
{
    SvNpc* npc = Func305AC0(GetGardenData()->GetNpcData()->npcs, data->unk_0x16.villager);
    SvPlayer* player = GetGardenData()->players.Find(&data->unk_0x0);
    if (npc != NULL && player != NULL) {
        const u8 topic = data->unk_0x16.unk_0x8;
        bool isLate;
        if (topic == 14 || topic == 15) {
            isLate = data->unk_0x16.unk_0x9 < 2;
        } else if (topic == 16 || topic == 17) {
            isLate = data->unk_0x16.unk_0x9 < 3;
        } else {
            isLate = false;
        }
        if (isLate) {
            const u8 state = data->unk_0x16.unk_0x9;
            const bool isBit2 = (data->unk_0x24 >> 2) & 1;
            if (topic == 14 || topic == 15) {
                if (state == 1) {
                    Func112FB0(npc, -2, player, 1);
                } else if (!isBit2) {
                    Func112FB0(npc, -5, player, 1);
                }
            } else if (state == 1 || !isBit2) {
                Func112FB0(npc, -3, player, 1);
            }
        }
    }
    ClearAppointment(data);
}

// 0x005BE20C (name is ours)
void Func5BE20C(SvNpcDataUnk173A4* data, u32 bit)
{
    data->unk_0x24 |= 1 << bit;
}

// 0x005BE220 (name is ours)
void Func5BE220(SvPlayerUnk8D6C* data, u32 value)
{
    SendItemResult(&data->unk_0xC, value);
    data->unk_0x9 = value != 0 ? 1 : 2;
}

// 0x005BE25C (name is ours)
void Func5BE25C(SvPlayerUnk8D6C* data)
{
    if (data->unk_0x9 != 2) {
        return;
    }
    SvNpc* npc = Func305AC0(GetGardenData()->GetNpcData()->npcs, data->unk_0x14);
    if (npc != NULL) {
        const s32 index = data->unk_0x16;
        SvFgName item(data->unk_0xC);
        SvFgName old = Func310880(npc, index);
        if (!old.IsEmpty()) {
            Func11262C(npc, &old);
        }
        Func112D48(npc, index, &item, 1);
        Func1138BC(npc, index);
    }
    SendItemResult(&data->unk_0xC, 1);
    data->unk_0x9 = 1;
}

// 0x005BE334 (name is ours)
void Func5BE334(SvPlayerUnk8D6C* data)
{
    ClearRequestHead(data);
    data->unk_0xC = data->unk_0x10 = SvFgName::s_Empty;
    data->unk_0x14 = 0xFF;
    data->unk_0x15 = 7;
    data->unk_0x16 = -1;
}

// 0x005BE390 (name is ours)
void Func5BE390(SvPlayerUnk8D6C* data, s32 index)
{
    NpcNmlRecord* record = Func2FE4A0(index);
    if (record == NULL) {
        return;
    }
    Func5BE334(data);
    StartRequestHead(data, 5);
    data->unk_0x14 = index;
    data->unk_0x15 = record->unk_0x4D;
    data->unk_0x16 = record->unk_0x4C;
}

// 0x005BE444 (name is ours)
void Func5BE444(SvPlayerUnk8D6C* data)
{
    Func5BE25C(data);
    Func5BE334(data);
}

// 0x005BE570
SvPlayerUnk8D6C::SvPlayerUnk8D6C()
{
    // (after the constructor of SvNpcDataUnk1764E the record is cleared)
    Func5BE334(this);
}

// 0x005BE604 (name is ours)
u32 Func5BE604(u32 value)
{
    return GetTopicGroup(value);
}

// 0x005BE63C (name is ours)
u32 Func5BE63C(u32 villagerIndex)
{
    SvNpc* npc = static_cast<SvNpc*>(event::Func300928(GetGardenPlus()->data.npcData.npcs, villagerIndex));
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
    const s32 sick = GetSickVillager(GetGardenData()->GetNpcData()->npcs, false);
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
bool Func5BE840(SvPlayerUnk8D84* data, AcNpc* npc, u32 value)
{
    // (true when the request is started; the callers do not read it)
    AcNpcNml* nml = static_cast<AcNpcNml*>(npc);
    Func5BEBCC(data);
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
    Func6148BC(&data->mini1, &svNpc->npc);
    SvNpc* other = static_cast<SvNpc*>(event::Func300928(GetGardenPlus()->data.npcData.npcs, value));
    if (other == NULL) {
        return false;
    }
    Func6148BC(&data->mini2, &other->npc);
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
    RemoveFgName(&set, &shirt);
    data->unk_0x6C = PickFgName(&set);
    data->unk_0x8 = topic;
    data->unk_0x9 = 0;
    time::SvTimeSet(&data->time, *now);
    data->unk_0xA = kind;
    return true;
}

// 0x005BEB3C (name is ours)
void Func5BEB3C(SvPlayerUnk8D84* data, SvPlayer* player)
{
    if (player != NULL) {
        SvPlayerInventory* inventory = &player->inventory;
        for (u32 slot = 0; slot < 16; slot++) {
            if (inventory->GetAppearance(slot) == SvPlayerInventory::ITEM_APPEARANCE_MAIL &&
                Func2FE704(inventory->GetItem(slot), &data->unk_0x6C)) {
                inventory->SetAppearance(slot, SvPlayerInventory::ITEM_APPEARANCE_WRAP_PRESENT);
                break;
            }
        }
    }
    Func5BEBCC(data);
}

// 0x005BEBCC (name is ours)
void Func5BEBCC(SvPlayerUnk8D84* data)
{
    ClearRequestHead(data);
    for (u32 i = 0; i < 2; i++) {
        Func30836C(&(&data->mini1)[i]);
    }
    data->unk_0x6C = SvFgName::s_Empty;
    data->unk_0x74 = 0;
    data->unk_0x75 = 0;
}

// 0x005BEC34 (name is ours)
void Func5BEC34(SvPlayerUnk8D84* data, u32 bit)
{
    if (bit < 5) {
        data->unk_0x74 |= 1 << bit;
    }
}

// 0x005BEC50 (name is ours)
void Func5BEC50(SvPlayerUnk8D84* data, u32 bit)
{
    if (bit < 6) {
        data->unk_0x75 |= 1 << bit;
    }
}

// 0x005BEC6C
SvPlayerUnk8D84::SvPlayerUnk8D84()
{
    // (after the constructor of SvNpcDataUnk1764E the record is cleared)
    Func5BEBCC(this);
}

// 0x005BECC4 (name is ours)
void Func5BECC4(SvPlayerUnk8EBE* data, SvPlayer* player, u8 index, s32 days)
{
    if (player == NULL) {
        return;
    }
    const SvPersonalId* person = &player->playerInfo;
    if (!person->IsValid() || index >= 11) {
        return;
    }
    SvPlayerUnk8EBE* letters = data;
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
            SetNpcRef(&npc, &letters->villagerIds[10], &personality, &GetGardenPlus()->data.townData.townData1);
            SvFgName paper = Func30DE0C(personality);
            Func30DFEC(&mail, "Mail_MoveCancel", personality + 1, &npc, person, &paper, NULL);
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
        SvNpc* npc = FindNpcByVillagerId(GetGardenData()->GetNpcData()->npcs, *villager);
        if (npc == NULL) {
            return;
        }
        SvMail mail;
        Func30D044(&mail, npc->npc.villagerId, person, mailKind, present, value);
        isSent = Func30D88C(npc, &mail, person, sendKind, sendValue, &result);
    } else {
        SvMail mail;
        Func30D044(&mail, letters->villagerIds[7], person, mailKind, present, value);
        isSent = mail.Func2FF418(sendKind, sendValue, &result);
    }
    letters->flags[index] &= ~1;
    if (isSent || result >= 3) {
        *villager = 0xFFFF;
    }
}

// 0x005BF314 (name is ours)
void Func5BF314(SvPlayerUnk8EBE* data, u16 villagerId)
{
    for (u32 i = 0; i < 11; i++) {
        if (data->villagerIds[i] == villagerId) {
            data->villagerIds[i] = 0xFFFF;
        }
    }
}

// 0x005BF34C (name is ours)
void SvPlayerUnk8EBE::Func5BF34C()
{
    for (u32 i = 0; i < 11; i++) {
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
DECOMP_ALWAYS_INLINE u32 GetCapsuleIndex(const svqst::TimeCapsule* capsule)
{
    return Func757774(&GetGardenPlus()->data.npcData.unk_0x1744C, capsule);
}

// the time capsule to its empty state (as the constructor)
DECOMP_ALWAYS_INLINE void ResetCapsule(svqst::TimeCapsule* capsule)
{
    capsule->unk_0x8 = 33;
    time::SvTimeClear(&capsule->time);
    capsule->unk_0x9 = 0xFF;
    capsule->unk_0xA = 9;
    Func30836C(&capsule->npc);
    capsule->unitZ = -1;
    capsule->unitX = -1;
    capsule->days = 14;
}
} // namespace

// 0x005BA178 (name is ours)
void Func5BA178(svqst::TimeCapsule* data, const SvPersonalId* person)
{
    svqst::TimeCapsule* capsule = data;
    SvNpc* npcs = GetGardenData()->GetNpcData()->npcs;
    SvNpc* npc = Func305AC0(npcs, Func118CB4(npcs, &capsule->npc));
    if (npc != NULL) {
        SvMail mail;
        Func30D044(&mail, npc->npc.villagerId, person, 0, SvFgName::s_Empty, -1);
        if (!Func30D88C(npc, &mail, person, 6, 0, NULL)) {
            SvPlayer* player = GetGardenData()->players.Find(&person->playerData);
            if (player != NULL) {
                Func30D960(&player->filledWithFF, 0, npc->npc.villagerId, 0, 0);
            }
        }
    }
    capsule->unk_0x9 = 9;
}

// 0x005BA264 (name is ours)
bool Func5BA264(svqst::TimeCapsule* data, s32* outX, s32* outZ)
{
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field == NULL) {
        return false;
    }
    svqst::TimeCapsule* capsule = data;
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
            item.Func6BB828(Func757774(&GetGardenPlus()->data.npcData.unk_0x1744C, data));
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
void Func5BA488(svqst::TimeCapsule* data, SvPlayer* player)
{
    svqst::TimeCapsule* capsule = data;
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
        present = PickFgName(&set);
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
    Func30DFEC(&mail, name.getCString(), label, &capsule->npc, &player->playerInfo, &paper, &g_TimeCapsuleLetterDelegate);
    mail.Func769154(present, 0);
    const u32 index = GetCapsuleIndex(data);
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
        isEarly = Func75A6C8(&capsule->time, 1);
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
bool Func5BA798(svqst::TimeCapsule* data, s32* outX, s32* outZ)
{
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field == NULL) {
        return false;
    }
    svqst::TimeCapsule* capsule = data;
    const u32 index = GetCapsuleIndex(data);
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
void Func5BA9B0(svqst::TimeCapsule* data)
{
    svqst::TimeCapsule* capsule = data;
    SvTimeCapsuleList* capsules = &GetGardenData()->GetNpcData()->unk_0x1744C;
    SvNpc* npcs = GetGardenData()->GetNpcData()->npcs;
    s32 owner = -1;
    for (s32 i = 0; i < 4; i++) {
        if (&capsules->capsules[i][0] == data || &capsules->capsules[i][1] == data) {
            owner = i;
            break;
        }
    }
    SvPlayer* player = GetGardenData()->players.Get(static_cast<u8>(owner));
    if (player != NULL) {
        SvNpc* npc = FindNpc(npcs, &capsule->npc);
        if (npc != NULL) {
            Func112FB0(npc, -4, player, 1);
        }
        const u32 index = GetCapsuleIndex(data);
        SvMail* letters = player->letters;
        for (s32 i = 0; i < 10; i++) {
            const SvMail* letter = Func71E994(letters, i);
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
    Func5BAB68(data);
}

// 0x005BAAFC (name is ours)
void Func5BAAFC(SvTimeCapsuleList* capsules, u32 index)
{
    svqst::TimeCapsule* capsule = CapsuleAt(capsules, index);
    switch (capsule->unk_0x9) {
    case 0:
    case 1:
        capsule->unk_0x9 = 3;
        break;
    case 4:
        capsule->unk_0x9 = 7;
        break;
    case 5:
        capsule->unk_0x9 = 8;
        break;
    case 6:
        Func5BAB68(capsule);
        break;
    }
}

// 0x005BAB68 (name is ours)
void Func5BAB68(svqst::TimeCapsule* data)
{
    svqst::TimeCapsule* capsule = data;
    const u32 index = GetCapsuleIndex(data);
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
void Func5BAD04(svqst::TimeCapsule* data, AcNpc* npc)
{
    svqst::TimeCapsule* capsule = data;
    Func5BAB68(data);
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
void Func5BADA0(svqst::TimeCapsule* data, s32 days)
{
    svqst::TimeCapsule* capsule = data;
    s32 x;
    s32 z;
    switch (capsule->unk_0x9) {
    case 0:
    case 1:
        if (Func5BA798(data, &x, &z)) {
            if (days > 0) {
                capsule->unk_0x9 = 3;
            }
            capsule->unitX = x;
            capsule->unitZ = z;
            const s32 index = GetCapsuleIndex(data);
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
            SvPlayer* player = g_PlayerWork.own.pPlayer;
            SvTimeCapsuleList* capsules = &GetGardenPlus()->data.npcData.unk_0x1744C;
            if (player != NULL &&
                Func318ED4(capsules, &capsule->npc, player) == data &&
                Func5BA264(data, &x, &z)) {
                capsule->unitX = x;
                capsule->unitZ = z;
            }
            return;
        }
        if (days != 1) {
            Func5BA9B0(data);
            return;
        }
        {
            capsule->unk_0x9 = 2;
            SvPlayerData* players = &GetGardenData()->players;
            const u32 index = GetCapsuleIndex(data);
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
            Func5BA9B0(data);
            return;
        }
        if (capsule->unk_0x9 == 2) {
            return;
        }
        goto host;
    }
    case 2:
        if (days != 0) {
            Func5BA9B0(data);
        }
        return;
    case 3:
    case 4:
    case 5:
    host: {
        if (!netgame::IsHost()) {
            return;
        }
        SvPlayer* player = g_PlayerWork.own.pPlayer;
        SvTimeCapsuleList* capsules = &GetGardenPlus()->data.npcData.unk_0x1744C;
        const bool isFound = Func5BA798(data, &x, &z);
        if (player == NULL ||
            Func318ED4(capsules, &capsule->npc, player) != data) {
            return;
        }
        if (!isFound) {
            const u32 index = GetCapsuleIndex(data);
            for (s32 i = 0; i < 10; i++) {
                const SvMail* letter = Func71E994(player->letters, i);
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
        if (!Func5BA264(data, &x, &z)) {
            return;
        }
        capsule->unitX = x;
        capsule->unitZ = z;
        if (Func118CB4(GetGardenPlus()->data.npcData.npcs, &capsule->npc) >= 0) {
            if (capsule->unk_0x9 == 3) {
                capsule->unk_0x9 = 4;
            }
            return;
        }
        // the villager has moved away: a letter of the capsule goes to its owner
        s32 owner;
        for (owner = 0; owner < 4; owner++) {
            if (&capsules->capsules[owner][0] == data || &capsules->capsules[owner][1] == data) {
                break;
            }
        }
        if (owner >= 4) {
            Func5BAB68(data);
            return;
        }
        SvPlayer* ownerPlayer = Func302030(&GetGardenPlus()->data.players, static_cast<u8>(owner));
        if (ownerPlayer == NULL) {
            Func5BAB68(data);
            return;
        }
        SvMail mail;
        sead::FixedSafeString<32> name("_%s_Q03");
        name.format(name.getCString(), AcNpcNml::TalkRcpt::s_PersonalityCodes[Func2FE510(&capsule->npc)]);
        SvFgName paper = Func30DE0C(Func2FE510(&capsule->npc));
        const s32 label = Func2FF638(2) + 1;
        Func30DFEC(&mail, name.getCString(), label, &capsule->npc, &ownerPlayer->playerInfo, &paper, NULL);
        if (mail.Func2FF418(1, 1, NULL)) {
            capsule->unk_0x9 = 6;
        }
        return;
    }
    case 9:
    case 10:
        Func5BAB68(data);
        return;
    }
}

// 0x005BB450 (name is ours)
void Func5BB450(svqst::TimeCapsule* data)
{
    if (data->unk_0x9 == 4) {
        data->unk_0x9 = 5;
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
DECOMP_ALWAYS_INLINE s32 GetHistoryValueB9(const SvNpcHomeHistory* history)
{
    return history != NULL ? static_cast<s32>(history->unk_0xB9_1) : 0;
}

// the record starts with the player (unk_0x0); the original passes it also for a NULL record
DECOMP_ALWAYS_INLINE const SvPersonalId* GetHistoryPlayer(const SvNpcHomeHistory* history)
{
    return reinterpret_cast<const SvPersonalId*>(history);
}

// the photo of a villager (NAME_PIC_OF_CYRANO + the villager id) with the chance value * 4 in 10000
DECOMP_ALWAYS_INLINE bool IsPictureChance(s32 value)
{
    return static_cast<s32>(Func2FF638(10000)) < value * 4;
}

// the furniture, walls and carpets of the rarest town group, the featured furniture, the wall furniture and the group 28
DECOMP_ALWAYS_INLINE void AddRareInteriorItems(SvFgNameSet* set)
{
    set->AddInteriorOfPick(SvFgNameSet::PICK_RANK_3, false, true, true, true);
    SetupFgNameSet(set, item::GROUP_FEATURED_FURNITURE);
    Func2FC32C(set);
    SetupFgNameSet(set, item::GROUP_UNKNOWN_28);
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
                Func302F80(&set, &picture);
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
        Func2FC32C(&set);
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
                Func302F80(&set, &picture);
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
        Func302A90(&set, SvFgNameSet::PICK_RANK_0);
        break;
    case 10:
        AddTownFurniture(&set, 1, SvFgNameSet::PICK_RANK_1);
        AddTownFurniture(&set, 2, SvFgNameSet::PICK_RANK_1);
        AddTownFurniture(&set, 1, SvFgNameSet::PICK_RANK_2);
        AddTownFurniture(&set, 2, SvFgNameSet::PICK_RANK_2);
        break;
    case 11:
        set.AddFurnitureOfType(0);
        set.AddFurnitureOfType(1);
        set.AddFurnitureOfType(2);
        set.AddFurnitureOfType(3);
        set.AddFurnitureOfType(4);
        Func302A90(&set, SvFgNameSet::PICK_RANK_0);
        break;
    case 12:
        SetupFgNameSet(&set, item::GROUP_WALL_FURNITURE);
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
            RemoveFgName(&set, &excluded);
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
                RemoveFgName(&set, &list[i]);
            }
        }
    }
    return PickFgName(&set);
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
u8* Func5B7B28(SvNpcDataUnk1767A* data)
{
    return data->unk_0xF50;
}

// 0x005B7F10 (name is ours)
void Func5B7F10(SvNpc* npcs, u32 player, u16 year)
{
    SvNpcData::FromNpcs(npcs)->unk_0x196F6[player] = year;
}

// 0x005B8184 (name is ours)
void Func5B8184(SvNpc* npc, s32 days)
{
    if (days < 0) {
        days = 1;
    }
    const s32 value = npc->status.unk_0x1_3 + days;
    if (value < 7) {
        npc->status.unk_0x1_3 = value;
    } else {
        npc->status.unk_0x1_3 = 7;
    }
}

namespace {
// the room item slot of the villager changed (g_UnknownAD655C, one bit per slot)
DECOMP_ALWAYS_INLINE void MarkNpcRoomItemChanged(s32 villager, s32 index)
{
    if (static_cast<u32>(villager) < 10) {
        g_UnknownAD655C[villager] |= 1 << index;
    }
}

// the item of the room slot is replaced by item; the old one goes to the list unk_0x8D6
DECOMP_ALWAYS_INLINE void ReplaceNpcRoomItem(SvNpc* npc, s32 index, const SvFgName* item, s32 isSend, s32 villager)
{
    SvFgName old = Func310880(npc, index);
    Func11262C(npc, &old);
    Func112D48(npc, index, item, isSend);
    MarkNpcRoomItemChanged(villager, index);
}
} // namespace

// 0x005B81BC (name is ours)
void PlaceItemInNpcRoom(SvNpc* npc, const SvFgName* item, s32 isSend)
{
    if (item->IsEmpty() || !Func30B658(item) || !Func76BFD8(item)) {
        return;
    }
    const s32 villager = Func118CB4(GetGardenPlus()->data.npcData.npcs, &npc->npc);
    const u32 kind = Func3054B8(item);
    if (kind >= 3) {
        return;
    }
    SvFgName current;

    if (Func303BD4(item)) {
        // the two slots 10 and 11
        const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc->npc.villagerId);
        bool isFirst = false;
        bool isKept;
        if (kind != 0) {
            current = SvFgName(npc->furniture[15]);
            isKept = Func112798(entry);
        } else {
            current = SvFgName(npc->furniture[14]);
            isKept = Func1127A6(entry);
            isFirst = true;
        }
        if (Func2FE704(&current, item)) {
            return;
        }
        if (isKept) {
            if (current.IsEmpty()) {
                return;
            }
            if (!IsFurnitureOfType(&current, GetFurnitureType(item))) {
                return;
            }
        }
        const s32 index = isFirst ? 10 : 11;
        Func112D48(npc, index, item, isSend);
        MarkNpcRoomItemChanged(villager, index);
        if (current.PrepareForInventory()) {
            Func11262C(npc, &current);
        }
        Func113CBC(npc, item);
        return;
    }

    const u32 type = GetFurnitureType(item);
    const s8* range = s_NpcRoomItemRanges[kind][npc->roomLayout >= 49 ? 1 : 0];
    const s32 start = range[0];
    const s32 end = range[1];
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc->npc.villagerId);

    // a random slot with furniture of the same type
    {
        s32 found = -1;
        u32 num = 0;
        bool isInRoom = false;
        bool isSkipped = false;
        for (s32 i = start; i < end; i++) {
            current = Func310880(npc, i);
            const bool isSame = Func2FE704(&current, item);
            if (!isInRoom) {
                isInRoom = isSame;
            }
            if (Func310588(entry, i) && !current.IsEmpty() && IsFurnitureOfType(&current, type)) {
                if (isSame) {
                    if (type == 0 || type == 1 || type == 2 || type == 3 || type == 4) {
                        return;
                    }
                    isSkipped = true;
                    break;
                }
                num++;
                if (math::GetRandomF32(static_cast<f32>(num)) < 1.0f) {
                    found = i;
                }
            }
        }
        if (!isSkipped && found >= 0) {
            ReplaceNpcRoomItem(npc, found, item, isSend, villager);
            Func113CBC(npc, item);
            return;
        }

        // a random empty slot
        found = -1;
        num = 0;
        for (s32 i = start; i < end; i++) {
            if (!Func310588(entry, i)) {
                SvFgName slot = Func310880(npc, i);
                if (slot.IsEmpty()) {
                    num++;
                    if (math::GetRandomF32(static_cast<f32>(num)) < 1.0f) {
                        found = i;
                    }
                }
            }
        }
        if (found >= 0) {
            SetNpcFurnitureA(npc, found, item);
            MarkNpcRoomItemChanged(villager, found);
            Func113CBC(npc, item);
            return;
        }
        if (isInRoom) {
            return;
        }
    }

    // a random free slot with furniture of the same type
    {
        s32 found = -1;
        u32 num = 0;
        for (s32 i = start; i < end; i++) {
            if (!Func310588(entry, i)) {
                current = Func310880(npc, i);
                if (IsFurnitureOfType(&current, type)) {
                    num++;
                    if (math::GetRandomF32(static_cast<f32>(num)) < 1.0f) {
                        found = i;
                    }
                }
            }
        }
        if (found >= 0) {
            ReplaceNpcRoomItem(npc, found, item, isSend, villager);
            Func113CBC(npc, item);
            return;
        }
    }

    // the items of the slots that came from the former homes of the villager (unk_0x82[0])
    BitSet32 free(10, ((1 << (end - start)) - 1) << start);
    SvFgName homeItems[5];
    s32 homeItemNum = 0;
    for (u32 h = 0; h < 16; h++) {
        SvNpcHomeHistory* home = GetNpcHomeHistory(npc, h);
        if (home == NULL || !home->unk_0x0.IsValid()) {
            continue;
        }
        SvFgName homeItem(home->unk_0x82[0]);
        if (homeItem.IsEmpty()) {
            continue;
        }
        for (s32 i = start; i < end; i++) {
            SvFgName slot = Func310880(npc, i);
            if (!Func2FE704(&homeItem, &slot)) {
                continue;
            }
            if (free.Test(i)) {
                homeItems[homeItemNum] = homeItem;
                homeItemNum++;
                free.Remove(i);
            } else {
                for (s32 k = 0; k < homeItemNum; k++) {
                    if (Func2FE704(&homeItem, &homeItems[k])) {
                        // (the original takes the home history of the index k of homeItems and drops the result)
                        SvNpcHomeHistory* other = GetNpcHomeHistory(npc, k);
                        if (other != NULL && other->unk_0x0.IsValid() && time::SvTimeIsValid(&other->unk_0xD6)) {
                            Func2FB6DC(time::SvTimeToParameters(&home->unk_0xD6),
                                       time::SvTimeToParameters(&other->unk_0xD6));
                        }
                        break;
                    }
                }
            }
        }
    }
    for (s32 i = start; i < end; i++) {
        if (Func310588(entry, i)) {
            free.Remove(i);
        }
    }
    if (free.count > 0) {
        const s32 index = free.PickRandom();
        ReplaceNpcRoomItem(npc, index, item, isSend, villager);
        Func113CBC(npc, item);
        return;
    }

    // the oldest of them (the home history of the index of homeItems; no time counts as the oldest)
    nn::fnd::DateTimeParameters oldest = time::MakeDate(2150, 12, 31, 0, 0, 0);
    s32 oldestIndex = -1;
    for (s32 k = 0; k < homeItemNum; k++) {
        SvNpcHomeHistory* home = GetNpcHomeHistory(npc, k);
        if (home == NULL || !home->unk_0x0.IsValid()) {
            continue;
        }
        if (!time::SvTimeIsValid(&home->unk_0xD6)) {
            oldestIndex = k;
        } else if (Func2FB6DC(oldest, time::SvTimeToParameters(&home->unk_0xD6))) {
            oldestIndex = k;
            oldest = time::SvTimeToParameters(&home->unk_0xD6);
        }
    }
    if (oldestIndex < 0) {
        return;
    }
    SvFgName target(homeItems[oldestIndex]);
    s32 found = -1;
    u32 num = 0;
    for (s32 i = start; i < end; i++) {
        if (!Func310588(entry, i)) {
            current = Func310880(npc, i);
            if (Func2FE704(&current, &target)) {
                num++;
                if (math::GetRandomF32(static_cast<f32>(num)) < 1.0f) {
                    found = i;
                }
            }
        }
    }
    if (found >= 0) {
        ReplaceNpcRoomItem(npc, found, item, isSend, villager);
        Func113CBC(npc, item);
    }
}

// 0x005B8C58 (name is ours)
void Func5B8C58(SvNpc* npc)
{
    npc->status.movingToAnotherTown = 1;
}

// 0x005B8C70 (name is ours)
void Func5B8C70(SvNpc* npc)
{
    npc->status.unk_0x1_1 = 0;
}

// 0x005B8C88 (name is ours)
void Func5B8C88(SvNpc* npc, bool isSet)
{
    npc->status.unk_0x1_7 = isSet ? 1 : 0;
}

// 0x005B8CA8 (name is ours)
void Func5B8CA8(SvNpc* npc)
{
    npc->status.unk_0x2_2 = 1;
}

// 0x005B8CC0 (name is ours)
void Func5B8CC0(SvNpc* npc, u16 year)
{
    npc->unk_0x2490 = year;
}

// 0x005B8CCC (name is ours)
void Func5B8CCC(SvNpc* npc)
{
    npc->status.unk_0x0_3 = 0;
}

// 0x005B8CE4 (name is ours)
void Func5B8CE4(SvNpc* npc, s32 value)
{
    if (!Func302050(&npc->npc)) {
        return;
    }
    if (!netgame::IsHost()) {
        return;
    }
    if (!netgame::IsStageControl()) {
        return;
    }
    if (npc->status.isBoxed) {
        return;
    }

    // at half of the times one of the songs of the list unk_0x8C6 (at random) becomes the song of the villager
    SvFgName* song = &npc->song;
    SvFgName old(*song);
    SvFgName newSong;
    if (math::GetRandomF32(100.0f) < 50.0f) {
        SvFgName chosen(SvFgName::s_Empty);
        u32 num = 0;
        for (s32 i = 0; i < 4; i++) {
            SvFgName* got = Func113D14(npc, i);
            if (got->IsUsual() && !Func2FE704(got, &old) && got->GetKind() == item::KIND_MUSIC) {
                num++;
                if (!(math::GetRandomF32(num * 100.0f) > 100.0f)) {
                    chosen = *got;
                }
            }
        }
        newSong = chosen;
        if (!newSong.IsEmpty()) {
            *song = newSong;
            Func113CBC(npc, &newSong);
            Func11262C(npc, &old);
            if (value != 0) {
                SendNpcItemPacket(npc, &newSong, -1);
            }
        }
    }

    // the furniture of the list unk_0x8C6 in three groups (ARMCC calls the implicit constructor of the arrays, a Thumb
    // copy at 0x0010C654 that builds the four SvFgName with __aeabi_vec_ctor_nocookie_nodtor; GCC inlines it, so the
    // copy has no counterpart here)
    sead::CheckedArray<SvFgName, 4> slotItems;
    sead::CheckedArray<SvFgName, 4> slotRoomItems;
    sead::CheckedArray<SvFgName, 4> roomItems;
    u32 slotItemNum = 0;
    u32 slotRoomItemNum = 0;
    u32 roomItemNum = 0;
    for (s32 i = 0; i < 4; i++) {
        SvFgName* got = Func113D14(npc, i);
        if (got == NULL || !Func30B658(got) || !Func1126A0(got)) {
            continue;
        }
        if (Func31B2A0(got) && Func3054B8(got) == 0) {
            if (Func76BFD8(got)) {
                slotRoomItems[slotRoomItemNum++] = *got;
            } else {
                slotItems[slotItemNum++] = *got;
            }
        } else if (Func76BFD8(got)) {
            roomItems[roomItemNum++] = *got;
        }
    }

    // the first two groups may go into one of the four slots 12..15 (Func31082C)
    const s32 villager = Func118CB4(GetGardenPlus()->data.npcData.npcs, &npc->npc);
    for (s32 pass = 0; pass < 2; pass++) {
        SvFgName* items;
        s32 num;
        if (pass == 0) {
            items = &slotItems[0];
            num = slotItemNum;
        } else {
            items = &slotRoomItems[0];
            num = slotRoomItemNum;
        }
        for (s32 i = 0; i < num; i++) {
            SvFgName* entry = &items[i];
            SvFgName item(*entry);
            BitSet32 places;
            places.Init(4, false);
            for (s32 j = 0; j < 4; j++) {
                SvFgName slot = Func31082C(npc, j);
                if (!Func2FE704(&slot, &item)) {
                    // (the original adds the index of the item, not the one of the slot)
                    places.Add(i);
                }
            }
            s32 index;
            if (places.count - 4 == 0) {
                index = FindNpcFreeSlot(npc);
                if (index < 0) {
                    index = Func2FF638(4);
                    if (index < 0) {
                        continue;
                    }
                }
            } else {
                if (!(math::GetRandomF32(static_cast<f32>(places.count - 4 + 1)) < 1.0f)) {
                    continue;
                }
                index = FindNpcFreeSlot(npc);
                if (index < 0) {
                    index = places.PickRandom();
                    if (index < 0) {
                        continue;
                    }
                }
            }
            old = Func31082C(npc, index);
            Func112D48(npc, index + 12, &item, value);
            *entry = SvFgName::s_Empty;
            Func11262C(npc, &old);
            if (static_cast<u32>(villager) < 10 && static_cast<u32>(index + 12) < 16) {
                g_UnknownAD655C[villager] |= 1 << (index + 12);
            }
            Func113CBC(npc, &item);
        }
    }

    // the room items (the second group again, then the third)
    for (u32 i = 0; i < slotRoomItemNum; i++) {
        PlaceItemInNpcRoom(npc, &slotRoomItems[i], value);
    }
    for (u32 i = 0; i < roomItemNum; i++) {
        PlaceItemInNpcRoom(npc, &roomItems[i], value);
    }

    // the rest of the list unk_0x8C6 goes to the list unk_0x8D6
    for (s32 i = 0; i < 4; i++) {
        SvFgName* got = &npc->unk_0x8C6[i];
        if (!got->IsEmpty()) {
            Func11262C(npc, got);
            *got = SvFgName::s_Empty;
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// the replies of the villagers to the letters of the players

namespace {

// the reply with its present goes to the player (the villager learns it with Func112FB0; true: sent)
DECOMP_ALWAYS_INLINE bool SendLetterReply(SvMail* mail, const SvFgName& present, SvNpc* npc, SvPlayer* player,
                                          SvPersonalId* id)
{
    if (!present.IsEmpty()) {
        mail->Func769154(present, 1);
    }
    Func112FB0(npc, 2, player, 0);
    return Func30D88C(npc, mail, id, 2, 1, NULL);
}

// the names of a copy of the item and of the other one are the same (Func2FE704)
DECOMP_ALWAYS_INLINE bool IsSameItemName(SvFgName item, const SvFgName* other)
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
                RemoveFgName(&set, &item);
                present = PickFgName(&set);
            }
        } else if (GetItemEatKind(&item)) {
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
        } else if (Func30B658(&item)) {
            if (item::GetParamItemEntry(item) == NULL) {
                label = 7;
            } else if (Func303BD4(&item)) {
                label = 20;
            } else if (HasNpcItem(npc, &item)) {
                label = 7;
            } else {
                label = Func2FF638(3) + 4;
                if (label != 6) {
                    SvFgNameSet set;
                    set.AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_BY_SHARE, false);
                    RemoveFgName(&set, &item);
                    present = PickFgName(&set);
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
        } else if (Func30BB68(&item)) {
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
// the camper of the campsite (SvNpcData::unk_0x1767A)


// 0x005B7CA4 (name is ours)
void Func5B7CA4(SvNpc* npcs, s32 days)
{
    if (!IsStructurePlaced(STRUCTURE_CAMPSITE) && !IsStructurePlaced(STRUCTURE_CAMPERS_TENT)) {
        return;
    }
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    SvNpcDataUnk1767A* camper = &data->unk_0x1767A;
    // (the days without a camper, 0..5)
    s8* daysWithout = &data->unk_0x1976A;
    if (Func302050(&camper->unk_0x0)) {
        if (Func11926C(npcs)) {
            return;
        }
        if (*daysWithout < 1 && days >= 0) {
            const s32 value = *daysWithout + days;
            if (value < 1) {
                *daysWithout = value;
                return;
            }
            ClearNpcDataUnk1767A(camper);
            const s32 old = *daysWithout;
            *daysWithout = 0;
            days -= 1 - old;
            data->unk_0x172F4_2 = 2;
        } else {
            ClearNpcDataUnk1767A(camper);
        }
    }
    if (days > 0) {
        const s32 value = *daysWithout + days;
        *daysWithout = value >= 5 ? 5 : value;
    }
    if (IsEventTodayOrTomorrow()) {
        return;
    }
    if (Func302050(&camper->unk_0x0)) {
        return;
    }
    f32 chance;
    if (data->unk_0x172F4_2 == 1) {
        chance = 100.0f;
    } else {
        chance = (*daysWithout - 1) * 5.0f;
    }
    if (!(math::GetRandomF32(100.0f) < chance)) {
        return;
    }
    const UnknownA8449C* table = &g_UnknownA8449C;
    u16 pick = 0xFFFF;
    u32 count = 0;
    for (const UnknownA8449CEntry* const* it = table->list; it != table->list + 399; it++) {
        const u16 id = (*it)->id;
        if (static_cast<u32>(FindVillagerIndexById(id, npcs, 10)) < 10) {
            continue;
        }
        if (IsVillagerBitSet(id, data->unk_0x19700)) {
            continue;
        }
        if (event::g_UnknownA84AEC.entries[id][0x1C] & 15) {
            continue;
        }
        count++;
        if (math::GetRandomF32(static_cast<f32>(count)) < 1.0f) {
            pick = id;
        }
    }
    if (pick != 0xFFFF) {
        Func10C888(camper, pick);
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// the villagers who move in and out

// 0x005B7F24 (name is ours)
bool Func5B7F24(SvNpc* npcs, s32 days)
{
    if (days <= 0) {
        days = 1;
    }
    UpdateMovedInVillagers(npcs, days);
    Func10F134(npcs, days);
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    const bool isDecember23 = now->month == 12 && now->day == 23;
    if (RemoveMovingOutVillager(npcs)) {
        if (!isDecember23) {
            Func10CB0C(npcs, days, false);
        }
        Func10D754(npcs, days);
        return true;
    }
    SvNpcData* data = SvNpcData::FromNpcs(npcs);
    // (SvNpcData::unk_0x19764: a counter)
    s8* counter = &data->unk_0x19764;
    bool result = false;
    if (!isDecember23) {
        bool flag = false;
        const s32 num = Func118C8C(npcs);
        if (num < 8) {
            s32 i;
            for (i = 0; i < 10; i++) {
                SvNpc* npc = &npcs[i];
                if (Func302050(&npc->npc) && npc->status.hasMoved) {
                    break;
                }
            }
            if (i == 10) {
                flag = true;
            }
        } else if (num == 8) {
            if (math::GetRandomF32(100.0f) < *counter * 12.5f) {
                flag = true;
            }
        }
        result = Func10CB0C(npcs, days, flag);
    }
    const s32 state = Func10D754(npcs, days);
    if (state != 0) {
        return state == 2;
    }
    Func30916C(npcs);
    if (static_cast<u32>(static_cast<s8>(data->unk_0x19766)) < 10) {
        return result;
    }
    SvPlayer* player = netgame::Func3038EC(0);
    if (player == NULL || !player->playerFlags.unk_0x5_2) {
        return result;
    }
    const u32 count = *counter;
    const s32 num = Func118C8C(npcs);
    f32 chance;
    if (num == 10) {
        chance = count * 12.5f;
    } else if (num == 9) {
        if (count >= 12) {
            goto remove;
        }
        chance = count * 100.0f * (1.0f / 12.0f);
    } else {
        return result;
    }
    if (!(math::GetRandomF32(100.0f) < chance)) {
        return result;
    }
remove:
    Func110448(npcs);
    *counter = 0;
    return true;
}
