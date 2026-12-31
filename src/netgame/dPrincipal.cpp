#include "netgame/dAvatarId.h"

#include "Other/dFriendList.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"
#include "net/dNetBase64.h"

namespace netgame {
// 0x00624A0C (name is ours)
void netgame::Principal::SetFromMyself()
{
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL) {
        principalId = FriendList::s_pInstance->GetMyPrincipalId();
        avatarId.Set(player->playerInfo);
    }
}

// 0x00624A4C (name is ours)
void DecodePrincipal(Principal* principal, const char16* text, u32 length)
{
    if (principal == NULL || text == NULL) {
        return;
    }
    char work[16];
    net::DecodeBase64(text, length > 16 ? 16 : length, reinterpret_cast<u8*>(principal), sizeof(Principal), work, sizeof(work));
}

// 0x00624A90 (name is ours)
void EncodePrincipal(char16* text, const Principal* principal)
{
    if (text == NULL) {
        return;
    }
    char work[16];
    net::EncodeBase64(reinterpret_cast<const u8*>(principal), sizeof(Principal), text, 16, work, sizeof(work));
}

// 0x00624AC8 (name is ours)
netgame::Principal::Principal(const SvPersonalId& id, const u32& newPrincipalId) : principalId(newPrincipalId), avatarId(id)
{
}

// 0x00624AE0 (name is ours)
netgame::Principal::Principal() : principalId(0)
{
}

// 0x00624AFC (name is ours)
netgame::Principal::~Principal()
{
    // (only the members are destroyed)
}

// 0x006261A8 (name is ours)
void netgame::Principal::Reset()
{
    principalId = 0;
    avatarId.Reset();
}
} // namespace netgame
