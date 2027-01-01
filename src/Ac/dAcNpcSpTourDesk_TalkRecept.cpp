// The talk of Leilani (AcNpcSpTourDesk::TalkRecept).
#include "Ac/dAcNpcSpTourDesk.h"
#include "Ac/dAcNpcSpTourDeskExtern.h"
#include "Bs/dBsDemoCancelMgr.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsTelop.h"
#include "Bs/dBsTelopExtern.h"
#include "libms/FlowNodeBranch.h"
#include "libms/FlowNodeEvent.h"
#include "lyt/dTourList.h"
#include "netgame/dGameFunctions.h"
#include "netgame/dGameGlobals.h"
#include "netgame/dIslandMgr.h"
#include "netgame/dNetGameMgr.h"
#include "netgame/netgame_Api.h"
#include "script/dChoiceStandard.h"
#include "script/dChoiceStandardWin.h"
#include "script/dScriptExtern.h"
#include "script/dStrMgr.h"
#include "script/dTalkSystem.h"
#include "script/dWordRes.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvPlayer.h"

namespace {
// the number of the message of the end of the tour (EVENT_DESK_END_TOUR)
const s32 MESSAGE_END_TOUR = 20;
// the index of the word with the name of the tour
const u32 WORD_TOUR_NAME = 12;
// the frames of the menu of the tours in a random match
const u32 MENU_FRAMES = 900;
// from this count of the branch on, the network game fails (m_Message3Count)
const u32 MESSAGE_3_MAX_COUNT = 10;
// the frames after which a talk ends by itself in a random match
const s32 RANDOM_MATCH_TALK_FRAMES = 300;

// the name of the tour as the word WORD_TOUR_NAME of recept
inline void SetTourWord(NpcTalkRecept* recept, s8 tour)
{
    script::StrMgr* mgr = script::StrMgr::s_pInstance;
    if (mgr != NULL) {
        script::WordRes word;
        mgr->Find(&word, "STR_Tour_name", (reinterpret_cast<u32 (*)(s8)>(Func6C5E18))(tour));
        recept->SetTag5_32(word, WORD_TOUR_NAME);
    }
}
} // namespace

// 0x00282F18 (a b into the destructor of NpcTalkRecept)
// 0x00282F08 (deleting dtor)
// 0x00773870 (thunk)
// 0x0077385C (deleting thunk)
AcNpcSpTourDesk::TalkRecept::~TalkRecept()
{
    // (only the bases are destroyed)
}

