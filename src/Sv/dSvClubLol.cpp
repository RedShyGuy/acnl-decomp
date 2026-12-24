// Club LOL of the town (SvClubLol, Sv/dSvTown.h; names are ours).

#include "Ac/dAcFtr.h"
#include "Player/dPlayerWork.h"
#include "Npc/dNpcId.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvTown.h"
#include "decomp.h"
#include "event/dEventBase.h"
#include "netgame/netgame_Api.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Item/item_Api.h"
#include "Sv/dSvCensus.h"
#include "event/event_Api.h"
#include <stddef.h>

namespace {
// the character in the right camping car for which the club functions are all false (not named here)
const u16 CLUB_LOL_CLOSED_CAMPING_CAR = NPC_ID_SP_FIRST + 7;

// (inline) the character of the right camping car (the original tests the address of the campground for NULL)
inline bool IsClubLolClosedCampingCar()
{
    const SvCampground* campground = &GetGardenData()->townData.shops.campground;
    return campground != NULL && campground->campingCars[1] == CLUB_LOL_CLOSED_CAMPING_CAR;
}

// (inline) the shops of the town
inline const SvTownShops* GetTownShops()
{
    return &GetGardenPlus()->data.townData.shops;
}

// (inline, the code of SvClubLol::Func7176C4) not on a Saturday (by Func3004A8), at the hours 20..1 (with the night owl
// ordinance 20..4)
inline bool IsClubLolNightHour()
{
    if (IsClubLolClosedCampingCar() || time::IsDateChanged()) {
        return false;
    }
    nn::fnd::DateTimeParameters date;
    time::Func3004A8(&date);
    const s8 hour = time::GetCurrentDate()->hour;
    if (date.dayOfWeek == nn::fnd::DAY_OF_WEEK_SATURDAY) {
        return false;
    }
    if (GetTownShops()->shopZakka.IsEarlyBirdOrdinance()) {
        return !(static_cast<u32>(hour - 2) < 18);
    }
    if (GetTownShops()->shopZakka.IsNightOwlOrdinance()) {
        return !(static_cast<u32>(hour - 5) < 15);
    }
    return !(static_cast<u32>(hour - 2) < 18);
}

// (inline, the code of SvClubLol::Func717934) a Saturday (by Func3004A8) from 20:00 on
inline bool IsClubLolSaturdayNight()
{
    if (IsClubLolClosedCampingCar() || time::IsDateChanged()) {
        return false;
    }
    nn::fnd::DateTimeParameters date;
    time::Func3004A8(&date);
    const s8 hour = time::GetCurrentDate()->hour;
    return date.dayOfWeek == nn::fnd::DAY_OF_WEEK_SATURDAY && hour >= 20;
}
} // namespace

// 0x00305254 (name is ours)
void SvClubLol::SetUnlockState(u8 state)
{
    if (state == 0) {
        unk_0x1 = 0;
    } else if (state == 1) {
        unk_0x1 = 5;
    } else if (state == 2) {
        unk_0x1 = 0;
        GetGardenData()->townData.townFlags.unk_0x3_3 = 1;
        GetGardenData()->townData.history.AddKindToday(SvTownHistory::KIND_CLUB_LOL);
    }
    unlockState = state;
}

// 0x007176C4
bool SvClubLol::Func7176C4()
{
    return IsClubLolNightHour();
}

// (name is ours) the opening hours of the club: on Saturdays (Func308EF0 of the current date) 12..23 (with the early
// bird ordinance 10..23), on the other days 12..1 (early bird 10..1, night owl 12..4)
// 0x007177B0
bool SvClubLol::IsOpenHour() const
{
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    const s8 hour = date.hour;
    time::Func308EF0(&date);
    if (date.dayOfWeek == nn::fnd::DAY_OF_WEEK_SATURDAY) {
        if (GetTownShops()->shopZakka.IsEarlyBirdOrdinance()) {
            return static_cast<u32>(hour - 10) < 14;
        }
        return static_cast<u32>(hour - 12) < 12;
    }
    if (GetTownShops()->shopZakka.IsEarlyBirdOrdinance()) {
        return !(static_cast<u32>(hour - 2) < 8);
    }
    if (GetTownShops()->shopZakka.IsNightOwlOrdinance()) {
        return !(static_cast<u32>(hour - 5) < 7);
    }
    return !(static_cast<u32>(hour - 2) < 10);
}

// 0x00717934
bool SvClubLol::Func717934()
{
    return IsClubLolSaturdayNight();
}

// 0x00717BD4
bool SvClubLol::Func717BD4()
{
    if (time::IsDateChanged() || !IsOpenHour()) {
        return false;
    }
    const SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player != NULL && !player->playerFlags.finishedFirstDay) {
        return false;
    }
    if (IsClubLolClosedCampingCar()) {
        return false;
    }
    if (!netgame::IsMultiPlayer()) {
        return true;
    }
    return IsClubLolSaturdayNight() || IsClubLolNightHour();
}

