// The shop of the Nooklings (SvShopZakka, the first shop of the shops of the town): ARM and Thumb code
// like the original dSvShopZakka.cpp (#pragma thumb). All names but the class names are ours.

#include "Sv/dSvTown.h"

#include "field/dFdInfo.h"
#include "Other/dOrderList.h"
#include "ftr/dFtrApi.h"
#include "field/dField.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Item/item_Api.h"
#include "Sv/dSvProcExtern.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "fgobj/fgobj_Api.h"
#include "event/event_Extern.h"
#include "script/dScriptExtern.h"
#include "stage/stage_Api.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "Sv/dSvPlayer.h"
#include "Ac/dAcFtr.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Sv/dSvNpc.h"
#include "Bs/dBsGrowUpExtern.h"
#include "Player/dPlayerWork.h"
#include "Other/dHelpers30.h"
#include "Other/dNoticeLoadAdapt.h"
#include <string.h>
#include "Other/dRegion.h"
#include "event/event_Api.h"
#include "hha/dHha.h"
#include "netgame/dGameFunctions.h"
#include "script/dMailPhrase.h"
#include "script/dWordFix.h"

namespace {

// the notice of a renewal (the date of the renewal is the month and day word)
// RTTI N40_GLOBAL__N__16_dSvShopZakka_cpp_9075ecaf13NoticeRenewalE
// vtable 0x00890798 (vptr 0x008907A0)
class NoticeRenewal : public NoticeLoadAdapt
{
public:
    ~NoticeRenewal();

    // the message is written with this receiver (Begin, the words, Load, End); true: written
    bool Write(SvBulletinBoardMessage* message, const char* file, s32 label, const nn::fnd::DateTimeParameters* date,
               const script::IWord* name, const script::IWord* town); // 0x0010BEB4 (Thumb)
};

// the notice of the time service, the half price sale of the day (the hour is the word of the tag 4/16)
// RTTI N40_GLOBAL__N__16_dSvShopZakka_cpp_9075ecaf17NoticeTimeServiceE
// vtable 0x0089083C (vptr 0x00890844)
class NoticeTimeService : public NoticeLoadAdapt
{
public:
    ~NoticeTimeService();

    bool Write(SvBulletinBoardMessage* message, const char* file, s32 label, const nn::fnd::DateTimeParameters* date,
               const script::IWord* name, const script::IWord* town); // 0x0010BF44 (Thumb)
};

// RTTI N40_GLOBAL__N__16_dSvShopZakka_cpp_9075ecaf16NoticeEyecatcherE
// vtable 0x008908E0 (vptr 0x008908E8)
class NoticeEyecatcher : public NoticeLoadAdapt
{
public:
    ~NoticeEyecatcher();
};

} // namespace

namespace {
// the items of the bulletin board of the Nooklings (the labels are the level + 5, + 8 or the time service labels)
const char* const NOTICE_FILE = "BBS_Kodanuki";

// the bells spent that end a level / the value of a level after a renewal (unk_0x10)
// 0x00890760
const u32 s_SpentLimits[5] = {12000, 25000, 50000, 100000, 100000};
// 0x00890774
const s32 s_RenewalValues[5] = {7, 10, 21, 30, 0};

// (inline) the item of a place: the sold-out sign when it is bought
inline SvFgName GetShopItem(const SvShopZakka* shop, u32 index)
{
    if (shop->unk_0x80[index]) {
        if (shop->nooklingsItems[index].Func303BD4()) {
            return SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_NOOKLINGS_SOLD_OUT_SIGN_WALL));
        }
        return SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_GENERAL_SOLD_OUT_SIGN));
    }
    return shop->nooklingsItems[index];
}

// (inline) the days from a time to today (the date of Func3004A8)
inline s32 GetDaysToToday(const SvTime* time)
{
    nn::fnd::DateTimeParameters now;
    time::Func3004A8(&now);
    const nn::fnd::DateTimeParameters today = now;
    return time->Func303850(&today, 1, 1);
}

// (inline) the town flags of the save data
inline SvTownFlags* GetTownFlags()
{
    return &GetGardenData()->townData.townFlags;
}
} // namespace

// 0x001E5238 (name is ours)
void SvShopZakka::AddBellsSpent(u32 value)
{
    nooklingBellsSpent.Add(value, 0xFFFFFFFF);
    if (nooklingBellsSpent.Get() >= s_SpentLimits[nooklingState]) {
        nooklingBellsSpent.Set(s_SpentLimits[nooklingState]);
    }
}

