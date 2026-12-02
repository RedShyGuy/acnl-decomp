#pragma once

#include "decomp.h"
#include "Other/dMenuBase.h"
#include "sead/seadWFixedSafeString.h"

class BsSkb;

// The input of the comment of the TPC (the passport; SvPlayer::tpcText) with the software keyboard: the keyboard starts with
// the old comment, OK writes the new one into the player. Class name from the RTTI, all other names are ours.
// RTTI 18BsMenuInputComment @ 0x008CC774
// vtable 0x008F4260 (vptr 0x008F4268), offset_to_top 0, 25 entries
class BsMenuInputComment : public ::MenuBase
{
public:
    static const u16 TEXT_LENGTH_MAX = 32;
    static const u32 TEXT_SIZE = 33;

    BsMenuInputComment(); // 0x002DA4CC (name after the RTTI)
    // 0x002DA56C (deleting dtor)
    virtual ~BsMenuInputComment(); // 0x002DA588 slot 0x00
    oml::framework::Result Initialize() override; // 0x002DA1E8 slot 0x0C
    oml::framework::Result Finalize() override; // 0x002DA4B0 slot 0x18
    oml::framework::Result Calc() override; // 0x002DA354 slot 0x24

    // the comment input is open (read by another menu)
    static u8 s_IsOpen; // 0x009509EA

    sead::WFixedSafeString<TEXT_SIZE> m_Text;    // 0x28 the text of the keyboard
    sead::WFixedSafeString<TEXT_SIZE> m_Comment; // 0x78 the old comment (the initial text)
    BsSkb* m_pSkb;                               // 0xC8 the keyboard
    s32 m_Step;                                  // 0xCC 1: the keyboard goes out
};
ASSERT_OFFSET(BsMenuInputComment, m_Text, 0x28);
ASSERT_OFFSET(BsMenuInputComment, m_Comment, 0x78);
ASSERT_OFFSET(BsMenuInputComment, m_pSkb, 0xC8);
ASSERT_SIZE(BsMenuInputComment, 0xD0);