// 0x002825EC
// 0x002825E4 (thunk)
s32 AcNpcSpTourDesk::TalkRecept::OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = NpcSpTalkRecept::OnEvent(flow, node);
    if (result != RESULT_NONE) {
        return result;
    }
    netgame::IslandMgr& island = netgame::NetGameMgr::s_pInstance->m_IslandMgr;
    switch (node.GetId()) {
    case EVENT_DESK: {
        if (node.GetKind() != 1) {
            break;
        }
        u16 param0;
        u16 param1;
        node.GetParams(&param0, &param1);
        switch (param0) {
        case EVENT_DESK_CHOOSE_TOUR: {
            island.ChooseTour(static_cast<TourName>(m_Tour));
            const netgame::PlayerNo myNo = netgame::GetMyPlayerNo();
            netgame::g_TourStatus.state = netgame::TourStatus::STATE_TOUR;
            netgame::g_TourStatus.tourName = m_Tour;
            netgame::g_TourStatus.chooser = myNo;
            BsTelop::ShowTourTelop(BsTelop::TELOP_TOUR_DEPARTING_SOON, static_cast<TourName>(m_Tour));
            if (netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH) {
                netgame::RequestCloseGateRandomMatch(netgame::GateMgr::FLAG_RANDOM_MATCH_TOUR);
            }
            AssistPacketData data;
            data.kind = AssistPacketData::KIND_CHOOSE_TOUR;
            data.tourName = m_Tour;
            SendAssistPacket(netgame::PLAYER_NO_TARGET_ALL, data);
            break;
        }
        case EVENT_DESK_CANCEL: {
            if (netgame::g_TourStatus.state == netgame::TourStatus::STATE_TOUR) {
                BsTelop::ShowTourTelop(BsTelop::TELOP_TOUR_CANCELED,
                                       static_cast<TourName>(netgame::g_TourStatus.tourName));
                if (netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH) {
                    netgame::RequestOpenGateRandomMatch(netgame::GateMgr::FLAG_RANDOM_MATCH_TOUR);
                }
            } else {
                BsTelop::ShowTelop(BsTelop::TELOP_TOWN_CANCELED);
            }
            netgame::g_TourStatus.ClearChoice();
            Func32D4D0(false);
            AssistPacketData data;
            data.kind = AssistPacketData::KIND_CANCEL;
            SendAssistPacket(netgame::PLAYER_NO_TARGET_ALL, data);
            island.CancelTrip();
            break;
        }
        case EVENT_DESK_RETURN:
            if (param1 == 1) {
                // the return to the town (the second answer sets returnChoice)
                const bool choice = script::ITalkRecept::GetOwner()->GetChoice()->CallGetCursor() == 1;
                const netgame::PlayerNo myNo = netgame::GetMyPlayerNo();
                netgame::g_TourStatus.state = netgame::TourStatus::STATE_RETURN;
                netgame::g_TourStatus.chooser = myNo;
                netgame::g_TourStatus.returnChoice = choice;
                Func32D4D0(choice);
                BsTelop::ShowTelop(BsTelop::TELOP_TOWN_DEPARTING_SOON);
                AssistPacketData data;
                data.kind = AssistPacketData::KIND_RETURN;
                data.flag = choice;
                SendAssistPacket(netgame::PLAYER_NO_TARGET_ALL, data);
                island.ChooseLeaveIsland();
                break;
            }
            // the player retires from the island
            switch (GetEventState()) {
            case 0:
                script::ITalkRecept::GetOwner()->RequestQuit(0, false, false);
                NextEventState();
                break;
            case 1:
                if (script::ITalkRecept::GetOwner()->IsClosed() && island.RetireFromIsland()) {
                    NextEventState();
                }
                break;
            }
            return RESULT_WAIT;
        case EVENT_DESK_END_TOUR:
            if (GetEventState() == 0) {
                m_Async.m_Step = 0;
                NextEventState();
            }
            result = StartMessageWithCheck(MESSAGE_END_TOUR, "NPC_Kappei_Wife", &m_Async, true, true, 1);
            if (result == RESULT_DONE && !m_Async.m_Result && netgame::IsHost()) {
                netgame::NetGameMgr::s_pInstance->unk_0x132B5 = 0;
            }
            return result;
        }
        break;
    }
    case EVENT_MENU: {
        u32 param;
        node.GetParam(&param);
        if (param != EVENT_MENU_TOURS) {
            break;
        }
        switch (GetEventState()) {
        case 0:
            script::ITalkRecept::GetOwner()->RequestQuit(0, false, false);
            NextEventState();
            return RESULT_WAIT;
        case 1:
            if (BsMenuMgr::OpenTourSelect()) {
                m_MenuTimer = 0;
                NextEventState();
            }
            return RESULT_WAIT;
        }
        if (netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH && GetEventState() == 2) {
            // the menu is closed after a while
            if (m_MenuTimer < MENU_FRAMES) {
                m_MenuTimer++;
            } else if (BsDemoCancelMgr::CancelMenu()) {
                m_MenuTimer = 0;
                NextEventState();
            }
        }
        switch (BsMenuMgr::s_Result) {
        case 2:
            return RESULT_WAIT;
        case 1:
            m_Tour = lyt::Func76FCAC(::TourList::s_pInstance, BsMenuMgr::s_Unknown950D48);
            SetTourWord(this, m_Tour);
            break;
        }
        m_MenuTimer = 0;
        break;
    }
    }
    return RESULT_DONE;
}