// 0x001E5280 (name is ours)
void SvShopZakka::BuyItem(u32 stage, u32 index, s32 x, s32 z, bool isIgnoreMaster)
{
    if (index >= 24) {
        return;
    }
    const SvFgName item = GetShopItem(this, index);
    if (unk_0x80[index]) {
        return;
    }
    const SvFgName bought = nooklingsItems[index];
    const item::Kind kind = bought.GetKind();
    if (kind == item::KIND_PAPER || kind == item::KIND_MELODY_PAPER || kind == item::KIND_WRAPPING_PAPER) {
        return;
    }
    unk_0x80[index] = 1;
    if (unk_0x98 > 0) {
        unk_0x98--;
    }
    if (stage::GetCurrent() != static_cast<stage::Name>(stage)) {
        return;
    }
    if (item.Func30B658()) {
        if (item.Func303BD4()) {
            ftr::PutSoldOutSign(x, z, ftr::SOLD_OUT_SIGN_NOOKLINGS_WALL, isIgnoreMaster);
        } else {
            ftr::PutSoldOutSign(x, z, ftr::SOLD_OUT_SIGN_GENERAL, isIgnoreMaster);
        }
    } else {
        Field* field = FdInfo::GetCurrentField();
        if (field != NULL) {
            field->PlaceItem(SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_GENERAL_SOLD_OUT_SIGN)), x, z, 0);
            fgobj::RefreshUnit(x, z, true);
        }
    }
}

// 0x001E545C (name is ours)
void SvShopZakka::Upgrade(u8 level)
{
    if (!time::SvTimeIsValid(&renovationDate)) {
        time::SvTimeSetNow(&renovationDate);
        time::SvTimeNormalize(&renovationDate);
        time::SvTimeAddDays(&renovationDate, -1);
    }
    nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&renovationDate);
    event::AddDays(&date, 1);
    SvDate day;
    event::Func30F6DC(&day, &date);
    nooklingStateUnknown = level;
    nooklingBellsSpent.Set(0);
    nooklingState = level;
    unk_0x10 = s_RenewalValues[nooklingState];
    unk_0x98 = 0;
    for (u32 i = 0; i < 4; i++) {
        SvPlayer* player = SvGetPlayer(static_cast<PlayerSaveNumber>(i));
        if (player != NULL && player->playerInfo.IsValid()) {
            player->playerFlags.unk_0x7_4 = 0;
            player->playerFlags.unk_0x7_5 = 0;
        }
    }
    switch (level) {
    case 0:
        if (GetGardenPlus()->data.townData.shops.leif.unlockStatus != 0) {
            GetGardenData()->townData.shops.leif.Func30607C(0);
        }
        unk_0x98 = 15;
        break;
    case 1:
        GetTownFlags()->unk_0x2_5 = 1;
        GetGardenData()->townData.history.AddKind(SvTownHistory::KIND_TT_MART, &day);
        break;
    case 2:
        GetTownFlags()->unk_0x2_6 = 1;
        GetGardenData()->townData.history.AddKind(SvTownHistory::KIND_SUPER_TT, &day);
        break;
    case 3:
        if (GetGardenPlus()->data.townData.shops.leif.unlockStatus != 3) {
            GetGardenData()->townData.shops.leif.Func30607C(3);
        }
        GetTownFlags()->unk_0x2_7 = 1;
        GetGardenData()->townData.history.AddKind(SvTownHistory::KIND_TIY, &day);
        break;
    case 4:
        if (GetGardenPlus()->data.townData.shops.leif.unlockStatus != 4) {
            GetGardenData()->townData.shops.leif.Func30607C(4);
        }
        GetTownFlags()->unk_0x3_0 = 1;
        GetGardenData()->townData.history.AddKind(SvTownHistory::KIND_TT_EMPORIUM, &day);
        break;
    }
    NoticeRenewal notice;
    SvBulletinBoardMessage message;
    notice.Write(&message, NOTICE_FILE, nooklingStateUnknown + 8, &date, NULL, NULL);
    GetGardenData()->townData.bulletinBoard.Func302120(&message);
}

