#include "Npc/dNpcTalkRecept.h"
#include "Player/dPlayerWork.h"
#include "Player/dPlayerApi.h"
#include "Ac/dAcNpc.h"
#include "Audio/bgm/dBgmTrackMixer.h"
#include "Bs/dBsBalloonChatExtern.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsNameWindow.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Camera/camera_Api.h"
#include "demo/demo_Api.h"
#include "event/event_Extern.h"
#include "Human/dHumanAnimName.h"
#include "libms/FlowNodeBranch.h"
#include "libms/FlowNodeEvent.h"
#include "netgame/dGameFunctions.h"
#include "Npc/dNpcModelBase.h"
#include "Npc/npc_Extern.h"
#include "Other/dController.h"
#include "Other/dmySearchCand.h"
#include "Other/dPWorkList.h"
#include "script/dChoiceStandardWin.h"
#include "script/dDesignWords.h"
#include "script/dFlowSystem.h"
#include "script/dMgr.h"
#include "script/dMsgEngine.h"
#include "script/dScriptExtern.h"
#include "script/dStrMgr.h"
#include "script/dTalkPhrase.h"
#include "script/dTalkSystem.h"
#include "script/dWordKey.h"
#include "script/dWordNumDigit.h"
#include "script/dWordRes.h"
#include "sead/seadFormatFixedSafeString.h"
#include "Search/dSearchCand.h"
#include "Sound/dSoundMgr.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvProc.h"

namespace {
// the states of NpcAction
const u8 ACTION_TURN = 4;
const u8 ACTION_EMOTICON = 12;
const u8 ACTION_ANIM = 13;
// the emoticons of the tag 2 are behind the ones of the tag 3
const u8 EMOTICON_TAG2_BEGIN = 47;
const u8 EMOTICON_54 = 54;
// the name mode of a window without a name (TalkLabel::m_NameMode)
const u8 NAME_MODE_NONE = 3;
// the window without a name (TalkAttribute::GetWindow)
const u8 WINDOW_NO_NAME = 8;
// the frames a message of StartMessageWithCheck stays at least
const u16 CHECK_TIME = 90;
// the frames of the wait icon after the quest sounds
const s32 QUEST_START_WAIT = 35;
const s32 QUEST_ACHIEVE_WAIT = 40;
// the format of the numbers (WordNumDigit::Func312CD4)
const u32 NUMBER_ARG_3 = 4;
const s32 VILLAGER_NUM = 10;
const u32 VILLAGER_ID_NUM = 399;
const u32 VILLAGER_DATA_SIZE = 34;
const u32 FLOW_FLAG_NUM = 16;
// the choices and the answers of a question of the quiz (the first answer of a question or the second one is right)
const s32 QUIZ_CHOICE_NUM = 4;
const u32 QUIZ_ANSWER_NUM = 8;
const u32 QUIZ_RIGHT_NUM = 2;
const u32 QUIZ_WRONG_BITS = 0xFC;
const u32 QUIZ_PUNCTUATION = 3;
const s32 QUIZ_DATA_RIGHT = 0;
const s32 QUIZ_DATA_WRONG = 1;
// the hands of rock-paper-scissors, the directions of the look-away game
const u32 HAND_NUM = 3;
enum Direction
{
    DIRECTION_LEFT = 0,
    DIRECTION_RIGHT = 1,
    DIRECTION_UP = 2,
    DIRECTION_DOWN = 3,
    DIRECTION_NUM = 4,
};
enum BranchId
{
    BRANCH_GAME_96 = 96,
    BRANCH_GAME_97 = 97,
    BRANCH_FLAG = 148,
};
// the low half of the parameter of EVENT_MESSAGE in the flow of a game
enum GameMessage
{
    GAME_MESSAGE_WIN = 10,
    GAME_MESSAGE_LOSE = 11,
    GAME_MESSAGE_RESULT = 12,   // by the wins
};
// the values of OnPageEnd (byte 4 of the attribute of the message)
enum PageEndValue
{
    PAGE_END_BUY = 6,
    PAGE_END_SELL = 7,
    PAGE_END_EXCHANGE = 8,
    PAGE_END_NPC_PASS = 9,
    PAGE_END_PLAYER_PASS = 10,
    PAGE_END_LETTER = 11,
    PAGE_END_OPEN_PRESENT = 12,
    PAGE_END_NPC_WEAR_30 = 13,
    PAGE_END_NPC_WEAR = 14,
    PAGE_END_CATCHPHRASE = 15,
    PAGE_END_NICKNAME = 16,
    PAGE_END_GREETING = 17,
};
// (StartItemEvent) the target of the event is not set
const u32 TARGET_DEFAULT = 7;
// the number of STR_Fashion_Looks
const u32 FASHION_LOOKS_NUM = 11;

// the mood of the argument of the tag 13/4
// 0x008822DC
extern const u8 s_TagMoods[6] = {0, 1, 2, 3, 4, 5};

// the handlers of the flows of the games
// 0x00A852C0
const NpcTalkRecept::FlowHandler<NpcTalkRecept::BranchFunc> s_Branch96Handlers[2] = {
    NpcTalkRecept::FlowHandler<NpcTalkRecept::BranchFunc>("NNPC_Sp_Game01", &NpcTalkRecept::Branch96Janken),
    NpcTalkRecept::FlowHandler<NpcTalkRecept::BranchFunc>("NNPC_Sp_Game03", &NpcTalkRecept::Branch96Atch),
};
// 0x00A852E0
const NpcTalkRecept::FlowHandlerTable<NpcTalkRecept::BranchFunc> s_Branch96Table(s_Branch96Handlers);
// 0x00A852F0
const NpcTalkRecept::FlowHandler<NpcTalkRecept::BranchFunc> s_Branch97Handlers[2] = {
    NpcTalkRecept::FlowHandler<NpcTalkRecept::BranchFunc>("NNPC_Sp_Game01", &NpcTalkRecept::Branch97Janken),
    NpcTalkRecept::FlowHandler<NpcTalkRecept::BranchFunc>("NNPC_Sp_Game03", &NpcTalkRecept::Branch97Atch),
};
// 0x00A85310
const NpcTalkRecept::FlowHandlerTable<NpcTalkRecept::BranchFunc> s_Branch97Table(s_Branch97Handlers);
// 0x00A85320
const NpcTalkRecept::FlowHandler<NpcTalkRecept::EventFunc> s_GameEventHandlers[2] = {
    NpcTalkRecept::FlowHandler<NpcTalkRecept::EventFunc>("NNPC_Sp_Game01", &NpcTalkRecept::EventJanken),
    NpcTalkRecept::FlowHandler<NpcTalkRecept::EventFunc>("NNPC_Sp_Game03", &NpcTalkRecept::EventAtch),
};
// 0x00A85340
const NpcTalkRecept::FlowHandlerTable<NpcTalkRecept::EventFunc> s_GameEventTable(s_GameEventHandlers);
} // namespace

// (the steps of turns; meaning unknown)
// 0x009548A4
s16 g_Unknown9548A4 = static_cast<s32>(g_Unknown881B3C * 1152.0f);
// 0x009548A6
s16 g_Unknown9548A6 = 4096;
// 0x009548A8
NpcTalkRecept* NpcTalkRecept::s_pCheckRecept;

// 0x00A85350
NpcTalkRecept::ExeHookFunc<NpcTalkRecept> NpcTalkRecept::s_ItemHook(&NpcTalkRecept::UpdateItem);
// 0x00A8535C
NpcTalkRecept::ExeHookFunc<NpcTalkRecept> NpcTalkRecept::s_LetterHook(&NpcTalkRecept::UpdateLetter);
// 0x00A85368
NpcTalkRecept::ExeHookFunc<NpcTalkRecept> NpcTalkRecept::s_NameWindowHook(&NpcTalkRecept::UpdateNameWindow);
// 0x00A85374
NpcTalkRecept::ExeHookFunc<NpcTalkRecept> NpcTalkRecept::s_JankenHook(&NpcTalkRecept::UpdateJanken);
// 0x00A85380
NpcTalkRecept::ExeHookFunc<NpcTalkRecept> NpcTalkRecept::s_AtchHook(&NpcTalkRecept::UpdateAtch);
// 0x00A8538C
NpcTalkRecept::ExeHookFunc<NpcTalkRecept> NpcTalkRecept::s_ErrorHook(&NpcTalkRecept::UpdateError);

// 0x007989B0 (static initializer)

inline NpcTalkRecept::TalkCtrl::TalkCtrl(NpcTalkRecept* owner)
    : m_pOwner(owner), m_pStartCheck(NULL), m_pEndCheck(NULL), m_IsStartWaiting(false), m_State(STATE_NONE),
      m_NextState(STATE_NONE), m_Angle(0), m_TurnStep(0), m_IsCameraKept(false), m_IsCameraKeptAtEnd(false),
      m_Unknown16(false), m_IsWait(true), m_Unknown18(false), m_Phase(0), m_IsLookEnabled(false), m_IsLooking(false),
      m_LookTarget(LOOK_TARGET_NONE), m_LookKind(LOOK_KIND_NONE), m_MorphFrames(g_Unknown8816A4)
{
}

// 0x00230AF4 (name is ours)
void NpcTalkRecept::StartMessages()
{
    m_pLookRecept = NULL;
    m_pSpeaker = this;
    m_BellsDiff = 0;
    m_NextSpeaker = SPEAKER_NONE;
    m_BellsTiming = BELLS_TIMING_NONE;
    m_Mood = MOOD_NONE;
    m_pMail = NULL;
    m_Unknown20E = false;
    m_pPageEndFunc = NULL;
    m_pChoiceFunc = NULL;
    vf_0x100();
    vf_0x104();
    m_pNpc->vf_0x118();
    m_pLeader = this;
    if (m_Partners.m_pEnd != m_Partners.m_pBegin) {
        for (s32 i = 1; i < GetMemberNum(); i++) {
            m_Partners.m_pBegin[i - 1]->m_pLeader = this;
        }
    }
    script::Mgr* mgr = script::Mgr::s_pInstance;
    if (IFlowRecept::m_File.isEmpty()) {
        mgr->GetTalk()->SetRecept(this);
        ITalkRecept::GetOwner()->Next(true);
        m_IsStarted = true;
    } else {
        script::TalkSystem* talk = mgr->GetTalk();
        mgr->GetFlow()->SetRecept(this, talk);
        IFlowRecept::GetOwner()->Start(NULL, NULL);
    }
    vf_0x134();
}

