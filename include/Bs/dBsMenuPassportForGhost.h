#pragma once

#include "decomp.h"
#include "Other/dComButton1Lyt.h"
#include "Other/dMenuBase.h"
#include "Other/dPassport.h"
#include "state/dMode.h"

// The passport of another player (BsMenuMgr::s_pPassportPlayer, opened with OpenPassportForGhost: a player of the dream
// town) with a Close button (the button in BsMenuMgr::s_Result). Class name from the RTTI, the state names from the table,
// all other names are ours.
// RTTI 22BsMenuPassportForGhost @ 0x008CCD7C
// vtable 0x008F68B8 (vptr 0x008F68C0), offset_to_top 0, 25 entries
// vtable 0x008F6924 (vptr 0x008F692C), offset_to_top -40, 3 entries
class BsMenuPassportForGhost : public ::MenuBase, public ::state::Mode<BsMenuPassportForGhost>
{
public:
    BsMenuPassportForGhost(); // 0x0032EA80 (name after the RTTI)
    // 0x0032EB48 (deleting dtor)
    // 0x00777C28 (thunk)
    // 0x00777B8C (deleting thunk)
    virtual ~BsMenuPassportForGhost(); // 0x0032EBEC slot 0x00
    oml::framework::Result Initialize() override; // 0x0032E890 slot 0x0C
    oml::framework::Result Finalize() override; // 0x0032EA54 slot 0x18
    oml::framework::Result Calc() override; // 0x0032E9B4 slot 0x24
    oml::framework::Result Draw() override; // 0x0032E864 slot 0x30

    // the states (names from the table)
    void State_PassportDataSet(); // 0x0032E828 PassportDataSet
    // (a nop entry that falls into SetPassportData)
    void Trans_PassportDataSet(); // 0x0032E218 PassportDataSet
    void State_In(); // 0x0032E3EC In
    void Trans_In(); // 0x0032E478 In
    void State_Neutral(); // 0x0032E058 Neutral
    void Trans_Neutral(); // 0x0032E208 Neutral
    void State_Out(); // 0x0032E5C4 Out
    void Trans_Out(); // 0x0032E684 Out
    void State_CommonButtonIn(); // 0x0032E79C CommonButtonIn
    void Trans_CommonButtonIn(); // 0x0032E7DC CommonButtonIn
    void State_CommonButtonOut(); // 0x0032E7E8 CommonButtonOut
    void Trans_CommonButtonOut(); // 0x0032E858 CommonButtonOut
    void State_Idle(); // 0x0032E050 Idle
    void Trans_Idle(); // 0x0032E054 Idle

    // the profile and the comment of the player into the passport
    void SetPassportData(); // 0x0032E21C

    static const Info s_StateInfos[7]; // 0x0085394C

    Passport m_Passport;                       // 0x004C
    ComButton1Lyt m_Buttons;                   // 0x6B48 Close
};
ASSERT_OFFSET(BsMenuPassportForGhost, m_Passport, 0x4C);
ASSERT_OFFSET(BsMenuPassportForGhost, m_Buttons, 0x6B48);
ASSERT_SIZE(BsMenuPassportForGhost, 0x7510);