// 0x001E57AC (name is ours)
void SvShopZakka::UpdateUpgrade(s32 days)
{
    if (days == 0) {
        return;
    }
    if (days > 0) {
        unk_0x10 = days > unk_0x10 ? 0 : unk_0x10 - days;
    }
    if (nooklingState == 3 && nooklingBellsSpent.Get() >= 70000) {
        GetTownFlags()->unk_0x1_0 = 1;
    }
    if (nooklingState == nooklingStateUnknown && nooklingState < 4 && unk_0x10 <= 0) {
        const u32 spent = nooklingBellsSpent.Get();
        if (spent >= s_SpentLimits[nooklingState] || (nooklingState == 0 && unk_0x98 <= 0)) {
            bool isRenewed = true;
            switch (nooklingState) {
            case 0:
                isRenewed = GetGardenPlus()->data.townData.townFlags.unk_0x1_1;
                break;
            case 1: {
                const SvTownShops* shops = &GetGardenData()->townData.shops;
                isRenewed = shops->leif.unlockStatus >= 2 && shops->leif.unk_0x0 >= 10;
                break;
            }
            case 3:
                isRenewed = (reinterpret_cast<const u8*>(&GetGardenPlus()->data.townData.townFlags)[0] >> 5) >= 4;
                break;
            }
            if (isRenewed) {
                nooklingStateUnknown = nooklingState + 1;
                time::SvTimeSetNow(&renovationDate);
                time::SvTimeAddDays(&renovationDate, 1);
                time::SvTimeNormalize(&renovationDate);
                goto renewed;
            }
        }
    }
    if (nooklingState != nooklingStateUnknown) {
        if (days < 0) {
            time::SvTimeSetNow(&renovationDate);
            time::SvTimeNormalize(&renovationDate);
        } else if (renovationDate.Func303850(time::GetCurrentDate(), 1, 1) > 0) {
            Upgrade(nooklingStateUnknown);
        }
    }
renewed:
    if (nooklingState == nooklingStateUnknown) {
        SvTime time = renovationDate;
        if (time::SvTimeIsValid(&time) && (days < 0 || GetDaysToToday(&renovationDate) >= 2)) {
            time::SvTimeClear(&renovationDate);
        }
    }
}

// 0x001E5A28 (name is ours)
void SvShopZakka::UpdateDay(s32 days)
{
    UpdateUpgrade(days);
    if (days == 0) {
        return;
    }
    bool isStarted = false;
    if (!GetGardenPlus()->data.townData.townFlags.unk_0x0_0) {
        bool isOpen = true;
        SvTime time = renovationDate;
        if (time::SvTimeIsValid(&time)) {
            nn::fnd::DateTimeParameters now;
            time::Func3004A8(&now);
            const nn::fnd::DateTimeParameters today = now;
            time = renovationDate;
            if (time.Func303850(&today, 1, 1) == -1) {
                isOpen = false;
            }
        }
        if (isOpen && !IsRenovationDay()) {
            time = renovationDate;
            if (time::SvTimeIsValid(&time)) {
                nn::fnd::DateTimeParameters now;
                time::Func3004A8(&now);
                const nn::fnd::DateTimeParameters today = now;
                time = renovationDate;
                if (time.Func303850(&today, 1, 1) == 1) {
                    isOpen = false;
                }
            }
            if (isOpen && GetRandom(10) == 5) {
                SvTime start;
                time::SvTimeSet(&start, *time::GetCurrentDate());
                timeServiceTime = start;
                time::SvTimeNormalize(&timeServiceTime);
                time::SvTimeAdd(&timeServiceTime, 0, GetRandom(4) + 10, 0, 0);
                isStarted = true;
            }
        }
    }
    if (!isStarted) {
        time::SvTimeClear(&timeServiceTime);
    }
    PostNotices();
}

// 0x001E5BBC (name is ours)
void SvShopZakka::PostNotices()
{
    SvTime time = renovationDate;
    if (time::SvTimeIsValid(&time)) {
        nn::fnd::DateTimeParameters now;
        time::Func3004A8(&now);
        const nn::fnd::DateTimeParameters today = now;
        time = renovationDate;
        if (time.Func303850(&today, 1, 1) == -1) {
            NoticeRenewal notice;
            SvBulletinBoardMessage message;
            nn::fnd::DateTimeParameters date;
            time::Func3004A8(&date);
            const nn::fnd::DateTimeParameters noticeDate = date;
            notice.Write(&message, NOTICE_FILE, nooklingState + 5, &noticeDate, NULL, NULL);
            GetGardenData()->townData.bulletinBoard.Func302120(&message);
        }
    }
    if (!IsRenovationDay() && time::SvTimeIsValid(&timeServiceTime) && timeServiceTime.Func75A6C8(1)) {
        NoticeTimeService notice;
        SvBulletinBoardMessage message;
        s32 label;
        if (nooklingStateUnknown != 0) {
            label = GetRandom(2) + nooklingStateUnknown * 4 - 4 + 13;
        } else {
            label = GetRandom(2) + 1;
        }
        nn::fnd::DateTimeParameters date;
        time::Func3004A8(&date);
        const nn::fnd::DateTimeParameters noticeDate = date;
        notice.Write(&message, NOTICE_FILE, label, &noticeDate, NULL, NULL);
        GetGardenData()->townData.bulletinBoard.Func302120(&message);
    }
}