// 0x0023AF98 (name is ours)
NpcTalkRecept::NpcTalkRecept(AcNpc* npc)
    : IFlowRecept(this), m_pNpc(npc), m_TalkCtrl(this), m_pHook(NULL), m_pHookRecept(NULL), m_pTextFilter(NULL),
      m_pTextCallback(NULL), m_ErrorMessage(-1), m_pPageEndFunc(NULL), m_pChoiceFunc(NULL), m_Unknown204(-1), m_Unknown208(0),
      m_IsStarted(false), m_Unknown20D(false), m_Unknown20E(false), m_ErrorState(ERROR_STATE_NONE), m_IsCheckDone(false), m_CheckTimer(0),
      m_NextSpeaker(SPEAKER_NONE), m_Mood(MOOD_NONE), m_BellsDiff(0), m_BellsTiming(BELLS_TIMING_NONE), m_pLeader(NULL),
      m_pSpeaker(NULL), m_pLookRecept(NULL), m_TalkPlayer(netgame::PLAYER_NO_MY_NO), m_pMail(NULL)
{
    m_Game = 0;
    m_WinMessage = -1;
    m_GameWinNum = 0;
    m_LoseMessage = -1;
    m_GameFile.clear();
    m_GameValue2 = 0;
    m_GameValue = 0;
    m_GameCount = 0;
    m_WinCount = 0;
    m_LoseCount = 0;
    m_Flags = BitFlag19();
    m_Flags.Set(FLAG_FACE_TALK, false);
    m_Flags.Set(FLAG_UNKNOWN_1, true);
    m_Flags.Set(FLAG_UNKNOWN_2, true);
    m_Flags.Set(FLAG_UNKNOWN_3, false);
    m_Flags.Set(FLAG_USE_BGM_MIX, true);
    m_FlowFlags[0] = 0;
    m_FlowFlags[1] = 0;
}

// 0x0023B2D8 slot 0x00 | slot vf_0x00 of script::ITalkRecept
// 0x0023B2C4 (deleting dtor)
// 0x00773644 (thunk)
// 0x00773630 (deleting thunk)
NpcTalkRecept::~NpcTalkRecept()
{
    if (m_Flags.Test(FLAG_MONEY_7)) {
        m_Flags.Set(FLAG_MONEY_7, false);
        BsTimeBelWindow::HideMoney();
    }
    if (m_Flags.Test(FLAG_MONEY_8)) {
        m_Flags.Set(FLAG_MONEY_8, false);
        BsTimeBelWindow::HideMoney();
    }
}

inline script::TalkPhrase* NpcTalkRecept::GetPhrase() const
{
    return ITalkRecept::GetOwner() != NULL ? ITalkRecept::GetOwner()->GetPhrase() : NULL;
}

inline void NpcTalkRecept::Join()
{
    m_Unknown20D = true;
    m_Flags.Set(FLAG_UNKNOWN_1, true);
    m_Flags.Set(FLAG_UNKNOWN_2, true);
    m_pTextFilter = NULL;
    m_pTextCallback = NULL;
    m_TalkCtrl.m_IsLookEnabled = false;
    m_TalkCtrl.m_LookKind = TalkCtrl::LOOK_KIND_NONE;
    m_pNpc->vf_0x124();
    m_pNpc->m_Audio.SetIsIgnoreMaster(true);
}

// (the target of the look changes)
inline void NpcTalkRecept::TalkCtrl::StartLookHead(u8 target)
{
    m_LookKind = LOOK_KIND_HEAD;
    m_LookTarget = target;
    m_IsLooking = false;
    UpdateLookHead();
}

inline void NpcTalkRecept::TalkCtrl::StartLookBody(u8 target)
{
    m_LookKind = LOOK_KIND_BODY;
    m_LookTarget = target;
    m_IsLooking = false;
    UpdateLookBody();
}

// (the code of EndEmoticons, whose result is not used)
inline void NpcTalkRecept::TalkCtrl::EndEmoticonsInline()
{
    AcNpc* npc = m_pOwner->m_pNpc;
    if (npc->m_Action.m_State == ACTION_EMOTICON && !npc->m_Action.m_IsInterruptible) {
        npc->m_Action.RequestState12(0, 0, g_Unknown8816A4);
    }
    NpcTalkRecept** end = m_pOwner->m_Partners.m_pEnd;
    for (NpcTalkRecept** it = m_pOwner->m_Partners.m_pBegin; it != end; ++it) {
        if (*it == NULL) {
            continue;
        }
        AcNpc* partner = (*it)->m_pNpc;
        if (partner->m_Action.m_State == ACTION_EMOTICON && !partner->m_Action.m_IsInterruptible) {
            partner->m_Action.RequestState12(0, 0, g_Unknown8816A4);
        }
    }
}

// 0x00230600 slot 0xFC | virtual slot, introduced by NpcTalkRecept
void NpcTalkRecept::vf_0xFC()
{
    m_Partners.Clear();
    m_pNpc->vf_0x120();
    Join();
    NpcTalkRecept** end = m_Partners.m_pEnd;
    for (NpcTalkRecept** it = m_Partners.m_pBegin; it != end; ++it) {
        (*it)->Join();
    }
}

// 0x00230708 slot 0x11C | slot 0x10 of script::IFlowRecept
// 0x00230700 (thunk)
s32 NpcTalkRecept::OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = IFlowRecept::OnEvent(flow, node);
    if (result != RESULT_NONE) {
        return result;
    }
    result = OnGameEvent(flow, node);
    if (result != RESULT_NONE) {
        return result;
    }
    const u8 id = node.GetId();
    switch (id) {
    case EVENT_MONEY:
        if (node.GetParam() != 0) {
            if (m_Flags.Test(FLAG_MONEY_7)) {
                m_Flags.Set(FLAG_MONEY_7, false);
                BsTimeBelWindow::HideMoney();
            }
        } else if (!BsTimeBelWindow::IsMoneyShown()) {
            m_Flags.Set(FLAG_MONEY_7, true);
            BsTimeBelWindow::ShowMoney(BsTimeBelWindow::MONEY_KIND_INVENTORY);
        }
        return RESULT_DONE;
    case EVENT_MEDALS:
        if (node.GetParam() != 0) {
            if (m_Flags.Test(FLAG_MONEY_8)) {
                m_Flags.Set(FLAG_MONEY_8, false);
                BsTimeBelWindow::HideMoney();
            }
        } else if (!BsTimeBelWindow::IsMoneyShown()) {
            m_Flags.Set(FLAG_MONEY_8, true);
            BsTimeBelWindow::ShowMoney(BsTimeBelWindow::MONEY_KIND_MEDALS);
        }
        return RESULT_DONE;
    case Event::KIND_NPC_PASS:
    case Event::KIND_PLAYER_PASS:
    case Event::KIND_BUY:
    case Event::KIND_SELL:
    case Event::KIND_PLAYER_PUT_AWAY:
    case Event::KIND_OPEN_PRESENT:
    case Event::KIND_NPC_WEAR:
    case Event::KIND_NPC_WEAR_30:
    case Event::KIND_NPC_GIVE_BACK:
    case Event::KIND_NPC_EAT:
    case Event::KIND_NPC_PUT_AWAY:
    case Event::KIND_OPEN_PRESENT_34:
    case Event::KIND_EXCHANGE:
    case Event::KIND_NPC_PASS_MAIL:
    case Event::KIND_PLAYER_PASS_MAIL:
    case Event::KIND_UNKNOWN_38:
    case Event::KIND_NPC_TAKE_OUT_MAIL:
    case Event::KIND_PUT_AWAY_MAIL:
    case Event::KIND_NPC_TOWEL: {
        const NpcModelBase* model = m_pNpc->vf_0xF4();
        if (model != NULL && (model->m_Flags & NpcModelBase::FLAG_UPPER_BODY) != 0) {
            return RESULT_DONE;
        }
        Event event(id);
        switch (id) {
        case Event::KIND_NPC_PASS:
        case Event::KIND_NPC_GIVE_BACK:
        case Event::KIND_NPC_PASS_MAIL:
            node.GetParam(&event.arg);
            event.SetTarget(0);
            break;
        case Event::KIND_PLAYER_PASS:
        case Event::KIND_PLAYER_PASS_MAIL:
            node.GetParam(&event.arg);
            event.SetTarget(1);
            break;
        }
        return m_ItemCtrl.Update(this, &event, NULL);
    }
    case EVENT_SET_FLAG:
    case EVENT_CLEAR_FLAG: {
        const u32 bit = node.GetParam();
        if (node.GetId() == EVENT_SET_FLAG) {
            if (bit < FLOW_FLAG_NUM) {
                m_FlowFlags[bit >> 3] |= 1 << (bit & 7);
            }
        } else if (bit < FLOW_FLAG_NUM) {
            m_FlowFlags[bit >> 3] &= ~(1 << (bit & 7));
        }
        return RESULT_DONE;
    }
    case EVENT_QUEST_SOUND:
        if (node.GetParam() != 0) {
            m_Flags.Set(FLAG_QUEST_ACHIEVE, true);
        } else {
            m_Flags.Set(FLAG_QUEST_START, true);
        }
        return RESULT_DONE;
    }
    return RESULT_NONE;
}

// 0x00230A70 slot 0x130 | virtual slot, introduced by NpcTalkRecept
void NpcTalkRecept::vf_0x130()
{
    script::Mgr* mgr = script::Mgr::s_pInstance;
    if (m_ErrorState == ERROR_STATE_SHOWN) {
        m_ErrorState = ERROR_STATE_NONE;
        vf_0x13C();
    }
    m_Flags.Set(FLAG_CHECK_DONE, false);
    if (IFlowRecept::GetOwner() != NULL) {
        mgr->GetFlow()->ReleaseRecept();
    } else {
        mgr->GetTalk()->ReleaseRecept();
    }
}

// 0x00230C80 (name is ours)
bool NpcTalkRecept::SetNumberWord(s32 value, u32 index, u32 a, u32 b)
{
    script::TalkPhrase* phrase = GetPhrase();
    if (phrase == NULL || script::StrMgr::s_pInstance == NULL) {
        return false;
    }
    script::WordNumDigit number;
    number.Func312CD4(value, a, b, NUMBER_ARG_3);
    phrase->SetTag4_6(number, index);
    return true;
}

// 0x00230D14 (name is ours)
bool NpcTalkRecept::SetStringWord(const char* name, s32 number, u32 index, u32 subIndex)
{
    script::TalkPhrase* phrase = GetPhrase();
    script::StrMgr* strings = script::StrMgr::s_pInstance;
    if (phrase == NULL || strings == NULL) {
        return false;
    }
    script::WordRes word;
    strings->Find(&word, name, number);
    phrase->SetWord2AC(word, index, subIndex);
    return true;
}

// 0x00230DA4 (name is ours)
bool NpcTalkRecept::SetWord(const script::IWord& word, u32 index, u32 subIndex)
{
    script::TalkPhrase* phrase = GetPhrase();
    if (phrase == NULL) {
        return false;
    }
    phrase->SetWord2AC(word, index, subIndex);
    return true;
}