// 0x00282BB8
// 0x00282BB0 (thunk)
s32 AcNpcSpTourDesk::TalkRecept::OnBranch(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = NpcSpTalkRecept::OnBranch(index, node);
    if (result != RESULT_NONE) {
        return result;
    }
    const u16 id = node.GetId();
    if (id == BRANCH_DESK) {
        switch (node.GetParam()) {
        case BRANCH_DESK_RETIRED:
            if (m_Async.m_Result) {
                *index = 0;
                break;
            }
            *index = 1;
            if (m_IsMessage3) {
                if (m_Message3Count >= MESSAGE_3_MAX_COUNT) {
                    netgame::NetGameMgr::s_pInstance->m_Flags |= netgame::NetGameMgr::FLAG_STATION_LOST;
                }
                m_Message3Count++;
            }
            break;
        case BRANCH_DESK_POCKETS: {
            // an item that is not rented in the pockets or the outfit: 0
            SvPlayer* player = SvGetCurrentPlayer();
            *index = 1;
            if (player == NULL) {
                break;
            }
            for (u32 i = 0; i < 16; i++) {
                const SvFgName* item = player->inventory.GetItem(i);
                if (!item->IsEmpty() && !IsRentalItem(item)) {
                    *index = 0;
                    break;
                }
            }
            if (*index == 0) {
                break;
            }
            const SvFgName* item = player->playerAppearance.playerOutfit.GetHeldItem();
            if (!item->IsEmpty() && !IsRentalItem(item) && !item->Func30F704()) {
                *index = 0;
            }
            break;
        }
        case BRANCH_DESK_CHOOSER:
            if (netgame::GetMyPlayerNo() == netgame::g_TourStatus.chooser) {
                *index = 0;
            } else {
                *index = 1;
            }
            break;
        case BRANCH_DESK_MESSAGE_3:
            if (m_IsMessage3) {
                *index = 0;
            } else {
                *index = 1;
            }
            break;
        }
    } else if (id == BRANCH_STATE) {
        switch (node.GetParam()) {
        case BRANCH_STATE_NETGAME: {
            const netgame::Type type = netgame::GetNetgameType();
            if (type == netgame::TYPE_FRIEND_MATCH) {
                *index = 1;
            } else if (type == netgame::TYPE_RANDOM_MATCH) {
                *index = 2;
            } else {
                *index = 0;
            }
            break;
        }
        case BRANCH_STATE_CHOICE:
            switch (netgame::g_TourStatus.state) {
            case netgame::TourStatus::STATE_TOUR:
                SetTourWord(this, netgame::g_TourStatus.tourName);
                *index = 1;
                break;
            case netgame::TourStatus::STATE_RETURN:
                *index = 2;
                break;
            default:
                *index = 0;
                break;
            }
            break;
        }
    }
    return RESULT_DONE;
}

// 0x00282E58
void AcNpcSpTourDesk::TalkRecept::vf_0x134()
{
    if (netgame::g_TourStatus.chooser < netgame::PLAYER_NO_MAX) {
        SvPlayer* player = netgame::GetSvPlayer(static_cast<netgame::PlayerNo>(netgame::g_TourStatus.chooser));
        if (player != NULL) {
            SetPlayerWord(&player->playerInfo, 0);
        }
    }
}

// 0x00282E9C
void AcNpcSpTourDesk::TalkRecept::vf_0x104()
{
    UpdateName();
    const char* name = "NPC_Kappei_Wife";
    SetStart(name, name);
}

// 0x00282ECC
void AcNpcSpTourDesk::TalkRecept::OnMessage(script::TalkLabel* message)
{
    NpcTalkRecept::OnMessage(message);
    script::TalkSystem* owner;
    if (netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH &&
        (owner = script::ITalkRecept::GetOwner()) != NULL) {
        owner->SetTimer(RANDOM_MATCH_TALK_FRAMES, true);
    }
}