// 0x007178D0 (name is ours)
s32 SvClubLol::GetSignatureCount() const
{
    s32 count = 0;
    for (s32 i = 0; i < SIGNATURE_NUM; i++) {
        if (petitionSignatures[i] != SIGNATURE_NONE) {
            count++;
        }
    }
    return count;
}

// 0x007179B8 (name is ours)
bool SvClubLol::CanSign()
{
    if (!netgame::IsHost()) {
        return false;
    }
    const SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL) {
        return false;
    }
    if (!player->playerFlags.playerSetNameAndTownName || !player->playerFlags.unk_0x13_7 || unlockState >= 2) {
        return false;
    }
    return GetSignatureCount() < SIGNATURE_NUM;
}

// 0x00717DA4 (name is ours)
bool SvClubLol::HasSigned(u16 villagerId)
{
    for (s32 i = 0; i < SIGNATURE_NUM; i++) {
        if (petitionSignatures[i] == villagerId) {
            return true;
        }
    }
    return false;
}

// 0x00717A74
u32 SvClubLol::Func717A74()
{
    const SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player != NULL && !player->playerFlags.finishedFirstDay) {
        return 104;
    }
    if (IsClubLolClosedCampingCar()) {
        if (!time::IsDateChanged()) {
            if (IsOpenHour()) {
                return 86;
            }
            const s8 hour = time::GetCurrentDate()->hour;
            if (!time::IsDateChanged() && hour >= 6) {
                return 86;
            }
        }
    }
    if (!time::IsDateChanged() && IsOpenHour()) {
        nn::fnd::DateTimeParameters date;
        time::Func3004A8(&date);
        return date.dayOfWeek == nn::fnd::DAY_OF_WEEK_SATURDAY ? 90 : 91;
    }
    if (IsOpenHour()) {
        return 100;
    }
    if (GetTownShops()->shopZakka.IsEarlyBirdOrdinance()) {
        return 102;
    }
    if (GetTownShops()->shopZakka.IsNightOwlOrdinance()) {
        return 103;
    }
    return 101;
}

// 0x00717DDC (name is ours)
bool SvClubLol::IsSaturday() const
{
    nn::fnd::DateTimeParameters date;
    time::Func3004A8(&date);
    return date.dayOfWeek == nn::fnd::DAY_OF_WEEK_SATURDAY;
}

// Club LOL of the town (SvClubLol, Sv/dSvTown.h; names are ours). The Thumb part.
#pragma thumb

// (reached from SvTownShops::SetupNewTown through the veneer 0x0010A2F4)
// 0x0010A2FC (Thumb) (name is ours)
void SvClubLol::SetupNewTownGyroids()
{
    // 0x0095D398 (guard 0x0095D394)
    static const SvFgName s_ClubLolBuzzoid(static_cast<SvFgName::ID>(SvFgName::NAME_BUZZOID));
    // 0x0095D39C (guard 0x0095D390)
    static const SvFgName s_ClubLolMegaPlinkoid(static_cast<SvFgName::ID>(SvFgName::NAME_MEGA_PLINKOID));
    // 0x0095D3A0 (guard 0x0095D38C)
    static const SvFgName s_ClubLolMiniDekkoid(static_cast<SvFgName::ID>(SvFgName::NAME_MINI_DEKKOID));
    // 0x0095D3A4 (guard 0x0095D388)
    static const SvFgName s_ClubLolTallStrumboid(static_cast<SvFgName::ID>(SvFgName::NAME_TALL_STRUMBOID));
    gyroids[0] = s_ClubLolBuzzoid;
    gyroids[1] = s_ClubLolMegaPlinkoid;
    gyroids[2] = s_ClubLolMiniDekkoid;
    gyroids[3] = s_ClubLolTallStrumboid;
}

// 0x0010A3FC (Thumb)
void SvClubLol::Clear()
{
    std::memset(this, 0, sizeof(*this));
    SetUnlockState(0);
    Func24E3A8();
    isPetitionHandedIn = 0;
    for (s32 i = 0; i < 4; i++) {
        gyroids[i] = SvFgName::s_Empty;
    }
}

// 0x0010A448 (Thumb) (name is ours)
void SvClubLol::Func10A448(s32 days)
{
    if (days == 0) {
        return;
    }
    switch (unlockState) {
    case 0:
        if (isPetitionHandedIn) {
            SetUnlockState(1);
        }
        break;
    case 1:
        // (unk_0x1 is read as a signed byte)
        if (days > 0 && static_cast<s8>(this->unk_0x1) > 0) {
            const s8 left = static_cast<s8>(this->unk_0x1 - days);
            this->unk_0x1 = left;
            if (left <= 0) {
                this->unk_0x1 = 0;
                if (event::IsEventDay(*time::GetCurrentDate(), true)) {
                    this->unk_0x1 = 1;
                } else {
                    SetUnlockState(2);
                }
            }
        }
        break;
    }
}

#pragma arm