// 0x00230DEC slot 0x12C | slot 0x24 of script::IFlowRecept
// 0x0077362C (thunk)
void NpcTalkRecept::OnFlowEnd()
{
    // empty (in the original too)
}

// 0x00230DF8 slot 0x120 | slot 0x0C of script::IFlowRecept
// 0x00230DF0 (thunk)
s32 NpcTalkRecept::OnBranch(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = IFlowRecept::OnBranch(index, node);
    if (result != RESULT_NONE) {
        return result;
    }
    const sead::FixedSafeString<32>* name = NULL;
    if (IFlowRecept::GetOwner() != NULL && IFlowRecept::GetOwner()->GetCurrent() != NULL) {
        name = &IFlowRecept::GetOwner()->GetCurrent()->m_Name;
    }
    switch (node.GetId()) {
    case BRANCH_GAME_96:
        if (name != NULL && m_Flags.Test(FLAG_GAME_FLOW)) {
            BranchFunc func = s_Branch96Table.Find(name->getCString());
            if (func != NULL) {
                result = (this->*func)(index, node);
            }
        }
        break;
    case BRANCH_GAME_97:
        if (name != NULL && m_Flags.Test(FLAG_GAME_FLOW)) {
            BranchFunc func = s_Branch97Table.Find(name->getCString());
            if (func != NULL) {
                result = (this->*func)(index, node);
            }
        }
        break;
    case BRANCH_FLAG: {
        const u32 bit = node.GetParam();
        *index = bit < FLOW_FLAG_NUM && ((m_FlowFlags[bit >> 3] >> (bit & 7)) & 1) != 0 ? 0 : 1;
        return RESULT_DONE;
    }
    }
    return result;
}

// 0x0023105C slot 0xB4
bool NpcTalkRecept::ProcessTag3(const script::Tag* tag)
{
    bool isDone = true;
    if (m_Flags.Test(FLAG_UNKNOWN_3)) {
        NpcTalkRecept** end = m_Partners.m_pEnd;
        for (NpcTalkRecept** it = m_Partners.m_pBegin; it != end; ++it) {
            if (!(*it)->ProcessTag3(tag)) {
                isDone = false;
            }
        }
    } else if (m_pSpeaker != this && m_pSpeaker != NULL) {
        return m_pSpeaker->ProcessTag3(tag);
    }
    const u8 emoticon = tag->index;
    AcNpc* npc = m_pNpc;
    if (!npc->IsFlag(AcNpc::FLAG_DRAWN) && emoticon != 0) {
        return isDone;
    }
    if (!m_Flags.Test(FLAG_UNKNOWN_3)) {
        if (npc->m_Action.IsRequested(ACTION_TURN) ||
            (npc->m_Action.m_State == ACTION_TURN && !npc->m_Action.m_IsInterruptible)) {
            return false;
        }
    }
    m_pNpc->m_Action.RequestState12(0, emoticon, g_Unknown8816A4);
    return isDone;
}

// 0x00231170 slot 0xA0
void NpcTalkRecept::OnBegin(u8)
{
    // empty (in the original too)
}

// 0x00231174 slot 0xE0
void NpcTalkRecept::OnTag16(const script::Tag* tag)
{
    u8 value;
    tag->GetArg(&value);
    switch (tag->index) {
    case 0: // who looks
        switch (value) {
        case 0:
            m_pLookRecept = NULL;
            break;
        case 1:
            m_pLookRecept = this;
            break;
        case 2:
        case 3:
        case 4: {
            const u32 partner = value - 2;
            if (static_cast<u32>(m_Partners.GetNum()) > partner) {
                m_pLookRecept = m_Partners.m_pBegin[partner];
            }
            break;
        }
        }
        break;
    case 1: // the target: with the head
        switch (value) {
        case 0:
            if (m_pLookRecept != NULL) {
                m_pLookRecept->m_TalkCtrl.StartLookHead(TalkCtrl::LOOK_TARGET_PLAYER);
            }
            break;
        case 1:
            if (m_pLookRecept != NULL) {
                if (m_pLookRecept != this) {
                    m_pLookRecept->m_TalkCtrl.StartLookHead(TalkCtrl::LOOK_TARGET_LEADER);
                }
            } else {
                demo::SetPartner(m_pNpc);
                m_pLeader->m_Flags.Set(FLAG_UNKNOWN_1, false);
            }
            break;
        case 2:
        case 3:
        case 4: {
            const u32 index = value - 2;
            if (m_Partners.GetNum() == 0) {
                break;
            }
            if (m_pLookRecept != NULL) {
                if (m_pLookRecept == this) {
                    m_pLookRecept->m_TalkCtrl.StartLookHead(0);
                }
            } else {
                NpcTalkRecept* partner = m_Partners.m_pBegin[index];
                demo::SetPartner(partner->m_pNpc);
                partner->m_Flags.Set(FLAG_UNKNOWN_1, false);
            }
            break;
        }
        }
        break;
    case 2: // with the body
        switch (value) {
        case 0:
            if (m_pLookRecept != NULL) {
                m_pLookRecept->m_TalkCtrl.StartLookBody(TalkCtrl::LOOK_TARGET_PLAYER);
            }
            break;
        case 1:
            if (m_pLookRecept != NULL) {
                if (m_pLookRecept != this) {
                    m_pLookRecept->m_TalkCtrl.StartLookBody(TalkCtrl::LOOK_TARGET_LEADER);
                }
            } else {
                demo::SetPartner(m_pNpc);
                m_pLeader->m_Flags.Set(FLAG_UNKNOWN_1, true);
            }
            break;
        case 2:
        case 3:
        case 4:
            if (m_Partners.m_pEnd == m_Partners.m_pBegin) {
                break;
            }
            if (m_pLookRecept != NULL) {
                if (m_pLookRecept == this) {
                    m_pLookRecept->m_TalkCtrl.StartLookBody(0);
                }
            } else {
                // (always the first partner)
                NpcTalkRecept* partner = m_Partners.m_pBegin[0];
                demo::SetPartner(partner->m_pNpc);
                partner->m_Flags.Set(FLAG_UNKNOWN_1, true);
            }
            break;
        }
        break;
    case 3: // the speaker of the next message
        if (value == 0 || value == 1 || value == 2 || value == 3) {
            SetNextSpeaker(static_cast<u8>(value + 1));
        }
        ITalkRecept::GetOwner()->RequestQuit(2, false, true);
        break;
    }
}

// 0x00231444 slot 0x30
void NpcTalkRecept::GetTag5_7(script::IWord*)
{
    // empty (in the original too)
}

// 0x00231448 slot 0x3C
void NpcTalkRecept::GetTag5_31(script::IWord*, u32)
{
    // empty (in the original too)
}

// 0x0023144C slot 0x134 | virtual slot, introduced by NpcTalkRecept
void NpcTalkRecept::vf_0x134()
{
    // empty (in the original too)
}

// 0x00231450 slot 0x104 | virtual slot, introduced by NpcTalkRecept
void NpcTalkRecept::vf_0x104()
{
    // empty (in the original too)
}

// 0x00231454 slot 0x110 | virtual slot, introduced by NpcTalkRecept
void NpcTalkRecept::vf_0x110()
{
    m_pNpc->vf_0x11C();
    m_Flags.Set(FLAG_GAME, false);
    m_Flags.Set(FLAG_GAME_FLOW, false);
    if (m_Flags.Test(FLAG_MONEY_7)) {
        m_Flags.Set(FLAG_MONEY_7, false);
        BsTimeBelWindow::HideMoney();
    }
    if (m_Flags.Test(FLAG_MONEY_8)) {
        m_Flags.Set(FLAG_MONEY_8, false);
        BsTimeBelWindow::HideMoney();
    }
    m_IsStarted = false;
}

// 0x002314E0 (name is ours)
void NpcTalkRecept::UpdateName()
{
    script::WordFix<9> name;
    u8 mode;
    if (GetName(&name, &mode)) {
        SetName(name, mode);
    }
}

// 0x0023154C (name after the tag)
bool NpcTalkRecept::SetTag5_32(const script::IWord& word, u32 index)
{
    script::TalkPhrase* phrase = GetPhrase();
    if (phrase == NULL) {
        return false;
    }
    phrase->SetTag5_32(word, index);
    return true;
}

// 0x0023158C slot 0xA4
void NpcTalkRecept::OnPageEnd(u8 value)
{
    switch (value) {
    case PAGE_END_BUY:
        StartItemEvent(Event::KIND_BUY, TARGET_DEFAULT, false);
        break;
    case PAGE_END_SELL:
        StartItemEvent(Event::KIND_SELL, TARGET_DEFAULT, false);
        break;
    case PAGE_END_EXCHANGE:
        StartItemEvent(Event::KIND_EXCHANGE, TARGET_DEFAULT, false);
        break;
    case PAGE_END_NPC_PASS:
        StartItemEvent(Event::KIND_NPC_PASS, TARGET_DEFAULT, false);
        break;
    case PAGE_END_PLAYER_PASS:
        StartItemEvent(Event::KIND_PLAYER_PASS, TARGET_DEFAULT, false);
        break;
    case PAGE_END_LETTER:
        if (SetHook(&s_LetterHook)) {
            ITalkRecept::GetOwner()->RequestQuit(0, false, false);
            SetEventState(0);
        }
        break;
    case PAGE_END_OPEN_PRESENT:
        StartItemEvent(Event::KIND_OPEN_PRESENT_34, TARGET_DEFAULT, false);
        break;
    case PAGE_END_NPC_WEAR_30:
        StartItemEvent(Event::KIND_NPC_WEAR_30, TARGET_DEFAULT, false);
        break;
    case PAGE_END_NPC_WEAR:
        StartItemEvent(Event::KIND_NPC_WEAR, TARGET_DEFAULT, false);
        break;
    case PAGE_END_CATCHPHRASE:
    case PAGE_END_NICKNAME:
    case PAGE_END_GREETING:
        OpenNameWindow(value);
        break;
    }
    if (m_pPageEndFunc != NULL) {
        PageEndFunc func = m_pPageEndFunc;
        m_pPageEndFunc = NULL;
        (this->*func)(value);
    }
    script::TalkSystem* talk = ITalkRecept::GetOwner();
    if (talk != NULL && talk->IsJumpEnd()) {
        if (m_Flags.Test(FLAG_QUEST_START)) {
            m_Flags.Set(FLAG_QUEST_START, false);
            SoundMgr::PlaySound(SE_SYS_QUEST_START);
            talk->SetWaitIcon(0, QUEST_START_WAIT);
        }
        if (m_Flags.Test(FLAG_QUEST_ACHIEVE)) {
            m_Flags.Set(FLAG_QUEST_ACHIEVE, false);
            SoundMgr::PlaySound(SE_SYS_QUEST_ACHIEVE);
            talk->SetWaitIcon(0, QUEST_ACHIEVE_WAIT);
        }
    }
}

