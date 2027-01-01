#include "sead/seadIDisposer.h"
#include "Other/dFriendList_SingletonDisposer_.h"
#include "nn/friends/CTR/detail/detail_Api.h"

// 0x009539DC
FriendList* FriendList::s_pInstance;
// 0x009539E0
FriendList::SingletonDisposer_* FriendList::s_pDisposer;

inline FriendList::~FriendList()
{
    if (unk_0x664 != 0) {
        nn::friends::CTR::detail::Finalize();
    }
}

// ctor candidate(s) 0x0011DCDC (unverified)
FriendList::SingletonDisposer_::SingletonDisposer_()
{
}

// 0x001AACB8 slot 0x00 | slot vf_0x00 of sead::IDisposer
FriendList::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pDisposer) {
        s_pDisposer = NULL;
        s_pInstance->~FriendList();
        s_pInstance = NULL;
    }
}

