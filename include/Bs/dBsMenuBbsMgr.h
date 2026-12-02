#pragma once

#include "decomp.h"
#include "Other/dMenuBase.h"
#include "sead/seadWFixedSafeString.h"
#include "state/dMode.h"

class BsMenuBbsEditer;

// The manager of the bulletin board: the board is shown (BsMenuBulletinBoard) and a new message is written
// (BsMenuBbsEditer with the text in m_Text); in the network game the messages go to the other players. Class name from the
// RTTI, the state names from the table, all other names are ours.
// RTTI 12BsMenuBbsMgr @ 0x008CB54C
// vtable 0x008EE100 (vptr 0x008EE108), offset_to_top 0, 25 entries
// vtable 0x008EE16C (vptr 0x008EE174), offset_to_top -40, 3 entries
class BsMenuBbsMgr : public ::MenuBase, public ::state::Mode<BsMenuBbsMgr>
{
public:
    // (inline in the factory 0x007ED598)
    BsMenuBbsMgr() : m_Unknown0x4C(0), m_pBoard(NULL), m_pEditer(NULL), m_State(0) {}
    // 0x001FB308 (deleting dtor)
    virtual ~BsMenuBbsMgr(); // 0x001FB32C slot 0x00
    oml::framework::Result Initialize() override; // 0x001FB144 slot 0x0C
    oml::framework::Result Finalize() override; // 0x001FB2B8 slot 0x18
    oml::framework::Result Calc() override; // 0x001FB228 slot 0x24
    oml::framework::Result Draw() override; // 0x001FB13C slot 0x30

    // the network game: a message (isMessage, the index of the message) or a removed message (its index) goes to the
    // other players
    void SendPacket(bool isMessage, u32 index); // 0x001FAD00
    // the text of the new message is emptied
    void ClearText(); // 0x001FB2F0

private:
    // the states (names from the table)
    void State_Board(); // 0x001FAD90 掲示板の表示
    void Trans_Board(); // 0x001FB11C 掲示板の表示
    void State_Edit(); // 0x001FAF34 掲示板の作成
    void Trans_Edit(); // 0x001FB130 掲示板の作成

    static const Info s_StateInfos[2]; // 0x008486D8

public:
    static BsMenuBbsMgr* s_pInstance;

    u8 m_Unknown0x4C;                       // 0x04C (only cleared)
    oml::framework::Process* m_pBoard;      // 0x050 BsMenuBulletinBoard
    BsMenuBbsEditer* m_pEditer;             // 0x054
    s8 m_State;                             // 0x058 0: the editor is open, 1: the board opens again
    sead::WFixedSafeString<201> m_Text;     // 0x05C
};
ASSERT_OFFSET(BsMenuBbsMgr, m_pBoard, 0x50);
ASSERT_OFFSET(BsMenuBbsMgr, m_Text, 0x5C);
ASSERT_SIZE(BsMenuBbsMgr, 0x1FC);
