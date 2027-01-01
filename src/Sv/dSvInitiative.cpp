#include "Sv/dSvInitiative.h"

#include <string.h>

#include "Bs/dBsNpcMgrExtern.h"
#include "Player/dPlayerApi.h"
#include "Search/dSearchCand.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"
#include "event/event_Extern.h"
#include "netgame/netgame_Api.h"
#include "script/dScriptExtern.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "Sv/dSvTown.h"
#include "script/dWordPtrSv.h"

// The initiatives of a player (Meow Coupons of Welcome amiibo). In a new week the coupons of the completed initiatives are
// given and new ones are picked at random from those whose test of the info table passes; GetInitiative gives the four
// places of the list of the passport.

namespace {
// the meow coupons are counted up to it
const u32 MAX_COUPONS = 99999;

// (inline) the coupons of an initiative of a kind
inline u32 GetCouponsOfKind(u32 kind)
{
    switch (kind) {
    case SvInitiativeInfo::KIND_TUTORIAL:
        return 2;
    case SvInitiativeInfo::KIND_WEEKLY:
        return 3;
    case SvInitiativeInfo::KIND_DAILY_0:
        return 2;
    case SvInitiativeInfo::KIND_DAILY_1:
        return 1;
    default:
        return 0;
    }
}

// (inline) the progress has reached the goal
inline bool IsCompletedOf(const SvPlayerInitiative* initiative, u32 id)
{
    return SvGetInitiativeInfo(id)->goal <= initiative->initiativeProgress[id];
}

// (inline) AddProgress
inline void AddProgressOf(SvPlayerInitiative* initiative, u32 id, s32 value)
{
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return;
    }
    for (u32 i = 0; i < 4; i++) {
        if (id == SvInitiative::CouponKickoff || initiative->GetInitiative(i) == id) {
            SvEncValue progress(initiative->initiativeProgress[id]);
            if (value >= 0) {
                progress.Add(value, SvGetInitiativeInfo(id)->goal);
            } else {
                progress.Sub(value);
            }
            initiative->initiativeProgress[id] = progress.Get();
            return;
        }
    }
}

// (inline) the date becomes the Monday of its week (the day of the game: Func308EF0)
inline void ToMonday(nn::fnd::DateTimeParameters* date)
{
    time::Func308EF0(date);
    s32 days = nn::fnd::DAY_OF_WEEK_MONDAY - date->dayOfWeek;
    if (days > 0) {
        days = -6;
    }
    event::AddDays(date, days);
}

// (inline) the initiatives of the seven days of a list: each day one of the kind whose test passes on that day and that
// was not picked for an earlier day of the week (InGoodGracie and PyrotechnicPro first)
inline void PickDailyInitiatives(SvInitiativeWeek* week, u32 kind, const nn::fnd::DateTimeParameters& monday,
                                               u8 townSlot)
{
    SearchCand<SvInitiative::NUM> cand;
    for (s32 day = 0; day < 7; day++) {
        nn::fnd::DateTimeParameters date = monday;
        event::AddDays(&date, day);
        cand.Reset();
        for (s32 i = 0; i < SvInitiative::NUM; i++) {
            const u8 id = i;
            if (SvGetInitiativeInfo(id)->kind != kind || SvGetInitiativeInfo(id)->isAvailable == NULL ||
                !SvGetInitiativeInfo(id)->isAvailable(&date, townSlot)) {
                cand.Remove(id);
            }
        }
        for (s32 j = 0; j < day; j++) {
            nn::fnd::DateTimeParameters earlier = monday;
            event::AddDays(&earlier, j);
            cand.Remove(week->days[earlier.dayOfWeek]);
        }
        if (cand.IsSet(SvInitiative::InGoodGracie)) {
            week->days[date.dayOfWeek] = SvInitiative::InGoodGracie;
        } else if (cand.IsSet(SvInitiative::PyrotechnicPro)) {
            week->days[date.dayOfWeek] = SvInitiative::PyrotechnicPro;
        } else {
            week->days[date.dayOfWeek] = cand.Pick();
        }
        cand.Remove(week->days[date.dayOfWeek]);
    }
}