// 0x0023182C slot 0xB0
bool NpcTalkRecept::ProcessTag2(const script::Tag* tag)
{
    bool isDone = true;
    if (m_Flags.Test(FLAG_UNKNOWN_3)) {
        NpcTalkRecept** end = m_Partners.m_pEnd;
        for (NpcTalkRecept** it = m_Partners.m_pBegin; it != end; ++it) {
            if (!(*it)->ProcessTag2(tag)) {
                isDone = false;
            }
        }
        return isDone;
    }
    if (m_pSpeaker != this && m_pSpeaker != NULL) {
        return m_pSpeaker->ProcessTag2(tag);
    }
    const u8 emoticon = tag->index + EMOTICON_TAG2_BEGIN;
    if (m_pNpc->IsFlag(AcNpc::FLAG_DRAWN)) {
        if (emoticon == EMOTICON_54) {
            PlayerStartStartle(0);
        }
    } else if (emoticon != 0) {
        return isDone;
    }
    m_pNpc->m_Action.RequestState12(0, emoticon, g_Unknown8816A4);
    return isDone;
}

// 0x00231918 slot 0x100 | virtual slot, introduced by NpcTalkRecept
void NpcTalkRecept::vf_0x100()
{
    // empty (in the original too)
}

// 0x0023191C (name is ours)
void NpcTalkRecept::ShowNpc()
{
    m_pNpc->OnFlag(AcNpc::FLAG_DRAW);
}

// 0x00231930 (name after the tag)
bool NpcTalkRecept::SetTag4_19(u32 value, u32 index)
{
    script::TalkPhrase* phrase = GetPhrase();
    if (phrase == NULL || script::StrMgr::s_pInstance == NULL) {
        return false;
    }
    phrase->SetTag4_19(value, index);
    return true;
}

// 0x00231988 slot 0x114 | slot 0x18 of script::IFlowRecept
// 0x00231980 (thunk)
bool NpcTalkRecept::IsContinue()
{
    if (m_Flags.Test(FLAG_GAME) && IFlowRecept::GetOwner() != NULL && !m_Flags.Test(FLAG_GAME_FLOW)) {
        sead::FixedSafeString<32> name;
        switch (m_Game) {
        case GAME_JANKEN:
            name.copy(sead::SafeStringBase<char>("NNPC_Sp_Game01"));
            break;
        case GAME_QUIZ:
            name.copy(sead::SafeStringBase<char>("NNPC_Sp_Game02"));
            m_pPageEndFunc = &NpcTalkRecept::OnQuizPageEnd;
            break;
        case GAME_ATCH:
            name.copy(sead::SafeStringBase<char>("NNPC_Sp_Game03"));
            break;
        default:
            return false;
        }
        m_Flags.Set(FLAG_GAME_FLOW, true);
        IFlowRecept::GetOwner()->Start(name.getCString(), NULL);
    }
    return true;
}

// 0x00231ADC slot 0x9C
void NpcTalkRecept::OnMessageStart(script::TalkLabel* message)
{
    if (IFlowRecept::GetOwner() != NULL && message->m_Index >= 0) {
        return;
    }
    if (!message->HasLabel()) {
        script::TalkSystem* talk = ITalkRecept::GetOwner();
        script::TalkAttribute attribute;
        const s32 num = talk->GetTextNum();
        SearchCand<256> cand;
        cand.Clear();
        u8 playerSex = 0;
        if (PlayerGetOwnSvPlayer() != NULL) {
            playerSex = (PlayerGetOwnSvPlayer()->playerInfo.playerData.gender & 1) != 0 ? 2 : 1;
        }
        for (s32 i = 0; i < num; i++) {
            attribute = script::TalkAttribute(talk, i);
            const u8 sex = attribute.GetPlayerSex();
            if (attribute.IsRandom() && attribute.IsHour(talk) && attribute.IsDay(talk) && attribute.IsMonth(talk) &&
                (sex == 0 || sex == playerSex) && (m_pTextFilter == NULL || m_pTextFilter(&attribute, i))) {
                cand.Add(i);
            }
        }
        if (m_pTextCallback != NULL) {
            m_pTextCallback(&cand);
        }
        m_pTextFilter = NULL;
        m_pTextCallback = NULL;
        const s32 index = cand.Pick();
        message->SetIndex(index >= 0 ? index : 0);
    }
    m_IsStarted = false;
}

// 0x00231CE0 (name is ours)
void NpcTalkRecept::ShowMoney()
{
    if (!BsTimeBelWindow::IsMoneyShown()) {
        m_Flags.Set(FLAG_MONEY_7, true);
        BsTimeBelWindow::ShowMoney(BsTimeBelWindow::MONEY_KIND_INVENTORY);
    }
}

// 0x00231D14 (name is ours)
s32 NpcTalkRecept::EventJanken(libms::Flow*, const libms::FlowNodeEvent& node)
{
    u16 low;
    u16 high;
    node.GetParams(&low, &high);
    if (low == 0) {
        if (SetHook(&s_JankenHook)) {
            m_pNpc->m_Action.RequestState13(0, HumanAnimName::JANKEN_POSE_1, 2, 0.0f, g_Unknown8816A4, 0);
        }
        PlayerStartJankenPose();
        return RESULT_DONE;
    }
    return RESULT_NONE;
}

// 0x00231DA8 (name is ours)
s32 NpcTalkRecept::EventAtch(libms::Flow*, const libms::FlowNodeEvent& node)
{
    u16 low;
    u16 high;
    node.GetParams(&low, &high);
    switch (low) {
    case 0:
        if (stage::GetCurrent() != stage::NAME_CAMP_NPC) {
            camera::StartState17();
        }
        return RESULT_DONE;
    case 1:
        if (Controller::IsTrig(Controller::DPAD_LEFT)) {
            m_GameValue = DIRECTION_LEFT;
        } else if (Controller::IsTrig(Controller::DPAD_RIGHT)) {
            m_GameValue = DIRECTION_RIGHT;
        } else if (Controller::IsTrig(Controller::DPAD_UP)) {
            m_GameValue = DIRECTION_UP;
        } else if (Controller::IsTrig(Controller::DPAD_DOWN)) {
            m_GameValue = DIRECTION_DOWN;
        } else {
            return RESULT_WAIT;
        }
        m_GameValue2 = GetRandom(DIRECTION_NUM);
        m_pNpc->Func579DE4(m_GameValue, m_GameValue2);
        return RESULT_DONE;
    case 2:
        StartAtch(m_pNpc);
        return RESULT_DONE;
    }
    return RESULT_NONE;
}

// 0x00231ED4 (name is ours)
void NpcTalkRecept::StartCamera(bool isFocus)
{
    if (isFocus) {
        const nn::math::VEC3* position = static_cast<const nn::math::VEC3*>(m_pNpc->vf_0x5C());
        if (position != NULL) {
            camera::FocusOn(position);
        }
    }
    if (m_Flags.Test(FLAG_USE_BGM_MIX) && !m_Flags.Test(FLAG_BGM_MIX)) {
        audio::bgm::GetTrackMixer()->AddMix(audio::bgm::TrackMixer::MIX_UNKNOWN_34);
        m_Flags.Set(FLAG_BGM_MIX, true);
    }
}

// 0x00231F3C slot 0xE4
void NpcTalkRecept::OnTag13_0(SeID sound)
{
    if (m_pNpc != NULL) {
        m_pNpc->m_Audio.StartSound(sound);
    }
}

// 0x00231F58 slot 0x34
void NpcTalkRecept::GetWord238(script::IWord*)
{
    // empty (in the original too)
}

// 0x00236C00 (name is ours)
s32 NpcTalkRecept::StartMessageWithCheck(s32 number, const char* file, sead::IDelegateR<bool>* check, bool isNoName,
                                         bool isClose, u8 waitIcon)
{
    switch (GetEventState()) {
    case 1: { // the window with or without a name
        m_Flags.Set(FLAG_CHECK, true);
        script::TalkSystem* talk = ITalkRecept::GetOwner();
        if (talk->CanQuit(false) &&
            (m_Flags.Test(FLAG_CHECK_DONE) ? m_Flags.Test(FLAG_CHECK_NO_NAME)
                                           : talk->m_pAttribute->GetWindow() == WINDOW_NO_NAME) != isNoName) {
            talk->RequestQuit(0, false, false);
            NextEventState();
        } else {
            if (talk->IsKept()) {
                talk->SetJumped();
            } else if (talk->IsIdle()) {
                script::WordFix<9> name;
                static_cast<script::IWord&>(name).Clear();
                SetName(name, NAME_MODE_NONE);
            }
            SetEventState(3);
        }
        m_Flags.Set(FLAG_CHECK_NO_NAME, isNoName);
        break;
    }
    case 2:
        if (ITalkRecept::GetOwner()->IsClosed()) {
            if (isNoName) {
                ClearJumpName();
            } else {
                SetJumpName();
            }
            ITalkRecept::GetOwner()->Continue();
            ITalkRecept::GetOwner()->SetWaitIcon(waitIcon);
            SetEventState(4);
        }
        break;
    case 3:
        ITalkRecept::GetOwner()->SetWaitIcon(waitIcon);
        SetEventState(4);
        break;
    case 4:
        if (ITalkRecept::GetOwner()->IsPageWait()) {
            NextEventState();
            m_CheckTimer = CHECK_TIME;
            m_IsCheckDone = false;
        }
        break;
    case 5:
        if (m_CheckTimer != 0) {
            m_CheckTimer--;
        }
        if (!m_IsCheckDone) {
            s_pCheckRecept = this;
            m_IsCheckDone = check->invoke();
            s_pCheckRecept = NULL;
        }
        if (m_CheckTimer == 0) {
            script::TalkSystem* talk = ITalkRecept::GetOwner();
            if (m_ErrorState == ERROR_STATE_SET) {
                talk->HideWaitIcon(false);
                talk->SetJumped();
                talk->RequestQuit(0, false, false);
                script::WordFix<9> name;
                static_cast<script::IWord&>(name).Clear();
                SetName(name, NAME_MODE_NONE);
                if (SetHook(&s_ErrorHook)) {
                    m_ErrorState = ERROR_STATE_CLOSE;
                }
            } else if (m_IsCheckDone && talk->CanQuit(false)) {
                ITalkRecept::GetOwner()->HideWaitIcon(false);
                ITalkRecept::GetOwner()->SetJumped();
                NextEventState();
                m_Flags.Set(FLAG_CHECK_DONE, true);
                m_Flags.Set(FLAG_CHECK, false);
                m_Flags.Set(FLAG_CHECK_CLOSE, isClose);
            }
        }
        break;
    }
    sead::FixedSafeString<32> name;
    name.copy(sead::SafeStringBase<char>(file));
    return IFlowRecept::GetOwner()->GetCurrent()->StartMessage(name, number);
}

