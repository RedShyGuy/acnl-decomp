#include "Other/dHelpers31.h"
#include "Bs/dBsFtrMgrExtern.h"

#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsSvDemo.h"
#include "Item/item_Api.h"
#include "Npc/dNpcFeeling.h"
#include "Other/dMailLoadAdapt.h"
#include "Sv/dSvMail.h"
#include "sead/seadIDelegate1.h"
#include "script/dPhrase.h"
#include "script/dMailPhrase.h"
#include "Sound/sound_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPersonalId.h"
#include "event/event_Extern.h"
#include "Other/dHelpers2F.h"
#include "sead/seadCheckedArray.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvPlayerActivity.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "event/dEventBase.h"
#include "event/event_Api.h"
#include "netgame/dGameFunctions.h"
#include "netgame/netgame_Api.h"
#include "netgame/dPacketId.h"
#include "field/field_Extern.h"
#include "ftr/dRemakeTexLoader.h"
#include "Bank/bank_Extern.h"
#include "Sv/dSvMyDesign.h"
#include "script/dNumberFormat.h"
#include "script/dWordNumDigit.h"
#include "Other/dAddressBook.h"
#include "Sv/dSvTown.h"
#include "field/dFieldGrowth.h"
#include <cstring>
#include "Sv/dSvInsectConventionExtern.h"
#include "Bs/dBsGrowUpExtern.h"
#include "script/dScriptExtern.h"
#include "Npc/dNpcLetterPaper.h"
#include "Ac/dAcNpcNml_TalkRcpt.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Npc/dNpcVillager.h"
#include "Other/dHelpers30.h"
#include "Sv/dSvNpcDay.h"
#include "Sv/dSvNpcMove.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "time/time_Api.h"
#include "Sv/dSvNpcMove.h"
#include "Npc/dNpcVillager.h"
#include "math/dRandom.h"
#include "stage/stage_Extern.h"
#include "Npc/dNpcId.h"
#include "time/time_Extern.h"
#include "Other/dHelpers30.h"

// 0x00A83B90
UnknownA83B90 g_UnknownA83B90;

namespace {
// (inline) the kinds of unk_0x16 (unk_0x8) the bit 2 of unk_0x24 belongs to: 14 with unk_0x9 below 2, 16 with unk_0x9
// below 3 (15 and 17 pass the first tests, but not the last)
DECOMP_ALWAYS_INLINE bool IsKind14Or16(const SvNpcDataUnk173A4* data, u8 kind, bool is14)
{
    if (kind >= 33) {
        return false;
    }
    if (kind == 14 || kind == 15) {
        if (data->unk_0x16.unk_0x9 >= 2) {
            return false;
        }
        if (kind == 14) {
            return is14;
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
} // namespace

// 0x0030B260 (name is ours)
void ClearNpcDataUnk173F0(SvNpcDataUnk173F0* data)
{
    netgame::ClearPlayerId(&data->unk_0x0);
    Func30836C(&data->unk_0x16);
    data->unk_0x46.unk_0x8 = 33;
    time::SvTimeClear(&data->unk_0x46.time);
    data->unk_0x46.unk_0x9 = 0xFF;
    data->unk_0x46.unk_0xA = 9;
    for (s32 i = 0; i < 3; i++) {
        if (static_cast<u8>(i) < 3) {
            data->unk_0x56[static_cast<u8>(i)] = 0xFF;
        }
    }
    data->unk_0x5A[0] = 0;
    data->unk_0x59 = 0;
    data->unk_0x5A[1] = 0;
    data->unk_0x52 = SvFgName::s_Empty;
}

// 0x0030B3B4 (name is ours)
void Func30B3B4(SvNpcDataUnk173A4* data)
{
    if (!IsKind14Or16(data, data->unk_0x16.unk_0x8, true)) {
        return;
    }
    if (Func75863C(data, time::GetCurrentDate(), 0)) {
        Func30B944(data, 0);
        return;
    }
    data->unk_0x24 |= 4;
}

// 0x0030B458 (name is ours)
void Func30B458(u32 value)
{
    Func51EE80(&g_UnknownA83B90, value);
}

// 0x0030B4E8 (name is ours)
void Func30B4E8(SvNpcDataUnk173A4* data)
{
    if (!IsKind14Or16(data, data->unk_0x16.unk_0x8, false)) {
        return;
    }
    data->unk_0x24 &= ~4;
}

// 0x0030B658 (name is ours)
bool Func30B658(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL) {
        return false;
    }
    return Func749394(entry);
}

// 0x0030B678 (name is ours)
u32 GetFurnitureType(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry != NULL && Func749394(entry)) {
        u32 type = item::GetParamItemEntry(*item)->type & 0xF;
        if (type >= 14) {
            type = 0;
        }
        return type;
    }
    return 13;
}

// 0x0030B6BC (name is ours)
u16 GetFgNameId(const SvFgName* name)
{
    return name->id & 0x7FFF;
}

// 0x0030B8DC (name is ours)
void ClearNpcDataUnk173A4(SvNpcDataUnk173A4* data)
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

// 0x0030B92C (name is ours)
bool IsNpcDataUnk173A4Bit(const SvNpcDataUnk173A4* data, u32 bit)
{
    if (bit < 8) {
        return (data->unk_0x24 >> bit) & 1;
    }
    return false;
}

// 0x0030B944 (name is ours)
void Func30B944(SvNpcDataUnk173A4* data, s32 value)
{
    if (value != 0) {
        if (value == 1) {
            data->unk_0x24 |= 4;
        } else {
            const SvPlayerId* player = &data->unk_0x0;
            SvAddActivityOf(15, player, 1);
            SvPlayer* found = GetGardenData()->players.Find(player);
            if (found != NULL) {
                Func24BE64(&found->badges, 22, 1);
            }
            data->unk_0x24 &= ~8;
        }
    }
    NpcNmlRecord* record = Func2FE4A0(data->unk_0x16.villager);
    if (record != NULL) {
        if (data->unk_0x16.unk_0x8 == 16) {
            record->unk_0x44 &= ~4;
        } else if (data->unk_0x16.unk_0x8 == 14) {
            record->unk_0x44 &= ~2;
        }
    }
    data->unk_0x16.unk_0x9 = 3;
}

// 0x0030BA74 (name is ours)
u8 Func30BA74()
{
    if (netgame::GetNetgameType() != netgame::TYPE_DREAM) {
        for (event::EventBase* event = event::s_pActiveEvents; event != NULL; event = event->m_pNext) {
            if ((event->m_Info.kind & 3) == 1) {
                return event->m_Info.id;
            }
        }
    }
    return event::EVENT_ID_NONE;
}

// 0x0030BB68 (name is ours)
bool Func30BB68(const SvFgName* item)
{
    const item::OutfitParam* param = item::GetOutfitParam(item);
    if (param == NULL) {
        return false;
    }
    if (param->part >= item::CLOTHES_PART_NUM) {
        return false;
    }
    return param->part == item::CLOTHES_PART_TOOL;
}

// the villagers whose birthday is today (src/Sv/dSvNpcSickness.cpp)
extern sead::CheckedArray<s32, 2> g_BirthdayVillagers;

// 0x0030BF44 (name is ours)
s32 GetBirthdayVillager(s32 index)
{
    if (index == 0) {
        return g_BirthdayVillagers[0];
    }
    if (index == 1) {
        return g_BirthdayVillagers[1];
    }
    return -1;
}

// 0x0030F69C (name is ours)
void AssignTownId(SvTownId* town, const SvTownId* other)
{
    *town = *other;
}

// 0x0030F6DC (name is ours)
void event::Func30F6DC(SvDate* date, const nn::fnd::DateTimeParameters* from)
{
    date->year = from->year;
    date->month = from->month;
    date->day = from->day;
}

// 0x0030F6F8 (name is ours)
SvFgName GetNpcShirt(const SvNpc* npc)
{
    return npc->shirt;
}

namespace {
// the kind of the item (KIND_END without parameters; GetKind inline)
DECOMP_ALWAYS_INLINE u32 GetKindOf(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL || entry->kind >= item::KIND_END) {
        return item::KIND_END;
    }
    return entry->kind;
}
} // namespace