// (inline) the body of the constructor, Reset and Clear
inline void ClearInitiative(SvPlayerInitiative* initiative)
{
    time::SvTimeClear(&initiative->lastUpdate);
    std::memset(initiative->initiativeProgress, 0, sizeof(initiative->initiativeProgress));
    std::memset(initiative->initiativeFlags, 0, sizeof(initiative->initiativeFlags));
    initiative->weeklyInitiatives[0] = SvInitiative::None;
    initiative->weeklyInitiatives[1] = SvInitiative::None;
    std::memset(&initiative->dailyInitiatives[0], 0, sizeof(initiative->dailyInitiatives[0]));
    std::memset(&initiative->dailyInitiatives[1], 0, sizeof(initiative->dailyInitiatives[1]));
    initiative->tutorialInitiative = SvInitiative::SmallTalk2;
    for (u32 i = 0; i < 3; i++) {
        initiative->rideTheRailsTowns[i] = 0;
    }
    for (u32 i = 0; i < 5; i++) {
        initiative->hostTheMostTowns[i] = 0;
    }
    initiative->unk_0x19 = 0;
    initiative->unk_0x1A = 0;
}

inline void ClearInitiativeClear(SvPlayerInitiative* initiative)
{
    time::SvTimeClear(&initiative->lastUpdate);
    std::memset(initiative->initiativeProgress, 0, sizeof(initiative->initiativeProgress));
    std::memset(initiative->initiativeFlags, 0, sizeof(initiative->initiativeFlags));
    initiative->weeklyInitiatives[0] = SvInitiative::None;
    initiative->weeklyInitiatives[1] = SvInitiative::None;
    std::memset(&initiative->dailyInitiatives[0], 0, sizeof(initiative->dailyInitiatives[0]));
    std::memset(&initiative->dailyInitiatives[1], 0, sizeof(initiative->dailyInitiatives[1]));
    initiative->tutorialInitiative = 101;
    initiative->rideTheRailsTowns[0] = 0;
    initiative->rideTheRailsTowns[1] = 0;
    initiative->rideTheRailsTowns[2] = 0;
    initiative->hostTheMostTowns[0] = 0;
    initiative->hostTheMostTowns[1] = 0;
    initiative->hostTheMostTowns[2] = 0;
    initiative->hostTheMostTowns[3] = 0;
    initiative->hostTheMostTowns[4] = 0;
    initiative->unk_0x19 = 0;
    initiative->unk_0x1A = 0;
}

// (inline) a town is added to a list of towns of an initiative (each once, at most max)
inline void AddTown(SvPlayerInitiative* initiative, u32 id, u32* towns, s32 max, u32 town)
{
    for (s32 i = 0; i < 4; i++) {
        if (initiative->GetInitiative(i) != id) {
            continue;
        }
        u32* progress = &initiative->initiativeProgress[id];
        const s32 count = *progress;
        if (count >= max) {
            return;
        }
        for (s32 j = 0; j < count; j++) {
            if (towns[j] == town) {
                return;
            }
        }
        SvEncValue value(count);
        value.Add(1, SvGetInitiativeInfo(id)->goal);
        *progress = value.Get();
        towns[count] = town;
        return;
    }
}
} // namespace

// 0x0024AC74
void SvPlayerInitiative::SetStampShown(u32 id)
{
    if (!(initiativeFlags[id] & FLAG_STAMP_SHOWN)) {
        initiativeFlags[id] |= FLAG_STAMP_SHOWN;
    }
}

// 0x0024AC8C
u32 SvPlayerInitiative::CollectCoupons()
{
    u32 coupons = 0;
    for (s32 i = 0; i < SvInitiative::NUM; i++) {
        const u8 id = i;
        if (id == SvInitiative::None || !IsCompletedOf(this, id)) {
            continue;
        }
        u8* flags = &initiativeFlags[id];
        if (*flags & FLAG_COLLECTED) {
            continue;
        }
        *flags |= FLAG_COLLECTED;
        if (!(*flags & FLAG_CENSUS_COUNTED)) {
            *flags |= FLAG_CENSUS_COUNTED;
            GetCensus()->AddTownInitiativesCompleted(1);
        }
        coupons += GetCouponsOfKind(SvGetInitiativeInfo(id)->kind);
        if (coupons > MAX_COUPONS) {
            coupons = MAX_COUPONS;
        }
    }
    return coupons;
}

// 0x0024AD5C
void SvPlayerInitiative::SetFirstInitiative(const SvPlayer* player)
{
    const SvPlayerHouse* house = PlayerGetHouse(player);
    u8 id;
    if (house != NULL && house->GetLevel() >= 2) {
        id = SvInitiative::FashionForward;
    } else {
        id = SvInitiative::SmallTalk2;
    }
    tutorialInitiative = id;
}

// 0x0024AD90
void SvPlayerInitiative::Reset()
{
    ClearInitiative(this);
}

// 0x0024AE04
void SvPlayerInitiative::Clear()
{
    ClearInitiativeClear(this);
}