// 0x00890718
const u8 SvShopZakka::s_NumItems[14][5] = {
    {2, 2, 1, 1, 1}, {0, 1, 2, 2, 2}, {0, 1, 2, 2, 2}, {0, 1, 2, 2, 2}, {1, 1, 2, 2, 2}, {0, 0, 1, 1, 1}, {0, 1, 1, 1, 1},
    {0, 0, 0, 1, 2}, {1, 2, 2, 2, 2}, {0, 0, 1, 1, 2}, {2, 2, 1, 1, 2}, {0, 0, 1, 2, 2}, {0, 1, 1, 1, 1}, {0, 0, 0, 1, 1},
};

// the copies of GetNumItems in the shared area (names are ours)
// 0x00711DA8
template u8 SvShopZakka::GetNumItems<0u>() const;
// 0x00711DC4
template u8 SvShopZakka::GetNumItems<1u>() const;
// 0x003038B4
template u8 SvShopZakka::GetNumItems<2u>() const;
// 0x003038D0
template u8 SvShopZakka::GetNumItems<3u>() const;
// 0x00711D8C
template u8 SvShopZakka::GetNumItems<4u>() const;
// 0x0071238C
template u8 SvShopZakka::GetNumItems<5u>() const;
// 0x00712230
template u8 SvShopZakka::GetNumItems<6u>() const;
// 0x00711D70
template u8 SvShopZakka::GetNumItems<7u>() const;
// 0x00303960
template u8 SvShopZakka::GetNumItems<8u>() const;
// 0x0030397C
template u8 SvShopZakka::GetNumItems<9u>() const;
// 0x00711CE8
template u8 SvShopZakka::GetNumItems<10u>() const;
// 0x00303998
template u8 SvShopZakka::GetNumItems<11u>() const;
// 0x003039B4
template u8 SvShopZakka::GetNumItems<12u>() const;
// 0x00712370
template u8 SvShopZakka::GetNumItems<13u>() const;

// 0x00711C14 (name is ours)
bool SvShopZakka::IsDayAfterRenovation() const
{
    SvTime time = renovationDate;
    if (!time::SvTimeIsValid(&time)) {
        return false;
    }
    nn::fnd::DateTimeParameters now;
    time::Func3004A8(&now);
    const nn::fnd::DateTimeParameters today = now;
    time = renovationDate;
    return time.Func303850(&today, 1, 1) == 1;
}

// 0x00711C7C (name is ours)
bool SvShopZakka::IsDayBeforeRenovation() const
{
    SvTime time = renovationDate;
    if (!time::SvTimeIsValid(&time)) {
        return false;
    }
    nn::fnd::DateTimeParameters now;
    time::Func3004A8(&now);
    const nn::fnd::DateTimeParameters today = now;
    time = renovationDate;
    return time.Func303850(&today, 1, 1) == -1;
}

// 0x00711D04 (name is ours)
bool SvShopZakka::IsRenovationDay() const
{
    SvTime time = renovationDate;
    if (!time::SvTimeIsValid(&time)) {
        return false;
    }
    nn::fnd::DateTimeParameters now;
    time::Func3004A8(&now);
    const nn::fnd::DateTimeParameters today = now;
    time = renovationDate;
    return time.Func303850(&today, 1, 1) == 0;
}

// 0x00711DE0 (name is ours)
bool SvShopZakka::IsTimeService() const
{
    return time::SvTimeIsValid(&timeServiceTime) && timeServiceTime.Func75A6C8(1);
}

// 0x0071228C (name is ours)
SvFgName SvShopZakka::Func71228C() const
{
    for (u32 i = 0; i < 24; i++) {
        if (!unk_0x80[i]) {
            const SvFgName item = nooklingsItems[i];
            if (Func769264(&item) == 9) {
                return GetShopItem(this, i);
            }
        }
    }
    return SvFgName::s_Empty;
}

// 0x00712284 (name is ours)
u8 SvShopZakka::GetNumItems8() const
{
    return 1;
}

// 0x0071224C (name is ours)
u32 SvShopZakka::GetTimeServiceHour() const
{
    u32 hour = 0;
    if (time::SvTimeIsValid(&timeServiceTime)) {
        hour = time::SvTimeToParameters(&timeServiceTime).hour;
    }
    return hour;
}

// 0x00759E24 (name is ours)
bool SvShopZakka::IsNightOwlOrdinance() const
{
    return GetGardenPlus()->data.townData.townFlags.nightOwlOrdinance;
}

