#pragma once

#include "decomp.h"
#include "Other/dMenuBase.h"
#include "Other/dPassport.h"
#include "state/dMode.h"

// The passport of the current player for the TPC photo (the profile side in the photo mode, Passport::SetPhotoMode): the
// common dialog asks whether the picture is OK (retake / OK, the button in BsMenuMgr::s_Result); the TPC Refresh initiative
// counts it. Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 22BsMenuPassportForPhoto @ 0x008CCD9C
// vtable 0x008F6938 (vptr 0x008F6940), offset_to_top 0, 25 entries
// vtable 0x008F69A4 (vptr 0x008F69AC), offset_to_top -40, 3 entries
class BsMenuPassportForPhoto : public ::MenuBase, public ::state::Mode<BsMenuPassportForPhoto>
{
public:
    BsMenuPassportForPhoto(); // 0x0032F658 (name after the RTTI)
    // 0x0032F6B0 (deleting dtor)
    // 0x00777CEC (thunk)
    // 0x00777CC0 (deleting thunk)
    virtual ~BsMenuPassportForPhoto(); // 0x0032F6DC slot 0x00
    oml::framework::Result Initialize() override; // 0x0032F3E0 slot 0x0C
    oml::framework::Result Finalize() override; // 0x0032F640 slot 0x18
    oml::framework::Result Calc() override; // 0x0032F5A0 slot 0x24
    oml::framework::Result Draw() override; // 0x0032F3CC slot 0x30

    // the states (names from the table)
    void State_In(); // 0x0032EDD0 In
    void Trans_In(); // 0x0032EF6C In
    void State_Neutral(); // 0x0032EC94 Neutral
    void Trans_Neutral(); // 0x0032EDC0 Neutral
    void State_Out(); // 0x0032F0E8 Out
    void Trans_Out(); // 0x0032F2B4 Out
    void State_Idle(); // 0x0032EC8C Idle
    void Trans_Idle(); // 0x0032EC90 Idle

    static const Info s_StateInfos[4]; // 0x00853A18

    Passport m_Passport;                       // 0x004C
};
ASSERT_OFFSET(BsMenuPassportForPhoto, m_Passport, 0x4C);
ASSERT_SIZE(BsMenuPassportForPhoto, 0x6B48);
