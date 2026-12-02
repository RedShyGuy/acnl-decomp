#pragma once

#include "decomp.h"
#include "Other/dMenuBase.h"
#include "sead/seadWFixedSafeString.h"

class BsSkb;
namespace script {
class IWord;
} // namespace script

// (game code; names after the addresses) the sent text goes into the chat log (the object g_pUnknown94FD84; isToFriend:
// to one best friend, else to all)
void Func215248(void* obj, const script::IWord* text, bool isToFriend); // 0x00215248

// The text of the best friends (MENU_FRIEND_CHAT): the software keyboard for a text of at most 32 characters to the best
// friend g_BestFriendIndex (or to all online best friends with -1). Class name from the RTTI, all other names are ours.
// RTTI 16BsMenuFriendChat @ 0x008CC1E0
// vtable 0x008F2450 (vptr 0x008F2458), offset_to_top 0, 25 entries
class BsMenuFriendChat : public ::MenuBase
{
public:
    static const u16 TEXT_LENGTH_MAX = 32;
    static const u32 TEXT_SIZE = 36;

    BsMenuFriendChat(); // 0x002AE798 (name after the RTTI)
    // 0x002AE814 (deleting dtor)
    virtual ~BsMenuFriendChat(); // 0x002AE830 slot 0x00
    oml::framework::Result Initialize() override; // 0x002AE4C4 slot 0x0C
    oml::framework::Result Finalize() override; // 0x002AE758 slot 0x18
    oml::framework::Result Calc() override; // 0x002AE5CC slot 0x24

    // the chat of the best friends is open (read by other menus)
    static u8 s_IsOpen; // 0x009509E8

    sead::WFixedSafeString<TEXT_SIZE> m_Text; // 0x28 the text of the keyboard
    BsSkb* m_pSkb;                            // 0x7C the keyboard
    s32 m_Step;                               // 0x80 1: the keyboard goes out
};
ASSERT_OFFSET(BsMenuFriendChat, m_Text, 0x28);
ASSERT_OFFSET(BsMenuFriendChat, m_pSkb, 0x7C);
ASSERT_SIZE(BsMenuFriendChat, 0x84);

// the best friend the text of the chat goes to (the index in the list of the best friends; -1: all; set by the list of the
// best friends; name is ours)
extern s32 g_BestFriendIndex;