namespace {
// (falls through into ~NoticeLoadAdapt)
// 0x003028E4 slot 0x00
// 0x00525208 (deleting dtor)
NoticeRenewal::~NoticeRenewal()
{
    // (only the base is destroyed)
}

// 0x00525228 slot 0x00
// 0x00525218 (deleting dtor)
NoticeTimeService::~NoticeTimeService()
{
    // (only the base is destroyed)
}
} // namespace

// 0x00759E00
bool SvShopZakka::IsEarlyBirdOrdinance() const
{
    return GetGardenPlus()->data.townData.townFlags.earlyBirdOrdinance;
}

// 0x007118A0 (name is ours)
// (the hours of the levels: 0 8..21, 1 7..23, 2 9..19, 3 10..22, 4 9..20; with the early bird ordinance from 6 on (0 ..21,
// 1 ..23, 2 ..19, 3 ..22, 4 ..20), with the night owl ordinance 0 8..23, 1 all but 5..6, 2 9..23, 3 all but 3..9, 4 9..23)
bool SvShopZakka::IsOpenHour() const
{
    const s32 hour = time::GetCurrentDate()->hour;
    switch (nooklingState) {
    case 0:
        if (GetGardenPlus()->data.townData.shops.shopZakka.IsEarlyBirdOrdinance()) {
            return static_cast<u32>(hour - 6) < 16;
        }
        if (GetGardenPlus()->data.townData.shops.shopZakka.IsNightOwlOrdinance()) {
            return static_cast<u32>(hour - 8) < 16;
        }
        return static_cast<u32>(hour - 8) < 14;
    case 1:
        if (GetGardenPlus()->data.townData.shops.shopZakka.IsEarlyBirdOrdinance()) {
            return static_cast<u32>(hour - 6) < 18;
        }
        if (GetGardenPlus()->data.townData.shops.shopZakka.IsNightOwlOrdinance()) {
            return static_cast<u32>(hour - 5) >= 2;
        }
        return static_cast<u32>(hour - 7) < 17;
    case 2:
        if (GetGardenPlus()->data.townData.shops.shopZakka.IsEarlyBirdOrdinance()) {
            return static_cast<u32>(hour - 6) < 14;
        }
        if (GetGardenPlus()->data.townData.shops.shopZakka.IsNightOwlOrdinance()) {
            return static_cast<u32>(hour - 9) < 15;
        }
        return static_cast<u32>(hour - 9) < 11;
    case 3:
        if (GetGardenPlus()->data.townData.shops.shopZakka.IsEarlyBirdOrdinance()) {
            return static_cast<u32>(hour - 6) < 17;
        }
        if (GetGardenPlus()->data.townData.shops.shopZakka.IsNightOwlOrdinance()) {
            return static_cast<u32>(hour - 3) >= 7;
        }
        return static_cast<u32>(hour - 10) < 13;
    case 4:
        if (GetGardenPlus()->data.townData.shops.shopZakka.IsEarlyBirdOrdinance()) {
            return static_cast<u32>(hour - 6) < 15;
        }
        if (GetGardenPlus()->data.townData.shops.shopZakka.IsNightOwlOrdinance()) {
            return static_cast<u32>(hour - 9) < 15;
        }
        return static_cast<u32>(hour - 9) < 12;
    default:
        return false;
    }
}

// 0x00711BEC (name is ours)
bool SvShopZakka::IsOpen() const
{
    if (time::IsDateChanged()) {
        return false;
    }
    return IsOpenHour();
}

// 0x00711E18 (name is ours)
bool SvShopZakka::IsTimeServiceNow() const
{
    if (IsRenovationDay() || !IsOpen()) {
        return false;
    }
    const SvPlayer* player = g_PlayerWork.own.pPlayer;
    if (player != NULL && !player->playerFlags.finishedFirstDay) {
        return false;
    }
    return IsTimeService() && Func316C28(&timeServiceTime) == 1;
}

// the Thumb part: clearing and restocking the shop of the Nooklings, the seasonal items, the writers of the notices
// and the destructors of NoticeEyecatcher
#pragma thumb
namespace {
// (inline) the places that are not empty are removed from the set
inline void RemoveShopItems(SvShopZakka* shop, SvFgNameSet* set)
{
    for (s32 i = 0; i < 24; i++) {
        SvFgName* item = &shop->nooklingsItems[i];
        if (!item->IsEmpty()) {
            set->RemoveFgName(item);
        }
    }
}

// (inline) a seasonal floor item in the place 6 or a wallpaper in the place 4 (when a group of the places 4 or 6 is sold
// at the level)
inline void SetSeasonalItem(SvShopZakka* shop, SvFgName::Name item6, SvFgName::Name item4)
{
    if (!shop->GetNumItems<2>() && !shop->GetNumItems<3>()) {
        return;
    }
    if (GetRandom(2) != 0) {
        shop->nooklingsItems[6] = SvFgName(static_cast<SvFgName::ID>(item6));
        return;
    }
    shop->nooklingsItems[4] = SvFgName(static_cast<SvFgName::ID>(item4));
}

// (inline) two places are swapped
inline void SwapItems(SvFgName* a, SvFgName* b)
{
    const SvFgName item(*a);
    *a = *b;
    *b = item;
}
} // namespace

