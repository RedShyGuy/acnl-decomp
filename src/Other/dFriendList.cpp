#include "Other/dFriendList.h"
#include "nn/friends/CTR/detail/detail_Api.h"

// 0x009539DC
FriendList* FriendList::s_pInstance;

// 0x0070B660 (name is ours)
u32 FriendList::GetMyPrincipalId() const
{
    if (unk_0x664 == 0) {
        return 0;
    }
    return nn::friends::CTR::detail::GetMyPrincipalId();
}