// 0x002371DC (name is ours)
bool NpcTalkRecept::SetNumberWord(s32 value, u32 index, u32 digits)
{
    script::TalkPhrase* phrase = GetPhrase();
    if (phrase == NULL || script::StrMgr::s_pInstance == NULL) {
        return false;
    }
    script::WordNumDigit number;
    number.Func5E3D70(value, digits);
    phrase->SetTag4_6(number, index);
    return true;
}

// 0x00237260 slot 0xA8
void NpcTalkRecept::OnChoice(const script::ChoiceItem* item, s32 cursor)
{
    if (m_pChoiceFunc != NULL) {
        ChoiceFunc func = m_pChoiceFunc;
        m_pChoiceFunc = NULL;
        (this->*func)(item, cursor);
    }
}

// 0x002372D4 slot 0xAC
void NpcTalkRecept::OnEnd()
{
    if (m_Flags.Test(FLAG_KEEP_EMOTICON)) {
        m_Flags.Set(FLAG_KEEP_EMOTICON, false);
    } else {
        m_TalkCtrl.EndEmoticons();
    }
    NpcTalkRecept** end = m_Partners.m_pEnd;
    for (NpcTalkRecept** it = m_Partners.m_pBegin; it != end; ++it) {
        (*it)->m_TalkCtrl.EndEmoticonsInline();
    }
}

// 0x002373CC slot 0x88
s32 NpcTalkRecept::GetValue88(u8)
{
    return -1;
}

// 0x002373D4 slot 0x40
void NpcTalkRecept::GetWord298(script::WordKey<9, int>*, u32)
{
    // empty (in the original too)
}

// 0x002373D8 slot 0x28
void NpcTalkRecept::GetTag5_3(script::IWord*)
{
    // empty (in the original too)
}

// 0x002373DC slot 0x24
void NpcTalkRecept::GetTag5_2(script::IWord*)
{
    // empty (in the original too)
}

// 0x002373E0 (name is ours)
bool NpcTalkRecept::UpdateJanken()
{
    HumanModel* model = m_pNpc->m_pModel;
    switch (model->m_AnimIds[HumanModel::ANIM_SLOT_BODY]) {
    case HumanAnimName::JANKEN_POSE_1:
        if (!model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            return false;
        }
        m_pNpc->m_Action.RequestState13(0, HumanAnimName::JANKEN_POSE_2, 2, 0.0f, g_Unknown8816A4, 0);
        return true;
    case HumanAnimName::JANKEN_HOI_1:
    case HumanAnimName::JANKEN_HOI_2:
        return true;
    }
    return false;
}

// 0x00237470 (name is ours)
bool NpcTalkRecept::UpdateAtch()
{
    HumanModel* model = m_pNpc->m_pModel;
    switch (model->m_AnimIds[HumanModel::ANIM_SLOT_BODY]) {
    case HumanAnimName::ATCH_POSE_1:
        if (!m_pNpc->m_Action.IsRequested(ACTION_ANIM) && model->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
            m_pNpc->m_Action.RequestState13(0, HumanAnimName::ATCH_POSE_2, 2, 0.0f, g_Unknown8816A4, 0);
            return true;
        }
        return false;
    case HumanAnimName::ATCH_POSE_2:
    case HumanAnimName::ATCH_LEFT:
    case HumanAnimName::ATCH_RIGHT:
    case HumanAnimName::ATCH_UP:
    case HumanAnimName::ATCH_DOWN:
        return true;
    }
    return false;
}

// (inline) the bells of m_BellsDiff
inline void NpcTalkRecept::ApplyBells()
{
    SvPlayer* player = SvGetCurrentPlayer();
    s32 bells = m_BellsDiff;
    if (player != NULL && bells != 0) {
        if (bells > 0) {
            Func2C00A8(&player->inventory, bells);
            GetCensus()->AddBellsEarned(bells);
        } else {
            bells = -bells;
            Func2C02C8(&player->inventory, bells);
            GetCensus()->AddBellsSpent(bells);
        }
    }
    m_BellsDiff = 0;
    m_BellsTiming = BELLS_TIMING_NONE;
}

// 0x00237534 slot 0x10C | virtual slot, introduced by NpcTalkRecept
void NpcTalkRecept::vf_0x10C(const Event*)
{
    if (m_BellsTiming == BELLS_TIMING_RECEIVE) {
        ApplyBells();
    }
}

// 0x002375C4 (name is ours)
void NpcTalkRecept::SetNextSpeaker(u32 speaker)
{
    m_NextSpeaker = speaker;
    NpcTalkRecept** end = m_Partners.m_pEnd;
    for (NpcTalkRecept** it = m_Partners.m_pBegin; it != end; ++it) {
        AcNpc* npc = (*it)->m_pNpc;
        if (npc != NULL) {
            npc->OnFlag(AcNpc::FLAG_MATRIX_DIRTY);
        }
    }
}

// 0x00237604 (name is ours)
void NpcTalkRecept::SetJumpName()
{
    script::WordFix<9> name;
    u8 mode;
    if (m_pLeader == NULL) {
        return;
    }
    script::TalkSystem* talk = m_pLeader->ITalkRecept::GetOwner();
    if (talk != NULL && GetName(&name, &mode)) {
        talk->GetJump()->SetName(name, mode);
    }
}

// 0x0023768C (name is ours)
void NpcTalkRecept::OnQuizPageEnd(u8 value)
{
    switch (value) {
    case 1: { // a question
        sead::FixedSafeString<32> file(sead::SafeStringBase<char>("NPC_Game02_Quiz"));
        ITalkRecept::GetOwner()->Jump(-1, file.getCString(), NULL, NAME_MODE_NONE);
        m_pPageEndFunc = &NpcTalkRecept::OnQuizQuestion;
        break;
    }
    case 2: // won
        m_WinCount = 1;
        m_LoseCount = 0;
        break;
    case 3: // lost
        m_WinCount = 0;
        m_LoseCount = 1;
        break;
    }
}

// 0x00237788 (name is ours)
void NpcTalkRecept::SetFlow(const char* name)
{
    sead::FormatFixedSafeString<64> file("NNPC_%s", name);
    SetStart(file.getCString(), file.getCString());
}

// 0x002377D4 slot 0x2C
void NpcTalkRecept::GetWord228(script::WordKey<9, int>* words, u32 index)
{
    if (!words[index].IsEmpty()) {
        return;
    }
    mySearchCand<256> cand;
    cand.m_Num = VILLAGER_NUM;
    cand.Clear();
    SvNpc* npcs = GetGardenPlus()->data.npcData.villagers.npcs;
    for (s32 i = 0; i < VILLAGER_NUM; i++) {
        if (event::Func300928(npcs, i) != NULL) {
            cand.Add(i);
        }
    }
    for (s32 i = 0; i < VILLAGER_NUM; i++) {
        if (!words[i].IsEmpty()) {
            cand.Remove(words[i].m_Key);
        }
    }
    const s32 villager = cand.Pick();
    if (villager < 0) {
        return;
    }
    const SvNpc* npc = static_cast<const SvNpc*>(event::Func300928(npcs, villager));
    if (npc != NULL) {
        const u16 id = npc->npc.villagerId;
        script::WordFix<9> word;
        Func56E35C(&word, &id);
        words[index].m_Key = villager;
        static_cast<script::IWord&>(words[index]).Copy(word);
    }
}

// 0x00237B68 (name is ours)
void NpcTalkRecept::ClearJumpName()
{
    script::WordFix<9> name;
    static_cast<script::IWord&>(name).Clear();
    ITalkRecept::GetOwner()->GetJump()->SetName(name, NAME_MODE_NONE);
}

// 0x00237BC8 (name is ours)
s32 NpcTalkRecept::Branch96Janken(u32* index, const libms::FlowNodeBranch& node)
{
    switch (node.GetParam()) {
    case 0:
        if (m_GameWinNum > 1) {
            SetNumberWord(m_GameWinNum, 0, 10, 10);
            *index = 1;
        } else {
            *index = 0;
        }
        return RESULT_DONE;
    case 1: // the game goes on
        *index = m_GameWinNum > m_WinCount && m_GameWinNum > m_LoseCount ? 0 : 1;
        return RESULT_DONE;
    case 2: // the player has won
        *index = m_GameWinNum > m_WinCount ? 1 : 0;
        return RESULT_DONE;
    }
    return RESULT_NONE;
}

// 0x00237CD8 (name is ours)
s32 NpcTalkRecept::Branch96Atch(u32* index, const libms::FlowNodeBranch& node)
{
    if (node.GetParam() != 0) {
        return RESULT_NONE;
    }
    if (m_GameValue == m_GameValue2) {
        *index = 0;
    } else {
        m_LoseCount++;
        *index = 1;
    }
    m_pNpc->Func579FFC();
    return RESULT_DONE;
}

// 0x00237D3C (name is ours)
s32 NpcTalkRecept::Branch97Janken(u32* index, const libms::FlowNodeBranch& node)
{
    switch (node.GetParam()) {
    case 0: { // the result of the hands
        script::TalkSystem* talk = ITalkRecept::GetOwner();
        if (talk == NULL || talk->GetChoice() == NULL) {
            return RESULT_NONE;
        }
        const u8 own = m_GameValue;
        const u8 player = talk->GetChoice()->CallGetCursor();
        if ((player == 0 && own == 1) || (player == 1 && own == 2) || (player == 2 && own == 0)) {
            *index = 0;
            m_WinCount++;
            m_GameCount++;
        } else if ((own == 0 && player == 1) || (own == 1 && player == 2) || (own == 2 && player == 0)) {
            *index = 2;
            m_LoseCount++;
            m_GameCount++;
        } else {
            *index = 1;
        }
        m_pNpc->m_Action.RequestState0(0, g_Unknown8816A4);
        PlayerStartTalkOnLand(true);
        return RESULT_DONE;
    }
    case 1: // the hand of the NPC
        m_GameValue = GetRandom(HAND_NUM);
        *index = m_GameValue;
        switch (GetEventState()) {
        case 0:
            m_pNpc->m_Action.RequestState13(0, HumanAnimName::JANKEN_HOI_1, 2, 0.0f, g_Unknown8816A4, 0);
            PlayerStartJankenHoi();
            NextEventState();
            return RESULT_WAIT;
        case 1:
            if (m_pNpc->m_pModel->IsAnimFinished(HumanModel::ANIM_SLOT_BODY)) {
                m_pNpc->m_Action.RequestState13(0, HumanAnimName::JANKEN_HOI_2, 2, 0.0f, g_Unknown8816A4, 0);
                return RESULT_DONE;
            }
            break;
        }
        return RESULT_WAIT;
    }
    return RESULT_NONE;
}