// 0x00108C40 (Thumb) (name is ours)
void SvShopZakka::Restock()
{
    for (s32 i = 0; i < 24; i++) {
        nooklingsItems[i] = SvFgName::s_Empty;
        unk_0x80[i] = 0;
    }
    nn::fnd::DateTimeParameters now;
    time::Func3004A8(&now);
    const nn::fnd::DateTimeParameters today = now;
    SvTime time = renovationDate;
    if (time::SvTimeIsValid(&time)) {
        time = renovationDate;
        if (time.Func303850(&today, 1, 1) == 0) {
            return;
        }
    }
    SvFgName* items = nooklingsItems;
    if (nooklingState != 0) {
        SvFgNameSet set;
        set.SetupFgNameSet(item::GROUP_NET_ROD_SHOVEL);
        Func30031C(&items[0], GetNumItems<0>(), &set);
    } else {
        if (event::IsActive(event::EVENT_ID_HARVEST_FESTIVAL)) {
            items[0] = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_FISHING_ROD));
        } else {
            SvFgNameSet set;
            set.SetupFgNameSet(item::GROUP_NET_ROD_SHOVEL);
            const SvFgName item(static_cast<SvFgName::ID>(SvFgName::NAME_SHOVEL));
            set.RemoveFgName(&item);
            Func30031C(&items[0], 1, &set);
        }
        items[1] = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_SHOVEL));
    }
    {
        SvFgNameSet set;
        set.SetupFgNameSet(item::GROUP_SLINGSHOT_MEGAPHONE_TIMER);
        Func30031C(&items[2], GetNumItems<1>(), &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_DUMMY_WALL, SvFgNameSet::PICK_BY_SHARE, false);
        Func30031C(&items[4], GetNumItems<2>(), &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_CARPET, SvFgNameSet::PICK_BY_SHARE, false);
        Func30031C(&items[6], GetNumItems<3>(), &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_WRAPPING_PAPER, item::GROUP_WRAPPING_PAPER, false);
        Func30031C(&items[8], GetNumItems8(), &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_PAPER, item::GROUP_STATIONERY, false);
        Func30031C(&items[9], GetNumItems<4>(), &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_MELODY_PAPER, item::GROUP_MELODY_PAPER, false);
        Func30031C(&items[11], GetNumItems<5>(), &set);
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_MEDICINE, item::GROUP_MEDICINE, false);
        Func30031C(&items[12], GetNumItems<6>(), &set);
    }
    {
        SvFgNameSet set;
        set.SetupFgNameSet(item::GROUP_KK_SONGS_6);
        set.SetupFgNameSet(item::GROUP_KK_SONGS_7);
        set.SetupFgNameSet(item::GROUP_KK_SONGS_8);
        set.SetupFgNameSet(item::GROUP_KK_SONGS_9);
        set.SetupFgNameSet(item::GROUP_KK_SONGS_10);
        // the K.K. songs (ten groups) are only sold when a player has them
        for (u32 id = SvFgName::NAME_KK_CHORALE; id <= SvFgName::NAME_KK_BIRTHDAY; id++) {
            const SvFgName item(static_cast<SvFgName::ID>(id));
            bool isUnlocked = false;
            for (u32 i = 0; i < 4; i++) {
                SvPlayer* player = netgame::Func3038EC(static_cast<u8>(i));
                if (player != NULL && player->playerInfo.IsValid() && player->unlockedItems.IsUnlocked(item)) {
                    isUnlocked = true;
                }
            }
            if (!isUnlocked) {
                set.RemoveFgName(&item);
            }
        }
        set.SetupFgNameSet(item::GROUP_KK_SONGS_1);
        set.SetupFgNameSet(item::GROUP_KK_SONGS_2);
        set.SetupFgNameSet(item::GROUP_KK_SONGS_3);
        set.SetupFgNameSet(item::GROUP_KK_SONGS_4);
        set.SetupFgNameSet(item::GROUP_KK_SONGS_5);
        Func30031C(&items[13], GetNumItems<7>(), &set);
    }
    {
        SvFgNameSet set;
        // the items of the season: December (New Year's countdown), February 1..3 in the region 0 (Setsubun), October
        // (Halloween), August (fireworks); else the fortune cookie
        if (today.month == 12) {
            set.SetupFgNameSet(item::GROUP_PARTY_POPPER_AND_GLOW_WANDS);
        }
        if (today.month == 2 && today.day >= 1 && today.day <= 3 && GetRegionIndex() == REGION_INDEX_JAPAN) {
            set.SetupFgNameSet(item::GROUP_BEANS_AND_GOOD_LUCK_ROLL);
        }
        if (today.month == 10) {
            set.SetupFgNameSet(item::GROUP_CANDY);
        }
        if (today.month == 8) {
            set.SetupFgNameSet(item::GROUP_FIREWORKS);
        }
        if (set.Func302FC0() == 0 || GetNumItems<8>() >= 2) {
            set.SetupFgNameSet(item::GROUP_FORTUNE_COOKIE);
        }
        Func30031C(&items[15], GetNumItems<8>(), &set);
    }
    SvFgName* place17 = &items[17];
    {
        SvFgNameSet set;
        set.Func2FC32C();
        Func30031C(place17, GetNumItems<9>(), &set);
    }
    {
        SvFgNameSet set;
        Func304A5C(&set, 2);
        if (GetRegionIndex() == REGION_INDEX_JAPAN) {
            GetRandom(100);
        }
        RemoveShopItems(this, &set);
        Func30031C(&items[19], GetNumItems<10>(), &set);
    }
    SvFgName* place21 = &items[21];
    {
        SvFgNameSet set;
        Func304A5C(&set, 1);
        if (GetRegionIndex() == REGION_INDEX_JAPAN) {
            GetRandom(100);
        }
        RemoveShopItems(this, &set);
        Func30031C(place21, GetNumItems<11>(), &set);
    }
    if (GetNumItems<12>() != 0) {
        SvFgName* place23 = &items[23];
        {
            SvFgNameSet set;
            Func304A5C(&set, 1);
            RemoveShopItems(this, &set);
            Func30031C(place23, GetNumItems<12>(), &set);
        }
        // the furniture of the season (Jingle until December 23, spooky in October, harvest in November, hinaningyo and
        // blossom lantern on March 1..3 and the carp banner on May 1..5 in the region 0), else any furniture
        SvFgNameSet set;
        if (today.month == 12 && today.day >= 1 && today.day <= 23) {
            set.AddOfKind(item::KIND_DUMMY_FTR, item::GROUP_JINGLE_SERIES, false);
            if (GetRegionIndex() != REGION_INDEX_AMERICAS) {
                const SvFgName itemA(static_cast<SvFgName::ID>(SvFgName::NAME_FESTIVE_FLAG));
                set.RemoveFgName(&itemA);
                const SvFgName itemB(static_cast<SvFgName::ID>(SvFgName::NAME_FESTIVE_CANDLE));
                set.RemoveFgName(&itemB);
            }
        }
        if (today.month == 10) {
            set.AddOfKind(item::KIND_DUMMY_FTR, item::GROUP_SPOOKY_SERIES, false);
        }
        if (today.month == 11 && IsEventInDays(5, today, 0, 30, 1)) {
            set.AddOfKind(item::KIND_DUMMY_FTR, item::GROUP_HARVEST_SERIES, false);
        }
        if (today.month == 3 && today.day >= 1 && today.day <= 3 && GetRegionIndex() == REGION_INDEX_JAPAN) {
            set.AddOfKind(item::KIND_DUMMY_FTR, item::GROUP_HINANINGYO_AND_BLOSSOM_LANTERN, false);
        }
        if (today.month == 5 && today.day >= 1 && today.day <= 5 && GetRegionIndex() == REGION_INDEX_JAPAN) {
            set.AddOfKind(item::KIND_DUMMY_FTR, item::GROUP_CARP_BANNER, false);
        }
        if (set.Func302FC0() < GetNumItems<12>()) {
            set.AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_BY_SHARE, false);
            RemoveShopItems(this, &set);
        }
        SvFgName item(SvFgName::s_Empty);
        Func30031C(&item, GetNumItems<12>(), &set);
        if (!item.IsEmpty()) {
            if (item.Func303BD4()) {
                *place17 = item;
            } else {
                *place23 = item;
            }
        }
    }
    const u16 value = GetFengShuiAverage()->counts[1];
    if (GetNumItems<13>() != 0 && !GetGardenPlus()->data.townData.townFlags.unk_0x0_0 && !IsDayAfterRenovation() &&
        !IsTimeService() && static_cast<s32>(GetRandom(100)) < static_cast<s32>(Func77A6D4(value) >> 32) + 20) {
        SvFgNameSet set;
        SvFgName item;
        // the featured item: a furniture of the shop group 9 (covered wagon, moon, garden gnome, ...)
        set.AddOfKind(item::KIND_DUMMY_FTR, item::GROUP_FEATURED_FURNITURE, false);
        Func30031C(&item, 1, &set);
        if (item.Func303BD4()) {
            if (GetNumItems<9>()) {
                *place17 = item;
            }
        } else if (GetNumItems<11>()) {
            *place21 = item;
        }
        NoticeEyecatcher notice;
        SvBulletinBoardMessage message;
        s32 label;
        if (nooklingStateUnknown != 0) {
            label = GetRandom(2) + nooklingStateUnknown * 4 - 4 + 15;
        } else {
            label = GetRandom(2) + 3;
        }
        const char* file = "BBS_Kodanuki";
        const SvShopZakka* shop = &GetGardenPlus()->data.townData.shops.shopZakka;
        notice.Begin();
        const script::WordFix<33> name = shop->Func71228C().GetName(NULL);
        notice.GetPhrase()->SetWord2C0(name, 0);
        notice.Load(&message, file, label, &today, NULL, NULL);
        notice.End();
        notice.IsDone();
        GetGardenData()->townData.bulletinBoard.Func302120(&message);
    }
    for (s32 i = 19; i < 23; i++) {
        SvFgName* a = &items[i];
        if (a->IsEmpty()) {
            continue;
        }
        for (s32 j = i + 1; j < 24; j++) {
            SvFgName* b = &items[j];
            if (b->IsEmpty()) {
                continue;
            }
            if (a->GetFtrShape() < b->GetFtrShape()) {
                SwapItems(a, b);
            } else if (a->GetFtrShape() == b->GetFtrShape() && !Func303C2C(a) && Func303C2C(b)) {
                SwapItems(a, b);
            }
        }
    }
}