// 0x0024AE78
void SvPlayerInitiative::Update(SvPlayer* player, const nn::fnd::DateTimeParameters* date, u8 townSlot)
{
    nn::fnd::DateTimeParameters day = *date;
    ToMonday(&day);
    const s64 week = time::ToTime(day);
    const nn::fnd::DateTimeParameters monday = time::ToParameters(week);

    bool isNewWeek = true;
    bool isFirst = false;
    if (time::SvTimeIsValid(&lastUpdate)) {
        const nn::fnd::DateTimeParameters last = time::SvTimeToParameters(&lastUpdate);
        nn::fnd::DateTimeParameters lastDay = last;
        ToMonday(&lastDay);
        if (time::ToTime(lastDay) == week) {
            isNewWeek = false;
        }
    } else if (player != NULL && !player->playerFlags.unk_0x12_1) {
        isFirst = true;
    }
    time::SvTimeSet(&lastUpdate, *date);
    time::SvTimeNormalize(&lastUpdate);

    // the initiatives that the state of the town completes
    SvEmoticons* emotes = &player->emotes;
    for (s32 i = 0; i < SvInitiative::NUM; i++) {
        const u8 id = i;
        switch (id) {
        case SvInitiative::ArtAppreciation:
            if (GetGardenPlus()->data.townData.museum.IsArtComplete()) {
                AddProgressOf(this, id, SvGetInitiativeInfo(id)->goal);
            }
            break;
        case SvInitiative::BugBoost:
            if (GetGardenPlus()->data.townData.museum.IsInsectComplete()) {
                AddProgressOf(this, id, SvGetInitiativeInfo(id)->goal);
            }
            break;
        case SvInitiative::FishItForward:
            if (GetGardenPlus()->data.townData.museum.IsFishComplete()) {
                AddProgressOf(this, id, SvGetInitiativeInfo(id)->goal);
            }
            break;
        case SvInitiative::FossilBoss:
            if (GetGardenPlus()->data.townData.museum.IsFossilComplete()) {
                AddProgressOf(this, id, SvGetInitiativeInfo(id)->goal);
            }
            break;
        case SvInitiative::JokesOnYou:
            if (emotes->HasAllReactions()) {
                AddProgressOf(this, id, SvGetInitiativeInfo(id)->goal);
            }
            break;
        case SvInitiative::PaybackTime: {
            u32* progress = &initiativeProgress[id];
            if (player->GetDebt() + *progress < SvGetInitiativeInfo(id)->goal) {
                AddProgressOf(this, id, SvGetInitiativeInfo(id)->goal - player->GetDebt() - *progress);
            }
            break;
        }
        case SvInitiative::PublicWorks:
            if (NextPwpAccessor::Get()->GetRemainingBells() == 0) {
                AddProgressOf(this, id, SvGetInitiativeInfo(id)->goal);
            }
            break;
        default:
            break;
        }
    }
    if (!isNewWeek) {
        return;
    }

    // the coupons of the last week; then all but the tutorial start again
    for (s32 i = 0; i < SvInitiative::NUM; i++) {
        const u8 id = i;
        if (SvGetInitiativeInfo(id)->kind == SvInitiativeInfo::KIND_TUTORIAL || id == SvInitiative::None) {
            continue;
        }
        if (!IsCompletedOf(this, id)) {
            continue;
        }
        u8* flags = &initiativeFlags[id];
        if (*flags & FLAG_COLLECTED) {
            continue;
        }
        *flags |= FLAG_COLLECTED;
        player->meowCouponData.unk_0x8[0].Add(GetCouponsOfKind(SvGetInitiativeInfo(id)->kind), MAX_COUPONS);
        if (!(*flags & FLAG_STAMP_SHOWN)) {
            GetCensus()->AddTownInitiativesCompletedForSlot(townSlot, 1);
        }
    }
    for (s32 i = 0; i < SvInitiative::NUM; i++) {
        if (SvGetInitiativeInfo(static_cast<u8>(i))->kind != SvInitiativeInfo::KIND_TUTORIAL) {
            initiativeProgress[i] = 0;
            initiativeFlags[i] = 0;
        }
    }

    // the two of the week (Salmon first)
    {
        SearchCand<SvInitiative::NUM> cand;
        cand.Reset();
        for (s32 i = 0; i < SvInitiative::NUM; i++) {
            const u8 id = i;
            if (SvGetInitiativeInfo(id)->kind != SvInitiativeInfo::KIND_WEEKLY ||
                SvGetInitiativeInfo(id)->isAvailable == NULL || !SvGetInitiativeInfo(id)->isAvailable(&monday, townSlot)) {
                cand.Remove(i);
            }
        }
        // (the result is not used)
        cand.Pick();
        for (s32 i = 0; i < 2; i++) {
            if (cand.IsSet(SvInitiative::Salmon)) {
                weeklyInitiatives[i] = SvInitiative::Salmon;
            } else {
                weeklyInitiatives[i] = cand.Pick();
            }
            cand.Remove(weeklyInitiatives[i]);
        }
    }
    PickDailyInitiatives(&dailyInitiatives[0], SvInitiativeInfo::KIND_DAILY_0, monday, townSlot);
    PickDailyInitiatives(&dailyInitiatives[1], SvInitiativeInfo::KIND_DAILY_1, monday, townSlot);

    // the first week of a new player: one of four for today
    if (isFirst) {
        SearchCand<SvInitiative::NUM> cand;
        cand.Clear();
        cand.Add(SvInitiative::ShellingOut);
        cand.Add(SvInitiative::CashForClutter);
        cand.Add(SvInitiative::LocalFruit);
        cand.Add(SvInitiative::GoodFit);
        dailyInitiatives[1].days[date->dayOfWeek] = cand.Pick();
    }
}