// 0x00237F88 (name is ours)
s32 NpcTalkRecept::Branch97Atch(u32* index, const libms::FlowNodeBranch& node)
{
    if (node.GetParam() != 0) {
        return RESULT_NONE;
    }
    if (m_LoseCount <= 1) {
        *index = 0;
    } else if (m_LoseCount <= 2) {
        *index = 1;
    } else {
        *index = 2;
    }
    return RESULT_DONE;
}

// 0x00237FD8 slot 0x108 | virtual slot, introduced by NpcTalkRecept
void NpcTalkRecept::vf_0x108(const Event*)
{
    if (m_BellsTiming == BELLS_TIMING_PASS) {
        ApplyBells();
    }
}

// 0x00238068 (name is ours)
s32 NpcTalkRecept::StartMessageSync(s32 number, const char* file, bool isNoName, bool isClose)
{
    if (netgame::IsMultiplePlayer()) {
        if (GetEventState() == 0) {
            m_pNpc->Func5795DC();
            NextEventState();
        }
        return StartMessageWithCheck(number, file, &m_pNpc->m_Delegate990, isNoName, isClose, 3);
    }
    sead::FixedSafeString<32> name;
    name.copy(sead::SafeStringBase<char>(file));
    return IFlowRecept::GetOwner()->GetCurrent()->StartMessage(name, number);
}

// 0x00238190 slot 0x98
void NpcTalkRecept::OnMessage(script::TalkLabel* message)
{
    if (m_NextSpeaker == SPEAKER_NONE) {
        return;
    }
    switch (m_NextSpeaker) {
    case 0:
        if (m_pSpeaker == this) {
            if (m_Partners.GetNum() != 0) {
                m_pSpeaker = m_Partners.m_pBegin[0];
            }
        } else {
            m_pSpeaker = this;
        }
        break;
    case 1:
        m_pSpeaker = this;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7: {
        const u32 partner = m_NextSpeaker - 2;
        if (static_cast<u32>(m_Partners.GetNum()) > partner) {
            m_pSpeaker = m_Partners.m_pBegin[partner];
        }
        break;
    }
    }
    m_NextSpeaker = SPEAKER_NONE;
    if (m_pSpeaker == NULL) {
        return;
    }
    if (!m_TalkCtrl.m_Unknown16) {
        const nn::math::VEC3* position = static_cast<const nn::math::VEC3*>(m_pSpeaker->m_pNpc->vf_0x5C());
        if (position != NULL) {
            camera::FocusOnUpdate(position);
        }
    }
    script::WordFix<9> name;
    u8 mode = NAME_MODE_NONE;
    if (m_pSpeaker->GetName(&name, &mode)) {
        message->SetName(name, mode);
    }
    script::TalkPhrase* phrase = GetPhrase();
    if (phrase != NULL) {
        phrase->ClearTag5_7();
        phrase->ClearWord238();
        phrase->ClearTag5_12();
        phrase->ClearExtra();
    }
}

// 0x00238314 (name is ours)
bool NpcTalkRecept::SetError(const sead::SafeStringBase<char>& file, s32 number)
{
    if (m_ErrorState != ERROR_STATE_NONE) {
        return false;
    }
    m_ErrorState = ERROR_STATE_SET;
    m_ErrorFile.copy(file);
    m_ErrorMessage = number;
    return true;
}

// 0x00238350 (name is ours)
bool NpcTalkRecept::SetError()
{
    if (m_ErrorState != ERROR_STATE_NONE) {
        return false;
    }
    m_ErrorState = ERROR_STATE_SET;
    m_ErrorFile.clear();
    m_ErrorMessage = -1;
    return true;
}

// 0x0023838C (name is ours)
bool NpcTalkRecept::SetDesignWord(const SvMyDesign* design)
{
    script::TalkPhrase* phrase = GetPhrase();
    if (phrase == NULL || script::StrMgr::s_pInstance == NULL) {
        return false;
    }
    DesignWords words(design);
    phrase->SetTag17_5(words.title);
    return true;
}

// 0x00238440 (name is ours)
bool NpcTalkRecept::StartAtch(AcNpc* npc)
{
    npc->m_Flags.Set(AcNpc::FLAG_UNKNOWN_15, true);
    PlayerStartAtchPoseAction();
    return npc->m_pRecept->StartAtchHook();
}

// 0x0023846C (name is ours)
bool NpcTalkRecept::StartAtchHook()
{
    if (!SetHook(&s_AtchHook)) {
        return false;
    }
    m_pNpc->m_Action.RequestState13(0, HumanAnimName::ATCH_POSE_1, 2, 0.0f, g_Unknown8816A4, 0);
    return true;
}

// 0x002384CC slot 0xC0
void NpcTalkRecept::OnTag7_18(u8 game, u8 winNum, u16 winMessage, u16 loseMessage)
{
    script::TalkSystem* talk = ITalkRecept::GetOwner();
    if (talk == NULL) {
        return;
    }
    const sead::FixedSafeString<32>* file = talk->GetMessageFile();
    m_LoseMessage = loseMessage;
    m_Game = game;
    m_GameWinNum = winNum != 0 ? winNum : 1;
    m_WinMessage = winMessage;
    m_GameFile.copy(sead::SafeStringBase<char>(file->getCString()));
    m_GameValue2 = 0;
    m_GameValue = 0;
    m_GameCount = 0;
    m_WinCount = 0;
    m_LoseCount = 0;
    m_Flags.Set(FLAG_GAME, true);
}

// 0x00238588 (name is ours)
bool NpcTalkRecept::UpdateError()
{
    script::TalkSystem* talk = ITalkRecept::GetOwner();
    script::FlowSystem* flow = IFlowRecept::GetOwner();
    switch (m_ErrorState) {
    case ERROR_STATE_CLOSE:
        if (talk->IsClosed()) {
            if (flow != NULL) {
                flow->Abort();
            }
            m_ErrorState = ERROR_STATE_FLOW;
            ClearJumpName();
        }
        return false;
    case ERROR_STATE_FLOW:
        if (flow != NULL && !flow->IsFinished()) {
            return false;
        }
        if (!m_ErrorFile.isEmpty()) {
            SetFile(m_ErrorFile.getCString());
            SetNumberText(m_ErrorMessage);
            talk->Next(true);
            m_IsStarted = true;
        }
        m_ErrorState = ERROR_STATE_SHOWN;
        return true;
    }
    return false;
}

// 0x00238720 slot 0x13C | virtual slot, introduced by NpcTalkRecept
bool NpcTalkRecept::vf_0x13C()
{
    if (m_Flags.Test(FLAG_RETURN_TO_LOAD)) {
        SvReturnToLoad();
        return true;
    }
    return false;
}

// 0x0023873C (name is ours)
void NpcTalkRecept::OnQuizChoice(const script::ChoiceItem*, s32)
{
    script::TalkSystem* talk = ITalkRecept::GetOwner();
    if (talk == NULL || talk->GetChoice() == NULL) {
        return;
    }
    switch (talk->GetChoice()->CallGetChosenItem()->GetData()) {
    case QUIZ_DATA_RIGHT: {
        sead::FixedSafeString<32> file(sead::SafeStringBase<char>("BO_Sp_Game02"));
        OnStartMessage(&file);
        talk->Jump(GetRandom(2) + 6, file.getCString(), NULL, NAME_MODE_NONE);
        break;
    }
    case QUIZ_DATA_WRONG: {
        sead::FixedSafeString<32> file(sead::SafeStringBase<char>("BO_Sp_Game02"));
        OnStartMessage(&file);
        talk->Jump(GetRandom(2) + 4, file.getCString(), NULL, NAME_MODE_NONE);
        SetStringWord("STR_Game02_Answer", m_GameValue, 9, 0);
        break;
    }
    }
    m_pPageEndFunc = &NpcTalkRecept::OnQuizPageEnd;
}

// 0x0023897C (name is ours)
s32 NpcTalkRecept::StartMessageWithSave(s32 number, const char* file, SvStepInner* step, bool isNoName, bool isClose)
{
    if (GetEventState() == 0) {
        m_SaveHook.m_pStep = step;
        m_SaveHook.m_pRecept = this;
        m_SaveHook.m_Step = 0;
        NextEventState();
    }
    return StartMessageWithCheck(number, file, &m_SaveHook, isNoName, isClose, 1);
}

// 0x002389EC slot 0xEC
void NpcTalkRecept::OnTag13_4(const script::Tag* tag)
{
    u8 value;
    tag->GetArg(&value);
    if (value < 6) {
        m_Mood = s_TagMoods[value];
    }
}

// 0x00238A20 slot 0x38
void NpcTalkRecept::GetTag5_12(script::IWord*)
{
    // empty (in the original too)
}

// 0x00238A24 (name is ours)
void NpcTalkRecept::OnQuizQuestion(u8 value)
{
    if (value != 1) {
        return;
    }
    script::TalkSystem* talk = ITalkRecept::GetOwner();
    if (talk == NULL) {
        return;
    }
    const s32 answers = talk->GetMessageIndex() * QUIZ_ANSWER_NUM;
    m_GameValue = GetRandom(QUIZ_RIGHT_NUM) + answers;
    script::ChoiceItemData right("STR_Game02_Answer", m_GameValue, 0, 0, QUIZ_DATA_RIGHT, script::ChoiceItem::KIND_DECIDE);
    right.SetPunctuation(QUIZ_PUNCTUATION);
    BitSet32 wrong(QUIZ_ANSWER_NUM, QUIZ_WRONG_BITS);
    const s32 rightIndex = GetRandom(QUIZ_CHOICE_NUM);
    talk->StartChoice();
    for (s32 i = 0; i < QUIZ_CHOICE_NUM; i++) {
        if (i == rightIndex) {
            talk->SetChoiceItem(i, &right);
        } else {
            const s32 answer = wrong.PickRandom();
            wrong.Remove(answer);
            script::ChoiceItemData data("STR_Game02_Answer", answer + answers, 0, 0, QUIZ_DATA_WRONG,
                                        script::ChoiceItem::KIND_DECIDE);
            data.SetPunctuation(QUIZ_PUNCTUATION);
            talk->SetChoiceItem(i, &data);
        }
    }
    talk->SetChoiceNum(QUIZ_CHOICE_NUM, -1);
    m_pChoiceFunc = &NpcTalkRecept::OnQuizChoice;
}

// 0x00238B8C (name after the address)
void NpcTalkRecept::Func238B8C(bool on)
{
    if (on) {
        m_pNpc->OnFlag(AcNpc::FLAG_UNKNOWN_2);
        m_pNpc->OnFlag(AcNpc::FLAG_UNKNOWN_1);
    } else {
        m_pNpc->OffFlag(AcNpc::FLAG_UNKNOWN_2);
        m_pNpc->OffFlag(AcNpc::FLAG_UNKNOWN_1);
    }
}