// 0x0030F704 (name is ours)
bool Func30F704(const SvFgName* item)
{
    if (GetKindOf(item) == item::KIND_MY_DESIGN_TEXTURE || GetKindOf(item) == item::KIND_MY_DESIGN_OBJECT) {
        return true;
    }
    return (item->id & 0x7FFF) == SvFgName::NAME_PATTERN;
}

// 0x0030F88C (name is ours)
s32 CountBits33(const u8* bits, u32 value)
{
    s32 count = 0;
    for (u32 i = 0; i < 33; i++) {
        u32 bit = i < 33 ? (bits[i >> 3] >> (i & 7)) & 1 : 0;
        if (bit == value) {
            count++;
        }
    }
    return count;
}

// 0x0030FA34 (name is ours)
bool IsPlayerBirthday(const SvPlayer* player, const nn::fnd::DateTimeParameters* date)
{
    if (!player->playerFlags.unk_0x5_3) {
        return false;
    }
    if (player->birthDay == 29 && player->birthMonth == 2 && !event::IsLeapYear(date->year)) {
        // the 29th of February counts as the 28th in other years
        return date->day == 28 && date->month == 2;
    }
    return player->birthMonth == date->month && player->birthDay == date->day;
}

// 0x0030FCCC (name is ours)
s32 Func30FCCC()
{
    for (s32 i = 0; i < 10; i++) {
        const NpcNmlRecord* record = i < 10 ? &g_NpcNmlRecords[i] : NULL;
        if (record != NULL && (record->unk_0x44 & 0x20)) {
            return i;
        }
    }
    return -1;
}

// 0x00311814 (name is ours)
const UnknownA8449CEntry* GetVillagerTableEntry(const UnknownA8449C* table, u32 id)
{
    if (table->entries == NULL || id >= 399) {
        return NULL;
    }
    return &table->entries[id];
}

// 0x00312604 (name is ours)
char16 (&GetNpcCatchphrase(SvNpc* npc))[11]
{
    return npc->catchphrase;
}

// 0x003128B0 (name is ours)
void SetNpcShirt(SvNpc* npc, const SvFgName* shirt)
{
    npc->shirt = *shirt;
}

// 0x0030C538 (name is ours)
void ResetNpcDataUnk173F0(SvNpcDataUnk173F0* data)
{
    ClearNpcDataUnk173F0(data);
    data->unk_0x59 = 0xFE;
    data->unk_0x46.unk_0x9 = 5;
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
            Func30836C(&entry->npc);
            entry->unitZ = -1;
            entry->unitX = -1;
            entry->days = 14;
        }
    }
    list->unk_0x200 = -1;
}

// 0x0030C5E4 (name is ours)
void Func30C5E4(SvNpcDataUnk1764E* data)
{
    data->unk_0x8 = 33;
    data->unk_0x9 = 1;
    data->villager = -1;
}

// 0x0030C75C (name is ours)
NpcNmlRecord* FindNpcNmlRecord(const SvNpc* npc)
{
    u32 index = Func1193E8(GetGardenData()->GetNpcData()->npcs, npc->npc.villagerId);
    if (index < 10) {
        return &g_NpcNmlRecords[index];
    }
    return NULL;
}

