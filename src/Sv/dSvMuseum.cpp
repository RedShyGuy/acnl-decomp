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
// (inline) the place of an item of a donated kind in the arrays (-1 for other kinds)
inline s32 GetFirstPlace(u8 kind)
{
    switch (kind) {
    case item::KIND_FOSSIL:
        return SvMuseum::FOSSIL_FIRST;
    case item::KIND_INSECT:
        return SvMuseum::INSECT_FIRST;
    case item::KIND_FISH:
        return SvMuseum::FISH_FIRST;
    case item::KIND_DIVE_FISH:
        return SvMuseum::DIVE_FISH_FIRST;
    case item::KIND_PICTURE:
        return SvMuseum::PICTURE_FIRST;
    case item::KIND_SCULPTURE:
        return SvMuseum::SCULPTURE_FIRST;
    }
    return -1;
}

// (inline) all items of a kind are donated
inline bool IsKindComplete(const SvMuseum* museum, u8 kind, u32 count)
{
    for (u32 i = 0; i < count; i++) {
        const SvFgName item(kind, i);
        if (museum->GetDonor(item) == 0) {
            return false;
        }
    }
    return true;
}

// (inline) the number of donated items of a kind
inline s32 CountDonated(const SvMuseum* museum, u8 kind, u32 count)
{
    s32 donated = 0;
    for (u32 i = 0; i < count; i++) {
        const SvFgName item(kind, i);
        if (museum->GetDonor(item) != 0) {
            donated++;
        }
    }
    return donated;
}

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

// (inline) the donor of the items of a kind of a player is replaced
inline void RemoveDonor(SvMuseum* museum, u8 kind, u32 count, u32 donor)
{
    for (u32 i = 0; i < count; i++) {
        const SvFgName item(kind, i);
        if (museum->GetDonor(item) == donor) {
            museum->SetFormerDonor(item);
        }
    }
}

// (inline) the item gets the donor and the date of today
inline void SetDonation(SvMuseum* museum, u32 place)
{
    museum->donations[place] = SvGetPlayerSaveNo() + 1;
    SvDate date;
    event::Func30F6DC(&date, time::GetCurrentDate());
    museum->donationDates[place] = date;
}
} // namespace

