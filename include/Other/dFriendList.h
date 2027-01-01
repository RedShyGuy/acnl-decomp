#pragma once

#include "decomp.h"
#include "nn/os/os_Event.h"

// (game code that is not decompiled yet: only what net uses; the names except the class are ours)
class FriendList
{
public:
    class SingletonDisposer_;
    // (inline in the SingletonDisposer_, defined there)
    ~FriendList();

    // the principal id of the console (0 while the friend list is not ready)
    u32 GetMyPrincipalId() const; // 0x0070B660 (name is ours)
    // (names are ours; game code that is not decompiled yet)
    void Update(); // 0x001AAE44
    void GetFriendCode(const u32* principalId, u32* localFriendCode); // 0x001AAA58
    bool AddProfile(const void* profile); // 0x001AABE8
    bool IsProfileDone(); // 0x001AAD1C
    bool GetProfile(void* profile); // 0x001AADBC
    bool IsFriend(const void* id); // 0x001AAF04
    s32 GetResult() const { return m_Result; }

    u8 unk_0x0[0x65C];
    nn::os::Event m_Event; // 0x65C
    s32 m_Result; // 0x660
    u8 unk_0x664; // (0: GetMyPrincipalId returns 0)
    u8 pad_0x665[3];
    // the friends in the friend list of the system (BsMenuBestFriendRegister: full at 100)
    u32 m_FriendNum; // 0x668

    static FriendList* s_pInstance;
    // (name is ours)
    static SingletonDisposer_* s_pDisposer; // 0x009539E0
};
