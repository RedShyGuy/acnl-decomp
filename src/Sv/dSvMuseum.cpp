#include "Sv/dSvMuseum.h"

#include "Item/item_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "event/event_Extern.h"
#include "time/time_Api.h"
#include "script/dWordCPtrSv.h"
#include "script/dWordPtrSv.h"
#include "script/dWordRes.h"
#include "script/dStrMgr.h"
#include "script/dStrCommonLabel.h"
#include <string.h>
#include "Sv/dSvTown.h"
#include "script/dScriptExtern.h"
#include "Sv/dSvPlayer.h"
#include "Other/dAddressBook.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvHouse.h"
#include "script/dIWord.h"
#include "Ac/dAcFtr.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "stage/stage_Api.h"
#include "decomp.h"
#include "hha/dHha.h"
#include "Sv/dSvDayChange.h"

namespace {
// (inline) the percentage of donated items: at least 1 once something is donated, at most 100
inline s32 ToPercent(s32 donated, s32 total)
{
    s32 percent = donated * 100 / total;
    if (percent <= 0 && donated > 0) {
        return 1;
    }
    if (percent > 100) {
        percent = 100;
    }
    return percent;
}
} // namespace

// 0x006BCCBC (name is ours)
void SvMuseum::RemovePlayer(u32 saveNo)
{
    const u32 donor = (saveNo & 3) + 1;
    for (u32 i = 0; i < FOSSIL_NUM; i++) {
        const SvFgName item(item::KIND_FOSSIL, i);
        if (GetDonor(item) == donor) {
            SetFormerDonor(item);
        }
    }
    for (u32 i = 0; i < FISH_NUM; i++) {
        const SvFgName item(item::KIND_FISH, i);
        if (GetDonor(item) == donor) {
            SetFormerDonor(item);
        }
    }
    for (u32 i = 0; i < DIVE_FISH_NUM; i++) {
        const SvFgName item(item::KIND_DIVE_FISH, i);
        if (GetDonor(item) == donor) {
            SetFormerDonor(item);
        }
    }
    for (u32 i = 0; i < INSECT_NUM; i++) {
        const SvFgName item(item::KIND_INSECT, i);
        if (GetDonor(item) == donor) {
            SetFormerDonor(item);
        }
    }
    for (u32 i = 0; i < PICTURE_NUM; i++) {
        const SvFgName item(item::KIND_PICTURE, i);
        if (GetDonor(item) == donor) {
            SetFormerDonor(item);
        }
    }
    for (u32 i = 0; i < SCULPTURE_NUM; i++) {
        const SvFgName item(item::KIND_SCULPTURE, i);
        if (GetDonor(item) == donor) {
            SetFormerDonor(item);
        }
    }
    for (u32 i = 0; i < 4; i++) {
        SvMuseumExhibit* exhibit = &exhibits[i];
        if (exhibit->playerIndex == static_cast<s32>(saveNo)) {
            exhibit->SetDefault();
        }
    }
}

// 0x006BCED8 (name is ours)
SvMuseumExhibit* SvMuseum::GetExhibit(u8 index)
{
    if (index >= 4) {
        return &exhibits[0];
    }
    return &exhibits[index];
}

// 0x0076DE58 (name is ours)
const SvMuseumExhibit* SvMuseum::GetExhibit(u8 index) const
{
    if (index >= 4) {
        return &exhibits[0];
    }
    return &exhibits[index];
}

// 0x006BCF04 (name is ours)
void SvMuseum::ClearDonations()
{
    for (s32 i = 0; i < FOSSIL_NUM; i++) {
        fossilDates[i].Clear();
        fossilDonors[i] = 0;
    }
    for (s32 i = 0; i < FISH_NUM; i++) {
        fishDates[i].Clear();
        fishDonors[i] = 0;
    }
    for (s32 i = 0; i < DIVE_FISH_NUM; i++) {
        diveFishDates[i].Clear();
        diveFishDonors[i] = 0;
    }
    for (s32 i = 0; i < INSECT_NUM; i++) {
        insectDates[i].Clear();
        insectDonors[i] = 0;
    }
    for (s32 i = 0; i < PICTURE_NUM; i++) {
        pictureDates[i].Clear();
        pictureDonors[i] = 0;
    }
    for (s32 i = 0; i < SCULPTURE_NUM; i++) {
        sculptureDates[i].Clear();
        sculptureDonors[i] = 0;
    }
}

