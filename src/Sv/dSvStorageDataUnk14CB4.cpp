#include "Sv/dSvShared.h"
#include "Player/dPlayerWork.h"

#include <string.h>

#include "netgame/dGameFunctions.h"
#include "nn/fnd/fnd_DateTime.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvPlayer.h"
#include "time/time_Api.h"

// The records of players of this town in the shared data (SvStorageData::unk_0x14CB4; the code 0x001DEEC8..0x001DF524
// and the constructor 0x002A769C; all names are ours).

// (inline in the original)
inline SvStorageDataUnk14E54Head::SvStorageDataUnk14E54Head()
{
    Clear();
}

// 0x002A7634 (name is ours)
// (inline in the original; the copy has no caller in code.bin)
inline void SvStorageDataUnk14E54Head::Clear()
{
    unk_0x0 = 0;
    ClearPersonalId(&unk_0x4);
    unk_0x32 = SvDate();
    ClearTownId(&unk_0x36);
    for (s32 i = 0; i < 10; i++) {
        unk_0x4C[i] = 0xFFFF;
    }
    unk_0x60 = static_cast<u32>(-1);
}

// 0x002A769C (name is ours)
SvStorageDataUnk14E54::SvStorageDataUnk14E54()
{
    // (only the bases are constructed; unk_0x64 is left as it is)
}

// 0x001DEEC8 (name is ours)
SvStorageDataUnk14CB4Entry::SvStorageDataUnk14CB4Entry()
{
    // (only the bases and the members are constructed)
}

// (inline in the original)
inline void SvStorageDataUnk14CB4Entry::Clear()
{
    SvStorageDataUnk14E54Head::Clear();
    unk_0x64 = SvDate();
}

// 0x0020DE04 (name is ours)
void SvDate::Set(u16 year, u8 month, u8 day)
{
    this->year = year;
    this->month = month;
    this->day = day;
}

// 0x001DEF58 (name is ours)
void SvStorageDataUnk14CB4::AddRecord(const SvStorageDataUnk14E54* record, const nn::fnd::DateTime* date)
{
    if (record->unk_0x0 != 3) {
        return;
    }
    const SvTownId& town = GetGardenPlus()->data.townData.townData1;
    if (record->unk_0x36.tid != town.tid || record->unk_0x36.region != town.region ||
        std::memcmp(record->unk_0x36.dataTownName, town.dataTownName, sizeof(town.dataTownName)) != 0) {
        return;
    }
    static_cast<SvStorageDataUnk14E54Head&>(unk_0x0[nextRecord]) = *record;
    unk_0x0[nextRecord].unk_0x64.Set(date->GetYear(), date->GetMonth(), date->GetDay());
    unk_0x219 &= ~(1 << nextRecord);
    nextRecord++;
    if (nextRecord >= 4) {
        nextRecord = 0;
    }
}

// 0x001DF050 (name is ours)
void SvStorageDataUnk14CB4::AddUnk208ToCurrentPlayer()
{
    if (unk_0x208.isUnk0Kept) {
        return;
    }
    unk_0x208.unk_0x9 = 0xFF;
    SvPlayerUnk8FD0* list = &SvGetCurrentPlayer()->unk_0x8FD0;
    const s64 value = unk_0x208.unk_0x0;
    if (value == 0) {
        return;
    }
    for (u32 i = 0; i < 100; i++) {
        if (list->unk_0x0[i] == 0) {
            list->unk_0x0[i] = value;
            return;
        }
        if (list->unk_0x0[i] == value) {
            return;
        }
    }
    // (the original moves the values forward with memcpy, too)
    std::memcpy(&list->unk_0x0[0], &list->unk_0x0[1], sizeof(list->unk_0x0) - sizeof(list->unk_0x0[0]));
    list->unk_0x0[99] = value;
}

// 0x001DF0E4 (name is ours)
void SvStorageDataUnk14CB4::SetUnk1A0(s64 unk0, u32 unk64, bool isUnk0Kept)
{
    ClearUnk1A0();
    ClearUnk208();
    unk_0x1A0.unk_0x0 = 3;
    SvPlayer* player = PlayerGetOwnSvPlayer();
    netgame::AssignPersonalId(&unk_0x1A0.unk_0x4, &player->playerInfo);
    const nn::fnd::DateTimeParameters* date = time::GetRealDate();
    unk_0x1A0.unk_0x32.Set(date->year, date->month, date->day);
    unk_0x1A0.unk_0x36.AssignTownId(&GetGardenPlus()->data.townData.townData1);
    unk_0x1A0.unk_0x60 = player->activity.GetResult(player->playerFlags.playerSetNameAndTownName);
    unk_0x1A0.unk_0x64 = unk64;
    unk_0x208.unk_0x0 = unk0;
    unk_0x208.unk_0x8 = 0;
    unk_0x208.unk_0x9 = 0;
    unk_0x208.isUnk0Kept = isUnk0Kept;
    unk_0x208.isSet = 1;
}

// 0x001DF248 (name is ours)
void SvStorageDataUnk14CB4::ClearUnk208()
{
    unk_0x208.unk_0x0 = 0;
    unk_0x208.unk_0x8 = 0;
    unk_0x208.unk_0x9 = 0;
    unk_0x208.isSet = 0;
    unk_0x208.isUnk0Kept = 0;
    unk_0x208.unk_0xA_2 = 0;
    unk_0x208.unk_0xB = 0;
}

// 0x001DF26C (name is ours)
void SvStorageDataUnk14CB4::ClearUnk1A0()
{
    unk_0x1A0.Clear();
    unk_0x1A0.unk_0x64 = 0;
}

// 0x001DF2E0 (name is ours)
void SvStorageDataUnk14CB4::ClearRecords()
{
    for (u32 i = 0; i < 4; i++) {
        unk_0x0[i].Clear();
    }
    nextRecord = 0;
    unk_0x219 = 0;
}

// 0x001DF37C (name is ours)
void SvStorageDataUnk14CB4::Clear()
{
    ClearRecords();
    ClearUnk1A0();
    ClearUnk208();
}

// 0x001DF488
SvStorageDataUnk14CB4::SvStorageDataUnk14CB4()
{
    Clear();
}
