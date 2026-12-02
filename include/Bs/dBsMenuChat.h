#pragma once

#include "decomp.h"
#include "Other/dMenuBase.h"
#include "sead/seadWFixedSafeString.h"
#include "state/dMode.h"

class BsSkb;
namespace script {
class IWord;
} // namespace script

// (game code; name after the address) takes the sent chat text (the object g_pUnknown94FD84)
void Func218104(void* obj, const script::IWord* text); // 0x00218104

// The chat input (MENU_CHAT): opens the software keyboard (BsSkb) for a chat text of at most 32 characters and sends it;
// the keyboard stays open for the next text until the menu goes out. Class name from the RTTI, the state names from
// the table, all other names are ours.
// RTTI 10BsMenuChat @ 0x008CAFA4
// vtable 0x008EBE3C (vptr 0x008EBE44), offset_to_top 0, 25 entries
// vtable 0x008EBEA8 (vptr 0x008EBEB0), offset_to_top -40, 3 entries
class BsMenuChat : public ::MenuBase, public ::state::Mode<BsMenuChat>
{
public:
    static const u16 TEXT_LENGTH_MAX = 32;
    static const u32 TEXT_SIZE = 65;

    BsMenuChat(); // 0x00193D20 (name after the RTTI)
    // 0x00193DCC (deleting dtor)
    virtual ~BsMenuChat(); // 0x00193DF0 slot 0x00
    oml::framework::Result Initialize() override; // 0x00193AD0 slot 0x0C
    oml::framework::Result Finalize() override; // 0x00193CCC slot 0x18
    oml::framework::Result Calc() override; // 0x00193C3C slot 0x24

private:
    // the states (names from the table)
    void State_WindowIn(); // 0x001938E0 window In
    void Trans_WindowIn(); // 0x00193920 window In
    void State_WindowOut(); // 0x00193960 window Out
    void Trans_WindowOut(); // 0x00193A18 window Out
    void State_Wait(); // 0x001937F4 Wait
    void Trans_Wait(); // 0x001938DC Wait
    void State_Send(); // 0x0019397C send
    // (in the file of BsSkb: the text of the keyboard goes out, the buttons take input)
    void Trans_Send(); // 0x00580F58 send
    void State_SendWait(); // 0x00193A84 send Wait
    // (in the file of BsSkb: the text of the keyboard comes in again)
    void Trans_SendWait(); // 0x0057FC78 send Wait
    void State_WindowOutWait(); // 0x00193A48 window Out wait
    void Trans_WindowOutWait(); // 0x00193ACC window Out wait

    static const Info s_StateInfos[6]; // 0x00849D40

public:
    sead::WFixedSafeString<TEXT_SIZE> m_Text; // 0x4C the text of the keyboard
    BsSkb* m_pSkb;                            // 0xDC the keyboard
};
ASSERT_OFFSET(BsMenuChat, m_Text, 0x4C);
ASSERT_OFFSET(BsMenuChat, m_pSkb, 0xDC);
ASSERT_SIZE(BsMenuChat, 0xE0);
