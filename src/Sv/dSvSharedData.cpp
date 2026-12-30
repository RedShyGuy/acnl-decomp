#include "Sv/dSvShared.h"
#include "Bs/dBsGrowUpExtern.h"
#include "event/event_Extern.h"
#include "netgame/dGameFunctions.h"
#include "nn/cfg/CTR/CTR_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvTown.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"

// 0x0071ABD4 (name is ours)
bool IsSharedPlayerIdSet()
{
    return GetGardenPlus()->sharedData.unk_0x0.playerId.IsValid();
}

// 0x001E074C (name is ours)
void SvSharedDataUnk0::MarkTownPlayers()
{
    for (u32 i = 0; i < 4; i++) {
        SvPlayer* player = GetGardenData()->players.Get(static_cast<u8>(i));
        if (player != NULL && player->playerInfo.IsValid()) {
            sharedFlags.townPlayers |= 1 << i;
        }
    }
}

// 0x001E07B0 (name is ours)
void SvSharedDataUnk0::ClearTownPlayer(u32 index)
{
    if (index < 4) {
        sharedFlags.townPlayers &= ~(1 << index);
    }
}

// 0x001E07CC (name is ours)
void SvSharedDataUnk0::ClearTownPlayers()
{
    sharedFlags.townPlayers = 0;
}

// 0x001E07DC (name is ours)
void SvSharedDataUnk0::SetTransferableId()
{
    const u64 id = nn::cfg::CTR::GetTransferableId(TITLE_UNIQUE_ID);
    transferableIdLow = static_cast<u32>(id);
    transferableIdHigh = static_cast<u32>(id >> 32);
    sharedFlags.hasTransferableId = 1;
}

// 0x001E0808 (name is ours)
void SvSharedDataUnk0::ClearUnkFlags()
{
    sharedFlags.unk_0x0_3 = 0;
    sharedFlags.unk_0x0_4 = 0;
    sharedFlags.unk_0x0_5 = 0;
    sharedFlags.unk_0x0_6 = 0;
    sharedFlags.unk_0x0_7 = 0;
    sharedFlags.unk_0x1_1 = 0;
}

// 0x001E0818 (name is ours)
void SetSharedTransferableId(u32 isSet)
{
    if (isSet) {
        GetSharedData()->unk_0x0.SetTransferableId();
    } else {
        GetSharedData()->unk_0x0.ClearTransferableId();
    }
}

// 0x001E0844 (name is ours)
void SvSharedDataUnk0::ClearTransferableId()
{
    transferableIdHigh = 0;
    transferableIdLow = 0;
    sharedFlags.hasTransferableId = 0;
}

// 0x001E0860 (name is ours)
void SvSharedDataUnk0::SetUnk_0x1_0()
{
    sharedFlags.unk_0x1_0 = 1;
}

// 0x001E0870 (name is ours)
void SetSharedUnk_0x1_0(u32 isSet)
{
    if (isSet) {
        GetSharedData()->unk_0x0.SetUnk_0x1_0();
    } else {
        GetSharedData()->unk_0x0.ClearUnk_0x1_0();
    }
}

// 0x001E089C (name is ours)
void SvSharedDataUnk0::ClearUnk_0x1_0()
{
    sharedFlags.unk_0x1_0 = 0;
}

// 0x001E08AC (name is ours)
void SvSharedDataUnk0::Clear()
{
    transferableIdHigh = 0;
    transferableIdLow = 0;
    netgame::ClearPlayerId(&playerId);
    sharedFlags = SvSharedFlags();
}

// 0x001E08D4 (name is ours)
SvSharedDataUnk0::SvSharedDataUnk0()
    : checksum(0), transferableIdHigh(0), transferableIdLow(0), sharedFlags()
{
    netgame::ClearPlayerId(&playerId);
}

// 0x001E0910 (name is ours)
void SvAcreGrass::IncrementSlot(s32 x, s32 z)
{
    if (slots[z][x] < 255) {
        slots[z][x]++;
    }
}

// 0x001E47D0 (name is ours)
bool SvLetterPool::IsDeliveryDue(nn::fnd::DateTimeParameters date)
{
    if (time::SvTimeIsValid(&lastCheckTime) && Func75A5D8(&lastCheckTime, &date) != -1) {
        if (Func75A5D8(&nextDeliveryTime, &date) < 0) {
            return false;
        }
        UpdateTimes(date);
        return true;
    }
    UpdateTimes(date);
    return false;
}

// 0x001E4850 (name is ours)
void SvLetterPool::UpdateTimes(nn::fnd::DateTimeParameters date)
{
    time::SvTimeSet(&lastCheckTime, date);
    nn::fnd::DateTimeParameters next = date;
    if (next.hour < 9) {
        time::SetHour(&next, 9);
    } else if (next.hour < 17) {
        time::SetHour(&next, 17);
    } else {
        time::SetHour(&next, 9);
        event::AddDays(&next, 1);
    }
    time::SetMinute(&next, 0);
    time::SetSecond(&next, 0);
    time::SetMilliSecond(&next, 0);
    time::SvTimeSet(&nextDeliveryTime, next);
}

// 0x001E4904 (name is ours)
void SvLetterPool::SetLetter(u32 index, const SvMail* mail)
{
    letters[index] = *mail;
}

// 0x001E49AC (name is ours)
void SvLetterPool::Clear()
{
    for (u32 i = 0; i < LETTER_NUM; i++) {
        letters[i].Clear();
    }
    time::SvTimeClear(&lastCheckTime);
    time::SvTimeClear(&nextDeliveryTime);
}

// 0x001E49E8 (name is ours)
s32 SvLetterPool::Compact()
{
    s32 num = 0;
    for (s32 i = 0; i < static_cast<s32>(LETTER_NUM); i++) {
        SvMail* letter = &letters[i];
        if (letter->Func759120()) {
            continue;
        }
        if (i != num) {
            letters[num] = *letter;
            letter->Clear();
        }
        num++;
    }
    return num;
}

// 0x00711124 (name is ours)
s32 SvLetterPool::FindFreeLetter()
{
    for (u32 i = 0; i < LETTER_NUM; i++) {
        if (letters[i].Func759120()) {
            return i;
        }
    }
    return -1;
}

// 0x00711164 (name is ours)
SvMail* SvLetterPool::GetLetter(u32 index)
{
    return &letters[index];
}

// 0x002FF340 (name is ours)
void SvLetterPool::ClearLetter(u32 index)
{
    letters[index].Clear();
}

// 0x00710084 (name is ours)
bool SvSharedDataUnk0::IsTownPlayer(u32 index) const
{
    if (index >= 4) {
        return false;
    }
    return (sharedFlags.townPlayers & (1 << index)) != 0;
}

// 0x007100A4 (name is ours)
// 0x00710100 (copy)
bool SvIsTransferableIdOfConsole()
{
    return GetGardenPlus()->sharedData.unk_0x0.IsTransferableIdOfConsole();
}

// 0x007100BC (name is ours)
// 0x00710118 (copy)
bool SvSharedDataUnk0::IsTransferableIdOfConsole() const
{
    if (!sharedFlags.hasTransferableId) {
        return false;
    }
    const u64 id = nn::cfg::CTR::GetTransferableId(TITLE_UNIQUE_ID);
    return transferableIdLow == static_cast<u32>(id) && transferableIdHigh == static_cast<u32>(id >> 32);
}

// 0x001E0928 (empty in the original too)
SvAcreGrass::SvAcreGrass()
{
    // empty (in the original too)
}