// 0x006BD014 (name is ours)
void SvMuseum::ClearExhibits()
{
    for (s32 i = 0; i < 4; i++) {
        exhibits[i].SetDefault();
    }
}

// 0x006BD04C (name is ours)
void SvMuseum::SetFormerDonor(const SvFgName& item)
{
    const u8 kind = item.GetKind();
    const s32 index = item::GetIndex(item);
    if (!HasPlace(kind, index)) {
        return;
    }
    switch (kind) {
    case item::KIND_FOSSIL:
        fossilDonors[index] = DONOR_FORMER;
        break;
    case item::KIND_INSECT:
        insectDonors[index] = DONOR_FORMER;
        break;
    case item::KIND_FISH:
        fishDonors[index] = DONOR_FORMER;
        break;
    case item::KIND_DIVE_FISH:
        diveFishDonors[index] = DONOR_FORMER;
        break;
    case item::KIND_PICTURE:
        pictureDonors[index] = DONOR_FORMER;
        break;
    case item::KIND_SCULPTURE:
        sculptureDonors[index] = DONOR_FORMER;
        break;
    }
}

// 0x006BD0F0 (name is ours)
void SvMuseum::ClearExhibits2()
{
    for (s32 i = 0; i < 4; i++) {
        exhibits[i].SetDefault();
    }
}

// 0x006BD128 (name is ours)
void SvMuseum::Init()
{
    ClearDonations();
    for (s32 i = 0; i < 4; i++) {
        exhibits[i].Clear();
    }
}

// 0x006BD168 (name is ours)
void SvMuseum::Donate(const SvFgName& item)
{
    const u8 kind = item.GetKind();
    const s32 index = item::GetIndex(item);
    if (!HasPlace(kind, index)) {
        return;
    }
    switch (kind) {
    case item::KIND_FOSSIL:
        fossilDonors[index] = SvGetPlayerSaveNo() + 1;
        fossilDates[index] = SvDate(time::GetCurrentDate());
        IsFossilComplete();
        break;
    case item::KIND_INSECT:
        insectDonors[index] = SvGetPlayerSaveNo() + 1;
        insectDates[index] = SvDate(time::GetCurrentDate());
        IsInsectComplete();
        break;
    case item::KIND_FISH:
        fishDonors[index] = SvGetPlayerSaveNo() + 1;
        fishDates[index] = SvDate(time::GetCurrentDate());
        IsFishComplete();
        break;
    case item::KIND_DIVE_FISH:
        diveFishDonors[index] = SvGetPlayerSaveNo() + 1;
        diveFishDates[index] = SvDate(time::GetCurrentDate());
        IsFishComplete();
        break;
    case item::KIND_PICTURE:
        pictureDonors[index] = SvGetPlayerSaveNo() + 1;
        pictureDates[index] = SvDate(time::GetCurrentDate());
        IsArtComplete();
        break;
    case item::KIND_SCULPTURE:
        sculptureDonors[index] = SvGetPlayerSaveNo() + 1;
        sculptureDates[index] = SvDate(time::GetCurrentDate());
        IsArtComplete();
        break;
    default:
        return;
    }
    // (the whole museum; what followed was removed)
    if (IsArtComplete() && IsFishComplete() && IsInsectComplete()) {
        IsFossilComplete();
    }
}

// 0x0076E684 (name is ours)
u8 SvMuseum::GetDonor(const SvFgName& item) const
{
    const u8 kind = item.GetKind();
    const s32 index = item::GetIndex(item);
    if (!HasPlace(kind, index)) {
        return 0;
    }
    switch (kind) {
    case item::KIND_FOSSIL:
        return fossilDonors[index];
    case item::KIND_INSECT:
        return insectDonors[index];
    case item::KIND_FISH:
        return fishDonors[index];
    case item::KIND_DIVE_FISH:
        return diveFishDonors[index];
    case item::KIND_PICTURE:
        return pictureDonors[index];
    case item::KIND_SCULPTURE:
        return sculptureDonors[index];
    }
    return 0;
}

// 0x0076D8A8 (name is ours)
bool SvMuseum::IsDonated(const SvFgName& item) const
{
    return GetDonor(item) != 0;
}

