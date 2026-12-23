#pragma once

#include "decomp.h"
#include "netgame/dStateId.h"
#include "Other/dObjTalkRecept.h"

// RTTI 21DonationBoxTalkRecept @ 0x008CCCD8
// vtable 0x008F6170 (vptr 0x008F6178), offset_to_top 0, 72 entries
// vtable 0x008F6298 (vptr 0x008F62A0), offset_to_top -124, 14 entries
// the donation box of the public works project (Lloid; flow OBJ_Donationbox)
class DonationBoxTalkRecept : public ::ObjTalkRecept
{
public:
    // the flow nodes (names are ours)
    static const u16 EVENT_ANNOUNCE = 7;  // kind 1, first half of the parameter 0: the announcement of the funded project
    static const u8 EVENT_ANNOUNCE_KIND = 1;
    static const u16 BRANCH_DONATION = 96;
    enum BranchDonation
    {
        BRANCH_DONATION_IS_SPECIAL = 0,  // case 0: a special project of 0x4C..0x57 except the cafe
        BRANCH_DONATION_IS_FUNDED = 1,   // case 0: NextPwpAccessor::IsPaid
        BRANCH_DONATION_MENU_OK = 2,     // case 0: BsMenuMgr::s_Result is not 0
        BRANCH_DONATION_WORDS = 3,       // the name and the three amounts of the project; case 0: NextPwpAccessor::IsState3
    };
    // the voice of the talk (meaning of the value open)
    static const u8 VOICE = 12;
    // the state of the session: the player number + 1 of the player at the box (0: none)
    static const u32 NET_STATE_DONATION_BOX = netgame::STATE_DONATION_BOX;

    explicit DonationBoxTalkRecept(DemoActor* actor) : ObjTalkRecept(actor) {}
    // 0x00773C78 (thunk)
    // 0x00773C64 (deleting thunk)
    // 0x00328684 slot 0x04 | slot vf_0x04 of script::ITalkRecept (deleting dtor)
    virtual ~DonationBoxTalkRecept() {} // 0x00328694 slot 0x00 | slot vf_0x00 of script::ITalkRecept
    void GetVoices(sead::CheckedArray<u8, 4>* voices); // 0x007258A4 slot 0xF8
    void BeginTalk(); // 0x00328660 slot 0x100
    void SetupTalk(); // 0x003285F0 slot 0x104
    void EndTalk(); // 0x00328640 slot 0x108
    s32 OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x003283E4 slot 0x10C
    s32 OnBranch(u32* index, const libms::FlowNodeBranch& node); // 0x00328454 slot 0x110
};
