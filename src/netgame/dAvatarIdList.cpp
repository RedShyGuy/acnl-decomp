#include "netgame/dAvatarId.h"

#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"
#include <string.h>

namespace netgame {
// 0x00625778 (name is ours)
void netgame::AvatarIdList::SetFromSave()
{
    u32 i = 0;
    GetGardenPlus();
    SvBestFriendList* list = SvGetBestFriendList();
    if (list != NULL) {
        u32 num = list->GetFriendNum();
        for (; i < num; i++) {
            AvatarId& avatarId = m_Ids[i];
            const SvPersonalId& id = list->GetFriend(i)->personalId;
            const u16 playerId = id.playerData.pid;
            const u16 townId = id.townData.tid;
            avatarId.playerId = playerId;
            avatarId.townId = townId;
        }
    }
    for (; i < NUM; i++) {
        m_Ids[i].Reset();
    }
}

// 0x006257F4 (name is ours)
void netgame::AvatarIdList::Assign(const AvatarIdList& other)
{
    std::memcpy(static_cast<void*>(this), &other, sizeof(AvatarIdList));
}

// 0x006257FC (name is ours)
void netgame::AvatarIdList::Reset()
{
    for (u32 i = 0; i < NUM; i++) {
        m_Ids[i].Reset();
    }
}

// 0x00625820 (name is ours)
netgame::AvatarIdList::AvatarIdList()
{
    for (u32 i = 0; i < NUM; i++) {
        m_Ids[i].Reset();
    }
}

// 0x0075F994 (name is ours)
s32 netgame::AvatarIdList::Find(const AvatarId& id) const
{
    if (!id.IsValid()) {
        return -1;
    }
    for (u32 i = 0; i < NUM; i++) {
        if (m_Ids[i].IsValid() && m_Ids[i] == id) {
            return i;
        }
    }
    return -1;
}
} // namespace netgame