// 0x00238BC4 (name is ours)
bool NpcTalkRecept::UpdateLetter()
{
    script::TalkSystem* talk = ITalkRecept::GetOwner();
    switch (GetEventState()) {
    case 0:
        if (talk == NULL || !talk->IsClosed()) {
            return false;
        }
        if (m_pMail == NULL) {
            return talk->Continue();
        }
        BsMenuMgr::OpenLetter(m_pMail, 0, BsMenuMgr::MENU_LETTER);
        NextEventState();
        return false;
    case 1:
        if (BsMenuMgr::IsIdle() && talk->Continue()) {
            SetEventState(0);
            return true;
        }
        break;
    }
    return false;
}

// 0x00238CB0 (name is ours)
void NpcTalkRecept::SetJumpSpeakerName()
{
    script::WordFix<9> name;
    u8 mode;
    if (m_pLeader == NULL) {
        return;
    }
    script::TalkSystem* talk = m_pLeader->ITalkRecept::GetOwner();
    if (talk != NULL && m_pSpeaker->GetName(&name, &mode)) {
        talk->GetJump()->SetName(name, mode);
    }
}

// 0x00238D38 (name is ours)
s32 NpcTalkRecept::OnGameEvent(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    if (!m_Flags.Test(FLAG_GAME_FLOW)) {
        return RESULT_NONE;
    }
    script::FlowSeq* seq = IFlowRecept::GetOwner()->GetCurrent();
    if (node.GetId() != EVENT_MESSAGE) {
        return RESULT_NONE;
    }
    EventFunc func = s_GameEventTable.Find(seq->m_Name.getCString());
    if (func != NULL) {
        const s32 result = (this->*func)(flow, node);
        if (result != RESULT_NONE) {
            return result;
        }
    }
    u16 low;
    u16 high;
    node.GetParams(&low, &high);
    s32 number;
    switch (low) {
    case GAME_MESSAGE_WIN:
        if (IsFirstCall()) {
            vf_0x128(false);
        }
        number = m_WinMessage;
        break;
    case GAME_MESSAGE_LOSE:
        if (IsFirstCall()) {
            vf_0x128(true);
        }
        number = m_LoseMessage;
        break;
    case GAME_MESSAGE_RESULT: {
        const bool isWon = m_WinCount > m_LoseCount;
        if (IsFirstCall()) {
            vf_0x128(!isWon);
        }
        number = isWon ? m_WinMessage : m_LoseMessage;
        break;
    }
    default:
        return RESULT_NONE;
    }
    const s32 result = seq->StartMessage(m_GameFile, number);
    if (result == RESULT_DONE) {
        m_Flags.Set(FLAG_GAME, false);
        m_Flags.Set(FLAG_GAME_FLOW, false);
    }
    return result;
}

// 0x00238FA8 slot 0xF0
void NpcTalkRecept::OnTag13_5()
{
    m_Mood = MOOD_NONE;
}

// 0x00238FB4 (name is ours)
bool NpcTalkRecept::SetFashionLooksWord(u32 looks)
{
    if (looks == 0) {
        return true;
    }
    if (looks >= FASHION_LOOKS_NUM) {
        return false;
    }
    script::TalkPhrase* phrase = GetPhrase();
    script::StrMgr* strings = script::StrMgr::s_pInstance;
    if (phrase == NULL || strings == NULL) {
        return false;
    }
    script::WordRes word;
    strings->Find(&word, "STR_Fashion_Looks", looks - 1);
    phrase->SetTag5_35(word);
    return true;
}

// 0x00239054 (name is ours)
bool NpcTalkRecept::UpdateItem()
{
    script::TalkSystem* talk = ITalkRecept::GetOwner();
    if (talk == NULL || !(talk->IsClosed() || talk->IsFinished())) {
        return false;
    }
    if (m_ItemCtrl.Update(this, &m_Event150, NULL) != RESULT_DONE) {
        return false;
    }
    if (talk->IsClosed() && !talk->IsJumpEnd()) {
        talk->Continue();
    }
    return true;
}

// 0x002390DC (name is ours)
bool NpcTalkRecept::UpdateNameWindow()
{
    if (GetEventState() == 0 && BsNameWindow::s_pInstance->m_IsDone) {
        BsNameWindow::End();
        ITalkRecept::GetOwner()->HideWaitIcon(false);
        ITalkRecept::GetOwner()->SetJumped();
        return true;
    }
    return false;
}

// (inline) the running message ends, then the error is shown
inline void NpcTalkRecept::CloseForError()
{
    script::TalkSystem* talk = ITalkRecept::GetOwner();
    talk->HideWaitIcon(false);
    talk->SetJumped();
    if (talk->CanQuit(false)) {
        talk->RequestQuit(0, false, false);
    }
    script::WordFix<9> name;
    static_cast<script::IWord&>(name).Clear();
    SetName(name, NAME_MODE_NONE);
    if (SetHook(&s_ErrorHook)) {
        m_ErrorState = ERROR_STATE_CLOSE;
    }
}

// 0x00239144 (name is ours)
bool NpcTalkRecept::Abort(const sead::SafeStringBase<char>& file, s32 number)
{
    if (!SetError(file, number)) {
        return false;
    }
    CloseForError();
    return true;
}

// 0x00239248 (name is ours)
bool NpcTalkRecept::Abort()
{
    if (!SetError()) {
        return false;
    }
    CloseForError();
    return true;
}

// 0x00239354 (name is ours)
bool NpcTalkRecept::SetDreamAddress()
{
    const SvDreamAddress* address = &PlayerGetOwnSvPlayer()->dreamCode;
    if (!Func771358(address)) {
        return false;
    }
    script::TalkPhrase* phrase = GetPhrase();
    if (phrase == NULL) {
        return false;
    }
    phrase->SetTag0_4(Func77131C(address));
    return true;
}

// 0x002393CC (name is ours)
bool NpcTalkRecept::SetStructureWord(u8 structure, u32 index)
{
    script::TalkPhrase* phrase = GetPhrase();
    script::StrMgr* strings = script::StrMgr::s_pInstance;
    if (phrase == NULL || strings == NULL) {
        return false;
    }
    script::WordRes word;
    strings->FindNumbered(&word, "STR_Fobj_name", GetStructureNameNumber(structure));
    phrase->SetWord2CC(word, index);
    return true;
}

// (inline) the name of a villager
inline bool NpcTalkRecept::SetVillagerIdWordInline(u16 villagerId, u32 index)
{
    script::TalkPhrase* phrase = GetPhrase();
    if (phrase == NULL) {
        return false;
    }
    const u8* table = event::g_UnknownA84AEC.table;
    const u8* data = table != NULL && villagerId < VILLAGER_ID_NUM ? table + villagerId * VILLAGER_DATA_SIZE : NULL;
    if (data == NULL) {
        return false;
    }
    script::WordFix<9> word;
    Func56E35C(&word, &villagerId);
    phrase->SetWord2B8(word, index);
    return true;
}

// 0x00239468 (name is ours)
bool NpcTalkRecept::SetVillagerWord(const SvNpcRef* villager, u32 index)
{
    if (!villager->Func302050()) {
        return false;
    }
    return SetVillagerIdWordInline(villager->villagerId, index);
}

// 0x00239538 (name is ours)
bool NpcTalkRecept::SetPublicWorkWord(u8 publicWork, u32 index)
{
    script::TalkPhrase* phrase = GetPhrase();
    script::StrMgr* strings = script::StrMgr::s_pInstance;
    if (phrase == NULL || strings == NULL) {
        return false;
    }
    script::WordRes word;
    strings->FindNumbered(&word, "STR_Fobj_name", GetPublicWorkNameNumber(publicWork));
    phrase->SetWord2CC(word, index);
    return true;
}

// 0x002395D4 (name is ours)
bool NpcTalkRecept::SetPublicWorkName(u8 publicWork, u32 index)
{
    script::TalkPhrase* phrase = GetPhrase();
    if (phrase == NULL || script::StrMgr::s_pInstance == NULL) {
        return false;
    }
    script::WordFix<38> word;
    Func56E4B4(&word, publicWork);
    phrase->SetWord2CC(word, index);
    return true;
}

// 0x002396B4 (name is ours)
bool NpcTalkRecept::SetItemWord(const SvFgName* item, u32 index)
{
    script::TalkPhrase* phrase = GetPhrase();
    if (phrase == NULL) {
        return false;
    }
    phrase->SetWord2C0(script::WordFix<33>(*item, NULL), index);
    return true;
}

// 0x00239730 (name is ours)
bool NpcTalkRecept::SetTownVillagerWord(s32 villager, u32 index)
{
    SvGardenPlus* plus = GetGardenPlus();
    const SvNpc* npc = static_cast<const SvNpc*>(event::Func300928(plus->data.npcData.villagers.npcs, villager));
    if (npc == NULL || !npc->npc.Func302050()) {
        return false;
    }
    return SetVillagerIdWordInline(npc->npc.villagerId, index);
}

// 0x0023981C (name is ours)
bool NpcTalkRecept::SetVillagerIdWord(u16 villagerId, u32 index)
{
    return SetVillagerIdWordInline(villagerId, index);
}

// 0x002398C8 (name is ours)
bool NpcTalkRecept::SetTownWord(const SvTownId* town, u32 index)
{
    script::TalkPhrase* phrase = GetPhrase();
    if (phrase == NULL) {
        return false;
    }
    script::WordFix<9> word;
    MakeTownName(&word, town);
    phrase->SetWord2BC(word, index);
    return true;
}

// 0x00239944 (name is ours)
bool NpcTalkRecept::SetModelNameWord(const char* model, u32 index)
{
    script::TalkPhrase* phrase = GetPhrase();
    if (phrase == NULL) {
        return false;
    }
    script::WordFix<9> word;
    Func56E5BC(&word, model);
    phrase->SetWord2B8(word, index);
    return true;
}

// 0x002399C0 (name is ours)
bool NpcTalkRecept::StartItemEvent(u8 kind, u32 target, bool isHold)
{
    const NpcModelBase* model = m_pNpc->vf_0xF4();
    if (model != NULL && (model->m_Flags & NpcModelBase::FLAG_UPPER_BODY) != 0) {
        return false;
    }
    if (!SetHook(&s_ItemHook)) {
        return false;
    }
    script::TalkSystem* talk = ITalkRecept::GetOwner();
    talk->RequestQuit(0, false, talk->IsJumpEnd());
    SetEventState(0);
    m_Event150.kind = kind;
    m_Event150.arg = 0;
    if (target != TARGET_DEFAULT) {
        m_Event150.SetTarget(target);
    }
    m_Event150.SetHold(isHold);
    return true;
}