// 0x0076D824 (name is ours)
bool SvMuseum::IsDonated(u8 kind, u32 index) const
{
    if (!HasPlace(kind, index)) {
        return false;
    }
    u8 donor = 0;
    switch (kind) {
    case item::KIND_FOSSIL:
        donor = fossilDonors[index];
        break;
    case item::KIND_INSECT:
        donor = insectDonors[index];
        break;
    case item::KIND_FISH:
        donor = fishDonors[index];
        break;
    case item::KIND_DIVE_FISH:
        donor = diveFishDonors[index];
        break;
    case item::KIND_PICTURE:
        donor = pictureDonors[index];
        break;
    case item::KIND_SCULPTURE:
        donor = sculptureDonors[index];
        break;
    }
    return donor != 0;
}

// 0x0076DD84 (name is ours)
SvDate SvMuseum::GetDonationDate(const SvFgName& item) const
{
    const u8 kind = item.GetKind();
    const s32 index = item::GetIndex(item);
    if (HasPlace(kind, index)) {
        switch (kind) {
        case item::KIND_FOSSIL:
            return fossilDates[index];
        case item::KIND_INSECT:
            return insectDates[index];
        case item::KIND_FISH:
            return fishDates[index];
        case item::KIND_DIVE_FISH:
            return diveFishDates[index];
        case item::KIND_PICTURE:
            return pictureDates[index];
        case item::KIND_SCULPTURE:
            return sculptureDates[index];
        }
    }
    return SvDate(2012, 1, 1);
}

// 0x0076E730 (name is ours)
bool SvMuseum::HasPlace(u8 kind, u32 index) const
{
    switch (kind) {
    case item::KIND_FOSSIL:
        return index < 67;
    case item::KIND_PICTURE:
        return index < 25;
    case item::KIND_SCULPTURE:
        return index < 8;
    case item::KIND_INSECT:
        return index < 72;
    case item::KIND_FISH:
        return index < 72;
    case item::KIND_DIVE_FISH:
        return index < 30;
    }
    return false;
}

// 0x0076D8D4 (name is ours)
bool SvMuseum::IsFishComplete() const
{
    for (u32 i = 0; i < FISH_NUM; i++) {
        const SvFgName item(item::KIND_FISH, i);
        if (!IsDonated(item)) {
            return false;
        }
    }
    for (u32 i = 0; i < DIVE_FISH_NUM; i++) {
        const SvFgName item(item::KIND_DIVE_FISH, i);
        if (!IsDonated(item)) {
            return false;
        }
    }
    return true;
}

// 0x0076E150 (name is ours)
bool SvMuseum::IsArtComplete() const
{
    for (u32 i = 0; i < PICTURE_NUM; i++) {
        const SvFgName item(item::KIND_PICTURE, i);
        if (!IsDonated(item)) {
            return false;
        }
    }
    for (u32 i = 0; i < SCULPTURE_NUM; i++) {
        const SvFgName item(item::KIND_SCULPTURE, i);
        if (!IsDonated(item)) {
            return false;
        }
    }
    return true;
}

// 0x0076DE84 (name is ours)
bool SvMuseum::IsInsectComplete() const
{
    for (u32 i = 0; i < INSECT_NUM; i++) {
        const SvFgName item(item::KIND_INSECT, i);
        if (!IsDonated(item)) {
            return false;
        }
    }
    return true;
}

// 0x0076DD28 (name is ours)
bool SvMuseum::IsFossilComplete() const
{
    for (u32 i = 0; i < FOSSIL_NUM; i++) {
        const SvFgName item(item::KIND_FOSSIL, i);
        if (!IsDonated(item)) {
            return false;
        }
    }
    return true;
}

// 0x0076E230 (name is ours)
s32 SvMuseum::GetFishPercent() const
{
    s32 donated = 0;
    for (u32 i = 0; i < FISH_NUM; i++) {
        const SvFgName item(item::KIND_FISH, i);
        if (IsDonated(item)) {
            donated++;
        }
    }
    for (u32 i = 0; i < DIVE_FISH_NUM; i++) {
        const SvFgName item(item::KIND_DIVE_FISH, i);
        if (IsDonated(item)) {
            donated++;
        }
    }
    return ToPercent(donated, FISH_NUM + DIVE_FISH_NUM);
}

// 0x0076E4C8 (name is ours)
s32 SvMuseum::GetInsectPercent() const
{
    s32 donated = 0;
    for (u32 i = 0; i < INSECT_NUM; i++) {
        const SvFgName item(item::KIND_INSECT, i);
        if (IsDonated(item)) {
            donated++;
        }
    }
    return ToPercent(donated, INSECT_NUM);
}