// 0x0030E8C4 (name is ours)
bool IsNpcNmlRecordBit(const NpcNmlRecord* record, u32 bit)
{
    if (bit >= 29) {
        return false;
    }
    return (reinterpret_cast<const u8*>(record)[bit >> 3] >> (bit & 7)) & 1;
}

// 0x0030E8E4 (name is ours)
void SetNpcNmlRecordFlag(NpcNmlRecord* record, u32 bit)
{
    record->unk_0x44 |= 1 << bit;
}

// 0x0030E8F8 (name is ours)
void ClearNpcNmlRecordFlag(NpcNmlRecord* record, u32 bit)
{
    record->unk_0x44 &= ~(1 << bit);
}

// the object of Func30CEDC (an empty object; its methods read the save data)
// 0x00958234
u8 g_Unknown958234;

// 0x0030CEDC (name is ours)
void* Func30CEDC()
{
    return &g_Unknown958234;
}

// 0x0030DC88 (name is ours)
void Func30DC88()
{
    Func51F95C(&g_UnknownA83B90);
}

// 0x0030E3B4 (name is ours)
u32 GetNpcGender(const SvNpcRef* npc)
{
    u8 personality = npc->villagerPersonality;
    if (personality >= 8 || personality <= 3) {
        return 0;
    }
    return personality <= 7 ? 1 : 2;
}

// 0x0030E3E0 (name is ours)
bool Func30E3E0(const SvNpc* npc)
{
    return npc->status.unk_0x1_1 == 2;
}

// 0x0030E498 (name is ours)
bool Func30E498(SvNpcDataUnk1764E* data)
{
    return Func309DC8(data) && data->unk_0x9 == 0;
}

// 0x0030E4C4 (name is ours)
bool Func30E4C4(SvNpcDataUnk1764E* data)
{
    return Func309DC8(data) && data->unk_0x9 < 2;
}

// 0x0030E838 (name is ours)
bool Func30E838(SvNpcDataUnk1764E* data)
{
    return Func309DC8(data) && data->unk_0x9 < 3;
}

// 0x0030DFEC (name is ours)
bool Func30DFEC(SvMail* mail, const char* file, s32 label, const void* npc, const SvPersonalId* player,
                const SvFgName* paper, sead::IDelegate1<script::Phrase*>* callback)
{
    MailLoadAdapt adapt;
    adapt.Begin();
    if (callback != NULL) {
        callback->invoke(adapt.GetPhrase());
    }
    mail->WriteFromPhrase(adapt.GetPhrase(), npc);
    adapt.LoadNpc(mail, file, label, npc, player, paper);
    adapt.End();
    return adapt.IsDone();
}

// 0x0030EBD0 (name is ours)
bool IsBit33(const u8* bits, u32 bit)
{
    if (bit >= 33) {
        return false;
    }
    return (bits[bit >> 3] >> (bit & 7)) & 1;
}

// 0x0030EBF0 (name is ours)
SvPlayer* Func30EBF0(SvPlayerData* players, const SvNpcRef* npc)
{
    if (!Func302050(npc)) {
        return NULL;
    }
    for (u32 i = 0; i < 4; i++) {
        SvPlayer* player = static_cast<u8>(i) < 4 ? &players->players[static_cast<u8>(i)] : NULL;
        if (player == NULL || !Func302050(npc)) {
            continue;
        }
        SvPlayerUnk8DFA* record = &player->unk_0x8DFA;
        if (!Func309DC8(record) || record->unk_0x9 == 3) {
            continue;
        }
        s32 index = Func118CB4(GetGardenPlus()->data.npcData.npcs, npc);
        if ((record->villager == index || record->unk_0xC == index) && record != NULL) {
            return player;
        }
    }
    return NULL;
}

// 0x0030ECC4 (name is ours)
void SetBit33(u8* bits, u32 bit)
{
    if (bit < 33) {
        bits[bit >> 3] |= 1 << (bit & 7);
    }
}

// 0x003102C4 (name is ours)
void ClearNpcTopics(bool isAll)
{
    for (s32 i = 0; i < 10; i++) {
        NpcNmlRecord* record = i < 10 ? &g_NpcNmlRecords[i] : NULL;
        if (!isAll && (record->unk_0x24 == 18 || Func5BE604(record->unk_0x24) == 11)) {
            continue;
        }
        (i < 10 ? &g_NpcNmlRecords[i] : NULL)->unk_0x24 = 33;
    }
}

// a date of the villager manager of the game (0x00A83B90 +0x7E8)
// 0x00A84378
nn::fnd::DateTimeParameters g_UnknownA84378;

// 0x0031055C (name is ours)
void Func31055C()
{
    g_UnknownA84378 = *time::GetCurrentDate();
}

// 0x003107F4 (name is ours)
bool Func3107F4(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL) {
        return true;
    }
    return Func749288(entry);
}

// 0x00310814 (name is ours)
SvFgName GetNpcFurniture14(const SvNpc* npc)
{
    return npc->furniture[14];
}

// 0x00310820 (name is ours)
SvFgName GetNpcFurniture15(const SvNpc* npc)
{
    return npc->furniture[15];
}

// 0x003111FC (name is ours)
bool Func3111FC(const SvNpc* npc)
{
    return npc->status.unk_0x1_1 != 0;
}

// 0x00311C40 (name is ours)
const SvPersonalId* Func311C40(const SvMail* mail)
{
    u8 kind = mail->sender.kind;
    if (kind == 1 || kind == 3 || kind == 6) {
        return &mail->sender.id;
    }
    return NULL;
}

// 0x00311C60
SvMailMelody& SvMailMelody::operator=(const SvMailMelody& other)
{
    data[0] = other.data[0];
    data[1] = other.data[1];
    return *this;
}

