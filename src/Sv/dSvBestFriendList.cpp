#include "Sv/dSvBestFriendList.h"

// 0x0071E09C | libgarden [tier A]
bool SvBestFriendList::HasFriend() const
{
    for (u32 i = 0; i < 32; i++) {
        if (entries[i].personalId.IsValid()) {
            return true;
        }
    }
    return false;
}

// 0x0071DFEC (name is ours)
u32 SvBestFriendList::GetFriendNum() const
{
    u32 count = 0;
    for (u32 i = 0; i < 32; i++) {
        if (entries[i].personalId.IsValid()) {
            count++;
        }
    }
    return count;
}

// 0x0071E02C (name is ours)
// (the search stops at the first free entry)
bool SvBestFriendList::Contains(const SvPersonalId* id) const
{
    for (u32 i = 0; i < 32; i++) {
        const SvPersonalId* entry = &entries[i].personalId;
        if (!entry->IsValid()) {
            return false;
        }
        if (entry->IsSamePersonalId(id)) {
            return true;
        }
    }
    return false;
}

// 0x0071E0E4 (name is ours)
bool SvBestFriendList::HasFreeEntry() const
{
    for (u32 i = 0; i < 32; i++) {
        if (!entries[i].personalId.IsValid()) {
            return true;
        }
    }
    return false;
}

// 0x0071E178 (name is ours)
SvBestFriend* SvBestFriendList::GetFriend(u32 index)
{
    if (index >= 32) {
        index = 0;
    }
    return &entries[index];
}

// 0x0071E12C
u32 SvBestFriendList::CalcChecksum() const
{
    const u32* data = &checksum + 1;
    return SvCalcChecksum(data, sizeof(*this) - sizeof(checksum));
}