// 0x0076E44C (name is ours)
s32 SvMuseum::GetFossilPercent() const
{
    s32 donated = 0;
    for (u32 i = 0; i < FOSSIL_NUM; i++) {
        const SvFgName item(item::KIND_FOSSIL, i);
        if (IsDonated(item)) {
            donated++;
        }
    }
    return ToPercent(donated, FOSSIL_NUM);
}

// 0x0076E5CC (name is ours)
s32 SvMuseum::GetArtPercent() const
{
    s32 donated = 0;
    for (u32 i = 0; i < PICTURE_NUM; i++) {
        const SvFgName item(item::KIND_PICTURE, i);
        if (IsDonated(item)) {
            donated++;
        }
    }
    for (u32 i = 0; i < SCULPTURE_NUM; i++) {
        const SvFgName item(item::KIND_SCULPTURE, i);
        if (IsDonated(item)) {
            donated++;
        }
    }
    return ToPercent(donated, PICTURE_NUM + SCULPTURE_NUM);
}

// 0x00305B98 (name is ours)
u32 SvMuseum::CountDonatedInsects() const
{
    u32 donated = 0;
    for (u32 i = 0; i < INSECT_NUM; i++) {
        const SvFgName item(item::KIND_INSECT, i);
        if (IsDonated(item)) {
            donated++;
        }
    }
    return donated;
}

// 0x00305BEC (name is ours)
u32 SvMuseum::CountDonatedFish() const
{
    u32 donated = 0;
    for (u32 i = 0; i < FISH_NUM; i++) {
        const SvFgName item(item::KIND_FISH, i);
        if (IsDonated(item)) {
            donated++;
        }
    }
    for (u32 i = 0; i < DIVE_FISH_NUM; i++) {
        const SvFgName item(item::KIND_DIVE_FISH, i);
        if (IsDonated(item)) {
            donated++;
        }
    }
    return donated;
}

// 0x00305C84 (name is ours)
u32 SvMuseum::CountDonatedFossils() const
{
    u32 donated = 0;
    for (u32 i = 0; i < FOSSIL_NUM; i++) {
        const SvFgName item(item::KIND_FOSSIL, i);
        if (IsDonated(item)) {
            donated++;
        }
    }
    return donated;
}

// 0x0076DEE0
bool SvMuseum::HasDonationInRoom(u8 room)
{
    if (room >= stage::NAME_MUSEUM_INSECT_0 && room < stage::NAME_MUSEUM_INSECT_0 + 3) {
        for (u32 i = 0; i < INSECT_NUM; i++) {
            const SvFgName item(item::KIND_INSECT, i);
            if (item.GetMuseumRoomOfItem() == room && IsDonated(item)) {
                return true;
            }
        }
    } else if (room >= stage::NAME_MUSEUM_FISH_0 && room < stage::NAME_MUSEUM_FISH_0 + 3) {
        for (u32 i = 0; i < FISH_NUM; i++) {
            const SvFgName item(item::KIND_FISH, i);
            if (item.GetMuseumRoomOfItem() == room && IsDonated(item)) {
                return true;
            }
        }
        for (u32 i = 0; i < DIVE_FISH_NUM; i++) {
            const SvFgName item(item::KIND_DIVE_FISH, i);
            if (item.GetMuseumRoomOfItem() == room && IsDonated(item)) {
                return true;
            }
        }
    } else if (room >= stage::NAME_MUSEUM_FOSSIL_0 && room < stage::NAME_MUSEUM_FOSSIL_0 + 3) {
        for (u32 i = 0; i < FOSSIL_NUM; i++) {
            const SvFgName item(item::KIND_FOSSIL, i);
            if (item.GetMuseumRoomOfItem() == room && IsDonated(item)) {
                return true;
            }
        }
    } else if (room >= stage::NAME_MUSEUM_PICTURE_0 && room < stage::NAME_MUSEUM_PICTURE_0 + 2) {
        for (u32 i = 0; i < PICTURE_NUM; i++) {
            const SvFgName item(item::KIND_PICTURE, i);
            if (item.GetMuseumRoomOfItem() == room && IsDonated(item)) {
                return true;
            }
        }
        for (u32 i = 0; i < SCULPTURE_NUM; i++) {
            const SvFgName item(item::KIND_SCULPTURE, i);
            if (item.GetMuseumRoomOfItem() == room && IsDonated(item)) {
                return true;
            }
        }
    }
    return false;
}

// 0x006BD164
void Func6BD164(SvMuseum*, s32)
{
    // empty (in the original too)
}