// 0x0024BA04
void SvPlayerInitiative::AddProgress(u32 id, s32 value)
{
    AddProgressOf(this, id, value);
}

// 0x0024BABC
void SvPlayerInitiative::AddRideTheRailsTown(u32 town)
{
    AddTown(this, SvInitiative::RideTheRails, rideTheRailsTowns, 3, town);
}

// 0x0024BBBC
void SvPlayerInitiative::SetCensusCounted(u32 id)
{
    if (!(initiativeFlags[id] & FLAG_CENSUS_COUNTED)) {
        initiativeFlags[id] |= FLAG_CENSUS_COUNTED;
        GetCensus()->AddTownInitiativesCompleted(1);
    }
}

// 0x0024BBEC
void SvPlayerInitiative::AddHostTheMostTown(u32 town)
{
    AddTown(this, SvInitiative::HostTheMost, hostTheMostTowns, 5, town);
}

// 0x0024BCEC
SvPlayerInitiative::SvPlayerInitiative()
{
    ClearInitiative(this);
}

// 0x00716500
u32 SvPlayerInitiative::GetInitiative(u32 index) const
{
    const SvPlayer* owner = NULL;
    for (s32 i = 0; i < 8; i++) {
        const SvPlayer* player = SvGetPlayer(static_cast<PlayerSaveNumber>(static_cast<u8>(i)));
        if (player != NULL && &player->initiative == this) {
            owner = player;
        }
    }
    if (owner == NULL || !owner->playerInfo.IsValid() || !time::SvTimeIsValid(&lastUpdate)) {
        return SvInitiative::None;
    }
    if (SvGetInitiativeInfo(SvInitiative::CouponKickoff)->goal > initiativeProgress[SvInitiative::CouponKickoff] &&
        !owner->playerFlags.stampExplained) {
        if (index == 0) {
            return tutorialInitiative;
        }
        return SvInitiative::None;
    }
    if (!owner->playerFlags.couponKickoffExplained) {
        if (index == 0) {
            return tutorialInitiative;
        }
        if (index == 1) {
            return SvInitiative::CouponKickoff;
        }
        return SvInitiative::None;
    }
    switch (index) {
    case 0:
        return dailyInitiatives[1].days[time::SvTimeGetWeekday(&lastUpdate)];
    case 1:
        return dailyInitiatives[0].days[time::SvTimeGetWeekday(&lastUpdate)];
    case 2:
        return weeklyInitiatives[0];
    case 3:
        return weeklyInitiatives[1];
    default:
        return SvInitiative::None;
    }
}

// 0x0071663C
u32 SvPlayerInitiative::CountPendingCoupons() const
{
    u32 coupons = 0;
    for (s32 i = 0; i < SvInitiative::NUM; i++) {
        const u8 id = i;
        if (id == SvInitiative::None || !IsCompletedOf(this, id) || (initiativeFlags[id] & FLAG_COLLECTED)) {
            continue;
        }
        coupons += GetCouponsOfKind(SvGetInitiativeInfo(id)->kind);
    }
    return coupons;
}

// 0x007166D8
u32 SvPlayerInitiative::GetCoupons(u32 id) const
{
    return GetCouponsOfKind(SvGetInitiativeInfo(id)->kind);
}