// 0x00312114 (name is ours)
void SetNpcFurniture15(SvNpc* npc, const SvFgName* item)
{
    npc->furniture[15] = *item;
}

// 0x00312120 (name is ours)
void SetNpcFurniture14(SvNpc* npc, const SvFgName* item)
{
    npc->furniture[14] = *item;
}

// 0x003121E8 (name is ours)
void Func3121E8(ItemBytes* out, u8 a, const SvFgName* item, u8 b)
{
    out->id = GetFgNameId(item);
    out->a = a;
    out->b = b;
}

// 0x00312210 (name is ours)
void SendNpcPacket17(netgame::PlayerNo target, const u32* value)
{
    if (!netgame::IsMultiPlayer()) {
        return;
    }
#pragma pack(push, 1)
    struct Packet {
        u8 kind;
        u32 value;
    };
#pragma pack(pop)
    Packet packet;
    // (NpcPacketKind 17, not named yet)
    packet.kind = 17;
    packet.value = *value;
    netgame::EnqueuePacket(netgame::PACKET_UNKNOWN_65, target, &packet, sizeof(packet));
}

// 0x00312848 (name is ours)
void Func312848(nn::fnd::DateTimeParameters* date, s32 days, s32 hours, s32 minutes, s32 seconds)
{
    time::Func30A5AC(date, days, hours, minutes, seconds);
}

// 0x0031285C (name is ours)
SvTime Func31285C(const nn::fnd::DateTimeParameters* date)
{
    SvTime time;
    time::SvTimeSet(&time, *date);
    return time;
}

// 0x00312870 (name is ours)
void Func312870(SvNpc* npc)
{
    npc->status.unk_0x1_0 = 1;
}

// 0x00312CD4 (name is ours)
void script::WordNumDigit::Func312CD4(s32 value, u32 a, u32 b, u32 c)
{
    NumberFormat format;
    format.Format(this, value, a, b, c);
    m_Value = value;
    m_Kind = 0;
}

// 0x003140E4 (name is ours)
void time::Func3140E4(nn::fnd::DateTimeParameters* date)
{
    time::Func30A5AC(date, -date->dayOfWeek, 0, 0, 0);
}

// 0x00314104 (name is ours)
bool event::Func314104(nn::fnd::DateTimeParameters date, nn::fnd::DateTimeParameters other)
{
    return date.year == other.year && date.month == other.month && date.day == other.day;
}

// 0x00314A50 (name is ours)
bool Func314A50(void* object)
{
    (void)object;
    if (GetGardenPlus()->data.townData.nextPwpToBuild.unk_0x2 == 0) {
        return false;
    }
    return !GetGardenPlus()->data.townData.nextPwpToBuild.IsState4();
}

namespace {
// the value of each structure below STRUCTURE_EMPTY_SPACE (Func314A90; it lies behind s_Func3149CCValues of dAddressBook)
// 0x0088D62E
const s8 s_Func314A90Values[STRUCTURE_EMPTY_SPACE] = {
    1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 5, 5, 0,
    -35, -35, -35, -35, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    0, 1, 1, 1, -5, 0, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2,
    2, 2, 2, 2, 1, 0, 3, 1, 1, 1, 1, 2, 1, 1, 2, 1,
    1, 1, 1, 0, 1, 1, 1, 0, 0, 1, 2, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 0, 1, 2, 1, 1, 2,
    1, 1, 1, 1, 1, 1, 0, 0, 0, 1, -1, -1,
};
} // namespace

// 0x00314A90 (name is ours)
s8 Func314A90(u8 structure)
{
    if (structure < STRUCTURE_EMPTY_SPACE) {
        return s_Func314A90Values[structure];
    }
    return 0;
}

namespace {
// the trees of the five native fruits (SvTownDayInfo::townFruit by its index)
const u32 TOWN_FRUIT_NUM = 5;
// 0x0095CFE8 (name is ours)
const u16 s_TownFruitTrees[TOWN_FRUIT_NUM] = {
    SvFgName::NAME_APPLE_TREE, SvFgName::NAME_ORANGE_TREE, SvFgName::NAME_PEAR_TREE, SvFgName::NAME_PEACHES_TREE,
    SvFgName::NAME_CHERRY_TREE,
};
} // namespace

// 0x00314AA8 (name is ours)
u16 SvTownDayInfo::GetTownFruitTree()
{
    if (townFruit.GetKind() == item::KIND_FRUIT) {
        const s32 index = item::GetIndex(townFruit);
        if (index >= 0 && index < static_cast<s32>(TOWN_FRUIT_NUM)) {
            return s_TownFruitTrees[index];
        }
    }
    return SvFgName::NAME_APPLE_TREE;
}

// 0x00314AF4 (name is ours)
const u16* GetBaseColorFlowers()
{
    return SvFgName::s_BaseColorFlowers;
}

// 0x00314B78 (name is ours)
void time::SvTimeNormalize(SvTime* time)
{
    nn::fnd::DateTimeParameters date = time::SvTimeToParameters(time);
    nn::fnd::DateTimeParameters copy = date;
    time::Func308EF0(&copy);
    s64 value = time::ToTime(copy);
    // (the SvTime constructor inline: cleared, then the value)
    std::memset(static_cast<void*>(time), 0, sizeof(SvTime));
    std::memcpy(static_cast<void*>(&time->value), &value, sizeof(value));
}

// 0x00311860 (name is ours)
void Func311860(SvFgName* item, SvFgName source, u32 orientation)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(source);
    if (entry == NULL || !Func749394(entry)) {
        return;
    }
    item->id = source.id;
    item->flags = source.flags;
    entry = item::GetParamItemEntry(*item);
    if (entry != NULL) {
        Func749394(entry);
    }
    item->flags &= ~0xC000;
    if (orientation < 4) {
        item->flags = (item->flags & ~0xC000) | (orientation << 14);
    }
}

