#include "Sv/dSvMeowCouponsMiniGame.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"

namespace {
// the meow coupons a slot holds at most
const u32 MAX_COUPONS = 99999;
// the slots of SvPlayerMeowCoupons::unk_0x8 of the mini games
const u32 SLOT_MINI_GAME_0 = 3;
const u32 SLOT_MINI_GAME_1 = 4;
} // namespace

// 0x00180AD4 (name is ours)
bool AddMiniGame0MeowCoupons(u32 coupons)
{
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL && static_cast<s32>(player->playerFlags.byte0x2B << 26) < 0) {
        player->meowCouponData.unk_0x8[SLOT_MINI_GAME_0].Add(coupons, MAX_COUPONS);
        return true;
    }
    return false;
}

// 0x00180B24 (name is ours)
bool AddMiniGame1MeowCoupons(u32 coupons, u32 goal)
{
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL || !player->playerFlags.unk_0x2B_5) {
        return false;
    }
    SvPlayerUnk8F77* flags = &player->unk_0x8F77;
    switch (goal) {
    case 0:
        if (flags->unk_0x1F_1) {
            return false;
        }
        flags->unk_0x1F_1 = 1;
        break;
    case 1:
        if (flags->unk_0x1F_2) {
            return false;
        }
        flags->unk_0x1F_2 = 1;
        break;
    case 2:
        if (flags->unk_0x1F_3) {
            return false;
        }
        flags->unk_0x1F_3 = 1;
        break;
    case 3:
        if (flags->unk_0x1F_4) {
            return false;
        }
        flags->unk_0x1F_4 = 1;
        break;
    case 4:
        if (flags->unk_0x1F_5) {
            return false;
        }
        flags->unk_0x1F_5 = 1;
        break;
    case 5:
        if (flags->unk_0x1F_6) {
            return false;
        }
        flags->unk_0x1F_6 = 1;
        break;
    case 6:
        if (flags->unk_0x1F_7) {
            return false;
        }
        flags->unk_0x1F_7 = 1;
        break;
    case 11:
        if (flags->unk_0x20_4) {
            return false;
        }
        flags->unk_0x20_4 = 1;
        break;
    case 12:
        if (flags->unk_0x20_5) {
            return false;
        }
        flags->unk_0x20_5 = 1;
        break;
    default:
        return false;
    }
    player->meowCouponData.unk_0x8[SLOT_MINI_GAME_1].Add(coupons, MAX_COUPONS);
    return true;
}

// 0x0018D558 (name is ours)
void ResetCurrentPlayerUnk8F77Values12()
{
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return;
    }
    SvPlayerUnk8F77* values = &player->unk_0x8F77;
    values->unk_0x12_0 = 0;
    values->unk_0x14_5 = 0;
    values->unk_0x15_2 = 0xFF;
    values->unk_0x16_2 = 0xFF;
    values->unk_0x17_2 = 0xFF;
    values->unk_0x18_2 = 0x1FF;
    values->unk_0x19_3 = 0;
    values->unk_0x19_7 = 0;
}

// 0x0071E4F0 (name is ours)
u32 SvPlayerMeowCoupons::GetPendingTotal() const
{
    return unk_0x8[0].Get() + unk_0x8[1].Get() + unk_0x8[2].Get() + unk_0x8[3].Get() + unk_0x8[4].Get();
}
