#include "netgame/dAvatarId.h"

#include "Sv/dSvPlayer.h"

// (the code of AvatarId lies at 0x006261A8, apart from that of Principal and AvatarIdList, which call it)
namespace netgame {
// 0x006261A8 (name is ours)
void netgame::Principal::Reset()
{
    principalId = 0;
    avatarId.Reset();
}

// 0x006261B4 (name is ours)
void netgame::AvatarId::Reset()
{
    playerId = INVALID_PLAYER_ID;
    townId = 0;
}

// 0x006261D0 (name is ours)
netgame::AvatarId::AvatarId(const SvPersonalId& id) : playerId(id.playerData.pid), townId(id.townData.tid)
{
}

// 0x006261E4 (name is ours)
void netgame::AvatarId::Set(const u16& newPlayerId, const u16& newTownId)
{
    playerId = newPlayerId;
    townId = newTownId;
}

// 0x006261F8 (name is ours; the original calls it from Principal())
netgame::AvatarId::AvatarId() : playerId(INVALID_PLAYER_ID), townId(0)
{
}

// 0x00626214 (name is ours)
netgame::AvatarId::~AvatarId()
{
    // empty (in the original too)
}

// 0x0051B7AC (name is ours)
netgame::FriendId::FriendId()
{
    localFriendCode[0] = 0;
    localFriendCode[1] = 0;
}

// 0x00748318 (name is ours)
bool netgame::FriendId::IsDifferent(const FriendId& other) const
{
    if (principalId != 0 && other.principalId != 0) {
        return other.principalId != principalId;
    }
    if ((other.localFriendCode[0] | other.localFriendCode[1]) == 0) {
        return true;
    }
    return localFriendCode[0] != other.localFriendCode[0] || localFriendCode[1] != other.localFriendCode[1];
}
} // namespace netgame