// 0x001094FC (Thumb) (name is ours)
void SvShopZakka::SetHarvestItems()
{
    SetSeasonalItem(this, SvFgName::NAME_HARVEST_RUG, SvFgName::NAME_HARVEST_WALL);
}

// 0x00109558 (Thumb) (name is ours)
void SvShopZakka::SetJingleItems()
{
    SetSeasonalItem(this, SvFgName::NAME_JINGLE_CARPET, SvFgName::NAME_JINGLE_WALL);
}

// 0x001095B4 (Thumb) (name is ours)
void SvShopZakka::SetSpookyItems()
{
    SetSeasonalItem(this, SvFgName::NAME_SPOOKY_CARPET, SvFgName::NAME_SPOOKY_WALL);
}

// 0x00109610 (Thumb) (name is ours)
void SvShopZakka::Clear()
{
    std::memset(static_cast<void*>(this), 0, sizeof(*this));
    nooklingStateUnknown = 0;
    nooklingState = 0;
    unk_0x10 = 10;
    time::SvTimeClear(&renovationDate);
    time::SvTimeClear(&timeServiceTime);
    nooklingBellsSpent.Set(0);
    unk_0x98 = 15;
}

namespace {
// 0x0010BEB4 (Thumb) (name is ours)
bool NoticeRenewal::Write(SvBulletinBoardMessage* message, const char* file, s32 label,
                                           const nn::fnd::DateTimeParameters* date, const script::IWord* name,
                                           const script::IWord* town)
{
    const SvShopZakka* shop = &GetGardenPlus()->data.townData.shops.shopZakka;
    Begin();
    SvTime time = shop->renovationDate;
    const s8 month = time::SvTimeToParameters(&time).month;
    GetPhrase()->SetMonth(month, 0);
    time = shop->renovationDate;
    const s8 day = time::SvTimeToParameters(&time).day;
    GetPhrase()->SetDay(day, 0);
    Load(message, file, label, date, name, town);
    End();
    return IsDone();
}

// 0x0010BF30 (Thumb) (deleting dtor)
// 0x0010BF3C (Thumb) slot 0x00
NoticeEyecatcher::~NoticeEyecatcher()
{
    // (only the base is destroyed)
}

// 0x0010BF44 (Thumb) (name is ours)
bool NoticeTimeService::Write(SvBulletinBoardMessage* message, const char* file, s32 label,
                                               const nn::fnd::DateTimeParameters* date, const script::IWord* name,
                                               const script::IWord* town)
{
    const SvShopZakka* shop = &GetGardenPlus()->data.townData.shops.shopZakka;
    Begin();
    const u32 hour = shop->GetTimeServiceHour();
    GetPhrase()->SetTag4_16(hour, 0);
    Load(message, file, label, date, name, town);
    End();
    return IsDone();
}
} // namespace
#pragma arm