// 0x00716714
u32 SvPlayerInitiative::CountCompletedTutorials() const
{
    u32 count = 0;
    for (s32 i = 0; i < SvInitiative::NUM; i++) {
        const u8 id = i;
        if (SvGetInitiativeInfo(id)->kind == SvInitiativeInfo::KIND_TUTORIAL && IsCompletedOf(this, id)) {
            count++;
        }
    }
    return count;
}

// 0x0071676C
bool SvPlayerInitiative::IsTutorialCollected() const
{
    s32 count = 0;
    for (s32 i = 0; i < SvInitiative::NUM; i++) {
        const u8 id = i;
        if (SvGetInitiativeInfo(id)->kind == SvInitiativeInfo::KIND_TUTORIAL && IsCompletedOf(this, id)) {
            count++;
        }
    }
    return count >= 1 && (initiativeFlags[tutorialInitiative] & FLAG_COLLECTED);
}

// 0x007167E8
bool SvPlayerInitiative::IsCompleted(u32 id) const
{
    return IsCompletedOf(this, id);
}

// 0x00716818
bool SvPlayerInitiative::IsOffered(u32 id) const
{
    switch (SvGetInitiativeInfo(id)->kind) {
    case SvInitiativeInfo::KIND_TUTORIAL:
        return tutorialInitiative == id;
    case SvInitiativeInfo::KIND_WEEKLY:
        return weeklyInitiatives[0] == id || weeklyInitiatives[1] == id;
    case SvInitiativeInfo::KIND_DAILY_0:
        for (s32 i = 0; i < 7; i++) {
            if (dailyInitiatives[0].days[i] == id) {
                return true;
            }
        }
        return false;
    case SvInitiativeInfo::KIND_DAILY_1:
        for (s32 i = 0; i < 7; i++) {
            if (dailyInitiatives[1].days[i] == id) {
                return true;
            }
        }
        return false;
    default:
        return false;
    }
}

// 0x0027ABB4 (name is ours)
void SvPlayerData::UpdateInitiatives(const nn::fnd::DateTimeParameters* date)
{
    for (u32 i = 0; i < 4; i++) {
        SvPlayer* player = &players[i];
        if (player->playerInfo.IsValid()) {
            player->UpdateInitiative(date, static_cast<u8>(i));
        }
    }
}

// The update of the initiatives of a player is Thumb code.
#pragma thumb

// ---- the messages of the bulletin board (SvBulletinBoardMessage; the original builds the words with copies of the
// WordPtrSv constructors for 9 (0x00318378) and 193 (0x0081FDA0) characters) ----

// 0x001186E4
void SvBulletinBoardMessage::Func1186E4(const script::IWord* town)
{
    script::WordPtrSv word(townName);
    if (town != NULL) {
        static_cast<script::IWord&>(word).Copy(*town);
    } else {
        static_cast<script::IWord&>(word).Clear();
    }
}

// 0x00118714
void SvBulletinBoardMessage::Func118714(const script::IWord* name)
{
    script::WordPtrSv word(playerName);
    if (name != NULL) {
        static_cast<script::IWord&>(word).Copy(*name);
    } else {
        static_cast<script::IWord&>(word).Clear();
    }
}

// 0x00118742
void SvBulletinBoardMessage::Func118742()
{
    SetBits16(&usedFlag, 0x40);
}

// 0x00118750
void SvBulletinBoardMessage::Func118750(const nn::fnd::DateTimeParameters* date)
{
    std::memset(static_cast<void*>(this), 0, sizeof(*this));
    usedFlag = 1;
    event::Func30F6DC(&messageDate, date);
}

// 0x00118774
void SvBulletinBoardMessage::Func118774()
{
    std::memset(static_cast<void*>(this), 0, sizeof(*this));
}

// (the bits 2 << saveNo of the four players)
// 0x00118788
void SvBulletinBoardMessage::Func118788(u32 saveNo)
{
    const u16 bit = 2 << saveNo;
    if (bit == 2 || bit == 4 || bit == 8 || bit == 16) {
        SetBits16(&usedFlag, bit);
    }
}

// 0x001187AA
script::WordPtrSv SvBulletinBoardMessage::GetMessage()
{
    return script::WordPtrSv(message, 0xC1);
}

// 0x001187BC
void SvBulletinBoardMessage::Func1187BC()
{
    SetBits16(&usedFlag, 0x20);
}

// 0x001187CC (name is ours)
void SvPlayer::UpdateInitiative(const nn::fnd::DateTimeParameters* date, u8 townSlot)
{
    initiative.Update(this, date, townSlot);
}

#pragma arm
