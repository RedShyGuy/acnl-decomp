#include "Other/dObjTalkRecept.h"
#include "Other/dDonationBoxTalkRecept.h"
#include "Bs/dBsMenuMgr.h"
#include "libms/FlowNodeBranch.h"
#include "libms/FlowNodeEvent.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "netgame/netgame_Api.h"
#include "Player/dPlayerApi.h"
#include "script/dStrSpNpcNameLabel.h"
#include "stage/stage_Extern.h"

// 0x00328694 slot 0x00 | slot vf_0x00 of script::ITalkRecept
// 0x00328684 (deleting dtor)
// 0x00773C78 (thunk)
// 0x00773C64 (deleting thunk)
DonationBoxTalkRecept::~DonationBoxTalkRecept()
{
    // empty (in the original too)
}

// 0x007258A4 slot 0xF8
void DonationBoxTalkRecept::GetVoices(sead::CheckedArray<u8, 4>* voices)
{
    voices->mBuffer[0] = VOICE;
}

// 0x00328660 slot 0x100
void DonationBoxTalkRecept::BeginTalk()
{
    u8 state = netgame::GetMyPlayerNo() + 1;
    netgame::UpdateState(NET_STATE_DONATION_BOX, &state, true);
}

// 0x003285F0 slot 0x104
void DonationBoxTalkRecept::SetupTalk()
{
    SetStart("OBJ_Donationbox", "OBJ_Donationbox");
    SetNameString("STR_SPNpc_name", STR_SPNPC_NAME_LLOID, 2);
}

// 0x00328640 slot 0x108
void DonationBoxTalkRecept::EndTalk()
{
    u8 state = 0;
    netgame::UpdateState(NET_STATE_DONATION_BOX, &state, true);
}

// 0x003283E4 slot 0x10C
// 0x00773BF8 (thunk)
s32 DonationBoxTalkRecept::OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = ObjTalkRecept::OnEvent(flow, node);
    if (result != RESULT_NONE) {
        return result;
    }
    if (node.GetId() == EVENT_ANNOUNCE && node.GetKind() == EVENT_ANNOUNCE_KIND) {
        u16 low;
        u16 high;
        node.GetParams(&low, &high);
        if (low == 0) {
            PlayerRequestDonationGoalAnnouncement();
            result = RESULT_DONE;
        }
    }
    return result;
}

// 0x00328454 slot 0x110
// 0x0032844C (thunk)
s32 DonationBoxTalkRecept::OnBranch(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = ObjTalkRecept::OnBranch(index, node);
    if (result != RESULT_NONE) {
        return result;
    }
    NextPwpAccessor* project = NextPwpAccessor::Get();
    if (node.GetId() != BRANCH_DONATION) {
        return result;
    }
    bool isFirst;
    switch (node.GetParam()) {
    case BRANCH_DONATION_IS_SPECIAL: {
        const u32 id = project->GetStrcId();
        isFirst = id == STRUCTURE_POLICE_STATION_MODERN || id == STRUCTURE_POLICE_STATION_CLASSIC ||
                  id == STRUCTURE_TOWN_HALL_CLASSIC || id == STRUCTURE_TOWN_HALL_ZEN ||
                  id == STRUCTURE_TOWN_HALL_FAIRY_TALE || id == STRUCTURE_TOWN_HALL_MODERN ||
                  id == STRUCTURE_STATION_CLASSIC || id == STRUCTURE_STATION_ZEN ||
                  id == STRUCTURE_STATION_FAIRY_TALE || id == STRUCTURE_STATION_MODERN ||
                  id == STRUCTURE_RESET_CENTER;
        break;
    }
    case BRANCH_DONATION_IS_FUNDED:
        isFirst = project->IsPaid();
        break;
    case BRANCH_DONATION_MENU_OK:
        isFirst = BsMenuMgr::s_Result != 0;
        break;
    case BRANCH_DONATION_WORDS:
        SetPublicWorkName(project->GetStrcId(), 0);
        SetNumberWord(project->GetTotalCost(), 0, 7);
        SetNumberWord(project->GetPaidBells(), 1, 7);
        SetNumberWord(project->GetRemainingBells(), 2, 7);
        isFirst = project->IsState3();
        break;
    default:
        isFirst = true;
        break;
    }
    *index = isFirst ? 0 : 1;
    return RESULT_DONE;
}