// 0x006BCCBC (name is ours)
void SvMuseum::RemovePlayer(u32 saveNo)
{
    const u32 donor = (saveNo & 3) + 1;
    RemoveDonor(this, item::KIND_FOSSIL, 67, donor);
    RemoveDonor(this, item::KIND_FISH, 72, donor);
    RemoveDonor(this, item::KIND_DIVE_FISH, 30, donor);
    RemoveDonor(this, item::KIND_INSECT, 72, donor);
    RemoveDonor(this, item::KIND_PICTURE, 25, donor);
    RemoveDonor(this, item::KIND_SCULPTURE, 8, donor);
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

// 0x0070CCD8 (name is ours)
bool SvMuseumExhibit::HasOwner() const
{
    return playerIndex >= 0;
}

// 0x001B65D8 (name is ours)
char16* SvMuseumExhibit::GetTitle()
{
    return exhibitTitle;
}

// 0x0070CCE8 (name is ours)
const char16* SvMuseumExhibit::GetTitle() const
{
    return exhibitTitle;
}

// 0x001B65BC (name is ours)
script::WordPtrSv SvMuseumExhibit::MakeTitleWordPtr(char16* title)
{
    return script::WordPtrSv(title, TITLE_LENGTH);
}

// 0x0070CD8C (name is ours)
script::WordCPtrSv SvMuseumExhibit::MakeTitleWordCPtr(const char16* title)
{
    return script::WordCPtrSv(title, TITLE_LENGTH);
}

// 0x006BCF04 (name is ours)
void SvMuseum::ClearDonations()
{
    for (s32 i = 0; i < 67; i++) {
        donationDates[FOSSIL_FIRST + i] = SvDate();
        donations[FOSSIL_FIRST + i] = 0;
    }
    for (s32 i = 0; i < 72; i++) {
        donationDates[FISH_FIRST + i] = SvDate();
        donations[FISH_FIRST + i] = 0;
    }
    for (s32 i = 0; i < 30; i++) {
        donationDates[DIVE_FISH_FIRST + i] = SvDate();
        donations[DIVE_FISH_FIRST + i] = 0;
    }
    for (s32 i = 0; i < 72; i++) {
        donationDates[INSECT_FIRST + i] = SvDate();
        donations[INSECT_FIRST + i] = 0;
    }
    for (s32 i = 0; i < 25; i++) {
        donationDates[PICTURE_FIRST + i] = SvDate();
        donations[PICTURE_FIRST + i] = 0;
    }
    for (s32 i = 0; i < 8; i++) {
        donationDates[SCULPTURE_FIRST + i] = SvDate();
        donations[SCULPTURE_FIRST + i] = 0;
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
    const s32 first = GetFirstPlace(kind);
    if (first >= 0) {
        donations[first + index] = DONOR_FORMER;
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
        SetDonation(this, FOSSIL_FIRST + index);
        IsKindComplete(this, item::KIND_FOSSIL, 67);
        break;
    case item::KIND_INSECT:
        SetDonation(this, INSECT_FIRST + index);
        IsKindComplete(this, item::KIND_INSECT, 72);
        break;
    case item::KIND_FISH:
        SetDonation(this, FISH_FIRST + index);
        IsFishComplete();
        break;
    case item::KIND_DIVE_FISH:
        SetDonation(this, DIVE_FISH_FIRST + index);
        IsFishComplete();
        break;
    case item::KIND_PICTURE:
        SetDonation(this, PICTURE_FIRST + index);
        IsArtComplete();
        break;
    case item::KIND_SCULPTURE:
        SetDonation(this, SCULPTURE_FIRST + index);
        IsArtComplete();
        break;
    default:
        return;
    }
    // (the whole museum; what followed was removed)
    if (IsArtComplete() && IsFishComplete() && IsKindComplete(this, item::KIND_INSECT, 72)) {
        IsKindComplete(this, item::KIND_FOSSIL, 67);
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
    const s32 first = GetFirstPlace(kind);
    if (first < 0) {
        return 0;
    }
    return donations[first + index];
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
    const s32 first = GetFirstPlace(kind);
    if (first < 0) {
        return false;
    }
    return donations[first + index] != 0;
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
    return IsKindComplete(this, item::KIND_FISH, 72) && IsKindComplete(this, item::KIND_DIVE_FISH, 30);
}

// 0x0076E150 (name is ours)
bool SvMuseum::IsArtComplete() const
{
    return IsKindComplete(this, item::KIND_PICTURE, 25) && IsKindComplete(this, item::KIND_SCULPTURE, 8);
}

// 0x0076DE84 (name is ours)
bool SvMuseum::IsInsectComplete() const
{
    return IsKindComplete(this, item::KIND_INSECT, 72);
}

// 0x0076DD28 (name is ours)
bool SvMuseum::IsFossilComplete() const
{
    return IsKindComplete(this, item::KIND_FOSSIL, 67);
}

// 0x0076E230 (name is ours)
s32 SvMuseum::GetFishPercent() const
{
    const s32 donated = CountDonated(this, item::KIND_FISH, 72) + CountDonated(this, item::KIND_DIVE_FISH, 30);
    return ToPercent(donated, 102);
}

// 0x0076E4C8 (name is ours)
s32 SvMuseum::GetInsectPercent() const
{
    return ToPercent(CountDonated(this, item::KIND_INSECT, 72), 72);
}

// 0x0076E44C (name is ours)
s32 SvMuseum::GetFossilPercent() const
{
    return ToPercent(CountDonated(this, item::KIND_FOSSIL, 67), 67);
}

// 0x0076E5CC (name is ours)
s32 SvMuseum::GetArtPercent() const
{
    const s32 donated = CountDonated(this, item::KIND_PICTURE, 25) + CountDonated(this, item::KIND_SCULPTURE, 8);
    return ToPercent(donated, 33);
}

// 0x001B63C4 (name is ours)
SvMyDesign* SvMuseumExhibit::GetPoster()
{
    return &exhibitPoster;
}

// 0x001B63CC (name is ours)
void SvMuseumExhibit::SetPlayerIndex(s8 index)
{
    playerIndex = index;
}

// 0x001B63DC (name is ours)
void SvMuseumExhibit::SetDefault()
{
    playerIndex = -1;
    museumRoom.Clear();
    exhibitPoster.Clear();
    std::memset(exhibitTitle, 0, sizeof(exhibitTitle));
    {
        const SvFgName wall(static_cast<SvFgName::ID>(SvFgName::NAME_EXHIBIT_ROOM_WALL));
        const SvFgName floor(static_cast<SvFgName::ID>(SvFgName::NAME_EXHIBIT_ROOM_FLOOR));
        museumRoom.SetWallpaper(wall);
        museumRoom.SetFlooring(floor);
    }
    exhibitPoster.ResetToTemplate(19);
    UpdateDesignTexturesEntry(&exhibitPoster);
    {
        script::WordRes word;
        script::StrMgr::s_pInstance->Find(&word, "STR_Common", STR_COMMON_NO_TITLE);
        script::WordPtrSv title(exhibitTitle, TITLE_LENGTH);
        static_cast<script::IWord&>(title).Copy(word);
    }
    const SvFgName wall(static_cast<SvFgName::ID>(SvFgName::NAME_EXHIBIT_ROOM_WALL));
    const SvFgName floor(static_cast<SvFgName::ID>(SvFgName::NAME_EXHIBIT_ROOM_FLOOR));
    museumRoom.SetWallpaper(wall);
    museumRoom.SetFlooring(floor);
    museumRoom.flags.roomSize = 4;
}

// 0x001B6538 (name is ours)
void SvMuseumExhibit::Clear()
{
    playerIndex = -1;
    museumRoom.Clear();
    exhibitPoster.Clear();
    char16* title = exhibitTitle;
    std::memset(title, 0, sizeof(exhibitTitle));
    const SvFgName wall(static_cast<SvFgName::ID>(SvFgName::NAME_EXHIBIT_ROOM_WALL));
    const SvFgName floor(static_cast<SvFgName::ID>(SvFgName::NAME_EXHIBIT_ROOM_FLOOR));
    museumRoom.SetWallpaper(wall);
    museumRoom.SetFlooring(floor);
}

// 0x001B65E4 (name is ours)
SvMuseumExhibit::SvMuseumExhibit()
{
    Clear();
}

// 0x001B63D4 (name is ours)
SvRoom* SvMuseumExhibit::GetRoom()
{
    return &museumRoom;
}

namespace {
// (inline) an item of the kind (index 0..num-1) that is shown in the room has a donation
inline bool HasDonationOfKindInRoom(const SvMuseum* museum, u8 kind, u32 num, u8 room)
{
    for (u32 i = 0; i < num; i++) {
        const SvFgName item(kind, i);
        if (item.GetMuseumRoomOfItem() == room && museum->GetDonor(item) != 0) {
            return true;
        }
    }
    return false;
}

// (inline) the number of donated items of a kind (as in dSvMuseum.cpp)
inline u32 CountDonatedOfKind(const SvMuseum* museum, u8 kind, u32 count)
{
    u32 donated = 0;
    for (u32 i = 0; i < count; i++) {
        const SvFgName item(kind, i);
        if (museum->GetDonor(item) != 0) {
            donated++;
        }
    }
    return donated;
}
} // namespace

// 0x00305B98 (name is ours)
u32 SvMuseum::CountDonatedInsects() const
{
    return CountDonatedOfKind(this, item::KIND_INSECT, 72);
}

// 0x00305BEC (name is ours)
u32 SvMuseum::CountDonatedFish() const
{
    const u32 fish = CountDonatedOfKind(this, item::KIND_FISH, 72);
    return fish + CountDonatedOfKind(this, item::KIND_DIVE_FISH, 30);
}

// 0x00305C84 (name is ours)
u32 SvMuseum::CountDonatedFossils() const
{
    return CountDonatedOfKind(this, item::KIND_FOSSIL, 67);
}

// 0x0076DEE0
bool SvMuseum::HasDonationInRoom(u8 room)
{
    if (room >= stage::NAME_MUSEUM_INSECT_0 && room < stage::NAME_MUSEUM_INSECT_0 + 3) {
        return HasDonationOfKindInRoom(this, item::KIND_INSECT, 72, room);
    }
    if (room >= stage::NAME_MUSEUM_FISH_0 && room < stage::NAME_MUSEUM_FISH_0 + 3) {
        return HasDonationOfKindInRoom(this, item::KIND_FISH, 72, room) ||
               HasDonationOfKindInRoom(this, item::KIND_DIVE_FISH, 30, room);
    }
    if (room >= stage::NAME_MUSEUM_FOSSIL_0 && room < stage::NAME_MUSEUM_FOSSIL_0 + 3) {
        return HasDonationOfKindInRoom(this, item::KIND_FOSSIL, 67, room);
    }
    if (room >= stage::NAME_MUSEUM_PICTURE_0 && room < stage::NAME_MUSEUM_PICTURE_0 + 2) {
        return HasDonationOfKindInRoom(this, item::KIND_PICTURE, 25, room) ||
               HasDonationOfKindInRoom(this, item::KIND_SCULPTURE, 8, room);
    }
    return false;
}

// 0x006BD164
void Func6BD164(SvMuseum*, s32)
{
    // empty (in the original too)
}