// 0x003105F8 (name is ours)
bool Func3105F8(const SvFgName* item, u8 appearance)
{
    if (appearance != 0) {
        return false;
    }
    if (static_cast<u32>((item->id & 0x7FFF) - SvFgName::USUAL_BEGIN) >= SvFgName::USUAL_COUNT) {
        return false;
    }
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL || (entry->unk_0x1B[1] >> 7)) {
        return false;
    }
    if (Func76A6D0(item, 1) < 0) {
        return false;
    }
    u32 kind = GetKindOf(item);
    if (kind == item::KIND_MONEY || kind == item::KIND_INSECT || kind == item::KIND_FISH ||
        kind == item::KIND_DIVE_FISH) {
        return false;
    }
    entry = item::GetParamItemEntry(*item);
    u32 shape = 0;
    if (entry != NULL) {
        if (!Func749394(entry)) {
            goto design;
        }
        shape = item::GetParamItemEntry(*item)->shape & 0xF;
        if (shape >= 5) {
            goto design;
        }
    }
    // (the furniture shapes 3 and 4)
    if (shape == 3 || shape == 4) {
        return false;
    }
design:
    if (!item->Func7694C0() || (item->flags & 0x3FFF) == 0 || item->Func76CB50() != ftr::FABRIC_KIND_DESIGN) {
        return true;
    }
    {
        u32 index = 0;
        if (item->Func76CB50() == ftr::FABRIC_KIND_DESIGN) {
            u32 fabric = item->GetFabricIndex();
            if (fabric < 48) {
                index = fabric >= 40 ? fabric - 40 : fabric % 10;
            }
        }
        const SvPlayer* player = g_pSvCurrentPlayer;
        if (player == NULL) {
            return false;
        }
        const SvMyDesign* design = Func7133B4(player->patterns, index);
        if (design == NULL || !IsSamePersonalId(&design->creatorData, &player->playerInfo)) {
            return false;
        }
        const SvTownId* town = &design->creatorData.townData;
        const SvTownId* other = &player->playerInfo.townData;
        return town->tid == other->tid && town->region == other->region &&
               std::memcmp(town->dataTownName, other->dataTownName, sizeof(town->dataTownName)) == 0;
    }
}

// ---- (dSvNpcDay) helpers of the daily update of the villagers ----

#include "script/dScriptExtern.h"
#include "Npc/dNpcLetterPaper.h"
#include "Ac/dAcNpcNml_TalkRcpt.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Npc/dNpcVillager.h"
#include "Other/dHelpers30.h"
#include "Sv/dSvNpcDay.h"
#include "Sv/dSvNpcMove.h"
#include "Bs/dBsNpcMgrExtern.h"

// 0x0030C798 (name is ours)
void Func30C798(u8* counter, SvNpc* npc, SvPlayer* player)
{
    SvPlayer* target = player != NULL ? player : g_pSvCurrentPlayer;
    SvPlayer* other = player != NULL ? player : g_pSvCurrentPlayer;
    s32 delta = 0;
    *counter = 0;
    if (Func302050(&npc->npc) && other != NULL &&
        Func2FF70C(&GetGardenPlus()->data.players, &other->playerInfo.playerData)) {
        const SvNpcHomeHistory* history = Func309D90(npc, &other->playerInfo);
        if (history != NULL && history->unk_0x0.IsValid() && history->unk_0xBC_7) {
            const u32 value = history->unk_0xB9_1;
            const u32 random = GetRandom(10) + 1;
            delta = static_cast<s32>((static_cast<f32>(value) + 256.0f) * static_cast<f32>(random) * (1.0f / 128.0f) +
                                     0.5f);
        }
    }
    s32 value = *counter + delta;
    if (value < 0) {
        value = 0;
    } else if (value >= 32) {
        value = 32;
    }
    *counter = value;
    if ((Func302050(&npc->npc) && target != NULL && Func11AFA0(npc, &target->playerInfo)) ||
        (Func302050(&npc->npc) && target != NULL && Func11ABE0(npc, &target->playerInfo) != NULL)) {
        *counter = 32;
    }
}

// ---- (dSvNpcMove) helpers of the move-in chain ----

namespace {


// the entry of a villager id (below 399) by the pointer list of g_UnknownA84AEC
inline const VillagerEntry* GetEntryOfId(u16 id)
{
    return reinterpret_cast<const VillagerEntry*>(event::g_UnknownA84AEC.entries[id]);
}

} // namespace

// 0x0030F17C (name is ours)
u16 PickNewVillager(const VillagerQuery* query, const u8* usedBits, bool isFlagged)
{
    const UnknownA8449C* table = &g_UnknownA8449C;
    u32 count = 0;
    u16 pick = 0xFFFF;
    const u32 num = query->num;
    SvNpc* npcs = query->npcs;
    const u8 personality = query->personality;
    for (const UnknownA8449CEntry* const* it = table->list; it != table->list + 399; it++) {
        const u16 id = (*it)->id;
        if (personality != (GetEntryOfId(id)->kinds >> 4)) {
            continue;
        }
        if (FindVillagerIndexById(id, npcs, num) != -1) {
            continue;
        }
        if (isFlagged && !(GetEntryOfId(id)->unk1F & 4)) {
            continue;
        }
        if (GetEntryOfId(id)->kinds & 15) {
            continue;
        }
        if (IsVillagerBitSet(id, usedBits)) {
            continue;
        }
        count++;
        if (math::GetRandomF32(count * 100.0f) <= 100.0f) {
            pick = id;
        }
    }
    return pick;
}

