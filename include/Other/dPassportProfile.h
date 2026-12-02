#pragma once

#include <cstring>

#include "decomp.h"
#include "Other/dPassport.h"
#include "Sv/dSvPlayer.h"

// (inline, name is ours) the profile of a player into a passport, as BsMenuPassport and its variants for the photo and the
// dream town do it (position: the frame of SetPosition)
DECOMP_ALWAYS_INLINE void SetPassportProfile(Passport& passport, const SvPlayer* player, f32 position)
{
    passport.SetPosition(position);
    passport.SetCountry(&player->playerInfo.tpcCountry);
    passport.SetPlayerName(&player->playerInfo, player->playerFlags.playerSetNameAndTownName);
    passport.SetTownName(&player->playerInfo);
    passport.SetBirthday(&player->birthMonth);
    passport.SetStarSign(&player->birthMonth);
    passport.SetDreamAddress(&player->dreamCode, player->playerFlags.unk_0x12_3);
    u32 registration;
    std::memcpy(&registration, &player->yearRegistered, sizeof(registration));
    passport.SetRegistration(registration);
    passport.SetGender(!player->playerInfo.playerData.gender);
    passport.SetPhoto(&player->hasTpcPic, !player->playerInfo.playerData.gender);
    passport.SetBadges(player->badges.badges);
}