// 0x00239A90 (name is ours)
bool NpcTalkRecept::OpenNameWindow(u8 value)
{
    script::TalkSystem* talk = ITalkRecept::GetOwner();
    if (talk == NULL || !SetHook(&s_NameWindowHook)) {
        return false;
    }
    script::WordFix<33> word;
    u32 kind;
    bool hasWord;
    switch (value) {
    case PAGE_END_CATCHPHRASE:
        kind = BsNameWindow::KIND_CATCHPHRASE;
        talk->GetPhrase()->ClearTag5_7();
        hasWord = vf_0x2C(&word);
        break;
    case PAGE_END_NICKNAME:
        kind = BsNameWindow::KIND_NICKNAME;
        talk->GetPhrase()->ClearWord238();
        hasWord = vf_0x30(&word);
        break;
    default:
        kind = BsNameWindow::KIND_GREETING;
        talk->GetPhrase()->ClearExtra();
        hasWord = vf_0x34(&word);
        break;
    }
    if (hasWord) {
        BsNameWindow::SetName(kind, &word);
    }
    BsNameWindow::Create(kind);
    SetEventState(0);
    talk->SetWaitIcon(0);
    return true;
}

// 0x00239C30 slot 0x128 | virtual slot, introduced by NpcTalkRecept
void NpcTalkRecept::vf_0x128(bool)
{
    // empty (in the original too)
}

// 0x00239C34 (name is ours)
bool NpcTalkRecept::AddPartner(NpcTalkRecept* partner)
{
    if (static_cast<u32>(m_Partners.GetNum()) >= m_Partners.m_Capacity) {
        return false;
    }
    if (m_Partners.m_pEnd != NULL) {
        *m_Partners.m_pEnd = partner;
    }
    m_Partners.m_pEnd++;
    partner->Join();
    partner->m_pLeader = this;
    partner->m_pNpc->vf_0x134();
    return true;
}

// 0x00239CF4 (name is ours)
bool NpcTalkRecept::SetImpressionWord(const SvPersonalId* person, s32 number, u32 index)
{
    script::TalkPhrase* phrase = GetPhrase();
    script::StrMgr* strings = script::StrMgr::s_pInstance;
    if (phrase == NULL || strings == NULL) {
        return false;
    }
    script::WordRes word;
    strings->Find(&word, (person->playerData.gender & 1) != 0 ? "STR_ImpressF" : "STR_ImpressM", number);
    phrase->SetTag17_4(word, index);
    return true;
}

// 0x00239DA8 (name is ours)
bool NpcTalkRecept::SetImpressionWord(const SvPlayer* player, u32 index)
{
    script::TalkPhrase* phrase = GetPhrase();
    script::StrMgr* strings = script::StrMgr::s_pInstance;
    if (phrase == NULL || strings == NULL) {
        return false;
    }
    script::WordRes word;
    const s32 number = Func7713C8(player);
    strings->Find(&word, (player->playerInfo.playerData.gender & 1) != 0 ? "STR_ImpressF" : "STR_ImpressM", number);
    phrase->SetTag17_4(word, index);
    return true;
}

// 0x00239E68 (name is ours)
bool NpcTalkRecept::SetPlayerWord(const SvPersonalId* person, u32 index)
{
    script::TalkPhrase* phrase = GetPhrase();
    if (phrase == NULL) {
        return false;
    }
    script::WordFix<9> word;
    MakePlayerName(&word, person->playerData.playerName, person->playerData.gender & 1);
    phrase->SetWord2B4(word, index);
    return true;
}

// 0x0023AD9C slot 0x94
void NpcTalkRecept::Slot94()
{
    if (ITalkRecept::GetOwner() != NULL && SoundMgr::SIsSpeechSyllableEntry(ITalkRecept::GetOwner())) {
        if (m_Flags.Test(FLAG_UNKNOWN_3)) {
            NpcTalkRecept** end = m_Partners.m_pEnd;
            for (NpcTalkRecept** it = m_Partners.m_pBegin; it != end; ++it) {
                (*it)->m_Flags.Set(FLAG_FACE_TALK, true);
            }
            m_Flags.Set(FLAG_FACE_TALK, true);
        } else if (m_pSpeaker != NULL) {
            m_pSpeaker->m_Flags.Set(FLAG_FACE_TALK, true);
        }
    }
    if (m_pHook != NULL && m_pHook->Execute(m_pHookRecept)) {
        m_pHook = NULL;
        m_pHookRecept = NULL;
    }
}

// 0x0023AE64 slot 0xD8
void NpcTalkRecept::OnTag11(const script::Tag*)
{
    // empty (in the original too)
}

// 0x0023AE68 (name after the member)
void NpcTalkRecept::SetUnknown208(u32 value)
{
    m_Unknown208 = value;
}

// 0x0023AE78 slot 0x124 | slot 0x1C of script::IFlowRecept
// 0x0023AE70 (thunk)
void NpcTalkRecept::OnNode(const libms::FlowNode& node)
{
    if (node.GetType() != 1 || m_Flags.Test(FLAG_CHECK) || !m_Flags.Test(FLAG_CHECK_DONE)) {
        return;
    }
    m_Flags.Set(FLAG_CHECK_DONE, false);
    if (m_Flags.Test(FLAG_CHECK_CLOSE) && m_Flags.Test(FLAG_CHECK_NO_NAME)) {
        script::TalkSystem* talk = ITalkRecept::GetOwner();
        if (talk->CanQuit(false)) {
            talk->RequestQuit(0, false, true);
        }
        SetJumpName();
    }
}

// (like OnTag16 for one partner, with a tag for every value)
// 0x006041B4 slot 0xDC
void NpcTalkRecept::OnTag12(const script::Tag* tag)
{
    switch (tag->index) {
    case 0: // who looks
        m_pLookRecept = NULL;
        break;
    case 1:
        m_pLookRecept = this;
        break;
    case 2:
        if (m_Partners.m_pEnd != m_Partners.m_pBegin) {
            m_pLookRecept = m_Partners.m_pBegin[0];
        }
        break;
    case 3: // at the player
        if (m_pLookRecept != NULL) {
            m_pLookRecept->m_TalkCtrl.StartLookHead(TalkCtrl::LOOK_TARGET_PLAYER);
        }
        break;
    case 4:
        if (m_pLookRecept != NULL) {
            m_pLookRecept->m_TalkCtrl.StartLookBody(TalkCtrl::LOOK_TARGET_PLAYER);
        }
        break;
    case 5: // the head: at the leader
        if (m_pLookRecept != NULL) {
            if (m_pLookRecept != this) {
                m_pLookRecept->m_TalkCtrl.StartLookHead(TalkCtrl::LOOK_TARGET_LEADER);
            }
        } else {
            demo::SetPartner(m_pNpc);
            m_pLeader->m_Flags.Set(FLAG_UNKNOWN_1, false);
        }
        break;
    case 6: // the body: at the leader
        if (m_pLookRecept != NULL) {
            if (m_pLookRecept != this) {
                m_pLookRecept->m_TalkCtrl.StartLookBody(TalkCtrl::LOOK_TARGET_LEADER);
            }
        } else {
            demo::SetPartner(m_pNpc);
            m_pLeader->m_Flags.Set(FLAG_UNKNOWN_1, true);
        }
        break;
    case 7: // the head: at the first partner
        if (m_Partners.m_pEnd == m_Partners.m_pBegin) {
            break;
        }
        if (m_pLookRecept != NULL) {
            if (m_pLookRecept == this) {
                m_pLookRecept->m_TalkCtrl.StartLookHead(0);
            }
        } else {
            NpcTalkRecept* partner = m_Partners.m_pBegin[0];
            demo::SetPartner(partner->m_pNpc);
            partner->m_Flags.Set(FLAG_UNKNOWN_1, false);
        }
        break;
    case 8: // the body: at the first partner
        if (m_Partners.m_pEnd == m_Partners.m_pBegin) {
            break;
        }
        if (m_pLookRecept != NULL) {
            if (m_pLookRecept == this) {
                m_pLookRecept->m_TalkCtrl.StartLookBody(0);
            }
        } else {
            NpcTalkRecept* partner = m_Partners.m_pBegin[0];
            demo::SetPartner(partner->m_pNpc);
            partner->m_Flags.Set(FLAG_UNKNOWN_1, true);
        }
        break;
    case 9: // the speaker of the next message
        SetNextSpeaker(0);
        ITalkRecept::GetOwner()->RequestQuit(2, false, true);
        break;
    }
}

// 0x007144E0 slot 0xF4
s32 NpcTalkRecept::GetMood()
{
    return m_Mood != MOOD_NONE ? static_cast<u8>(m_Mood) : ITalkRecept::GetMood();
}

// 0x007144F8 slot 0xF8
void NpcTalkRecept::GetVoices(sead::CheckedArray<u8, 4>* voices)
{
    if (m_Flags.Test(FLAG_UNKNOWN_3)) {
        for (s32 i = 0; i < m_Partners.GetNum(); i++) {
            (*voices)[i] = m_Partners.m_pBegin[i]->GetVoice();
        }
    } else if (m_pSpeaker != NULL) {
        (*voices)[0] = m_pSpeaker->GetVoice();
    }
}

// 0x00714590 slot 0x138 (name is ours)
bool NpcTalkRecept::GetName(script::WordFix<9>*, u8*)
{
    return false;
}

// 0x00714598 (name is ours)
u8 NpcTalkRecept::GetMoodValue() const
{
    return m_Mood;
}

// 0x007145A4 slot 0x118 (name is ours)
u32 NpcTalkRecept::GetVoice()
{
    return 0;
}

// 0x007145AC (name is ours)
bool NpcTalkRecept::HasMood() const
{
    return m_Mood != MOOD_NONE;
}

// 0x007145C0 (name is ours)
const sead::FixedSafeString<32>* NpcTalkRecept::GetFlowName() const
{
    if (IFlowRecept::GetOwner() != NULL && IFlowRecept::GetOwner()->GetCurrent() != NULL) {
        return IFlowRecept::GetOwner()->GetCurrent()->GetName();
    }
    return NULL;
}

// 0x007145F8 (name is ours)
const sead::FixedSafeString<32>* NpcTalkRecept::GetMessageFile() const
{
    return ITalkRecept::GetOwner() != NULL ? ITalkRecept::GetOwner()->GetMessageFile() : NULL;
}

// 0x0029323C (name is ours) the money of the talk of a villager goes
void BsTimeBelWindow::HideMoneyOfTalk(NpcTalkRecept* recept)
{
    if (!recept->m_Flags.Test(NpcTalkRecept::FLAG_MONEY_7)) {
        return;
    }
    recept->m_Flags.Set(NpcTalkRecept::FLAG_MONEY_7, false);
    HideMoney();
}