namespace {
// a random paper of a table of papers for the personality
DECOMP_ALWAYS_INLINE u16 PickLetterPaper(const u32* counts, const u16* const* tables, u32 personality)
{
    return tables[personality][Func2FF638(counts[personality])];
}
} // namespace

// (a letter paper for a personality: with 70 % one of the papers of the personality, else one of the season of the
// month; NAME_BUTTERFLY_PAPER for another personality)
// 0x0030DE0C (name is ours)
SvFgName Func30DE0C(u32 personality)
{
    SvFgName paper(static_cast<SvFgName::ID>(SvFgName::NAME_BUTTERFLY_PAPER));
    if (personality >= 8) {
        return paper;
    }
    if (Func2FF638(100) < 70) {
        paper = SvFgName(static_cast<SvFgName::ID>(PickLetterPaper(s_LetterPaperCounts, s_LetterPaperTables, personality)));
        return paper;
    }
    switch (time::GetCurrentDate()->month) {
    case 3:
    case 4:
    case 5:
        paper = SvFgName(static_cast<SvFgName::ID>(
            PickLetterPaper(s_LetterPaperSpringCounts, s_LetterPaperSpringTables, personality)));
        break;
    case 6:
    case 7:
    case 8:
        paper = SvFgName(static_cast<SvFgName::ID>(
            PickLetterPaper(s_LetterPaperSummerCounts, s_LetterPaperSummerTables, personality)));
        break;
    case 9:
    case 10:
    case 11:
        paper = SvFgName(static_cast<SvFgName::ID>(
            PickLetterPaper(s_LetterPaperAutumnCounts, s_LetterPaperAutumnTables, personality)));
        break;
    case 1:
    case 2:
    case 12:
        paper = SvFgName(static_cast<SvFgName::ID>(
            PickLetterPaper(s_LetterPaperWinterCounts, s_LetterPaperWinterTables, personality)));
        break;
    }
    return paper;
}

// (a present of the villager is kept for the player: the villager id of the kind and the byte of the kind (bit 0 value,
// from bit 1 the present: 4 bits for the kinds 2/3, 2 bits for 1/5/6/8, 1 bit for 7))
// 0x0030D960 (name is ours)
void Func30D960(SvPlayerUnk8EBE* data, u32 kind, u16 villagerId, u32 present, u32 value)
{
    u8* flags = data->flags;
    data->villagerIds[kind] = villagerId;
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

// (a letter of the villager to the player: the file "Mail_<personality>_<suffix>" of the kind (NpcLetterKind), the label
// and the present (PickVillagerGift) by the kind and the value, a paper of Func30DE0C; nothing for an unknown villager)
// 0x0030D044 (name is ours)
void Func30D044(SvMail* mail, u16 villagerId, const SvPersonalId* player, u32 kind, SvFgName present, s32 value)
{
    SvNpc* npc = FindNpcByVillagerId(GetGardenData()->GetNpcData()->npcs, villagerId);
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(villagerId);
    if (entry == NULL) {
        return;
    }
    u8 personality = entry->kinds >> 4;
    sead::FixedSafeString<32> file;
    s32 label;
    const char* const code = AcNpcNml::TalkRcpt::s_PersonalityCodes[personality];
    switch (kind) {
    case NPC_LETTER_Q03:
        file.format("Mail_%s_Q03", code);
        label = Func2FF638(3) + 12;
        if (Func2FF638(100) < 80) {
            present = PickVillagerGift(2, NULL, 0);
        } else {
            const SvNpcHomeHistory* record;
            if (npc != NULL && Func2FF638(100) < 20 && (record = Func30A1C4(npc, player)) != NULL) {
                present = PickVillagerGift(0, record, villagerId);
            } else {
                present = PickVillagerGift(1, NULL, 0);
            }
        }
        break;
    case NPC_LETTER_Q04: {
        file.format("Mail_%s_Q04", code);
        label = Func2FF638(3);
        const SvNpcHomeHistory* record;
        if (value == 0) {
            if (npc != NULL && (record = Func30A1C4(npc, player)) != NULL) {
                present = PickVillagerGift(0, record, villagerId);
            } else {
                present = PickVillagerGift(2, NULL, 0);
            }
        } else if (value == 1) {
            present = PickVillagerGift(1, NULL, 0);
        } else {
            present = PickVillagerGift(2, NULL, 0);
        }
        break;
    }
    case NPC_LETTER_Q08: {
        file.format("Mail_%s_Q08", code);
        label = value;
        const SvNpcHomeHistory* record;
        if (npc != NULL && static_cast<u32>(label) < 12 && (record = Func30A1C4(npc, player)) != NULL) {
            present = PickVillagerGift(s_Q08PresentKinds[label], record, villagerId);
        }
        if (present.IsEmpty()) {
            label = 12;
            present = PickVillagerGift(14, NULL, 0);
        }
        break;
    }
    case NPC_LETTER_Q09: {
        file.format("Mail_%s_Q09", code);
        label = value;
        const SvNpcHomeHistory* record;
        if (npc != NULL && label < 3 && (record = Func30A1C4(npc, player)) != NULL) {
            present = PickVillagerGift(0, record, villagerId);
        }
        if (present.IsEmpty()) {
            present = PickVillagerGift(14, NULL, 0);
        }
        break;
    }
    case NPC_LETTER_Q10:
        file.format("Mail_%s_Q10", code);
        label = Func2FF638(3);
        present = PickVillagerGift(1, NULL, 0);
        break;
    case NPC_LETTER_Q11: {
        file.format("Mail_%s_Q11", code);
        label = Func2FF638(3);
        const SvNpcHomeHistory* record;
        if (value == 0) {
            if (npc != NULL && (record = Func30A1C4(npc, player)) != NULL) {
                present = PickVillagerGift(0, record, villagerId);
            } else {
                present = PickVillagerGift(1, NULL, 0);
            }
        } else if (value == 1) {
            present = PickVillagerGift(1, NULL, 0);
        } else {
            present = PickVillagerGift(2, NULL, 0);
        }
        break;
    }
    case NPC_LETTER_NPC_BDAY: {
        file.format("Mail_%s_Npcbday", code);
        const SvNpcHomeHistory* record;
        if (npc != NULL && value == 0 && (record = Func30A1C4(npc, player)) != NULL) {
            present = PickVillagerGift(0, record, villagerId);
            label = Func2FF638(3) + 3;
        } else {
            present = PickVillagerGift(2, NULL, 0);
            label = Func2FF638(3) + 6;
        }
        break;
    }
    case NPC_LETTER_PC_BDAY:
        file.format("Mail_%s_Pcbday", code);
        label = static_cast<u32>(value) > 2 ? 2 : value;
        if (present.IsEmpty()) {
            if (value == 0) {
                switch (Func2FF638(4)) {
                case 0:
                    present = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_BIRTHDAY_TABLE));
                    break;
                case 1:
                    present = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_BIRTHDAY_CANDLES));
                    break;
                case 2:
                    present = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_BIRTHDAY_HAT));
                    break;
                default:
                    present = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_BIRTHDAY_SIGN));
                    break;
                }
            } else if (value == 1) {
                present = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_BIRTHDAY_CAKE));
            } else {
                present = PickVillagerGift(1, NULL, 0);
            }
        }
        break;
    case NPC_LETTER_MOVE:
        file.format("Mail_%s_Move", code);
        if (!present.IsEmpty()) {
            label = Func2FF638(3) + 3;
        } else {
            label = Func2FF638(3);
        }
        break;
    case NPC_LETTER_VALENTINE:
        file.format("Mail_%s_Valentine", code);
        label = value;
        break;
    default:
        return;
    }

    SvFgName paper = Func30DE0C(personality);
    SvNpcRef sender;
    if (npc != NULL) {
        Func6148BC(&sender, &npc->npc);
    } else {
        SetNpcRef(&sender, &villagerId, &personality, &GetGardenPlus()->data.townData.townData1);
    }
    Func30DFEC(mail, file.getCString(), label + 1, &sender, player, &paper, NULL);
    if (!present.IsEmpty()) {
        mail->Func769154(present, 1);
        if (kind != NPC_LETTER_PC_BDAY && npc != NULL) {
            Func112730(npc, &present);
        }
    }
}

// (the villager who asked for the signatures of the petition)
// 0x0030E864 (name is ours)
bool IsVillagerOfPlayerUnk8E08(const SvPlayerUnk8E08* data, const SvNpcRef* npc)
{
    const SvPetitionSignature* asker = &data->asker;
    if (npc->townData1.tid == asker->town.tid && npc->townData1.region == asker->town.region &&
        memcmp(npc->townData1.dataTownName, asker->town.dataTownName, sizeof(asker->town.dataTownName)) == 0 &&
        npc->villagerId == asker->villagerId) {
        return true;
    }
    return false;
}

// the functions that give a random villager of a set a state of the day (Func3104EC calls them in a random order)
// (pointers to members of SvNpc, called on the villager array; in .data)
// 0x0095D264
void (SvNpc::*g_NpcDayStateFuncs[NPC_DAY_STATE_FUNC_NUM])(BitSet32* villagers) = {
    &SvNpc::Func10DA40, &SvNpc::Func10DA74, &SvNpc::Func10D574, &SvNpc::Func10ED9C,
    &SvNpc::Func10E59C, &SvNpc::Func10DEE4, &SvNpc::Func10DAF4,
};

// 0x00311B8C (name is ours)
const SvFgName* Func311B8C(const SvMail* mail)
{
    return &mail->attachedItem;
}

// ---- the turnip prices of the week (SvTownShops::turnipPrices, SvTurnipPrices in Sv/dSvTown.h) ----

namespace {

const u32 TURNIP_PRICE_NUM = 14;
// rounds a price up (a little below 1)
const f32 TURNIP_ROUND_UP = 0x1.fffeb0p-1f;

// (inline) a price of base * rate, rounded up
DECOMP_ALWAYS_INLINE u32 TurnipPrice(u32 base, f32 rate)
{
    return static_cast<u32>(TURNIP_ROUND_UP + static_cast<f32>(base) * rate);
}

// (inline) a falling price: the rate goes down by 0.03 + random 0..0.02 (decreasing / before the spikes)
DECOMP_ALWAYS_INLINE void SetFallingPrice(SvTurnipPrices* turnips, u32 index, u32 base, f32* rate)
{
    turnips->prices[index].Set(TurnipPrice(base, *rate));
    *rate -= 0.03f;
    *rate -= GetRandomF(0.02f);
}

// (inline) a high price of the random pattern: base * (0.9 .. 1.4)
DECOMP_ALWAYS_INLINE void SetRandomHighPrice(SvTurnipPrices* turnips, u32 index)
{
    const f32 base = static_cast<f32>(turnips->basePrice.Get());
    const f32 rate = GetRandomF(0.5f) + 0.9f;
    turnips->prices[index].Set(static_cast<u32>(TURNIP_ROUND_UP + base * rate));
}

// (inline) a low price of the random pattern: the rate goes down by 0.04 + random 0..0.06
DECOMP_ALWAYS_INLINE void SetRandomLowPrice(SvTurnipPrices* turnips, u32 index, u32 base, f32* rate)
{
    turnips->prices[index].Set(TurnipPrice(base, *rate));
    *rate -= 0.04f;
    *rate -= GetRandomF(0.06f);
}

} // namespace

// 0x00314144 (name is ours)
void Func314144(SvTurnipPrices* prices)
{
    memset(prices, 0, sizeof(SvTurnipPrices));
    prices->pattern = GetRandom(4);
    Func31416C(prices);
}

// 0x0031416C (name is ours)
void Func31416C(SvTurnipPrices* t)
{
    t->basePrice.Set(GetRandom(21) + 90);

    // the pattern of the new week by the one of the last week
    const u32 chance = GetRandom(100);
    switch (t->pattern) {
    case 0:
        if (chance < 20) {
        } else if (chance < 50) {
            t->pattern = 1;
        } else if (chance < 65) {
            t->pattern = 2;
        } else {
            t->pattern = 3;
        }
        break;
    case 1:
        if (chance < 50) {
            t->pattern = 0;
        } else if (chance < 55) {
        } else if (chance < 75) {
            t->pattern = 2;
        } else {
            t->pattern = 3;
        }
        break;
    case 2:
        if (chance < 25) {
            t->pattern = 0;
        } else if (chance < 70) {
            t->pattern = 1;
        } else if (chance < 75) {
        } else {
            t->pattern = 3;
        }
        break;
    case 3:
        if (chance < 45) {
            t->pattern = 0;
        } else if (chance < 70) {
            t->pattern = 1;
        } else if (chance < 85) {
            t->pattern = 2;
        }
        break;
    default:
        t->pattern = 2;
        break;
    }

    for (s32 i = 0; i < static_cast<s32>(TURNIP_PRICE_NUM); i++) {
        t->prices[i].Set(0);
    }
    const u32 base = t->basePrice.Get();
    t->prices[0].Set(base);
    t->prices[1].Set(base);

    u32 index = 2;
    switch (t->pattern) {
    case 0: {
        // random: high, falling, high, falling, high phases
        u32 fall1;
        u32 fall2;
        if (GetRandom(2) == 0) {
            fall1 = 2;
            fall2 = 3;
        } else {
            fall1 = 3;
            fall2 = 2;
        }
        const u32 high1 = GetRandom(7);
        const u32 high3 = GetRandom(7 - high1);
        u32 high2 = 7 - high1 - high3;
        for (u32 n = high1; n != 0; n--) {
            SetRandomHighPrice(t, index++);
        }
        f32 rate = 0.8f - GetRandomF(0.2f);
        for (; fall1 != 0; fall1--) {
            SetRandomLowPrice(t, index++, base, &rate);
        }
        for (; high2 != 0; high2--) {
            SetRandomHighPrice(t, index++);
        }
        rate = 0.8f - GetRandomF(0.2f);
        for (; fall2 != 0; fall2--) {
            SetRandomLowPrice(t, index++, base, &rate);
        }
        for (u32 n = high3; n != 0; n--) {
            SetRandomHighPrice(t, index++);
        }
        break;
    }
    case 1: {
        // big spike: falling until the peak (Monday afternoon .. Thursday afternoon), then 0.9..1.4, 1.4..2, 2..6,
        // 1.4..2, 0.9..1.4 and 0.4..0.9 for the rest
        t->peakStart = GetRandom(7) + 3;
        f32 rate = 0.9f - GetRandomF(0.05f);
        for (; index < t->peakStart; index++) {
            SetFallingPrice(t, index, base, &rate);
        }
        t->prices[index].Set(GetRandomScaledValue(&t->basePrice, 1.4f, 0.9f));
        index++;
        t->prices[index].Set(GetRandomScaledValue(&t->basePrice, 2.0f, 1.4f));
        index++;
        t->prices[index].Set(GetRandomScaledValue(&t->basePrice, 6.0f, 2.0f));
        index++;
        t->prices[index].Set(GetRandomScaledValue(&t->basePrice, 2.0f, 1.4f));
        index++;
        t->prices[index].Set(GetRandomScaledValue(&t->basePrice, 1.4f, 0.9f));
        for (index++; index < TURNIP_PRICE_NUM; index++) {
            const f32 b = static_cast<f32>(t->basePrice.Get());
            const f32 r = GetRandomF(0x1.fffffep-2f) + 0.4f;
            t->prices[index].Set(static_cast<u32>(TURNIP_ROUND_UP + b * r));
        }
        break;
    }
    case 2: {
        // decreasing
        f32 rate = 0.9f - GetRandomF(0.05f);
        for (index = 2; index < TURNIP_PRICE_NUM; index++) {
            SetFallingPrice(t, index, base, &rate);
        }
        break;
    }
    case 3: {
        // small spike: falling until the peak (Monday morning .. Thursday afternoon), then 0.9..1.4 twice, the top
        // 1.4..2 (the half days around it one less than a value 1.4..top) and falling again
        t->peakStart = GetRandom(8) + 2;
        f32 rate = 0.9f - GetRandomF(0.5f);
        for (; index < t->peakStart; index++) {
            SetFallingPrice(t, index, base, &rate);
        }
        t->prices[index].Set(GetRandomScaledValue(&t->basePrice, 1.4f, 0.9f));
        index++;
        t->prices[index].Set(GetRandomScaledValue(&t->basePrice, 1.4f, 0.9f));
        index += 2;
        const f32 top = GetRandomF(0.6f) + 1.4f;
        t->prices[index].Set(TurnipPrice(base, top));
        t->prices[index - 1].Set(
            static_cast<u32>(static_cast<f32>(GetRandomScaledValue(&t->basePrice, top, 1.4f)) - 1.0f));
        t->prices[index + 1].Set(
            static_cast<u32>(static_cast<f32>(GetRandomScaledValue(&t->basePrice, top, 1.4f)) - 1.0f));
        index += 2;
        rate = 0.9f - GetRandomF(0.5f);
        for (; index < TURNIP_PRICE_NUM; index++) {
            SetFallingPrice(t, index, base, &rate);
        }
        break;
    }
    }
}
