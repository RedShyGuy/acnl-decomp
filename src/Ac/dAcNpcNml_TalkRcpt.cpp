#include "Ac/dAcNpcNml_TalkRcpt.h"
#include "Player/dPlayerWork.h"
#include "Other/dAddressBook.h"
#include "ftr/dFtrApi.h"
#include "Player/dPlayerApi.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Npc/dNpcFeeling.h"
#include "Npc/dNpcTalkRecept.h"
#include "Npc/dNpcVillager.h"
#include "Other/dMailLoadAdapt.h"
#include "event/event_Extern.h"
#include "script/dIWord.h"
#include "script/dScriptExtern.h"
#include "script/dWordCPtrSv.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvPlayer.h"
#include "Ac/dAcNpcNmlExtern.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsNameWindow.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsSvMgr.h"
#include "Bs/dBsSvDemo.h"
#include "Bs/dBsSceneExtern.h"
#include "Sound/sound_Extern.h"
#include "Other/dAtmWindow.h"
#include "Other/dOrderList.h"
#include "Other/dProcMgr.h"
#include "Other/dRegion.h"
#include "event/event_Api.h"
#include "field/field_Extern.h"
#include "libms/FlowNode.h"
#include "libms/FlowNodeBranch.h"
#include "libms/FlowNodeEvent.h"
#include "netgame/dNetGameMgr.h"
#include "netgame/netgame_Api.h"
#include "script/dStrMgr.h"
#include "script/dStrCommonLabel.h"
#include "script/dTalkPhrase.h"
#include "script/dTalkSystem.h"
#include "script/dTalkSeq.h"
#include "script/dWordNumDigit.h"
#include "script/dWordPtrSv.h"
#include "script/dWordRes.h"
#include "stage/stage_Api.h"
#include "time/time_Extern.h"
#include "time/time_Api.h"
#include "Npc/npc_Extern.h"
#include "Other/dSeadParticle.h"
#include "Bs/dBsHandItem.h"
#include "Particle/dParticleId.h"
#include "Sound/dSoundLabel.h"
#include "Audio/dAudioObjNpc.h"
#include "Sv/dSvMail.h"
#include "Human/dHumanAnimName.h"
#include "script/dChoiceStandard.h"
#include "script/dChoiceStandardWin.h"
#include "script/dFlowSystem.h"
#include "script/dFlowSeq.h"
#include "fgobj/fgobj_Extern.h"
#include "Sv/dSvFgNameExtern.h"
#include "Npc/dNpcModel.h"
#include "Npc/dNpcModelBase.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvNpcSickness.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvShopZakkaExtern.h"
#include <string.h>
#include "script/dCmpEngine.h"
#include "script/dMsgEngine.h"
#include "script/dPhrase.h"
#include "Player/player_Extern.h"
#include "Item/item_Api.h"
#include "Other/dGetVisitNpcIdxCB.h"
#include "weather/weather_Api.h"
#include "Sv/dSvStrc.h"
#include "script/dWordKey.h"
#include "Search/dSearchCand.h"
#include "math/dRandom.h"
#include "hha/dHha.h"
#include "field/dFieldBuilderUtil.h"
#include "Sv/dSvPlayerInventory.h"
#include "netgame/dGameFunctions.h"
#include "netgame/dSaveBlock.h"
#include "Sound/dSoundMgr.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Sv/dSvTown.h"
#include "Npc/dNpcAction.h"
#include "Bs/dBsNpcMgr_NpcPosGetCB.h"
#include "field/dFdInfo.h"
#include "Ac/dAcNpcSpShopExtern.h"
#include "sound/sound_Extern.h"
#include "Other/dHelpers30.h"

// (as in part B) the phrase of the talk
inline script::TalkPhrase* NpcTalkRecept::GetPhrase() const
{
    return ITalkRecept::GetOwner() != NULL ? ITalkRecept::GetOwner()->GetPhrase() : NULL;
}

// (name is ours) the file of the last message of the villager and its personality (read by the text callback
// SelectTextNotLastTopic)
// 0x00985724
NpcNmlMessage g_NpcNmlMessage;

// (name is ours) a time of the talk of the villagers: the reaction "NNPC_Re" 0 waits an hour after it
// 0x009CAFD0
NpcNmlTalkTime g_NpcNmlTalkTime;

// a member pointer of the static tables, taken through a template argument: written as a plain argument, ARMCC puts
// its constant in front of the ones of the functions in .constdata (the original has them behind)
template <typename TFunc, TFunc F>
inline TFunc Handler()
{
    return F;
}

// (never called) the constants of the member pointers that the functions store (m_Func2B8 .. m_Func2C8) come first in
// .constdata, in this order; ARMCC lays them out in the order it meets them (probably inline setters of the class in
// the original)
inline void HandlerConstantOrder(AcNpcNml::TalkRcpt* talk)
{
    talk->m_Func2B8 = NULL;
    talk->m_Func2C0 = NULL;
    talk->m_Func2C8 = NULL;
    talk->m_Func2C8 = &AcNpcNml::TalkRcpt::Func64660C;
    talk->m_Func2C8 = &AcNpcNml::TalkRcpt::Func6447C0;
    talk->m_Func2C0 = static_cast<AcNpcNml::TalkRcpt::BeginFunc>(&AcNpcNml::TalkRcpt::Func640918);
    talk->m_Func2C8 = &AcNpcNml::TalkRcpt::Func64275C;
    talk->m_Func2C8 = &AcNpcNml::TalkRcpt::Func643A58;
    talk->m_Func2C8 = &AcNpcNml::TalkRcpt::Func642800;
    talk->m_Func2C8 = &AcNpcNml::TalkRcpt::Func643E24;
    talk->m_Func2B8 = &AcNpcNml::TalkRcpt::Func644AA0;
    talk->m_Func2C8 = &AcNpcNml::TalkRcpt::Func64632C;
    talk->m_Func2C8 = &AcNpcNml::TalkRcpt::Func643E94;
    talk->m_Func2B8 = &AcNpcNml::TalkRcpt::Func643D58;
}

// (inline) the flags of the mask are cleared (a helper: the load of the flags stays before the next one)
static inline void ClearFlags(u8& flags, u32 mask)
{
    flags &= ~mask;
}

// 0x0094EA74
const char* g_NpcNmlSignatureFiles[8] = {
    "STR_Q12_Signature_BO", "STR_Q12_Signature_HA", "STR_Q12_Signature_KO", "STR_Q12_Signature_ZK",
    "STR_Q12_Signature_FU", "STR_Q12_Signature_GE", "STR_Q12_Signature_OT", "STR_Q12_Signature_AN",
};

// 0x007CB7C0 slot 0x00
template bool NpcTalkRecept::ExeHookFunc<AcNpcNml::TalkRcpt>::Execute(NpcTalkRecept* recept);

extern const nn::math::VEC3 VEC3_ONE;

extern const math::Angle16Vec3 ANGLE16_VEC3_ZERO;

// the message files of the topics of NNPC_Approach (index ApproachKind; APPROACH_B_NICKNAME has none)
// 0x0094EA94
const char* AcNpcNml::TalkRcpt::s_ApproachFiles[10] = {
    "BO_ApA_Letter", "BO_ApA_Always", "BO_ApB_Habit", "BO_ApB_Greeting", "", "BO_ApB_Request",
    "BO_ApC_Present", "BO_ApC_Sell", "BO_ApC_Trade", "BO_ApC_Want",
};

// the nickname before NNPC_ApB_Nickname (a new one must differ)
// 0x009862D0
script::WordFix<9> g_PreviousNickname;

// 0x0094E954
NpcNmlTalkValues g_NpcNmlTalkValues = {1, RACE_NUM, 0, 0, 4, 0, 0xFFFF, -1, -1, -1, 0, 0, 0, -1, 0, 0, 0};

// 0x0094E984
SvFgName g_NpcNmlTalkItem = SvFgName::s_Empty;

// 0x00985718
NpcNmlRoomValues g_NpcNmlRoomValues;

// the file of each topic of a free talk (FreeTalkTopic below TOPIC_NONE; Func644AA0, name is ours)
// 0x0094E9AC
const char* g_NpcNmlFreeTalkFiles[39] = {
    "BO_FreeA_Always",   "BO_FreeA_ClothesN",  "BO_FreeA_ClothesP",   "BO_FreeA_Friend",    "BO_FreeA_Hint",
    "BO_FreeA_Memory",   "BO_FreeA_Regulation", "BO_FreeA_Rumor",     "BO_FreeA_RumorN",    "BO_FreeB_ItemN",
    "BO_FreeB_ItemP",    "BO_FreeB_Obj",       "BO_FreeB_Spot",       "BO_FreeB_Weather",   "BO_FreeC_Furniture",
    "BO_FreeC_Furniture_", "BO_Q08_Furniture", "BO_FreeC_Room",       "BO_FreeD_Moving",    "BO_FreeE_Event",
    "BO_FreeE_Snpc",     "BO_FreeF_Newyear",   "BO_FreeF_Countdown",  "BO_FreeF_Cleaning",  "BO_FreeF_Easter",
    "BO_FreeF_MidSummer", "BO_FreeF_MidWinter", "BO_FreeF_Patrick",   "BO_FreeF_0229",      "BO_FreeF_MoonJPN",
    "BO_FreeF_MoonUSA",  "BO_FreeF_MoonEUR",   "BO_FreeF_MoonKOR",    "BO_FreeG_Host",      "BO_FreeG_Visitor",
    "BO_ApC_Present",    "BO_ApC_Sell",        "BO_ApC_Trade",        "BO_ApC_Want",
};

// the flows of the requests the approach ends with (by AcNpcNml::TalkRcpt::m_Unknown2D0; name is ours)
// 0x0094EA48
const char* g_NpcNmlRequestFlows[11] = {
    "NNPC_ApB_Nickname", "NNPC_Q10_Req", "NNPC_Q01_Req", "NNPC_Q06_A_Req", "NNPC_Q05_Req", "NNPC_Q02_Req",
    "NNPC_Q08_Req",      "NNPC_Q09_Req", "NNPC_Q03_ReqA", "NNPC_Q12_Req", "NNPC_Q04_ReqA",
};

// the days until the birthday of a player: 3 today, 2 tomorrow, 1 in two to seven days, 0 in the next month, -1 later
inline s32 GetBirthdayDistance(const SvPlayer* player)
{
    const nn::fnd::DateTimeParameters* today = time::GetCurrentDate();
    nn::fnd::DateTimeParameters date = *today;
    if (player->birthMonth == date.month && player->birthDay == date.day) {
        return 3;
    }
    event::AddDays(&date, 1);
    if (player->birthMonth == date.month && player->birthDay == date.day) {
        return 2;
    }
    for (s32 i = 0; i < 6; i++) {
        event::AddDays(&date, 1);
        if (player->birthMonth == date.month && player->birthDay == date.day) {
            return 1;
        }
    }
    if (player->birthMonth == 1 ? today->month == 12 : today->month + 1 == player->birthMonth) {
        return 0;
    }
    return -1;
}

namespace {
// the mood of the talk by the lasting feeling of the villager (NpcFeeling::Kind)
// 0x00840E18
const u8 s_FeelingMoods[NpcFeeling::KIND_NUM] = {0, 1, 2, 3, 4, 5, 0};

// the voice of the talk by the personality of the villager
// 0x00842A30
const u32 s_PersonalityVoices[8] = {5, 6, 7, 8, 1, 2, 3, 4};

// the record of the current player at the villager of the recept (inline, as GetHomeHistory with Func309D90)
inline const SvNpcHomeHistory* FindHomeHistoryOf(const NpcTalkRecept* recept)
{
    if (recept->m_pNpc == NULL) {
        return NULL;
    }
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL) {
        return NULL;
    }
    SvNpc* npc = static_cast<AcNpcNml*>(recept->m_pNpc)->m_pSvNpc;
    if (npc == NULL) {
        return NULL;
    }
    return Func309D90(npc, &player->playerInfo);
}

// the length of the prefix that is replaced
const s32 PREFIX_LENGTH = 3;

// the number of personalities
const u32 PERSONALITY_NUM = 8;

// the nodes of the flows (as in NpcTalkRecept)
enum NodeId
{
    EVENT_MESSAGE = 7,
    EVENT_MENU = 16,          // a menu (kind 6: the menu in the parameter)
    EVENT_MENU_FILTER = 17,   // the filter of the menu
    EVENT_VALUE = 29,         // a value of the flow NNPC_Q06_B_* (m_Work.values[0x10])
    EVENT_FLAG_42 = 42,       // m_Flags bit 0
    EVENT_HISTORY_ON = 43,    // a bit of the record of the player at the villager is set / cleared / a value
    EVENT_HISTORY_OFF = 44,
    EVENT_45 = 45,
    EVENT_HISTORY_12 = 46,
    EVENT_HISTORY_13 = 47,
    EVENT_RECORD_ON = 66,     // a bit of the record of the villager is set / cleared
    EVENT_RECORD_OFF = 67,
    EVENT_RECORD_COUNT = 70,  // the count of the record (0..11) / the value (0..5) is changed
    EVENT_RECORD_VALUE = 71,
    BRANCH_35 = 35,
    BRANCH_96 = 96,
    BRANCH_97 = 97,
    BRANCH_98 = 98,
    BRANCH_99 = 99,
    BRANCH_100 = 100,
    BRANCH_101 = 101,
    BRANCH_102 = 102,
    BRANCH_103 = 103,
    BRANCH_105 = 105,
    BRANCH_RECORD_BIT = 147,
    BRANCH_RECORD_COUNT = 149,
    BRANCH_RECORD_VALUE = 150,
};

// the menu of the event 16 with the pocket slots of Func757270
const u32 MENU_POCKETS = 36;

const u32 MENU_7 = 7;

const u8 FLOW_NODE_KIND_MENU = 6;

// the limits of the count / the value of the record
const s32 RECORD_COUNT_MAX = 11;

// the villagers of a town (SvNpcData::npcs)
const s32 VILLAGER_NUM = 10;

// the price limits of NNPC_Q01 (the creatures of today: item::KIND_INSECT / KIND_FISH, parameter 0 / 1 of the branch 97)
const u32 Q01_PRICE = 40000;

const u32 Q01_PRICE_LOW = 8000;

// the bits of the five fruits of NNPC_Q02 (SetupQ02Item)
const u8 Q02_FRUIT_ALL = 0x1F;

const s32 RECORD_VALUE_MAX = 5;

// the index of the field of NpcNmlRecord::bits1E by Func1AF21C (the default -1)
const s32 RECORD_FIELD_NONE = -1;

// the minutes the reaction "NNPC_Re" 0 waits
const s64 RE_WAIT_MINUTES = 60;

// the most bells a villager pays without a player
const u32 WANT_PRICE_MAX = 99000;

const s32 WANT_PRICE_MIN = 10;

// the days of a month / a year / a week (the reactions "_Re_30days", "_Re_7days")
const s32 DAYS_MONTH = 30;

const s32 DAYS_MONTH_MAX = 330;

const s32 MONTHS_MAX = 12;

const s32 DAYS_YEAR = 365;

const s32 DAYS_WEEK = 7;

// the first choice "STR_Select_Talk" of NNPC_Q06_B_Give (+ the index of the matching value)
const u32 SELECT_TALK_Q06B = 51;

const u32 Q06B_VALUE_NUM = 5;


// the factors of the price of the item of the villager by the index of the number and the mood of the shop (g_Unk954F88)
// 0x00842A70
const f32 s_SellFactors[5][3] = {
    {0.2f, 0.1f, 0.3f}, {-0.2f, -0.3f, -0.1f}, {-0.5f, -0.6f, -0.4f}, {0.8f, 0.6f, 1.0f}, {0.0f, 0.0f, 0.0f},
};

// 0x00842AAC
const f32 s_WantFactors[5][3] = {
    {0.2f, 0.3f, 0.1f}, {-0.2f, -0.1f, -0.3f}, {-0.5f, -0.4f, -0.6f}, {0.8f, 1.0f, 0.6f}, {0.0f, 0.0f, 0.0f},
};

// two towns are the same
inline bool IsSameTown(const SvTownId& a, const SvTownId& b)
{
    return a.tid == b.tid && a.region == b.region && std::memcmp(a.dataTownName, b.dataTownName, sizeof(a.dataTownName)) == 0;
}

// (inline) the villager of the recept
inline AcNpcNml* GetNml(AcNpc* npc)
{
    return static_cast<AcNpcNml*>(npc);
}

// the filters of the menu of the event 17 by the name of the flow
// 0x009862FC
const NpcTalkRecept::FlowHandler<script::IFlowRecept::InventoryFilter> s_MenuFilterHandlers[10] = {
    NpcTalkRecept::FlowHandler<script::IFlowRecept::InventoryFilter>("NNPC_Ev_Harvest", FilterHarvestFood),
    NpcTalkRecept::FlowHandler<script::IFlowRecept::InventoryFilter>("NNPC_Ev_NpcbdayH", FilterNpcBirthdayPresent),
    NpcTalkRecept::FlowHandler<script::IFlowRecept::InventoryFilter>("NNPC_Ev_HalloweenA", FilterCandy),
    NpcTalkRecept::FlowHandler<script::IFlowRecept::InventoryFilter>("NNPC_Q01_Give", FilterQ01RequestedItem),
    NpcTalkRecept::FlowHandler<script::IFlowRecept::InventoryFilter>("NNPC_Q02_Give", FilterQ02Give),
    NpcTalkRecept::FlowHandler<script::IFlowRecept::InventoryFilter>("NNPC_Q05_Give", FilterQ05Give),
    NpcTalkRecept::FlowHandler<script::IFlowRecept::InventoryFilter>("NNPC_Q06_B_Give", FilterQ06TalkItem),
    NpcTalkRecept::FlowHandler<script::IFlowRecept::InventoryFilter>("NNPC_Q07_Req", FilterLostQuest),
    NpcTalkRecept::FlowHandler<script::IFlowRecept::InventoryFilter>("NNPC_Q11_Sick", FilterMedicine),
    NpcTalkRecept::FlowHandler<script::IFlowRecept::InventoryFilter>("NNPC_Q12_End", FilterSignatureQuest),
};

// 0x00986374
const NpcTalkRecept::FlowHandlerTable<script::IFlowRecept::InventoryFilter> s_MenuFilterTable(s_MenuFilterHandlers);

// the handlers of the messages by the name of the flow
// 0x00985754
const NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc> s_FlowMessageHandlers[10] = {
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("NNPC_Q04_ReqA", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageFlowQ04ReqA>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("NNPC_Q04_ReqB", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageFlowQ04ReqB>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("NNPC_Q04_WalkingB", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageFlowQ04WalkingB>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("NNPC_Q05_Req", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageFlowQ05Req>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("NNPC_Q06_B_Give", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageFlowQ06BGive>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("NNPC_Ev_NpcbdayH", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageFlowEvNpcbdayH>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("NNPC_Ev_NpcbdayG", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageFlowEvNpcbdayG>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("NNPC_Ev_Aprilfool_Hint", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageFlowEvAprilfoolHint>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("NNPC_Ev_PcbdayH_Talk", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageFlowEvPcbday>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("NNPC_Ev_PcbdayG", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageFlowEvPcbday>()),
};

// 0x009857F4
const NpcTalkRecept::FlowHandlerTable<AcNpcNml::TalkRcpt::MessageFunc> s_FlowMessageTable(s_FlowMessageHandlers);

// the handlers of the messages by the end of the file name (m_Flags bit 1)
// 0x00985804
const NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc> s_ApproachMessageHandlers[8] = {
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_ApC_Present", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageApCPresent>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_ApC_Sell", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageApCSell>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_ApC_Trade", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageApCTrade>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_ApC_Want", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageApCWant>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_FreeC_Room", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageFreeCRoom>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_FreeF_Newyear", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageFreeFNewyear>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_FreeD_Moving", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageFreeDMoving>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_FreeA_ClothesP", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageFreeAClothesP>()),
};

// 0x00985884
const NpcTalkRecept::FlowHandlerTable<AcNpcNml::TalkRcpt::MessageFunc> s_ApproachMessageTable(s_ApproachMessageHandlers);

// 0x00985894
const NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc> s_MessageHandlers[34] = {
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Ai_Spot", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageAiSpot>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_ApA_Letter", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageApALetter>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_ApC_Present", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageApCPresent>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_ApC_Sell", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageApCSell>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_ApC_Trade", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageApCTrade>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_ApC_Want", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageApCWant>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_ApD_Moving", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageApDMoving>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_ApD_Stay", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageApDStay>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_ApD_Fortune", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageApDFortune>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Re_7days", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageRe7days>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Re_30days", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageRe30days>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Re_Sitting", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageReSitting>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Re_Movein", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageReMovein>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Re_Newyear", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageReNewyearPatrick>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Re_Patrick", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageReNewyearPatrick>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Re_Q03", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageReQ03>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Re_Q04", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageReQ04>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Re_Q08", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageReQ08>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Re_Q09", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageReQ09>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Re_Birthday", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageReBirthday>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Re_Beeface", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageReBeeface>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Re_FirstA", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageReFirstA>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Re_FirstB", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageReFirstB>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Re_FirstC", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageReFirstC>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Re_FirstD", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageReFirstD>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Re_FirstE", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageReFirstE>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Re_FirstV", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageReFirstV>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Re_Talkative", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageReTalkative>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Dream_Field", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageDreamField>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Ev_Fireworks", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageEvFireworks>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Sp_Museum_Fish", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageSpMuseum>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Sp_Museum_Insect", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageSpMuseum>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Sp_Museum_Fossil", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageSpMuseum>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::MessageFunc>("_Sp_Museum_Art", Handler<AcNpcNml::TalkRcpt::MessageFunc, &AcNpcNml::TalkRcpt::MessageSpMuseum>()),
};

// 0x00985AB4
const NpcTalkRecept::FlowHandlerTable<AcNpcNml::TalkRcpt::MessageFunc> s_MessageTable(s_MessageHandlers);

// the handlers by the end of the file name of the message (Func64632C)
// 0x00985AC4
const NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::Func> s_AgainConnectHandlers[6] = {
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::Func>("_Ai_Again1", Handler<AcNpcNml::TalkRcpt::Func, &AcNpcNml::TalkRcpt::MessageAgainConnect>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::Func>("_AiV_Again1", Handler<AcNpcNml::TalkRcpt::Func, &AcNpcNml::TalkRcpt::MessageAgainConnect>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::Func>("_Ai_Again2", Handler<AcNpcNml::TalkRcpt::Func, &AcNpcNml::TalkRcpt::MessageAgainConnect>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::Func>("_AiV_Again2", Handler<AcNpcNml::TalkRcpt::Func, &AcNpcNml::TalkRcpt::MessageAgainConnect>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::Func>("_Connect", Handler<AcNpcNml::TalkRcpt::Func, &AcNpcNml::TalkRcpt::MessageAgainConnect>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::Func>("_Connect_G", Handler<AcNpcNml::TalkRcpt::Func, &AcNpcNml::TalkRcpt::MessageAgainConnect>()),
};

// 0x00985B24
const NpcTalkRecept::FlowHandlerTable<AcNpcNml::TalkRcpt::Func> s_AgainConnectTable(s_AgainConnectHandlers);

} // namespace

// 0x00985B34
NpcTalkRecept::ExeHookFunc<AcNpcNml::TalkRcpt> AcNpcNml::TalkRcpt::s_Hook(Handler<bool (AcNpcNml::TalkRcpt::*)(), &AcNpcNml::TalkRcpt::Func637958>());

namespace {

// the numbers by the name of the flow
// 0x00985B40
const NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::NumberFunc> s_NumberHandlers[5] = {
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::NumberFunc>("NNPC_Q06_B_Give", Handler<AcNpcNml::TalkRcpt::NumberFunc, &AcNpcNml::TalkRcpt::NumberQ06B>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::NumberFunc>("NNPC_Q06_B_Open", Handler<AcNpcNml::TalkRcpt::NumberFunc, &AcNpcNml::TalkRcpt::NumberQ06B>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::NumberFunc>("NNPC_Q10_Req", Handler<AcNpcNml::TalkRcpt::NumberFunc, &AcNpcNml::TalkRcpt::NumberQ10Req>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::NumberFunc>("NNPC_Q12_Req", Handler<AcNpcNml::TalkRcpt::NumberFunc, &AcNpcNml::TalkRcpt::NumberQ12>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::NumberFunc>("NNPC_Q12_Con", Handler<AcNpcNml::TalkRcpt::NumberFunc, &AcNpcNml::TalkRcpt::NumberQ12>()),
};

// 0x00985B90
const NpcTalkRecept::FlowHandlerTable<AcNpcNml::TalkRcpt::NumberFunc> s_NumberTable(s_NumberHandlers);

// the ends of the flows
// 0x00985BA0
const NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::FlowEndFunc> s_FlowEndHandlers[18] = {
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::FlowEndFunc>("NNPC_Approach", Handler<AcNpcNml::TalkRcpt::FlowEndFunc, &AcNpcNml::TalkRcpt::FlowEndApproach>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::FlowEndFunc>("NNPC_Q01_Req", Handler<AcNpcNml::TalkRcpt::FlowEndFunc, &AcNpcNml::TalkRcpt::FlowEndReq>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::FlowEndFunc>("NNPC_Q02_Req", Handler<AcNpcNml::TalkRcpt::FlowEndFunc, &AcNpcNml::TalkRcpt::FlowEndReq>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::FlowEndFunc>("NNPC_Q03_ReqA", Handler<AcNpcNml::TalkRcpt::FlowEndFunc, &AcNpcNml::TalkRcpt::FlowEndReq>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::FlowEndFunc>("NNPC_Q03_GiveA", Handler<AcNpcNml::TalkRcpt::FlowEndFunc, &AcNpcNml::TalkRcpt::FlowEndQ03Give>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::FlowEndFunc>("NNPC_Q03_GiveB", Handler<AcNpcNml::TalkRcpt::FlowEndFunc, &AcNpcNml::TalkRcpt::FlowEndQ03Give>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::FlowEndFunc>("NNPC_Q03_GiveC", Handler<AcNpcNml::TalkRcpt::FlowEndFunc, &AcNpcNml::TalkRcpt::FlowEndQ03Give>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::FlowEndFunc>("NNPC_Q04_ReqA", Handler<AcNpcNml::TalkRcpt::FlowEndFunc, &AcNpcNml::TalkRcpt::FlowEndReq>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::FlowEndFunc>("NNPC_Q05_Req", Handler<AcNpcNml::TalkRcpt::FlowEndFunc, &AcNpcNml::TalkRcpt::FlowEndReq>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::FlowEndFunc>("NNPC_Q06_A_Req", Handler<AcNpcNml::TalkRcpt::FlowEndFunc, &AcNpcNml::TalkRcpt::FlowEndReq>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::FlowEndFunc>("NNPC_Q06_A_Timeover", Handler<AcNpcNml::TalkRcpt::FlowEndFunc, &AcNpcNml::TalkRcpt::FlowEndQ06ATimeover>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::FlowEndFunc>("NNPC_Q07_Req", Handler<AcNpcNml::TalkRcpt::FlowEndFunc, &AcNpcNml::TalkRcpt::FlowEndReq>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::FlowEndFunc>("NNPC_Q08_Req", Handler<AcNpcNml::TalkRcpt::FlowEndFunc, &AcNpcNml::TalkRcpt::FlowEndReq>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::FlowEndFunc>("NNPC_Q09_Req", Handler<AcNpcNml::TalkRcpt::FlowEndFunc, &AcNpcNml::TalkRcpt::FlowEndReq>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::FlowEndFunc>("NNPC_Q10_Req", Handler<AcNpcNml::TalkRcpt::FlowEndFunc, &AcNpcNml::TalkRcpt::FlowEndReq>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::FlowEndFunc>("NNPC_Q12_Req", Handler<AcNpcNml::TalkRcpt::FlowEndFunc, &AcNpcNml::TalkRcpt::FlowEndReq>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::FlowEndFunc>("NNPC_Q12_End", Handler<AcNpcNml::TalkRcpt::FlowEndFunc, &AcNpcNml::TalkRcpt::FlowEndQ12End>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::FlowEndFunc>("NNPC_Q11_Sick", Handler<AcNpcNml::TalkRcpt::FlowEndFunc, &AcNpcNml::TalkRcpt::FlowEndQ11Sick>()),
};

// 0x00985CC0
const NpcTalkRecept::FlowHandlerTable<AcNpcNml::TalkRcpt::FlowEndFunc> s_FlowEndTable(s_FlowEndHandlers);

// the events by the name of the flow
// 0x00985E70
const NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc> s_EventHandlers[22] = {
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Approach", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventApproach>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_ApB_Nickname", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventApBNickname>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Re_Moveout", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventReMoveout>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Sp_Prologue", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventSpPrologue>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Ev_Xmas_Hint", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventEvXmasHint>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Ev_Club_Sign", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventEvClubSign>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Ev_Aprilfool_Hint", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventEvAprilfoolHint>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Ev_Aprilfool", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventEvAprilfool>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Q01_Req", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventQ01Req>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Q02_Req", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventQ02Req>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Q03_GiveA", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventQ03Give>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Q03_GiveB", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventQ03Give>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Q03_GiveC", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventQ03Give>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Q04_ReqB", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventQ04ReqB>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Q05_Give", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventQ05Give>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Q06_A_Req", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventQ06AReq>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Q06_B_Give", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventQ06BGive>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Q06_B_Open", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventQ06BOpen>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Q12_Req", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventQ12Req>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Q12_Con", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventQ12Con>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Q12_Sign", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventQ12Sign>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::EventFunc>("NNPC_Q12_Timeover", Handler<AcNpcNml::TalkRcpt::EventFunc, &AcNpcNml::TalkRcpt::EventQ12Timeover>()),
};

// 0x00985FD0
const NpcTalkRecept::FlowHandlerTable<AcNpcNml::TalkRcpt::EventFunc> s_EventTable(s_EventHandlers);

// the branches by the name of the flow
// 0x00985FE0
const NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc> s_BranchHandlers[43] = {
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Approach", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchApproach>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Ai", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchAi>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Re", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchRe>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Re_Birthday", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchReBirthday>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Re_Moveout", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchReMoveout>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Sp_Prologue", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchSpPrologue>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Ev_Aprilfool_Hint", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchEvAprilfoolHint>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Ev_Xmas_Hint", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchEvXmasHint>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Ev_Xmas", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchEvXmas>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Ev_Countdown", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchEvCountdown>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Ev_Setsubun", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchEvSetsubun>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Ev_Club_Sign", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchEvClubSign>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Ev_Carnival", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchEvCarnival>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q01_Req", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ01Req>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q01_Give", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ01Give>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q02_Req", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ02Req>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q02_Give", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ02Give>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q03_ReqB", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ03ReqB>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q03_ReqC", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ03ReqC>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q03_GiveA", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ03GiveAB>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q03_GiveB", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ03GiveAB>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q03_GiveC", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ03GiveC>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q04_ReqB", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ04ReqB>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q05_Req", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ05Req>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q05_Con", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ05Con>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q05_Give", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ05Give>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q06_A_Req", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ06AReq>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q06_A_Con", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ06ACon>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q06_A_Report", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ06AReport>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q06_A_Timeover", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ06ATimeover>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q06_B_Give", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ06BGive>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q06_B_Open", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ06BOpen>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q06_B_Cloth", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ06BCloth>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q06_B_Thanks", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ06BThanks>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q07_Req", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ07Req>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q08_Req", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ08Q09Req>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q09_Req", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ08Q09Req>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q08_Con", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ08Q09Con>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q09_Con", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ08Q09Con>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q11_After", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ11After>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q12_Req", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ12Req>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q12_Con", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ12Con>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::BranchFunc>("NNPC_Q12_Sign", Handler<AcNpcNml::TalkRcpt::BranchFunc, &AcNpcNml::TalkRcpt::BranchQ12Sign>()),
};

// 0x00986290
const NpcTalkRecept::FlowHandlerTable<AcNpcNml::TalkRcpt::BranchFunc> s_BranchTable(s_BranchHandlers);

// the indices of the flows (the tag 5/2)
// 0x009862A0
const NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::IndexFunc> s_IndexHandlers[2] = {
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::IndexFunc>("NNPC_Ev_NpcbdayH", Handler<AcNpcNml::TalkRcpt::IndexFunc, &AcNpcNml::TalkRcpt::IndexEvNpcbdayH>()),
    NpcTalkRecept::FlowHandler<AcNpcNml::TalkRcpt::IndexFunc>("NNPC_Ev_NpcbdayG", Handler<AcNpcNml::TalkRcpt::IndexFunc, &AcNpcNml::TalkRcpt::IndexEvNpcbdayG>()),
};

// 0x009862C0
const NpcTalkRecept::FlowHandlerTable<AcNpcNml::TalkRcpt::IndexFunc> s_IndexTable(s_IndexHandlers);

// the topics of NNPC_Approach (the villager comes up to the player), index of s_ApproachFiles (m_Work: the topic + 1 in
// byte 8)
enum ApproachKind
{
    APPROACH_A_LETTER = 0,
    APPROACH_A_ALWAYS = 1,
    APPROACH_B_HABIT = 2,
    APPROACH_B_GREETING = 3,
    APPROACH_B_NICKNAME = 4, // (no file: NNPC_ApB_Nickname follows)
    APPROACH_B_REQUEST = 5,  // a public works project
    APPROACH_C_PRESENT = 6,
    APPROACH_C_SELL = 7,
    APPROACH_C_TRADE = 8,
    APPROACH_C_WANT = 9,
    APPROACH_NUM = 10,
};

// the tries to find a topic (else APPROACH_A_ALWAYS)
const s32 APPROACH_TRIES = 3;

// the bells a player needs for APPROACH_C_SELL
const u32 APPROACH_SELL_MONEY = 8000;

// the number of pocket slots
const u32 POCKET_SLOT_NUM = 16;

// the number of villager ids (the entries of the villager table)
const u32 VILLAGER_ID_NUM = 399;

// the length of the nickname (SvNpcHomeHistory::unk_0x50)
const u32 NICKNAME_LENGTH = 9;

// unk_0xB7_1 of the record after the nickname is cleared (NNPC_ApB_Nickname)
const u32 NICKNAME_CLEARED = 14;

// the number of nicknames (STR_Nickname) per personality
const u32 NICKNAME_NUM = 10;

// 0x00842A0D
// (Func63D804) the range by the state of the villager: 0 moving in (unk_0xAB < 3), 1 Func11A1E0, 2..5 date2 less than
// 7 / 14 / 30 days ago or older
const s8 s_Ranges[6][2] = {{10, 10}, {1, 3}, {4, 6}, {7, 7}, {8, 8}, {9, 9}};

// the topic of the approach of a villager in m_Unknown2D0 (BranchApproach; meanings unknown)
enum ApproachTopic
{
    APPROACH_TOPIC_UNKNOWN_1 = 1,
    APPROACH_TOPIC_UNKNOWN_2 = 2,
    APPROACH_TOPIC_UNKNOWN_3 = 3,
    APPROACH_TOPIC_UNKNOWN_4 = 4,
    APPROACH_TOPIC_UNKNOWN_5 = 5,
    APPROACH_TOPIC_UNKNOWN_6 = 6,
    APPROACH_TOPIC_UNKNOWN_7 = 7,
    APPROACH_TOPIC_UNKNOWN_8 = 8,
    APPROACH_TOPIC_UNKNOWN_9 = 9,
    APPROACH_TOPIC_UNKNOWN_10 = 10,
    APPROACH_TOPIC_NONE = 11,
};

// the topic of the record of the villager (NpcNmlRecord::unk_0x24, 0..32): none
const u8 RECORD_TOPIC_NONE = 33;

// 0x00842980
// (SetupQ02Item) the fruits a villager asks for
const u16 s_Q02Fruits[5] = {SvFgName::NAME_APPLE, SvFgName::NAME_ORANGE, SvFgName::NAME_PEAR, SvFgName::NAME_PEACH,
                            SvFgName::NAME_CHERRY};

const u32 Q02_FRUIT_NUM = 5;

// (NumberQ06B) below this price the villager names 100..200 bells
const f32 Q06B_MIN_PRICE = 50.0f;

const f32 Q06B_RANDOM_PRICE = 100.0f;

// the places of an item in the room of a villager (Func63D4F4): 0..11 the items of the room layout, 12..15 Func11AC64
const u32 PLACE_LAYOUT_ITEM_NUM = 12;

const u32 PLACE_INDEX_NUM = 16;

// the ids 0x6000..0x6003 of a room layout (not in the item list; they give the orientation of the place)
enum RoomLayoutId
{
    ROOM_LAYOUT_ID_UNKNOWN_6000 = 0x6000, // orientation 1
    ROOM_LAYOUT_ID_UNKNOWN_6001 = 0x6001, // orientation 3
    ROOM_LAYOUT_ID_UNKNOWN_6002 = 0x6002, // orientation 0
    ROOM_LAYOUT_ID_UNKNOWN_6003 = 0x6003, // orientation 2
};

const u8 PLACE_KIND_NONE = 4;

// the first of the 8 public works projects a villager asks for by personality (APPROACH_B_REQUEST; the next 8 are
// 72..79 for all)
// 0x00841320
const u8 s_RequestPwps[8] = {40, 48, 56, 64, 8, 16, 24, 32};

// the value for the villager (Func112FB0) by the kind of the request (unk_0xE of the data) and the reaction to the item
// 0x00842C4C
const s8 s_Q02GiveValues[4][11] = {
    {3, 2, 1, 1, -2, 0, 0, 0, 0, 0, 0},
    {2, 2, 2, 1, -2, 0, 0, 0, 0, 0, 0},
    {2, 2, 2, 1, -2, 0, 0, 0, 0, 0, 0},
    {3, 2, 1, 1, -2, 0, 0, 0, 0, 0, 0},
};

// the first of the nicknames by personality (NNPC_ApB_Nickname)
// 0x00842A50
const u32 s_NicknameBases[8] = {40, 50, 60, 70, 0, 10, 20, 30};

// (inline) an item of the pockets the villager may want (APPROACH_C_TRADE / APPROACH_C_WANT): not one of the items of the
// record; fish, insects and KIND_DUMMY_FTR only without the matching entry of the player (Func76EC30 / Func76ED18)
inline bool IsApproachItem(const SvFgName* item, bool isFishBlocked, bool isInsectBlocked, bool isDummyFtrBlocked,
                                         const SvNpcHomeHistory* history)
{
    if (item->IsEmpty() || !item->IsUsual()) {
        return false;
    }
    switch (item->GetKind()) {
    case item::KIND_FISH:
        if (isFishBlocked) {
            return false;
        }
        break;
    case item::KIND_INSECT:
        if (isInsectBlocked) {
            return false;
        }
        break;
    case item::KIND_DUMMY_FTR:
        if (item->Func3107F4() || isDummyFtrBlocked) {
            return false;
        }
        break;
    case item::KIND_DUMMY_WALL:
    case item::KIND_CARPET:
    case item::KIND_TOPS:
        if (item->Func3107F4()) {
            return false;
        }
        break;
    case item::KIND_DIVE_FISH:
    case item::KIND_FOSSIL:
    case item::KIND_ORE:
    case item::KIND_RUDE_ORE:
        break;
    default:
        return false;
    }
    if (Func11B480(history->unk_0x62, item)) {
        return false;
    }
    return !Func11B480(history->unk_0x82, item);
}

// the events of the event topics of a free talk (Func641904; also read by 0x00644380)
// 0x00842A04
const u8 s_EventTopicEvents[9] = {
    event::EVENT_ID_COUNTDOWN,       event::EVENT_ID_WEEDING_DAY,      event::EVENT_ID_BUNNY_DAY,
    event::EVENT_ID_NEW_YEARS_DAY,   event::EVENT_ID_TSUKIMI_CHUSEOK, event::EVENT_ID_AUTUMN_MOON,
    event::EVENT_ID_SUMMER_SOLSTICE, event::EVENT_ID_WINTER_SOLSTICE, event::EVENT_ID_SHAMROCK_DAY,
};

// the handlers of vf_0x108 / vf_0x10C by the name of the flow
// 0x00985CD0
const AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc> s_Slot108Handlers[23] = {
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Ev_Xmas", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108EvXmas>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Ev_Carnival", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108EvCarnival>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q01_Give", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108Q01Give>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q02_Give", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108Q02Give>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q03_ReqA", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108Q03ReqA>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q03_ReqB", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108Q03ReqB>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q03_ReqC", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108Q03ReqC>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q03_GiveA", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108Q03Give>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q03_GiveB", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108Q03Give>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q03_GiveC", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108Q03Give>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q05_Give", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108Q05Give>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q06_A_Req", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108Q06AReq>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q06_A_Timeover", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108Q06ATimeover>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q06_B_Give", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108Q06BGive>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q06_B_Open", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108Q06BOpen>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q06_B_Cloth", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108Q06BCloth>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q06_B_Thanks", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108Q06BThanks>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q07_Req", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108Q07Req>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q11_After", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108Q11After>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q12_Req", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108Q12Req>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q12_Sign", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108Q12Sign>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q12_End", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108Q12End>()),
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Re_Birthday", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot108ReBirthday>()),
};

// 0x00985E40
const AcNpcNml::TalkRcpt::FlowHandlerTable<AcNpcNml::TalkRcpt::SlotEventFunc> s_Slot108Table(s_Slot108Handlers);

// 0x00985E50
const AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc> s_Slot10CHandlers[1] = {
    AcNpcNml::TalkRcpt::FlowHandler<AcNpcNml::TalkRcpt::SlotEventFunc>("NNPC_Q06_B_Give", Handler<AcNpcNml::TalkRcpt::SlotEventFunc, &AcNpcNml::TalkRcpt::Slot10CQ06BGive>()),
};

// 0x00985E60
const AcNpcNml::TalkRcpt::FlowHandlerTable<AcNpcNml::TalkRcpt::SlotEventFunc> s_Slot10CTable(s_Slot10CHandlers);

// a choice "STR_Select_Talk" number with the value data behind the ones before (copied at every place in the original)
template <typename T>
inline void AddTalkChoice(T* owner, s32* num, s32 number, s32 data)
{
    script::ChoiceItemData item("STR_Select_Talk", number, 0, 0, data, 0);
    owner->SetChoiceItem((*num)++, &item);
}

// bit index of the bits of Func30E90C
inline bool IsBitSet(const Bits64& bits, u32 index)
{
    return (bits.bytes[index >> 3] >> (index & 7)) & 1;
}

// the reference is the one of the villager (villager id and both towns)
inline bool IsSameNpcRef(const SvNpcRef* a, const SvNpcRef* b)
{
    return a->villagerId == b->villagerId && IsSameTown(a->townData1, b->townData1) &&
           IsSameTown(a->townData2, b->townData2);
}

// the topics of a free talk (Func63F90C) and of the record of a villager (NpcNmlRecord::unk_0x24; the approach C,
// Func637350); the value is the index of g_NpcNmlFreeTalkFiles, names after its files
enum FreeTalkTopic
{
    TOPIC_FREE_A_ALWAYS = 0,
    TOPIC_FREE_A_CLOTHES_N = 1,
    TOPIC_FREE_A_CLOTHES_P = 2,
    TOPIC_FREE_A_FRIEND = 3,
    TOPIC_FREE_A_HINT = 4,
    TOPIC_FREE_A_MEMORY = 5,
    TOPIC_FREE_A_REGULATION = 6,
    TOPIC_FREE_A_RUMOR = 7,
    TOPIC_FREE_A_RUMOR_N = 8,
    TOPIC_FREE_B_ITEM_N = 9,      // (Func642DF4: the tool that the villager holds; the index is the tool)
    TOPIC_FREE_B_ITEM_P = 10,     // (Func642DF4: the tool or toy that the player holds; the index is its kind)
    TOPIC_FREE_B_OBJ = 11,        // (Func642DF4: Func64A0A0)
    TOPIC_FREE_B_SPOT = 12,       // (Func642DF4: Func64A828)
    TOPIC_FREE_B_WEATHER = 13,    // (Func642DF4: the sky: meteor shower, rainbow, aurora)
    TOPIC_FREE_C_FURNITURE = 14,  // (Func642DF4: in the villager's own house, Func642BBC kind 2)
    // "BO_FreeC_Furniture_" + the code of the personality of the house's villager (Func642DF4: in another villager's
    // house, Func642BBC kind 3)
    TOPIC_FREE_C_FURNITURE_PARTNER = 15,
    TOPIC_Q08_FURNITURE = 16,     // (Func642DF4: in a player's house, Func642BBC kind 0)
    TOPIC_FREE_C_ROOM = 17,       // (Func642DF4: outside the village otherwise, Func647124)
    TOPIC_FREE_D_MOVING = 18,
    TOPIC_FREE_E_EVENT = 19,
    TOPIC_FREE_E_SNPC = 20,
    TOPIC_FREE_F_NEWYEAR = 21,
    TOPIC_FREE_F_COUNTDOWN = 22,
    TOPIC_FREE_F_CLEANING = 23,
    TOPIC_FREE_F_EASTER = 24, // jumps to the flow NNPC_FreeF_Easter instead
    TOPIC_FREE_F_MID_SUMMER = 25,
    TOPIC_FREE_F_MID_WINTER = 26,
    TOPIC_FREE_F_PATRICK = 27,
    TOPIC_FREE_F_0229 = 28,
    TOPIC_FREE_F_MOON_JPN = 29,
    TOPIC_FREE_F_MOON_USA = 30,
    TOPIC_FREE_F_MOON_EUR = 31,
    TOPIC_FREE_F_MOON_KOR = 32,
    TOPIC_FREE_G_HOST = 33,
    TOPIC_FREE_G_VISITOR = 34,
    TOPIC_AP_C_PRESENT = 35,
    TOPIC_AP_C_SELL = 36,
    TOPIC_AP_C_TRADE = 37,
    TOPIC_AP_C_WANT = 38,
    TOPIC_NONE = 39,                // BO_FreeA_Always
    TOPIC_EV_APRILFOOL_HINT = 40,   // the flow NNPC_Ev_Aprilfool_Hint
    TOPIC_EV_APRILFOOL = 41,        // the flow NNPC_Ev_Aprilfool (on April Fools' Day, or for the host with unk_0x11_6 of the player)
    TOPIC_EV_HARVEST_OUTSIDE = 42,  // the flow NNPC_Ev_Harvest_Outside (during the Harvest Festival in the village)
};

// the values (ChoiceItemData::data) of the choices of the talk that Func63E9A8 adds and Func644AA0 handles (names after
// the flows they start; in brackets when Func63E9A8 adds them)
enum TalkChoiceFlow
{
    CHOICE_FREE_TALK = 0,     // a free talk (or an event talk, a request of the record)
    CHOICE_END = 1,           // BO_End
    // NNPC_Q05_Give (bit 5 of Func30E90C: an insect, fish, fossil, gyroid, music box, art or furniture in the pockets)
    CHOICE_Q05_GIVE = 2,
    CHOICE_Q02_GIVE = 3,      // NNPC_Q02_Give (bit 2: fruit, turnips, a mushroom or a birthday cake in the pockets)
    CHOICE_Q01_GIVE = 4,      // NNPC_Q01_Give (bit 1: the record SvPlayer::unk_0x8D4C)
    // NNPC_Q06_B_Give / NNPC_Q06_A_Report (bits 7..12: the record SvPlayer::unk_0x8D84 for this villager)
    CHOICE_Q06_GIVE = 5,
    CHOICE_Q03_THANKS = 6,    // BO_Q03_Thanks (bit 3: a time capsule without a letter)
    // NNPC_Q12_End (the record SvPlayer::unk_0x8E08 with Func758108, unless Func758020 > Func7580CC)
    CHOICE_Q12_END = 7,
    // the "_Con" flow of the first request of the villager (BO_Q01_Give .. NNPC_Q12_Con) (the general choice when a
    // record does not hold)
    CHOICE_CONTINUE = 8,
    // NNPC_Q03_GiveA / NNPC_Q03_GiveB (bit 3 after the loop: a time capsule with a letter, Func318ED4)
    CHOICE_Q03_GIVE_AB = 9,
    CHOICE_Q03_GIVE_C = 10,   // NNPC_Q03_GiveC (the same without Func318ED4)
    CHOICE_Q03_REQ_C = 11,    // NNPC_Q03_ReqC (bit 3: a time capsule whose letter has the status 2)
    // NNPC_Q12_Sign (the record SvPlayer::unk_0x8E08 without Func758044, Func7580CC < Func758020)
    CHOICE_Q12_SIGN = 12,
    CHOICE_Q07_REQ = 13,      // NNPC_Q07_Req (the record SvNpcData::unk_0x1764E)
    CHOICE_Q04_REQ_B = 14,    // NNPC_Q04_ReqB (the record SvPlayer::unk_0x8DFA)
    // NNPC_Ev_Club_Sign (a Signature Sheet in the pockets for Club LOL, HasSigned fails for the villager)
    CHOICE_EV_CLUB_SIGN = 15,
};

// the last label number (minus 32) of BO_Sp_Prologue that the counter of the player reaches
const u32 PROLOGUE_COUNT_MAX = 9;

// the weights of the topics of a free talk alone / in the network (Func648ECC; names are ours)
// 0x00842BE4
const AcNpcNml::TalkRcpt::FreeTopicWeights s_FreeTopicWeights = {{10, 10, 10, 8, 7, 10, 5, 10, 10}};

// 0x00842C08
const AcNpcNml::TalkRcpt::FreeTopicWeights s_FreeTopicWeightsNet = {{10, 15, 15, 15, 10, 0, 5, 5, 0}};

// the first label number of the texts of MessageReFirstD by its state (name is ours)
// the topics of NNPC_FreeB for each personality (bit n: topic n + 1; Func64A658)
// 0x00842C2C
const u32 s_FreeBTopicBits[8] = {0x08C80AB8, 0x08020FC3, 0x05281546, 0x06746011,
                                 0x0324514A, 0x049021BA, 0x0AD43005, 0x030A1692};

// 0x00842A1C
const s32 s_ReFirstNumbers[5] = {1, 19, 37, 47, 57};

// the two references are the same villager (as in part A)
inline bool IsSameNpc(const SvNpcRef& a, const SvNpcRef& b)
{
    return a.villagerId == b.villagerId && IsSameTown(a.townData1, b.townData1) && IsSameTown(a.townData2, b.townData2);
}

// the number of the requests of g_NpcNmlRequestFlows (m_Unknown2D0: none)
const u32 REQUEST_NUM = 11;

// the length of the code of a personality in a file name of a message ("BO")
const s32 PERSONALITY_CODE_LENGTH = 2;

// the number of entries of the villager table
const u32 VILLAGER_ENTRY_NUM = 399;

// the entry of a villager (inline, as event::UnknownA84AEC::GetEntry)
inline VillagerEntry* FindVillagerEntry(u16 id)
{
    u8* table = event::g_UnknownA84AEC.table;
    if (table == NULL || id >= VILLAGER_ENTRY_NUM) {
        return NULL;
    }
    return reinterpret_cast<VillagerEntry*>(table + id * sizeof(VillagerEntry));
}

// the seven weights of the topic selectors of Func644380 (names are ours)
struct TopicWeights
{
    s32 value[7];
};

// mode 0
// 0x00842AE8
const TopicWeights s_TopicWeights0 = {{30, 10, 50, 10, 0, 0, 0}};

// mode 1 (the second row without an event)
// 0x00842B04
const TopicWeights s_TopicWeights1[2] = {{{35, 20, 0, 10, 30, 0, 5}}, {{55, 20, 0, 15, 0, 0, 10}}};

// mode 2
// 0x00842B3C
const TopicWeights s_TopicWeights2[2] = {{{30, 15, 0, 15, 40, 0, 0}}, {{55, 25, 0, 20, 0, 0, 0}}};

// mode 3
// 0x00842B74
const TopicWeights s_TopicWeights3[2] = {{{30, 15, 0, 0, 30, 25, 0}}, {{45, 20, 0, 0, 0, 35, 0}}};

typedef void (AcNpcNml::TalkRcpt::*TopicSelector)(u8* topic, s32* index);

// the topic selectors of Func644380
// 0x00842BAC
const TopicSelector s_TopicSelectors[7] = {
    &AcNpcNml::TalkRcpt::Func641474, &AcNpcNml::TalkRcpt::Func642DF4, &AcNpcNml::TalkRcpt::Func64173C,
    &AcNpcNml::TalkRcpt::Func641790, &AcNpcNml::TalkRcpt::Func641904, &AcNpcNml::TalkRcpt::Func641C34,
    &AcNpcNml::TalkRcpt::Func644010,
};

// today is February 29
inline bool IsLeapDay()
{
    return time::GetCurrentDate()->month == 2 && time::GetCurrentDate()->day == 29;
}

// no event of Func308E74/Func30BA74 is going on and today is not February 29
inline bool IsWithoutEvent()
{
    return event::Func308E74() == event::EVENT_ID_NONE && Func30BA74() == event::EVENT_ID_NONE && !IsLeapDay();
}

// an event of the topic 19 and the days before it that are checked (IsEventInDays)
struct UpcomingEvent {
    u8 id;    // event::EventId
    s32 from; // 0x4
    s32 to;   // 0x8
};

// 0x0084298C
const UpcomingEvent s_UpcomingEvents[10] = {
    {event::EVENT_ID_FISHING_TOURNEY, 1, 5}, {event::EVENT_ID_BUG_OFF, 1, 5},         {event::EVENT_ID_FESTIVALE, 1, 5},
    {event::EVENT_ID_BUNNY_DAY, 1, 5},       {event::EVENT_ID_FIREWORKS_SHOW, 1, 5},  {event::EVENT_ID_WEEDING_DAY, 1, 5},
    {event::EVENT_ID_HALLOWEEN, 1, 6},       {event::EVENT_ID_HARVEST_FESTIVAL, 1, 6}, {event::EVENT_ID_COUNTDOWN, 1, 5},
    {event::EVENT_ID_TOY_DAY, 1, 7},
};


typedef AcNpcNml::TalkRcpt::OutfitTopic OutfitTopic;

// the outfits a villager talks about (Func762C64): the six parts of the outfit of the player (GetHat, GetAccessory,
// GetTopWear, GetShownBottomWear, GetShownSocks, GetShoes; NAME_EMPTY: any); the topics below index this table
// 0x00841328
const u16 s_OutfitParts[474][6] = {
    {SvFgName::NAME_STRAWBERRY_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_STRAWBERRY_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 0
    {SvFgName::NAME_KIWI_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_KIWI_TEE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 1
    {SvFgName::NAME_MELON_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_MELON_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 2
    {SvFgName::NAME_WATERMELON_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_WATERMELON_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 3
    {SvFgName::NAME_MANDARIN_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_CITRUS_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 4
    {SvFgName::NAME_GRAPE_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_GRAPE_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 5
    {SvFgName::NAME_CHEFS_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_CHEFS_OUTFIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 6
    {SvFgName::NAME_JESTERS_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_JESTER_SHIRT, SvFgName::NAME_JESTER_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 7
    {SvFgName::NAME_EMPTY, SvFgName::NAME_DOCTORS_MIRROR, SvFgName::NAME_DOCTORS_COAT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 8
    {SvFgName::NAME_HOT_DOG_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_HOT_DOG_TANK, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 9
    {SvFgName::NAME_PATCHED_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_PATCHED_SHIRT, SvFgName::NAME_PATCHED_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_PATCHED_SHOES}, // 10
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_RED_ALOHA_TEE, SvFgName::NAME_GRASS_SKIRT,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 11
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_RED_ALOHA_TEE, SvFgName::NAME_ALOHA_SHORTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 12
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_ALOHA_TEE, SvFgName::NAME_GRASS_SKIRT,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 13
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_ALOHA_TEE, SvFgName::NAME_ALOHA_SHORTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 14
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_YELLOW_ALOHA_TEE, SvFgName::NAME_GRASS_SKIRT,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 15
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_YELLOW_ALOHA_TEE, SvFgName::NAME_ALOHA_SHORTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 16
    {SvFgName::NAME_SAFETY_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_ORANGE_JACKET, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 17
    {SvFgName::NAME_PINK_NIGHTCAP, SvFgName::NAME_EMPTY, SvFgName::NAME_PINK_PJ_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 18
    {SvFgName::NAME_BLUE_NIGHTCAP, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_PJ_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 19
    {SvFgName::NAME_PINK_NIGHTCAP, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_PJ_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 20
    {SvFgName::NAME_BLUE_NIGHTCAP, SvFgName::NAME_EMPTY, SvFgName::NAME_PINK_PJ_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 21
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_YELLOW_RAINCOAT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_POLKA_DOT_RAIN_BOOTS}, // 22
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_YELLOW_RAINCOAT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_YELLOW_RAIN_BOOTS}, // 23
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_YELLOW_RAINCOAT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_BLACK_RAIN_BOOTS}, // 24
    {SvFgName::NAME_EMPTY, SvFgName::NAME_BANDAGE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 25
    {SvFgName::NAME_BALLOON_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 26
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_PEACHY_TEE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 27
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_RAINBOW_TEE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 28
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_SNO_CONE_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 29
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_SUNDAE_TANK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 30
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_TOAD_TEE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 31
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_CHOCOMINT_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 32
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_FLAN_TANK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 33
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_SANDWICH_TANK, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 34
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_NOODLE_TEE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 35
    {SvFgName::NAME_PUMPKIN_HEAD, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 36
    {SvFgName::NAME_PURPLE_PUMPKIN_HEAD, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 37
    {SvFgName::NAME_YELLOW_PUMPKIN_HEAD, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 38
    {SvFgName::NAME_GREEN_PUMPKIN_HEAD, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 39
    {SvFgName::NAME_RED_PUMPKIN_HEAD, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 40
    {SvFgName::NAME_EMPTY, SvFgName::NAME_LEMON_PACK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 41
    {SvFgName::NAME_EMPTY, SvFgName::NAME_CUCUMBER_PACK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 42
    {SvFgName::NAME_SPACE_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_SPACE_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 43
    {SvFgName::NAME_KAPPA_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_KAPPA_COSTUME, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 44
    {SvFgName::NAME_BICYCLE_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_CYCLING_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 45
    {SvFgName::NAME_BICYCLE_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_CYCLING_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 46
    {SvFgName::NAME_SAMUS_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_VARIA_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 47
    {SvFgName::NAME_WRESTLING_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_WRESTLER_TANK, SvFgName::NAME_WRESTLER_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_WRESTLING_SHOES}, // 48
    {SvFgName::NAME_WRESTLING_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_WRESTLER_TANK, SvFgName::NAME_WRESTLER_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_RED_WRESTLING_SHOES}, // 49
    {SvFgName::NAME_NINJA_HOOD, SvFgName::NAME_EMPTY, SvFgName::NAME_NINJA_SHIRT, SvFgName::NAME_NINJA_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 50
    {SvFgName::NAME_BATTERS_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_BASEBALL_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_CLEATS}, // 51
    {SvFgName::NAME_CATCHERS_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_BASEBALL_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_CLEATS}, // 52
    {SvFgName::NAME_RED_TEAM_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_RED_GYM_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 53
    {SvFgName::NAME_RED_TEAM_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_GYM_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 54
    {SvFgName::NAME_RED_TEAM_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_GREEN_GYM_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 55
    {SvFgName::NAME_WHITE_TEAM_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_RED_GYM_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 56
    {SvFgName::NAME_WHITE_TEAM_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_GYM_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 57
    {SvFgName::NAME_WHITE_TEAM_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_GREEN_GYM_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 58
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BASKETBALL_TANK, SvFgName::NAME_BASKETBALL_SHORTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_BASKETBALL_SHOES}, // 59
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_RELAY_TANK, SvFgName::NAME_RELAY_SHORTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 60
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_TRACK_JACKET, SvFgName::NAME_BLUE_WARM_UP_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 61
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_TRACK_JACKET, SvFgName::NAME_GREEN_WARM_UP_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 62
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_TRACK_JACKET, SvFgName::NAME_RED_WARM_UP_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 63
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_TRACK_JACKET, SvFgName::NAME_BLACK_TRACK_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 64
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_GREEN_WARM_UP_JACKET, SvFgName::NAME_BLUE_WARM_UP_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 65
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_GREEN_WARM_UP_JACKET,
     SvFgName::NAME_GREEN_WARM_UP_PANTS, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 66
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_GREEN_WARM_UP_JACKET, SvFgName::NAME_RED_WARM_UP_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 67
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_GREEN_WARM_UP_JACKET, SvFgName::NAME_BLACK_TRACK_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 68
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_RED_WARM_UP_SUIT, SvFgName::NAME_BLUE_WARM_UP_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 69
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_RED_WARM_UP_SUIT, SvFgName::NAME_GREEN_WARM_UP_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 70
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_RED_WARM_UP_SUIT, SvFgName::NAME_RED_WARM_UP_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 71
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_RED_WARM_UP_SUIT, SvFgName::NAME_BLACK_TRACK_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 72
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BLACK_TRACK_JACKET, SvFgName::NAME_BLUE_WARM_UP_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 73
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BLACK_TRACK_JACKET, SvFgName::NAME_GREEN_WARM_UP_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 74
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BLACK_TRACK_JACKET, SvFgName::NAME_RED_WARM_UP_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 75
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BLACK_TRACK_JACKET, SvFgName::NAME_BLACK_TRACK_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 76
    {SvFgName::NAME_SAMURAI_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_SAMURAI_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 77
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_SOCCER_TEE, SvFgName::NAME_SOCCER_SHORTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 78
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_SOCCER_SHIRT, SvFgName::NAME_SOCCER_SHORTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 79
    {SvFgName::NAME_EMPTY, SvFgName::NAME_SNORKEL_MASK, SvFgName::NAME_BLACK_WET_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 80
    {SvFgName::NAME_EMPTY, SvFgName::NAME_SNORKEL_MASK, SvFgName::NAME_PINK_WET_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 81
    {SvFgName::NAME_EMPTY, SvFgName::NAME_SNORKEL_MASK, SvFgName::NAME_STRIPED_WET_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 82
    {SvFgName::NAME_EMPTY, SvFgName::NAME_SNORKEL_MASK, SvFgName::NAME_GREEN_WET_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 83
    {SvFgName::NAME_EMPTY, SvFgName::NAME_SNORKEL_MASK, SvFgName::NAME_ORANGE_WET_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 84
    {SvFgName::NAME_EMPTY, SvFgName::NAME_SNORKEL_MASK, SvFgName::NAME_RED_WET_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 85
    {SvFgName::NAME_EMPTY, SvFgName::NAME_SNORKEL_MASK, SvFgName::NAME_WHITE_WET_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 86
    {SvFgName::NAME_EMPTY, SvFgName::NAME_SNORKEL_MASK, SvFgName::NAME_BLUE_WET_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 87
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_KUNG_FU_TEE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 88
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BATHROBE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 89
    {SvFgName::NAME_SWIMMING_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 90
    {SvFgName::NAME_RED_HEADGEAR, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 91
    {SvFgName::NAME_GREEN_HEADGEAR, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 92
    {SvFgName::NAME_BLUE_HEADGEAR, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 93
    {SvFgName::NAME_1_UP_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 94
    {SvFgName::NAME_BLUE_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 95
    {SvFgName::NAME_GREEN_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 96
    {SvFgName::NAME_LIGHT_BLUE_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 97
    {SvFgName::NAME_PURPLE_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 98
    {SvFgName::NAME_RED_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 99
    {SvFgName::NAME_STAR_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 100
    {SvFgName::NAME_YELLOW_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 101
    {SvFgName::NAME_TERRY_CLOTH_DO_RAG, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 102
    {SvFgName::NAME_FOOTBALL_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 103
    {SvFgName::NAME_AFRO_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 104
    {SvFgName::NAME_REGENT_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 105
    {SvFgName::NAME_KING_TUT_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_PHARAOHS_OUTFIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 106
    {SvFgName::NAME_POLICE_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_SECURITY_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 107
    {SvFgName::NAME_WHITE_POLICE_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_SECURITY_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 108
    {SvFgName::NAME_SAFETY_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_ORANGE_JACKET, SvFgName::NAME_ORANGE_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 109
    {SvFgName::NAME_FIREMANS_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_FIREFIGHTER_SHIRT,
     SvFgName::NAME_FIREFIGHTER_PANTS, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 110
    {SvFgName::NAME_SILK_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_IMPERIAL_SHIRT, SvFgName::NAME_IMPERIAL_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 111
    {SvFgName::NAME_PIGTAIL, SvFgName::NAME_EMPTY, SvFgName::NAME_IMPERIAL_SHIRT, SvFgName::NAME_IMPERIAL_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 112
    {SvFgName::NAME_TURBAN, SvFgName::NAME_EMPTY, SvFgName::NAME_GENIE_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 113
    {SvFgName::NAME_CAPTAINS_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_CAPTAINS_JACKET, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 114
    {SvFgName::NAME_RED_ZAP_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_RED_ZAP_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 115
    {SvFgName::NAME_RED_ZAP_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_ZAP_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 116
    {SvFgName::NAME_RED_ZAP_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_GREEN_ZAP_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 117
    {SvFgName::NAME_BLUE_ZAP_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_RED_ZAP_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 118
    {SvFgName::NAME_BLUE_ZAP_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_ZAP_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 119
    {SvFgName::NAME_BLUE_ZAP_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_GREEN_ZAP_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 120
    {SvFgName::NAME_GREEN_ZAP_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_RED_ZAP_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 121
    {SvFgName::NAME_GREEN_ZAP_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_ZAP_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 122
    {SvFgName::NAME_GREEN_ZAP_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_GREEN_ZAP_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 123
    {SvFgName::NAME_SAMURAI_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_CASUAL_OUTFIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 124
    {SvFgName::NAME_SAMURAI_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_KIMONO, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 125
    {SvFgName::NAME_GEISHA_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_CASUAL_OUTFIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 126
    {SvFgName::NAME_GEISHA_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_KIMONO, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 127
    {SvFgName::NAME_KINTARO_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_CASUAL_OUTFIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 128
    {SvFgName::NAME_KINTARO_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_KIMONO, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 129
    {SvFgName::NAME_EMPERORS_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_CASUAL_OUTFIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 130
    {SvFgName::NAME_EMPERORS_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_KIMONO, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 131
    {SvFgName::NAME_NINJA_HOOD, SvFgName::NAME_EMPTY, SvFgName::NAME_CASUAL_OUTFIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 132
    {SvFgName::NAME_NINJA_HOOD, SvFgName::NAME_EMPTY, SvFgName::NAME_KIMONO, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 133
    {SvFgName::NAME_ROYAL_CROWN, SvFgName::NAME_EMPTY, SvFgName::NAME_PRINCESS_DRESS, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 134
    {SvFgName::NAME_CROWN, SvFgName::NAME_EMPTY, SvFgName::NAME_PRINCESS_DRESS, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 135
    {SvFgName::NAME_TIARA_HAIR, SvFgName::NAME_EMPTY, SvFgName::NAME_PRINCESS_DRESS, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 136
    {SvFgName::NAME_GIRLS_DAY_UPDO, SvFgName::NAME_EMPTY, SvFgName::NAME_KIMONO, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 137
    {SvFgName::NAME_CLOCHE_HAT, SvFgName::NAME_GRACIE_GLASSES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 138
    {SvFgName::NAME_CLOCHE_HAT, SvFgName::NAME_OVAL_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 139
    {SvFgName::NAME_CLOCHE_HAT, SvFgName::NAME_HEART_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 140
    {SvFgName::NAME_CLOCHE_HAT, SvFgName::NAME_HUGE_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 141
    {SvFgName::NAME_FLOPPY_HAT, SvFgName::NAME_GRACIE_GLASSES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 142
    {SvFgName::NAME_FLOPPY_HAT, SvFgName::NAME_OVAL_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 143
    {SvFgName::NAME_FLOPPY_HAT, SvFgName::NAME_HEART_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 144
    {SvFgName::NAME_FLOPPY_HAT, SvFgName::NAME_HUGE_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 145
    {SvFgName::NAME_ELEGANT_HAT, SvFgName::NAME_GRACIE_GLASSES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 146
    {SvFgName::NAME_ELEGANT_HAT, SvFgName::NAME_OVAL_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 147
    {SvFgName::NAME_ELEGANT_HAT, SvFgName::NAME_HEART_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 148
    {SvFgName::NAME_ELEGANT_HAT, SvFgName::NAME_HUGE_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 149
    {SvFgName::NAME_BRAIDED_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_SAILORS_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 150
    {SvFgName::NAME_BRAIDED_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_SAILORS_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 151
    {SvFgName::NAME_BUN_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_HOT_SPRING_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 152
    {SvFgName::NAME_BUN_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_IMPERIAL_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 153
    {SvFgName::NAME_PINK_ZAP_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_PINK_ZAP_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 154
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WAISTCOAT, SvFgName::NAME_BLACK_FORMAL_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 155
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WAISTCOAT, SvFgName::NAME_BROWN_FORMAL_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 156
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WAISTCOAT, SvFgName::NAME_GRAY_FORMAL_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 157
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WAISTCOAT, SvFgName::NAME_NAVY_FORMAL_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 158
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WAISTCOAT, SvFgName::NAME_WHITE_FORMAL_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 159
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WAISTCOAT, SvFgName::NAME_BLACK_FORMAL_SKIRT,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 160
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WAISTCOAT, SvFgName::NAME_GRAY_FORMAL_SKIRT,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 161
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WAISTCOAT, SvFgName::NAME_NAVY_FORMAL_SKIRT,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 162
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WORK_SHIRT, SvFgName::NAME_BLACK_FORMAL_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 163
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WORK_SHIRT, SvFgName::NAME_BROWN_FORMAL_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 164
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WORK_SHIRT, SvFgName::NAME_GRAY_FORMAL_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 165
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WORK_SHIRT, SvFgName::NAME_NAVY_FORMAL_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 166
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WORK_SHIRT, SvFgName::NAME_WHITE_FORMAL_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 167
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WORK_SHIRT, SvFgName::NAME_BLACK_FORMAL_SKIRT,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 168
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WORK_SHIRT, SvFgName::NAME_GRAY_FORMAL_SKIRT,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 169
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WORK_SHIRT, SvFgName::NAME_NAVY_FORMAL_SKIRT,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 170
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_SWEATER_VEST, SvFgName::NAME_BLACK_FORMAL_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 171
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_SWEATER_VEST, SvFgName::NAME_BROWN_FORMAL_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 172
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_SWEATER_VEST, SvFgName::NAME_GRAY_FORMAL_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 173
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_SWEATER_VEST, SvFgName::NAME_NAVY_FORMAL_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 174
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_SWEATER_VEST, SvFgName::NAME_WHITE_FORMAL_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 175
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_SWEATER_VEST, SvFgName::NAME_BLACK_FORMAL_SKIRT,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 176
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_SWEATER_VEST, SvFgName::NAME_GRAY_FORMAL_SKIRT,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 177
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_SWEATER_VEST, SvFgName::NAME_NAVY_FORMAL_SKIRT,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 178
    {SvFgName::NAME_BATTERS_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_BASEBALL_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 179
    {SvFgName::NAME_RED_HEADGEAR, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_BOXING_SHORTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 180
    {SvFgName::NAME_RED_HEADGEAR, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_RED_BOXING_SHORTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 181
    {SvFgName::NAME_BLUE_HEADGEAR, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_BOXING_SHORTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 182
    {SvFgName::NAME_BLUE_HEADGEAR, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_RED_BOXING_SHORTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 183
    {SvFgName::NAME_GREEN_HEADGEAR, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_BOXING_SHORTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 184
    {SvFgName::NAME_GREEN_HEADGEAR, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_RED_BOXING_SHORTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 185
    {SvFgName::NAME_FOOTBALL_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_RACER_6_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 186
    {SvFgName::NAME_WRESTLING_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WRESTLER_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 187
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_TRACK_JACKET, SvFgName::NAME_GRAY_SWEATPANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 188
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_TRACK_JACKET, SvFgName::NAME_PINK_SWEATPANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 189
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_GREEN_WARM_UP_JACKET, SvFgName::NAME_GRAY_SWEATPANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 190
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_GREEN_WARM_UP_JACKET, SvFgName::NAME_PINK_SWEATPANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 191
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_RED_WARM_UP_SUIT, SvFgName::NAME_GRAY_SWEATPANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 192
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_RED_WARM_UP_SUIT, SvFgName::NAME_PINK_SWEATPANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 193
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BLACK_TRACK_JACKET, SvFgName::NAME_GRAY_SWEATPANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 194
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BLACK_TRACK_JACKET, SvFgName::NAME_PINK_SWEATPANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 195
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_KANJI_TEE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 196
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_PINAFORE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 197
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_KIMONO, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 198
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_CASUAL_OUTFIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 199
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_JINBEI_TOP, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 200
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_HAPPI_TEE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 201
    {SvFgName::NAME_BANANA_SPLIT_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 202
    {SvFgName::NAME_HOT_DOG_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 203
    {SvFgName::NAME_FI_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 204
    {SvFgName::NAME_MAJORAS_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 205
    {SvFgName::NAME_RED_OGRE_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 206
    {SvFgName::NAME_BLUE_OGRE_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 207
    {SvFgName::NAME_KING_TUT_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 208
    {SvFgName::NAME_MOTOCROSS_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 209
    {SvFgName::NAME_RACING_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 210
    {SvFgName::NAME_FENCING_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 211
    {SvFgName::NAME_SKI_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 212
    {SvFgName::NAME_HEADKERCHIEF, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 213
    {SvFgName::NAME_EMPTY, SvFgName::NAME_GAS_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 214
    {SvFgName::NAME_EMPTY, SvFgName::NAME_DOCTORS_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 215
    {SvFgName::NAME_EMPTY, SvFgName::NAME_POST_OP_PATCH, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 216
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_HHA_TEE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 217
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_HHA_JACKET, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 218
    {SvFgName::NAME_BUNNY_HOOD, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 219
    {SvFgName::NAME_CAT_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 220
    {SvFgName::NAME_BEAR_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 221
    {SvFgName::NAME_FROG_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 222
    {SvFgName::NAME_SOMBRERO, SvFgName::NAME_EMPTY, SvFgName::NAME_PONCHO, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 223
    {SvFgName::NAME_CAVALIER_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_CAVALIER_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 224
    {SvFgName::NAME_KNIGHTS_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_ARMOR_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 225
    {SvFgName::NAME_RACING_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_RACING_SHIRT, SvFgName::NAME_RACING_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 226
    {SvFgName::NAME_MOTOCROSS_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_RACING_SHIRT, SvFgName::NAME_RACING_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 227
    {SvFgName::NAME_ROMAN_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_GOLD_ARMOR_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 228
    {SvFgName::NAME_GRACIE_HAT, SvFgName::NAME_GRACIE_GLASSES, SvFgName::NAME_GRACIE_TANK, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 229
    {SvFgName::NAME_STUDENT_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_SCHOOL_JACKET, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 230
    {SvFgName::NAME_IBERIAN_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_IBERIAN_JACKET, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 231
    {SvFgName::NAME_GRANDPA_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_TRENCH_COAT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 232
    {SvFgName::NAME_RED_TEAM_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_TRACK_JACKET, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 233
    {SvFgName::NAME_RED_TEAM_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_GREEN_WARM_UP_JACKET, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 234
    {SvFgName::NAME_RED_TEAM_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_RED_WARM_UP_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 235
    {SvFgName::NAME_WHITE_TEAM_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_TRACK_JACKET, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 236
    {SvFgName::NAME_WHITE_TEAM_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_GREEN_WARM_UP_JACKET, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 237
    {SvFgName::NAME_WHITE_TEAM_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_RED_WARM_UP_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 238
    {SvFgName::NAME_BRIDAL_VEIL, SvFgName::NAME_EMPTY, SvFgName::NAME_CAKE_DRESS, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 239
    {SvFgName::NAME_REGENT_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_BB_TEE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 240
    {SvFgName::NAME_REGENT_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_DENIM_VEST, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 241
    {SvFgName::NAME_REGENT_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_PLEATHER_VEST, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 242
    {SvFgName::NAME_MOHAWK_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_BB_TEE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 243
    {SvFgName::NAME_MOHAWK_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_DENIM_VEST, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 244
    {SvFgName::NAME_MOHAWK_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_PLEATHER_VEST, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 245
    {SvFgName::NAME_WRESTLING_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_WRESTLER_TANK, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 246
    {SvFgName::NAME_DIVERS_HOOD, SvFgName::NAME_EMPTY, SvFgName::NAME_BLACK_WET_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 247
    {SvFgName::NAME_DIVERS_HOOD, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_WET_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 248
    {SvFgName::NAME_DIVERS_HOOD, SvFgName::NAME_EMPTY, SvFgName::NAME_GREEN_WET_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 249
    {SvFgName::NAME_DIVERS_HOOD, SvFgName::NAME_EMPTY, SvFgName::NAME_ORANGE_WET_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 250
    {SvFgName::NAME_DIVERS_HOOD, SvFgName::NAME_EMPTY, SvFgName::NAME_PINK_WET_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 251
    {SvFgName::NAME_DIVERS_HOOD, SvFgName::NAME_EMPTY, SvFgName::NAME_RED_WET_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 252
    {SvFgName::NAME_DIVERS_HOOD, SvFgName::NAME_EMPTY, SvFgName::NAME_WHITE_WET_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 253
    {SvFgName::NAME_DIVERS_HOOD, SvFgName::NAME_EMPTY, SvFgName::NAME_STRIPED_WET_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 254
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_SPACE_SUIT, SvFgName::NAME_SPACE_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 255
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_DENIM_JACKET, SvFgName::NAME_ACID_WASHED_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 256
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_DENIM_JACKET, SvFgName::NAME_WORN_OUT_JEANS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 257
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_DENIM_JACKET, SvFgName::NAME_DRY_DENIM_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 258
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_ACID_WASHED_JACKET, SvFgName::NAME_ACID_WASHED_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 259
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_ACID_WASHED_JACKET, SvFgName::NAME_WORN_OUT_JEANS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 260
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_ACID_WASHED_JACKET, SvFgName::NAME_DRY_DENIM_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 261
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_DENIM_VEST, SvFgName::NAME_ACID_WASHED_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 262
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_DENIM_VEST, SvFgName::NAME_WORN_OUT_JEANS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 263
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_DENIM_VEST, SvFgName::NAME_DRY_DENIM_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 264
    {SvFgName::NAME_SAMURAI_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_SAMURAI_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 265
    {SvFgName::NAME_NINJA_HOOD, SvFgName::NAME_EMPTY, SvFgName::NAME_NINJA_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 266
    {SvFgName::NAME_FLOPPY_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 267
    {SvFgName::NAME_ELEGANT_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 268
    {SvFgName::NAME_PAPERBOY_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 269
    {SvFgName::NAME_BERET, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 270
    {SvFgName::NAME_DANDY_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 271
    {SvFgName::NAME_STRAW_BOATER, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 272
    {SvFgName::NAME_EMPTY, SvFgName::NAME_JESTERS_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 273
    {SvFgName::NAME_EMPTY, SvFgName::NAME_BALLROOM_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 274
    {SvFgName::NAME_KNIGHTS_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 275
    {SvFgName::NAME_MIDNAS_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 276
    {SvFgName::NAME_EMPTY, SvFgName::NAME_GRACIE_GLASSES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 277
    {SvFgName::NAME_EMPTY, SvFgName::NAME_CYBER_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 278
    {SvFgName::NAME_EMPTY, SvFgName::NAME_AVIATOR_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 279
    {SvFgName::NAME_EMPTY, SvFgName::NAME_HUGE_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 280
    {SvFgName::NAME_EMPTY, SvFgName::NAME_OVAL_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 281
    {SvFgName::NAME_EMPTY, SvFgName::NAME_PILOT_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 282
    {SvFgName::NAME_EMPTY, SvFgName::NAME_SPORTY_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 283
    {SvFgName::NAME_EMPTY, SvFgName::NAME_TRIANGLE_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 284
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EYE_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 285
    {SvFgName::NAME_EMPTY, SvFgName::NAME_LADDER_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 286
    {SvFgName::NAME_EMPTY, SvFgName::NAME_HMD, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 287
    {SvFgName::NAME_EMPTY, SvFgName::NAME_SUPERHERO_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 288
    {SvFgName::NAME_EMPTY, SvFgName::NAME_HOCKEY_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 289
    {SvFgName::NAME_EMPTY, SvFgName::NAME_MASQUERADE_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 290
    {SvFgName::NAME_CATCHERS_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 291
    {SvFgName::NAME_WRESTLING_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 292
    {SvFgName::NAME_EMPTY, SvFgName::NAME_THICK_GLASSES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 293
    {SvFgName::NAME_EMPTY, SvFgName::NAME_RED_GLASSES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 294
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EYE_PATCH, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 295
    {SvFgName::NAME_SAMUS_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 296
    {SvFgName::NAME_DIVING_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 297
    {SvFgName::NAME_LION_DANCE_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 298
    {SvFgName::NAME_BRAIDED_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 299
    {SvFgName::NAME_BUN_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 300
    {SvFgName::NAME_GIRLS_DAY_UPDO, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 301
    {SvFgName::NAME_HAIR_BOW_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 302
    {SvFgName::NAME_GEISHA_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 303
    {SvFgName::NAME_TIARA_HAIR, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 304
    {SvFgName::NAME_TSUNOKAKUSHI, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 305
    {SvFgName::NAME_BLACK_VEIL, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 306
    {SvFgName::NAME_STAGEHAND_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 307
    {SvFgName::NAME_MAKARS_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 308
    {SvFgName::NAME_COIN_HEADPIECE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 309
    {SvFgName::NAME_MUMMY_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 310
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_ROSE_SKY_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 311
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_ROSE_TEE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 312
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_TUXEDO, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 313
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WHITE_TUXEDO_JACKET, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 314
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WAISTCOAT, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 315
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WORK_SHIRT, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 316
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_SWEATER_VEST, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 317
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_PREPPY_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 318
    {SvFgName::NAME_ROYAL_CROWN, SvFgName::NAME_KINGS_BEARD, SvFgName::NAME_ROYAL_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 319
    {SvFgName::NAME_MILKMAID_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_MILKMAID_DRESS, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 320
    {SvFgName::NAME_SCHOLARS_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_GRADUATION_GOWN, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 321
    {SvFgName::NAME_EXPLORERS_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_EXPLORER_TEE, SvFgName::NAME_EXPLORER_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 322
    {SvFgName::NAME_ALPINIST_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_ALPINIST_DRESS, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 323
    {SvFgName::NAME_MUMMY_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_MUMMY_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 324
    {SvFgName::NAME_HEROS_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_HEROS_CLOTHES, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_HEROS_BOOTS}, // 325
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_AQUA_POLKA_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 326
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_FUNKY_DOT_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 327
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_GUMDROP_TEE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 328
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BIG_DOT_TEE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 329
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_HOT_DOG_TANK, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 330
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_PAINTERS_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 331
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BLOSSOMING_DRESS, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 332
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_PRIM_OUTFIT, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 333
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_MOLDY_SHIRT, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 334
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_MOLDY_DRESS, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 335
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_CHEFS_OUTFIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 336
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_DETECTIVE_OUTFIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 337
    {SvFgName::NAME_STRAWBERRY_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 338
    {SvFgName::NAME_KIWI_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 339
    {SvFgName::NAME_MELON_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 340
    {SvFgName::NAME_WATERMELON_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 341
    {SvFgName::NAME_MANDARIN_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 342
    {SvFgName::NAME_GRAPE_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 343
    {SvFgName::NAME_RED_HORNED_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 344
    {SvFgName::NAME_EMPTY, SvFgName::NAME_FUNNY_GLASSES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 345
    {SvFgName::NAME_BUNNY_HOOD, SvFgName::NAME_EMPTY, SvFgName::NAME_BUNNY_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 346
    {SvFgName::NAME_FROG_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_FROG_COSTUME, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 347
    {SvFgName::NAME_CAT_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_CAT_DRESS, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 348
    {SvFgName::NAME_SAILORS_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_SAILORS_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 349
    {SvFgName::NAME_SAILORS_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_SAILORS_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 350
    {SvFgName::NAME_REGENT_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_TIGER_JACKET, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 351
    {SvFgName::NAME_MOHAWK_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_TIGER_JACKET, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 352
    {SvFgName::NAME_REGENT_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_DRAGON_JACKET, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 353
    {SvFgName::NAME_MOHAWK_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_DRAGON_JACKET, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 354
    {SvFgName::NAME_REGENT_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_SKULL_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 355
    {SvFgName::NAME_MOHAWK_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_SKULL_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 356
    {SvFgName::NAME_EMPTY, SvFgName::NAME_BALLROOM_MASK, SvFgName::NAME_BLUE_PARTY_DRESS, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 357
    {SvFgName::NAME_EMPTY, SvFgName::NAME_MASQUERADE_MASK, SvFgName::NAME_BLUE_PARTY_DRESS, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 358
    {SvFgName::NAME_EMPTY, SvFgName::NAME_BALLROOM_MASK, SvFgName::NAME_PINK_PARTY_DRESS, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 359
    {SvFgName::NAME_EMPTY, SvFgName::NAME_MASQUERADE_MASK, SvFgName::NAME_PINK_PARTY_DRESS, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 360
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_TUXEDO, SvFgName::NAME_BLACK_FORMAL_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 361
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WHITE_TUXEDO_JACKET, SvFgName::NAME_WHITE_FORMAL_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 362
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_PLAID_CAMI_DRESS, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 363
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_GARDEN_TANK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 364
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_PINK_BUD_TANK, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 365
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_PINK_TANK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 366
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_LACY_WHITE_TANK, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 367
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_ORANGE_RETRO_DRESS, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 368
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_VOGUE_DRESS, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 369
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_PREP_SCHOOL_UNIFORM, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 370
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_SWEATER_DRESS, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 371
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_MINT_GINGHAM_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 372
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_PICNIC_TEE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 373
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_CANDY_GINGHAM_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 374
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_LEMON_GINGHAM_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 375
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_MELON_GINGHAM_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 376
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_RED_FLANNEL_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 377
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_FLANNEL_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 378
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BLACK_FLANNEL_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 379
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_MAID_DRESS, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 380
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_DOLLHOUSE_DRESS, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 381
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_LIVELY_KNIT_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 382
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_HEART_TEE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 383
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_LOVELY_TEE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 384
    {SvFgName::NAME_FUNKY_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 385
    {SvFgName::NAME_MATRONLY_BUN, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 386
    {SvFgName::NAME_EMPTY, SvFgName::NAME_STACHE_AND_GLASSES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 387
    {SvFgName::NAME_EMPTY, SvFgName::NAME_STEAMPUNK_GLASSES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 388
    {SvFgName::NAME_EMPTY, SvFgName::NAME_GOGGLES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 389
    {SvFgName::NAME_EMPTY, SvFgName::NAME_HEART_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 390
    {SvFgName::NAME_EMPTY, SvFgName::NAME_STAR_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 391
    {SvFgName::NAME_OUTBACK_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_WESTERN_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 392
    {SvFgName::NAME_HEADBAND, SvFgName::NAME_EMPTY, SvFgName::NAME_BATHROBE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 393
    {SvFgName::NAME_DETECTIVE_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_DETECTIVE_OUTFIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 394
    {SvFgName::NAME_WARBONNET, SvFgName::NAME_EMPTY, SvFgName::NAME_FOLK_TUNIC, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 395
    {SvFgName::NAME_COW_BONE, SvFgName::NAME_EMPTY, SvFgName::NAME_FOLK_TUNIC, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 396
    {SvFgName::NAME_EMPTY, SvFgName::NAME_BALLROOM_MASK, SvFgName::NAME_TUXEDO, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 397
    {SvFgName::NAME_WITCHS_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_WITCHS_ROBE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 398
    {SvFgName::NAME_FLOPPY_HAT, SvFgName::NAME_PILOT_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 399
    {SvFgName::NAME_FLOPPY_HAT, SvFgName::NAME_AVIATOR_SHADES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 400
    {SvFgName::NAME_NURSES_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_NURSES_UNIFORM, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 401
    {SvFgName::NAME_BLUE_NIGHTCAP, SvFgName::NAME_EMPTY, SvFgName::NAME_BLUE_PJ_SHIRT, SvFgName::NAME_BLUE_PJ_BOTTOMS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 402
    {SvFgName::NAME_PINK_NIGHTCAP, SvFgName::NAME_EMPTY, SvFgName::NAME_PINK_PJ_SHIRT, SvFgName::NAME_PINK_PJ_BOTTOMS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 403
    {SvFgName::NAME_EMPTY, SvFgName::NAME_RIMMED_GLASSES, SvFgName::NAME_SCHOOL_JACKET, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 404
    {SvFgName::NAME_EMPTY, SvFgName::NAME_RIMMED_GLASSES, SvFgName::NAME_SCHOOL_JACKET, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 405
    {SvFgName::NAME_EMPTY, SvFgName::NAME_SILVER_FRAMES, SvFgName::NAME_SCHOOL_JACKET, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 406
    {SvFgName::NAME_EMPTY, SvFgName::NAME_SILVER_FRAMES, SvFgName::NAME_SCHOOL_JACKET, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 407
    {SvFgName::NAME_BABYS_HAT, SvFgName::NAME_PACIFIER, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 408
    {SvFgName::NAME_EMPTY, SvFgName::NAME_FACIAL_MASK, SvFgName::NAME_BATHROBE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 409
    {SvFgName::NAME_EMPTY, SvFgName::NAME_LEMON_PACK, SvFgName::NAME_BATHROBE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 410
    {SvFgName::NAME_EMPTY, SvFgName::NAME_CUCUMBER_PACK, SvFgName::NAME_BATHROBE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 411
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_SAILORS_SHIRT, SvFgName::NAME_SAILOR_SKIRT,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 412
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_SAILORS_TEE, SvFgName::NAME_SAILOR_SKIRT,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 413
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_PEP_SQUAD_TEE, SvFgName::NAME_PEP_SQUAD_SKIRT,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 414
    {SvFgName::NAME_MATRONLY_BUN, SvFgName::NAME_EMPTY, SvFgName::NAME_PINAFORE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 415
    {SvFgName::NAME_WHITE_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 416
    {SvFgName::NAME_SHOWER_CAP, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 417
    {SvFgName::NAME_RED_RIBBON, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 418
    {SvFgName::NAME_BLUE_RIBBON, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 419
    {SvFgName::NAME_YELLOW_RIBBON, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 420
    {SvFgName::NAME_HEART_HAIRPIN, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 421
    {SvFgName::NAME_STAR_HAIRPIN, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 422
    {SvFgName::NAME_MOON_HAIRPIN, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 423
    {SvFgName::NAME_MOHAWK_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 424
    {SvFgName::NAME_TOPKNOT_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 425
    {SvFgName::NAME_SAMURAI_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 426
    {SvFgName::NAME_KINTARO_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 427
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_WAITRESS_DRESS, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 428
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_TARTAN_PLAID_OUTFIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 429
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_PINK_LACE_UP_DRESS, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 430
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_PLUM_COAT, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 431
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_FROCK_COAT, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 432
    {SvFgName::NAME_PIRATES_HAT, SvFgName::NAME_EMPTY, SvFgName::NAME_SEA_CAPTAINS_COAT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 433
    {SvFgName::NAME_PIRATES_HAT, SvFgName::NAME_EYE_PATCH, SvFgName::NAME_SEA_CAPTAINS_COAT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 434
    {SvFgName::NAME_COMBAT_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_JUNGLE_CAMO_TEE,
     SvFgName::NAME_JUNGLE_CAMO_SHORTS, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 435
    {SvFgName::NAME_COMBAT_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_JUNGLE_CAMO_TEE,
     SvFgName::NAME_JUNGLE_CAMO_PANTS, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 436
    {SvFgName::NAME_VIKING_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_SCALE_ARMOR_SUIT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 437
    {SvFgName::NAME_MUMMY_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_SNO_CONE_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 438
    {SvFgName::NAME_KNIGHTS_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_SNO_CONE_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 439
    {SvFgName::NAME_SAMURAI_HELMET, SvFgName::NAME_EMPTY, SvFgName::NAME_SNO_CONE_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 440
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_COW_TEE, SvFgName::NAME_COW_PANTS, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 441
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_GIRAFFE_TEE, SvFgName::NAME_GIRAFFE_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 442
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_LEOPARD_TEE, SvFgName::NAME_LEOPARD_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 443
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_LEOPARD_TEE, SvFgName::NAME_LEOPARD_SKIRT,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 444
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_TIGER_TEE, SvFgName::NAME_TIGER_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 445
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_ZEBRA_TEE, SvFgName::NAME_ZEBRA_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 446
    {SvFgName::NAME_REGENT_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_AFTER_SCHOOL_JACKET, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 447
    {SvFgName::NAME_LION_DANCE_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_CHICHI_PRINT_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 448
    {SvFgName::NAME_LION_DANCE_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_HAPPI_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 449
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_FLAME_TEE, SvFgName::NAME_FLAME_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 450
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_BONE_SHIRT, SvFgName::NAME_BONE_PANTS,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 451
    {SvFgName::NAME_BUG_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_LADYBUG_TANK, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 452
    {SvFgName::NAME_BUG_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_SPIDERWEB_TEE, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 453
    {SvFgName::NAME_BUG_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_CATERPILLAR_TANK, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 454
    {SvFgName::NAME_PIGTAIL, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 455
    {SvFgName::NAME_POWDERED_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 456
    {SvFgName::NAME_EMPTY, SvFgName::NAME_KINGS_BEARD, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 457
    {SvFgName::NAME_EMPTY, SvFgName::NAME_BIG_BROS_MUSTACHE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 458
    {SvFgName::NAME_EMPTY, SvFgName::NAME_BAD_BROS_STACHE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 459
    {SvFgName::NAME_EMPTY, SvFgName::NAME_CURLY_MUSTACHE, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 460
    {SvFgName::NAME_EMPTY, SvFgName::NAME_ROUND_GLASSES, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 461
    {SvFgName::NAME_MONSTER_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 462
    {SvFgName::NAME_GHOST_MASK, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 463
    {SvFgName::NAME_SNOWMAN_HEAD, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 464
    {SvFgName::NAME_EMPTY, SvFgName::NAME_LEAF, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY}, // 465
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_PAINTERS_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 466
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_PICNIC_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 467
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_MELON_GINGHAM_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 468
    {SvFgName::NAME_REGENT_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_SKULL_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 469
    {SvFgName::NAME_MOHAWK_WIG, SvFgName::NAME_EMPTY, SvFgName::NAME_SKULL_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 470
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_MINT_GINGHAM_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 471
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_CANDY_GINGHAM_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 472
    {SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY, SvFgName::NAME_LEMON_GINGHAM_SHIRT, SvFgName::NAME_EMPTY,
     SvFgName::NAME_EMPTY, SvFgName::NAME_EMPTY}, // 473
};

// 0x00842C9A
const OutfitTopic s_OutfitTopicsBO[43] = {
    {0, 1, 41}, {1, 2, 41}, {2, 3, 41}, {3, 4, 41}, {4, 5, 41}, {5, 6, 41}, {6, 7, 42}, {7, 8, 43}, {8, 9, 44},
    {9, 11, 45}, {10, 12, 46}, {11, 13, 47}, {12, 13, 47}, {13, 13, 47}, {14, 13, 47}, {15, 13, 47}, {16, 13, 47},
    {17, 14, 48}, {18, 15, 49}, {19, 15, 49}, {20, 15, 49}, {21, 15, 49}, {22, 16, 50}, {23, 16, 50}, {24, 16, 50},
    {25, 23, 54}, {26, 24, 55}, {27, 25, 56}, {28, 26, 56}, {29, 27, 56}, {30, 27, 56}, {31, 28, 56}, {32, 29, 56},
    {33, 30, 56}, {34, 31, 56}, {35, 32, 56}, {36, 33, 57}, {37, 33, 57}, {38, 33, 57}, {39, 33, 57}, {40, 33, 57},
    {41, 34, 58}, {42, 34, 58},
};

// 0x00842D46
const OutfitTopic s_OutfitTopicsHA[63] = {
    {43, 1, 41}, {44, 5, 42}, {45, 6, 43}, {46, 7, 43}, {47, 8, 44}, {48, 9, 45}, {49, 9, 45}, {50, 10, 46},
    {51, 14, 47}, {52, 14, 47}, {53, 15, 48}, {54, 15, 48}, {55, 15, 48}, {56, 15, 48}, {57, 15, 48}, {58, 15, 48},
    {59, 16, 49}, {60, 17, 50}, {61, 18, 51}, {62, 18, 51}, {63, 18, 51}, {64, 18, 51}, {65, 18, 51}, {66, 18, 51},
    {67, 18, 51}, {68, 18, 51}, {69, 18, 51}, {70, 18, 51}, {71, 18, 51}, {72, 18, 51}, {73, 18, 51}, {74, 18, 51},
    {75, 18, 51}, {76, 18, 51}, {77, 19, 52}, {78, 20, 53}, {79, 20, 53}, {80, 25, 58}, {81, 25, 58}, {82, 25, 58},
    {83, 25, 58}, {84, 25, 58}, {85, 25, 58}, {86, 25, 58}, {87, 25, 58}, {88, 28, 59}, {89, 29, 64}, {90, 30, 60},
    {91, 31, 60}, {92, 31, 60}, {93, 31, 60}, {94, 32, 61}, {95, 32, 61}, {96, 32, 61}, {97, 32, 61}, {98, 32, 61},
    {99, 32, 61}, {100, 32, 61}, {101, 32, 61}, {102, 33, 62}, {103, 34, 60}, {104, 35, 63}, {105, 36, 63},
};

// 0x00842E42
const OutfitTopic s_OutfitTopicsKO[135] = {
    {25, 24, 55}, {61, 18, 54}, {62, 18, 54}, {63, 18, 54}, {64, 18, 54}, {65, 18, 54}, {66, 18, 54}, {67, 18, 54},
    {68, 18, 54}, {69, 18, 54}, {70, 18, 54}, {71, 18, 54}, {72, 18, 54}, {73, 18, 54}, {74, 18, 54}, {75, 18, 54},
    {76, 18, 54}, {77, 4, 44}, {106, 1, 41}, {107, 2, 42}, {108, 2, 42}, {109, 3, 43}, {110, 5, 45}, {111, 6, 46},
    {112, 6, 46}, {113, 7, 47}, {114, 10, 49}, {115, 11, 53}, {116, 11, 53}, {117, 11, 53}, {118, 11, 53},
    {119, 11, 53}, {120, 11, 53}, {121, 11, 53}, {122, 11, 53}, {123, 11, 53}, {124, 12, 54}, {125, 12, 54},
    {126, 12, 54}, {127, 12, 54}, {128, 12, 54}, {129, 12, 54}, {130, 12, 54}, {131, 12, 54}, {132, 12, 54},
    {133, 12, 54}, {134, 13, 49}, {135, 13, 49}, {136, 13, 49}, {137, 13, 49}, {138, 14, 49}, {139, 14, 49},
    {140, 14, 49}, {141, 14, 49}, {142, 14, 49}, {143, 14, 49}, {144, 14, 49}, {145, 14, 49}, {146, 14, 49},
    {147, 14, 49}, {148, 14, 49}, {149, 14, 49}, {150, 15, 49}, {151, 15, 49}, {152, 15, 49}, {153, 15, 49},
    {154, 15, 49}, {155, 16, 54}, {156, 16, 54}, {157, 16, 54}, {158, 16, 54}, {159, 16, 54}, {160, 16, 54},
    {161, 16, 54}, {162, 16, 54}, {163, 16, 54}, {164, 16, 54}, {165, 16, 54}, {166, 16, 54}, {167, 16, 54},
    {168, 16, 54}, {169, 16, 54}, {170, 16, 54}, {171, 16, 54}, {172, 16, 54}, {173, 16, 54}, {174, 16, 54},
    {175, 16, 54}, {176, 16, 54}, {177, 16, 54}, {178, 16, 54}, {179, 17, 52}, {180, 17, 52}, {181, 17, 52},
    {182, 17, 52}, {183, 17, 52}, {184, 17, 52}, {185, 17, 52}, {186, 17, 52}, {187, 17, 52}, {188, 18, 54},
    {189, 18, 54}, {190, 18, 54}, {191, 18, 54}, {192, 18, 54}, {193, 18, 54}, {194, 18, 54}, {195, 18, 54},
    {196, 21, 54}, {197, 21, 54}, {198, 21, 54}, {199, 21, 54}, {200, 21, 54}, {201, 21, 54}, {202, 22, 53},
    {203, 22, 53}, {204, 22, 53}, {205, 22, 53}, {206, 22, 53}, {207, 22, 53}, {208, 22, 53}, {209, 23, 53},
    {210, 23, 53}, {211, 23, 53}, {212, 23, 53}, {213, 23, 53}, {214, 23, 56}, {215, 24, 55}, {216, 24, 55},
    {217, 25, 54}, {218, 25, 54}, {219, 26, 53}, {220, 27, 53}, {221, 28, 53}, {222, 29, 53},
};

// 0x0084305E
const OutfitTopic s_OutfitTopicsZK[112] = {
    {53, 22, 78}, {54, 22, 78}, {55, 22, 78}, {56, 23, 79}, {57, 23, 79}, {58, 23, 79}, {103, 55, 93}, {114, 8, 68},
    {204, 55, 93}, {205, 40, 95}, {208, 55, 93}, {209, 55, 93}, {210, 55, 93}, {211, 47, 95}, {215, 46, 91},
    {216, 54, 92}, {223, 1, 66}, {224, 4, 66}, {225, 7, 67}, {226, 9, 69}, {227, 12, 69}, {228, 13, 70},
    {229, 15, 71}, {230, 19, 75}, {231, 20, 76}, {232, 21, 77}, {233, 22, 78}, {234, 22, 78}, {235, 22, 78},
    {236, 23, 79}, {237, 23, 79}, {238, 23, 79}, {239, 24, 80}, {240, 25, 83}, {241, 25, 83}, {242, 25, 83},
    {243, 25, 83}, {244, 25, 83}, {245, 25, 83}, {246, 28, 86}, {247, 28, 86}, {248, 28, 86}, {249, 28, 86},
    {250, 28, 86}, {251, 28, 86}, {252, 28, 86}, {253, 28, 86}, {254, 28, 86}, {255, 28, 86}, {256, 29, 87},
    {257, 29, 87}, {258, 29, 87}, {259, 29, 87}, {260, 29, 87}, {261, 29, 87}, {262, 29, 87}, {263, 29, 87},
    {264, 29, 87}, {265, 30, 88}, {266, 30, 89}, {267, 36, 90}, {268, 36, 90}, {269, 39, 90}, {270, 39, 90},
    {271, 39, 90}, {272, 39, 90}, {273, 63, 91}, {274, 63, 91}, {275, 40, 95}, {276, 40, 95}, {277, 41, 91},
    {278, 41, 91}, {279, 41, 91}, {280, 41, 91}, {281, 41, 91}, {282, 41, 91}, {283, 41, 91}, {284, 41, 91},
    {285, 44, 91}, {286, 44, 91}, {287, 44, 91}, {288, 46, 91}, {289, 46, 91}, {290, 46, 91}, {291, 47, 95},
    {292, 47, 95}, {293, 48, 91}, {294, 51, 91}, {295, 54, 92}, {296, 55, 93}, {297, 55, 93}, {298, 55, 93},
    {299, 56, 93}, {300, 56, 93}, {301, 56, 93}, {302, 56, 93}, {303, 56, 93}, {304, 56, 93}, {305, 56, 93},
    {306, 59, 93}, {307, 59, 93}, {308, 59, 93}, {309, 59, 93}, {310, 59, 93}, {311, 60, 94}, {312, 60, 94},
    {313, 61, 94}, {314, 61, 94}, {315, 61, 94}, {316, 61, 94}, {317, 61, 94}, {318, 62, 94},
};

// 0x0084321E
const OutfitTopic s_OutfitTopicsFU[35] = {
    {30, 13, 51}, {33, 13, 51}, {34, 13, 51}, {127, 4, 43}, {197, 16, 51}, {198, 14, 51}, {215, 30, 65}, {319, 1, 40},
    {320, 2, 41}, {321, 3, 42}, {322, 5, 44}, {323, 6, 45}, {324, 7, 46}, {325, 8, 47}, {326, 12, 51}, {327, 12, 51},
    {328, 12, 51}, {329, 12, 51}, {330, 13, 51}, {331, 14, 51}, {332, 14, 51}, {333, 15, 51}, {334, 17, 52},
    {335, 17, 52}, {336, 18, 53}, {337, 19, 54}, {338, 23, 58}, {339, 23, 58}, {340, 23, 58}, {341, 23, 58},
    {342, 23, 58}, {343, 23, 58}, {344, 24, 59}, {345, 29, 64}, {466, 14, 51},
};

// 0x008432AA
const OutfitTopic s_OutfitTopicsGE[63] = {
    {41, 41, 82}, {42, 41, 82}, {136, 11, 60}, {154, 5, 54}, {157, 15, 64}, {165, 15, 64}, {239, 1, 50},
    {277, 42, 82}, {280, 42, 82}, {307, 37, 78}, {346, 2, 51}, {347, 3, 52}, {348, 4, 53}, {349, 6, 55}, {350, 6, 55},
    {351, 10, 59}, {352, 10, 59}, {353, 10, 59}, {354, 10, 59}, {355, 10, 59}, {356, 10, 59}, {357, 12, 61},
    {358, 12, 61}, {359, 12, 61}, {360, 12, 61}, {361, 13, 62}, {362, 13, 62}, {363, 21, 68}, {364, 21, 68},
    {365, 21, 68}, {366, 21, 68}, {367, 21, 68}, {368, 23, 68}, {369, 23, 68}, {370, 23, 68}, {371, 23, 68},
    {372, 26, 71}, {373, 26, 71}, {374, 26, 71}, {375, 26, 71}, {376, 26, 71}, {377, 27, 71}, {378, 27, 71},
    {379, 27, 71}, {380, 28, 72}, {381, 29, 72}, {382, 30, 72}, {383, 31, 73}, {384, 32, 73}, {385, 34, 77},
    {386, 36, 77}, {387, 40, 82}, {388, 40, 82}, {389, 40, 82}, {390, 42, 82}, {391, 42, 82}, {467, 26, 71},
    {468, 26, 71}, {469, 10, 59}, {470, 10, 59}, {471, 26, 71}, {472, 26, 71}, {473, 26, 71},
};

// 0x008433A6
const OutfitTopic s_OutfitTopicsOT[80] = {
    {25, 47, 99}, {94, 40, 95}, {95, 40, 95}, {96, 40, 95}, {97, 40, 95}, {98, 40, 95}, {99, 40, 95}, {100, 40, 95},
    {101, 40, 95}, {104, 51, 102}, {105, 52, 102}, {143, 19, 78}, {145, 19, 78}, {229, 15, 77}, {239, 28, 83},
    {247, 29, 86}, {248, 29, 86}, {249, 29, 86}, {250, 29, 86}, {251, 29, 86}, {252, 29, 86}, {253, 29, 86},
    {254, 29, 86}, {280, 42, 96}, {281, 42, 96}, {299, 53, 102}, {300, 53, 102}, {301, 56, 102}, {302, 48, 102},
    {303, 53, 102}, {304, 56, 102}, {305, 53, 102}, {345, 43, 97}, {364, 62, 103}, {365, 62, 103}, {366, 62, 103},
    {367, 62, 103}, {380, 59, 103}, {385, 48, 102}, {392, 1, 71}, {393, 4, 72}, {394, 5, 73}, {395, 6, 74},
    {396, 7, 74}, {397, 10, 75}, {398, 11, 76}, {399, 19, 78}, {400, 19, 78}, {401, 22, 79}, {402, 25, 80},
    {403, 25, 80}, {404, 26, 81}, {405, 26, 81}, {406, 26, 81}, {407, 26, 81}, {408, 27, 82}, {409, 30, 87},
    {410, 30, 87}, {411, 30, 87}, {412, 31, 90}, {413, 31, 90}, {414, 34, 91}, {415, 37, 94}, {416, 40, 95},
    {417, 41, 95}, {418, 44, 98}, {419, 44, 98}, {420, 44, 98}, {421, 44, 98}, {422, 44, 98}, {423, 44, 98},
    {424, 52, 102}, {425, 52, 102}, {426, 52, 102}, {427, 52, 102}, {428, 59, 103}, {429, 59, 103}, {430, 59, 103},
    {431, 65, 103}, {432, 65, 103},
};

// 0x008434E6
const OutfitTopic s_OutfitTopicsAN[71] = {
    {104, 21, 51}, {105, 21, 51}, {115, 3, 41}, {119, 1, 41}, {123, 2, 41}, {205, 26, 51}, {206, 26, 51},
    {207, 26, 51}, {208, 26, 51}, {209, 26, 51}, {210, 26, 51}, {211, 26, 51}, {212, 26, 51}, {214, 25, 52},
    {219, 28, 51}, {220, 29, 51}, {221, 30, 51}, {222, 31, 51}, {278, 24, 52}, {289, 25, 52}, {290, 24, 52},
    {295, 24, 52}, {297, 26, 51}, {298, 26, 51}, {301, 22, 51}, {303, 22, 51}, {305, 22, 51}, {307, 26, 51},
    {308, 26, 51}, {310, 25, 51}, {345, 24, 52}, {351, 12, 47}, {353, 12, 47}, {387, 24, 52}, {388, 24, 52},
    {424, 21, 51}, {425, 22, 51}, {426, 22, 51}, {433, 4, 42}, {434, 5, 42}, {435, 6, 43}, {436, 6, 43}, {437, 7, 44},
    {438, 10, 45}, {439, 10, 45}, {440, 10, 45}, {441, 11, 46}, {442, 11, 46}, {443, 11, 46}, {444, 11, 46},
    {445, 11, 46}, {446, 11, 46}, {447, 12, 47}, {448, 13, 48}, {449, 13, 48}, {450, 14, 49}, {451, 14, 49},
    {452, 15, 50}, {453, 15, 50}, {454, 15, 50}, {455, 22, 51}, {456, 22, 51}, {457, 23, 52}, {458, 23, 52},
    {459, 23, 52}, {460, 23, 52}, {461, 24, 52}, {462, 26, 51}, {463, 26, 51}, {464, 27, 51}, {465, 32, 52},
};

// the number of outfit topics by personality
// 0x00842960
const s32 s_OutfitTopicCounts[8] = {43, 63, 135, 112, 35, 63, 80, 71};

} // namespace

// 0x00882170
const char* const AcNpcNml::TalkRcpt::s_PersonalityCodes[8] = {"BO", "HA", "KO", "ZK", "FU", "GE", "OT", "AN"};

// 0x00882190
const char* const AcNpcNml::TalkRcpt::s_PartnerPersonalityCodes[8] = {"Bo", "Ha", "Ko", "Zk", "Fu", "Ge", "Ot", "An"};

// 0x0094E98C
const AcNpcNml::TalkRcpt::OutfitTopic* AcNpcNml::TalkRcpt::s_OutfitTopics[8] = {
    s_OutfitTopicsBO, s_OutfitTopicsHA, s_OutfitTopicsKO, s_OutfitTopicsZK,
    s_OutfitTopicsFU, s_OutfitTopicsGE, s_OutfitTopicsOT, s_OutfitTopicsAN,
};

// 0x00230A50 slot 0x130 | virtual slot, introduced by NpcTalkRecept
void AcNpcNml::TalkRcpt::vf_0x130()
{
    static_cast<AcNpcNml*>(m_pNpc)->Func6321E0(this);
    NpcTalkRecept::vf_0x130();
}

// 0x0031335C
s32 AcNpcNml::TalkRcpt::IndexEvNpcbdayG(script::IWord* word)
{
    return stage::GetNpcHouseIndex(stage::GetCurrent());
}

// 0x00633590 (name is ours)
SvNpc* AcNpcNml::TalkRcpt::GetSvNpc() const
{
    return m_pNpc != NULL ? static_cast<AcNpcNml*>(m_pNpc)->m_pSvNpc : NULL;
}

// 0x006335A4 (name is ours)
SvNpcHomeHistory* AcNpcNml::TalkRcpt::GetHomeHistory() const
{
    if (m_pNpc == NULL) {
        return NULL;
    }
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL) {
        return NULL;
    }
    SvNpc* npc = static_cast<AcNpcNml*>(m_pNpc)->m_pSvNpc;
    if (npc == NULL) {
        return NULL;
    }
    return Func30A1C4(npc, &player->playerInfo);
}

// 0x006335F8 slot 0x11C | virtual slot, introduced by NpcTalkRecept
// 0x006335F0 (thunk)
s32 AcNpcNml::TalkRcpt::OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    if (IFlowRecept::IsFirstCall()) {
        if (node.GetId() == EVENT_MENU_FILTER) {
            const sead::FixedSafeString<32>* name = GetFlowName();
            if (name != NULL) {
                InventoryFilter filter = s_MenuFilterTable.Find(name->getCString());
                if (filter != NULL) {
                    m_MenuFilter = filter;
                }
            }
        } else if (node.GetId() == EVENT_MENU && node.GetKind() == FLOW_NODE_KIND_MENU) {
            u32 menu;
            node.GetParam(&menu);
            if (menu == MENU_POCKETS) {
                SvNpc* npc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
                SvPlayer* player = PlayerGetOwnSvPlayer();
                BsMenuMgr::s_DisabledPocketSlots =
                    Func757270(&GetGardenPlus()->data.npcData.villagers.unk_0x17448, player, npc);
            } else if (menu == MENU_7) {
                m_Work.values[7] = 1;
                m_Work.values[6] = 1;
                GetPhrase()->ClearWord238();
            }
        } else if (node.GetId() == EVENT_VALUE) {
            const sead::FixedSafeString<32>* name = GetFlowName();
            if (name != NULL && (name->include(sead::SafeStringBase<char>("NNPC_Q06_B_Give")) ||
                                 name->include(sead::SafeStringBase<char>("NNPC_Q06_B_Cloth")))) {
                u32 value;
                node.GetParam(&value);
                m_Work.values[0x10] = value;
            }
        }
    }

    s32 result = NpcTalkRecept::OnEvent(flow, node);
    if (result != RESULT_NONE) {
        return result;
    }

    SvNpcHomeHistory* history = GetHomeHistory();
    if (history != NULL) {
        SvNpcHomeHistoryFlags* flags = &history->flags;
        bool isDone = false;
        switch (node.GetId()) {
        case EVENT_HISTORY_ON:
            flags->SetValue(node.GetParam(), true);
            isDone = true;
            break;
        case EVENT_HISTORY_OFF:
            flags->SetValue(node.GetParam(), false);
            isDone = true;
            break;
        case EVENT_HISTORY_12:
            flags->AddValue(12, node.GetParam());
            isDone = true;
            break;
        case EVENT_HISTORY_13:
            flags->AddValue(13, node.GetParam());
            isDone = true;
            break;
        }
        if (node.GetId() == EVENT_45 && m_pNpc != NULL) {
            SvNpc* npc = GetNml(m_pNpc)->m_pSvNpc;
            if (npc != NULL) {
                npc->Func112FB0(node.GetParam(), NULL, 1);
            }
        }
        if (isDone) {
            return RESULT_DONE;
        }
    }

    if (m_pNpc != NULL) {
        NpcNmlRecord* record = GetNml(m_pNpc)->m_pRecord;
        if (record != NULL) {
            u8* bits = &record->bits1E;
            switch (node.GetId()) {
            case EVENT_RECORD_ON:
                Func1AF21C(bits, node.GetParam(), true);
                return RESULT_DONE;
            case EVENT_RECORD_OFF:
                Func1AF21C(bits, node.GetParam(), false);
                return RESULT_DONE;
            case EVENT_RECORD_COUNT: {
                const s32 delta = node.GetParam();
                u32 count = (record->bits1E & 0xF) + delta;
                if (count > RECORD_COUNT_MAX) {
                    count = delta > 0 ? RECORD_COUNT_MAX : 0;
                }
                record->bits1E = (record->bits1E & ~0xF) | (count & 0xF);
                return RESULT_DONE;
            }
            case EVENT_RECORD_VALUE: {
                const s32 delta = node.GetParam();
                u32 value = ((record->bits1F >> 3) & 7) + delta;
                if (value > RECORD_VALUE_MAX) {
                    value = delta > 0 ? RECORD_VALUE_MAX : 0;
                }
                record->bits1F = (record->bits1F & ~0x38) | ((value & 7) << 3);
                return RESULT_DONE;
            }
            }
        }
    }

    if (node.GetId() == EVENT_FLAG_42) {
        m_Flags |= 1;
        return RESULT_DONE;
    }

    const sead::FixedSafeString<32>* name = GetFlowName();
    if (name == NULL) {
        return result;
    }
    EventFunc func = s_EventTable.Find(name->getCString());
    if (func != NULL) {
        result = (this->*func)(flow, node);
    }
    return result;
}

// 0x00633BC4 slot 0x12C | virtual slot, introduced by NpcTalkRecept
// 0x00773DE0 (thunk)
void AcNpcNml::TalkRcpt::OnFlowEnd()
{
    const sead::FixedSafeString<32>* name = GetFlowName();
    if (name == NULL) {
        return;
    }
    FlowEndFunc func = s_FlowEndTable.Find(name->getCString());
    if (func != NULL) {
        (this->*func)();
    }
}

// 0x00633C90 slot 0x120 | virtual slot, introduced by NpcTalkRecept
// 0x00633C88 (thunk)
s32 AcNpcNml::TalkRcpt::OnBranch(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = NpcTalkRecept::OnBranch(index, node);
    if (result != RESULT_NONE) {
        return result;
    }

    AcNpc* npc = m_pNpc;
    SvNpc* svNpc = NULL;
    const SvNpcHomeHistory* history = NULL;
    NpcNmlRecord* record = NULL;
    if (npc != NULL) {
        SvPlayer* player = PlayerGetOwnSvPlayer();
        svNpc = GetNml(npc)->m_pSvNpc;
        history = player != NULL && svNpc != NULL ? Func309D90(svNpc, &player->playerInfo) : NULL;
        record = GetNml(npc)->m_pRecord;
    }
    if (history != NULL) {
        result = history->flags.TestBranch(index, node);
        if (result != RESULT_NONE) {
            return result;
        }
    } else {
        // the defaults of a player without a record
        SvNpcHomeHistoryFlags flags;
        flags.SetDefaults();
        result = flags.TestBranch(index, node);
        if (result != RESULT_NONE) {
            return result;
        }
    }

    if (record != NULL) {
        switch (node.GetId()) {
        case BRANCH_RECORD_BIT: {
            s32 value;
            switch (node.GetParam()) {
            case 0:
                value = record->bits1E & 0xF;
                break;
            case 1:
                value = (record->bits1E >> 4) & 1;
                break;
            case 2:
                value = (record->bits1E >> 5) & 1;
                break;
            case 3:
                value = (record->bits1E >> 6) & 1;
                break;
            case 4:
                value = (record->bits1E >> 7) & 1;
                break;
            case 5:
                value = record->bits1F & 1;
                break;
            case 6:
                value = (record->bits1F >> 1) & 1;
                break;
            case 7:
                value = (record->bits1F >> 2) & 1;
                break;
            case 8:
                value = (record->bits1F >> 3) & 7;
                break;
            case 9:
                value = (record->bits1F >> 6) & 1;
                break;
            default:
                value = RECORD_FIELD_NONE;
                break;
            }
            *index = value == 1 ? 0 : 1;
            return RESULT_DONE;
        }
        case BRANCH_RECORD_COUNT:
            *index = static_cast<u32>(record->bits1E & 0xF) >= node.GetParam() ? 0 : 1;
            return RESULT_DONE;
        case BRANCH_RECORD_VALUE:
            *index = static_cast<u32>((record->bits1F >> 3) & 7) < node.GetParam() ? 1 : 0;
            return RESULT_DONE;
        }
    }

    switch (node.GetId()) {
    case 39:
        switch (node.GetParam()) {
        case 0:
            *index = stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()) ? 1 : 0;
            return RESULT_DONE;
        case 1: {
            const s32 house = stage::GetNpcHouseIndex(stage::GetCurrent());
            *index = house >= 0 && npc != NULL && GetNml(npc)->m_VillagerIndex == house ? 0 : 1;
            return RESULT_DONE;
        }
        }
        break;
    case 60: {
        *index = 1;
        if (svNpc != NULL) {
            item::Kind kind;
            switch (node.GetParam()) {
            case 0:
                kind = item::KIND_SHOVEL;
                break;
            case 1:
                kind = item::KIND_NET;
                break;
            case 2:
                kind = item::KIND_ROD;
                break;
            case 3:
                kind = item::KIND_WATERING_CAN;
                break;
            case 4:
                kind = item::KIND_UMBRELLA;
                break;
            default:
                kind = item::KIND_END;
                break;
            }
            if (svNpc->unk_0x8E6.GetKind() == kind) {
                *index = 0;
            }
        }
        return RESULT_DONE;
    }
    case 61:
        *index = 0;
        if (record != NULL) {
            switch (record->feeling.GetKind()) {
            case 0:
                *index = 0;
                break;
            case 1:
                *index = 1;
                break;
            case 2:
                *index = 2;
                break;
            case 3:
                *index = 3;
                break;
            case 4:
                *index = 4;
                break;
            case 5:
                *index = 5;
                break;
            }
        }
        return RESULT_DONE;
    case 62:
        *index = 1;
        if (npc != NULL && GetNml(npc)->vf_0x17C()) {
            // the branch 96 of NNPC_Approach with the parameter 3
            LMS_FlowNode data;
            data.type = 2;
            data.kind = 0;
            data.param = 3;
            data.value = BRANCH_96;
            libms::FlowNode flowNode(&data);
            libms::FlowNodeBranch branch(flowNode);
            BranchApproach(index, branch);
        }
        return RESULT_DONE;
    case 63:
        *index = 1;
        if (history != NULL && time::SvTimeIsValid(&history->unk_0xD6)) {
            const s32 days = node.GetParam();
            nn::fnd::DateTimeParameters time = time::SvTimeToParameters(&history->unk_0xD6);
            if (time::Func2FD4D8(time::GetCurrentDate(), &time, true) <= days) {
                *index = 0;
            }
        }
        return RESULT_DONE;
    case 65:
        *index = npc != NULL && GetNml(npc)->vf_0x180() ? 0 : 1;
        return RESULT_DONE;
    case 66:
        *index = npc != NULL && GetNml(npc)->vf_0x184() ? 0 : 1;
        return RESULT_DONE;
    case 67:
        if (svNpc != NULL) {
            if (!Func11A7F6(svNpc, netgame::GetDefaultSaveNo(4))) {
                *index = 0;
            } else {
                *index = svNpc->Func11A1E0() ? 0 : 1;
            }
        } else {
            *index = 1;
        }
        return RESULT_DONE;
    case 68:
        *index = record != NULL && (record->bits1E & 0xF) != 0 ? 0 : 1;
        return RESULT_DONE;
    case 69:
        if (m_Flags & 1) {
            m_Flags &= ~1;
            *index = 0;
        } else {
            *index = 1;
        }
        return RESULT_DONE;
    case 70:
        *index =
            npc != NULL && GetNml(npc)->vf_0x190() && stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) ? 0 : 1;
        return RESULT_DONE;
    case 71:
        if (m_Work.values[6] != 0) {
            *index = 0;
        } else if (m_Work.approach.pHistory == NULL) {
            *index = 1;
        } else {
            script::TalkPhrase* phrase = GetPhrase();
            if (phrase == NULL) {
                *index = 1;
            } else {
                Func11B3AC(m_Work.approach.pHistory, &m_Word28C);
                phrase->SetWord2B4(m_Word28C, 0);
                *index = 1;
            }
        }
        return RESULT_DONE;
    case 72: {
        SvPlayer* player = PlayerGetOwnSvPlayer();
        *index = svNpc != NULL && Func11A7AC(svNpc) != NULL && player != NULL &&
                         IsSameTown(player->playerInfo.townData, svNpc->npc.townData1)
                     ? 0
                     : 1;
        return RESULT_DONE;
    }
    case 73:
        *index = svNpc != NULL && svNpc->unk_0x2508 == 1 ? 0 : 1;
        return RESULT_DONE;
    case 74:
        *index = history != NULL && history->unk_0xBC_7 ? 0 : 1;
        return RESULT_DONE;
    case 75:
        *index = 1;
        if (history != NULL && IsSameTown(history->unk_0xC0, GetGardenPlus()->data.townData.townData1)) {
            *index = 0;
        }
        return RESULT_DONE;
    case 76:
        *index = svNpc != NULL && svNpc->Func119900() && svNpc->Func11A1E0() ? 0 : 1;
        return RESULT_DONE;
    case 77:
    case 87:
        *index = svNpc != NULL && Func119FE4(svNpc) ? 0 : 1;
        return RESULT_DONE;
    case 79:
        m_Item284 = SvFgName::s_Empty;
        if (npc != NULL && GetNml(npc)->vf_0x18C() &&
            (m_Item284.IsName(SvFgName::NAME_TARANTULA) || m_Item284.IsName(SvFgName::NAME_SCORPION))) {
            *index = 0;
            if (m_pNpc != NULL) {
                NpcNmlRecord* nmlRecord = GetNml(m_pNpc)->m_pRecord;
                if (nmlRecord != NULL) {
                    nmlRecord->unk_0x1 |= 0x80;
                }
            }
            SetItemWord(&m_Item284, 0);
        } else {
            *index = 1;
        }
        return RESULT_DONE;
    }

    if (result == RESULT_NONE) {
        const sead::FixedSafeString<32>* name = GetFlowName();
        if (name != NULL) {
            BranchFunc func = s_BranchTable.Find(name->getCString());
            if (func != NULL) {
                result = (this->*func)(index, node);
            }
        }
    }
    return result;
}

// 0x00634950
s32 AcNpcNml::TalkRcpt::BranchAi(u32* index, const libms::FlowNodeBranch& node)
{
    switch (node.GetId()) {
    case BRANCH_96:
        if (node.GetParam() == 0) {
            if (Func51D33C() != 0) {
                *index = 0;
                if (m_pNpc != NULL) {
                    SvNpc* npcs = GetGardenPlus()->data.npcData.villagers.npcs;
                    const s32 villager = SvVillagers::FromNpcs(npcs)->Func119244();
                    SetTownVillagerWord(villager == GetNml(m_pNpc)->m_VillagerIndex ? SvVillagers::FromNpcs(npcs)->Func119378() : SvVillagers::FromNpcs(npcs)->Func119244(), 0);
                }
            } else {
                *index = 1;
            }
            return RESULT_DONE;
        }
        break;
    case BRANCH_97:
        if (node.GetParam() == 0) {
            if (event::IsActive(event::EVENT_ID_SUMMER_SOLSTICE)) {
                *index = 1;
            } else if (event::IsActive(event::EVENT_ID_WINTER_SOLSTICE)) {
                *index = 2;
            } else {
                *index = 0;
            }
            return RESULT_DONE;
        }
        break;
    }
    return RESULT_NONE;
}

// 0x00634A80
s32 AcNpcNml::TalkRcpt::BranchRe(u32* index, const libms::FlowNodeBranch& node)
{
    switch (node.GetId()) {
    case BRANCH_96: {
        SvNpc* npc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
        switch (node.GetParam()) {
        case 0:
            *index = 1;
            if (PlayerIsOwnSaveValid() && g_NpcNmlTalkTime.Func76778C() > RE_WAIT_MINUTES) {
                *index = 0;
                g_NpcNmlTalkTime.tick.setNow();
            }
            return RESULT_DONE;
        case 1:
            *index = 1;
            if (Func309C6C(15, time::GetCurrentDate())) {
                SvNpcHomeHistory* history = GetHomeHistory();
                if (history == NULL) {
                    *index = 0;
                } else if (!history->flags.unk_0x7_1) {
                    *index = 0;
                    history->flags.unk_0x7_1 = 1;
                }
            }
            return RESULT_DONE;
        case 2: {
            *index = 1;
            SvPlayer* player = PlayerGetOwnSvPlayer();
            if (Func309C6C(33, time::GetCurrentDate())) {
                SvNpcHomeHistory* history = GetHomeHistory();
                if (history != NULL && !history->flags.unk_0x7_2 && player != NULL &&
                    player->playerAppearance.playerOutfit.GetHat()->IsName(static_cast<SvFgName::ID>(0x284F))) {
                    *index = 0;
                    history->flags.unk_0x7_2 = 1;
                }
            }
            return RESULT_DONE;
        }
        case 3:
            *index = 1;
            if (m_pNpc != NULL && npc != NULL && Func11B260(npc, 0)) {
                *index = 0;
            }
            return RESULT_DONE;
        case 4:
            *index = 1;
            if (BsNpcMgr::s_pInstance != NULL && BsNpcMgr::s_pInstance->m_GuardOwner != NULL &&
                BsNpcMgr::s_pInstance->m_GuardOwner->GetIndex() == PROC_AC_NPC_SP_SECRETARY_P_WORKS) {
                *index = 0;
            }
            return RESULT_DONE;
        case 5:
            *index = 1;
            if (npc != NULL && npc->unk_0x2508 == 5) {
                *index = 0;
            }
            return RESULT_DONE;
        }
        break;
    }
    case BRANCH_99:
        if (node.GetParam() == 0) {
            const s32 state = Func760CCC(m_pNpc, &g_NpcNmlTalkValues.unk_0x20);
            *index = state;
            if (state == 1 || state == 2) {
                m_pTextFilter = IsTextOfReactionValue;
            } else if (state == 0) {
                SvNpcData* npcData = GetGardenData()->GetNpcData();
                SvNpc* npc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
                const s32 villager = Func11954C(npcData->villagers.npcs, npc, PlayerGetOwnSvPlayer());
                if (villager != -1) {
                    svqst::TimeCapsule* capsule = Func5BBD70(&npcData->villagers.unk_0x17448, villager);
                    switch (capsule->unk_0x9) {
                    case 7:
                        g_NpcNmlTalkValues.unk_0x1C = 2;
                        capsule->Func5BAB68();
                        break;
                    case 8:
                        g_NpcNmlTalkValues.unk_0x1C = 3;
                        capsule->Func5BAB68();
                        break;
                    case 4:
                        capsule->Func5BB450();
                        break;
                    }
                }
            }
            return RESULT_DONE;
        }
        break;
    }
    return RESULT_NONE;
}

// 0x00634DB4 slot 0xA0
void AcNpcNml::TalkRcpt::OnBegin(u8 value)
{
    const sead::FixedSafeString<32>* file = GetMessageFile();
    if (!(m_Flags & 4) && file != NULL && (m_Flags & 2)) {
        m_Flags |= 4;
        SvNpc* npc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
        if (npc != NULL && ITalkRecept::GetOwner() != NULL) {
            const s32 message = ITalkRecept::GetOwner()->GetMessageIndex();
            Func51D420(Func2FE510(npc), file, message);
        }
    }
    if (m_Func2C0 != NULL) {
        BeginFunc func = m_Func2C0;
        m_Func2C0 = NULL;
        (this->*func)(value);
    }
}

// 0x00634EA4 slot 0xC8
s32 AcNpcNml::TalkRcpt::GetBranch10_11(const script::Tag* tag)
{
    // the first label if the tag names the race of the villager (VillagerRace), else the second
    u8 villager;
    u16 labels[2];
    tag->GetArgs(&villager, labels, 2);
    u32 index = 0;
    if (m_pNpc != NULL && m_pNpc->m_Info.kind == stage::NpcInfo::KIND_ID &&
        GetVillagerRace(&m_pNpc->m_Info.villager.id) != villager) {
        index = 1;
    }
    return labels[index];
}

// 0x00634F08 slot 0x08
void AcNpcNml::TalkRcpt::GetNumber(script::WordNumDigit* number, s32 digits, u32 index)
{
    const sead::FixedSafeString<32>* name = GetFlowName();
    if (name != NULL) {
        NumberFunc func = s_NumberTable.Find(name->getCString());
        if (func != NULL) {
            (this->*func)(number, digits, index);
            return;
        }
    }
    const sead::FixedSafeString<32>* file = GetMessageFile();
    if (file == NULL) {
        return;
    }
    if (file->include(sead::SafeStringBase<char>("_FreeD_Moving"))) {
        if (index == 0) {
            number->Func312CD4(GetGardenPlus()->data.npcData.villagers.Func119320(), digits, 10, 4);
        }
    } else if (file->include(sead::SafeStringBase<char>("_ApC_Sell"))) {
        SvFgName item(static_cast<SvFgName::ID>(m_Work.item.itemId));
        s32 price = item.GetItemPrice();
        u32 mood = 0;
        if (netgame::GetNetgameType() != netgame::TYPE_DREAM && PlayerGetOwnSvPlayer() != NULL) {
            if (g_Unk954F88 == 0) {
                mood = 1;
            } else if (g_Unk954F88 == 1) {
                mood = 2;
            } else {
                mood = 0;
            }
        }
        if (index < 5) {
            price = static_cast<s32>((s_SellFactors[index][mood] + 1.0f) * static_cast<f32>(price));
        }
        *reinterpret_cast<s32*>(m_Work.values) = price;
        number->Func5E3D70(price, digits);
    } else if (file->include(sead::SafeStringBase<char>("_ApC_Want"))) {
        SvFgName item(static_cast<SvFgName::ID>(m_Work.item.itemId));
        s32 price = item.GetItemPrice() / 4;
        u32 mood = 0;
        if (netgame::GetNetgameType() != netgame::TYPE_DREAM && PlayerGetOwnSvPlayer() != NULL) {
            if (g_Unk954F88 == 0) {
                mood = 1;
            } else if (g_Unk954F88 == 1) {
                mood = 2;
            } else {
                mood = 0;
            }
        }
        if (index < 5) {
            price = static_cast<s32>((s_WantFactors[index][mood] + 1.0f) * static_cast<f32>(price));
        }
        SvPlayer* player = PlayerGetOwnSvPlayer();
        const u32 max = player != NULL ? GetBellsPocketsCanTake(&player->inventory, 1) : WANT_PRICE_MAX;
        if (price < WANT_PRICE_MIN) {
            price = WANT_PRICE_MIN;
        } else if (static_cast<u32>(price) > max) {
            price = max;
        }
        *reinterpret_cast<s32*>(m_Work.values) = price;
        number->Func5E3D70(price, digits);
    } else if (file->include(sead::SafeStringBase<char>("_Re_30days"))) {
        const s32 days = g_NpcNmlTalkValues.unk_0x14;
        if (index == 0) {
            number->Func312CD4(days > DAYS_MONTH_MAX ? MONTHS_MAX : days / DAYS_MONTH, digits, 10, 4);
        } else if (index == 1) {
            number->Func312CD4(days / DAYS_YEAR, digits, 10, 4);
        }
    } else if (file->include(sead::SafeStringBase<char>("_Re_7days"))) {
        if (index == 0) {
            number->Func312CD4(g_NpcNmlTalkValues.unk_0x14 / DAYS_WEEK, digits, 10, 4);
        }
    }
}

// 0x00635400 slot 0x30
void AcNpcNml::TalkRcpt::GetTag5_7(script::IWord* word)
{
    if (m_pSpeaker != this && m_pSpeaker != NULL) {
        m_pSpeaker->GetTag5_7(word);
        return;
    }
    const sead::FixedSafeString<32>* file = GetMessageFile();
    const bool hasName = !BsNameWindow::GetName().IsEmpty();
    if (hasName && file != NULL && file->include(sead::SafeStringBase<char>("_ApB_Habit"))) {
        // the new catchphrase of the name window
        word->Copy(BsNameWindow::GetName());
        if (m_pNpc != NULL) {
            SvNpc* npc = GetNml(m_pNpc)->m_pSvNpc;
            if (npc != NULL) {
                script::WordPtrSv catchphrase(npc->catchphrase, sizeof(npc->catchphrase) / sizeof(char16));
                static_cast<script::IWord&>(catchphrase).Copy(BsNameWindow::GetName());
                npc->unk_0x2517 = 10;
            }
        }
        BsNameWindow::ClearName();
        return;
    }
    if (m_pNpc != NULL && Func51D8A4() == GetNml(m_pNpc)->m_VillagerIndex && stage::GetCurrent() == stage::NAME_VILLAGE) {
        script::StrMgr::s_pInstance->GetString(word, "STR_Itchy", Func2FF638(16));
        return;
    }
    if (GetRegionIndex() == GetGardenData()->townData.region >> 4) {
        SvNpc* npc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
        if (npc != NULL) {
            word->Copy(script::WordCPtrSv(npc->catchphrase, sizeof(npc->catchphrase) / sizeof(char16)));
            return;
        }
    }
    GetVillagerDefaultCatchphrase(&m_pNpc->m_Info.villager.id, word);
}

// 0x0063567C slot 0x3C
void AcNpcNml::TalkRcpt::GetTag5_31(script::IWord* word, u32 index)
{
    if (m_pSpeaker != this && m_pSpeaker != NULL) {
        m_pSpeaker->GetTag5_31(word, index);
        return;
    }
    // the species of the villager
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(GetNpcVillagerId(m_pNpc));
    if (entry != NULL) {
        script::StrMgr::s_pInstance->GetString(word, "STR_Race", entry->race);
    }
}

// 0x0063570C slot 0x4C
void AcNpcNml::TalkRcpt::GetWord2AC(script::IWord* word, u32 index, u32 subIndex)
{
    switch (index) {
    case 0: {
        const sead::FixedSafeString<32>* name = GetFlowName();
        if (name == NULL || !name->include(sead::SafeStringBase<char>("NNPC_Q06_B_Give"))) {
            return;
        }
        u8 value;
        if (subIndex == 0) {
            value = m_Work.values[9];
        } else if (subIndex == 1) {
            value = m_Work.values[8];
        } else {
            return;
        }
        if (value == 0xFF) {
            return;
        }
        for (u32 i = 0; i < Q06B_VALUE_NUM; i++) {
            if (m_Work.values[11 + i] == value) {
                script::StrMgr::s_pInstance->GetString(word, "STR_Select_Talk", i + SELECT_TALK_Q06B);
                return;
            }
        }
        break;
    }
    case 1:
        if (m_pNpc != NULL) {
            SvNpc* npc = GetNml(m_pNpc)->m_pSvNpc;
            if (npc != NULL) {
                const u32 kind = GetMonsterWord(npc);
                if (kind != MONSTER_WORD_NUM) {
                    BitSet32 set;
                    set.Init(MONSTER_WORD_NUM, true);
                    set.Remove(kind);
                    script::StrMgr::s_pInstance->GetString(word, "STR_Common", set.PickRandom() + STR_COMMON_GHOST);
                }
            }
        }
        break;
    case 2:
        if (m_pNpc != NULL) {
            SvNpc* npc = GetNml(m_pNpc)->m_pSvNpc;
            if (npc != NULL) {
                const u32 kind = GetMonsterWord(npc);
                if (kind != MONSTER_WORD_NUM) {
                    script::StrMgr::s_pInstance->GetString(word, "STR_Common", kind + STR_COMMON_GHOST);
                }
            }
        }
        break;
    case 3: {
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player != NULL) {
            const u8 value = player->specialMail.harvestDish;
            script::StrMgr::s_pInstance->GetString(word, "STR_Harvest", (value & 7) * 5 + ((value & 0x38) >> 3));
        }
        break;
    }
    }
}

// 0x00635930 slot 0x104 | virtual slot, introduced by NpcTalkRecept
void AcNpcNml::TalkRcpt::vf_0x104()
{
    // the file or flow the talk starts with
    AcNpc* npc = m_pNpc;
    if (npc == NULL) {
        NpcTalkRecept::vf_0x104();
        return;
    }
    AcNpcNml* nml = GetNml(npc);
    AcNpcNml* partner = nml->m_pPartner;
    if (partner != NULL && m_Partners.m_pEnd != m_Partners.m_pBegin) {
        // a talk of three: "<personality>_3P_<personality of the partner>"
        sead::FixedSafeString<32> file;
        const u32 personality = Func2FE510(nml->m_pSvNpc);
        file.format("%s_3P_%s", s_PersonalityCodes[personality],
                    s_PartnerPersonalityCodes[Func2FE510(partner->m_pSvNpc)]);
        SetFile(file.getCString());
        goto end;
    }
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        // the villagers of a dream town
        if (GetNml(m_pNpc)->vf_0x184()) {
            Func649DCC("BO_Re_Fall");
            goto end;
        }
        NpcNmlRecord* record = nml->m_pRecord;
        if (record != NULL) {
            if ((record->unk_0x3 & 4) != 0) {
                // a random other player of the dream town
                SvPlayerData* players = &GetGardenPlus()->data.players;
                BitSet32 indices;
                indices.Init(4, false);
                for (u32 i = 1; i < 4; i++) {
                    SvPlayer* player = Func302030(players, i);
                    if (player != NULL && player->playerInfo.IsValid()) {
                        indices.Add(i);
                    }
                }
                g_NpcNmlTalkValues.unk_0x4 = 4;
                if (indices.count > 0) {
                    g_NpcNmlTalkValues.unk_0x4 = indices.PickRandom();
                }
                if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
                    Func649DCC("BO_Dream_Field");
                } else {
                    Func649DCC("BO_Dream_Room");
                }
                goto end;
            }
            record->unk_0x3 |= 4;
        }
        // the first talk with the villager of the dream town
        SvPlayer* player = PlayerGetOwnSvPlayer();
        SvGardenPlus* plus = GetGardenPlus();
        const u16 villagerId = npc->m_Info.villager.id;
        SvNpc* townNpc = Func119114(plus->data.npcData.villagers.npcs, villagerId);
        if (player == NULL || townNpc == NULL) {
            Func649DCC("BO_Ai_Dream_First");
        } else if (Func10E35C(villagerId) && Func76EA14(player, villagerId)) {
            Func649DCC("BO_Ai_Dream_Neighbor");
        } else if (Func11A7DC(townNpc, &player->playerInfo)) {
            Func649DCC("BO_Ai_Dream_Acquaintance");
        } else {
            Func649DCC("BO_Ai_Dream_First");
        }
        goto end;
    }
    if (nml->vf_0x17C()) {
        goto talk_seq;
    }

    {
        bool isFlowSet = false;
        SvNpcHomeHistory* history = GetHomeHistory();
        const bool isMarked = history != NULL && history->unk_0xBC_7;
        SvPlayer* player = PlayerGetOwnSvPlayer();
        // Bean Day: the player wears an ogre mask or (PlayerGetHeldTool) beans
        bool isBeanDay = false;
        bool isMask = false;
        if (player != NULL && Func309C6C(event::EVENT_ID_BEAN_DAY, time::GetCurrentDate())) {
            const SvFgName* hat = player->playerAppearance.playerOutfit.GetHat();
            SvFgName redMask(static_cast<SvFgName::ID>(SvFgName::NAME_RED_OGRE_MASK));
            if (Func2FE704(hat, &redMask)) {
                isMask = true;
            } else {
                SvFgName blueMask(static_cast<SvFgName::ID>(SvFgName::NAME_BLUE_OGRE_MASK));
                isMask = Func2FE704(hat, &blueMask);
            }
        }
        if (isMask) {
            isBeanDay = true;
        } else if (Func309C6C(event::EVENT_ID_BEAN_DAY, time::GetCurrentDate())) {
            SvFgName item = PlayerGetHeldTool();
            if (item.IsName(SvFgName::NAME_BEANS)) {
                isBeanDay = true;
            }
        }
        const u8 talkResult = nml->GetTalkResult();
        const bool isOtherResult = talkResult != 18;
        // Christmas Eve (the day of the game)
        bool isXmasEve = false;
        if (player != NULL) {
            nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
            time::Func308EF0(&date);
            isXmasEve = date.month == 12 && date.day == 24 && Func76F030(player);
        }
        if (isOtherResult && (!(isBeanDay || isXmasEve) || talkResult < 2)) {
            goto talk_seq;
        }

        SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
        if (!isOtherResult && !isXmasEve && svNpc != NULL) {
            SvNpc* npcs = GetGardenPlus()->data.npcData.villagers.npcs;
            Bits64 bits = SvVillagers::FromNpcs(npcs)->Func30E90C(svNpc, 2, 1, 0, 0);
            if (Func11B5BC(&bits, 6, 13)) {
                // the time of the request NNPC_Q06_A is over
                SvPlayerUnk8D84* data = Func51D0E8();
                SvTime now(time::GetNow());
                if (data->unk_0x9 == 0) {
                    SvNpcRef* mini = data->GetMini(0);
                    if (mini->villagerId == svNpc->npc.villagerId && IsSameTown(mini->townData1, svNpc->npc.townData1) &&
                        IsSameTown(mini->townData2, svNpc->npc.townData2) && data->Func758858(&now)) {
                        SetFlow("Q06_A_Timeover");
                        goto end;
                    }
                }
            }
            if (IsSickVillager(npcs, svNpc)) {
                if (GetGardenPlus()->data.npcData.villagers.sickness.GetState() == SvNpcSickness::STATE_SICK) {
                    SetFlow("Q11_Sick");
                    goto end;
                }
                if (history != NULL && !history->unk_0xBC_4) {
                    SetFlow("Q11_After");
                    goto end;
                }
            }
            if (m_pNpc != NULL) {
                // the time capsule the villager wants back (not during an event)
                const u8 event = Func3189EC();
                bool isEvent = false;
                switch (event) {
                case event::EVENT_ID_FISHING_TOURNEY:
                case event::EVENT_ID_BUG_OFF:
                    if (event::IsAfterEnd(event, time::GetCurrentDate())) {
                        isEvent = true;
                        break;
                    }
                    // fall through
                case event::EVENT_ID_HALLOWEEN:
                case event::EVENT_ID_TOY_DAY:
                case event::EVENT_ID_HARVEST_FESTIVAL:
                case event::EVENT_ID_COUNTDOWN:
                case event::EVENT_ID_FIREWORKS_SHOW:
                case event::EVENT_ID_FESTIVALE:
                    isEvent = Func309C6C(event, time::GetCurrentDate());
                    break;
                }
                if (!isEvent && FindBirthdayVillager(GetNml(m_pNpc)->m_VillagerIndex) < 0) {
                    s32 index = Func11954C(npcs, svNpc, PlayerGetOwnSvPlayer());
                    if (index != -1) {
                        svqst::TimeCapsule* capsule =
                            Func5BBD70(&GetGardenData()->GetNpcData()->villagers.unk_0x17448, index);
                        g_NpcNmlTalkValues.unk_0x1C = Func5666E4() >= 0.5f;
                        if (capsule->unk_0x9 == 2) {
                            SetFlow("Q03_ReqB");
                            Func6410CC(index, -1);
                            goto end;
                        }
                    }
                }
            }
        }

        if (player == NULL || !player->playerFlags.finishedFirstDay) {
            goto talk_seq;
        }
        bool isTalk = true;
        if (netgame::IsHost() && !player->playerFlags.unk_0x5_2 && svNpc != NULL &&
            Func11A7F6(svNpc, SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO))) {
            isTalk = false;
        }
        if (isOtherResult) {
            if (talkResult >= 2 && isXmasEve) {
                SetFlow("Ev_Xmas");
                isFlowSet = true;
            }
        } else if (isXmasEve) {
            SetFlow("Ev_Xmas");
            isFlowSet = true;
        } else if (isMarked && (Func309C6C(event::EVENT_ID_COUNTDOWN, time::GetCurrentDate()) ||
                                event::IsAfterEnd(event::EVENT_ID_COUNTDOWN, time::GetCurrentDate()))) {
            SetFlow("Ev_Countdown");
            isFlowSet = true;
        } else if (isTalk && isMarked && Func309C6C(event::EVENT_ID_FESTIVALE, time::GetCurrentDate())) {
            SetFlow("Ev_Carnival");
            isFlowSet = true;
        }
        if (Func309C6C(event::EVENT_ID_BEAN_DAY, time::GetCurrentDate())) {
            bool isBeans = false;
            if (isTalk && isMarked && !isOtherResult) {
                SvFgName beans(static_cast<SvFgName::ID>(SvFgName::NAME_BEANS));
                isBeans = Func2FE704(GetNml(npc)->vf_0x164(), &beans);
            }
            if (isBeans || isBeanDay) {
                SetFlow("Ev_Setsubun");
                goto end;
            }
        }
        if (isFlowSet) {
            goto end;
        }
    }
talk_seq:
    SetFlow("Talk_Seq");
    m_Func2C8 = &TalkRcpt::Func64632C;
end:
    UpdateName();
}

// 0x0063644C
void AcNpcNml::TalkRcpt::Func63644C()
{
    m_pMail = NULL;
    u32* work = reinterpret_cast<u32*>(m_Work.values);
    for (u32 i = 0; i < sizeof(m_Work) / sizeof(u32); i++) {
        work[i] = 0;
    }
    m_Item284 = SvFgName::s_Empty;
    m_Item288 = SvFgName::s_Empty;
    static_cast<script::IWord&>(m_Word28C).Clear();
    m_Func2B8 = NULL;
    m_Func2C0 = NULL;
    m_Func2C8 = NULL;
    m_Unknown2D0 = 11;
    m_Flags = 0;
    m_Unknown2D2 = 0;
    g_NpcNmlRoomValues.unk_0x0 = 3;
    g_NpcNmlRoomValues.unk_0x4 = -1;
    g_NpcNmlRoomValues.unk_0x8 = 0;
    if (m_pNpc != NULL) {
        GetNml(m_pNpc)->m_Feeling.EndSleep();
    }
    BsNameWindow::ClearName();
}

// takes a pending callback out of its member: the member is cleared before the callback runs (it may set a new one)
template <typename F>
inline F TakeFunc(F& func)
{
    const F taken = func;
    func = NULL;
    return taken;
}

// 0x00636518 slot 0xA4
void AcNpcNml::TalkRcpt::OnPageEnd(u8 value)
{
    NpcTalkRecept::OnPageEnd(value);
    if (m_Func2C8 != NULL) {
        Func func = TakeFunc(m_Func2C8);
        (this->*func)(value);
    }
}

// 0x00636584 slot 0x100 | virtual slot, introduced by NpcTalkRecept
void AcNpcNml::TalkRcpt::vf_0x100()
{
    AcNpcNml* npc = GetNml(m_pNpc);
    npc->m_Feeling.ApplyRecordAnims(npc, false);
    ClearFlags(m_Flags, 1);
    m_Func2B8 = NULL;
    m_Func2C0 = NULL;
    m_Func2C8 = NULL;
}

// 0x006365DC
void AcNpcNml::TalkRcpt::Func6365DC()
{
    if (m_Work.item.state == 1) {
        // the chosen shirt is put on
        SvFgName shirt(static_cast<SvFgName::ID>(m_Work.item.itemId));
        if (shirt.Func30F704()) {
            shirt.Func304EA0(1, GetNml(m_pNpc)->m_VillagerIndex, 0);
        }
        m_ItemCtrl.m_Item = shirt;
        m_ItemCtrl.m_Wrap = 0;
        if (m_pNpc != NULL) {
            SvNpc* npc = GetNml(m_pNpc)->m_pSvNpc;
            if (npc != NULL) {
                if (m_Work.item.pItem != NULL) {
                    npc->shirt = shirt;
                }
                m_pNpc->m_Action.m_pPendingTops = m_Work.item.pItem;
            }
        }
    } else if (m_Work.item.state == 0) {
        // a new shirt is chosen
        SvFgNameSet set;
        set.AddOfKind(item::KIND_TOPS, item::GROUP_CLOTHES, false);
        set.KeepClothesSex(item::CLOTHES_SEX_ANY);
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player != NULL && !player->playerAppearance.playerOutfit.GetTopWear()->IsEmpty()) {
            set.RemoveFgName(player->playerAppearance.playerOutfit.GetTopWear());
        }
        SvNpc* npc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
        if (npc != NULL) {
            const SvFgName* pending = m_pNpc->m_Action.m_pPendingTops;
            if (pending != NULL) {
                m_Work.item.pItem = pending;
                m_Work.item.itemId = pending->GetFgNameId();
            } else {
                m_Work.item.pItem = NULL;
                NpcTopsBank* bank = GetNml(m_pNpc)->vf_0xFC()->GetTopsBank();
                const SvFgName* tops = bank != NULL ? &bank->m_Keywords[bank->GetCurrentSlot()] : &SvFgName::s_Empty;
                m_Work.item.itemId = tops->GetFgNameId();
            }
            SvFgName shirt(npc->shirt);
            set.RemoveFgName(&shirt);
        }
        SvFgName picked = set.PickFgName();
        m_Work.item.newItemId = picked.GetFgNameId();
        m_ItemCtrl.m_Item = picked;
        m_ItemCtrl.m_Wrap = 0;
        if (npc != NULL) {
            npc->shirt = picked;
            m_pNpc->m_Action.m_pPendingTops = &npc->shirt;
        }
    }
}

// 0x00636828 slot 0x9C
void AcNpcNml::TalkRcpt::OnMessageStart(script::TalkLabel* message)
{
    const sead::FixedSafeString<32>* name = GetFlowName();
    Func640CCC();
    if (name != NULL) {
        MessageFunc func = s_FlowMessageTable.Find(name->getCString());
        if (func != NULL) {
            (this->*func)(message);
            NpcTalkRecept::OnMessageStart(message);
            return;
        }
    }
    const sead::FixedSafeString<32>* file = GetTalkMessageFile();
    if (file->getLength() > 3) {
        if (m_Flags & 2) {
            SvNpc* npc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
            g_NpcNmlMessage.file.copy(*file);
            g_NpcNmlMessage.personality = npc != NULL ? Func2FE510(npc) : 0;
            const char* suffix = file->getLength() >= 2 ? file->getCString() + 2 : "";
            MessageFunc func = s_ApproachMessageTable.Find(suffix);
            if (func != NULL) {
                (this->*func)(message);
            } else {
                m_pTextCallback = SelectTextNotLastTopic;
            }
        } else {
            const char* suffix = file->getLength() >= 2 ? file->getCString() + 2 : "";
            MessageFunc func = s_MessageTable.Find(suffix);
            if (func != NULL) {
                (this->*func)(message);
            }
        }
    }
    NpcTalkRecept::OnMessageStart(message);
    m_Flags &= ~4;
}

// 0x00636C88 slot 0x48
void AcNpcNml::TalkRcpt::GetTag5_32(script::IWord* word, u32 index)
{
    SvPlayer* player = PlayerGetOwnSvPlayer();
    switch (index) {
    case 1: {
        if (player == NULL) {
            break;
        }
        // the kind of the petition of the player (else the personality of the villager) and the town
        script::WordRes res;
        SvPlayerUnk8E08* data = &player->unk_0x8E08;
        u32 kind = 0;
        s32 number = 0;
        SvTownId town;
        if (data->Func309DC8() && data->unk_0x9 < 3) {
            kind = Func75817C(data);
            number = data->unk_0xB4;
            town.AssignTownId(&data->asker.town);
        } else {
            if (m_pNpc != NULL) {
                SvNpc* npc = GetNml(m_pNpc)->m_pSvNpc;
                if (npc != NULL) {
                    kind = Func2FE510(npc);
                    number = Func51DE28();
                }
            }
            town.AssignTownId(&GetGardenPlus()->data.townData.townData1);
        }
        SetTownWord(&town, 0);
        if (kind >= 8) {
            kind = 0;
        }
        script::StrMgr::s_pInstance->Find(&res, g_NpcNmlSignatureFiles[kind], number);
        word->Copy(res);
        break;
    }
    case 2:
        if (m_pNpc != NULL) {
            SvNpc* npc = GetNml(m_pNpc)->m_pSvNpc;
            if (npc != NULL) {
                script::WordRes res;
                script::StrMgr::s_pInstance->Find(&res, "STR_Color", Func769828(&npc->unk_0x8EA) - 1);
                word->Copy(res);
            }
        }
        break;
    case 11:
        if (player != NULL) {
            // the birthday wish of the player
            if (!script::WordCPtrSv(player->bDayWish, 33).IsEmpty()) {
                word->Copy(script::WordCPtrSv(player->bDayWish, 33));
            }
        }
        break;
    }
}

// 0x00636EB4
s32 AcNpcNml::TalkRcpt::EventQ01Req(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = RESULT_NONE;
    if (node.GetId() != EVENT_MESSAGE) {
        return result;
    }
    u16 low;
    u16 high;
    node.GetParams(&low, &high);
    if (low != 0) {
        return result;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL || m_pNpc == NULL) {
        return result;
    }
    SvNpc* npc = GetNml(m_pNpc)->m_pSvNpc;
    if (npc == NULL) {
        return result;
    }
    // the request is kept for the player
    const s32 villager = GetGardenPlus()->data.npcData.villagers.Func118CB4(&npc->npc);
    player->unk_0x8D4C.Func5BDB70(m_Work.request.kind, m_Work.request.value, villager);
    return RESULT_DONE;
}

// 0x00636F58
s32 AcNpcNml::TalkRcpt::EventQ02Req(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = RESULT_NONE;
    if (node.GetId() != EVENT_MESSAGE) {
        return result;
    }
    u16 low;
    u16 high;
    node.GetParams(&low, &high);
    if (low != 0) {
        return result;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL || m_pNpc == NULL) {
        return result;
    }
    SvNpc* npc = GetNml(m_pNpc)->m_pSvNpc;
    if (npc == NULL) {
        return result;
    }
    const s32 villager = GetGardenPlus()->data.npcData.villagers.Func118CB4(&npc->npc);
    player->unk_0x8D5C.Func5BDDB8(m_Work.request.kind, SvFgName(static_cast<SvFgName::ID>(m_Work.q02.itemId)), villager);
    npc->Func112FB0(1, NULL, 1);
    return RESULT_DONE;
}

// 0x0063702C
s32 AcNpcNml::TalkRcpt::EventQ06AReq(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = RESULT_NONE;
    if (node.GetId() != EVENT_MESSAGE) {
        return result;
    }
    u16 low;
    u16 high;
    node.GetParams(&low, &high);
    if (low == 0) {
        script::TalkSystem* owner = ITalkRecept::GetOwner();
        result = RESULT_WAIT;
        if (owner == NULL) {
            return result;
        }
        switch (GetEventState()) {
        case 0: {
            // two choices "STR_Select_Talk" 45/48 + random 3
            owner->StartChoice();
            script::ChoiceItemData first("STR_Select_Talk", GetRandom(3) + 45, 0, 0, 0, 0);
            owner->SetChoiceItem(0, &first);
            script::ChoiceItemData second("STR_Select_Talk", GetRandom(3) + 48, 0, 0, 1, 0);
            owner->SetChoiceItem(1, &second);
            owner->SetChoiceNum(2, 1);
            SetEventState(1);
            break;
        }
        case 1:
            if (owner->IsChoiceEnded()) {
                result = RESULT_DONE;
            }
            break;
        }
    } else if (low == 1) {
        result = RESULT_DONE;
    }
    return result;
}

// 0x006371B0
s32 AcNpcNml::TalkRcpt::EventQ12Con(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = RESULT_NONE;
    if (node.GetId() != EVENT_MESSAGE) {
        return result;
    }
    result = RESULT_WAIT;
    u16 low;
    u16 high;
    node.GetParams(&low, &high);
    if (low != 0) {
        return result;
    }
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL) {
        return result;
    }
    const u8 kind = player->unk_0x8E08.unk_0x8;
    if (static_cast<u32>(kind - 23) > 9) {
        return result;
    }
    script::FlowSystem* owner = IFlowRecept::GetOwner();
    if (owner == NULL) {
        return result;
    }
    script::FlowSeq* seq = owner->GetCurrent();
    if (seq == NULL) {
        return result;
    }
    sead::FixedSafeString<32> file;
    file.format("BO_Q12_Con");
    return seq->StartMessage(file, kind - 12);
}

// 0x00637280
s32 AcNpcNml::TalkRcpt::EventQ12Req(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = RESULT_NONE;
    if (node.GetId() != EVENT_MESSAGE) {
        return result;
    }
    result = RESULT_WAIT;
    u16 low;
    u16 high;
    node.GetParams(&low, &high);
    if (low != 0) {
        return result;
    }
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL) {
        return result;
    }
    const u8 kind = player->unk_0x8E08.unk_0x8;
    if (static_cast<u32>(kind - 23) > 9) {
        return result;
    }
    script::FlowSystem* owner = IFlowRecept::GetOwner();
    if (owner == NULL) {
        return result;
    }
    script::FlowSeq* seq = owner->GetCurrent();
    if (seq == NULL) {
        return result;
    }
    sead::FixedSafeString<32> file;
    file.format("BO_Q12_Req");
    return seq->StartMessage(file, kind - 2);
}

// 0x00637350
void AcNpcNml::TalkRcpt::Func637350(u32 kind, u8* topic)
{
    if (kind >= 4) {
        return;
    }
    m_Work.approachC.itemId = SvFgName::NAME_EMPTY;
    m_Work.approachC.unk_0x6 = 0xFF;
    m_Work.approachC.unk_0x7 = 0xFF;
    SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
    SvPlayer* player = PlayerGetOwnSvPlayer();
    u8 result = TOPIC_NONE;
    if (player == NULL || svNpc == NULL) {
        return;
    }
    const SvNpcHomeHistory* history = Func309D90(svNpc, &player->playerInfo);
    if (history == NULL) {
        return;
    }
    if (kind == 0) {
        // a present: one of the items of the villager that the history allows, else a random item of some groups
        result = TOPIC_AP_C_PRESENT;
        SvFgNameSet set;
        bool isFound = false;
        if (svNpc->Func11A1B8() > 0) {
            for (s32 i = 0; i < 4; i++) {
                SvFgName* item = svNpc->Func119910(i);
                if (item != NULL && !item->IsEmpty() && !item->Func3107F4()) {
                    set.Func302F80(item);
                }
            }
            isFound = RemoveHistoryItems(&set, history);
        }
        if (!isFound) {
            set.Clear();
            set.AddOfKind(item::KIND_TOPS, item::GROUP_CLOTHES, true, false);
            set.AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_BY_SHARE, true, false);
            set.AddOfKind(item::KIND_CARPET, SvFgNameSet::PICK_BY_SHARE, true, false);
            set.AddOfKind(item::KIND_DUMMY_WALL, SvFgNameSet::PICK_BY_SHARE, true, false);
            RemoveHistoryItems(&set, history);
        }
        SvFgName item = set.PickFgName();
        SetItemWord(&item, 0);
        m_ItemCtrl.m_Item = item;
        m_ItemCtrl.m_Wrap = 0;
        m_Work.approachC.itemId = item.GetFgNameId();
    } else if (kind == 1) {
        result = TOPIC_AP_C_SELL;
    } else if (kind == 2) {
        // a trade: the item of the villager and the item it wants for it
        result = TOPIC_AP_C_TRADE;
        SvFgName item = PickApproachCItem(svNpc, history, true, &SvFgName::s_Empty, &m_Work.approachC.unk_0x7);
        SetItemWord(&item, 0);
        SvFgName wanted = PickApproachCItem(svNpc, history, false, &item, NULL);
        m_Work.approachC.itemId = wanted.GetFgNameId();
        SetItemWord(&wanted, 1);
        m_ItemCtrl.m_Item = item;
        m_ItemCtrl.m_Wrap = 0;
        m_ItemCtrl.m_NextItem = wanted;
        m_ItemCtrl.m_NextWrap = 0;
    } else if (kind == 3) {
        result = TOPIC_AP_C_WANT;
        SvFgName item = PickApproachCItem(svNpc, history, true, &SvFgName::s_Empty, &m_Work.approachC.unk_0x7);
        m_Work.approachC.itemId = item.GetFgNameId();
        SetItemWord(&item, 0);
        m_ItemCtrl.m_Item = item;
        m_ItemCtrl.m_Wrap = 0;
    }
    if (topic != NULL) {
        *topic = result;
    }
}

// 0x0063767C
void AcNpcNml::TalkRcpt::Func63767C()
{
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL || !player->playerFlags.hasBeeSting) {
        return;
    }
    NpcNmlRecord* record = GetNml(m_pNpc)->m_pRecord;
    if (record != NULL) {
        record->bits1E |= 0x10;
    }
}

// 0x006376C8
void AcNpcNml::TalkRcpt::Func6376C8(s32* count)
{
    script::ChoiceItemData item("STR_Select_Talk", GetRandom(3) + 26, 0, 0, 8, 0);
    ITalkRecept::GetOwner()->SetChoiceItem((*count)++, &item);
}

// 0x00637738 slot 0x34
void AcNpcNml::TalkRcpt::GetWord238(script::IWord* word)
{
    if (m_pSpeaker != this && m_pSpeaker != NULL) {
        m_pSpeaker->GetWord238(word);
        return;
    }
    // in the nickname flow the name typed in the name window becomes the nickname (once)
    const sead::FixedSafeString<32>* name = GetFlowName();
    if (name != NULL && name->include(sead::SafeStringBase<char>("NNPC_ApB_Nickname")) && m_Work.values[7] != 0) {
        m_Word28C.Copy(BsNameWindow::GetName());
        m_Work.values[7] = 0;
    }
    if (!m_Word28C.IsEmpty() && m_Work.values[6] != 0) {
        // the new nickname; its gender is that of the player
        word->Copy(m_Word28C);
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL) {
            word->GetInfo()->color = (player->playerInfo.playerData.gender & 1) ? 2 : 1;
        }
        return;
    }
    // the nickname the villager gave the player, else the name of the player
    AcNpcNml* npc = GetNml(m_pNpc);
    SvPlayer* player = SvGetCurrentPlayer();
    if (npc == NULL || player == NULL || !player->playerInfo.IsValid()) {
        return;
    }
    if (npc->m_pSvNpc != NULL) {
        const SvNpcHomeHistory* history = Func309D90(npc->m_pSvNpc, &player->playerInfo);
        if (history != NULL && (history->flags.unk_0x0_7 || history->flags.unk_0x4_7)) {
            Func11B3AC(history, word);
            return;
        }
    }
    script::WordFix<9> playerName;
    MakePlayerName(&playerName, player->playerInfo.playerData.playerName, player->playerInfo.playerData.gender & 1);
    word->Copy(playerName);
}

// 0x00637958
bool AcNpcNml::TalkRcpt::Func637958()
{
    // the hook of the talk: when the window is closed the villager looks at the player and turns to it, then the talk
    // goes on (true)
    script::TalkSystem* owner = ITalkRecept::GetOwner();
    if (owner == NULL) {
        return false;
    }
    switch (GetEventState()) {
    case 0:
        if (owner->IsClosed()) {
            NextEventState();
            AcNpc* npc = m_pNpc;
            npc->m_HeadCtrl.m_Unknown8C = 0;
            npc->m_HeadCtrl.LookAtMyPlayer(1);
        }
        return false;
    case 1: {
        AcNpcNml* npc = GetNml(m_pNpc);
        if (npc->m_Action.m_State == 4) {
            if (!npc->m_Action.m_IsInterruptible) {
                return false;
            }
        } else if (!npc->vf_0x190()) {
            s16 angle = npc->GetAngleToPlayer(netgame::PLAYER_NO_MY_NO).value;
            npc->m_Action.RequestState4(0, &angle, &g_Unknown9547E2, 0, g_Unknown8816A4);
            return false;
        }
        owner->Continue();
        if (!npc->vf_0x190()) {
            npc->OffFlag(AcNpc::FLAG_UNKNOWN_5);
        }
        return true;
    }
    default:
        return false;
    }
}

// 0x00637AA4
s32 AcNpcNml::TalkRcpt::BranchEvXmas(u32* index, const libms::FlowNodeBranch& node)
{
    // NNPC_Ev_Xmas (Toy Day): the bits of the villager (by its index i in the town) in specialMail.unk_0x34 of the player:
    // i the present is given, i + 10 it was the wanted one, i + 20 (set by the parameter 0)
    s32 result = script::IFlowRecept::RESULT_NONE;
    if (node.GetId() != BRANCH_96) {
        return result;
    }
    switch (node.GetParam()) {
    case 0: {
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL && Func76F030(player)) {
            *index = 0;
            if (m_pNpc != NULL) {
                player->specialMail.unk_0x34 |= 1 << (GetNml(m_pNpc)->m_VillagerIndex + 20);
            }
        } else {
            *index = 1;
        }
        result = script::IFlowRecept::RESULT_DONE;
        break;
    }
    case 1:
        *index = !Func309C6C(4, time::GetCurrentDate());
        result = script::IFlowRecept::RESULT_DONE;
        break;
    case 2: {
        *index = 1;
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL && m_pNpc != NULL &&
            (player->specialMail.unk_0x34 & (1 << GetNml(m_pNpc)->m_VillagerIndex)) != 0) {
            *index = 0;
        }
        result = script::IFlowRecept::RESULT_DONE;
        break;
    }
    case 3: {
        SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
        *index = svNpc != NULL && svNpc->Func309B70(0) ? 0 : 1;
        result = script::IFlowRecept::RESULT_DONE;
        break;
    }
    case 4: {
        SvPlayer* player = PlayerGetOwnSvPlayer();
        *index = player != NULL && Func76EFB0(player) ? 0 : 1;
        result = script::IFlowRecept::RESULT_DONE;
        break;
    }
    case 5: {
        *index = 1;
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player != NULL && m_pNpc != NULL &&
            (player->specialMail.unk_0x34 & (1 << (GetNml(m_pNpc)->m_VillagerIndex + 10))) != 0) {
            *index = 0;
        }
        result = script::IFlowRecept::RESULT_DONE;
        break;
    }
    case 6: {
        *index = 1;
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player != NULL && m_pNpc != NULL &&
            (player->specialMail.unk_0x34 & (1 << (GetNml(m_pNpc)->m_VillagerIndex + 20))) != 0) {
            *index = 0;
        }
        result = script::IFlowRecept::RESULT_DONE;
        break;
    }
    case 7: {
        // the player carries the Santa bag
        *index = 1;
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player != NULL && player->playerAppearance.playerOutfit.GetHeldItem()->IsName(SvFgName::NAME_SANTA_BAG)) {
            *index = 0;
        }
        result = script::IFlowRecept::RESULT_DONE;
        break;
    }
    case 9: {
        // the present of the Santa bag is given (0: it is the one the villager wanted)
        *index = 1;
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL && m_pNpc != NULL) {
            const s32 villager = GetNml(m_pNpc)->m_VillagerIndex;
            player->specialMail.unk_0x34 |= 1 << villager;
            GetCensus()->AddGivenToyDayPresents(1);
            u8 value = villager;
            Func7D245C(4, &value);
            SvFgName* bag = player->santaBagInv;
            SvFgName present(*SvGetSelectedSantaBagItem(bag));
            SetItemWord(&present, 0);
            SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
            if (svNpc != NULL && Func2FE704(&svNpc->unk_0x8EA, &present)) {
                *index = 0;
                player->specialMail.unk_0x34 |= 1 << (villager + 10);
            }
            SvRemoveSantaBagItem(bag);
        }
        result = script::IFlowRecept::RESULT_DONE;
        break;
    }
    }
    return result;
}

// 0x00637DFC
s32 AcNpcNml::TalkRcpt::BranchQ01Req(u32* index, const libms::FlowNodeBranch& node)
{
    // NNPC_Q01: the villager asks for an item of one of three groups (weights 40/20/40 of the groups that have items)
    s32 result = script::IFlowRecept::RESULT_NONE;
    switch (node.GetId()) {
    case BRANCH_97: {
        const u32 param = node.GetParam();
        if (param != 0 && param != 1) {
            break;
        }
        SvFgNameSet set;
        bool hasA;
        bool hasB;
        bool hasC;
        if (param != 0) {
            set.AddCreaturesOfToday(item::KIND_FISH);
            hasA = set.KeepPriceBelow(Q01_PRICE);
            set.Clear();
            set.AddCreaturesOfToday(item::KIND_FISH);
            hasB = set.KeepPriceAtLeast(Q01_PRICE);
            set.Clear();
            set.AddFishOfToday(0);
            hasC = set.AddFishOfToday(1);
        } else {
            set.AddCreaturesOfToday(item::KIND_INSECT);
            hasA = set.KeepPriceBelow(Q01_PRICE);
            set.Clear();
            set.AddCreaturesOfToday(item::KIND_INSECT);
            hasB = set.KeepPriceAtLeast(Q01_PRICE);
            set.Clear();
            set.AddInsectsOfToday(0);
            set.AddInsectsOfToday(1);
            set.AddInsectsOfToday(2);
            set.AddInsectsOfToday(3);
            {
                const SvFgName shell(SvFgName::NAME_CICADA_SHELL);
                set.RemoveFgName(&shell);
            }
            hasC = set.AddInsectsOfToday(4);
        }
        const s32 weightA = hasA ? 40 : 0;
        const s32 weightB = hasB ? 20 : 0;
        const s32 weightC = hasC ? 40 : 0;
        s32 random = Func2FF638(weightA + weightB + weightC);
        if (random < weightA) {
            *index = 0;
        } else {
            random -= weightA;
            if (random < weightB) {
                *index = 1;
            } else if (random - weightB < weightC) {
                *index = 2;
            }
        }
        m_Work.request.kind = *index;
        if (param != 0) {
            m_Work.request.kind = *index + 3;
        }
        set.Clear();
        switch (*index) {
        case 0: {
            if (param != 0) {
                set.AddCreaturesOfToday(item::KIND_FISH);
            } else {
                set.AddCreaturesOfToday(item::KIND_INSECT);
                {
                const SvFgName shell(SvFgName::NAME_CICADA_SHELL);
                set.RemoveFgName(&shell);
            }
            }
            set.KeepPriceBelow(Q01_PRICE);
            const SvFgName item = set.PickFgName();
            m_Work.request.value = item.GetFgNameId();
            break;
        }
        case 1: {
            if (param != 0) {
                set.AddCreaturesOfToday(item::KIND_FISH);
            } else {
                set.AddCreaturesOfToday(item::KIND_INSECT);
                {
                const SvFgName shell(SvFgName::NAME_CICADA_SHELL);
                set.RemoveFgName(&shell);
            }
            }
            set.KeepPriceAtLeast(Q01_PRICE);
            const SvFgName item = set.PickFgName();
            m_Work.request.value = item.GetFgNameId();
            break;
        }
        case 2:
            if (param != 0) {
                set.AddFishOfToday(0);
                set.AddFishOfToday(1);
                const SvFgName item = set.PickFgName();
                m_Work.request.value = Func76A30C(&item);
            } else {
                set.AddInsectsOfToday(0);
                set.AddInsectsOfToday(1);
                set.AddInsectsOfToday(2);
                set.AddInsectsOfToday(3);
                set.AddInsectsOfToday(4);
                {
                const SvFgName shell(SvFgName::NAME_CICADA_SHELL);
                set.RemoveFgName(&shell);
            }
                const SvFgName item = set.PickFgName();
                m_Work.request.value = Func76ABE0(&item);
            }
            break;
        }
        if (*index == 0 || *index == 1) {
            const SvFgName item(static_cast<SvFgName::ID>(static_cast<u16>(m_Work.request.value)));
            SetItemWord(&item, 0);
        }
        result = script::IFlowRecept::RESULT_DONE;
        break;
    }
    case BRANCH_99:
        if (node.GetParam() == 0) {
            // a random one of the five groups of SvFgNameSet::AddInsectsOfToday that have items
            SvFgNameSet set;
            BitSet32 groups;
            groups.Init(5, false);
            for (u32 i = 0; i < 5; i++) {
                if (set.AddInsectsOfToday(i)) {
                    groups.Add(i);
                }
                if (i < 4) {
                    set.Clear();
                }
            }
            *index = groups.PickRandom();
            m_Work.request.value = *index;
            result = script::IFlowRecept::RESULT_DONE;
        }
        break;
    case BRANCH_96:
        switch (node.GetParam()) {
        case 0: {
            // a random one of the two groups of SvFgNameSet::AddFishOfToday that have items
            SvFgNameSet set;
            BitSet32 groups;
            groups.Init(2, false);
            if (set.AddFishOfToday(0)) {
                groups.Add(0);
            }
            set.Clear();
            if (set.AddFishOfToday(1)) {
                groups.Add(1);
            }
            *index = groups.PickRandom();
            m_Work.request.value = *index;
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 1:
            *index = Func2FF638(2);
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        break;
    }
    return result;
}

// 0x00638448
s32 AcNpcNml::TalkRcpt::BranchQ02Req(u32* index, const libms::FlowNodeBranch& node)
{
    // NNPC_Q02: the villager wants an item; the kinds 1 and 2 are fruits of the bits of Func114AF8 (kind 1) or of
    // the other fruits (kind 2)
    s32 result = script::IFlowRecept::RESULT_NONE;
    switch (node.GetId()) {
    case BRANCH_96:
        switch (node.GetParam()) {
        case 0: {
            // 0: one of the player flags unk_0xC_6 / unk_0xC_7 is set (meaning open), else 1
            SvPlayer* player = PlayerGetOwnSvPlayer();
            *index = player != NULL && (player->playerFlags.unk_0xC_6 || player->playerFlags.unk_0xC_7) ? 0 : 1;
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 1: {
            u8 fruits = 0;
            Func114AF8(&fruits);
            BitSet32 kinds;
            kinds.Init(4, false);
            kinds.Add(0);
            if (fruits != 0) {
                kinds.Add(1);
            }
            const s32 kind = kinds.PickRandom();
            *index = kind;
            if (kind == 1) {
                SetupQ02Item(1, &fruits);
            } else {
                SetupQ02Item(0, NULL);
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 2:
            *index = Func2FF638(2);
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        break;
    case BRANCH_97:
        if (node.GetParam() == 0) {
            u8 fruits = 0;
            Func114AF8(&fruits);
            u8 others = Q02_FRUIT_ALL & ~fruits;
            BitSet32 kinds;
            kinds.Init(4, false);
            kinds.Add(0);
            if (fruits != 0) {
                kinds.Add(1);
            }
            if (others != 0) {
                kinds.Add(2);
            }
            const s32 kind = kinds.PickRandom();
            *index = kind;
            if (kind == 1) {
                SetupQ02Item(1, &fruits);
            } else if (kind == 2) {
                SetupQ02Item(2, &others);
            } else {
                SetupQ02Item(0, NULL);
            }
            result = script::IFlowRecept::RESULT_DONE;
        }
        break;
    case BRANCH_98:
        if (node.GetParam() == 0) {
            u8 fruits = 0;
            Func114AF8(&fruits);
            u8 others = Q02_FRUIT_ALL & ~fruits;
            BitSet32 kinds;
            kinds.Init(4, false);
            kinds.Add(0);
            kinds.Add(3);
            if (fruits != 0) {
                kinds.Add(1);
            }
            if (others != 0) {
                kinds.Add(2);
            }
            const s32 kind = kinds.PickRandom();
            *index = kind;
            switch (kind) {
            case 0:
                SetupQ02Item(0, NULL);
                break;
            case 1:
                SetupQ02Item(1, &fruits);
                break;
            case 2:
                SetupQ02Item(2, &others);
                break;
            case 3:
                SetupQ02Item(3, NULL);
                break;
            }
            result = script::IFlowRecept::RESULT_DONE;
        }
        break;
    }
    return result;
}

// 0x00638718
s32 AcNpcNml::TalkRcpt::BranchQ05Con(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = script::IFlowRecept::RESULT_NONE;
    if (node.GetId() == BRANCH_103 && node.GetParam() == 0) {
        SvNpc* npc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (npc != NULL && player != NULL && player->unk_0x8D6C.unk_0x8 == 5 && player->unk_0x8D6C.unk_0x9 == 0 &&
            Func6466D4(index, npc)) {
            result = script::IFlowRecept::RESULT_DONE;
        }
    }
    return result;
}

// 0x006387B0
s32 AcNpcNml::TalkRcpt::BranchQ05Req(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = script::IFlowRecept::RESULT_NONE;
    if (node.GetId() == BRANCH_103 && node.GetParam() == 0 && m_pNpc != NULL) {
        SvNpc* npc = GetNml(m_pNpc)->m_pSvNpc;
        if (npc != NULL && SvGetCurrentPlayer() != NULL && Func6466D4(index, npc)) {
            result = script::IFlowRecept::RESULT_DONE;
        }
    }
    return result;
}

// 0x00638828
s32 AcNpcNml::TalkRcpt::BranchQ06ACon(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = script::IFlowRecept::RESULT_NONE;
    if (node.GetId() == BRANCH_100 && node.GetParam() == 0) {
        SvPlayerUnk8D84* data = Func51D0E8();
        if (!data->unk_0x6C.IsEmpty()) {
            // the branch by the value of Func757984 (1..8); the second villager becomes word 0
            s32 value;
            Func757984(data, &value);
            value--;
            *index = value;
            if (static_cast<u32>(value) <= 7) {
                SetVillagerWord(Func51D0E8()->GetMini(1), 0);
                result = script::IFlowRecept::RESULT_DONE;
            }
        }
    }
    return result;
}

// 0x006388C0
s32 AcNpcNml::TalkRcpt::BranchQ06AReq(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = script::IFlowRecept::RESULT_NONE;
    switch (node.GetId()) {
    case BRANCH_97:
        if (node.GetParam() == 0) {
            // the time of day: 2 before 5:00, 0 until 23:00, 1 after
            const s8 hour = time::GetCurrentDate()->hour;
            if (hour < 5) {
                *index = 2;
            } else if (hour < 23) {
                *index = 0;
            } else {
                *index = 1;
            }
            result = script::IFlowRecept::RESULT_DONE;
        }
        break;
    case BRANCH_100:
        if (node.GetParam() == 0) {
            AcNpcNml* npc = GetNml(m_pNpc);
            if (npc == NULL || npc->m_pRecord == NULL) {
                break;
            }
            const u8 topic = npc->m_pRecord->unk_0x24;
            if (Func5BE604(topic) != 5) {
                break;
            }
            s32 value;
            Func5BA114(&value, topic);
            value--;
            *index = value;
            if (m_Work.values[8] < 0x10) {
                // a villager of the town (once per flow) becomes word 0
                const s32 villager = Func5BE704(topic, npc);
                m_Work.values[8] = villager | 0x10;
                SetTownVillagerWord(villager, 0);
            }
            result = script::IFlowRecept::RESULT_DONE;
        }
        break;
    }
    return result;
}

// 0x006389D4
s32 AcNpcNml::TalkRcpt::BranchQ07Req(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = script::IFlowRecept::RESULT_NONE;
    switch (node.GetId()) {
    case BRANCH_96:
        if (node.GetParam() == 1) {
            // 0 if the lost item belongs to this villager
            *index = 1;
            const s8 owner = GetGardenPlus()->data.npcData.villagers.unk_0x1764A.villager;
            if (m_pNpc != NULL && GetNml(m_pNpc)->m_VillagerIndex == owner) {
                *index = 0;
            }
            result = script::IFlowRecept::RESULT_DONE;
        }
        break;
    case BRANCH_98:
        if (node.GetParam() == 0) {
            SvPlayer* player = SvGetCurrentPlayer();
            if (player == NULL) {
                break;
            }
            // the kind of the lost item in the pockets
            const SvFgName item(*player->inventory.GetItem(Func757CD0(&GetGardenPlus()->data.npcData.villagers.unk_0x1764A)));
            const u32 kind = item.GetFgNameId() - SvFgName::NAME_LOST_ITEM_BOOK;
            if (kind == 0) {
                *index = 0;
            } else if (kind == 1) {
                *index = 1;
            } else if (kind == 2 || kind == 3) {
                *index = kind;
            }
            result = script::IFlowRecept::RESULT_DONE;
        }
        break;
    }
    return result;
}

// 0x00638B10
s32 AcNpcNml::TalkRcpt::BranchQ08Q09Con(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = script::IFlowRecept::RESULT_NONE;
    if (node.GetId() == BRANCH_96 && node.GetParam() == 0) {
        SvNpcDataUnk173A4* data = Func119010(GetGardenPlus()->data.npcData.villagers.npcs, GetNml(m_pNpc));
        if (data != NULL) {
            // the time of the appointment (the minutes rounded down to ten; index 1 if not full hour)
            *index = (data->unk_0x23 - data->unk_0x23 % 10) != 0 ? 1 : 0;
            script::TalkSystem* owner = ITalkRecept::GetOwner();
            if (owner != NULL) {
                script::TalkPhrase* phrase = owner->m_pPhrase;
                if (phrase != NULL) {
                    phrase->SetTag4_16(data->unk_0x22, 1);
                    phrase->SetTag4_17(data->unk_0x23 - data->unk_0x23 % 10, 2);
                }
            }
            result = script::IFlowRecept::RESULT_DONE;
        }
    }
    return result;
}

// 0x00638BE8
s32 AcNpcNml::TalkRcpt::BranchQ08Q09Req(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = script::IFlowRecept::RESULT_NONE;
    if (node.GetId() == BRANCH_96) {
        switch (node.GetParam()) {
        case 0: {
            // the date of the appointment: today
            const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
            m_Work.appointment.packedDate = now->year << 14 | now->month << 10 | now->day << 5 | 23;
            *index = 0;
            if (m_pNpc != NULL) {
                NpcNmlRecord* record = GetNml(m_pNpc)->m_pRecord;
                if (record != NULL) {
                    *index = (record->unk_0x24 & 1) == 0;
                }
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 1: {
            // the villager names the next full or half hour at least 30 minutes ahead
            nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
            time::AddMinutes(&date, 30);
            *index = date.minute < 30;
            script::TalkPhrase* phrase = GetPhrase();
            if (phrase != NULL) {
                u8 hour = date.hour;
                if (*index != 0) {
                    m_Work.appointment.minute = 30;
                } else {
                    m_Work.appointment.minute = 0;
                    hour++;
                }
                m_Work.appointment.hour = hour;
                phrase->SetTag4_16(hour, 0);
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 2: {
            // 1: the day of the appointment has come
            const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
            *index = m_Work.appointment.packedDate <=
                     static_cast<u32>(now->year << 14 | now->month << 10 | now->day << 5 | now->hour);
            nn::fnd::DateTimeParameters entered;
            BsMenuMgr::GetUnknown98D554(&entered);
            m_Work.appointment.enteredHour = entered.hour;
            m_Work.appointment.enteredMinute = entered.minute / 10 * 10;
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 3: {
            // 1: the entered time is too early (before 30 minutes from now or before the time of the villager)
            nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
            time::AddMinutes(&date, 30);
            u8 enteredHour = m_Work.appointment.enteredHour;
            if (date.hour > enteredHour || m_Work.appointment.hour > enteredHour ||
                (date.hour == enteredHour && date.minute >= m_Work.appointment.enteredMinute) ||
                (m_Work.appointment.hour == enteredHour &&
                 m_Work.appointment.minute > m_Work.appointment.enteredMinute)) {
                *index = 1;
                result = script::IFlowRecept::RESULT_DONE;
                break;
            }
            *index = 0;
            s32 villagerIndex = GetNml(m_pNpc)->m_VillagerIndex;
            NpcNmlRecord* record = Func2FE4A0(villagerIndex);
            SvPlayer* player = PlayerGetOwnSvPlayer();
            if (record == NULL || player == NULL) {
                break;
            }
            u8 topic = record->unk_0x24;
            const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
            SvNpcData* npcData = GetGardenData()->GetNpcData();
            SvNpcDataUnk173A4* data = topic != 14 ? &npcData->villagers.unk_0x173C6 : &npcData->villagers.unk_0x173A0;
            data->Func5BDF5C(topic, &player->playerInfo, villagerIndex, m_Work.appointment.enteredHour,
                       m_Work.appointment.enteredMinute, now);
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 4: {
            *index = m_Work.appointment.enteredMinute != 0;
            script::TalkPhrase* phrase = GetPhrase();
            if (phrase != NULL) {
                phrase->SetTag4_16(m_Work.appointment.enteredHour, 1);
                phrase->SetTag4_17(m_Work.appointment.enteredMinute, 2);
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 5: {
            // 1: the entered time is not before the time of GetNpcSleepHour (from 22:00)
            if (m_pNpc == NULL) {
                *index = 0;
            } else {
                SvNpc* svNpc = GetNml(m_pNpc)->m_pSvNpc;
                *index = 0;
                if (svNpc != NULL) {
                    u32 limit = svNpc->GetNpcSleepHour(0);
                    if (limit >= 0x1600 &&
                        static_cast<u32>(m_Work.appointment.enteredHour << 8 | m_Work.appointment.enteredMinute) >= limit) {
                        *index = 1;
                    }
                }
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 6: {
            // 1: 40 minutes from now are not before the time of GetNpcSleepHour (from 22:00)
            if (m_pNpc == NULL) {
                *index = 0;
            } else {
                SvNpc* svNpc = GetNml(m_pNpc)->m_pSvNpc;
                *index = 0;
                if (svNpc != NULL) {
                    u32 limit = svNpc->GetNpcSleepHour(0);
                    if (limit >= 0x1600) {
                        nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
                        time::AddMinutes(&date, 40);
                        if (static_cast<u32>(date.hour << 8 | date.minute / 10 * 10) >= limit) {
                            *index = 1;
                        }
                    }
                }
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        }
    }
    return result;
}

// 0x00639064
s32 AcNpcNml::TalkRcpt::BranchQ12Con(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = script::IFlowRecept::RESULT_NONE;
    if (node.GetId() == BRANCH_98 && node.GetParam() == 0) {
        SvPlayer* player = SvGetCurrentPlayer();
        *index = 0;
        if (player != NULL) {
            *index = Func7580A0(&player->unk_0x8E08);
            result = script::IFlowRecept::RESULT_DONE;
        }
    }
    return result;
}

// 0x006390C4
s32 AcNpcNml::TalkRcpt::BranchQ12Req(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = script::IFlowRecept::RESULT_NONE;
    if (node.GetId() == BRANCH_98 && node.GetParam() == 0) {
        SvPlayer* player = SvGetCurrentPlayer();
        *index = 0;
        if (player != NULL) {
            SvPlayerUnk8E08* data = &player->unk_0x8E08;
            data->Func5BD9F4(player, GetNml(m_pNpc));
            *index = Func7580A0(data);
            result = script::IFlowRecept::RESULT_DONE;
        }
    }
    return result;
}

// 0x00639138
s32 AcNpcNml::TalkRcpt::EventQ03Give(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    if (node.GetId() != EVENT_MESSAGE) {
        return script::IFlowRecept::RESULT_NONE;
    }
    u16 kind;
    u16 value;
    node.GetParams(&kind, &value);
    if (kind != 0) {
        return script::IFlowRecept::RESULT_NONE;
    }
    // NNPC_Q03_Give: the villager opens the present of the letter; it gives back the attached item (80 %) or an item
    // of PickVillagerGift
    SvFgName attached(SvFgName::NAME_EMPTY);
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player != NULL) {
        SvMail* mail = GetMailboxLetter(player->letters, m_Work.letter.letterIndex);
        if (mail != NULL) {
            attached = mail->attachedItem;
        }
    }
    SvFgName reward;
    m_Work.letter.unk_0x4 = 0;
    if (!attached.IsEmpty() && Func2FF638(100) < 80) {
        reward = attached;
    } else {
        const SvNpcHomeHistory* history = GetHomeHistory();
        SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
        if (svNpc == NULL && Func2FF638(100) < 80) {
            reward = PickVillagerGift(1, history, 0);
        } else {
            // (without save data the original reads the villager at address 0x2C)
            reward = PickVillagerGift(0, history, svNpc->npc.villagerId);
            m_Work.letter.unk_0x4 = 1;
        }
    }
    m_Work.letter.rewardId = reward.GetFgNameId();
    SetItemWord(&attached, 0);
    SetItemWord(&reward, 1);
    SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
    if (svNpc != NULL) {
        svNpc->Func112FB0(4, static_cast<SvPlayer*>(NULL), 1);
    }
    SeadParticle::Start(PARTICLE_CG_ITM_PRESENTOPEN, BsHandItem::s_pInstance->GetPosition(netgame::GetMyPlayerNo()),
                        &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, SeadParticle::GROUP_DEFAULT);
    m_pNpc->m_Audio.StartSound(SE_ACT_PRESENT_OPEN);
    m_ItemCtrl.SetItem(this, &attached, BsHandItem::Item::WRAP_NONE);
    return script::IFlowRecept::RESULT_DONE;
}

// 0x006393B4
s32 AcNpcNml::TalkRcpt::EventQ04ReqB(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = script::IFlowRecept::RESULT_NONE;
    if (node.GetId() != EVENT_MESSAGE) {
        return result;
    }
    u16 kind;
    u16 value;
    node.GetParams(&kind, &value);
    switch (kind) {
    case 1: {
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL) {
            player->unk_0x8DFA.unk_0x9 = 7;
            SvNpc* npc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
            if (npc != NULL) {
                npc->Func112FB0(-1, static_cast<SvPlayer*>(NULL), 1);
            }
            result = script::IFlowRecept::RESULT_DONE;
        }
        break;
    }
    case 2: {
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL) {
            player->unk_0x8DFA.unk_0x9 = 8;
            result = script::IFlowRecept::RESULT_DONE;
        }
        break;
    }
    }
    return result;
}

// 0x0063948C
s32 AcNpcNml::TalkRcpt::EventQ05Give(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = RESULT_NONE;
    if (node.GetId() != EVENT_MESSAGE) {
        return result;
    }
    u16 low;
    u16 high;
    node.GetParams(&low, &high);
    if (low == 0) {
        // fade out, put the item of the request into the room of the villager and get back what lay there
        result = RESULT_WAIT;
        switch (GetEventState()) {
        case 0:
            Func6A67E4(0, 3, 0);
            if (Func6A66D8(30)) {
                ITalkRecept::GetOwner()->RequestQuit(3, false, false);
                SetEventState(1);
            }
            break;
        case 1: {
            if (!Func566B2C()) {
                break;
            }
            SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
            SvPlayer* player = SvGetCurrentPlayer();
            if (svNpc == NULL || player == NULL) {
                break;
            }
            SvPlayerUnk8D6C* request = &player->unk_0x8D6C;
            const u8 slot = m_Work.q05.slot;
            request->unk_0x10 = svNpc->Func310880(slot);
            svNpc->Func112D48(slot, &request->unk_0xC, 0);
            SetEventState(2);
            if (!request->unk_0x10.IsEmpty()) {
                // the item that lay there is taken away
                ftr::SellFtrAt(m_Work.q05.x, m_Work.q05.z, slot >= 12);
                SetItemWord(&request->unk_0x10, 2);
                m_Work.q05.unk_0x6 = 1;
            } else {
                // nothing lay there: the villager gives something else
                u32 villagerId = m_pNpc->m_Info.villager.id;
                SvFgName item = request->unk_0xC;
                u32 value = villagerId << 16 | item.GetFgNameId();
                request->unk_0x10 = PickVillagerGift(13, Func30A1C4(svNpc, &player->playerInfo), value);
                SetItemWord(&request->unk_0x10, 2);
            }
            m_Work.q05.unk_0x7 = 1;
        }
            // fall through
        case 2: {
            // the model of the item in the room
            SvPlayer* player = SvGetCurrentPlayer();
            if (player == NULL) {
                break;
            }
            const bool layer = m_Work.q05.slot >= 12;
            if (ftr::HasActorAt(m_Work.q05.x, m_Work.q05.z, layer)) {
                if (m_Work.q05.unk_0x6 != 0) {
                    break;
                }
            } else if (!ftr::PlaceFtr(&player->unk_0x8D6C.unk_0xC, m_Work.q05.x, m_Work.q05.z, m_Work.q05.kind, layer,
                                   0, 0)) {
                break;
            }
            result = RESULT_DONE;
            m_Work.q05.timer = 50;
            break;
        }
        }
    } else if (low == 1) {
        // wait, then fade in again
        result = RESULT_WAIT;
        switch (GetEventState()) {
        case 0:
            if (m_Work.q05.timer != 0) {
                m_Work.q05.timer--;
                break;
            }
            Func6A67E4(0, 3, 0);
            if (Func6A6660(20)) {
                SetEventState(1);
            }
            break;
        case 1:
            if (Func566AD0()) {
                Func51DFAC();
                result = RESULT_DONE;
            }
            break;
        }
    }
    return result;
}

// 0x00639820
s32 AcNpcNml::TalkRcpt::EventQ06BGive(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = RESULT_NONE;
    if (node.GetId() != EVENT_MESSAGE) {
        return result;
    }
    u16 low;
    u16 high;
    node.GetParams(&low, &high);
    if (low == 0) {
        // the choice of five answers "STR_Select_Talk" 51..55 in a random order
        script::TalkSystem* owner = ITalkRecept::GetOwner();
        result = RESULT_WAIT;
        if (owner == NULL) {
            return result;
        }
        switch (GetEventState()) {
        case 0: {
            Func51D0E8()->Func5BEC34(2);
            m_Func2B8 = &TalkRcpt::Func643D58;
            owner->StartChoice();
            // the answer that fits the kind of the item the player gave
            s32 fitting;
            switch (Func51D0E8()->unk_0x6C.GetKind()) {
            case item::KIND_DUMMY_FTR:
                fitting = 0;
                break;
            case item::KIND_DUMMY_WALL:
                fitting = 1;
                break;
            case item::KIND_CARPET:
                fitting = 2;
                break;
            case item::KIND_FRUIT:
                fitting = 3;
                break;
            case item::KIND_TOPS:
                fitting = 4;
                break;
            default:
                fitting = -1;
                break;
            }
            BitSet32 answers;
            answers.Init(5, true);
            for (s32 i = 0; i < 5; i++) {
                u32 answer = answers.PickRandom();
                if (answer >= 5) {
                    break;
                }
                script::ChoiceItemData data("STR_Select_Talk", 51 + answer, 0, 0, i, 0);
                data.SetPunctuation(5);
                m_Work.shirt.unk_0xB[answer] = i;
                owner->SetChoiceItem(i, &data);
                answers.Remove(answer);
                if (answer == static_cast<u32>(fitting)) {
                    m_Work.shirt.unk_0x8[0] = i;
                }
            }
            owner->SetChoiceNum(5, -1);
            SetEventState(1);
            break;
        }
        case 1:
            if (owner->IsChoiceEnded()) {
                result = RESULT_DONE;
            }
            break;
        }
    } else if (low == 1) {
        Func51D0E8()->Func5BEC50(0);
        result = RESULT_DONE;
    } else if (low == 2) {
        script::TalkSystem* owner = ITalkRecept::GetOwner();
        result = RESULT_WAIT;
        if (owner == NULL) {
            return result;
        }
        if (high != 0) {
            // the talk jumps on when the window is closed
            switch (GetEventState()) {
            case 0:
                SetEventState(1);
                if (owner->IsKept()) {
                    owner->RequestQuit(0, false, false);
                } else if (owner->IsClosed()) {
                    SetJumpName();
                    result = RESULT_DONE;
                }
                break;
            case 1:
                if (owner->IsClosed()) {
                    SetJumpName();
                    result = RESULT_DONE;
                }
                break;
            }
        } else {
            Func51D0E8()->Func5BEC50(2);
            switch (GetEventState()) {
            case 0:
                SetEventState(1);
                if (owner->IsKept()) {
                    owner->RequestQuit(0, false, false);
                } else if (owner->IsClosed()) {
                    owner->GetJump()->ClearName();
                    result = RESULT_DONE;
                }
                break;
            case 1:
                if (owner->IsClosed()) {
                    owner->GetJump()->ClearName();
                    result = RESULT_DONE;
                }
                break;
            }
        }
    } else if (low == 3) {
        // the money in the inventory of the player
        SvPlayer* player = PlayerGetOwnSvPlayer();
        m_Work.shirt.price = player != NULL ? GetBellsInPockets(&player->inventory) : 0;
        result = RESULT_DONE;
    }
    return result;
}

// 0x00639C1C
s32 AcNpcNml::TalkRcpt::EventQ06BOpen(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = script::IFlowRecept::RESULT_NONE;
    if (node.GetId() != EVENT_MESSAGE) {
        return result;
    }
    u16 kind;
    u16 value;
    node.GetParams(&kind, &value);
    switch (kind) {
    case 0:
        Func51D0E8()->Func5BEC34(1);
        result = script::IFlowRecept::RESULT_DONE;
        break;
    case 1: {
        // the money in the pockets
        SvPlayer* player = PlayerGetOwnSvPlayer();
        m_Work.item.itemId = player != NULL ? GetBellsInPockets(&player->inventory) : 0;
        result = script::IFlowRecept::RESULT_DONE;
        break;
    }
    case 2:
        Func51D0E8()->Func5BEC50(0);
        result = script::IFlowRecept::RESULT_DONE;
        break;
    }
    return result;
}

// 0x00639CEC
s32 AcNpcNml::TalkRcpt::EventQ12Sign(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = script::IFlowRecept::RESULT_NONE;
    if (node.GetId() != EVENT_MESSAGE) {
        return result;
    }
    result = script::IFlowRecept::RESULT_WAIT;
    u16 kind;
    u16 value;
    node.GetParams(&kind, &value);
    switch (kind) {
    case 0: {
        // the villager signs: it plays the animation, then the record gets the value 3
        AcNpc* npc = m_pNpc;
        if (npc == NULL) {
            break;
        }
        switch (GetEventState()) {
        case 0:
            if (npc->m_Action.RequestState13(0, HumanAnimName::NPC_SIGNATURE_1, 2, 0.0f, g_Unknown8816A4, 0)) {
                SetEventState(1);
            }
            break;
        case 1:
            if (npc->m_Action.m_IsInterruptible) {
                SetEventState(2);
                SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
                if (svNpc != NULL) {
                    svNpc->Func112FB0(3, static_cast<SvPlayer*>(NULL), 1);
                }
                result = script::IFlowRecept::RESULT_DONE;
            }
            break;
        }
        break;
    }
    case 1:
        result = Func641CF8();
        break;
    }
    return result;
}

// 0x00639E28 slot 0xA8
void AcNpcNml::TalkRcpt::OnChoice(const script::ChoiceItem* item, s32 cursor)
{
    NpcTalkRecept::OnChoice(item, cursor);
    if (m_Func2B8 != NULL) {
        ChoiceHandler func = TakeFunc(m_Func2B8);
        (this->*func)(item, cursor);
    }
}

// 0x00639E9C slot 0xAC
void AcNpcNml::TalkRcpt::OnEnd()
{
    AcNpcNml* npc = GetNml(m_pNpc);
    if (npc->vf_0x190()) {
        npc->m_Anims.waitId = 174;
        NpcModelBase* model = npc->vf_0xF4();
        if (model != NULL) {
            if (model->PlayAnimImpl(174, 0, HumanModel::PLAY_MODE_OF_ANIM, 0.0f, 1.0f, 0.0f, 0, NULL, 0)) {
                model->m_Flags |= NpcModelBase::FLAG_UPPER_BODY;
            }
            model->m_HeadCtrl.m_IsHalfPitch = true;
        }
    } else {
        SvNpc* npcs = GetGardenPlus()->data.npcData.villagers.npcs;
        const s32 villager = GetSickVillager(npcs, false);
        const u8 state = GetGardenPlus()->data.npcData.villagers.sickness.daysLeft;
        if (!npc->vf_0x180() && !npc->vf_0x184()) {
            if (npc->m_VillagerIndex != villager || state == 0 || state == 3) {
                npc->m_Anims.waitId = 12;
            }
        }
    }
    NpcTalkRecept::OnEnd();
}

// 0x00639FE0 slot 0x88
s32 AcNpcNml::TalkRcpt::GetValue88(u8 gender)
{
    if (m_pSpeaker != this && m_pSpeaker != NULL) {
        return m_pSpeaker->GetValue88(gender);
    }
    switch (GetPersonality()) {
    case 0:
    case 5:
    case 6:
        return gender == 1 ? 8 : 9;
    case 3:
        if (gender == 1) {
            return 8;
        }
        // fall through
    case 4:
        return 10;
    }
    return -1;
}

// 0x0063A070 slot 0xD4
s32 AcNpcNml::TalkRcpt::GetBranch10_30(const script::Tag* tag)
{
    // the second label if the villager has the entry without bit 3 of +0x1F, else the first
    u16 labels[2];
    script::GetTagArgs(tag, labels, 2);
    u32 index = 0;
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(GetNpcVillagerId(m_pNpc));
    if (entry != NULL && !Func1127B2(entry)) {
        index = 1;
    }
    return labels[index];
}

// 0x0063A0DC slot 0x40
void AcNpcNml::TalkRcpt::GetWord298(script::WordKey<9, int>* words, u32 index)
{
    if (m_pSpeaker != this && m_pSpeaker != NULL) {
        m_pSpeaker->GetWord298(words, index);
        return;
    }
    // the villagers of the town sorted by their key of Func51D96C (descending; the personalities 4..7 first)
    struct Entry
    {
        SvNpc* npc;
        u32 key;
    };
    SvNpc* npcs = GetGardenPlus()->data.npcData.villagers.npcs;
    Entry entries[VILLAGER_NUM];
    Entry* end = entries;
    for (s32 i = 0; i < VILLAGER_NUM; i++) {
        if (GetNml(m_pNpc)->m_VillagerIndex == i) {
            continue;
        }
        SvNpc* npc = static_cast<SvNpc*>(event::Func300928(npcs, i));
        if (npc == NULL) {
            continue;
        }
        u32 key = Func51D96C(m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL, npc);
        const u32 personality = Func2FE510(npc);
        if (personality == 4 || personality == 5 || personality == 6 || personality == 7) {
            key |= 0x10000000;
        }
        Entry* entry = entries;
        for (; entry != end; entry++) {
            if (key > entry->key) {
                for (Entry* move = end; move != entry; move--) {
                    move[0] = move[-1];
                }
                break;
            }
        }
        entry->npc = npc;
        entry->key = key;
        end++;
    }
    if (index >= static_cast<u32>(end - entries)) {
        return;
    }
    u16 id = entries[index].npc->npc.villagerId;
    script::WordFix<9> villager;
    Func56E35C(&villager, &id);
    words[index].Copy(villager);
    words[index].m_Key = index;
}

// 0x0063A2F8 slot 0x28
void AcNpcNml::TalkRcpt::GetTag5_3(script::IWord* word)
{
    if (m_pSpeaker != this && m_pSpeaker != NULL) {
        m_pSpeaker->GetTag5_3(word);
        return;
    }
    const s32 player = Func5201B0(GetNml(m_pNpc)->m_VillagerIndex);
    if (player < 0) {
        return;
    }
    void* data = event::Func300928(GetGardenPlus()->data.npcData.villagers.npcs, player);
    if (data == NULL) {
        return;
    }
    u16 id = static_cast<SvNpc*>(data)->npc.villagerId;
    script::WordFix<9> name;
    Func56E35C(&name, &id);
    word->Copy(name);
}

// 0x0063A3C4 slot 0x24
void AcNpcNml::TalkRcpt::GetTag5_2(script::IWord* word)
{
    if (m_pSpeaker != this && m_pSpeaker != NULL) {
        m_pSpeaker->GetTag5_2(word);
        return;
    }
    // the index of the villager comes from the handler of the flow, else from Func51E268
    s32 index = -1;
    const sead::FixedSafeString<32>* name = GetFlowName();
    if (name != NULL) {
        IndexFunc func = s_IndexTable.Find(name->getCString());
        if (func != NULL) {
            index = (this->*func)(word);
        }
    }
    if (index < 0) {
        index = Func51E268(GetNml(m_pNpc)->m_VillagerIndex);
        if (index < 0) {
            return;
        }
    }
    void* data = event::Func300928(GetGardenPlus()->data.npcData.villagers.npcs, index);
    if (data == NULL) {
        return;
    }
    u16 id = static_cast<SvNpc*>(data)->npc.villagerId;
    script::WordFix<9> villager;
    Func56E35C(&villager, &id);
    word->Copy(villager);
}

// 0x0063A560
s32 AcNpcNml::TalkRcpt::BranchQ01Give(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = script::IFlowRecept::RESULT_NONE;
    switch (node.GetId()) {
    case BRANCH_97:
        if (node.GetParam() == 2) {
            // the price of the given item: 0 below 8000 bells (or no usual item), 1 below 40000, 2 above
            *index = 0;
            SvFgName item(*IFlowRecept::GetSelectedItem());
            if (item.IsUsual()) {
                const u32 price = item.GetItemPrice();
                if (price < Q01_PRICE_LOW) {
                    *index = 0;
                } else {
                    *index = price < Q01_PRICE ? 1 : 2;
                }
            }
            result = script::IFlowRecept::RESULT_DONE;
        }
        break;
    case BRANCH_100:
        if (node.GetParam() == 1) {
            SvPlayer* player = PlayerGetOwnSvPlayer();
            if (player != NULL) {
                *index = player->unk_0x8D4C.unk_0xE;
                result = script::IFlowRecept::RESULT_DONE;
            }
        }
        break;
    }
    return result;
}

// 0x0063A650
s32 AcNpcNml::TalkRcpt::BranchQ02Give(u32* index, const libms::FlowNodeBranch& node)
{
    // NNPC_Q02_Give: the player brings the item the villager asked for (the request is unk_0x8D5C of the player)
    s32 result = script::IFlowRecept::RESULT_NONE;
    switch (node.GetId()) {
    case BRANCH_96:
        switch (node.GetParam()) {
        case 0: {
            // the request has expired (also without a player: the original then writes through NULL)
            SvPlayer* player = SvGetCurrentPlayer();
            if (player == NULL || Func7578D8(&player->unk_0x8D5C, NULL)) {
                *index = 1;
                player->unk_0x8D5C.unk_0x9 = 2;
            } else {
                *index = 0;
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 2: {
            // the given item becomes word 2, the wanted item word 0 (0: the request has no kind)
            *index = 1;
            m_Work.q02.itemId = IFlowRecept::GetSelectedItem()->GetFgNameId();
            SvPlayer* player = SvGetCurrentPlayer();
            if (player != NULL) {
                SvPlayerUnk8D5C* request = &player->unk_0x8D5C;
                if (request->unk_0xE == 0) {
                    *index = 0;
                }
                SvFgName wanted(static_cast<SvFgName::ID>(request->unk_0xC));
                SetItemWord(&wanted, 0);
            }
            SvFgName given(static_cast<SvFgName::ID>(m_Work.q02.itemId));
            SetItemWord(&given, 2);
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 3: {
            // the given item is the wanted one: the reward
            *index = 1;
            SvPlayer* player = SvGetCurrentPlayer();
            if (player != NULL) {
                SvFgName given(static_cast<SvFgName::ID>(m_Work.q02.itemId));
                SvPlayerUnk8D5C* request = &player->unk_0x8D5C;
                SvFgName wanted(static_cast<SvFgName::ID>(request->unk_0xC));
                if (Func2FE704(&wanted, &given)) {
                    *index = 0;
                    Q02GiveReward(request, Func761914(&given, request), &given);
                }
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 4: {
            // the request is of the kind 3
            *index = 1;
            SvPlayer* player = SvGetCurrentPlayer();
            if (player != NULL && player->unk_0x8D5C.unk_0xE != 3) {
                *index = 0;
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 5: {
            // the given item is the spoiled wanted fruit (not for the kind 3)
            *index = 1;
            SvPlayer* player = SvGetCurrentPlayer();
            if (player != NULL) {
                SvPlayerUnk8D5C* request = &player->unk_0x8D5C;
                if (request->unk_0xE == 3) {
                    *index = 0;
                } else {
                    SvFgName wanted(static_cast<SvFgName::ID>(request->unk_0xC));
                    wanted.SpoilFruit();
                    if (wanted.IsName(m_Work.q02.itemId)) {
                        *index = 0;
                    }
                }
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        }
        break;
    case BRANCH_97:
        if (node.GetParam() == 0) {
            // 0: the given item is the perfect wanted fruit, 1: it is not, 2: the request is no fruit (kind 1 or 2)
            SvPlayer* player = SvGetCurrentPlayer();
            u32 value = 2;
            if (player != NULL) {
                SvPlayerUnk8D5C* request = &player->unk_0x8D5C;
                const u8 kind = request->unk_0xE;
                if (kind == 1 || kind == 2) {
                    SvFgName wanted(static_cast<SvFgName::ID>(request->unk_0xC));
                    wanted.ToPerfectFruit();
                    value = wanted.IsName(m_Work.q02.itemId) ? 0 : 1;
                }
            }
            *index = value;
            result = script::IFlowRecept::RESULT_DONE;
        }
        break;
    case BRANCH_105:
        if (node.GetParam() == 0) {
            // the reaction to the given item (9 without a player, 10: no reward)
            SvFgName given(static_cast<SvFgName::ID>(m_Work.q02.itemId));
            *index = 9;
            SvPlayer* player = SvGetCurrentPlayer();
            if (player != NULL) {
                SvPlayerUnk8D5C* request = &player->unk_0x8D5C;
                const s32 reaction = Func761914(&given, request);
                *index = reaction;
                if (reaction != 10) {
                    Q02GiveReward(request, reaction, &given);
                }
            }
            result = script::IFlowRecept::RESULT_DONE;
        }
        break;
    }
    return result;
}

// 0x0063A9E8
s32 AcNpcNml::TalkRcpt::BranchQ03GiveAB(u32* index, const libms::FlowNodeBranch& node)
{
    // NNPC_Q03_Give_A/B: the branches of NNPC_Q03_Give_C, then the record of the villager and the letter of the player
    s32 result = script::IFlowRecept::RESULT_NONE;
    if (node.GetId() != BRANCH_96) {
        return result;
    }
    switch (node.GetParam()) {
    case 0:
    case 4:
        result = BranchQ03GiveC(index, node);
        break;
    case 1:
        m_Work.letter.unk_0x3 = 1;
        result = BranchQ03GiveC(index, node);
        if (result == script::IFlowRecept::RESULT_DONE && *index == 0) {
            SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
            if (svNpc != NULL) {
                svNpc->Func112FB0(-1, static_cast<SvPlayer*>(NULL), 1);
                m_Work.letter.unk_0x3 = 2;
            }
        }
        break;
    case 2: {
        result = BranchQ03GiveC(index, node);
        SvPlayer* player = SvGetCurrentPlayer();
        if (result == script::IFlowRecept::RESULT_DONE && *index == 1) {
            SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
            if (svNpc != NULL) {
                svNpc->Func112FB0(-1, static_cast<SvPlayer*>(NULL), 1);
            }
        }
        if (player != NULL) {
            ClearMailboxLetter(player->letters, m_Work.letter.letterIndex);
        }
        break;
    }
    case 3: {
        result = BranchQ03GiveC(index, node);
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL) {
            ClearMailboxLetter(player->letters, m_Work.letter.letterIndex);
        }
        break;
    }
    }
    return result;
}

// 0x0063AB64
s32 AcNpcNml::TalkRcpt::BranchQ03ReqB(u32* index, const libms::FlowNodeBranch& node)
{
    // NNPC_Q03_Req_B: the time capsule of the player at the villager
    if (node.GetId() != BRANCH_96) {
        return script::IFlowRecept::RESULT_NONE;
    }
    const u32 param = node.GetParam();
    SvTimeCapsuleList* capsules = &GetGardenData()->GetNpcData()->villagers.unk_0x17448;
    switch (param) {
    case 0: {
        // 0: the time capsule exists (it gets the state 9), 1: not
        *index = 1;
        SvPlayer* player = PlayerGetOwnSvPlayer();
        SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
        if (svNpc != NULL) {
            s32 value = -2;
            const u32 slot = Func7577F4(capsules, svNpc, player);
            if (slot < 8) {
                svqst::TimeCapsule* capsule = Func5BBD70(capsules, slot);
                if (Func75713C(capsule, player) != -1) {
                    *index = 0;
                    value = -1;
                }
                capsule->unk_0x9 = 9;
            }
            svNpc->Func112FB0(value, static_cast<SvPlayer*>(NULL), 1);
        }
        return script::IFlowRecept::RESULT_DONE;
    }
    case 1:
        if (m_Work.letter.unk_0x2 == 0) {
            *index = 1;
        } else {
            *index = 0;
            SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
            if (svNpc != NULL) {
                svNpc->Func112FB0(-1, static_cast<SvPlayer*>(NULL), 1);
            }
        }
        return script::IFlowRecept::RESULT_DONE;
    case 2:
        *index = 0;
        if (m_Work.letter.unk_0x2 == 2) {
            *index = 1;
            SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
            if (svNpc != NULL) {
                svNpc->Func112FB0(-1, static_cast<SvPlayer*>(NULL), 1);
            }
        }
        return script::IFlowRecept::RESULT_DONE;
    }
    return script::IFlowRecept::RESULT_NONE;
}

// 0x0063ACD8
s32 AcNpcNml::TalkRcpt::BranchQ03ReqC(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = script::IFlowRecept::RESULT_NONE;
    if (node.GetId() != BRANCH_96) {
        return result;
    }
    const u32 param = node.GetParam();
    GetGardenData()->GetNpcData();
    if (param == 0) {
        const u32 value = m_Work.letter.unk_0x2 == 2 ? 1 : 0;
        *index = value;
        SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
        if (svNpc != NULL) {
            if (value == 0) {
                svNpc->Func112FB0(-1, static_cast<SvPlayer*>(NULL), 1);
            } else {
                svNpc->Func112FB0(-2, static_cast<SvPlayer*>(NULL), 1);
            }
        }
        result = script::IFlowRecept::RESULT_DONE;
    }
    return result;
}

// 0x0063AD6C
s32 AcNpcNml::TalkRcpt::BranchQ04ReqB(u32* index, const libms::FlowNodeBranch& node)
{
    // NNPC_Q04_ReqB: 0 if Func7579F0 of unk_0x8DFA of the player is false, else 1 (also without a player)
    s32 result = script::IFlowRecept::RESULT_NONE;
    if (node.GetId() == BRANCH_96 && node.GetParam() == 0) {
        SvPlayer* player = PlayerGetOwnSvPlayer();
        *index = 1;
        if (player != NULL) {
            if (!Func7579F0(&player->unk_0x8DFA)) {
                *index = 0;
            }
            result = script::IFlowRecept::RESULT_DONE;
        }
    }
    return result;
}

// 0x0063ADDC
s32 AcNpcNml::TalkRcpt::BranchQ05Give(u32* index, const libms::FlowNodeBranch& node)
{
    // NNPC_Q05_Give: the player gives the villager the item of the request unk_0x8D6C; the villager puts it into its room
    s32 result = script::IFlowRecept::RESULT_NONE;
    switch (node.GetId()) {
    case BRANCH_96:
        switch (node.GetParam()) {
        case 1: {
            SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
            SvPlayer* player = PlayerGetOwnSvPlayer();
            if (svNpc == NULL || player == NULL) {
                break;
            }
            SvPlayerUnk8D6C* request = &player->unk_0x8D6C;
            const u8 kind = request->unk_0x15;
            if (kind != 6 && request->unk_0xC.Func3054B8() > 2) {
                // (no result here)
                *index = 1;
                m_Work.q05.state = 2;
                break;
            }
            m_Work.q05.state = Func11B008(svNpc, &request->unk_0xC);
            if (m_Work.q05.state == 0) {
                *index = 0;
            } else {
                *index = 1;
                if (kind == 2) {
                    const s32 item = svNpc->Func319CC8(request->unk_0x16 - 12);
                    if (static_cast<u32>(item) < 10) {
                        SvFgName name = svNpc->Func30B5A8(item);
                        SetItemWord(&name, 0);
                    }
                }
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 2:
            *index = m_Work.q05.state == 5 ? 0 : 1;
            result = script::IFlowRecept::RESULT_DONE;
            break;
        case 3: {
            SvPlayer* player = PlayerGetOwnSvPlayer();
            if (player == NULL) {
                break;
            }
            *index = player->unk_0x8D6C.unk_0xC.Func76D664() ? 1 : 0;
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 4: {
            // 0: the item has a place in the room (m_Work.q05.slot), 1: not
            *index = 1;
            SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
            if (svNpc != NULL) {
                switch (svNpc->roomLayout) {
                case 14:
                case 17:
                case 23:
                case 30:
                case 60:
                case 71:
                case 73:
                case 74:
                    return script::IFlowRecept::RESULT_DONE;
                }
            }
            if (netgame::IsMultiplePlayer()) {
                return script::IFlowRecept::RESULT_DONE;
            }
            SvPlayer* player = PlayerGetOwnSvPlayer();
            if (player == NULL) {
                return script::IFlowRecept::RESULT_DONE;
            }
            SvPlayerUnk8D6C* request = &player->unk_0x8D6C;
            const u8 kind = request->unk_0x15;
            SvFgName item(request->unk_0xC);
            if (kind == 6) {
                *index = 0;
            } else if ((kind == 2 || kind == 3) && item.Func3054B8() != 0) {
                *index = 1;
            } else if ((kind == 0 || kind == 1) && !item.Func76BFD8()) {
                *index = 1;
            } else if (Func63D4F4(request->unk_0x16)) {
                *index = 0;
                m_Work.q05.slot = request->unk_0x16;
            }
            return script::IFlowRecept::RESULT_DONE;
        }
        case 5: {
            // a free item index of the room for the item, chosen at random
            SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
            SvPlayer* player = PlayerGetOwnSvPlayer();
            if (svNpc == NULL || player == NULL) {
                break;
            }
            SvPlayerUnk8D6C* request = &player->unk_0x8D6C;
            if (request->unk_0x15 != 6) {
                *index = 0;
                result = script::IFlowRecept::RESULT_DONE;
                break;
            }
            *index = 1;
            SvFgName item(request->unk_0xC);
            // (the original calls Func3054B8 here once more without using the value)
            item.Func3054B8();
            BitSet32 slots;
            slots.Init(16, false);
            const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(svNpc->npc.villagerId);
            switch (item.Func3054B8()) {
            case 0:
                if (item.Func303BD4()) {
                    if (!Func1127A6(entry)) {
                        slots.Add(10);
                    }
                } else {
                    bool isFound = false;
                    if (item.Func76BFD8()) {
                        isFound = Func643F08(&slots, svNpc, 5, 10, true);
                    }
                    if (item.Func31B2A0()) {
                        for (s32 i = 0; i < 4; i++) {
                            if (svNpc->Func319CC8(i) == -1) {
                                break;
                            }
                            if (isFound) {
                                if (svNpc->Func31082C(i).IsEmpty()) {
                                    slots.Add(i + 12);
                                    break;
                                }
                            } else {
                                slots.Add(i + 12);
                            }
                        }
                    }
                }
                break;
            case 1:
                if (item.Func303BD4()) {
                    if (!Func112798(entry)) {
                        slots.Add(11);
                    }
                } else {
                    Func643F08(&slots, svNpc, svNpc->roomLayout < 49 ? 1 : 2, 5, false);
                }
                break;
            case 2:
                Func643F08(&slots, svNpc, 0, svNpc->roomLayout < 49 ? 1 : 2, false);
                break;
            }
            while (slots.count != 0) {
                const s32 slot = slots.PickRandom();
                if (Func63D4F4(slot)) {
                    m_Work.q05.slot = slot;
                    *index = 0;
                    break;
                }
                slots.Remove(slot);
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 6:
            *index = m_Work.q05.unk_0x6 == 0 ? 1 : 0;
            result = script::IFlowRecept::RESULT_DONE;
            break;
        case 7: {
            *index = 1;
            SvPlayer* player = PlayerGetOwnSvPlayer();
            if (player != NULL) {
                SvFgName item(player->unk_0x8D6C.unk_0xC);
                if (item.IsUsual() && item.Func30B658() && !item.Func76BFD8()) {
                    *index = 0;
                }
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 8: {
            *index = 1;
            SvPlayer* player = PlayerGetOwnSvPlayer();
            if (player != NULL) {
                SvFgName item(player->unk_0x8D6C.unk_0xC);
                if (item.IsUsual() && item.GetFtrShape() >= 3) {
                    *index = 0;
                }
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 9: {
            *index = 1;
            SvPlayer* player = PlayerGetOwnSvPlayer();
            if (player != NULL) {
                SvFgName item(player->unk_0x8D6C.unk_0xC);
                if (item.IsUsual() && item.GetFtrShape() == 0) {
                    *index = 0;
                }
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        }
        break;
    case BRANCH_97:
        switch (node.GetParam()) {
        case 0:
            switch (m_Work.q05.state) {
            case 2:
                *index = 1;
                break;
            case 3:
                *index = 2;
                break;
            case 4:
                *index = 0;
                break;
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        case 1:
            switch (m_Work.q05.state) {
            case 1:
                *index = 2;
                break;
            case 4:
                *index = 0;
                break;
            case 6:
                *index = 1;
                break;
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        break;
    case BRANCH_98:
        if (node.GetParam() == 0) {
            switch (m_Work.q05.state) {
            case 1:
                *index = 3;
                break;
            case 2:
                *index = 1;
                break;
            case 3:
                *index = 2;
                break;
            case 4:
                *index = 0;
                break;
            }
            result = script::IFlowRecept::RESULT_DONE;
        }
        break;
    case BRANCH_100:
        if (node.GetParam() == 0) {
            // the kind of the given item
            SvFgName item(*IFlowRecept::GetSelectedItem());
            switch (item.GetKind()) {
            case item::KIND_DIVE_FISH:
                *index = 5;
                break;
            case item::KIND_INSECT:
                *index = 3;
                break;
            case item::KIND_FISH:
                *index = 4;
                break;
            case item::KIND_FOSSIL:
                *index = 2;
                break;
            case item::KIND_HANIWA:
                *index = 1;
                break;
            default:
                *index = 0;
                break;
            }
            result = script::IFlowRecept::RESULT_DONE;
        }
        break;
    case BRANCH_103:
        if (node.GetParam() == 0) {
            // the given item becomes the item of the request (word 1)
            SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
            SvPlayer* player = SvGetCurrentPlayer();
            if (svNpc == NULL || player == NULL) {
                break;
            }
            SvPlayerUnk8D6C* request = &player->unk_0x8D6C;
            if (request->unk_0x8 == 5 && request->unk_0x9 == 0) {
                if (Func6466D4(index, svNpc)) {
                    result = script::IFlowRecept::RESULT_DONE;
                }
            }
            request->unk_0xC = *IFlowRecept::GetSelectedItem();
            SetItemWord(&request->unk_0xC, 1);
        }
        break;
    }
    return result;
}

// 0x0063B6C4
s32 AcNpcNml::TalkRcpt::BranchQ06BGive(u32* index, const libms::FlowNodeBranch& node)
{
    // NNPC_Q06_B_Give: the player gives the villager an item (furniture, wallpaper, carpet, shirt or fruit) (the data is SvPlayerUnk8D84 of Func51D0E8)
    s32 result = script::IFlowRecept::RESULT_NONE;
    switch (node.GetId()) {
    case BRANCH_35: {
        // 0: the player has the bells for the price
        *index = 1;
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player != NULL && GetBellsInPockets(&player->inventory) >= m_Work.shirt.price) {
            *index = 0;
        }
        result = script::IFlowRecept::RESULT_DONE;
        break;
    }
    case BRANCH_96:
        switch (node.GetParam()) {
        case 1: {
            *index = m_Work.shirt.unk_0x6 != 0 ? 1 : 0;
            SvPlayerUnk8D84* data = Func51D0E8();
            m_Work.shirt.unk_0x11 = 0;
            u16 villagerId = 0xFFFF;
            SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
            if (svNpc != NULL) {
                villagerId = svNpc->npc.villagerId;
            }
            SvPlayerUnk8D84* data2 = Func51D0E8();
            SvFgName item = PickVillagerGift(5, GetHomeHistory(), villagerId);
            data2->unk_0x70 = item;
            SetItemWord(&item, 1);
            SetItemWord(&data->unk_0x6C, 0);
            SetVillagerWord(data->GetMini(0), 1);
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 2: {
            // 0: the item is a shirt (the old shirt of the villager is kept), 1: not
            SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
            if (Func51D0E8()->unk_0x6C.GetKind() == item::KIND_TOPS && svNpc != NULL) {
                *index = 0;
                SvFgName shirt(svNpc->shirt);
                m_Work.shirt.itemId = shirt.GetFgNameId();
            } else {
                *index = 1;
                Func51D0E8()->Func5BEC50(5);
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 3:
            *index = Func51D0E8()->unk_0x8 == 7 ? 0 : 1;
            result = script::IFlowRecept::RESULT_DONE;
            break;
        case 4: {
            // 0: the choice is the one of m_Work.shirt.unk_0x8[0]
            *index = 1;
            script::TalkSystem* owner = ITalkRecept::GetOwner();
            if (owner != NULL && owner->m_pChoice != NULL &&
                owner->m_pChoice->CallGetChosenItem()->GetData() == m_Work.shirt.unk_0x8[0]) {
                *index = 0;
                SvPlayerUnk8D84* data = Func51D0E8();
                if (data->unk_0x8 == 9) {
                    SetItemWord(&data->unk_0x6C, 1);
                    data->unk_0x70 = data->unk_0x6C;
                }
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 5: {
            SvFgName item(static_cast<SvFgName::ID>(m_Work.shirt.itemId));
            *index = Func76BBF0(&item) ? 1 : 0;
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        }
        break;
    case BRANCH_97:
        switch (node.GetParam()) {
        case 0: {
            SvPlayerUnk8D84* data = Func51D0E8();
            SvNpcRef* first = data->GetMini(0);
            const s32 value = Func51D814(first, data->GetMini(1));
            if (value == 0) {
                *index = 0;
            } else if (value == 1) {
                *index = 1;
            } else {
                *index = 2;
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 1:
            switch (Func51D0E8()->unk_0x8) {
            case 7:
                *index = 0;
                break;
            case 8:
                *index = 1;
                break;
            case 9:
                *index = 2;
                break;
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        case 2: {
            // the villager likes the furniture (by the values of its entry), chosen at random of the matches (2: none)
            SvFgName item(Func51D0E8()->unk_0x6C);
            *index = 2;
            SvNpc* svNpc = m_pNpc != NULL ? GetNml(m_pNpc)->m_pSvNpc : NULL;
            if (svNpc != NULL) {
                const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(svNpc->npc.villagerId);
                if (entry != NULL) {
                    BitSet32 matches;
                    matches.Init(3, false);
                    if (item.GetKind() == item::KIND_DUMMY_FTR) {
                        const u8 value = entry->unk6;
                        SvPlayerUnk8D84* data = Func51D0E8();
                        if (Func769828(&item) == value || Func7699C0(&item) == value) {
                            matches.Add(0);
                            data->Func5BEC34(4);
                        }
                        if (Func769EA8(&item, entry->unk7)) {
                            matches.Add(1);
                            data->Func5BEC34(4);
                        }
                    }
                    if (matches.count != 0) {
                        *index = matches.PickRandom();
                    }
                }
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        }
        break;
    case BRANCH_98:
        switch (node.GetParam()) {
        case 1: {
            // the kind of the item the villager gives back (0: Func769264 is 114, -1: none of the kinds)
            SvFgName item(Func51D0E8()->unk_0x70);
            u32 value = static_cast<u32>(-1);
            if (item.IsUsual()) {
                if (Func769264(&item) == 114) {
                    value = 0;
                } else {
                    switch (item.GetKind()) {
                    case item::KIND_DUMMY_WALL:
                    case item::KIND_CARPET:
                    case item::KIND_DUMMY_FTR:
                        value = 1;
                        break;
                    case item::KIND_TOPS:
                        value = 2;
                        break;
                    case item::KIND_FRUIT:
                        value = 3;
                        break;
                    }
                }
            }
            *index = value;
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        case 2:
            switch (Func51D0E8()->unk_0x6C.GetKind()) {
            case item::KIND_DUMMY_WALL:
                *index = 2;
                break;
            case item::KIND_CARPET:
                *index = 1;
                break;
            case item::KIND_DUMMY_FTR:
                *index = 0;
                break;
            case item::KIND_FRUIT:
                *index = 3;
                break;
            }
            result = script::IFlowRecept::RESULT_DONE;
            break;
        }
        break;
    case BRANCH_100:
        if (node.GetParam() == 0) {
            SvPlayerUnk8D84* data = Func51D0E8();
            if (!data->unk_0x6C.IsEmpty()) {
                s32 value;
                Func757984(data, &value);
                value--;
                *index = value;
                if (static_cast<u32>(value) <= 7) {
                    result = script::IFlowRecept::RESULT_DONE;
                }
            }
        }
        break;
    case BRANCH_102:
        if (node.GetParam() == 0) {
            // the personality of the first villager of the data (the female ones first)
            switch (Func2FE510(Func51D0E8()->GetMini(0))) {
            case 0:
                *index = 4;
                break;
            case 1:
                *index = 5;
                break;
            case 2:
                *index = 6;
                break;
            case 3:
                *index = 7;
                break;
            case 4:
                *index = 0;
                break;
            case 5:
                *index = 1;
                break;
            case 6:
                *index = 2;
                break;
            case 7:
                *index = 3;
                break;
            }
            result = script::IFlowRecept::RESULT_DONE;
        }
        break;
    }
    return result;
}

// 0x0063BDC8
s32 AcNpcNml::TalkRcpt::BranchQ06BOpen(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = RESULT_NONE;
    switch (node.GetId()) {
    case BRANCH_35: {
        SvPlayer* player = PlayerGetOwnSvPlayer();
        *index = 1;
        if (player != NULL && GetBellsInPockets(&player->inventory) >= m_Work.item.itemId) {
            *index = 0;
        }
        result = RESULT_DONE;
        break;
    }
    case BRANCH_96:
        switch (node.GetParam()) {
        case 0:
            *index = m_Work.values[6] != 0;
            result = RESULT_DONE;
            break;
        case 1:
            if (Func51D0E8()->unk_0x8 != 7) {
                *index = 1;
            } else {
                *index = 0;
            }
            result = RESULT_DONE;
            break;
        case 2: {
            SvNpc* npc = GetSvNpc();
            SvPlayer* player = PlayerGetOwnSvPlayer();
            *index = 1;
            if (player != NULL && npc != NULL && npc->npc.GetNpcGender() == (player->playerInfo.playerData.gender & 1)) {
                *index = 0;
            }
            result = RESULT_DONE;
            break;
        }
        }
        break;
    case BRANCH_100:
        if (node.GetParam() == 0) {
            SvPlayerUnk8D84* data = Func51D0E8();
            if (!data->unk_0x6C.IsEmpty()) {
                s32 value;
                Func757984(data, &value);
                value--;
                *index = value;
                if (static_cast<u32>(value) <= 7) {
                    SvPlayerUnk8D84* data2 = Func51D0E8();
                    SvFgName item = PickVillagerGift(2, NULL, 0);
                    data2->unk_0x70 = item;
                    SetItemWord(&item, 1);
                    result = RESULT_DONE;
                }
            }
        }
        break;
    }
    return result;
}

// 0x0063BF90
s32 AcNpcNml::TalkRcpt::BranchQ12Sign(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = RESULT_NONE;
    if (node.GetId() == BRANCH_96) {
        const u32 param = node.GetParam();
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL) {
            SvPlayerUnk8E08* data = &player->unk_0x8E08;
            switch (param) {
            case 0:
                *index = !Func7583DC(data, m_pNpc);
                result = RESULT_DONE;
                break;
            case 1:
                *index = !Func758230(data, m_pNpc);
                result = RESULT_DONE;
                break;
            case 2: {
                data->Func5BDA70(static_cast<AcNpcNml*>(m_pNpc));
                const s32 value = Func7580CC(data);
                const s32 count = Func758020(data);
                *index = value < count;
                result = RESULT_DONE;
                break;
            }
            }
        }
    }
    return result;
}

// 0x0063C068
s32 AcNpcNml::TalkRcpt::EventApproach(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = RESULT_NONE;
    if (node.GetId() != EVENT_MESSAGE) {
        return result;
    }
    if (IFlowRecept::IsFirstCall()) {
        m_Unknown2D2 &= ~1;
    }
    u16 low;
    u16 high;
    node.GetParams(&low, &high);
    if (low != 0) {
        return result;
    }
    if (m_Work.approach.kind != 0) {
        // the topic is chosen: its message
        const s32 kind = m_Work.approach.kind - 1;
        if (kind == APPROACH_B_NICKNAME) {
            return RESULT_DONE;
        }
        if (IFlowRecept::GetOwner() == NULL) {
            return result;
        }
        script::FlowSeq* seq = IFlowRecept::GetOwner()->GetCurrent();
        if (seq == NULL) {
            return result;
        }
        if (m_Unknown2D2 & 1) {
            return m_pHook == NULL ? RESULT_DONE : RESULT_WAIT;
        }
        sead::FixedSafeString<32> file;
        file.format("%s", s_ApproachFiles[kind]);
        result = seq->StartMessage(file, -1);
        if (result != RESULT_DONE) {
            return result;
        }
        m_Unknown2D2 |= 1;
        return RESULT_WAIT;
    }

    m_Unknown2D0 = 11;
    SvNpc* npc = GetSvNpc();
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (npc == NULL || player == NULL) {
        return result;
    }
    SvNpcHomeHistory* history = Func30A1C4(npc, &player->playerInfo);
    if (history == NULL) {
        return result;
    }
    AcNpc* actor = m_pNpc;
    if (actor == NULL) {
        return result;
    }

    // a random topic of the ones that are possible (three tries)
    BitSet32 kinds;
    kinds.Init(APPROACH_NUM, true);
    s32 kind = APPROACH_NUM;
    for (s32 i = 0; i < APPROACH_TRIES; i++) {
        bool isOk = true;
        const s32 k = kinds.PickRandom();
        switch (k) {
        case APPROACH_A_LETTER:
            isOk = npc->Func11A60C(player);
            break;
        case APPROACH_A_ALWAYS:
            break;
        case APPROACH_B_HABIT:
            isOk = npc->unk_0x2517 == 0;
            break;
        case APPROACH_B_GREETING:
            isOk = history->unk_0xB7_5 == 0;
            break;
        case APPROACH_B_NICKNAME: {
            m_Work.approach.pHistory = NULL;
            if (history->unk_0xBA_7) {
                if (history->unk_0xB7_1 != 0) {
                    isOk = false;
                } else {
                    m_Work.approach.unk_0x6 = 1;
                }
                break;
            }
            // the record of another villager with a nickname for the player
            const SvNpcHomeHistory* nicknameHistory = NULL;
            SvNpc* npcs = GetGardenData()->GetNpcData()->villagers.npcs;
            for (s32 j = 0; j < VILLAGER_NUM; j++) {
                SvNpc* other = static_cast<SvNpc*>(event::Func300928(npcs, j));
                if (other == NULL) {
                    continue;
                }
                const SvNpcHomeHistory* otherHistory = Func309D90(other, &player->playerInfo);
                if (otherHistory == NULL || !otherHistory->unk_0xBA_7) {
                    continue;
                }
                const u32 value = otherHistory->unk_0xB7_1;
                if (value == 0) {
                    break;
                }
                if (value >= NICKNAME_CLEARED) {
                    isOk = false;
                    break;
                }
                if (history->unk_0xB6_7) {
                    script::WordCPtrSv otherName(otherHistory->unk_0x50, NICKNAME_LENGTH);
                    script::WordCPtrSv name(history->unk_0x50, NICKNAME_LENGTH);
                    if (script::IsEqualWord(&name, &otherName)) {
                        isOk = false;
                        break;
                    }
                }
                nicknameHistory = otherHistory;
                break;
            }
            if (isOk) {
                if (nicknameHistory != NULL) {
                    m_Work.approach.pHistory = nicknameHistory;
                    m_Work.approach.unk_0x6 = 0;
                } else {
                    m_Work.approach.unk_0x6 = 1;
                }
            }
            break;
        }
        case APPROACH_B_REQUEST: {
            // a public works project of the personality (or 72..79) that is not unlocked yet
            const u32 personality = Func2FE510(npc);
            if (personality >= 8 || !GetGardenPlus()->data.townData.townFlags.unk_0x9_3 ||
                !player->playerFlags.playerSetNameAndTownName || player->unk_0x8F77.unk_0x1B_4) {
                isOk = false;
                break;
            }
            m_Work.approach.pwp = 0;
            SvStrcData* strc = &GetGardenPlus()->data.strcData;
            BitSet32 pwps;
            pwps.Init(16, false);
            u8 pwp = s_RequestPwps[personality];
            for (u32 j = 0; j < 8; j++, pwp++) {
                if (!strc->IsPwpUnlocked(static_cast<SvPwpUnlockId>(pwp)) &&
                    (static_cast<u32>(Func5CAEE0(pwp) - 15) > 5 || Func6CB870())) {
                    pwps.Add(j);
                }
            }
            pwp = 72;
            for (u32 j = 0; j < 8; j++, pwp++) {
                if (!strc->IsPwpUnlocked(static_cast<SvPwpUnlockId>(pwp)) &&
                    (static_cast<u32>(Func5CAEE0(pwp) - 15) > 5 || Func6CB870())) {
                    pwps.Add(j + 8);
                }
            }
            if (pwps.count == 0) {
                isOk = false;
                break;
            }
            const u32 n = pwps.PickRandom();
            m_Work.approach.pwp = n >= 8 ? n + 64 : n + s_RequestPwps[personality];
            break;
        }
        case APPROACH_C_PRESENT:
            if (static_cast<AcNpcNml*>(actor)->vf_0x190()) {
                isOk = false;
            } else {
                isOk = player->inventory.FindEmptySlot() >= 0;
            }
            break;
        case APPROACH_C_SELL:
            if (static_cast<AcNpcNml*>(actor)->vf_0x190() || player->inventory.FindEmptySlot() < 0 ||
                player->pocketMoney.Get() < APPROACH_SELL_MONEY) {
                isOk = false;
            }
            break;
        case APPROACH_C_TRADE:
        case APPROACH_C_WANT: {
            if (static_cast<AcNpcNml*>(actor)->vf_0x190()) {
                isOk = false;
                break;
            }
            // an item of the pockets the villager wants
            bool isDummyFtrBlocked = false;
            bool isInsectBlocked = false;
            bool isFishBlocked = false;
            SvPlayer* current = PlayerGetOwnSvPlayer();
            if (current != NULL && npc != NULL) {
                const SvPlayerUnk8D4C* entry = Func76EC30(current, npc);
                if (entry != NULL && entry->unk_0x9 == 0) {
                    if (entry->unk_0xE < 3) {
                        isInsectBlocked = true;
                    } else {
                        isFishBlocked = true;
                    }
                } else {
                    const SvPlayerUnk8D6C* entry2 = Func76ED18(current, npc);
                    if (entry2 != NULL && entry2->unk_0x9 == 0) {
                        isDummyFtrBlocked = true;
                    }
                }
            }
            isOk = false;
            for (u32 j = 0; j < POCKET_SLOT_NUM; j++) {
                const SvFgName* item = player->inventory.GetItem(j, NULL);
                if (item->IsEmpty() || !item->IsUsual() || player->inventory.GetAppearance(j) != 0) {
                    continue;
                }
                if (IsApproachItem(item, isFishBlocked, isInsectBlocked, isDummyFtrBlocked, history)) {
                    isOk = true;
                    break;
                }
            }
            break;
        }
        default:
            isOk = false;
            break;
        }
        if (isOk) {
            kind = k;
            break;
        }
        kinds.Remove(k);
    }
    if (kind >= APPROACH_NUM) {
        kind = APPROACH_A_ALWAYS;
    }

    m_Work.approach.kind = kind + 1;
    if (kind == APPROACH_B_NICKNAME) {
        // (NNPC_ApB_Nickname follows)
        m_Unknown2D0 = 0;
        return RESULT_DONE;
    }
    if (IFlowRecept::GetOwner() == NULL) {
        return result;
    }
    script::FlowSeq* seq = IFlowRecept::GetOwner()->GetCurrent();
    if (seq == NULL) {
        return result;
    }
    sead::FixedSafeString<32> file;
    file.format("%s", s_ApproachFiles[kind]);
    if (kind == APPROACH_B_REQUEST) {
        SvPlayer* current = SvGetCurrentPlayer();
        if (current != NULL) {
            current->unk_0x8F77.unk_0x1B_4 = 1;
        }
        const u8 pwp = m_Work.approach.pwp;
        GetGardenData()->strcData.UnlockPwp(static_cast<SvPwpUnlockId>(pwp));
        const u8 publicWork = Func5CAEE0(pwp);
        if (publicWork == 0) {
            return seq->StartMessage(file, 1);
        }
        SetPublicWorkWord(publicWork, 0);
    } else if (kind >= APPROACH_C_PRESENT) {
        Func637350(kind - APPROACH_C_PRESENT, 0);
    }
    return seq->StartMessage(file, -1);
}

// 0x0063C9BC
s32 AcNpcNml::TalkRcpt::EventApBNickname(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = RESULT_NONE;
    if (node.GetId() != EVENT_MESSAGE) {
        return result;
    }
    u16 low;
    u16 high;
    node.GetParams(&low, &high);
    switch (low) {
    case 0: {
        // the nickname is kept in the record (high: it is a new one)
        SvNpcHomeHistory* history = GetHomeHistory();
        if (history == NULL) {
            break;
        }
        script::WordPtrSv nickname(history->unk_0x50, NICKNAME_LENGTH);
        static_cast<script::IWord&>(nickname).Copy(m_Word28C);
        if (high != 0) {
            history->unk_0xBA_7 = 0;
            history->unk_0xB6_7 = 1;
            m_Work.approach.unk_0x6 = 1;
            script::TalkPhrase* phrase = GetPhrase();
            if (phrase != NULL) {
                phrase->ClearWord238();
            }
        } else {
            GetGardenData()->GetNpcData()->villagers.Func110DD4();
            history->unk_0xBA_7 = 1;
            history->unk_0xB6_7 = 0;
            history->unk_0xB7_1 = NICKNAME_CLEARED;
        }
        result = RESULT_DONE;
        break;
    }
    case 1: {
        // a new nickname that passes the check of the texts
        result = RESULT_WAIT;
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player == NULL) {
            break;
        }
        SvNpc* npc = GetSvNpc();
        if (npc == NULL) {
            break;
        }
        const u32 base = s_NicknameBases[Func2FE510(npc)];
        switch (GetEventState()) {
        case 0: {
            // the nicknames of the gender of the player
            BitSet32 nicknames;
            nicknames.Init(NICKNAME_NUM, true);
            if (player->playerInfo.playerData.gender & 1) {
                for (u32 i = 4; i < 7; i++) {
                    nicknames.Remove(i);
                }
            } else {
                for (u32 i = 7; i < NICKNAME_NUM; i++) {
                    nicknames.Remove(i);
                }
            }
            m_Work.approach.nicknames = nicknames.bits;
            NextEventState();
            static_cast<script::IWord&>(g_PreviousNickname).Clear();
            SvNpcHomeHistory* history = GetHomeHistory();
            if (history != NULL) {
                script::WordCPtrSv previous(history->unk_0x50, NICKNAME_LENGTH);
                static_cast<script::IWord&>(g_PreviousNickname).Copy(previous);
            }
        }
            // fallthrough
        case 1: {
            script::StrMgr* mgr = script::StrMgr::s_pInstance;
            if (mgr == NULL) {
                break;
            }
            script::WordFix<9> name;
            MakePlayerName(&name, player->playerInfo.playerData.playerName, player->playerInfo.playerData.gender & 1);
            BitSet32 nicknames;
            nicknames.Init(NICKNAME_NUM, true);
            nicknames.SetBits(m_Work.approach.nicknames);
            if (nicknames.count <= 0) {
                // (all nicknames were tried: no fallback, the event keeps waiting)
                break;
            }
            while (nicknames.count > 0) {
                const s32 i = nicknames.PickRandom();
                nicknames.Remove(i);
                if (mgr->MakeNickname(&m_Word28C, base + i, &name) &&
                    !script::IsEqualWord(&m_Word28C, &g_PreviousNickname)) {
                    m_TextCheck.Begin(&m_Word28C);
                    NextEventState();
                    m_Work.approach.nicknames = nicknames.bits;
                    return result;
                }
            }
            // none is new: the previous one
            static_cast<script::IWord&>(m_Word28C).Copy(g_PreviousNickname);
            script::TalkPhrase* phrase = GetPhrase();
            if (phrase != NULL) {
                phrase->ClearWord238();
                return RESULT_DONE;
            }
            m_TextCheck.Begin(&m_Word28C);
            NextEventState();
            m_Work.approach.nicknames = nicknames.bits;
            break;
        }
        case 2:
            if (!m_TextCheck.Update()) {
                break;
            }
            if (!m_TextCheck.IsOk()) {
                SetEventState(1);
                break;
            }
            {
                script::TalkPhrase* phrase = GetPhrase();
                if (phrase != NULL) {
                    phrase->ClearWord238();
                    result = RESULT_DONE;
                }
            }
            break;
        }
        break;
    }
    case 2: {
        static_cast<script::IWord&>(m_Word28C).Clear();
        script::TalkPhrase* phrase = GetPhrase();
        if (phrase != NULL) {
            phrase->ClearWord238();
        }
        result = RESULT_DONE;
        break;
    }
    }
    return result;
}

// 0x0063CE9C slot 0x10C | virtual slot, introduced by NpcTalkRecept
void AcNpcNml::TalkRcpt::vf_0x10C(const Event* event)
{
    NpcTalkRecept::vf_0x10C(event);
    const sead::FixedSafeString<32>* name = GetFlowName();
    if (name == NULL) {
        return;
    }
    SlotEventFunc func = s_Slot10CTable.Find(name->getCString());
    if (func != NULL) {
        (this->*func)(event);
    }
}

// 0x0063CF70 (name is ours)
void AcNpcNml::TalkRcpt::Q02GiveReward(SvPlayerUnk8D5C* request, s32 reaction, const SvFgName* item)
{
    SvNpcHomeHistory* history = GetHomeHistory();
    if (history == NULL) {
        return;
    }
    u32 kind = request->unk_0xE;
    if (kind >= 4) {
        kind = 0;
    } else if ((kind == 1 || kind == 2) && (reaction == 2 || reaction == 3)) {
        // the requested item or another one
        SvFgName requested(static_cast<SvFgName::ID>(request->unk_0xC));
        reaction = Func2FE704(&requested, item) ? 2 : 3;
    }
    s32 value = s_Q02GiveValues[kind][reaction];
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL) {
        SvPlayerUnk8D5C* current = &player->unk_0x8D5C;
        if (current->unk_0xE == 1 || current->unk_0xE == 2) {
            SvFgName requested(static_cast<SvFgName::ID>(current->unk_0xC));
            requested.ToPerfectFruit();
            if (requested.IsName(m_Work.q02.itemId)) {
                value = 3;
            }
        }
    }
    SvNpc* npc = GetSvNpc();
    if (npc != NULL) {
        npc->Func112FB0(value, 0, 1);
    }
    SvFgName reward;
    if (value == 2) {
        reward = PickVillagerGift(1, NULL, 0);
    } else if (value == 3) {
        reward = PickVillagerGift(0, history, npc->npc.villagerId);
    } else {
        reward = PickVillagerGift(2, NULL, 0);
    }
    m_Work.q02.rewardId = reward.GetFgNameId();
    if (value > 0) {
        SvAddActivity(SV_ACTIVITY_VILLAGER_FAVOR, 1);
        AddBadgeValue(SV_BADGE_VALUE_VILLAGER_FAVOR, 1);
    }
    request->unk_0x9 = 2;
    SetItemWord(&reward, 1);
}

// 0x0063D1C8
void AcNpcNml::TalkRcpt::NumberQ10Req(script::WordNumDigit* number, s32 digits, u32 index)
{
    if (index == 0) {
        number->Func312CD4(Func757BEC(&GetGardenPlus()->data.npcData.villagers.unk_0x173EC), digits, 10, 4);
    } else if (index == 1) {
        number->Func5E3D08(GetGardenPlus()->data.npcData.villagers.unk_0x173EC.unk_0x5A[0]);
    }
}

// 0x0063D234
void AcNpcNml::TalkRcpt::NumberQ12(script::WordNumDigit* number, s32 digits, u32 index)
{
    if (index != 0) {
        return;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL) {
        number->Func312CD4(Func758020(&player->unk_0x8E08), digits, 10, 4);
    }
}

// 0x0063D280 slot 0xB8
void AcNpcNml::TalkRcpt::GetWord198(script::IWord* word)
{
    bool hasName;
    {
        script::WordCPtr name = BsNameWindow::GetName();
        hasName = !name.IsEmpty();
    }
    if (hasName) {
        // NNPC_ApB_Greeting: the greeting the player entered is kept in the record
        const sead::FixedSafeString<32>* file = GetMessageFile();
        if (file != NULL && file->include(sead::SafeStringBase<char>("_ApB_Greeting"))) {
            {
                script::WordCPtr name = BsNameWindow::GetName();
                word->Copy(name);
            }
            SvNpcHomeHistory* history = GetHomeHistory();
            if (history != NULL) {
                script::WordPtrSv greeting(history->unk_0x2E, 17);
                {
                    script::WordCPtr name = BsNameWindow::GetName();
                    static_cast<script::IWord&>(greeting).Copy(name);
                }
                history->unk_0xB7_0 = 1;
                history->unk_0xB7_5 = 14;
                BsNameWindow::ClearName();
            }
            return;
        }
    }
    SvNpcHomeHistory* history = GetHomeHistory();
    if (history == NULL || !history->unk_0xB7_0) {
        return;
    }
    script::WordCPtrSv greeting(history->unk_0x2E, 17);
    word->Copy(greeting);
}

// 0x0063D424 slot 0xCC
s32 AcNpcNml::TalkRcpt::GetBranch10_23(const script::Tag* tag)
{
    // the item the villager holds (SvNpc::unk_0x8E6) is the tool of the index
    u8 index;
    u16 labels[2];
    tag->GetArgs(&index, labels, 2);
    SvNpc* npc = GetSvNpc();
    if (npc != NULL) {
        if (!npc->unk_0x8E6.IsEmpty()) {
            u32 kind;
            switch (index) {
            case 0:
                kind = item::KIND_SHOVEL;
                break;
            case 1:
                kind = item::KIND_NET;
                break;
            case 2:
                kind = item::KIND_ROD;
                break;
            case 3:
                kind = item::KIND_WATERING_CAN;
                break;
            case 4:
                kind = item::KIND_UMBRELLA;
                break;
            default:
                return labels[1];
            }
            return labels[npc->unk_0x8E6.GetKind() != kind];
        }
    }
    return labels[1];
}

// 0x0063D4F4
bool AcNpcNml::TalkRcpt::Func63D4F4(u32 index)
{
    if (index >= PLACE_INDEX_NUM) {
        return false;
    }
    m_Work.place.kind = PLACE_KIND_NONE;
    SvNpc* npc = GetSvNpc();
    SvPlayer* player = SvGetCurrentPlayer();
    if (npc == NULL || player == NULL) {
        return false;
    }
    if (static_cast<s32>(index) < PLACE_LAYOUT_ITEM_NUM) {
        FgDataItem items[PLACE_LAYOUT_ITEM_NUM];
        Func318FDC(items, sizeof(items), npc->roomLayout);
        const FgDataItem* item = &items[index];
        u32 kind;
        if (item->id == ROOM_LAYOUT_ID_UNKNOWN_6000) {
            kind = 1;
        } else if (item->id == ROOM_LAYOUT_ID_UNKNOWN_6001) {
            kind = 3;
        } else if (item->id == ROOM_LAYOUT_ID_UNKNOWN_6002) {
            kind = 0;
        } else if (item->id == ROOM_LAYOUT_ID_UNKNOWN_6003) {
            kind = 2;
        } else {
            kind = PLACE_KIND_NONE;
        }
        if (!ftr::CanPlaceInNpcHouse(&player->unk_0x8D6C.unk_0xC, item->x, item->z, kind)) {
            return false;
        }
        m_Work.place.x = item->x;
        m_Work.place.z = item->z;
        m_Work.place.kind = kind;
    } else {
        s32 x, z, kind;
        if (!npc->Func11AC64(&x, &z, &kind, index, true)) {
            return false;
        }
        m_Work.place.x = x;
        m_Work.place.z = z;
        m_Work.place.kind = kind;
    }
    return true;
}

// 0x0063D64C (name is ours)
void AcNpcNml::TalkRcpt::SwapShirt()
{
    if (m_Work.shirt.step == 0) {
        u8 packet[4]; // (declared up here so that it does not reuse the stack slot of old)
        SvPlayerUnk8D84* data = Func51D0E8();
        SvNpc* npc = GetSvNpc();
        if (npc != NULL) {
            {
                const SvFgName old(npc->shirt);
                m_Work.shirt.itemId = old.GetFgNameId();
            }
            npc->shirt = data->unk_0x6C;
            if (m_pNpc != NULL) {
                if (Func335800(packet, &data->unk_0x6C, static_cast<AcNpcNml*>(m_pNpc)->m_VillagerIndex)) {
                    Func7D2040(4, packet);
                }
            }
        }
        data->Func5BEC50(3);
        m_Work.shirt.isWorn = true;
        m_ItemCtrl.m_Item = data->unk_0x6C;
        m_ItemCtrl.m_Wrap = 0;
    } else if (m_Work.shirt.step == 1) {
        Func51D0E8()->Func5BEC50(4);
        SvFgName item(static_cast<SvFgName::ID>(m_Work.shirt.itemId));
        if (item.Func30F704()) {
            item.Func304EA0(1, static_cast<AcNpcNml*>(m_pNpc)->m_VillagerIndex, 0);
        }
        m_ItemCtrl.m_Item = item;
        m_ItemCtrl.m_Wrap = 0;
        m_Work.shirt.isWorn = false;
        SvNpc* npc = GetSvNpc();
        if (npc != NULL) {
            npc->shirt = item;
            if (m_pNpc != NULL) {
                u8 packet[4];
                if (Func335800(packet, &item, static_cast<AcNpcNml*>(m_pNpc)->m_VillagerIndex)) {
                    Func7D2040(4, packet);
                }
            }
        }
    }
}

// 0x0063D804
bool AcNpcNml::TalkRcpt::Func63D804(s32* outA, s32* outB, s32 base)
{
    SvNpc* npc = GetSvNpc();
    if (npc == NULL) {
        return false;
    }
    SvNpcData* data = &GetGardenPlus()->data.npcData;
    u32 index;
    if (IsSickVillager(data->villagers.npcs, npc) && data->villagers.sickness.daysLeft < 3) {
        index = 0;
    } else if (npc->Func11A1E0()) {
        index = 1;
    } else {
        const s32 days = Func758C90(&npc->date2, time::GetCurrentDate(), 1);
        if (days < 7) {
            index = 2;
        } else if (days < 14) {
            index = 3;
        } else if (days < 30) {
            index = 4;
        } else {
            index = 5;
        }
    }
    *outA = s_Ranges[index][0] + base;
    *outB = s_Ranges[index][1] + base;
    return true;
}

// 0x0063D8F4
s32 AcNpcNml::TalkRcpt::BranchApproach(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = RESULT_NONE;
    AcNpcNml* actor = static_cast<AcNpcNml*>(m_pNpc);
    SvNpcHomeHistory* history = NULL;
    if (PlayerGetOwnSvPlayer() != NULL && actor->m_pSvNpc != NULL) {
        history = Func30A1C4(actor->m_pSvNpc, &PlayerGetOwnSvPlayer()->playerInfo);
    }
    const bool isOut = actor->GetIndex() == PROC_AC_NPC_OUT && history != NULL;
    if (node.GetId() != BRANCH_96) {
        return result;
    }
    switch (node.GetParam()) {
    case 0:
        *index = actor->vf_0x17C() ? 0 : 1;
        result = RESULT_DONE;
        break;
    case 1:
        if (isOut && actor->m_pSvNpc->Func11AFA0(&PlayerGetOwnSvPlayer()->playerInfo)) {
            history->unk_0xB8_1 = true;
            *index = 0;
        } else {
            *index = 1;
        }
        result = RESULT_DONE;
        break;
    case 2: {
        *index = 1;
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (isOut && player != NULL && !player->unk_0x8F77.unk_0x11_0 && Func2FF638(100) < 20 &&
            netgame::GetNetgameType() != netgame::TYPE_DREAM && PlayerGetOwnSvPlayer() != NULL) {
            switch (g_Unk954F88) {
            case 2:
                if (GetSvNpc()->npc.GetNpcGender() == (player->playerInfo.playerData.gender & 1)) {
                    *index = 0;
                }
                break;
            case 4:
                if (GetSvNpc()->npc.GetNpcGender() != (player->playerInfo.playerData.gender & 1)) {
                    *index = 0;
                }
                break;
            case 6:
                if (player->inventory.FindEmptySlot() >= 0) {
                    *index = 0;
                }
                break;
            }
        }
        result = RESULT_DONE;
        break;
    }
    case 3: {
        *index = 1;
        result = RESULT_DONE;
        if (!isOut || !Func761E98()) {
            break;
        }
        NpcNmlRecord* record = actor->m_pRecord;
        if (record == NULL || record->unk_0x24 == RECORD_TOPIC_NONE) {
            break;
        }
        u32 topic = APPROACH_TOPIC_NONE;
        switch (record->unk_0x24) {
        case 18:
            if (!Func761A88()) {
                return result;
            }
            topic = APPROACH_TOPIC_UNKNOWN_1;
            break;
        case 0:
            if (netgame::IsMultiPlayer()) {
                return result;
            }
            topic = APPROACH_TOPIC_UNKNOWN_2;
            break;
        case 6: {
            const u32 value = Func5BE63C(actor->m_VillagerIndex);
            if (Func5BE604(value) != 5) {
                return result;
            }
            record = actor->m_pRecord;
            if (record == NULL) {
                return result;
            }
            record->unk_0x24 = value;
            if (!Func761D7C()) {
                record->unk_0x24 = 6;
                return result;
            }
            topic = APPROACH_TOPIC_UNKNOWN_3;
            break;
        }
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            if (!Func761D7C()) {
                return result;
            }
            topic = APPROACH_TOPIC_UNKNOWN_3;
            break;
        case 5:
            topic = APPROACH_TOPIC_UNKNOWN_4;
            break;
        case 2:
            if (netgame::IsMultiPlayer()) {
                return result;
            }
            topic = APPROACH_TOPIC_UNKNOWN_5;
            break;
        case 14:
        case 15:
            if (!Func761C8C(record->unk_0x24 == 15)) {
                return result;
            }
            topic = APPROACH_TOPIC_UNKNOWN_6;
            break;
        case 16:
        case 17: {
            if (!Func762ACC(record->unk_0x24 == 17)) {
                return result;
            }
            SvPlayer* player = PlayerGetOwnSvPlayer();
            AcNpcNml* npc = static_cast<AcNpcNml*>(m_pNpc);
            if (player == NULL || npc == NULL) {
                return result;
            }
            SvPlayerUnk8DFA* data = &player->unk_0x8DFA;
            if (data->Func309DC8() && data->unk_0x9 != 3) {
                return result;
            }
            if (player->filledWithFF.villagerIds[3] == npc->m_Info.villager.id) {
                return result;
            }
            if (npc->m_pSvNpc == NULL || npc->m_pSvNpc->unk_0x250F != 0) {
                return result;
            }
            topic = APPROACH_TOPIC_UNKNOWN_7;
            break;
        }
        case 3:
            if (!Func762990()) {
                return result;
            }
            topic = APPROACH_TOPIC_UNKNOWN_8;
            break;
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
            if (!Func5BD720(PlayerGetOwnSvPlayer())) {
                return result;
            }
            topic = APPROACH_TOPIC_UNKNOWN_9;
            break;
        case 4:
            if (!Func761758()) {
                return result;
            }
            topic = APPROACH_TOPIC_UNKNOWN_10;
            break;
        }
        if (topic != APPROACH_TOPIC_NONE) {
            m_Unknown2D0 = topic;
            *index = 0;
        }
        break;
    }
    case 5: {
        *index = 1;
        result = RESULT_DONE;
        SvNpc* npc = actor->m_pSvNpc;
        if (npc == NULL) {
            break;
        }
        const SvPersonalId* person = Func11ABE0(npc, &SvGetCurrentPlayer()->playerInfo);
        if (person == NULL) {
            break;
        }
        *index = 0;
        SetPlayerWord(person, 0);
        history->unk_0xBC_3 = 1;
        break;
    }
    }
    return result;
}

// 0x0063DE3C
s32 AcNpcNml::TalkRcpt::BranchQ03GiveC(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = RESULT_NONE;
    if (node.GetId() != BRANCH_96) {
        return result;
    }
    switch (node.GetParam()) {
    case 1:
        *index = m_Work.letter.unk_0x2 != 0 ? 0 : 1;
        result = RESULT_DONE;
        break;
    case 2:
        *index = m_Work.letter.unk_0x2 != 2 ? 0 : 1;
        result = RESULT_DONE;
        break;
    case 3: {
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player != NULL && player->inventory.FindEmptySlot() >= 0) {
            *index = 0;
        } else {
            // the pockets are full: the player goes into the time capsule
            *index = 1;
            (Func5BBD70(&GetGardenData()->GetNpcData()->villagers.unk_0x17448, m_Work.letter.index))->Func5BA178(&player->playerInfo);
            SvAddActivity(SV_ACTIVITY_VILLAGER_FAVOR, 1);
            AddBadgeValue(SV_BADGE_VALUE_VILLAGER_FAVOR, 1);
        }
        result = RESULT_DONE;
        break;
    }
    case 4:
        *index = m_Work.letter.unk_0x4 != 0;
        result = RESULT_DONE;
        break;
    }
    return result;
}

// 0x0063DF64
s32 AcNpcNml::TalkRcpt::BranchQ06BCloth(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = RESULT_NONE;
    switch (node.GetId()) {
    case BRANCH_96:
        if (node.GetParam() != 0) {
            return result;
        }
        *index = Func51D0E8()->unk_0x8 == 7 ? 0 : 1;
        break;
    case BRANCH_97: {
        if (node.GetParam() != 0) {
            return result;
        }
        SvPlayerUnk8D84* data = Func51D0E8();
        SvNpcRef* mini1 = data->GetMini(0);
        const s32 value = Func51D814(mini1, data->GetMini(1));
        if (value == 0) {
            *index = 0;
        } else if (value == 1) {
            *index = 1;
        } else {
            *index = 2;
        }
        break;
    }
    case BRANCH_100: {
        const u32 param = node.GetParam();
        if (param == 0) {
            SvPlayerUnk8D84* data = Func51D0E8();
            const SvFgName item(data->unk_0x6C);
            *index = 3;
            SvNpc* npc = GetSvNpc();
            if (npc == NULL) {
                return RESULT_DONE;
            }
            const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc->npc.villagerId);
            if (entry == NULL) {
                return RESULT_DONE;
            }
            bool isLook = false;
            u32 fashion = 0;
            const u8 look = entry->unk6;
            if (Func769828(&item) == look || Func7699C0(&item) == look) {
                isLook = true;
                data->Func5BEC34(4);
            }
            const u32 value = Func769284(&item);
            if (entry->fashionLooks[0] == value) {
                fashion = 1;
                data->Func5BEC34(4);
            } else if (entry->fashionLooks[1] == value) {
                fashion = 2;
                data->Func5BEC34(3);
            }
            if (isLook != true) {
                if (fashion == 0) {
                    *index = 3;
                } else if (fashion == 1) {
                    *index = 2;
                } else if (fashion == 2) {
                    *index = 5;
                }
            } else {
                if (fashion == 0) {
                    *index = 1;
                } else if (fashion == 1) {
                    *index = 0;
                } else if (fashion == 2) {
                    *index = 4;
                }
            }
            return RESULT_DONE;
        }
        if (param != 1) {
            return result;
        }
        SvPlayerUnk8D84* data = Func51D0E8();
        SvNpcRef* mini1 = data->GetMini(0);
        SvNpcRef* mini2 = data->GetMini(1);
        *index = Func51D814(mini1, mini2) * 2;
        if (mini1->GetNpcGender() != mini2->GetNpcGender()) {
            *index = *index + 1;
        }
        break;
    }
    case BRANCH_102:
        if (node.GetParam() != 0) {
            return result;
        }
        switch (Func2FE510(Func51D0E8()->GetMini(0))) {
        case 0:
            *index = 4;
            break;
        case 1:
            *index = 5;
            break;
        case 2:
            *index = 6;
            break;
        case 3:
            *index = 7;
            break;
        case 4:
            *index = 0;
            break;
        case 5:
            *index = 1;
            break;
        case 6:
            *index = 2;
            break;
        case 7:
            *index = 3;
            break;
        }
        break;
    default:
        return result;
    }
    return RESULT_DONE;
}

// 0x0063E2D8
s32 AcNpcNml::TalkRcpt::BranchQ11After(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = RESULT_NONE;
    if (node.GetId() != BRANCH_96) {
        return result;
    }
    const u32 param = node.GetParam();
    SvNpcSickness* data = &GetGardenPlus()->data.npcData.villagers.sickness;
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL) {
        return result;
    }
    switch (param) {
    case 0: {
        const SvPersonalId* person = &player->playerInfo;
        *index = data->IsUnrewardedGiver(person) ^ 1;
        SvNpcHomeHistory* history = GetHomeHistory();
        if (history != NULL) {
            history->unk_0xBC_4 = 1;
            if (*index == 0) {
                const SvFgName item = data->GetReward(person, history);
                m_Work.q11.itemId = item.GetFgNameId();
                SetItemWord(&item, 0);
            }
        }
        result = RESULT_DONE;
        break;
    }
    case 1:
        *index = data->IsVisitor(&player->playerInfo) ^ 1;
        result = RESULT_DONE;
        break;
    case 2: {
        const SvPersonalId* person = &player->playerInfo;
        if (!data->HasOtherGiver(person)) {
            *index = 1;
        } else {
            *index = 0;
            SetPlayerWord(reinterpret_cast<const SvPersonalId*>(data->PickOtherGiver(person)), 0);
        }
        result = RESULT_DONE;
        break;
    }
    }
    return result;
}

// 0x0063E454
s32 AcNpcNml::TalkRcpt::EventReMoveout(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = RESULT_NONE;
    if (node.GetId() != EVENT_MESSAGE) {
        return result;
    }
    u16 low;
    u16 high;
    node.GetParams(&low, &high);
    if (low != 0) {
        return result;
    }
    SvNpc* npc = GetSvNpc();
    SvNpcHomeHistory* history = GetHomeHistory();
    if (npc != NULL && history != NULL) {
        npc->status.unk_0x1_1 = 1;
        npc->Func113480();
        history->unk_0xBC_5 = 1;
        history->unk_0xB8_2 = 1;
        u8 packet[4];
        packet[0] = static_cast<AcNpcNml*>(m_pNpc)->m_VillagerIndex;
        Func7D2150(4, packet);
    }
    return RESULT_DONE;
}

// 0x0063E524 (name is ours)
void AcNpcNml::TalkRcpt::SetupQ02Item(u32 kind, const u8* fruits)
{
    m_Work.q02.itemId = SvFgName::NAME_EMPTY;
    m_Work.q02.kind = kind;
    if (kind == 0) {
        return;
    }
    if ((kind == 1 || kind == 2) && fruits != NULL && *fruits != 0) {
        const BitSet32 set(Q02_FRUIT_NUM, *fruits);
        const u32 i = set.PickRandom();
        if (i < Q02_FRUIT_NUM) {
            m_Work.q02.itemId = s_Q02Fruits[i];
            const SvFgName item(static_cast<SvFgName::ID>(s_Q02Fruits[i]));
            SetItemWord(&item, 0);
        }
    }
}

// 0x0063E5C0
void AcNpcNml::TalkRcpt::NumberQ06B(script::WordNumDigit* number, s32 digits, u32 index)
{
    if (index != 0) {
        return;
    }
    // the price of the shirt, less the friendship and a value of the player, by the state of the town, rounded up
    const SvFgName item(Func51D0E8()->unk_0x6C);
    f32 price = item.GetItemPrice();
    SvNpcHomeHistory* history = GetHomeHistory();
    if (history != NULL) {
        price -= history->unk_0xB9_1;
    }
    price -= hha::GetFengShuiCounts(4)->counts[0];
    f32 rate = 0.9f;
    if (netgame::GetNetgameType() != netgame::TYPE_DREAM && PlayerGetOwnSvPlayer() != NULL) {
        if (g_Unk954F88 == 6) {
            rate = 0.7f;
        } else if (g_Unk954F88 == 7) {
            rate = 1.1f;
        }
    }
    f32 value = price * rate;
    if (value - static_cast<s32>(value) != 0.0f) {
        value += 1.0f;
    }
    if (value < Q06B_MIN_PRICE) {
        value = math::GetRandomF32(Q06B_RANDOM_PRICE) + Q06B_RANDOM_PRICE;
    }
    m_Work.shirt.price = static_cast<u32>(value);
    number->Func5E3D70(m_Work.shirt.price, digits);
}

// 0x0063E734 slot 0xC4
s32 AcNpcNml::TalkRcpt::GetBranch10_0(const script::Tag* tag)
{
    // the step of the record is above 5 - index
    u8 index;
    u16 labels[2];
    tag->GetArgs(&index, labels, 2);
    u32 result = 0;
    SvNpcHomeHistory* history = GetHomeHistory();
    if (history != NULL) {
        const u32 step = Func11B3EC(history);
        u32 limit;
        switch (index) {
        case 0:
            limit = 5;
            break;
        case 1:
            limit = 4;
            break;
        case 2:
            limit = 3;
            break;
        case 3:
            limit = 2;
            break;
        case 4:
            limit = 1;
            break;
        case 5:
            limit = 0;
            break;
        default:
            limit = 6;
            break;
        }
        if (step > limit) {
            result = 1;
        }
    }
    return labels[result];
}

// 0x0063E7E0 slot 0x2C
void AcNpcNml::TalkRcpt::GetWord228(script::WordKey<9, int>* words, u32 index)
{
    // the speaker of a talk of several NPCs gives the word
    NpcTalkRecept* speaker = m_pSpeaker;
    if (speaker != this && speaker != NULL) {
        speaker->GetWord228(words, index);
        return;
    }
    // a random other villager of the town (not the partner of the talk, not moving in, not already a word)
    SearchCand<VILLAGER_NUM> cand;
    cand.Clear();
    SvNpc* npcs = GetGardenPlus()->data.npcData.villagers.npcs;
    AcNpcNml* actor = static_cast<AcNpcNml*>(m_pNpc);
    for (s32 i = 0; i < static_cast<s32>(VILLAGER_NUM); i++) {
        if (actor->m_VillagerIndex == i) {
            continue;
        }
        if (actor->m_pPartner != NULL && actor->m_pPartner->m_VillagerIndex == i) {
            continue;
        }
        SvNpc* npc = static_cast<SvNpc*>(event::Func300928(npcs, i));
        if (npc == NULL || !Func312888(npc) || npc->Func11A1E0()) {
            continue;
        }
        cand.Add(i);
    }
    for (u32 i = 0; i < VILLAGER_NUM; i++) {
        if (!words[i].IsEmpty()) {
            cand.Remove(words[i].m_Key);
        }
    }
    const s32 villager = cand.Pick();
    if (villager < 0) {
        return;
    }
    const SvNpc* npc = static_cast<const SvNpc*>(event::Func300928(npcs, villager));
    if (npc == NULL) {
        return;
    }
    const u16 id = npc->npc.villagerId;
    script::WordFix<9> word;
    Func56E35C(&word, &id);
    static_cast<script::IWord&>(words[index]).Copy(word);
    words[index].m_Key = villager;
}

// 0x0063E9A8 (name is ours)
void AcNpcNml::TalkRcpt::Func63E9A8(s32* num)
{
    // the choices of a talk before the last ones: one for each set bit of Func30E90C (only for the host) whose record
    // holds, else the general choice CHOICE_CONTINUE; then the time capsule, the signature sheet of Club LOL, the
    // signature record, the record SvPlayer::unk_0x8DFA and SvNpcData::unk_0x1764E
    if (m_pNpc == NULL) {
        return;
    }
    SvNpc* svNpc = static_cast<AcNpcNml*>(m_pNpc)->m_pSvNpc;
    if (svNpc == NULL) {
        return;
    }
    const bool isHost = netgame::IsHost();
    SvNpcData* npcData = &GetGardenPlus()->data.npcData;
    SvNpc* npcs = npcData->villagers.npcs;
    Bits64 bits = SvVillagers::FromNpcs(npcs)->Func30E90C(svNpc, 2, 1, 0, 0);
    if (!isHost) {
        bits = Bits64();
    } else {
        SvTimeCapsuleList* capsules = &npcData->villagers.unk_0x17448;
        for (u32 i = 0; i < 33; i++) {
            if (!IsBitSet(bits, i)) {
                continue;
            }
            switch (i) {
            case 5: {
                SvPlayerInventory* inventory = &PlayerGetOwnSvPlayer()->inventory;
                for (u32 slot = 0; slot < 16; slot++) {
                    if (inventory->GetAppearance(slot) != 0) {
                        continue;
                    }
                    const SvFgName* item = inventory->GetItem(slot, NULL);
                    switch (item->GetKind()) {
                    case item::KIND_DUMMY_FTR:
                        if (item->Func3132A8()) {
                            continue;
                        }
                        break;
                    case item::KIND_INSECT:
                    case item::KIND_FISH:
                    case item::KIND_DIVE_FISH:
                    case item::KIND_FOSSIL:
                    case item::KIND_REMAKE_FOSSIL:
                    case item::KIND_HANIWA:
                    case item::KIND_ORGEL:
                    case item::KIND_PICTURE:
                    case item::KIND_FAKE_PICTURE:
                    case item::KIND_SCULPTURE:
                    case item::KIND_FAKE_SCULPTURE:
                        break;
                    default:
                        continue;
                    }
                    AddTalkChoice(ITalkRecept::GetOwner(), num, 61 + GetRandom(3), CHOICE_Q05_GIVE);
                    goto next;
                }
                goto general;
            }
            case 2: {
                SvPlayer* player = PlayerGetOwnSvPlayer();
                if (player == NULL) {
                    break;
                }
                SvPlayerInventory* inventory = &player->inventory;
                for (u32 slot = 0; slot < 16; slot++) {
                    const SvFgName* item = inventory->GetItem(slot, NULL);
                    if (item->Func769190()) {
                        continue;
                    }
                    if (!item->IsName(SvFgName::NAME_BIRTHDAY_CAKE)) {
                        switch (item->GetKind()) {
                        case item::KIND_INSECT:
                        case item::KIND_FISH:
                        case item::KIND_FRUIT:
                        case item::KIND_GOOD_FRUIT:
                        case item::KIND_BAD_FRUIT:
                        case item::KIND_KABU:
                        case item::KIND_BAD_KABU:
                        case item::KIND_MUSHROOM:
                        case item::KIND_MT_FRUIT:
                        case item::KIND_GOOD_MT_FRUIT:
                            break;
                        default:
                            continue;
                        }
                    }
                    AddTalkChoice(ITalkRecept::GetOwner(), num, 29 + GetRandom(3), CHOICE_Q02_GIVE);
                    goto next;
                }
                if (player->unk_0x8D5C.unk_0x9 == 1) {
                    break;
                }
                goto general;
            }
            case 1: {
                SvPlayer* player = PlayerGetOwnSvPlayer();
                if (player == NULL) {
                    break;
                }
                SvPlayerUnk8D4C* data = &player->unk_0x8D4C;
                if (!Func758478(data)) {
                    goto general;
                }
                const s32 random = GetRandom(2);
                AddTalkChoice(ITalkRecept::GetOwner(), num, (data->unk_0xE >= 3 ? 34 : 32) + random, CHOICE_Q01_GIVE);
                break;
            }
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12: {
                SvPlayerUnk8D84* data = Func51D0E8();
                const u8 state = data->unk_0x9;
                if (state == 3 || state == 4) {
                    break;
                }
                SvNpcRef* first = data->GetMini(0);
                SvNpcRef* second = data->GetMini(1);
                if (IsSameNpcRef(second, &svNpc->npc)) {
                    if (state != 0 || !Func7589AC(data)) {
                        break;
                    }
                    AddTalkChoice(ITalkRecept::GetOwner(), num, 42 + GetRandom(3), CHOICE_Q06_GIVE);
                } else if (IsSameNpcRef(first, &svNpc->npc)) {
                    const u8 value = data->unk_0x9;
                    if (value == 0) {
                        goto general;
                    }
                    if (value >= 3) {
                        break;
                    }
                    AddTalkChoice(ITalkRecept::GetOwner(), num, 58 + GetRandom(3), CHOICE_Q06_GIVE);
                }
                break;
            }
            case 14: {
                SvNpcDataUnk173A4* data = &npcData->villagers.unk_0x173A0;
                if (!Func758700(data)) {
                    break;
                }
                if (!data->Func75863C(time::GetCurrentDate(), 0)) {
                    goto general;
                }
                break;
            }
            case 16: {
                SvNpcDataUnk173A4* data = &npcData->villagers.unk_0x173C6;
                if (!Func758700(data)) {
                    break;
                }
                if (!data->Func75863C(time::GetCurrentDate(), 0)) {
                    goto general;
                }
                break;
            }
            case 3: {
                SvPlayer* player = PlayerGetOwnSvPlayer();
                const u32 index = Func7577F4(capsules, svNpc, player);
                if (index >= 8) {
                    break;
                }
                svqst::TimeCapsule* capsule = Func31954C(capsules, index);
                if (!capsule->Func318FB4()) {
                    break;
                }
                if (Func75713C(capsule, player) == -1) {
                    const u8 state = capsule->unk_0x9;
                    if (state == 0 || state == 3) {
                        AddTalkChoice(ITalkRecept::GetOwner(), num, 56 + GetRandom(2), CHOICE_Q03_THANKS);
                    }
                    break;
                }
                const s32 letterIndex = Func75713C(capsule, player);
                SvMail* mail = GetMailboxLetter(player->letters, letterIndex);
                if (mail == NULL || mail->GetStatus() != 2) {
                    goto general;
                }
                AddTalkChoice(ITalkRecept::GetOwner(), num, 71, CHOICE_Q03_REQ_C);
                Func6410CC(index, letterIndex);
                break;
            }
            case 4: {
                SvPlayer* player = PlayerGetOwnSvPlayer();
                if (player == NULL) {
                    break;
                }
                SvPlayerUnk8DFA* data = &player->unk_0x8DFA;
                if (data->villager != SvVillagers::FromNpcs(npcs)->Func118CB4(&svNpc->npc)) {
                    break;
                }
                switch (data->unk_0x9) {
                case 0:
                case 2:
                case 6:
                case 7:
                case 8:
                case 9:
                    goto general;
                }
                break;
            }
            general:
                AddTalkChoice(ITalkRecept::GetOwner(), num, 26 + GetRandom(3), CHOICE_CONTINUE);
                break;
            }
        next:;
        }
    }

    if (IsBitSet(bits, 3)) {
        SvPlayer* player = PlayerGetOwnSvPlayer();
        const s32 index = Func11954C(npcs, svNpc, player);
        if (index != -1) {
            SvTimeCapsuleList* capsules = &npcData->villagers.unk_0x17448;
            svqst::TimeCapsule* capsule = Func31954C(capsules, index);
            if (Func7571C8(capsule)) {
                const s32 letterIndex = Func75713C(capsule, player);
                if (letterIndex != -1) {
                    const s32 data = Func318ED4(capsules, &svNpc->npc, player) ? CHOICE_Q03_GIVE_AB : CHOICE_Q03_GIVE_C;
                    AddTalkChoice(ITalkRecept::GetOwner(), num, 67 + GetRandom(2), data);
                    Func6410CC(index, letterIndex);
                }
            }
        }
    }

    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player != NULL) {
        SvClubLol* club = &GetGardenPlus()->data.townData.shops.clubLol;
        if (club != NULL && club->CanSign()) {
            SvFgName sheet(static_cast<SvFgName::ID>(SvFgName::NAME_SIGNATURE_SHEET));
            if (Func72513C(&player->inventory, &sheet, 2) && !club->HasSigned(svNpc->npc.villagerId)) {
                AddTalkChoice(ITalkRecept::GetOwner(), num, 20 + GetRandom(3), CHOICE_EV_CLUB_SIGN);
            }
        }
        SvPlayerUnk8E08* signatures = &player->unk_0x8E08;
        if (signatures->Func309DC8() && signatures->unk_0x9 < 3) {
            AcNpc* npc = m_pNpc;
            if (!Func758044(signatures, npc)) {
                if (static_cast<s32>(Func7580CC(signatures)) < Func758020(signatures)) {
                    AddTalkChoice(ITalkRecept::GetOwner(), num, 20 + GetRandom(3), CHOICE_Q12_SIGN);
                }
            } else if (Func758108(signatures, npc) && signatures->unk_0x9 != 2) {
                if (Func758020(signatures) > static_cast<s32>(Func7580CC(signatures))) {
                    Func6376C8(num);
                } else {
                    AddTalkChoice(ITalkRecept::GetOwner(), num, 23 + GetRandom(3), CHOICE_Q12_END);
                }
            }
        }
        SvPlayerUnk8DFA* data = &player->unk_0x8DFA;
        if (isHost && data->unk_0x9 == 0 && SvVillagers::FromNpcs(npcs)->Func118CB4(&svNpc->npc) == data->unk_0xC &&
            BsNpcMgr::s_pInstance != NULL && !BsNpcMgr::s_pInstance->IsPlayerInUnknownRects()) {
            AddTalkChoice(ITalkRecept::GetOwner(), num, 69 + GetRandom(2), CHOICE_Q04_REQ_B);
        }
    }

    SvNpcData* townNpcData = &GetGardenPlus()->data.npcData;
    if (isHost && townNpcData->villagers.unk_0x1764A.villager != -1 &&
        Func757CD0(&townNpcData->villagers.unk_0x1764A) != -1) {
        AddTalkChoice(ITalkRecept::GetOwner(), num, 64 + GetRandom(3), CHOICE_Q07_REQ);
    }
}

// 0x0063F90C
void AcNpcNml::TalkRcpt::Func63F90C(u8* topic, s32* index)
{
    // the topic of a free talk: 41 (on April Fools' Day, or for the host with unk_0x11_6 of the player) or 42 (during
    // the Harvest Festival in the village), both only after the first day and the loan (unk_0x5_2) and with
    // unk_0xBC_7 of the record; else the topic selectors of Func644380 (mode 3 with several players, 0 for the
    // villager unk_0x19766 of the town with unk_0xB8_1 and without unk_0xBC_2 in its record and
    // Func11AF60 < 0, else 1)
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player != NULL) {
        const SvPlayerFlags& flags = player->playerFlags;
        const s32 chance = player->unk_0x8F77.unk_0x11_7 ? 15 : 50;
        if (static_cast<s32>(Func2FF638(100)) < chance) {
            const SvPlayerUnk8F77& data = player->unk_0x8F77;
            bool isAprilFools;
            if (netgame::IsHost() && !data.unk_0x11_7 && data.unk_0x11_6) {
                isAprilFools = true;
            } else {
                isAprilFools = Func309C6C(event::EVENT_ID_APRIL_FOOLS_DAY, time::GetCurrentDate());
            }
            if (isAprilFools) {
                AcNpc* npc = m_pNpc;
                if (npc != NULL) {
                    SvNpc* svNpc = static_cast<AcNpcNml*>(npc)->m_pSvNpc;
                    if (svNpc != NULL) {
                        const SvNpcHomeHistory* history = Func309D90(svNpc, &player->playerInfo);
                        if (history != NULL && flags.unk_0x5_2 && history->unk_0xBC_7 && flags.finishedFirstDay &&
                            !static_cast<AcNpcNml*>(npc)->vf_0x188()) {
                            *topic = TOPIC_EV_APRILFOOL;
                            return;
                        }
                    }
                }
            }
        }
        if (static_cast<s32>(Func2FF638(100)) < 50 && stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) &&
            event::IsInRange(event::EVENT_ID_HARVEST_FESTIVAL, time::GetCurrentDate()) && m_pNpc != NULL) {
            SvNpc* svNpc = static_cast<AcNpcNml*>(m_pNpc)->m_pSvNpc;
            if (svNpc != NULL) {
                const SvNpcHomeHistory* history = Func309D90(svNpc, &player->playerInfo);
                if (history != NULL && history->unk_0xBC_7 && flags.finishedFirstDay && flags.unk_0x5_2) {
                    *topic = TOPIC_EV_HARVEST_OUTSIDE;
                    return;
                }
            }
        }
    }
    s32 mode;
    if (netgame::IsMultiplePlayer()) {
        mode = 3;
    } else {
        mode = 1;
        AcNpcNml* npc = static_cast<AcNpcNml*>(m_pNpc);
        if (npc != NULL && static_cast<s8>(GetGardenPlus()->data.npcData.villagers.unk_0x19762) == npc->m_VillagerIndex) {
            SvPlayer* current = PlayerGetOwnSvPlayer();
            if (current != NULL && npc->m_pSvNpc != NULL) {
                const SvNpcHomeHistory* history = Func309D90(npc->m_pSvNpc, &current->playerInfo);
                if (history != NULL && history->unk_0xB8_1 && !history->unk_0xBC_2 && npc->m_pSvNpc != NULL &&
                    npc->m_pSvNpc->Func11AF60() < 0) {
                    mode = 0;
                }
            }
        }
    }
    Func644380(topic, index, mode);
}

// 0x0063FB90
s32 AcNpcNml::TalkRcpt::BranchQ06AReport(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = RESULT_NONE;
    switch (node.GetId()) {
    case BRANCH_96:
        switch (node.GetParam()) {
        case 0:
            *index = !Func758A84(Func51D0E8(), 2);
            result = RESULT_DONE;
            break;
        case 1:
            *index = Func758A84(Func51D0E8(), 0);
            result = RESULT_DONE;
            break;
        case 2:
            *index = !Func758A84(Func51D0E8(), 1);
            result = RESULT_DONE;
            break;
        case 3:
            *index = Func51D0E8()->unk_0x6C.GetKind() != item::KIND_TOPS;
            result = RESULT_DONE;
            break;
        case 4: {
            const u8 flags = Func51D0E8()->unk_0x75;
            *index = (flags & 8) != 0 && (flags & 16) == 0 ? 0 : 1;
            result = RESULT_DONE;
            break;
        }
        case 5:
            *index = !Func758A84(Func51D0E8(), 3);
            result = RESULT_DONE;
            break;
        case 6:
            *index = (Func51D0E8()->unk_0x75 & 16) == 0;
            result = RESULT_DONE;
            break;
        case 7:
            *index = !Func758A84(Func51D0E8(), 4);
            result = RESULT_DONE;
            break;
        case 8:
            *index = (Func51D0E8()->unk_0x75 & 1) == 0;
            result = RESULT_DONE;
            break;
        }
        break;
    case BRANCH_97:
        switch (node.GetParam()) {
        case 0: {
            SvPlayerUnk8D84* data = Func51D0E8();
            SvNpcRef* mini1 = data->GetMini(0);
            const s32 value = Func51D814(mini1, data->GetMini(1));
            if (value == 0) {
                *index = 0;
            } else if (value == 1) {
                *index = 1;
            } else {
                *index = 2;
            }
            result = RESULT_DONE;
            break;
        }
        case 1:
            *index = Func758964(Func51D0E8());
            result = RESULT_DONE;
            break;
        case 2:
            *index = Func758984(Func51D0E8());
            result = RESULT_DONE;
            break;
        }
        break;
    case BRANCH_100:
        if (node.GetParam() == 0) {
            SvPlayerUnk8D84* data = Func51D0E8();
            if (data->unk_0x6C.IsEmpty()) {
                break;
            }
            s32 value;
            Func757984(data, &value);
            value--;
            *index = value;
            if (static_cast<u32>(value) > 7) {
                break;
            }
            data = Func51D0E8();
            SetVillagerWord(data->GetMini(1), 0);
            SvNpc* npc = GetSvNpc();
            if (npc != NULL) {
                npc->Func112FB0(3, 0, 1);
            }
            result = RESULT_DONE;
            data->unk_0x9 = 3;
        }
        break;
    case BRANCH_102:
        if (node.GetParam() == 0) {
            switch (Func2FE510(Func51D0E8()->GetMini(1))) {
            case 0:
                *index = 4;
                break;
            case 1:
                *index = 5;
                break;
            case 2:
                *index = 6;
                break;
            case 3:
                *index = 7;
                break;
            case 4:
                *index = 0;
                break;
            case 5:
                *index = 1;
                break;
            case 6:
                *index = 2;
                break;
            case 7:
                *index = 3;
                break;
            }
            result = RESULT_DONE;
        }
        break;
    }
    return result;
}

// 0x0063FF08
s32 AcNpcNml::TalkRcpt::BranchQ06BThanks(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = RESULT_NONE;
    switch (node.GetId()) {
    case BRANCH_96: {
        u32 kind;
        switch (node.GetParam()) {
        case 0:
            *index = Func51D0E8()->unk_0x8 == 8 ? 1 : 0;
            if (!m_Work.shirt.unk_0x11) {
                return RESULT_DONE;
            }
            kind = 5;
            break;
        case 1:
            *index = 1;
            if (m_Work.shirt.isWorn) {
                SvPlayerUnk8D84* data = Func51D0E8();
                SvFgName item(static_cast<SvFgName::ID>(m_Work.shirt.itemId));
                if (!Func76BBF0(&item) && Func2FF638(100) < 80) {
                    *index = 0;
                    data->unk_0x70 = item;
                    SetItemWord(&item, 1);
                }
                if (*index == 0) {
                    return RESULT_DONE;
                }
            }
            kind = 6;
            break;
        default:
            return result;
        }
        // a random item of the kind becomes the item the villager gives
        SvNpc* npc = GetSvNpc();
        const u16 villagerId = npc != NULL ? npc->npc.villagerId : 0xFFFF;
        SvPlayerUnk8D84* data = Func51D0E8();
        SvFgName item = PickVillagerGift(kind, GetHomeHistory(), villagerId);
        data->unk_0x70 = item;
        SetItemWord(&item, 1);
        result = RESULT_DONE;
        break;
    }
    case BRANCH_98:
        if (node.GetParam() == 0) {
            SvFgName item(Func51D0E8()->unk_0x70);
            s32 value = -1;
            if (item.IsUsual()) {
                // (114: a value of the parameters of the item, meaning unknown)
                if (Func769264(&item) == 114) {
                    value = 0;
                } else {
                    switch (item.GetKind()) {
                    case item::KIND_DUMMY_WALL:
                    case item::KIND_CARPET:
                    case item::KIND_DUMMY_FTR:
                        value = 1;
                        break;
                    case item::KIND_TOPS:
                        value = 2;
                        break;
                    case item::KIND_FRUIT:
                        value = 3;
                        break;
                    default:
                        break;
                    }
                }
            }
            result = RESULT_DONE;
            *index = value;
        }
        break;
    }
    return result;
}

// 0x006401B0
s32 AcNpcNml::TalkRcpt::BranchReMoveout(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = RESULT_NONE;
    if (node.GetId() != BRANCH_96) {
        return result;
    }
    switch (node.GetParam()) {
    case 0: {
        *index = 1;
        SvPlayer* player = PlayerGetOwnSvPlayer();
        result = RESULT_DONE;
        if (player == NULL) {
            break;
        }
        SvPlayer* first = netgame::GetSvPlayer(netgame::PLAYER_NO_0);
        if (first != NULL) {
            SetPlayerWord(&first->playerInfo, 0);
        }
        SvNpcHomeHistory* history = Func30A1C4(GetSvNpc(), &player->playerInfo);
        if (history != NULL) {
            if (history->unk_0xBC_7 || history->unk_0xBC_5) {
                history->unk_0xBC_7 = 1;
                *index = 0;
            }
        } else {
            Func113008(GetSvNpc(), player, true)->unk_0xB8_2 = 1;
        }
        break;
    }
    case 1: {
        SvNpc* npc = GetSvNpc();
        if (npc != NULL && npc->status.unk_0x1_1 != 0) {
            *index = 0;
            const SvNpcHomeHistory* home = Func11A7AC(npc);
            if (home != NULL && home->unk_0x0.IsValid()) {
                SetTownWord(&home->unk_0x0.townData, 0);
            }
        } else {
            *index = 1;
        }
        result = RESULT_DONE;
        break;
    }
    case 2: {
        netgame::NpcInfo info;
        netgame::Func51DD6C(&info, netgame::GetMyPlayerNo());
        SvNpc* npc = GetSvNpc();
        const u16 villagerId = npc != NULL ? npc->npc.villagerId : 0xFFFF;
        // the villager is new to the player (not in the bits of the villagers the player has met) and Func62D6EC
        if (Func1ADB70() != 0 && villagerId != 0xFFFF &&
            (villagerId >= VILLAGER_ID_NUM || (info.data[villagerId >> 3] & (1 << (villagerId & 7))) == 0) &&
            Func62D6EC(villagerId)) {
            *index = 0;
        } else {
            *index = 1;
        }
        result = RESULT_DONE;
        break;
    }
    case 3: {
        SvNpcHomeHistory* history = GetHomeHistory();
        *index = history != NULL && history->unk_0xB8_1 ? 0 : 1;
        result = RESULT_DONE;
        break;
    }
    case 4: {
        *index = 1;
        SvPlayer* player = PlayerGetOwnSvPlayer();
        SvNpc* npc = GetSvNpc();
        if (player != NULL && npc != NULL) {
            const SvNpcHomeHistory* home = Func11A7AC(npc);
            if (home != NULL && home->unk_0x0.IsSamePersonalId(&player->playerInfo)) {
                *index = 0;
            }
        }
        result = RESULT_DONE;
        break;
    }
    case 5: {
        *index = 1;
        SvNpc* npc = GetSvNpc();
        if (npc != NULL && npc->status.movingToAnotherTown) {
            *index = 0;
        }
        result = RESULT_DONE;
        break;
    }
    case 6: {
        *index = 1;
        AcNpcNml* villager = static_cast<AcNpcNml*>(m_pNpc);
        SvNpcData* data = &GetGardenPlus()->data.npcData;
        if (villager != NULL && static_cast<s8>(data->villagers.unk_0x19763[0]) == villager->m_VillagerIndex) {
            SetVillagerWord(&data->villagers.unk_0x185F2.unk_0x0, 0);
            *index = 0;
        }
        result = RESULT_DONE;
        break;
    }
    }
    return result;
}

// 0x00640514
s32 AcNpcNml::TalkRcpt::EventEvClubSign(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    (void)flow;
    s32 result = RESULT_NONE;
    if (node.GetId() != EVENT_MESSAGE) {
        return result;
    }
    u16 kind;
    u16 value;
    node.GetParams(&kind, &value);
    if (kind == 0) {
        // the villager signs the Signature Sheet of Club LOL: it plays the animation, then it is a signature
        result = RESULT_WAIT;
        AcNpc* npc = m_pNpc;
        if (npc == NULL) {
            return result;
        }
        switch (GetEventState()) {
        case 0:
            if (npc->m_Action.RequestState13(0, HumanAnimName::NPC_SIGNATURE_1, 2, 0.0f, g_Unknown8816A4, 0)) {
                NextEventState();
            }
            break;
        case 1:
            if (npc->m_Action.m_IsInterruptible) {
                SvNpc* svNpc = static_cast<AcNpcNml*>(npc)->m_pSvNpc;
                SvClubLol* club = &GetGardenData()->townData.shops.clubLol;
                if (svNpc != NULL && club != NULL) {
                    club->AddSignature(svNpc->npc.villagerId);
                }
                NextEventState();
                result = RESULT_DONE;
            }
            break;
        }
    } else if (kind == 1) {
        result = Func641CF8();
    }
    return result;
}

// 0x00640660
s32 AcNpcNml::TalkRcpt::EventEvXmasHint(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    (void)flow;
    s32 result = RESULT_NONE;
    if (node.GetId() != EVENT_MESSAGE) {
        return result;
    }
    u16 kind;
    u16 value;
    node.GetParams(&kind, &value);
    if (kind != 0) {
        return result;
    }
    // a hint about the item unk_0x8EA of the villager: a random message of BO_Ev_Xmas_Hint (21 + one of the values of
    // the item)
    SvNpc* npc = m_pNpc != NULL ? static_cast<AcNpcNml*>(m_pNpc)->m_pSvNpc : NULL;
    script::FlowSystem* system = IFlowRecept::GetOwner();
    if (system == NULL || npc == NULL) {
        return result;
    }
    script::FlowSeq* seq = system->GetCurrent();
    if (seq == NULL) {
        return result;
    }
    sead::FixedSafeString<32> file;
    file.format("BO_Ev_Xmas_Hint");
    const SvFgName* item = &npc->unk_0x8EA;
    BitSet32 hints;
    hints.Init(17, false);
    hints.Add(Func76C268(item) - 1);
    if (Func769828(item)) {
        hints.Add(16);
    }
    return seq->StartMessage(file, hints.PickRandom() + 21);
}

// 0x00640768
s32 AcNpcNml::TalkRcpt::EventSpPrologue(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    (void)flow;
    // (the parameters are read, nothing is done)
    if (node.GetId() == EVENT_MESSAGE) {
        u16 kind;
        u16 value;
        node.GetParams(&kind, &value);
    }
    return RESULT_NONE;
}

// 0x006407A4 slot 0x108 | virtual slot, introduced by NpcTalkRecept
void AcNpcNml::TalkRcpt::vf_0x108(const Event* event)
{
    // (bit 7: the shirt of m_Work.item is put on now)
    if (m_Flags & 0x80) {
        m_Flags &= ~0x80;
        Func6365DC();
    }
    const sead::FixedSafeString<32>* name = GetFlowName();
    SlotEventFunc func = name != NULL ? s_Slot108Table.Find(name->getCString()) : NULL;
    if (func != NULL) {
        (this->*func)(event);
    } else {
        // the time capsule of NNPC_*_Q03_Req messages is the item of the talk
        const sead::FixedSafeString<32>* file = GetMessageFile();
        if (file != NULL && file->include(sead::SafeStringBase<char>("_Q03_Req"))) {
            m_ItemCtrl.m_Item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_TIME_CAPSULE));
            m_ItemCtrl.m_Wrap = 0;
        }
    }
    NpcTalkRecept::vf_0x108(event);
}

// 0x00640918
void AcNpcNml::TalkRcpt::Func640918(u8 value)
{
    // (a Func: OnBegin) 1: an item of the villager or a random furniture item, 2: a painting (real or fake); else again
    SvFgName item;
    if (value == 1) {
        SvNpc* npc = GetSvNpc();
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (npc != NULL && player != NULL) {
            const SvNpcHomeHistory* history = Func309D90(npc, &player->playerInfo);
            SvFgNameSet set;
            bool isPicked = false;
            if (npc->Func11A1B8() > 0) {
                for (s32 i = 0; i < 4; i++) {
                    const SvFgName* own = npc->Func119910(i);
                    if (own != NULL && !own->IsEmpty() && !own->Func3107F4()) {
                        set.Func302F80(own);
                    }
                }
                if (RemoveHistoryItems(&set, history) && set.KeepPriceBelow(4000) &&
                    set.KeepPriceAtLeast(1)) {
                    isPicked = true;
                }
            }
            if (!isPicked) {
                // (cleared twice in the original)
                set.Clear();
                set.Clear();
                switch (Func2FF638(4)) {
                case 0:
                    set.AddOfKind(item::KIND_TOPS, item::GROUP_CLOTHES, true, false);
                    break;
                case 1:
                    set.AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_BY_SHARE, true, false);
                    break;
                case 2:
                    set.AddOfKind(item::KIND_CARPET, SvFgNameSet::PICK_BY_SHARE, true, false);
                    break;
                default:
                    set.AddOfKind(item::KIND_DUMMY_WALL, SvFgNameSet::PICK_BY_SHARE, true, false);
                    break;
                }
                set.KeepPriceBelow(4000);
                set.KeepPriceAtLeast(1);
                RemoveHistoryItems(&set, history);
            }
            item = set.PickFgName();
        } else {
            item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_APPLE));
        }
        SetItemWord(&item, 1);
    } else if (value == 2) {
        SvFgNameSet set;
        s32 chance = 60;
        if (netgame::GetNetgameType() != netgame::TYPE_DREAM && PlayerGetOwnSvPlayer() != NULL) {
            if (g_Unk954F88 == 6) {
                chance = 70;
            } else if (g_Unk954F88 == 7) {
                chance = 50;
            }
        }
        const hha::FengShuiCounts* a = hha::GetFengShuiCounts(4);
        const hha::FengShuiCounts* b = hha::GetFengShuiCounts(4);
        chance += (a->counts[2] + b->counts[1]) / 10;
        if (static_cast<s32>(Func2FF638(100)) < chance) {
            set.Func302978(item::KIND_PICTURE);
        } else {
            set.Func302978(item::KIND_FAKE_PICTURE);
        }
        item = set.PickFgName();
        SetItemWord(&item, 2);
    } else {
        m_Func2C0 = static_cast<BeginFunc>(&TalkRcpt::Func640918);
        return;
    }
    m_ItemCtrl.m_Item = item;
    m_ItemCtrl.m_Wrap = 0;
    m_Work.item.itemId = item.GetFgNameId();
}

// 0x00640CCC
void AcNpcNml::TalkRcpt::Func640CCC()
{
    // the bits 5 and 6 of m_Flags by the message file (bit 5 is set unless the file is one of the first group; the files
    // of the other groups clear it again or set bit 6)
    const sead::FixedSafeString<32>* file = GetMessageFile();
    if (file == NULL) {
        return;
    }
    if (file->include(sead::SafeStringBase<char>("_Sp_Game01")) ||
        file->include(sead::SafeStringBase<char>("_Sp_Game02")) ||
        file->include(sead::SafeStringBase<char>("_Sp_Game03")) ||
        file->include(sead::SafeStringBase<char>("NPC_Game02_Quiz")) ||
        file->include(sead::SafeStringBase<char>("_Ev_HalloweenB"))) {
        return;
    }
    m_Flags |= 0x20;
    if (file->include(sead::SafeStringBase<char>("_Re_Fall")) || file->include(sead::SafeStringBase<char>("_Re_Run"))) {
        m_Flags &= ~0x20;
        return;
    }
    if (file->include(sead::SafeStringBase<char>("_Etc_Push")) ||
        file->include(sead::SafeStringBase<char>("_Etc_Hit"))) {
        m_Flags |= 0x40;
        return;
    }
    bool isSet;
    if (file->include(sead::SafeStringBase<char>("_Ev_HalloweenA")) ||
        file->include(sead::SafeStringBase<char>("_Dream_"))) {
        isSet = true;
    } else if (file->include(sead::SafeStringBase<char>("_Ev_Setsubun"))) {
        // Bean Throwing Festival: the player wears an ogre mask
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            return;
        }
        const SvFgName* hat = player->playerAppearance.playerOutfit.GetHat();
        const SvFgName red(static_cast<SvFgName::ID>(SvFgName::NAME_RED_OGRE_MASK));
        if (Func2FE704(hat, &red)) {
            isSet = true;
        } else {
            const SvFgName blue(static_cast<SvFgName::ID>(SvFgName::NAME_BLUE_OGRE_MASK));
            isSet = Func2FE704(hat, &blue);
        }
    } else if (file->include(sead::SafeStringBase<char>("_Ev_Xmas")) &&
               !file->include(sead::SafeStringBase<char>("_Ev_Xmas_"))) {
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            return;
        }
        isSet = Func76F030(player);
    } else {
        return;
    }
    if (isSet) {
        m_Flags = (m_Flags & ~0x20) | 0x40;
    }
}

// 0x006410CC
void AcNpcNml::TalkRcpt::Func6410CC(u8 capsuleIndex, s32 letterIndex)
{
    // the time capsule of the index (player * 2 + slot) and the letter of the current player in it (-1: it is searched)
    svqst::TimeCapsule* capsule = Func31954C(&GetGardenPlus()->data.npcData.villagers.unk_0x17448, capsuleIndex);
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (letterIndex == -1) {
        letterIndex = Func75713C(capsule, player);
    }
    m_Work.letter.index = capsuleIndex;
    m_Work.letter.letterIndex = letterIndex;
    // 0: no letter, 1: a letter with the status 2 and an item, 2: without an item
    u8 state = 0;
    if (letterIndex != -1) {
        SvMail* mail = GetMailboxLetter(player->letters, letterIndex);
        if (mail != NULL && mail->GetStatus() == SvMail::STATUS_UNKNOWN_2) {
            state = 1;
            if (mail->attachedItem.IsEmpty()) {
                state = 2;
            }
        }
    }
    m_Work.letter.unk_0x2 = state;
}

// 0x00641180 slot 0xBC
void AcNpcNml::TalkRcpt::OnTag7(u32 index)
{
    const sead::FixedSafeString<32>* file = GetMessageFile();
    if (file == NULL) {
        return;
    }
    if (file->include(sead::SafeStringBase<char>("_Sp_Prologue"))) {
        Func649E30(index);
        return;
    }
    // the bells of the talks about buying and selling
    if (file->include(sead::SafeStringBase<char>("_ApC_Sell")) ||
        file->include(sead::SafeStringBase<char>("_ApC_Want")) ||
        file->include(sead::SafeStringBase<char>("_Q06_B_Give")) ||
        file->include(sead::SafeStringBase<char>("_Q06_B_Open"))) {
        if (index == 13) {
            ShowMoney();
        } else if (index == 14) {
            BsTimeBelWindow::HideMoneyOfTalk(this);
        }
    }
}

// 0x006412E0 slot 0xE8
bool AcNpcNml::TalkRcpt::ProcessTag13_3(const script::Tag* tag)
{
    // the villager hums: the town tune (argument not 0) or its own melody; bit 3 of m_Flags while it plays (false: the
    // tag waits)
    if (m_Flags & 8) {
        if (SoundMgr::SIsMelodyBusy()) {
            return false;
        }
        m_Flags &= ~8;
        return true;
    }
    u8 isTownTune;
    tag->GetArg(&isTownTune);
    AcNpc* npc = m_pNpc;
    if (isTownTune) {
        // (the argument of a removed debug output)
        GetVillagerModelName(&npc->m_Info.villager.id);
        SoundMgr::SPlayTownMelody(SE_MELODY_HUMMING);
    } else {
        SvNpc* svNpc;
        if (npc == NULL || (svNpc = static_cast<AcNpcNml*>(npc)->m_pSvNpc) == NULL) {
            return true;
        }
        GetVillagerModelName(&npc->m_Info.villager.id);
        SoundMgr::SPlayPackedMelody(SE_MELODY_HUMMING, svNpc->melody);
    }
    m_Flags |= 8;
    return false;
}

// 0x006413BC slot 0x44
void AcNpcNml::TalkRcpt::GetTag5_35(script::IWord* word, u32 index)
{
    // the fashion look of m_Item288 (STR_Fashion_Looks, looks 1..10), otherwise the favourite look of the villager
    if (!m_Item288.IsEmpty() && m_Item288.IsUsual()) {
        const u32 look = Func769284(&m_Item288);
        if (look < 11) {
            script::StrMgr::s_pInstance->GetString(word, "STR_Fashion_Looks", look - 1);
            return;
        }
    }
    AcNpc* npc = m_pNpc;
    if (npc == NULL || npc->m_Info.kind != stage::NpcInfo::KIND_ID) {
        word->Clear();
        return;
    }
    GetVillagerFashionLooks(&npc->m_Info.villager.id, word, index);
}

// 0x00641474 (name is ours)
void AcNpcNml::TalkRcpt::Func641474(u8* topic, s32* index)
{
    // picks the topic of a free talk by the weights of Func648ECC and prepares it (topic: out, 0 = none; index: the
    // message of the topic)
    s32 recordIndex = -1;
    FreeTopicWeights weights;
    if (!Func648ECC(&weights, &recordIndex)) {
        return;
    }
    s32 sum = 0;
    for (s32 i = 0; i < 9; i++) {
        sum += weights.value[i];
    }
    s32 value = Func2FF638(sum);
    for (s32 i = 0; i < 9; i++) {
        value -= weights.value[i];
        if (value < 0) {
            *topic = i;
            break;
        }
    }
    switch (*topic) {
    case 0:
        break;
    case 1:
        Func64CA10(index);
        break;
    case 2: {
        // a record of the villager (Func762C64) with the outfit of the player
        if (GetHomeHistory() == NULL) {
            break;
        }
        *index = recordIndex;
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player == NULL) {
            break;
        }
        const SvPlayerOutfit* outfit = &player->playerAppearance.playerOutfit;
        SetItemWord(outfit->GetHat(), 0);
        SetItemWord(outfit->GetAccessory(), 1);
        SetItemWord(outfit->GetTopWear(), 2);
        SetItemWord(outfit->GetShownBottomWear(), 3);
        SetItemWord(outfit->GetShownSocks(), 4);
        SetItemWord(outfit->GetShoes(), 5);
        break;
    }
    case 3:
        Func64BC58(index);
        break;
    case 4:
        Func64A658(index);
        break;
    case 5:
        Func64BF18(index);
        break;
    case 6: {
        // the ordinances: three messages each (no ordinance: 1); +2 without PlayerIsOwnSaveValid, +1 if the player is not the
        // mayor
        SvPlayer* player = PlayerGetOwnSvPlayer();
        s32 message = 1;
        const SvTownFlags& flags = GetGardenPlus()->data.townData.townFlags;
        if (flags.earlyBirdOrdinance) {
            message = 4;
        } else if (flags.nightOwlOrdinance) {
            message = 7;
        } else if (flags.bellBoomOrdinance) {
            message = 10;
        } else if (flags.beautifulOrdinance) {
            message = 13;
        }
        if (!PlayerIsOwnSaveValid()) {
            message += 2;
        } else if (GetGardenPlus()->data.players.FindFirstNamedPlayer() != player) {
            message += 1;
        }
        *index = message;
        break;
    }
    case 7:
        Func64AFA4(index);
        if (*index == -1) {
            *topic = 0;
        }
        break;
    case 8:
        Func64C57C(index);
        break;
    }
}

// 0x0064173C (name is ours)
void AcNpcNml::TalkRcpt::Func64173C(u8* topic, s32* index)
{
    // topic 18: marks unk_0xBC_2 in the record; message 1 with more than one villager in the town, else 2
    *topic = 18;
    SvNpcHomeHistory* history = GetHomeHistory();
    if (history != NULL) {
        history->unk_0xBC_2 = 1;
    }
    *index = GetGardenPlus()->data.npcData.villagers.Func119320() > 1 ? 1 : 2;
}

// 0x00641790 (name is ours)
void AcNpcNml::TalkRcpt::Func641790(u8* topic, s32* index)
{
    // chooses between a free topic (Func641474), topic 20 (Func64AD48), topic 40 (the profile of the villager, only in
    // the week after IsEventInDays) and topic 19 (Func64B9F0)
    bool isProfile;
    if (event::HasActiveEvent(true)) {
        if (Func2FF638(2) == 0) {
            Func641474(topic, index);
            return;
        }
        isProfile = false;
    } else {
        AcNpc* npc = m_pNpc;
        if (npc != NULL &&
            static_cast<AcNpcNml*>(npc)->m_VillagerIndex == static_cast<s8>(GetGardenPlus()->data.npcData.villagers.unk_0x19762)) {
            isProfile = Func2FF638(100) < 25;
        } else {
            const s32 value = Func2FF638(2);
            if (value == 0) {
                isProfile = true;
            } else if (value == 1) {
                isProfile = false;
            } else {
                return;
            }
        }
    }
    if (!isProfile) {
        if (Func64AD48(index)) {
            *topic = 20;
            return;
        }
        Func641474(topic, index);
        return;
    }
    AcNpc* npc = m_pNpc;
    SvNpc* svNpc;
    if (npc != NULL && (svNpc = static_cast<AcNpcNml*>(npc)->m_pSvNpc) != NULL &&
        IsEventInDays(13, *time::GetCurrentDate(), 1, 7, 1) && Func2FF638(100) < 50) {
        *topic = 40;
        SetVillagerProfileWords(svNpc->npc.villagerId);
        return;
    }
    *topic = 19;
    Func64B9F0(index);
}

// 0x00641904 (name is ours)
void AcNpcNml::TalkRcpt::Func641904(u8* topic, s32* index)
{
    // a talk about an event of the day: the first of the events of s_EventTopicEvents that is on (the countdown:
    // before its start); on February 29 a talk about the leap day
    const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
    for (s32 i = 0; i < 9; i++) {
        const u8 id = s_EventTopicEvents[i];
        const bool isBefore = event::IsBeforeStart(id, time::GetCurrentDate());
        const bool isOn = Func309C6C(id, time::GetCurrentDate());
        switch (id) {
        case event::EVENT_ID_NEW_YEARS_DAY:
            if (isOn) {
                *topic = 21;
                return;
            }
            break;
        case event::EVENT_ID_COUNTDOWN:
            if (isBefore) {
                *topic = 22;
                return;
            }
            break;
        case event::EVENT_ID_WEEDING_DAY:
            if (isOn) {
                // "_FreeF_Cleaning": three messages each in the town (1..3) and elsewhere (4..6), not the last one again
                *topic = 23;
                u32 personality = 0;
                AcNpc* npc = m_pNpc;
                if (npc != NULL) {
                    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc->m_Info.villager.id);
                    if (entry != NULL && (entry->kinds >> 4) < 8) {
                        personality = entry->kinds >> 4;
                    }
                }
                NpcNmlTalkFile* file = Func51D36C(personality);
                BitSet32 messages;
                messages.Init(3, true);
                s32 first = 1;
                if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
                    if (file->name.include("_FreeF_Cleaning") && file->index < 3) {
                        messages.Remove(file->index);
                    }
                } else {
                    first = 4;
                    if (file->name.include("_FreeF_Cleaning") && file->index > 3) {
                        messages.Remove(file->index - 3);
                    }
                }
                *index = messages.PickRandom() + first;
                return;
            }
            break;
        case event::EVENT_ID_BUNNY_DAY:
            if (isOn) {
                *topic = 24;
                return;
            }
            break;
        case event::EVENT_ID_TSUKIMI_CHUSEOK:
        case event::EVENT_ID_AUTUMN_MOON:
            if (isOn) {
                // by the high four bits of the region byte of the town; before 19:00 message 1, else 2
                switch (GetGardenData()->townData.region >> 4) {
                case 0:
                    *topic = 29;
                    break;
                case 1:
                    *topic = 30;
                    break;
                case 2:
                    *topic = 31;
                    break;
                case 3:
                    *topic = 32;
                    break;
                }
                *index = date->hour < 19 ? 1 : 2;
                return;
            }
            break;
        case event::EVENT_ID_SUMMER_SOLSTICE:
            if (isOn) {
                *topic = 25;
                return;
            }
            break;
        case event::EVENT_ID_WINTER_SOLSTICE:
            if (isOn) {
                *topic = 26;
                return;
            }
            break;
        case event::EVENT_ID_SHAMROCK_DAY:
            if (isOn) {
                *topic = 27;
                return;
            }
            break;
        }
    }
    if (date->month == 2 && date->day == 29) {
        *topic = 28;
    }
}

// 0x00641C34 (name is ours)
void AcNpcNml::TalkRcpt::Func641C34(u8* topic, s32* index)
{
    // the host: topic 33; else topic 34 (message 1; with bit 6 of unk_0xB6_0 in the record: 50 when the player is from
    // this town, else 2)
    if (netgame::IsMyPlayerHost()) {
        *topic = 33;
        return;
    }
    *topic = 34;
    SvNpcHomeHistory* history = GetHomeHistory();
    if (history == NULL || !history->unk_0xB6_6) {
        *index = 1;
        return;
    }
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player != NULL && IsSameTown(GetGardenPlus()->data.townData.townData1, player->townData2)) {
        *index = 50;
    } else {
        *index = 2;
    }
}

// 0x00641CF8 (name is ours)
s32 AcNpcNml::TalkRcpt::Func641CF8()
{
    AcNpc* npc = m_pNpc;
    if (npc == NULL) {
        return RESULT_DONE;
    }
    switch (GetEventState()) {
    case 0: {
        // the item in the hands: the item of the model, else the one of its tool slot
        NpcModel* model = npc->vf_0xFC();
        if (model == NULL) {
            return RESULT_DONE;
        }
        const SvFgName* item;
        if (!model->m_Item380.IsEmpty()) {
            item = &model->m_Item380;
        } else {
            NpcToolSlotData* data = Func767B38(model);
            item = data != NULL ? &data->entries[data->unk_0x24 & 1].item : &SvFgName::s_Empty;
        }
        if (item->IsEmpty()) {
            return RESULT_DONE;
        }
        static_cast<AcNpcNml*>(npc)->vf_0x198();
        npc->m_Action.RequestState18(0, &SvFgName::s_Empty);
        NextEventState();
        return RESULT_WAIT;
    }
    case 1:
        if (npc->m_Action.m_IsInterruptible) {
            return RESULT_DONE;
        }
        return RESULT_WAIT;
    }
    return RESULT_DONE;
}

// 0x00641DF0
s32 AcNpcNml::TalkRcpt::BranchEvCarnival(u32* index, const libms::FlowNodeBranch& node)
{
    if (node.GetId() != BRANCH_96) {
        return RESULT_NONE;
    }
    switch (node.GetParam()) {
    case 0: {
        // a random feather of the pockets (not the rainbow feather) to exchange: 0, none: 1
        *index = 1;
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL) {
            BitSet32 slots;
            slots.Init(16, false);
            SvPlayerInventory* inventory = &player->inventory;
            for (u32 i = 0; i < 16; i++) {
                const SvFgName* item = inventory->GetItem(i, NULL);
                if (item->GetKind() == item::KIND_FEATHER && !item->IsName(SvFgName::NAME_RAINBOW_FEATHER)) {
                    slots.Add(i);
                }
            }
            if (slots.count != 0) {
                *index = 0;
                m_Flags |= 0x10;
                m_Work.carnival.index = slots.PickRandom();
                const SvFgName* given = inventory->GetItem(m_Work.carnival.index, NULL);
                SvFgName feather(static_cast<SvFgName::ID>(PickCarnivalFeather(given)));
                m_Work.carnival.itemId = feather.GetFgNameId();
                SetItemWord(given, 0);
                SvFgName item(static_cast<SvFgName::ID>(m_Work.carnival.itemId));
                SetItemWord(&item, 1);
            }
        }
        return RESULT_DONE;
    }
    case 3: {
        // the player wears the Festivale outfit (accessory and tank dress, or tank and pants): 0
        *index = 1;
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player != NULL) {
            const SvPlayerOutfit* outfit = &player->playerAppearance.playerOutfit;
            if (outfit->GetHat()->IsName(SvFgName::NAME_FESTIVALE_ACCESSORY)) {
                const SvFgName* tops = outfit->GetTopWear();
                if (tops->IsName(SvFgName::NAME_FESTIVALE_TANK_DRESS) ||
                    (tops->IsName(SvFgName::NAME_FESTIVALE_TANK) &&
                     outfit->GetShownBottomWear()->IsName(SvFgName::NAME_FESTIVALE_PANTS))) {
                    *index = 0;
                }
            }
        }
        return RESULT_DONE;
    }
    case 5:
        *index = m_Work.carnival.unk_0x6 == 0 ? 1 : 0;
        return RESULT_DONE;
    }
    return RESULT_NONE;
}

// 0x00642058
s32 AcNpcNml::TalkRcpt::BranchEvClubSign(u32* index, const libms::FlowNodeBranch& node)
{
    switch (node.GetId()) {
    case BRANCH_96:
        if (node.GetParam() != 0) {
            return RESULT_NONE;
        }
        {
            // the villager signs the Signature Sheet: 0 when it has signed before (bit 5 of unk_0xBD_0), else 1 and the
            // bit is set
            SvNpcHomeHistory* history = GetHomeHistory();
            *index = 1;
            if (history != NULL) {
                if (history->unk_0xBD_0 & 0x20) {
                    *index = 0;
                } else {
                    history->unk_0xBD_0 |= 0x20;
                }
            }
            m_ItemCtrl.m_Item = SvFgName(SvFgName::NAME_SIGNATURE_SHEET);
            m_ItemCtrl.m_Wrap = 0;
        }
        return RESULT_DONE;
    case BRANCH_98:
        if (node.GetParam() != 0) {
            return RESULT_NONE;
        }
        {
            // the number of signatures: all 6: 3, 5: 2, more than one: 1, else 0
            *index = 0;
            const SvClubLol* club = &GetGardenData()->townData.shops.clubLol;
            if (club != NULL) {
                const s32 count = club->GetSignatureCount();
                if (count == 6) {
                    *index = 3;
                } else if (count == 5) {
                    *index = 2;
                } else if (count > 1) {
                    *index = 1;
                }
            }
        }
        return RESULT_DONE;
    }
    return RESULT_NONE;
}

// 0x00642170
s32 AcNpcNml::TalkRcpt::BranchEvSetsubun(u32* index, const libms::FlowNodeBranch& node)
{
    if (node.GetId() != BRANCH_96) {
        return RESULT_NONE;
    }
    switch (node.GetParam()) {
    case 0: {
        // the player wears an ogre mask: 0
        *index = 1;
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player != NULL) {
            const SvFgName* hat = player->playerAppearance.playerOutfit.GetHat();
            SvFgName red(SvFgName::NAME_RED_OGRE_MASK);
            bool isMask;
            if (Func2FE704(hat, &red)) {
                isMask = true;
            } else {
                SvFgName blue(SvFgName::NAME_BLUE_OGRE_MASK);
                isMask = Func2FE704(hat, &blue);
            }
            if (isMask) {
                *index = 0;
            }
        }
        return RESULT_DONE;
    }
    case 1: {
        // the player holds beans: 0
        *index = 1;
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player != NULL) {
            SvFgName beans(SvFgName::NAME_BEANS);
            if (Func2FE704(player->playerAppearance.playerOutfit.GetHeldItem(), &beans)) {
                *index = 0;
            }
        }
        return RESULT_DONE;
    }
    case 2: {
        // the villager holds beans: 0
        *index = 1;
        AcNpc* npc = m_pNpc;
        if (npc != NULL) {
            SvFgName beans(SvFgName::NAME_BEANS);
            if (Func2FE704(static_cast<AcNpcNml*>(npc)->vf_0x164(), &beans)) {
                *index = 0;
            }
        }
        return RESULT_DONE;
    }
    }
    return RESULT_NONE;
}

// 0x00642328
s32 AcNpcNml::TalkRcpt::BranchEvXmasHint(u32* index, const libms::FlowNodeBranch& node)
{
    if (node.GetId() != BRANCH_98 || node.GetParam() != 0) {
        return RESULT_NONE;
    }
    // the part of December: until the 10th, the 15th, the 22nd, later
    const s32 day = time::GetCurrentDate()->day;
    if (day <= 10) {
        *index = 0;
    } else if (day <= 15) {
        *index = 1;
    } else if (day <= 22) {
        *index = 2;
    } else {
        *index = 3;
    }
    return RESULT_DONE;
}

// 0x0064239C
s32 AcNpcNml::TalkRcpt::BranchReBirthday(u32* index, const libms::FlowNodeBranch& node)
{
    if (node.GetId() != BRANCH_96 || node.GetParam() != 0) {
        return RESULT_NONE;
    }
    // 0: bit 3 of unk_0xBD_0 in the record and the year of unk_0x196F6 of the player is this year
    *index = 1;
    SvNpcHomeHistory* history = GetHomeHistory();
    SvNpcData* data = &GetGardenPlus()->data.npcData;
    const u32 saveNo = SvGetPlayerSaveNo();
    if (history != NULL && (history->unk_0xBD_0 & 8) && saveNo < 4 &&
        data->villagers.unk_0x196F2[saveNo] == time::GetCurrentDate()->year) {
        *index = 0;
    }
    return RESULT_DONE;
}

// 0x00642448
s32 AcNpcNml::TalkRcpt::BranchSpPrologue(u32* index, const libms::FlowNodeBranch& node)
{
    if (node.GetId() != BRANCH_96 || node.GetParam() != 0) {
        return RESULT_NONE;
    }
    // 0: unk_0x8F28 of the player is at least 14
    *index = 1;
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player != NULL && player->unk_0x8F28 >= 14) {
        *index = 0;
    }
    return RESULT_DONE;
}

// 0x006424B4
s32 AcNpcNml::TalkRcpt::EventEvAprilfool(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    (void)flow;
    s32 result = RESULT_NONE;
    if (node.GetId() != EVENT_MESSAGE) {
        return result;
    }
    result = RESULT_WAIT;
    u16 kind;
    u16 value;
    node.GetParams(&kind, &value);
    if (kind == 0) {
        // the motto of the chosen villager (SYS_Motto, label: its model name)
        script::FlowSystem* system = IFlowRecept::GetOwner();
        if (system == NULL) {
            return result;
        }
        script::FlowSeq* seq = system->GetCurrent();
        const SvNpc* npc =
            static_cast<const SvNpc*>(event::Func300928(GetGardenPlus()->data.npcData.villagers.npcs, m_Work.aprilfool.villager));
        if (npc == NULL) {
            return result;
        }
        VillagerEntry* entry = const_cast<VillagerEntry*>(event::g_UnknownA84AEC.GetEntry(npc->npc.villagerId));
        if (entry == NULL) {
            return result;
        }
        sead::FixedSafeString<32> file;
        file.format("SYS_Motto");
        entry->modelName[VillagerEntry::MODEL_NAME_LENGTH] = 0;
        result = seq->StartMessage(file, entry->modelName);
    } else if (kind == 1) {
        // a random other villager of the town (with unk_0x11_6 of the player: only the ones in the bits unk_0x12_1 and
        // the one unk_0x11_2) and its profile as words
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player != NULL && ITalkRecept::GetOwner() != NULL) {
            void* npcs = GetGardenPlus()->data.npcData.villagers.npcs;
            BitSet32 villagers;
            villagers.Init(VILLAGER_NUM, false);
            CollectSettledVillagers(&villagers, true);
            const SvPlayerUnk8F77& data = player->unk_0x8F77;
            if (data.unk_0x11_6 && !data.unk_0x11_7) {
                const u32 kept = data.unk_0x11_2;
                const u32 bits = data.unk_0x12_1;
                for (s32 i = 0; i < VILLAGER_NUM; i++) {
                    if (static_cast<u32>(i) == kept) {
                        continue;
                    }
                    if ((bits & (1 << i)) != 0 || !villagers.Test(i)) {
                        villagers.Remove(i);
                    }
                }
            }
            villagers.Remove(static_cast<AcNpcNml*>(m_pNpc)->m_VillagerIndex);
            const s32 villager = villagers.PickRandom();
            const SvNpc* npc = static_cast<const SvNpc*>(event::Func300928(npcs, villager));
            if (npc != NULL) {
                m_Work.aprilfool.villager = villager;
                SetTownVillagerWord(villager, 0);
                SetVillagerProfileWords(npc->npc.villagerId);
            }
        }
        result = RESULT_DONE;
    }
    return result;
}

// 0x006426F4
s32 AcNpcNml::TalkRcpt::EventQ12Timeover(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    (void)flow;
    s32 result = RESULT_NONE;
    if (node.GetId() == EVENT_MESSAGE) {
        result = RESULT_WAIT;
        u16 kind;
        u16 value;
        node.GetParams(&kind, &value);
        if (kind == 0) {
            // (as FlowEndQ12End) the petition of the player ends
            SvPlayer* player = SvGetCurrentPlayer();
            if (player != NULL) {
                player->unk_0x8E08.Func5BD8D4(player);
                result = RESULT_DONE;
            }
        }
    }
    return result;
}

// 0x0064275C
void AcNpcNml::TalkRcpt::Func64275C(u8 value)
{
    // (a page-end function of NNPC_ApC_Sell) 6: the villager gives the item and the player pays, 9: it gives the item
    switch (value) {
    case 9: {
        const SvFgName item(static_cast<SvFgName::ID>(m_Work.approachC.itemId));
        Func64C9AC(&item, 0, true);
        break;
    }
    case 6: {
        const SvFgName item(static_cast<SvFgName::ID>(m_Work.approachC.itemId));
        Func64C9AC(&item, 0, true);
        const s32 diff = -m_Work.approachC.price;
        m_BellsDiff = diff;
        m_BellsTiming = BELLS_TIMING_PASS;
        break;
    }
    default:
        m_Func2C8 = &TalkRcpt::Func64275C;
        break;
    }
}

// 0x00642800
void AcNpcNml::TalkRcpt::Func642800(u8 value)
{
    // (a page-end function of NNPC_ApC_Want) 7: the player gives the item of the inventory slot and gets the bells,
    // 10: the player gives the item
    if (value == 7) {
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            return;
        }
        SvPlayerInventory* inventory = &player->inventory;
        SvFgName item(*inventory->GetItem(static_cast<s8>(m_Work.approachC.unk_0x7), NULL));
        KeepItem(&item);
        SvNpcHomeHistory* history = GetHomeHistory();
        if (history != NULL) {
            Func11438C(history->unk_0x82, &item);
        }
        Func2BFF98(inventory, static_cast<s8>(m_Work.approachC.unk_0x7), &SvFgName::s_Empty, 0, 1);
        m_BellsDiff = m_Work.approachC.price;
        m_BellsTiming = BELLS_TIMING_RECEIVE;
    } else if (value == 10) {
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            return;
        }
        SvPlayerInventory* inventory = &player->inventory;
        SvFgName item(*inventory->GetItem(static_cast<s8>(m_Work.approachC.unk_0x7), NULL));
        KeepItem(&item);
        SvNpcHomeHistory* history = GetHomeHistory();
        if (history != NULL) {
            Func11438C(history->unk_0x82, &item);
        }
        Func2BFF98(inventory, static_cast<s8>(m_Work.approachC.unk_0x7), &SvFgName::s_Empty, 0, 1);
    } else {
        m_Func2C8 = &TalkRcpt::Func642800;
    }
}

// 0x00642A60 (name is ours)
void AcNpcNml::TalkRcpt::SetVillagerProfileWords(u16 villagerId)
{
    script::StrMgr* strings = script::StrMgr::s_pInstance;
    script::TalkPhrase* phrase = GetPhrase();
    VillagerEntry* entry = const_cast<VillagerEntry*>(event::g_UnknownA84AEC.GetEntry(villagerId));
    if (entry == NULL || strings == NULL || phrase == NULL) {
        return;
    }
    script::WordRes word;
    entry->skillLabel[3] = 0;
    strings->FindByLabel(&word, "STR_NNpc_skill", entry->skillLabel);
    phrase->SetWord2AC(word, 12, 0);
    entry->familyLabel[3] = 0;
    strings->FindByLabel(&word, "STR_NNpc_family", entry->familyLabel);
    phrase->SetWord2AC(word, 10, 0);
    entry->dreamLabel[3] = 0;
    strings->FindByLabel(&word, "STR_NNpc_dream", entry->dreamLabel);
    phrase->SetWord2AC(word, 11, 0);
    phrase->SetMonth(entry->birthMonth >> 4, 0);
    phrase->SetDay(entry->birthDay, 0);
}

// 0x00642BBC
bool AcNpcNml::TalkRcpt::Func642BBC(s32* value, u32 kind)
{
    // a random item of the list Func51DA80 for which Func5363CC of the villager (kind 3: the one of the house of the
    // current stage, else this one) gives a value; the item becomes the word 0, in a villager house its song the word 1
    *value = -1;
    bool result = false;
    if (kind >= 4) {
        return result;
    }
    const SvNpc* npc;
    if (kind == 3) {
        SvGardenPlus* plus = GetGardenPlus();
        npc = static_cast<const SvNpc*>(
            event::Func300928(plus->data.npcData.villagers.npcs, stage::GetNpcHouseIndex(stage::GetCurrent())));
    } else {
        if (m_pNpc == NULL) {
            return result;
        }
        npc = static_cast<AcNpcNml*>(m_pNpc)->m_pSvNpc;
    }
    if (npc == NULL) {
        return result;
    }
    const u32 personality = Func2FE510(npc);
    SearchCand<48> cand;
    cand.Clear();
    const s32 num = Func51DA80();
    s32 found = 0;
    s32 chosen = -1;
    for (s32 i = 0; i < num; i++) {
        const s32 itemValue = Func5363CC(Func51DF94(i), personality, kind);
        if (itemValue != 0) {
            found++;
            if (Func2FF638(found) == 0) {
                chosen = i;
                *value = itemValue;
            }
        }
    }
    if (chosen == -1) {
        return result;
    }
    SetItemWord(Func51DF94(chosen), 0);
    if (stage::IsKind(stage::KIND_NPC_HOUSE, stage::GetCurrent())) {
        const SvFgName song(npc->song);
        SetItemWord(&song, 1);
    }
    result = true;
    return result;
}

// 0x00642D60 slot 0xC0
void AcNpcNml::TalkRcpt::OnTag7_18(u8 a, u8 b, u16 c, u16 d)
{
    // a game of NNPC_Ev_Halloween sets the bit 1 of m_Unknown2D2 (read by vf_0x128)
    const sead::FixedSafeString<32>* name = GetFlowName();
    if (name != NULL && name->include(sead::SafeStringBase<char>("NNPC_Ev_Halloween"))) {
        m_Unknown2D2 |= 2;
    }
    NpcTalkRecept::OnTag7_18(a, b, c, d);
}

// 0x00642DF4
void AcNpcNml::TalkRcpt::Func642DF4(u8* topic, s32* index)
{
    // a free talk topic: in the village one of five (the villager's tool, the player's tool or toy, Func64A0A0,
    // Func64A828, the sky), picked at random among the possible ones; elsewhere one of the house topics (the
    // villager's own house, the house of another villager, a player's house) or Func647124
    AcNpcNml* npc = static_cast<AcNpcNml*>(m_pNpc);
    if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
        BitSet32 topics;
        topics.Init(5, true);
        if (npc == NULL || npc->vf_0x164()->IsEmpty()) {
            topics.Remove(0);
        }
        topics.Remove(1);
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player != NULL) {
            SvFgName item(*player->playerAppearance.playerOutfit.GetHeldItem());
            if (!item.IsEmpty()) {
                switch (item.GetKind()) {
                case item::KIND_AXE:
                case item::KIND_NET:
                case item::KIND_ROD:
                case item::KIND_SHOVEL:
                case item::KIND_SLINGSHOT:
                case item::KIND_WATERING_CAN:
                case item::KIND_HAMMER:
                case item::KIND_FIREWORK:
                case item::KIND_UMBRELLA:
                case item::KIND_CRACKER:
                case item::KIND_SOAP_BUBBLE:
                case item::KIND_BALLOON:
                case item::KIND_WINDMILL:
                case item::KIND_COFFEE:
                    topics.Add(1);
                    break;
                default:
                    if (item.GetFgNameId() == SvFgName::NAME_DANDELION_PUFFS_295B) {
                        topics.Add(1);
                    }
                    break;
                }
            }
        }
        for (;;) {
            if (topics.count <= 0) {
                topics.Add(4);
            }
            switch (topics.PickRandom()) {
            case 0: {
                if (npc == NULL) {
                    topics.Remove(0);
                    continue;
                }
                *topic = TOPIC_FREE_B_ITEM_N;
                const SvFgName* tool = npc->vf_0x164();
                if (tool->GetKind() == item::KIND_UMBRELLA) {
                    *index = 5;
                    return;
                }
                switch (tool->GetFgNameId()) {
                case SvFgName::NAME_NET:
                    *index = 2;
                    break;
                case SvFgName::NAME_FISHING_ROD:
                    *index = 3;
                    break;
                case SvFgName::NAME_SHOVEL:
                    *index = 1;
                    break;
                case SvFgName::NAME_WATERING_CAN:
                    *index = 4;
                    break;
                }
                return;
            }
            case 1: {
                *topic = TOPIC_FREE_B_ITEM_P;
                const SvFgName* item = player->playerAppearance.playerOutfit.GetHeldItem();
                s32 value = -1;
                switch (item->GetKind()) {
                case item::KIND_SHOVEL:
                    value = 1;
                    break;
                case item::KIND_NET:
                    value = 2;
                    break;
                case item::KIND_ROD:
                    value = 3;
                    break;
                case item::KIND_WATERING_CAN:
                    value = 4;
                    break;
                case item::KIND_UMBRELLA:
                    value = 5;
                    break;
                case item::KIND_AXE:
                    value = 6;
                    break;
                case item::KIND_SLINGSHOT:
                    value = 7;
                    break;
                case item::KIND_CRACKER:
                    value = 8;
                    break;
                case item::KIND_SOAP_BUBBLE:
                    value = 9;
                    break;
                case item::KIND_WINDMILL:
                    value = 10;
                    break;
                case item::KIND_FIREWORK:
                    value = 11;
                    break;
                case item::KIND_BALLOON:
                    value = 12;
                    break;
                case item::KIND_HAMMER:
                    value = 14;
                    break;
                case item::KIND_COFFEE:
                    value = 15;
                    break;
                default:
                    if (item->GetFgNameId() == SvFgName::NAME_DANDELION_PUFFS_295B) {
                        value = 13;
                    }
                    break;
                }
                *index = value;
                return;
            }
            case 2:
                *topic = TOPIC_FREE_B_OBJ;
                if (Func64A0A0(index)) {
                    return;
                }
                topics.Remove(2);
                continue;
            case 3:
                *topic = TOPIC_FREE_B_SPOT;
                if (npc == NULL) {
                    *index = 1;
                    return;
                }
                if (Func64A828(topic, index, npc)) {
                    return;
                }
                topics.Remove(3);
                continue;
            case 4:
                *topic = TOPIC_FREE_B_WEATHER;
                if (weather::IsMeteorShowerDay()) {
                    const weather::SkyEventState state = weather::GetMeteorShowerState();
                    if (state == weather::SKY_EVENT_BEFORE) {
                        const s32 hour = time::GetCurrentDate()->hour;
                        if (hour >= 6) {
                            if (hour < 12) {
                                *index = 1;
                                return;
                            }
                            if (hour < 19) {
                                *index = 2;
                                return;
                            }
                        }
                    } else if (state == weather::SKY_EVENT_ACTIVE) {
                        *index = 3;
                        return;
                    }
                }
                if (weather::IsRainbowDay() && weather::GetRainbowState() == weather::SKY_EVENT_ACTIVE) {
                    *index = weather::IsDoubleRainbow() ? 5 : 4;
                    return;
                }
                {
                    s32 value = 8;
                    if (weather::IsAuroraDay()) {
                        const weather::SkyEventState state = weather::GetAuroraState();
                        if (state == weather::SKY_EVENT_BEFORE) {
                            value = 6;
                        } else if (state == weather::SKY_EVENT_ACTIVE) {
                            value = 7;
                        }
                    }
                    *index = value;
                }
                return;
            default:
                return;
            }
        }
    }

    BitSet32 topics;
    topics.Init(4, false);
    topics.Add(3);
    if (npc != NULL &&
        stage::GetNpcHouseIndex(stage::GetCurrent()) == npc->m_VillagerIndex) {
        topics.Add(0);
    } else if (stage::IsKind(stage::KIND_PLAYER_HOUSE, stage::GetCurrent())) {
        topics.Add(2);
    } else if (stage::IsKind(stage::KIND_NPC_HOUSE, stage::GetCurrent())) {
        topics.Add(1);
    }
    if (stage::IsKind(stage::KIND_NPC_HOUSE, stage::GetCurrent())) {
        SetTownVillagerWord(stage::GetNpcHouseIndex(stage::GetCurrent()), 0);
        if (static_cast<s32>(BsNpcMgr::s_CounterPeriod) >= 2) {
            BsNpcMgr* manager = BsNpcMgr::s_pInstance;
            if (manager != NULL) {
                GetVisitNpcIdxCB func(stage::GetNpcHouseIndex(stage::GetCurrent()));
                manager->ForeachImpl(func);
                if (func.m_VisitorIndex != -1) {
                    SetTownVillagerWord(func.m_VisitorIndex, 1);
                }
            }
        }
    }
    if (topics.count <= 0) {
        return;
    }
    bool isSet;
    switch (topics.PickRandom()) {
    case 0:
        *topic = TOPIC_FREE_C_FURNITURE;
        isSet = Func642BBC(index, 2);
        break;
    case 1:
        *topic = TOPIC_FREE_C_FURNITURE_PARTNER;
        isSet = Func642BBC(index, 3);
        break;
    case 2:
        *topic = TOPIC_Q08_FURNITURE;
        isSet = Func642BBC(index, 0);
        break;
    case 3:
        *topic = TOPIC_FREE_C_ROOM;
        isSet = false;
        break;
    default:
        isSet = false;
        break;
    }
    if (isSet) {
        return;
    }
    *topic = TOPIC_FREE_C_ROOM;
    Func647124();
}

// 0x00643500
s32 AcNpcNml::TalkRcpt::BranchEvCountdown(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = RESULT_NONE;
    switch (node.GetId()) {
    case BRANCH_96:
        switch (node.GetParam()) {
        case 0: {
            // 0: the villager talked about it before (bit 0 of unk_0xBD_0 in the record), else 1 and the bit is set
            SvNpcHomeHistory* history = GetHomeHistory();
            if (history == NULL) {
                return result;
            }
            if (history->unk_0xBD_0 & 1) {
                *index = 0;
            } else {
                *index = 1;
                history->unk_0xBD_0 |= 1;
            }
            break;
        }
        case 1:
            // 0: the 31st
            *index = time::GetCurrentDate()->day == 31 ? 0 : 1;
            break;
        case 2:
            // 0: in the village
            *index = stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) ? 0 : 1;
            break;
        case 3:
            // 0: before 2 o'clock
            *index = time::GetCurrentDate()->hour < 2 ? 0 : 1;
            break;
        case 4:
            // 0: Func51D9D8 of the villager (the host only)
            *index = 1;
            if (m_pNpc != NULL && Func51D9D8(static_cast<AcNpcNml*>(m_pNpc)->m_VillagerIndex)) {
                *index = 0;
            }
            break;
        case 5: {
            // 0: the player wears a hat with the value 63 of Func769264 (meaning unknown)
            SvPlayer* player = PlayerGetOwnSvPlayer();
            if (player == NULL) {
                return result;
            }
            const SvFgName* hat = player->playerAppearance.playerOutfit.GetHat();
            *index = !hat->IsEmpty() && Func769264(hat) == 63 ? 0 : 1;
            break;
        }
        default:
            return result;
        }
        result = RESULT_DONE;
        break;
    case BRANCH_98:
        if (node.GetParam() != 0) {
            return result;
        }
        // the minute: before 30, before 55, before 59, later
        {
            const s32 minute = time::GetCurrentDate()->minute;
            if (minute < 30) {
                *index = 0;
            } else if (minute < 55) {
                *index = 1;
            } else {
                *index = minute < 59 ? 2 : 3;
            }
        }
        result = RESULT_DONE;
        break;
    }
    return result;
}

// 0x006436BC
s32 AcNpcNml::TalkRcpt::BranchQ06ATimeover(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = RESULT_NONE;
    switch (node.GetId()) {
    case BRANCH_96:
        switch (node.GetParam()) {
        case 0: {
            // 0: the pockets hold the item unk_0x6C of the request as a wrapped item or a letter (its slot goes into
            // m_Work.q06a.index); the villager's value for the player changes by -1, without the item by -3
            *index = 1;
            SvPlayerUnk8D84* data = Func51D0E8();
            data->unk_0x9 = 4;
            SvNpc* npc = m_pNpc != NULL ? static_cast<AcNpcNml*>(m_pNpc)->m_pSvNpc : NULL;
            SvPlayer* player = PlayerGetOwnSvPlayer();
            if (player != NULL && npc != NULL) {
                SvPlayerInventory* inventory = &player->inventory;
                for (u32 i = 0; i < POCKET_SLOT_NUM; i++) {
                    const SvPlayerInventory::ItemAppearance appearance = inventory->GetAppearance(i);
                    if (appearance != SvPlayerInventory::ITEM_APPEARANCE_MAIL &&
                        appearance != SvPlayerInventory::ITEM_APPEARANCE_WRAP_PRESENT) {
                        continue;
                    }
                    if (Func2FE704(inventory->GetItem(i), &data->unk_0x6C)) {
                        *index = 0;
                        m_Work.q06a.index = i;
                        npc->Func112FB0(-1, 0, 1);
                        break;
                    }
                }
                if (*index != 0) {
                    npc->Func112FB0(-3, 0, 1);
                }
            }
            break;
        }
        case 1: {
            // 0: the pockets hold the item unk_0x6C of the request (its slot goes into m_Work.q06a.index)
            *index = 1;
            SvPlayerInventory* inventory = &PlayerGetOwnSvPlayer()->inventory;
            SvPlayerUnk8D84* data = Func51D0E8();
            for (u32 i = 0; i < POCKET_SLOT_NUM; i++) {
                if (Func2FE704(inventory->GetItem(i), &data->unk_0x6C)) {
                    *index = 0;
                    m_Work.q06a.index = i;
                    break;
                }
            }
            break;
        }
        default:
            return result;
        }
        result = RESULT_DONE;
        break;
    case BRANCH_100: {
        if (node.GetParam() != 0) {
            return result;
        }
        // the value of Func757984 of the request - 1 (0..7) and mini2 of the request as the word 0
        SvPlayerUnk8D84* data = Func51D0E8();
        if (data->unk_0x6C.IsEmpty()) {
            return result;
        }
        s32 value;
        Func757984(data, &value);
        value--;
        *index = value;
        if (static_cast<u32>(value) > 7) {
            return result;
        }
        SetVillagerWord(Func51D0E8()->GetMini(1), 0);
        result = RESULT_DONE;
        break;
    }
    }
    return result;
}

// 0x006438D8
void AcNpcNml::TalkRcpt::FlowEndQ12End()
{
    if (!m_Work.reward.isGiven) {
        return;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL) {
        player->unk_0x8E08.Func5BD8D4(player);
    }
}

// 0x00643908 (name is ours)
void AcNpcNml::TalkRcpt::MessageAgainConnect(u8 value)
{
    // the choices after the talk again ("STR_Select_Talk" 0..4, with "Ai_Again" in the message file 5..9; the second
    // 10..14 / 15..19) behind the ones of Func63E9A8; the choice is handled by Func644AA0
    s32 first = GetRandom(5);
    s32 second = GetRandom(5) + 10;
    if (GetTalkMessageFile()->include("Ai_Again")) {
        first += 5;
        second += 5;
    }
    script::ChoiceItemData firstItem("STR_Select_Talk", first, 0, 0, 0, 0);
    script::ChoiceItemData secondItem("STR_Select_Talk", second, 0, 0, 1, 0);
    ITalkRecept::GetOwner()->StartChoice();
    s32 num = 0;
    Func63E9A8(&num);
    ITalkRecept::GetOwner()->SetChoiceItem(num++, &firstItem);
    ITalkRecept::GetOwner()->SetChoiceItem(num++, &secondItem);
    ITalkRecept::GetOwner()->SetChoiceNum(num, num - 1);
    // (Func644AA0 does not read its arguments)
    m_Func2B8 = &TalkRcpt::Func644AA0;
}

// 0x00643A58
void AcNpcNml::TalkRcpt::Func643A58(u8 value)
{
    // (a page-end function of NNPC_ApC_Trade) 8: the player gives the item of the inventory slot, the villager gives
    // the item of the topic
    if (value != 8) {
        m_Func2C8 = &TalkRcpt::Func643A58;
        return;
    }
    const SvFgName item(static_cast<SvFgName::ID>(m_Work.approachC.itemId));
    SvPlayer* player = SvGetCurrentPlayer();
    SvFgName given(SvFgName::s_Empty);
    if (player != NULL) {
        SvPlayerInventory* inventory = &player->inventory;
        given = *inventory->GetItem(static_cast<s8>(m_Work.approachC.unk_0x7), NULL);
        SvNpcHomeHistory* history = GetHomeHistory();
        if (history != NULL) {
            Func11438C(history->unk_0x82, &given);
        }
        Func2BFF98(inventory, static_cast<s8>(m_Work.approachC.unk_0x7), &SvFgName::s_Empty, 0, 1);
    }
    KeepItem(&given);
    Func64C9AC(&item, 0, true);
}

// 0x00643BE0
void AcNpcNml::TalkRcpt::Func643BE0(s32 number, const char* file)
{
    // jumps to the label of the number in the message file (with the prefix of the personality, OnStartMessage)
    sead::FixedSafeString<32> name;
    name.format("%s", file);
    OnStartMessage(&name);
    ITalkRecept::GetOwner()->Jump(number, name.getCString(), NULL, 3);
}

// 0x00643C60 slot 0x38
void AcNpcNml::TalkRcpt::GetTag5_12(script::IWord* word)
{
    if (m_pSpeaker != this && m_pSpeaker != NULL) {
        m_pSpeaker->GetTag5_12(word);
        return;
    }
    // the sign of the zodiac of the birthday of the villager
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(GetNpcVillagerId(m_pNpc));
    if (entry == NULL) {
        return;
    }
    script::StrMgr::s_pInstance->GetString(word, "STR_Constellation", time::GetZodiacSign(entry->birthMonth >> 4, entry->birthDay));
}

// (no caller in the binary; the copy of an inline helper) the item goes into the list unk_0x62 of the record
// 0x00643D08
void AcNpcNml::TalkRcpt::Func643D08(const SvFgName* item)
{
    SvNpcHomeHistory* history = GetHomeHistory();
    if (history != NULL) {
        Func11438C(history->unk_0x62, item);
    }
}

// (no caller in the binary; the copy of an inline helper) the item goes into the list unk_0x82 of the record
// 0x00643D30
void AcNpcNml::TalkRcpt::Func643D30(const SvFgName* item)
{
    SvNpcHomeHistory* history = GetHomeHistory();
    if (history != NULL) {
        Func11438C(history->unk_0x82, item);
    }
}

// 0x00643D58
void AcNpcNml::TalkRcpt::Func643D58(const script::ChoiceItem* item, s32 cursor)
{
    m_Work.values[9] = cursor;
}

// 0x00643D60
void AcNpcNml::TalkRcpt::FlowEndQ03Give()
{
    const u8 kind = m_Work.letter.unk_0x3;
    if (kind == 0) {
        return;
    }
    svqst::TimeCapsule* capsule =
        Func5BBD70(&GetGardenData()->GetNpcData()->villagers.unk_0x17448, m_Work.letter.index);
    SvPlayer* player = SvGetCurrentPlayer();
    const s32 letter = Func75713C(capsule, player);
    if (letter != -1) {
        ClearMailboxLetter(player->letters, letter);
    }
    capsule->unk_0x9 = 9;
    if (kind == 1) {
        SvAddActivity(SV_ACTIVITY_VILLAGER_FAVOR, 1);
        AddBadgeValue(SV_BADGE_VALUE_VILLAGER_FAVOR, 1);
    }
}

// 0x00643DE8
void AcNpcNml::TalkRcpt::FlowEndQ11Sick()
{
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player != NULL) {
        GetGardenData()->GetNpcData()->villagers.sickness.AddVisitor(&player->playerInfo);
    }
}

// 0x00643E24
void AcNpcNml::TalkRcpt::Func643E24(u8 value)
{
    if (value != 9) {
        m_Func2C8 = &TalkRcpt::Func643E24;
        return;
    }
    const SvFgName item(static_cast<SvFgName::ID>(SvFgName::NAME_MEDICINE));
    m_ItemCtrl.m_Item = item;
    m_ItemCtrl.m_Wrap = 0;
    Func64C9AC(&item, 0, false);
}

// 0x00643E94
void AcNpcNml::TalkRcpt::Func643E94(u8 value)
{
    // (a page-end function) 1: the hook Func637958 starts (while another hook runs: again later) and the talk quits
    if (value != 1) {
        return;
    }
    if (!SetHook(&s_Hook)) {
        m_Func2C8 = &TalkRcpt::Func643E94;
        return;
    }
    ITalkRecept::GetOwner()->RequestQuit(0, false, false);
    SetEventState(0);
}

// 0x00643F08
bool AcNpcNml::TalkRcpt::Func643F08(BitSet32* set, SvNpc* npc, s32 first, s32 end, bool isAll)
{
    // the item indices first..end-1 of the room of the villager for which Func310588 of its entry is false go into set;
    // the first empty one of them clears set before (true: one was found), without isAll the search ends there
    bool isFound = false;
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc->npc.villagerId);
    for (s32 i = first; i < end; i++) {
        const SvFgName item = npc->Func30B5A8(i);
        const bool isEmpty = item.IsEmpty();
        if (isEmpty) {
            if (Func310588(entry, i)) {
                continue;
            }
            if (!isFound) {
                set->bits = 0;
                set->count = 0;
            }
            set->Add(i);
            isFound = true;
            if (!isAll) {
                break;
            }
        }
        if (!Func310588(entry, i)) {
            set->Add(i);
        }
    }
    return isFound;
}

// 0x00644010
void AcNpcNml::TalkRcpt::Func644010(u8* topic, s32* index)
{
    // the free topic of the approach C (Func637350: 0 present, 1 sell, 2 trade, 3 want, 4 none) by the weights of the
    // state of the player: bit 0 no item of the pockets the villager may want, bit 1 no empty pocket slot, bit 2 less
    // than APPROACH_SELL_MONEY bells; with full pockets and no such item the topic comes from Func644380 (mode 2)
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL) {
        return;
    }
    SvPlayerInventory* inventory = &player->inventory;
    u32 state = 0;
    if (player->pocketMoney.Get() < APPROACH_SELL_MONEY) {
        state = 4;
    }
    if (inventory->FindEmptySlot() < 0) {
        state += 2;
    }
    bool isFound = false;
    SvNpc* npc = m_pNpc != NULL ? static_cast<AcNpcNml*>(m_pNpc)->m_pSvNpc : NULL;
    if (npc != NULL) {
        const SvNpcHomeHistory* history = Func309D90(npc, &player->playerInfo);
        if (history != NULL) {
            bool isInsectBlocked = false;
            bool isFishBlocked = false;
            bool isDummyFtrBlocked = false;
            const SvPlayerUnk8D4C* entry = Func76EC30(player, npc);
            if (entry != NULL && entry->unk_0x9 == 0) {
                if (entry->unk_0xE < 3) {
                    isInsectBlocked = true;
                } else {
                    isFishBlocked = true;
                }
            }
            const SvPlayerUnk8D6C* entry2 = Func76ED18(player, npc);
            if (entry2 != NULL && entry2->unk_0x9 == 0) {
                isDummyFtrBlocked = true;
            }
            for (u32 i = 0; i < POCKET_SLOT_NUM; i++) {
                const SvFgName item(*inventory->GetItem(i, NULL));
                if (inventory->GetAppearance(i) != 0) {
                    continue;
                }
                if (IsApproachItem(&item, isFishBlocked, isInsectBlocked, isDummyFtrBlocked, history)) {
                    isFound = true;
                    break;
                }
            }
        }
    }
    if (!isFound) {
        state++;
    }
    s32 present = 0;
    s32 sell = 0;
    s32 tradeOrWant = 0;
    switch (state) {
    case 0:
        tradeOrWant = 25;
        sell = 25;
        present = 25;
        break;
    case 1:
        present = 20;
        sell = 80;
        break;
    case 2:
    case 6:
        tradeOrWant = 50;
        break;
    case 4:
        tradeOrWant = 40;
        present = 20;
        break;
    case 5:
        present = 100;
        break;
    case 3:
    case 7:
        Func644380(topic, index, 2);
        return;
    }
    s32 random = Func2FF638(100);
    u32 kind;
    if (present != 0 && (random -= present) < 0) {
        kind = 0;
    } else if (sell != 0 && (random -= sell) < 0) {
        kind = 1;
    } else if (tradeOrWant != 0 && (random -= tradeOrWant) < 0) {
        kind = 2;
    } else if (tradeOrWant != 0 && (random -= tradeOrWant) < 0) {
        kind = 3;
    } else {
        kind = 4;
    }
    Func637350(kind, topic);
}

// 0x00644380
void AcNpcNml::TalkRcpt::Func644380(u8* topic, s32* index, s32 mode)
{
    // picks one of the seven topic selectors of a free talk by the weights of the mode (0..3; the second row of the
    // modes 1..3 without an event, except on February 29). The fifth weight needs an event topic or February 29, the
    // seventh one is cleared by vf_0x190 of the villager, the fourth one in a net game (not in mode 3).
    u32 choice = 7;
    const TopicWeights* table;
    switch (mode) {
    case 0:
        table = &s_TopicWeights0;
        break;
    case 1:
        table = &s_TopicWeights1[IsWithoutEvent() ? 1 : 0];
        break;
    case 2:
        table = &s_TopicWeights2[IsWithoutEvent() ? 1 : 0];
        break;
    case 3:
        table = &s_TopicWeights3[IsWithoutEvent() ? 1 : 0];
        break;
    default:
        return;
    }
    TopicWeights weights = *table;
    if (weights.value[4] != 0) {
        bool hasEvent = false;
        for (s32 i = 0; i < 9; i++) {
            if (event::IsActive(s_EventTopicEvents[i]) &&
                !event::IsAfterEnd(s_EventTopicEvents[i], time::GetCurrentDate())) {
                hasEvent = true;
                break;
            }
        }
        if (!hasEvent) {
            const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
            if (date->month != 2 || date->day != 29) {
                weights.value[4] = 0;
            }
        }
    }
    if (static_cast<AcNpcNml*>(m_pNpc)->vf_0x190()) {
        weights.value[6] = 0;
    }
    if (mode != 3 && netgame::IsMultiPlayer()) {
        weights.value[3] = 0;
    }
    s32 value = Func2FF638(weights.value[0] + weights.value[1] + weights.value[2] + weights.value[3] +
                           weights.value[4] + weights.value[5] + weights.value[6]);
    for (u32 i = 0; i < 7; i++) {
        value -= weights.value[i];
        if (value < 0) {
            choice = static_cast<u8>(i);
            break;
        }
    }
    if (choice < 7) {
        (this->*s_TopicSelectors[choice])(topic, index);
    }
}

// 0x00644628
void AcNpcNml::TalkRcpt::MessageReQ03(script::TalkLabel* message)
{
    MessageReNewyearPatrick(message);
    if (g_NpcNmlTalkValues.unk_0x1C != 0) {
        m_pTextCallback = SelectTextReQ03;
    }
}

// 0x00644654
void AcNpcNml::TalkRcpt::MessageReQ04(script::TalkLabel* message)
{
    MessageReNewyearPatrick(message);
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return;
    }
    u8& state = player->unk_0x8DFA.unk_0x9;
    if (state == 6) {
        state = 9;
    } else if (state == 10) {
        state = 3;
    }
}

// 0x00644694
void AcNpcNml::TalkRcpt::MessageReQ08(script::TalkLabel* message)
{
    MessageReNewyearPatrick(message);
    SvNpcDataUnk173A4* data = &GetGardenData()->GetNpcData()->villagers.unk_0x173A0;
    if (g_NpcNmlTalkValues.unk_0x20 == 1) {
        data->Func30B944(1);
    }
    data->Func5BE0E4();
}

// 0x006446D8
void AcNpcNml::TalkRcpt::MessageReQ09(script::TalkLabel* message)
{
    MessageReNewyearPatrick(message);
    SvNpcDataUnk173A4* data = &GetGardenData()->GetNpcData()->villagers.unk_0x173C6;
    if (g_NpcNmlTalkValues.unk_0x20 == 1) {
        data->Func30B944(1);
    }
    data->Func5BE0E4();
}

// 0x00644724
void AcNpcNml::TalkRcpt::FlowEndApproach()
{
    if (m_Unknown2D0 < REQUEST_NUM) {
        IFlowRecept::GetOwner()->RequestJump(g_NpcNmlRequestFlows[m_Unknown2D0], static_cast<const char*>(NULL));
        if (m_Unknown2D0 == 0 && m_Work.approach.pHistory != NULL) {
            // the nickname of the player
            static_cast<script::IWord&>(m_Word28C).Copy(script::WordCPtrSv(m_Work.approach.pHistory->unk_0x50, 9));
        }
    }
    m_Unknown2D0 = REQUEST_NUM;
}

// 0x006447C0
void AcNpcNml::TalkRcpt::Func6447C0(u8 value)
{
    if (value != 9) {
        m_Func2C8 = &TalkRcpt::Func6447C0;
        return;
    }
    SvFgName item(static_cast<SvFgName::ID>(m_Work.item.itemId));
    Func64C9AC(&item, 0, true);
}

// 0x0064481C
s32 AcNpcNml::TalkRcpt::IndexEvNpcbdayH(script::IWord* word)
{
    const s32 villager = static_cast<AcNpcNml*>(m_pNpc)->m_VillagerIndex;
    for (s32 i = 0; i < VILLAGER_NUM; i++) {
        if (i == villager) {
            continue;
        }
        void* entry = Func2FE4A0(i);
        if (entry == NULL || Func309A70(entry) != villager) {
            continue;
        }
        return i;
    }
    return -1;
}

// 0x00644878 slot 0x150
// 0x00773EA8 (thunk)
SvMail* AcNpcNml::TalkRcpt::vf_0x28(const libms::FlowNodeEvent& node)
{
    (void)node;
    const sead::FixedSafeString<32>* name = GetFlowName();
    if (name != NULL && name->include(sead::SafeStringBase<char>("NNPC_Q03_Give"))) {
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player != NULL) {
            return GetMailboxLetter(player->letters, m_Work.letter.letterIndex);
        }
    }
    return m_pMail;
}

// 0x006448F0
s32 AcNpcNml::TalkRcpt::EventEvAprilfoolHint(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = script::IFlowRecept::RESULT_NONE;
    if (node.GetId() == 7) {
        u16 low;
        u16 high;
        node.GetParams(&low, &high);
        if (low == 0) {
            result = script::IFlowRecept::RESULT_WAIT;
            script::FlowSystem* owner = IFlowRecept::GetOwner();
            if (owner != NULL) {
                script::FlowSeq* seq = owner->GetCurrent();
                SvNpc* npc = GetSvNpc();
                if (npc != NULL) {
                    VillagerEntry* entry = FindVillagerEntry(npc->npc.villagerId);
                    if (entry != NULL) {
                        sead::FixedSafeString<32> file;
                        file.format("SYS_Motto");
                        // the model name of the villager (the original writes the end into the table)
                        entry->modelName[VillagerEntry::MODEL_NAME_LENGTH] = '\0';
                        result = seq->StartMessage(file, entry->modelName);
                    }
                }
            }
        }
    }
    return result;
}

// 0x006449E0
void AcNpcNml::TalkRcpt::Slot10CQ06BGive(const Event* event)
{
    if (event->kind != Event::KIND_PLAYER_PASS) {
        return;
    }
    SvPlayerUnk8D84* data = Func51D0E8();
    SvTime now(time::GetNow());
    if (data->Func758858(&now)) {
        data->unk_0x9 = 2;
    } else {
        data->unk_0x9 = 1;
        SvAddActivity(SV_ACTIVITY_VILLAGER_FAVOR, 1);
        AddBadgeValue(SV_BADGE_VALUE_VILLAGER_FAVOR, 1);
    }
    s32 value = 3;
    if (Func758A84(data, 0)) {
        value = 1;
    }
    SvNpc* npc = GetSvNpc();
    if (npc != NULL) {
        npc->Func112FB0(value, NULL, 1);
    }
}

// 0x00762ED0
inline u8 AcNpcNml::TalkRcpt::GetFishingTourneyTalk()
{
    const SvNpcHomeHistory* record = FindHomeHistoryOf(this);
    if (record == NULL) {
        return 0;
    }
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    const u32 time = now->hour * 100 + now->minute;
    if ((record->unk_0xBD_0 & 0x40) || time < 600 || time >= 2130) {
        return 0;
    }
    return static_cast<AcNpcNml*>(m_pNpc)->vf_0x180() ? 1 : 2;
}

// 0x00762C00
inline bool AcNpcNml::TalkRcpt::CanTalkBugOff()
{
    const SvNpcHomeHistory* record = FindHomeHistoryOf(this);
    return record != NULL && !(record->unk_0xBD_0 & 0x40);
}

// 0x00644AA0
void AcNpcNml::TalkRcpt::Func644AA0(const script::ChoiceItem* item, s32 cursor)
{
    (void)item;
    (void)cursor;
    if (ITalkRecept::GetOwner() == NULL || ITalkRecept::GetOwner()->GetChoice() == NULL) {
        return;
    }
    switch (ITalkRecept::GetOwner()->GetChoice()->CallGetChosenItem()->GetData()) {
    case CHOICE_END:
        Func643BE0(-1, "BO_End");
        return;
    case CHOICE_FREE_TALK: {
        SvPlayer* player = SvGetCurrentPlayer();
        s32 index = -1;
        u8 topic = TOPIC_NONE;
        Func63F90C(&topic, &index);
        if (player != NULL && netgame::IsHost() && !player->playerFlags.unk_0x5_2 &&
            !Func309C6C(event::EVENT_ID_HALLOWEEN, time::GetCurrentDate()) &&
            !Func309C6C(event::EVENT_ID_TOY_DAY, time::GetCurrentDate())) {
            // the prologue talk of a villager (BO_Sp_Prologue) is skipped for April Fools' Day and Bean Day talks
            if ((Func309C6C(event::EVENT_ID_APRIL_FOOLS_DAY, time::GetCurrentDate()) ||
                 (!player->unk_0x8F77.unk_0x11_7 && player->unk_0x8F77.unk_0x11_6)) &&
                topic == TOPIC_EV_APRILFOOL) {
                goto events;
            }
            if (Func309C6C(event::EVENT_ID_BEAN_DAY, time::GetCurrentDate())) {
                const SvPlayerOutfit* outfit = &player->playerAppearance.playerOutfit;
                const SvFgName* hat = outfit->GetHat();
                bool isMasked;
                {
                    SvFgName beans(static_cast<SvFgName::ID>(SvFgName::NAME_BEANS));
                    if (Func2FE704(outfit->GetHeldItem(), &beans)) {
                        isMasked = true;
                    } else {
                        SvFgName red(static_cast<SvFgName::ID>(SvFgName::NAME_RED_OGRE_MASK));
                        if (Func2FE704(hat, &red)) {
                            isMasked = true;
                        } else {
                            SvFgName blue(static_cast<SvFgName::ID>(SvFgName::NAME_BLUE_OGRE_MASK));
                            isMasked = Func2FE704(hat, &blue);
                        }
                    }
                }
                if (isMasked) {
                    goto events;
                }
            }
            if (m_pNpc != NULL) {
                SvNpc* svNpc = static_cast<AcNpcNml*>(m_pNpc)->m_pSvNpc;
                if (svNpc != NULL && Func11A7F6(svNpc, SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO))) {
                    const u32 count = player->playerFlags.unk_0xA_2;
                    Func643BE0(count + 32, "BO_Sp_Prologue");
                    if (count < PROLOGUE_COUNT_MAX) {
                        const u32 next = player->playerFlags.unk_0xA_2 + 1;
                        player->playerFlags.unk_0xA_2 = next > PROLOGUE_COUNT_MAX ? PROLOGUE_COUNT_MAX : next;
                    } else {
                        player->playerFlags.unk_0x5_2 = true;
                    }
                    return;
                }
            }
        }
    events:
        {
            nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
            time::Func308EF0(&date);
            if (date.month == 12) {
                if (date.day < 24) {
                    s32 chance;
                    if (date.day <= 10) {
                        chance = 20;
                    } else if (date.day <= 15) {
                        chance = 25;
                    } else if (date.day <= 22) {
                        chance = 30;
                    } else {
                        chance = 40;
                    }
                    if (static_cast<s32>(Func2FF638(100)) < chance) {
                        IFlowRecept::GetOwner()->RequestJump("NNPC_Ev_Xmas_Hint", static_cast<const char*>(NULL));
                        return;
                    }
                } else if (date.day == 24 && static_cast<s32>(Func2FF638(100)) < 60) {
                    IFlowRecept::GetOwner()->RequestJump("NNPC_Ev_Xmas", static_cast<const char*>(NULL));
                    return;
                }
            }
        }
        // the Fishing Tourney / the Bug-Off (for a villager the player knows)
        if (player != NULL && m_pNpc != NULL) {
            SvNpc* svNpc = static_cast<AcNpcNml*>(m_pNpc)->m_pSvNpc;
            if (svNpc != NULL) {
                const SvNpcHomeHistory* history = Func309D90(svNpc, &player->playerInfo);
                if (player->playerFlags.finishedFirstDay && history != NULL && history->unk_0xBC_7 &&
                    (!netgame::IsHost() || player->playerFlags.unk_0x5_2 ||
                     !Func11A7F6(svNpc, SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO)))) {
                    const u8 event = Func3189EC();
                    if (event == event::EVENT_ID_FISHING_TOURNEY) {
                        if (stage::GetCurrent() == stage::NAME_VILLAGE) {
                            const u8 talk = GetFishingTourneyTalk();
                            if (talk == 1) {
                                Func643BE0(-1, "BO_Ev_Sakanaturi");
                                return;
                            }
                            if (talk == 2) {
                                IFlowRecept::GetOwner()->RequestJump("NNPC_Ev_Sakanaturi", static_cast<const char*>(NULL));
                                return;
                            }
                        }
                    } else if (event == event::EVENT_ID_BUG_OFF) {
                        if (CanTalkBugOff() && stage::GetCurrent() == stage::NAME_VILLAGE) {
                            IFlowRecept::GetOwner()->RequestJump("NNPC_Ev_Mushitori", static_cast<const char*>(NULL));
                            return;
                        }
                    }
                }
            }
        }
        // the request of the villager (the topic of its record)
        {
            AcNpcNml* npc = static_cast<AcNpcNml*>(m_pNpc);
            if (Func761E98() && npc != NULL && npc->m_pRecord != NULL) {
                switch (npc->m_pRecord->unk_0x24) {
                case 0:
                    if (!netgame::IsMultiPlayer()) {
                        IFlowRecept::GetOwner()->RequestJump("NNPC_Q01_Req", static_cast<const char*>(NULL));
                        return;
                    }
                    break;
                case 2:
                    if (!netgame::IsMultiPlayer()) {
                        IFlowRecept::GetOwner()->RequestJump("NNPC_Q02_Req", static_cast<const char*>(NULL));
                        return;
                    }
                    break;
                case 3:
                    if (Func762990()) {
                        IFlowRecept::GetOwner()->RequestJump("NNPC_Q03_ReqA", static_cast<const char*>(NULL));
                        return;
                    }
                    break;
                case 4:
                    if (Func761758()) {
                        IFlowRecept::GetOwner()->RequestJump("NNPC_Q04_ReqA", static_cast<const char*>(NULL));
                        return;
                    }
                    break;
                case 5:
                    IFlowRecept::GetOwner()->RequestJump("NNPC_Q05_Req", static_cast<const char*>(NULL));
                    return;
                case 6: {
                    const u32 recordTopic = Func5BE63C(npc->m_VillagerIndex);
                    if (Func5BE604(recordTopic) != 5) {
                        break;
                    }
                    NpcNmlRecord* record = static_cast<AcNpcNml*>(m_pNpc)->m_pRecord;
                    if (record == NULL) {
                        break;
                    }
                    record->unk_0x24 = recordTopic;
                }
                    // fall through
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                    if (Func761D7C()) {
                        IFlowRecept::GetOwner()->RequestJump("NNPC_Q06_A_Req", static_cast<const char*>(NULL));
                        return;
                    }
                    break;
                case 14:
                case 15:
                    if (Func761C8C(npc->m_pRecord->unk_0x24 == 15)) {
                        IFlowRecept::GetOwner()->RequestJump("NNPC_Q08_Req", static_cast<const char*>(NULL));
                        return;
                    }
                    break;
                case 16:
                case 17: {
                    if (!Func762ACC(npc->m_pRecord->unk_0x24 == 17)) {
                        break;
                    }
                    SvPlayer* current = PlayerGetOwnSvPlayer();
                    AcNpcNml* self = static_cast<AcNpcNml*>(m_pNpc);
                    if (current == NULL || self == NULL) {
                        break;
                    }
                    SvPlayerUnk8DFA* data = &current->unk_0x8DFA;
                    if (data->Func309DC8() && data->unk_0x9 != 3) {
                        break;
                    }
                    if (current->filledWithFF.villagerIds[3] == self->m_Info.villager.id) {
                        break;
                    }
                    if (self->m_pSvNpc == NULL || self->m_pSvNpc->unk_0x250F != 0) {
                        break;
                    }
                    IFlowRecept::GetOwner()->RequestJump("NNPC_Q09_Req", static_cast<const char*>(NULL));
                    return;
                }
                case 18:
                    if (Func761A88()) {
                        IFlowRecept::GetOwner()->RequestJump("NNPC_Q10_Req", static_cast<const char*>(NULL));
                        return;
                    }
                    break;
                case 20:
                case 21:
                case 22:
                case 23:
                case 24:
                case 25:
                case 26:
                case 27:
                case 28:
                case 29:
                case 30:
                case 31:
                case 32:
                    if (Func5BD720(PlayerGetOwnSvPlayer())) {
                        IFlowRecept::GetOwner()->RequestJump("NNPC_Q12_Req", static_cast<const char*>(NULL));
                        return;
                    }
                    break;
                default:
                    break;
                }
            }
        }
        // the time of the Signature Sheet is over
        {
            SvPlayerUnk8E08* data = &PlayerGetOwnSvPlayer()->unk_0x8E08;
            if (data->Func309DC8() && data->unk_0x9 < 3 && Func758108(data, m_pNpc) && data->unk_0x9 == 2) {
                IFlowRecept::GetOwner()->RequestJump("NNPC_Q12_Timeover", static_cast<const char*>(NULL));
                return;
            }
        }
        // the free talk of the topic
        if (topic < TOPIC_NONE) {
            if (topic == TOPIC_FREE_F_EASTER) {
                IFlowRecept::GetOwner()->RequestJump("NNPC_FreeF_Easter", static_cast<const char*>(NULL));
                return;
            }
            if (topic == TOPIC_FREE_C_FURNITURE_PARTNER) {
                // the furniture of the villager whose house this is, with the code of its personality
                const s32 house = stage::GetNpcHouseIndex(stage::GetCurrent());
                const SvNpc* owner =
                    static_cast<const SvNpc*>(event::Func300928(GetGardenPlus()->data.npcData.villagers.npcs, house));
                if (owner == NULL) {
                    return;
                }
                sead::FixedSafeString<32> file;
                file.format("%s%s", g_NpcNmlFreeTalkFiles[topic], s_PartnerPersonalityCodes[Func2FE510(owner)]);
                Func643BE0(index, file.getCString());
            } else {
                Func643BE0(index, g_NpcNmlFreeTalkFiles[topic]);
            }
            m_Flags |= 2;
            return;
        }
        if (topic == TOPIC_EV_APRILFOOL_HINT) {
            IFlowRecept::GetOwner()->RequestJump("NNPC_Ev_Aprilfool_Hint", static_cast<const char*>(NULL));
        } else if (topic == TOPIC_EV_APRILFOOL) {
            IFlowRecept::GetOwner()->RequestJump("NNPC_Ev_Aprilfool", static_cast<const char*>(NULL));
        } else if (topic == TOPIC_EV_HARVEST_OUTSIDE) {
            IFlowRecept::GetOwner()->RequestJump("NNPC_Ev_Harvest_Outside", static_cast<const char*>(NULL));
        } else {
            Func643BE0(-1, "BO_FreeA_Always");
        }
        return;
    }
    case CHOICE_Q05_GIVE:
        IFlowRecept::GetOwner()->RequestJump("NNPC_Q05_Give", static_cast<const char*>(NULL));
        return;
    case CHOICE_Q02_GIVE:
        IFlowRecept::GetOwner()->RequestJump("NNPC_Q02_Give", static_cast<const char*>(NULL));
        return;
    case CHOICE_Q01_GIVE:
        IFlowRecept::GetOwner()->RequestJump("NNPC_Q01_Give", static_cast<const char*>(NULL));
        return;
    case CHOICE_Q06_GIVE: {
        // the villager of the record SvPlayer::unk_0x8D84: the second one gets the item, the first one gets the report
        if (m_pNpc == NULL) {
            break;
        }
        SvNpc* svNpc = static_cast<AcNpcNml*>(m_pNpc)->m_pSvNpc;
        if (svNpc == NULL) {
            break;
        }
        SvPlayerUnk8D84* data = Func51D0E8();
        SvNpcRef* first = data->GetMini(0);
        SvNpcRef* second = data->GetMini(1);
        if (IsSameNpc(*second, svNpc->npc)) {
            IFlowRecept::GetOwner()->RequestJump("NNPC_Q06_B_Give", static_cast<const char*>(NULL));
            g_NpcNmlTalkItem = SvFgName::s_Empty;
            SvPlayer* player = PlayerGetOwnSvPlayer();
            if (player == NULL) {
                return;
            }
            // no item while a letter is in the pockets
            for (u32 i = 0; i < SvPlayerInventory::SIZE; i++) {
                if (player->inventory.GetAppearance(i) == SvPlayerInventory::ITEM_APPEARANCE_MAIL) {
                    return;
                }
            }
            g_NpcNmlTalkItem = data->unk_0x6C;
            return;
        }
        if (IsSameNpc(*first, svNpc->npc)) {
            IFlowRecept::GetOwner()->RequestJump("NNPC_Q06_A_Report", static_cast<const char*>(NULL));
        }
        return;
    }
    case CHOICE_Q03_THANKS: {
        Func643BE0(-1, "BO_Q03_Thanks");
        if (m_pNpc == NULL) {
            return;
        }
        SvNpc* svNpc = static_cast<AcNpcNml*>(m_pNpc)->m_pSvNpc;
        if (svNpc == NULL) {
            return;
        }
        SvPlayer* player = SvGetCurrentPlayer();
        SvTimeCapsuleList* capsules = &GetGardenData()->GetNpcData()->villagers.unk_0x17448;
        const u32 slot = Func7577F4(capsules, svNpc, player);
        if (slot >= 8) {
            return;
        }
        Func5BBD70(capsules, slot)->unk_0x9 = 1;
        return;
    }
    case CHOICE_Q12_END: {
        SvPlayerUnk8E08* data = &PlayerGetOwnSvPlayer()->unk_0x8E08;
        if (data->Func309DC8() && data->unk_0x9 < 3 && Func758108(data, m_pNpc)) {
            IFlowRecept::GetOwner()->RequestJump("NNPC_Q12_End", static_cast<const char*>(NULL));
            return;
        }
        break;
    }
    case CHOICE_CONTINUE: {
        // the talk goes on about the request of the record Func30E90C finds first
        SvNpc* svNpc = m_pNpc != NULL ? static_cast<AcNpcNml*>(m_pNpc)->m_pSvNpc : NULL;
        if (svNpc != NULL) {
            SvNpcData* npcData = &GetGardenPlus()->data.npcData;
            Bits64 bits = npcData->villagers.Func30E90C(svNpc, 2, 1, 1, 0);
            if (bits.bytes[0] & 8) {
                // a time capsule only counts while it holds a letter
                SvTimeCapsuleList* capsules = &npcData->villagers.unk_0x17448;
                const u32 slot = Func7577F4(capsules, svNpc, PlayerGetOwnSvPlayer());
                if (slot >= 8 || !(Func31954C(capsules, slot))->Func318FB4()) {
                    bits.bytes[0] &= ~8;
                }
            }
            switch (Func11B58E(&bits)) {
            case 1: {
                SvPlayer* player = PlayerGetOwnSvPlayer();
                if (player == NULL) {
                    break;
                }
                SvPlayerUnk8D4C* data = &player->unk_0x8D4C;
                s32 number = -1;
                switch (data->unk_0xE) {
                case 0: {
                    number = 36;
                    SvFgName item(static_cast<SvFgName::ID>(data->unk_0xC));
                    SetItemWord(&item, 0);
                    break;
                }
                case 1: {
                    number = 37;
                    SvFgName item(static_cast<SvFgName::ID>(data->unk_0xC));
                    SetItemWord(&item, 0);
                    break;
                }
                case 2:
                    switch (data->unk_0xC) {
                    case 0:
                        number = 38;
                        break;
                    case 1:
                        number = 39;
                        break;
                    case 2:
                        number = 40;
                        break;
                    case 3:
                        number = 41;
                        break;
                    case 4:
                        number = 42;
                        break;
                    }
                    break;
                case 3: {
                    number = 43;
                    SvFgName item(static_cast<SvFgName::ID>(data->unk_0xC));
                    SetItemWord(&item, 0);
                    break;
                }
                case 4: {
                    number = 44;
                    SvFgName item(static_cast<SvFgName::ID>(data->unk_0xC));
                    SetItemWord(&item, 0);
                    break;
                }
                case 5:
                    if (data->unk_0xC == 0) {
                        number = 45;
                    } else if (data->unk_0xC == 1) {
                        number = 46;
                    }
                    break;
                }
                Func643BE0(number, "BO_Q01_Give");
                return;
            }
            case 2: {
                s32 number = 1;
                SvPlayer* player = SvGetCurrentPlayer();
                if (player != NULL) {
                    SvPlayerUnk8D5C* data = &player->unk_0x8D5C;
                    switch (data->unk_0xE) {
                    case 1:
                    case 2: {
                        SvFgName item(static_cast<SvFgName::ID>(data->unk_0xC));
                        SetItemWord(&item, 0);
                        number = 3;
                        break;
                    }
                    case 3:
                        number = 4;
                        break;
                    default:
                        number = Func2FF638(2) + 1;
                        break;
                    }
                }
                Func643BE0(number, "BO_Q02_Give");
                return;
            }
            case 3:
                Func643BE0(-1, "BO_Q03_Con");
                return;
            case 4: {
                SvPlayer* player = SvGetCurrentPlayer();
                s32 number = 1;
                s32 value = 0;
                if (player != NULL) {
                    SvPlayerUnk8DFA* data = &player->unk_0x8DFA;
                    if (Func7579F0(data)) {
                        data->unk_0x9 = 5;
                        number = 2;
                        value = -1;
                    } else {
                        switch (data->unk_0x9) {
                        case 6:
                            data->unk_0x9 = 10;
                            number = 3;
                            value = -1;
                            break;
                        case 7:
                        case 9:
                            number = 3;
                            data->unk_0x9 = 3;
                            value = -1;
                            break;
                        case 8:
                            number = 4;
                            data->unk_0x9 = 3;
                            break;
                        }
                    }
                    SetTownVillagerWord(data->unk_0xC, 1);
                }
                SvNpc* npc = m_pNpc != NULL ? static_cast<AcNpcNml*>(m_pNpc)->m_pSvNpc : NULL;
                npc->Func112FB0(value, static_cast<SvPlayer*>(NULL), 1);
                Func643BE0(number, "BO_Q04_Con");
                return;
            }
            case 5:
                IFlowRecept::GetOwner()->RequestJump("NNPC_Q05_Con", static_cast<const char*>(NULL));
                return;
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
                IFlowRecept::GetOwner()->RequestJump("NNPC_Q06_A_Con", static_cast<const char*>(NULL));
                return;
            case 14:
                IFlowRecept::GetOwner()->RequestJump("NNPC_Q08_Con", static_cast<const char*>(NULL));
                return;
            case 16:
                IFlowRecept::GetOwner()->RequestJump("NNPC_Q09_Con", static_cast<const char*>(NULL));
                return;
            default:
                break;
            }
        }
        // the Signature Sheet
        SvPlayerUnk8E08* data = &PlayerGetOwnSvPlayer()->unk_0x8E08;
        if (data->Func309DC8() && data->unk_0x9 < 3 && Func758108(data, m_pNpc)) {
            IFlowRecept::GetOwner()->RequestJump("NNPC_Q12_Con", static_cast<const char*>(NULL));
            return;
        }
        break;
    }
    case CHOICE_Q03_GIVE_AB: {
        if (m_pNpc == NULL) {
            break;
        }
        SvNpc* svNpc = static_cast<AcNpcNml*>(m_pNpc)->m_pSvNpc;
        if (svNpc == NULL) {
            break;
        }
        SvPlayer* player = PlayerGetOwnSvPlayer();
        SvTimeCapsuleList* capsules = &GetGardenPlus()->data.npcData.villagers.unk_0x17448;
        svqst::TimeCapsule* capsule = Func318ED4(capsules, &svNpc->npc, player);
        if (capsule == NULL) {
            break;
        }
        if (capsule->unk_0x9 == 4) {
            IFlowRecept::GetOwner()->RequestJump("NNPC_Q03_GiveB", static_cast<const char*>(NULL));
            Func6410CC(Func757774(capsules, capsule), -1);
        } else if (capsule->unk_0x9 == 5) {
            IFlowRecept::GetOwner()->RequestJump("NNPC_Q03_GiveA", static_cast<const char*>(NULL));
            Func6410CC(Func757774(capsules, capsule), -1);
        }
        return;
    }
    case CHOICE_Q03_GIVE_C:
        IFlowRecept::GetOwner()->RequestJump("NNPC_Q03_GiveC", static_cast<const char*>(NULL));
        return;
    case CHOICE_Q03_REQ_C:
        IFlowRecept::GetOwner()->RequestJump("NNPC_Q03_ReqC", static_cast<const char*>(NULL));
        return;
    case CHOICE_Q12_SIGN:
        IFlowRecept::GetOwner()->RequestJump("NNPC_Q12_Sign", static_cast<const char*>(NULL));
        return;
    case CHOICE_Q07_REQ:
        IFlowRecept::GetOwner()->RequestJump("NNPC_Q07_Req", static_cast<const char*>(NULL));
        return;
    case CHOICE_Q04_REQ_B:
        IFlowRecept::GetOwner()->RequestJump("NNPC_Q04_ReqB", static_cast<const char*>(NULL));
        return;
    case CHOICE_EV_CLUB_SIGN:
        IFlowRecept::GetOwner()->RequestJump("NNPC_Ev_Club_Sign", static_cast<const char*>(NULL));
        return;
    default:
        return;
    }
    Func643BE0(-1, "BO_FreeA_Always");
}

// 0x0064625C
void AcNpcNml::TalkRcpt::MessageAiSpot(script::TalkLabel* message)
{
    g_NpcNmlTalkValues.unk_0x3 = 0;
    SvNpc* npc = GetSvNpc();
    if (npc != NULL && npc->unk_0x250F == 22) {
        g_NpcNmlTalkValues.unk_0x3 = 1;
    }
    m_pTextCallback = SelectTextAiSpot;
}

// 0x006462B0
void AcNpcNml::TalkRcpt::MessageFlowQ05Req(script::TalkLabel* message)
{
    SvPlayer* player = SvGetCurrentPlayer();
    SvNpc* npc = GetSvNpc();
    if (player == NULL || npc == NULL) {
        return;
    }
    SvPlayerUnk8D6C* data = &player->unk_0x8D6C;
    if (data->Func309DC8() && data->unk_0x9 == 0) {
        return;
    }
    SvGardenPlus* plus = GetGardenPlus();
    data->Func5BE390(plus->data.npcData.villagers.Func118CB4(&npc->npc));
}

// 0x0064632C
void AcNpcNml::TalkRcpt::Func64632C(u8 value)
{
    const sead::FixedSafeString<32>* file = GetTalkMessageFile();
    if (file->getLength() <= PREFIX_LENGTH) {
        return;
    }
    // the handler by the end of the file name of the message (behind the code of the personality)
    Func func = s_AgainConnectTable.Find(file->getPart(PERSONALITY_CODE_LENGTH).getCString());
    if (func != NULL) {
        (this->*func)(value);
        return;
    }
    char buffer[8] = "NNPC_Ai";
    sead::BufferedSafeStringBase<char> flow(buffer, sizeof(buffer));
    const sead::FixedSafeString<32>* name = GetFlowName();
    if (name == NULL || name->compare(flow, sead::SafeStringBase<char>::MAX_LENGTH) != 0) {
        return;
    }
    if (GetTalkMessageFile()->include(sead::SafeStringBase<char>("_Connect"))) {
        return;
    }
    if (ITalkRecept::GetOwner() == NULL || ITalkRecept::GetOwner()->IsJumpEnd()) {
        AcNpc* npc = m_pNpc;
        if (npc != NULL && Func51D33C() != 0 &&
            GetGardenPlus()->data.npcData.villagers.Func119378() == static_cast<AcNpcNml*>(npc)->m_VillagerIndex) {
            Func643BE0(-1, "BO_Connect_G");
        } else {
            Func643BE0(-1, "BO_Connect");
        }
    }
    m_Func2C8 = &TalkRcpt::Func64632C;
}

// 0x0064660C
void AcNpcNml::TalkRcpt::Func64660C(u8 value)
{
    if (value != 1) {
        m_Func2C8 = &TalkRcpt::Func64660C;
        return;
    }
    SvNpcData* data = GetGardenData()->GetNpcData();
    SvPlayer* player = PlayerGetOwnSvPlayer();
    AcNpcNml* npc = static_cast<AcNpcNml*>(m_pNpc);
    if (player != NULL) {
        if (npc->m_pSvNpc != NULL) {
            SvNpcHomeHistory* history = Func30A1C4(npc->m_pSvNpc, &player->playerInfo);
            if (history != NULL) {
                history->unk_0xBC_1 = 1;
            }
            data->villagers.unk_0x19765 = npc->m_VillagerIndex;
        }
    }
    data->villagers.unk_0x19762 = -1;
    data->villagers.unk_0x19760 = 0;
}

// 0x006466D4
bool AcNpcNml::TalkRcpt::Func6466D4(u32* index, SvNpc* npc)
{
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL) {
        return false;
    }
    if (m_pNpc == NULL) {
        return false;
    }
    NpcNmlRecord* record = static_cast<AcNpcNml*>(m_pNpc)->m_pRecord;
    if (record == NULL) {
        return false;
    }
    SvPlayerUnk8D6C* data = &player->unk_0x8D6C;
    bool isData = data->Func309DC8() && data->unk_0x9 == 0;
    s8 itemIndex;
    u8 kind;
    if (isData) {
        itemIndex = static_cast<s8>(data->unk_0x16);
        kind = data->unk_0x15;
    } else {
        itemIndex = record->unk_0x4C;
        kind = record->unk_0x4D;
    }
    bool result = true;
    SvFgName item = npc->Func310880(itemIndex);
    switch (kind) {
    case 0:
        switch (Func11B350(npc, itemIndex)) {
        case 0:
            *index = 2;
            break;
        case 1:
            *index = 1;
            break;
        case 2:
            *index = 0;
            break;
        default:
            result = false;
            break;
        }
        break;
    case 1:
        *index = 3;
        break;
    case 2:
        *index = 4;
        item = npc->Func310880(npc->Func319CC8(itemIndex - 12));
        break;
    case 3:
        *index = 5;
        break;
    case 4:
        *index = 6;
        break;
    case 5:
        *index = 7;
        break;
    case 6:
        *index = 8;
        break;
    }
    if (!item.IsEmpty()) {
        SetItemWord(&item, 0);
    }
    return result;
}

// 0x0064687C
s32 AcNpcNml::TalkRcpt::BranchEvAprilfoolHint(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = script::IFlowRecept::RESULT_NONE;
    if (node.GetId() == 99 && node.GetParam() == 0) {
        *index = Func2FF638(5);
        result = script::IFlowRecept::RESULT_DONE;
    }
    return result;
}

// 0x006468C4
void AcNpcNml::TalkRcpt::Slot108EvXmas(const Event* event)
{
    if (event->kind != Event::KIND_PLAYER_PASS) {
        return;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return;
    }
    SvFgName item(*SvGetSelectedSantaBagItem(player->santaBagInv));
    SvNpcHomeHistory* history = GetHomeHistory();
    if (history != NULL) {
        Func11438C(history->unk_0x82, &item);
    }
    KeepItem(&item);
    item.Wrap();
    m_ItemCtrl.m_Item = item;
    m_ItemCtrl.m_Wrap = 0;
}

// 0x006469CC
void AcNpcNml::TalkRcpt::Slot108Q06AReq(const Event* event)
{
    if (event->kind != Event::KIND_NPC_PASS) {
        return;
    }
    SvPlayerUnk8D84* data = Func51D0E8();
    if (m_pNpc == NULL) {
        return;
    }
    data->Func5BE840(m_pNpc, m_Work.values[8] & 0xF);
    m_ItemCtrl.m_Item = data->unk_0x6C;
    m_ItemCtrl.m_Wrap = 2;
    SetPocketItemAndNotify(&data->unk_0x6C, 2);
}

// 0x00646A30
void AcNpcNml::TalkRcpt::Slot108Q07Req(const Event* event)
{
    SvPlayer* player = NULL;
    switch (event->kind) {
    case Event::KIND_NPC_PASS: {
        SvFgName item(static_cast<SvFgName::ID>(m_Work.reward.itemId));
        m_ItemCtrl.m_Item = item;
        m_ItemCtrl.m_Wrap = 0;
        Func64C9AC(&item, 0, true);
        GetGardenData()->GetNpcData()->villagers.unk_0x1764A.Func30C5E4();
        SvAddActivity(SV_ACTIVITY_VILLAGER_FAVOR, 1);
        AddBadgeValue(SV_BADGE_VALUE_VILLAGER_FAVOR, 1);
        break;
    }
    case Event::KIND_PLAYER_PASS:
        player = SvGetCurrentPlayer();
        if (player != NULL) {
            m_ItemCtrl.m_Item =
                *player->inventory.GetItem(Func757CD0(&GetGardenPlus()->data.npcData.villagers.unk_0x1764A));
            m_ItemCtrl.m_Wrap = 0;
        }
        break;
    case Event::KIND_NPC_PUT_AWAY: {
        player = SvGetCurrentPlayer();
        if (player != NULL) {
            Func2BFF98(&player->inventory, Func757CD0(&GetGardenPlus()->data.npcData.villagers.unk_0x1764A), &SvFgName::s_Empty,
                       0, 1);
        }
        u16 villagerId = 0xFFFF;
        SvNpc* npc = GetSvNpc();
        if (npc != NULL) {
            npc->Func112FB0(3, player, 1);
            villagerId = npc->npc.villagerId;
        }
        SvFgName gift = PickVillagerGift(5, GetHomeHistory(), villagerId);
        m_Work.reward.itemId = gift.GetFgNameId();
        SetItemWord(&gift, 0);
        GetCensus()->AddLostItemsGivenBack(1);
        break;
    }
    }
}

// 0x00646C20
void AcNpcNml::TalkRcpt::Slot108Q12End(const Event* event)
{
    switch (event->kind) {
    case Event::KIND_NPC_PASS: {
        SvFgName item(static_cast<SvFgName::ID>(m_Work.reward.itemId));
        m_ItemCtrl.m_Item = item;
        m_ItemCtrl.m_Wrap = 0;
        Func64C9AC(&item, 0, true);
        m_Work.reward.isGiven = true;
        break;
    }
    case Event::KIND_PLAYER_PASS: {
        SvFgName form(static_cast<SvFgName::ID>(SvFgName::NAME_PETITION_FORM));
        m_ItemCtrl.m_Item = form;
        m_ItemCtrl.m_Wrap = 0;
        // the petition forms leave the pockets
        SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
        for (u32 i = 0; i < SvPlayerInventory::SIZE; i++) {
            if (Func2FE704(inventory->GetItem(i), &form)) {
                Func2BFF98(inventory, i, &SvFgName::s_Empty, 0, 1);
            }
        }
        SvPlayer* player = PlayerGetOwnSvPlayer();
        SvNpc* npc = GetSvNpc();
        if (player == NULL && npc == NULL) {
            return;
        }
        const u16 villagerId = m_pNpc->m_Info.villager.id;
        SvPlayerUnk8E08* data = &player->unk_0x8E08;
        const s32 count = (Func7580A0(data) + 1) * Func758020(data);
        npc->Func112FB0((count + 1) / 2, NULL, 1);
        SvFgName gift = PickVillagerGift(7, GetHomeHistory(),
                                   static_cast<u16>(count) | villagerId << 16);
        m_Work.reward.itemId = gift.GetFgNameId();
        SetItemWord(&gift, 0);
        break;
    }
    }
}

// 0x00646DEC
void AcNpcNml::TalkRcpt::Slot108Q12Req(const Event* event)
{
    if (event->kind != Event::KIND_NPC_PASS) {
        return;
    }
    m_ItemCtrl.m_Item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_PETITION_FORM));
    m_ItemCtrl.m_Wrap = 0;
    SvFgName form(static_cast<SvFgName::ID>(SvFgName::NAME_PETITION_FORM));
    SetPocketItemAndNotify(&form, 0);
}

// 0x00646E60
void AcNpcNml::TalkRcpt::MessageApCSell(script::TalkLabel* message)
{
    m_Func2C0 = static_cast<BeginFunc>(&TalkRcpt::Func640918);
    m_Func2C8 = &TalkRcpt::Func64275C;
}

// 0x00646E8C
void AcNpcNml::TalkRcpt::MessageApCWant(script::TalkLabel* message)
{
    m_Func2C8 = &TalkRcpt::Func642800;
}

// 0x00646EA8
void AcNpcNml::TalkRcpt::MessageApDStay(script::TalkLabel* message)
{
    SvNpc* npc = GetSvNpc();
    if (npc != NULL) {
        const SvNpcHomeHistory* history = Func1198E8(npc, npc->Func11AF60());
        if (history != NULL && Func2FF70C(&GetGardenPlus()->data.players, &history->unk_0x0.playerData)) {
            SetPlayerWord(&history->unk_0x0, 0);
            return;
        }
    }
    m_pTextCallback = Func275FF8;
}

// 0x00646F24
void AcNpcNml::TalkRcpt::MessageRe7days(script::TalkLabel* message)
{
    if (PlayerGetOwnSvPlayer() != NULL && PlayerGetOwnSvPlayer()->playerFlags.hasBeeSting) {
        NpcNmlRecord* record = static_cast<AcNpcNml*>(m_pNpc)->m_pRecord;
        if (record != NULL) {
            record->bits1E |= 0x10;
        }
    }
    SvNpcHomeHistory* history = GetHomeHistory();
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (history == NULL || player == NULL) {
        return;
    }
    nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&history->unk_0xD6);
    g_NpcNmlTalkValues.unk_0x14 = time::Func2FD4D8(time::GetCurrentDate(), &date, true);
    g_NpcNmlTalkValues.unk_0x18 = player->unk_0x8F38;
    m_pTextCallback = SelectTextRe7days;
}

// 0x00646FEC
void AcNpcNml::TalkRcpt::MessageFlowQ04ReqA(script::TalkLabel* message)
{
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return;
    }
    player->unk_0x8DFA.Func5BC320();
    SetTownVillagerWord(player->unk_0x8DFA.unk_0xC, 1);
}

// 0x0064702C
void AcNpcNml::TalkRcpt::MessageFlowQ04ReqB(script::TalkLabel* message)
{
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return;
    }
    SetTownVillagerWord(player->unk_0x8DFA.villager, 0);
}

// 0x00647060
void AcNpcNml::TalkRcpt::MessageFlowQ06BGive(script::TalkLabel* message)
{
    g_NpcNmlTalkItem = Func51D0E8()->unk_0x6C;
    g_NpcNmlTalkValues.unk_0x0 = 0;
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL) {
        return;
    }
    SvPlayerInventory* inventory = &player->inventory;
    for (u32 i = 0; i < SvPlayerInventory::SIZE; i++) {
        SvFgName item(*inventory->GetItem(i));
        if (Func2FE704(&item, &g_NpcNmlTalkItem) &&
            inventory->GetAppearance(i) == SvPlayerInventory::ITEM_APPEARANCE_MAIL) {
            g_NpcNmlTalkValues.unk_0x0 = 1;
            return;
        }
    }
}

// 0x00647120
void AcNpcNml::TalkRcpt::MessageFreeCRoom(script::TalkLabel* message)
{
    // (the call was replaced by a nop: falls into Func647124)
    Func647124();
}

// 0x00647124
void AcNpcNml::TalkRcpt::Func647124()
{
    g_NpcNmlRoomValues.unk_0x0 = 3;
    g_NpcNmlRoomValues.unk_0x4 = -1;
    g_NpcNmlRoomValues.unk_0x8 = 0;
    AcNpcNml* npc = static_cast<AcNpcNml*>(m_pNpc);
    if (npc == NULL) {
        return;
    }
    if (Func31336C(stage::GetCurrent()) == npc->m_VillagerIndex) {
        // in the house of the villager: a visitor
        g_NpcNmlRoomValues.unk_0x0 = 1;
        SetTownVillagerWord(npc->m_VillagerIndex, 0);
        BsNpcMgr* mgr = BsNpcMgr::s_pInstance;
        if (mgr != NULL) {
            const s32 own = npc->m_VillagerIndex;
            for (s32 i = 0; i < VILLAGER_NUM; i++) {
                if (mgr->FindNpcByName(i, PROC_AC_NPC_IN) != NULL && i != own) {
                    g_NpcNmlRoomValues.unk_0x8 = 1;
                    SetTownVillagerWord(i, 1);
                    break;
                }
            }
        }
    } else if (stage::IsOwnHouseRoom(stage::GetCurrent())) {
        g_NpcNmlRoomValues.unk_0x0 = 0;
    } else {
        g_NpcNmlRoomValues.unk_0x0 = 2;
        SetTownVillagerWord(Func31336C(stage::GetCurrent()), 0);
        SetTownVillagerWord(npc->m_VillagerIndex, 1);
    }
    g_NpcNmlRoomValues.unk_0x4 = PlayerGetActorNum();
    m_pTextCallback = SelectTextRoom;
}

// 0x00647268
void AcNpcNml::TalkRcpt::Slot108Q01Give(const Event* event)
{
    switch (event->kind) {
    case Event::KIND_NPC_PASS: {
        SvFgName item(static_cast<SvFgName::ID>(static_cast<u16>(m_Work.q01.rewardId)));
        m_ItemCtrl.m_Item = item;
        m_ItemCtrl.m_Wrap = 0;
        break;
    }
    case Event::KIND_PLAYER_PASS: {
        SvFgName item(*GetSelectedItem());
        m_ItemCtrl.m_Item = item;
        m_ItemCtrl.m_Wrap = 0;
        SetItemWord(&item, 0);
        break;
    }
    case Event::KIND_NPC_PUT_AWAY: {
        SvPlayer* player = SvGetCurrentPlayer();
        SvNpc* npc = GetSvNpc();
        SvNpcHomeHistory* history = Func30A1C4(npc, &player->playerInfo);
        if (player == NULL || npc == NULL || history == NULL) {
            return;
        }
        SvPlayerUnk8D4C* data = &player->unk_0x8D4C;
        SvFgName item(*GetSelectedItem());
        SvFgName reward(SvFgName::s_Empty);
        s32 value;
        // the more the item is worth, the more friendship and the better the item back
        const s32 price = item.GetItemPrice();
        if (price >= 40000) {
            value = 5;
            reward = PickVillagerGift(0, history, npc->npc.villagerId);
        } else if (price >= 8000) {
            value = 3;
            reward = PickVillagerGift(1, history, 0);
        } else {
            value = 1;
            reward = PickVillagerGift(2, history, 0);
        }
        npc->Func112FB0(value, NULL, 1);
        Func113A28(npc, item, 1);
        m_Work.q01.rewardId = reward.GetFgNameId();
        SvAddActivity(SV_ACTIVITY_VILLAGER_FAVOR, 1);
        data->unk_0x9 = 1;
        ClearSelectedPocketItem();
        SvNpcHomeHistory* home = GetHomeHistory();
        if (home != NULL) {
            Func11438C(home->unk_0x82, &item);
        }
        Func64C9AC(&reward, 0, true);
        SetItemWord(&reward, 1);
        break;
    }
    default:
        break;
    }
}

// 0x006474F8
void AcNpcNml::TalkRcpt::Slot108Q02Give(const Event* event)
{
    switch (event->kind) {
    case Event::KIND_NPC_PASS: {
        SvFgName item(static_cast<SvFgName::ID>(m_Work.q02.rewardId));
        Func64C9AC(&item, 0, true);
        m_ItemCtrl.m_Item = item;
        m_ItemCtrl.m_Wrap = 0;
        break;
    }
    case Event::KIND_PLAYER_PASS:
    case Event::KIND_NPC_GIVE_BACK:
        m_ItemCtrl.m_Item = *GetSelectedItem();
        m_ItemCtrl.m_Wrap = 0;
        break;
    case Event::KIND_NPC_EAT:
        m_ItemCtrl.m_Item = *GetSelectedItem();
        m_ItemCtrl.m_Wrap = 0;
        ClearSelectedPocketItem();
        break;
    default:
        break;
    }
}

// 0x006475A8
void AcNpcNml::TalkRcpt::Slot108Q03Give(const Event* event)
{
    switch (event->kind) {
    case Event::KIND_PLAYER_PASS:
        m_ItemCtrl.m_Item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_TIME_CAPSULE));
        m_ItemCtrl.m_Wrap = 0;
        break;
    case Event::KIND_NPC_PASS: {
        SvFgName item(static_cast<SvFgName::ID>(m_Work.letter.rewardId));
        m_ItemCtrl.m_Item = item;
        m_ItemCtrl.m_Wrap = 0;
        Func64C9AC(&item, 0, m_Work.letter.unk_0x4 != 0);
        break;
    }
    default:
        break;
    }
}

// hands an item to the item control (inline; a temporary item lives until the wrap is set)
static inline void SetTalkItem(NpcTalkRecept::ItemCtrl& ctrl, const SvFgName& item, u8 wrap)
{
    ctrl.m_Item = item;
    ctrl.m_Wrap = wrap;
}

// 0x0064764C
void AcNpcNml::TalkRcpt::Slot108Q03ReqA(const Event* event)
{
    if (event->kind != Event::KIND_NPC_PASS) {
        return;
    }
    SvTimeCapsuleList* capsules = &GetGardenData()->GetNpcData()->villagers.unk_0x17448;
    SvPlayer* player = SvGetCurrentPlayer();
    svqst::TimeCapsule* capsule = Func5BBD14(capsules, player);
    if (capsule != NULL) {
        capsule->Func5BAD04(m_pNpc);
        capsule->Func5BA488(player);
    }
    SetTalkItem(m_ItemCtrl, SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_TIME_CAPSULE)), 0);
}

// 0x006476D4
void AcNpcNml::TalkRcpt::Slot108Q03ReqB(const Event* event)
{
    if (event->kind != Event::KIND_PLAYER_PASS) {
        return;
    }
    m_ItemCtrl.m_Item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_TIME_CAPSULE));
    m_ItemCtrl.m_Wrap = 0;
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL && m_Work.letter.letterIndex != 0xFF) {
        ClearMailboxLetter(player->letters, m_Work.letter.letterIndex);
    }
}

// 0x0064773C
void AcNpcNml::TalkRcpt::Slot108Q03ReqC(const Event* event)
{
    if (event->kind != Event::KIND_PLAYER_PASS) {
        return;
    }
    m_ItemCtrl.m_Item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_TIME_CAPSULE));
    m_ItemCtrl.m_Wrap = 0;
    // (the original compares the byte with -1, which is always true)
    const u8 letterIndex = m_Work.letter.letterIndex;
    if (static_cast<s32>(letterIndex) != -1) {
        ClearMailboxLetter(SvGetCurrentPlayer()->letters, letterIndex);
    }
    Func5BBD70(&GetGardenData()->GetNpcData()->villagers.unk_0x17448, m_Work.letter.index)->unk_0x9 = 9;
}

// 0x006477D0
void AcNpcNml::TalkRcpt::Slot108Q05Give(const Event* event)
{
    switch (event->kind) {
    case Event::KIND_NPC_PASS: {
        SvNpc* npc = GetSvNpc();
        SvPlayer* player = SvGetCurrentPlayer();
        if (npc == NULL || player == NULL) {
            return;
        }
        SvPlayerUnk8D6C* data = &player->unk_0x8D6C;
        s32 value = 1;
        if (data->unk_0x9 == 0) {
            data->unk_0x9 = 1;
        }
        SvFgName item(data->unk_0xC);
        if (item.IsUsual()) {
            const VillagerEntry* entry = FindVillagerEntry(npc->npc.villagerId);
            const u32 value6 = Func112FF6(entry);
            if (Func769828(&item) == value6 || Func7699C0(&item) == value6 ||
                Func769EA8(&item, Func112FFE(entry))) {
                value = 2;
            }
        }
        npc->Func112FB0(value, NULL, 1);
        SvNpcHomeHistory* home = GetHomeHistory();
        if (home != NULL) {
            Func11438C(home->unk_0x82, &item);
        }
        SvFgName reward(data->unk_0x10);
        m_ItemCtrl.m_Item = reward;
        m_ItemCtrl.m_Wrap = 0;
        ClearSelectedPocketItem();
        Func64C9AC(&reward, 0, m_Work.q05.unk_0x6 == 0);
        SvAddActivity(SV_ACTIVITY_VILLAGER_FAVOR, 1);
        AddBadgeValue(SV_BADGE_VALUE_VILLAGER_FAVOR, 1);
        break;
    }
    case Event::KIND_PLAYER_PASS: {
        SvFgName item(*GetSelectedItem());
        m_ItemCtrl.m_Item = item;
        m_ItemCtrl.m_Wrap = 0;
        SetItemWord(&item, 0);
        break;
    }
    case Event::KIND_NPC_PUT_AWAY: {
        SvPlayer* player = SvGetCurrentPlayer();
        SvNpc* npc = GetSvNpc();
        if (player == NULL || npc == NULL) {
            return;
        }
        SvPlayerUnk8D6C* data = &player->unk_0x8D6C;
        if (m_Work.q05.unk_0x7 == 0) {
            SvFgName item(data->unk_0xC);
            switch (data->unk_0x15) {
            case 6:
                Func113A28(npc, item, 1);
                break;
            case 0:
            case 1:
                if (!item.Func76BFD8()) {
                    Func113A28(npc, item, 1);
                    break;
                }
                // fall through
            default:
                if (netgame::IsMultiplePlayer()) {
                    data->Func5BE220(0);
                } else {
                    const s32 index = static_cast<s8>(data->unk_0x16);
                    SvFgName old = npc->Func310880(index);
                    if (!old.IsEmpty()) {
                        npc->Func11262C(&old);
                    }
                    npc->Func112D48(index, &item, 1);
                    npc->Func1138BC(index);
                }
                break;
            }
        }
        SvFgName reward(data->unk_0x10);
        SvFgName item(data->unk_0xC);
        if (reward.IsEmpty()) {
            const u32 id = (m_pNpc->m_Info.villager.id << 16) | item.GetFgNameId();
            reward = PickVillagerGift(13, Func30A1C4(npc, &player->playerInfo), id);
            data->unk_0x10 = reward;
            SetItemWord(&reward, 2);
        }
        break;
    }
    default:
        break;
    }
}

// 0x00647C08
void AcNpcNml::TalkRcpt::Slot108Q06BGive(const Event* event)
{
    switch (event->kind) {
    case Event::KIND_NPC_PUT_AWAY: {
        SvNpc* npc = GetSvNpc();
        if (npc != NULL) {
            Func113A28(npc, SvFgName(static_cast<SvFgName::ID>(m_Work.shirt.giftId)), 1);
        }
        break;
    }
    case Event::KIND_PLAYER_PASS: {
        SvPlayerUnk8D84* data = Func51D0E8();
        m_Work.shirt.unk_0x6 = 0;
        if (GetSelectedAppearance() != 2) {
            data->Func5BEC34(0);
            m_Work.shirt.unk_0x6 = 1;
        }
        const SvFgName* item = GetSelectedItem();
        const u8 appearance = GetSelectedAppearance();
        m_ItemCtrl.m_Item = *item;
        m_ItemCtrl.m_Wrap = appearance;
        m_Work.shirt.giftId = GetSelectedItem()->GetFgNameId();
        m_Item288 = *GetSelectedItem();
        ClearSelectedPocketItem();
        break;
    }
    case Event::KIND_NPC_GIVE_BACK: {
        if (event->IsHold()) {
            return;
        }
        SvPlayerUnk8D84* data = Func51D0E8();
        SvFgName item;
        item = data->unk_0x6C;
        Func64C9AC(&data->unk_0x6C, m_Work.shirt.unk_0x6 == 0 && m_Work.shirt.unk_0x7 == 0, false);
        break;
    }
    case Event::KIND_NPC_PASS:
    case Event::KIND_PLAYER_PUT_AWAY: {
        SvPlayerUnk8D84* data = Func51D0E8();
        SvFgName item;
        u32 b = 0;
        if (data->unk_0x75 & 4) {
            item = data->unk_0x6C;
            b = m_Work.shirt.unk_0x6 == 0 && m_Work.shirt.unk_0x7 == 0;
        } else {
            item = data->unk_0x70;
            SvNpc* npc = GetSvNpc();
            if (npc != NULL) {
                Func112728(npc, &item);
            }
        }
        m_ItemCtrl.m_Item = item;
        m_ItemCtrl.m_Wrap = 0;
        Func64C9AC(&item, b, false);
        break;
    }
    case Event::KIND_BUY: {
        SvFgName item(Func51D0E8()->unk_0x6C);
        m_ItemCtrl.m_Item = item;
        m_ItemCtrl.m_Wrap = 0;
        Func64C9AC(&item, m_Work.shirt.unk_0x6 == 0 && m_Work.shirt.unk_0x7 == 0, false);
        m_BellsDiff = -m_Work.shirt.price;
        m_BellsTiming = BELLS_TIMING_RECEIVE;
        break;
    }
    case Event::KIND_OPEN_PRESENT:
    case Event::KIND_OPEN_PRESENT_34:
        m_Work.shirt.unk_0x7 = 1;
        break;
    case Event::KIND_NPC_WEAR: {
        SwapShirt();
        SvPlayerUnk8D84* data = Func51D0E8();
        m_Work.shirt.unk_0x11 = 1;
        if (m_Work.shirt.step != 0) {
            data->unk_0x70 = data->unk_0x6C;
        } else {
            SvFgName old(static_cast<SvFgName::ID>(m_Work.shirt.itemId));
            if (Func76BBF0(&old)) {
                m_Work.shirt.unk_0x11 = 0;
            } else {
                data->unk_0x70 = old;
            }
        }
        SetItemWord(&data->unk_0x70, 1);
        break;
    }
    default:
        break;
    }
}

// 0x00647F80
void AcNpcNml::TalkRcpt::Slot108Q06BOpen(const Event* event)
{
    if (event->kind == Event::KIND_NPC_PASS) {
        SvFgName item(Func51D0E8()->unk_0x70);
        m_ItemCtrl.m_Item = item;
        m_ItemCtrl.m_Wrap = 0;
        Func64C9AC(&item, 0, true);
    } else {
        Slot108Q06BGive(event);
    }
}

// 0x00647FEC
void AcNpcNml::TalkRcpt::Slot108Q12Sign(const Event* event)
{
    if (event->kind == Event::KIND_PLAYER_PASS || event->kind == Event::KIND_NPC_GIVE_BACK) {
        m_ItemCtrl.m_Item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_PETITION_FORM));
        m_ItemCtrl.m_Wrap = 0;
    }
}

// 0x00648034 (name is ours; no caller in the binary)
void AcNpcNml::TalkRcpt::Func648034(const script::ChoiceItem* item, s32 cursor)
{
    if (ITalkRecept::GetOwner() == NULL || ITalkRecept::GetOwner()->GetChoice() == NULL) {
        return;
    }
    if (ITalkRecept::GetOwner()->GetChoice()->CallGetChosenItem()->GetData() != 0) {
        Func644AA0(item, cursor);
        return;
    }
    s32 number = 1;
    SvNpcHomeHistory* history = GetHomeHistory();
    if (history != NULL && history->unk_0xBC_7) {
        number = netgame::IsHost() ? 2 : 3;
    }
    switch (stage::GetCurrent()) {
    case stage::NAME_HOME_CENTER:
        Func643BE0(number, "BO_Sp_DIY");
        break;
    case stage::NAME_DOWNTOWN:
        Func643BE0(number, "BO_Sp_Downtown");
        break;
    case stage::NAME_CONVENIENCE_STORE:
        Func643BE0(number, "BO_Sp_Convenience");
        break;
    case stage::NAME_SUPERMARKET:
        Func643BE0(number, "BO_Sp_Supermarket");
        break;
    case stage::NAME_DEPARTMENT_STORE_1F: {
        SvNpc* npc = GetSvNpc();
        if (npc != NULL && npc->unk_0x250F == 22) {
            Func643BE0(number, "BO_Sp_Garden");
        } else {
            Func643BE0(number, "BO_Sp_Depart_1F");
        }
        break;
    }
    case stage::NAME_CLUB444_DJKK:
    case stage::NAME_CLUB444_LIVE: {
        SvClubLol* club = &GetGardenPlus()->data.townData.shops.clubLol;
        if (club == NULL || !club->IsSaturday()) {
            number += 3;
        }
        Func643BE0(number, "BO_Sp_Club");
        break;
    }
    case stage::NAME_TAILOR:
        Func643BE0(number, "BO_Sp_Tailor");
        break;
    case stage::NAME_MUSEUM_FISH_0:
    case stage::NAME_MUSEUM_FISH_1:
    case stage::NAME_MUSEUM_FISH_2:
        Func643BE0(number, "BO_Sp_Museum_Fish");
        break;
    case stage::NAME_MUSEUM_INSECT_0:
    case stage::NAME_MUSEUM_INSECT_1:
    case stage::NAME_MUSEUM_INSECT_2:
        Func643BE0(number, "BO_Sp_Museum_Insect");
        break;
    case stage::NAME_MUSEUM_FOSSIL_0:
    case stage::NAME_MUSEUM_FOSSIL_1:
    case stage::NAME_MUSEUM_FOSSIL_2:
        Func643BE0(number, "BO_Sp_Museum_Fossil");
        break;
    case stage::NAME_MUSEUM_PICTURE_0:
    case stage::NAME_MUSEUM_PICTURE_1:
        Func643BE0(number, "BO_Sp_Museum_Art");
        break;
    default:
        break;
    }
}

// 0x0064836C
void AcNpcNml::TalkRcpt::MessageApCTrade(script::TalkLabel* message)
{
    m_Func2C8 = &TalkRcpt::Func643A58;
}

// 0x00648388
void AcNpcNml::TalkRcpt::MessageRe30days(script::TalkLabel* message)
{
    if (PlayerGetOwnSvPlayer() != NULL && PlayerGetOwnSvPlayer()->playerFlags.hasBeeSting) {
        NpcNmlRecord* record = static_cast<AcNpcNml*>(m_pNpc)->m_pRecord;
        if (record != NULL) {
            record->bits1E |= 0x10;
        }
    }
    SvNpcHomeHistory* history = GetHomeHistory();
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (history == NULL || player == NULL) {
        return;
    }
    nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&history->unk_0xD6);
    g_NpcNmlTalkValues.unk_0x14 = time::Func2FD4D8(time::GetCurrentDate(), &date, true);
    g_NpcNmlTalkValues.unk_0x18 = player->unk_0x8F38;
    m_pTextCallback = SelectTextRe30days;
}

// 0x00648450
void AcNpcNml::TalkRcpt::MessageReFirstA(script::TalkLabel* message)
{
    MessageReNewyearPatrick(message);
    script::TalkSystem* owner = ITalkRecept::GetOwner();
    s32 first;
    s32 second;
    if (owner != NULL && Func63D804(&first, &second, 0)) {
        g_NpcNmlTalkValues.unk_0xC = owner->GetTextIndexByNumber(first);
        g_NpcNmlTalkValues.unk_0x10 = owner->GetTextIndexByNumber(second);
        m_pTextFilter = IsTextInRange;
    }
}

// 0x006484C8
void AcNpcNml::TalkRcpt::MessageReFirstB(script::TalkLabel* message)
{
    MessageReNewyearPatrick(message);
    script::TalkSystem* owner = ITalkRecept::GetOwner();
    s32 first;
    s32 second;
    if (owner != NULL && Func63D804(&first, &second, 0)) {
        g_NpcNmlTalkValues.unk_0xC = owner->GetTextIndexByNumber(first);
        g_NpcNmlTalkValues.unk_0x10 = owner->GetTextIndexByNumber(second);
        m_pTextFilter = IsTextInRange;
    }
    SvNpc* npc = GetSvNpc();
    if (npc != NULL) {
        SetTownWord(&npc->townId1, 0);
    }
}

// 0x00648574
void AcNpcNml::TalkRcpt::MessageReFirstC(script::TalkLabel* message)
{
    SvNpc* npc = GetSvNpc();
    SvPlayer* player = PlayerGetOwnSvPlayer();
    SvNpcHomeHistory* history = GetHomeHistory();
    if (npc == NULL || player == NULL || history == NULL) {
        return;
    }
    if (IsSameTown(player->playerInfo.townData, npc->npc.townData1)) {
        // the villager lived in the town of the player before
        MessageReNewyearPatrick(message);
        script::TalkSystem* owner = ITalkRecept::GetOwner();
        s32 first;
        s32 second;
        if (owner != NULL && Func63D804(&first, &second, 0)) {
            g_NpcNmlTalkValues.unk_0xC = owner->GetTextIndexByNumber(first);
            g_NpcNmlTalkValues.unk_0x10 = owner->GetTextIndexByNumber(second);
            m_pTextFilter = IsTextInRange;
        }
        SvNpc* svNpc = GetSvNpc();
        if (svNpc != NULL) {
            SetTownWord(&svNpc->townId1, 0);
        }
        return;
    }
    MessageReNewyearPatrick(message);
    script::TalkSystem* owner = ITalkRecept::GetOwner();
    if (owner == NULL) {
        return;
    }
    if (history->unk_0xB6_6) {
        s32 first;
        s32 second;
        if (Func63D804(&first, &second, 10)) {
            g_NpcNmlTalkValues.unk_0xC = owner->GetTextIndexByNumber(first);
            g_NpcNmlTalkValues.unk_0x10 = owner->GetTextIndexByNumber(second);
            m_pTextFilter = IsTextInRange;
        }
    } else {
        if (npc->Func11A1E0()) {
            g_NpcNmlTalkValues.unk_0xC = owner->GetTextIndexByNumber(20);
            g_NpcNmlTalkValues.unk_0x10 = owner->GetTextIndexByNumber(21);
        } else {
            g_NpcNmlTalkValues.unk_0xC = owner->GetTextIndexByNumber(22);
            g_NpcNmlTalkValues.unk_0x10 = owner->GetTextIndexByNumber(23);
        }
        m_pTextFilter = IsTextInRange;
    }
    SetTownWord(&npc->townId1, 0);
}

// 0x006487A8
void AcNpcNml::TalkRcpt::MessageReFirstD(script::TalkLabel* message)
{
    SvNpc* npc = GetSvNpc();
    if (npc == NULL) {
        return;
    }
    // the first record of a player the villager knows (bit 0x20)
    s32 found = -1;
    for (s32 i = 0; i < 16; i++) {
        const SvNpcHomeHistory* history = Func1198E8(npc, i);
        if (history != NULL && history->unk_0x0.IsValid() && history->unk_0xBC_5) {
            found = i;
            break;
        }
    }
    MessageReNewyearPatrick(message);
    SvNpc* svNpc = GetSvNpc();
    if (svNpc == NULL) {
        return;
    }
    // kind: 0..5 (the days since date2: 2 below 7, 3 below 14, 4 below 30, 5 else)
    s32 kind;
    SvNpcData* npcData = &GetGardenPlus()->data.npcData;
    if (IsSickVillager(npcData->villagers.npcs, svNpc) && npcData->villagers.sickness.daysLeft < 3) {
        kind = 0;
    } else if (svNpc->Func11A1E0()) {
        kind = 1;
    } else {
        const s32 days = Func758C90(&svNpc->date2, time::GetCurrentDate(), 1);
        if (days < 7) {
            kind = 2;
        } else if (days < 14) {
            kind = 3;
        } else if (days < 30) {
            kind = 4;
        } else {
            kind = 5;
        }
    }
    // state: 0 the record is the current player, 1/2 a player of this town / not, +2 the villager knows the
    // current player
    SvPlayer* player = PlayerGetOwnSvPlayer();
    s32 state;
    if (found != -1) {
        const SvNpcHomeHistory* history = Func1198E8(npc, found);
        SvPersonalId* me = &player->playerInfo;
        if (history->unk_0x0.IsSamePersonalId(me)) {
            state = 0;
        } else {
            state = Func2FF70C(&GetGardenPlus()->data.players, &history->unk_0x0.playerData) ? 1 : 2;
            if (player != NULL && Func309D90(npc, me) != NULL) {
                state += 2;
            }
            if (state == 1 || state == 3) {
                SetPlayerWord(&history->unk_0x0, 0);
            }
        }
    } else {
        state = 2;
        if (player != NULL && Func309D90(npc, &player->playerInfo) != NULL) {
            state = 4;
        }
    }
    const bool isKind3 = npc->unk_0x2508 == 3;
    s32 first;
    s32 second;
    if (npc->unk_0x2508 == 4) {
        if (state == 0) {
            switch (kind) {
            case 0:
                first = 70;
                break;
            case 1:
                first = 67;
                break;
            case 2:
                first = 68;
                break;
            default:
                first = 69;
                break;
            }
        } else if (state == 1 || state == 2) {
            switch (kind) {
            case 0:
                first = 74;
                break;
            case 1:
                first = 71;
                break;
            case 2:
                first = 72;
                break;
            default:
                first = 73;
                break;
            }
        } else {
            switch (kind) {
            case 0:
                first = 78;
                break;
            case 1:
                first = 75;
                break;
            case 2:
                first = 76;
                break;
            default:
                first = 77;
                break;
            }
        }
        second = first;
    } else {
        s32 offsetA;
        s32 offsetB;
        s32 extra = 1;
        if (state == 0 || state == 1) {
            switch (kind) {
            case 0:
                offsetA = 16;
                offsetB = 16;
                break;
            case 1:
                offsetA = 0;
                offsetB = 2;
                extra = 3;
                break;
            case 2:
                offsetA = 6;
                offsetB = 8;
                extra = 3;
                break;
            case 3:
                offsetA = 12;
                offsetB = 12;
                break;
            default:
                offsetA = 14;
                offsetB = 14;
                break;
            }
        } else {
            switch (kind) {
            case 0:
                offsetA = 8;
                break;
            case 1:
                offsetA = 0;
                break;
            case 2:
                offsetA = 2;
                break;
            case 3:
                offsetA = 4;
                break;
            default:
                offsetA = 6;
                break;
            }
            offsetB = offsetA;
        }
        first = s_ReFirstNumbers[state] + offsetA;
        second = s_ReFirstNumbers[state] + offsetB;
        if (!isKind3) {
            first += extra;
            second += extra;
        }
    }
    script::TalkSystem* owner = ITalkRecept::GetOwner();
    if (owner == NULL) {
        return;
    }
    g_NpcNmlTalkValues.unk_0xC = owner->GetTextIndexByNumber(first);
    g_NpcNmlTalkValues.unk_0x10 = owner->GetTextIndexByNumber(second);
    m_pTextFilter = IsTextInRange;
    if (!isKind3) {
        SetTownWord(&npc->townId1, 0);
    }
}

// 0x00648C00
void AcNpcNml::TalkRcpt::MessageReFirstE(script::TalkLabel* message)
{
    SvNpc* npc = GetSvNpc();
    if (npc == NULL) {
        return;
    }
    MessageReNewyearPatrick(message);
    s32 number;
    if (IsSickVillager(GetGardenPlus()->data.npcData.villagers.npcs, npc)) {
        number = 6;
    } else {
        const bool flag = npc->status.unk_0x1_7;
        if (npc->Func11A1E0()) {
            number = flag ? 1 : 3;
        } else if (npc->status.unk_0x1_3 >= 7) {
            number = 5;
        } else {
            number = flag ? 2 : 4;
        }
    }
    script::TalkSystem* owner = ITalkRecept::GetOwner();
    if (owner == NULL) {
        return;
    }
    g_NpcNmlTalkValues.unk_0xC = owner->GetTextIndexByNumber(number);
    g_NpcNmlTalkValues.unk_0x10 = owner->GetTextIndexByNumber(number);
    m_pTextFilter = IsTextInRange;
}

// 0x00648CF4
void AcNpcNml::TalkRcpt::MessageReFirstV(script::TalkLabel* message)
{
    MessageReNewyearPatrick(message);
    SvNpc* npc = GetSvNpc();
    script::TalkSystem* owner = ITalkRecept::GetOwner();
    if (npc == NULL || owner == NULL) {
        return;
    }
    if (npc->Func11A1E0()) {
        g_NpcNmlTalkValues.unk_0xC = owner->GetTextIndexByNumber(1);
        g_NpcNmlTalkValues.unk_0x10 = owner->GetTextIndexByNumber(3);
    } else {
        g_NpcNmlTalkValues.unk_0xC = owner->GetTextIndexByNumber(4);
        g_NpcNmlTalkValues.unk_0x10 = owner->GetTextIndexByNumber(6);
    }
    m_pTextFilter = IsTextInRange;
}

// 0x00648D98
void AcNpcNml::TalkRcpt::MessageSpMuseum(script::TalkLabel* message)
{
    SvNpc* npc = GetSvNpc();
    SvNpcHomeHistory* history = GetHomeHistory();
    if (npc != NULL && history != NULL && history->unk_0xBC_7) {
        // 1: the record is about the town of the villager, 2: another town
        g_NpcNmlTalkValues.unk_0x2 = IsSameTown(npc->npc.townData1, history->unk_0x0.townData) ? 1 : 2;
    } else {
        g_NpcNmlTalkValues.unk_0x2 = 0;
    }
    m_pTextCallback = SelectTextSpMuseum;
}

// 0x00648E3C
void AcNpcNml::TalkRcpt::MessageFlowEvPcbday(script::TalkLabel* message)
{
    SvPlayer* player = PlayerGetOwnSvPlayer();
    script::TalkSystem* owner = ITalkRecept::GetOwner();
    if (player == NULL || owner == NULL) {
        return;
    }
    script::TalkPhrase* phrase = owner->m_pPhrase;
    if (phrase == NULL) {
        return;
    }
    // the birthday of the player
    phrase->SetMonth(player->birthMonth, 0);
    phrase->SetDay(player->birthDay, 0);
}

// 0x00648EA0
void AcNpcNml::TalkRcpt::FlowEndReq()
{
    NpcNmlRecord* record = static_cast<AcNpcNml*>(m_pNpc)->m_pRecord;
    if (record != NULL) {
        record->ClearTopic();
    }
}

// 0x00648EBC
void AcNpcNml::TalkRcpt::FlowEndQ06ATimeover()
{
    Func51D0E8()->Func5BEBCC();
}

// 0x00648ECC
bool AcNpcNml::TalkRcpt::Func648ECC(FreeTopicWeights* weights, s32* index)
{
    *weights = netgame::IsMultiplePlayer() ? s_FreeTopicWeightsNet : s_FreeTopicWeights;
    SvNpc* npc = GetSvNpc();
    if (npc == NULL) {
        return false;
    }
    SvNpcHomeHistory* history = GetHomeHistory();
    if (history == NULL || history->date4.IsSvDateToday(1) || !Func762C64(index, npc, history)) {
        weights->value[2] = 0;
    }
    // the ordinances: only when one is active (or none is chosen for the next day) and the player knows them
    SvPlayer* player = Func302030(&GetGardenPlus()->data.players, 0);
    const SvTownFlags& flags = GetGardenPlus()->data.townData.townFlags;
    bool isNone;
    if (flags.earlyBirdOrdinance || flags.nightOwlOrdinance || flags.bellBoomOrdinance || flags.beautifulOrdinance) {
        isNone = false;
    } else {
        isNone = GetGardenPlus()->data.townData.townFlags.nextOrdinance != SvTownFlags::ORDINANCE_NONE;
    }
    if (isNone || player == NULL || !player->playerFlags.ordinanceExplained) {
        weights->value[6] = 0;
    }
    // the file of the talk is about one topic already
    const sead::SafeStringBase<char>* file = &Func51D36C(Func2FE510(npc))->name;
    if (file->include("_FreeA_")) {
        if (file->include("_Friend")) {
            weights->value[3] = 0;
        } else if (file->include("_Memory")) {
            weights->value[5] = 0;
        } else if (file->include("_Regulation")) {
            weights->value[6] = 0;
        } else if (file->include("_RumorN")) {
            weights->value[8] = 0;
        } else if (file->include("_Rumor")) {
            weights->value[7] = 0;
        }
    }
    return true;
}

// 0x00649158
void AcNpcNml::TalkRcpt::Slot108Q06BCloth(const Event* event)
{
    if (event->kind == Event::KIND_NPC_WEAR) {
        SwapShirt();
    }
}

// 0x0064916C
void AcNpcNml::TalkRcpt::Slot108Q11After(const Event* event)
{
    if (event->kind != Event::KIND_NPC_PASS) {
        return;
    }
    SvFgName item(static_cast<SvFgName::ID>(m_Work.reward.itemId));
    m_ItemCtrl.m_Item = item;
    m_ItemCtrl.m_Wrap = 0;
    Func64C9AC(&item, 0, true);
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player != NULL) {
        SvNpcData* npcData = GetGardenData()->GetNpcData();
        npcData->villagers.sickness.SetRewarded(&player->playerInfo);
    }
}

// 0x006491F4
void AcNpcNml::TalkRcpt::MessageApALetter(script::TalkLabel* message)
{
    SvNpc* npc = GetSvNpc();
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (npc != NULL && player != NULL) {
        m_pMail = npc->Func113840(player);
    }
}

// 0x00649230
void AcNpcNml::TalkRcpt::MessageApDMoving(script::TalkLabel* message)
{
    const nn::fnd::DateTimeParameters* today = time::GetCurrentDate();
    nn::fnd::DateTimeParameters date = *today;
    SvNpcData* data = GetGardenData()->GetNpcData();
    data->villagers.Func10EEE8();
    const s32 days = static_cast<s8>(data->villagers.unk_0x19761);
    time::Func30A5AC(&date, days, 0, 0, 0);
    script::TalkSystem* owner = ITalkRecept::GetOwner();
    if (owner != NULL && days >= 0) {
        if (today->month == date.month) {
            g_NpcNmlTalkValues.unk_0xC = owner->GetTextIndexByNumber(1);
            g_NpcNmlTalkValues.unk_0x10 = owner->GetTextIndexByNumber(5);
        } else {
            g_NpcNmlTalkValues.unk_0xC = owner->GetTextIndexByNumber(6);
            g_NpcNmlTalkValues.unk_0x10 = owner->GetTextIndexByNumber(10);
        }
        script::TalkPhrase* phrase = owner->m_pPhrase;
        if (phrase != NULL) {
            // the date of the move
            phrase->SetMonth(date.month, 0);
            phrase->SetDay(date.day, 0);
        }
    } else {
        g_NpcNmlTalkValues.unk_0x10 = 0;
        g_NpcNmlTalkValues.unk_0xC = 0;
    }
    m_pTextFilter = IsTextInRange;
    m_Func2C8 = &TalkRcpt::Func64660C;
    SvNpcHomeHistory* history = GetHomeHistory();
    if (history != NULL) {
        history->unk_0xBC_2 = 1;
    }
    SvNpc* npc = GetSvNpc();
    if (npc != NULL) {
        npc->status.unk_0x2_0 = npc->Func30AA74() == 0 ? 1 : 2;
    }
}

// 0x006493D8
void AcNpcNml::TalkRcpt::MessageReBeeface(script::TalkLabel* message)
{
    m_Func2C8 = &TalkRcpt::Func643E24;
}

// 0x006493F4
void AcNpcNml::TalkRcpt::MessageReSitting(script::TalkLabel* message)
{
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player != NULL && player->playerFlags.hasBeeSting) {
        NpcNmlRecord* record = static_cast<AcNpcNml*>(m_pNpc)->m_pRecord;
        if (record != NULL) {
            record->bits1E |= 0x10;
        }
    }
    g_NpcNmlTalkValues.unk_0x24 = 0;
    m_pTextCallback = SelectTextReSitting;
    AcNpc* npc = m_pNpc;
    if (npc == NULL || static_cast<AcNpcNml*>(npc)->vf_0x194()) {
        return;
    }
    g_NpcNmlTalkValues.unk_0x24 = 1;
    BsNpcMgr* mgr = BsNpcMgr::s_pInstance;
    if (mgr == NULL) {
        return;
    }
    // is another NPC on the unit next to this one (left if that unit has one of the attributes, else right)
    BsNpcMgr::NpcPosGetCB positions(npc);
    mgr->ForeachImpl(positions);
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, npc->m_Position);
    s32 target = x + 1;
    if (FdInfo::IsAttribute02_03_04_A2_A5_F8(x - 1, z, FIELD_NAME_CURRENT)) {
        target = x - 1;
    }
    const s32 num = positions.m_Num;
    for (s32 i = 0; i < num; i++) {
        const nn::math::VEC3 position = positions.GetPosition(i);
        s32 npcX;
        s32 npcZ;
        FdInfo::ToUnit(npcX, npcZ, position);
        if (npcX == target && npcZ == z) {
            g_NpcNmlTalkValues.unk_0x24 = 2;
            return;
        }
    }
}

// 0x006495B0
void AcNpcNml::TalkRcpt::MessageReMovein(script::TalkLabel* message)
{
    // a bad feeling of the villager ends
    NpcNmlRecord* record = static_cast<AcNpcNml*>(m_pNpc)->m_pRecord;
    if (record != NULL && record->feeling.GetKind() >= NpcFeeling::KIND_ANGRY) {
        record->feeling.Set(NpcFeeling::KIND_NORMAL, 0, 0);
    }
}

// 0x006495F4
void AcNpcNml::TalkRcpt::Slot108Q06BThanks(const Event* event)
{
    if (event->kind != Event::KIND_NPC_PASS) {
        return;
    }
    SvFgName item(Func51D0E8()->unk_0x70);
    m_ItemCtrl.m_Item = item;
    m_ItemCtrl.m_Wrap = 0;
    Func64C9AC(&item, 0, m_Work.shirt.unk_0x11 != 0);
}

// 0x00649658
void AcNpcNml::TalkRcpt::MessageApCPresent(script::TalkLabel* message)
{
    m_Func2C8 = &TalkRcpt::Func6447C0;
}

// 0x00649674
void AcNpcNml::TalkRcpt::MessageApDFortune(script::TalkLabel* message)
{
    script::TalkSystem* owner = ITalkRecept::GetOwner();
    if (owner == NULL) {
        g_NpcNmlTalkValues.unk_0x10 = 0;
        g_NpcNmlTalkValues.unk_0xC = 0;
    } else if (netgame::GetNetgameType() != 3 && PlayerGetOwnSvPlayer() != NULL) {
        switch (g_Unk954F88) {
        case 4:
            g_NpcNmlTalkValues.unk_0xC = owner->GetTextIndexByNumber(1);
            g_NpcNmlTalkValues.unk_0x10 = owner->GetTextIndexByNumber(3);
            break;
        case 2:
            g_NpcNmlTalkValues.unk_0xC = owner->GetTextIndexByNumber(4);
            g_NpcNmlTalkValues.unk_0x10 = owner->GetTextIndexByNumber(6);
            break;
        case 6: {
            g_NpcNmlTalkValues.unk_0xC = owner->GetTextIndexByNumber(7);
            g_NpcNmlTalkValues.unk_0x10 = owner->GetTextIndexByNumber(9);
            // a gift from the items of the villager, else a random one
            SvFgNameSet items;
            SvNpc* npc = GetSvNpc();
            bool isNo36 = false;
            bool isNo39 = false;
            bool isNoFunc30B658 = false;
            bool isAdded = false;
            if (npc != NULL) {
                const s32 num = Func119928(npc);
                SvPlayer* player = PlayerGetOwnSvPlayer();
                if (player != NULL) {
                    const SvPlayerUnk8D4C* data = Func76EC30(player, npc);
                    if (data != NULL && data->unk_0x9 == 0) {
                        if (data->unk_0xE < 3) {
                            isNo36 = true;
                        } else {
                            isNo39 = true;
                        }
                    } else {
                        const SvPlayerUnk8D6C* data2 = Func76ED18(player, npc);
                        if (data2 != NULL && data2->unk_0x9 == 0) {
                            isNoFunc30B658 = true;
                        }
                    }
                }
                if (num != 0) {
                    SvNpcHomeHistory* history = GetHomeHistory();
                    if (history != NULL) {
                        for (s32 i = 0; i < num; i++) {
                            const SvFgName* item = npc->Func113D14(i);
                            if (item == NULL || item->IsEmpty()) {
                                continue;
                            }
                            if (Func11B480(history->unk_0x62, item) || Func11B480(history->unk_0x82, item)) {
                                continue;
                            }
                            const item::Kind kind = item->GetKind();
                            if (isNo36 && kind == 36) {
                                continue;
                            }
                            if (isNo39 && kind == 39) {
                                continue;
                            }
                            if (isNoFunc30B658 && item->Func30B658()) {
                                continue;
                            }
                            isAdded = true;
                            items.Func302F80(item);
                        }
                    } else {
                        for (s32 i = 0; i < num; i++) {
                            const SvFgName* item = npc->Func113D14(i);
                            if (item == NULL || item->IsEmpty()) {
                                continue;
                            }
                            const item::Kind kind = item->GetKind();
                            if (isNo36 && kind == 36) {
                                continue;
                            }
                            if (isNo39 && kind == 39) {
                                continue;
                            }
                            if (isNoFunc30B658 && item->Func30B658()) {
                                continue;
                            }
                            isAdded = true;
                            items.Func302F80(item);
                        }
                    }
                }
            }
            if (!isAdded) {
                if (!isNoFunc30B658) {
                    items.AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_BY_SHARE, true, false);
                }
                items.AddOfKind(item::KIND_CARPET, SvFgNameSet::PICK_BY_SHARE, true, false);
                items.AddOfKind(item::KIND_DUMMY_WALL, SvFgNameSet::PICK_BY_SHARE, true, false);
                items.AddOfKind(item::KIND_TOPS, item::GROUP_CLOTHES, true, false);
                if (!RemoveHistoryItems(&items, GetHomeHistory())) {
                    items.AddOfKind(item::KIND_CARPET, SvFgNameSet::PICK_BY_SHARE, true, false);
                    items.AddOfKind(item::KIND_DUMMY_WALL, SvFgNameSet::PICK_BY_SHARE, true, false);
                    items.AddOfKind(item::KIND_TOPS, item::GROUP_CLOTHES, true, false);
                }
            }
            SvFgName gift = items.PickFgName();
            m_ItemCtrl.m_Item = gift;
            m_ItemCtrl.m_Wrap = 0;
            Func64C9AC(&gift, 0, true);
            SetItemWord(&gift, 0);
            break;
        }
        }
    }
    m_pTextFilter = IsTextInRange;
    SvPlayer* current = SvGetCurrentPlayer();
    if (current != NULL) {
        current->unk_0x8F77.unk_0x11_0 = 1;
    }
}

// 0x00649B24
void AcNpcNml::TalkRcpt::MessageDreamField(script::TalkLabel* message)
{
    g_NpcNmlTalkValues.villagerId = 0xFFFF;
    if (m_pNpc != NULL) {
        g_NpcNmlTalkValues.villagerId = m_pNpc->m_Info.villager.id;
    }
    SvPlayerData* players = &GetGardenPlus()->data.players;
    SvPlayer* player = players->FindFirstNamedPlayer();
    if (player != NULL) {
        SetPlayerWord(&player->playerInfo, 0);
        SetImpressionWord(player, 0);
    }
    player = Func302030(players, g_NpcNmlTalkValues.unk_0x4);
    if (player != NULL) {
        SetPlayerWord(&player->playerInfo, 1);
        SetImpressionWord(player, 1);
    }
    m_pTextCallback = SelectTextDreamField;
}

// 0x00649BE8
void AcNpcNml::TalkRcpt::MessageReBirthday(script::TalkLabel* message)
{
    MessageReNewyearPatrick(message);
    SvNpcHomeHistory* history = GetHomeHistory();
    if (history != NULL) {
        history->unk_0xBB_2 = 1;
    }
}

// 0x00649C18
void AcNpcNml::TalkRcpt::MessageFlowEvNpcbdayG(script::TalkLabel* message)
{
    script::TalkSystem* owner = ITalkRecept::GetOwner();
    if (owner == NULL) {
        return;
    }
    script::TalkPhrase* phrase = owner->m_pPhrase;
    if (phrase == NULL) {
        return;
    }
    // the birthday of the villager whose house this is
    const s32 house = stage::GetNpcHouseIndex(stage::GetCurrent());
    SvNpc* npc = static_cast<SvNpc*>(
        event::Func300928(&GetGardenPlus()->data.npcData.villagers.npcs, stage::GetNpcHouseIndex(stage::GetCurrent())));
    if (npc != NULL) {
        const VillagerEntry* entry = FindVillagerEntry(npc->npc.villagerId);
        if (entry != NULL) {
            phrase->SetMonth(entry->birthMonth >> 4, 0);
            phrase->SetDay(entry->birthDay, 0);
        }
    }
    SetTownVillagerWord(house, 0);
}

// 0x00649CD8
void AcNpcNml::TalkRcpt::MessageFlowEvNpcbdayH(script::TalkLabel* message)
{
    script::TalkSystem* owner = ITalkRecept::GetOwner();
    if (owner == NULL) {
        return;
    }
    script::TalkPhrase* phrase = owner->m_pPhrase;
    if (phrase == NULL) {
        return;
    }
    // the birthday of this villager
    SvNpc* npc = GetSvNpc();
    if (npc != NULL) {
        const VillagerEntry* entry = FindVillagerEntry(npc->npc.villagerId);
        if (entry != NULL) {
            phrase->SetMonth(entry->birthMonth >> 4, 0);
            phrase->SetDay(entry->birthDay, 0);
        }
    }
    // the villager whose house this is
    const s32 house = stage::GetNpcHouseIndex(stage::GetCurrent());
    for (s32 i = 0; i < 10; i++) {
        void* entry = Func2FE4A0(i);
        if (entry != NULL && Func309A70(entry) == house) {
            SetTownVillagerWord(i, 0);
            return;
        }
    }
}

// 0x00649DCC
void AcNpcNml::TalkRcpt::Func649DCC(const char* file)
{
    sead::FixedSafeString<32> name;
    name.format("%s", file);
    OnStartMessage(&name);
    SetFile(name.getCString());
}

// 0x00649E30
void AcNpcNml::TalkRcpt::Func649E30(u32 index)
{
    switch (index) {
    case 13:
        m_Work.item.state = 0;
        m_Flags |= 0x80;
        break;
    case 14:
        m_Work.item.state = 1;
        m_Flags |= 0x80;
        break;
    case 15: {
        // a random item that is neither the tops of the player, the item nor the shirt of the villager
        SvFgNameSet items;
        items.Func302978(6);
        items.Func302A90(10);
        items.KeepClothesSex(item::CLOTHES_SEX_ANY);
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player != NULL && !player->playerAppearance.playerOutfit.GetTopWear()->IsEmpty()) {
            items.RemoveFgName(player->playerAppearance.playerOutfit.GetTopWear());
        }
        SvNpc* npc = GetSvNpc();
        if (npc != NULL) {
            {
                SvFgName item(static_cast<SvFgName::ID>(m_Work.item.itemId));
                items.RemoveFgName(&item);
            }
            SvFgName shirt(npc->shirt);
            items.RemoveFgName(&shirt);
        }
        SvFgName gift = items.PickFgName();
        m_ItemCtrl.m_Item = gift;
        m_ItemCtrl.m_Wrap = 0;
        Func64C9AC(&gift, 0, false);
        SetItemWord(&gift, 0);
        break;
    }
    case 16: {
        SvFgName item(static_cast<SvFgName::ID>(m_Work.item.newItemId));
        m_ItemCtrl.m_Item = item;
        m_ItemCtrl.m_Wrap = 0;
        Func64C9AC(&item, 0, false);
        SetItemWord(&item, 0);
        break;
    }
    }
}

// (inline; ARMCC left an unused copy behind Func649E30) the villager keeps the item when Func113A28 gives 2
// 0x0064A018
inline void AcNpcNml::TalkRcpt::KeepItem(const SvFgName* item)
{
    if (item->IsEmpty()) {
        return;
    }
    AcNpcNml* npc = static_cast<AcNpcNml*>(m_pNpc);
    if (npc == NULL) {
        return;
    }
    SvNpc* svNpc = npc->m_pSvNpc;
    if (svNpc == NULL) {
        return;
    }
    const bool isKept = Func113A28(svNpc, *item, 1) == 2;
    if (isKept) {
        npc->m_Item1020 = *item;
    }
}

// 0x0064A0A0
bool AcNpcNml::TalkRcpt::Func64A0A0(s32* index)
{
    // the view box around the villager (the second constructor runs on the default one)
    NpcViewBox box;
    new (&box) NpcViewBox(static_cast<const nn::math::VEC3*>(&g_Unknown986380),
                          static_cast<const nn::math::VEC3*>(&g_Unknown98638C));
    AddressBook* list = GetAddressBook(ADDRESS_BOOK_VILLAGE);
    // the public works project that is being built
    NextPwpAccessor* project = NextPwpAccessor::Get();
    u32 building = STRUCTURE_EMPTY_SPACE;
    if (project->IsInProgress()) {
        building = project->GetStrcId();
    }
    s32 count = 0;
    const s32 num = list->GetNum();
    const u32 personality = GetPersonality();
    u32 structure = STRUCTURE_EMPTY_SPACE;
    for (s32 i = 0; i < num; i++) {
        const AddressBook::Entry entry = list->Get(i);
        const u32 kind = entry.structure;
        if (kind == building && project->GetUnitX() == entry.unitX && project->GetUnitZ() == entry.unitZ) {
            continue;
        }
        // the camper's tent, the bridges and the public works projects
        if (kind != STRUCTURE_CAMPERS_TENT && kind - STRUCTURE_BRIDGE_FIRST >= STRUCTURE_EMPTY_SPACE - STRUCTURE_BRIDGE_FIRST) {
            continue;
        }
        nn::math::VEC3 position;
        FdInfo::ToCenterWorldWithUnitHeight(&position, entry.unitX, entry.unitZ);
        if (box.IsOutside(&position)) {
            continue;
        }
        const s32 topic = Func5CAEBC(personality, kind);
        if (topic == -1) {
            continue;
        }
        // not the topic of the last talk
        const NpcNmlTalkFile* file = Func51D36C(personality);
        if (file->name.include("FreeB_Obj") && file->index == topic - 1) {
            continue;
        }
        // (one of them at random)
        count++;
        if (Func2FF638(count) == 0) {
            structure = kind;
            *index = topic;
        }
    }
    if (count == 0) {
        return false;
    }
    SetStructureWord(structure, 0);
    return true;
}

// 0x0064A2A8
void AcNpcNml::TalkRcpt::Slot108EvCarnival(const Event* event)
{
    switch (event->kind) {
    case Event::KIND_NPC_PASS: {
        // the villager gives a feather
        SvFgName item(static_cast<SvFgName::ID>(m_Work.carnival.itemId));
        SetPocketItemAndNotify(&item, 0);
        m_ItemCtrl.m_Item = item;
        m_ItemCtrl.m_Wrap = 0;
        GetCensus()->AddFestivalFeathersCaught(1);
        break;
    }
    case Event::KIND_PLAYER_PASS: {
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            break;
        }
        SvPlayerInventory* inventory = &player->inventory;
        m_ItemCtrl.m_Item = *inventory->GetItem(m_Work.carnival.index, NULL);
        m_ItemCtrl.m_Wrap = 0;
        Func2BFF98(inventory, m_Work.carnival.index, &SvFgName::s_Empty, 0, 1);
        break;
    }
    case Event::KIND_EXCHANGE: {
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            break;
        }
        SvPlayerInventory* inventory = &player->inventory;
        const SvFgName* given = inventory->GetItem(m_Work.carnival.index, NULL);
        SvFgName item(static_cast<SvFgName::ID>(m_Work.carnival.itemId));
        m_ItemCtrl.m_Item = *given;
        m_ItemCtrl.m_Wrap = 0;
        m_ItemCtrl.m_NextItem = item;
        m_ItemCtrl.m_NextWrap = 0;
        Func2BFF98(inventory, m_Work.carnival.index, &SvFgName::s_Empty, 0, 1);
        SetPocketItemAndNotify(&item, 0);
        break;
    }
    }
}

// 0x0064A420
void AcNpcNml::TalkRcpt::Slot108ReBirthday(const Event* event)
{
    if (event->kind != Event::KIND_NPC_PASS) {
        return;
    }
    SvFgName item = PickVillagerGift(1, NULL, 0);
    m_ItemCtrl.m_Item = item;
    m_ItemCtrl.m_Wrap = 1;
    Func64C9AC(&item, 1, false);
}

// 0x0064A47C
void AcNpcNml::TalkRcpt::MessageEvFireworks(script::TalkLabel* message)
{
    script::TalkSystem* owner = ITalkRecept::GetOwner();
    if (owner == NULL) {
        return;
    }
    const s32 hour = time::GetCurrentDate()->hour;
    const s32 minute = time::GetCurrentDate()->minute;
    switch (hour) {
    case 0:
        g_NpcNmlTalkValues.unk_0xC = owner->GetTextIndexByNumber(12);
        g_NpcNmlTalkValues.unk_0x10 = owner->GetTextIndexByNumber(15);
        break;
    case 18:
        g_NpcNmlTalkValues.unk_0xC = owner->GetTextIndexByNumber(1);
        g_NpcNmlTalkValues.unk_0x10 = owner->GetTextIndexByNumber(3);
        break;
    case 23:
        if (minute >= 30) {
            g_NpcNmlTalkValues.unk_0xC = owner->GetTextIndexByNumber(9);
            g_NpcNmlTalkValues.unk_0x10 = owner->GetTextIndexByNumber(11);
            break;
        }
        // fall through
    default:
        g_NpcNmlTalkValues.unk_0xC = owner->GetTextIndexByNumber(4);
        g_NpcNmlTalkValues.unk_0x10 = owner->GetTextIndexByNumber(8);
        break;
    }
    m_pTextFilter = IsTextInRange;
}

// 0x0064A574
void AcNpcNml::TalkRcpt::MessageFreeDMoving(script::TalkLabel* message)
{
    m_Func2C8 = &TalkRcpt::Func64660C;
    m_pTextCallback = SelectTextNotLastTopic;
}

// 0x0064A598
void AcNpcNml::TalkRcpt::MessageReTalkative(script::TalkLabel* message)
{
    MessageReNewyearPatrick(message);
    NpcNmlRecord* record = static_cast<AcNpcNml*>(m_pNpc)->m_pRecord;
    if (record != NULL) {
        record->bits1E = (record->bits1E & ~0xF) | 1;
        record->bits1F &= ~0x38;
    }
}

// 0x0064A5D8
void AcNpcNml::TalkRcpt::MessageFlowQ04WalkingB(script::TalkLabel* message)
{
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player != NULL) {
        SetTownVillagerWord(player->unk_0x8DFA.villager, 0);
    }
}

// 0x0064A600 slot 0x128
void AcNpcNml::TalkRcpt::vf_0x128(bool isLost)
{
    u8* value;
    if (m_Flags & 0x10) {
        value = &m_Work.values[6];
    } else if (m_Unknown2D2 & 2) {
        value = &m_Work.values[0];
    } else {
        return;
    }
    if (value != NULL) {
        *value = isLost ? 0 : 1;
    }
}

// 0x0064A658
void AcNpcNml::TalkRcpt::Func64A658(s32* topic)
{
    // the topics 1..28 of the personality that the town allows
    BitSet32 topics(28, s_FreeBTopicBits[GetPersonality()]);
    const SvTownShops* shops = &GetGardenPlus()->data.townData.shops;
    if (&shops->unk_0x13428 == NULL || !shops->unk_0x13428.IsRemakeUnlocked()) {
        topics.Remove(17);
        topics.Remove(18);
        topics.Remove(19);
        topics.Remove(20);
    }
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player != NULL) {
        if (!player->playerFlags.unk_0x14_6) {
            topics.Remove(21);
        }
        // (the original tests and removes 26 twice)
        if (!player->playerFlags.unk_0x12_5) {
            topics.Remove(26);
            if (!player->playerFlags.unk_0x12_5) {
                topics.Remove(26);
            }
        }
        if (!player->playerFlags.unlockedKappn) {
            topics.Remove(27);
        }
    } else {
        topics.Remove(21);
        topics.Remove(26);
        topics.Remove(27);
    }
    if (!Func6CC55C()) {
        topics.Remove(22);
    }
    if (time::GetCurrentDate()->month != 11) {
        topics.Remove(23);
    }
    const SvClubLol* club = &GetGardenPlus()->data.townData.shops.clubLol;
    if (club == NULL || club->unlockState < 2) {
        topics.Remove(24);
    }
    const SvTownShops* shops2 = &GetGardenPlus()->data.townData.shops;
    if (shops2 == NULL || shops2->leif.unlockStatus < 2) {
        topics.Remove(25);
    }
    *topic = topics.PickRandom() + 1;
}

// 0x0064A828
bool AcNpcNml::TalkRcpt::Func64A828(u8* topic, s32* index, AcNpcNml* npc)
{
    // a topic of NNPC_FreeB_Spot about a structure near the villager, one of them at random (index: the message;
    // 1 none, 2..4 a house of a villager, 5..9 the own house by its size, 10..14 the house of another player by its size,
    // 15 a place of BsNpcMgr, 16/17 Re-Tail, 18 the station, 19 the island storage bin, 20 the police station,
    // 21 the cafe, 22/23 the town hall of the mayor / of another player). Without a structure the topic of
    // Func64A0A0 (topic 11). false: no structure was found
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL) {
        return false;
    }
    AddressBook* list = GetAddressBook(ADDRESS_BOOK_VILLAGE);
    const s32 num = list->GetNum();
    const s32 villagerIndex = npc->m_VillagerIndex;
    SvPlayerData* players = &GetGardenPlus()->data.players;
    const u32 playerIndex = players->GetIndex(player);
    // the view box around the villager (the second constructor runs on the default one)
    NpcViewBox box;
    new (&box) NpcViewBox(static_cast<const nn::math::VEC3*>(&g_Unknown986380),
                          static_cast<const nn::math::VEC3*>(&g_Unknown98638C));
    s32 message = 1;
    s32 count = 0;
    const NpcNmlTalkFile* file = Func51D36C(GetPersonality());
    const bool isSpot = file->name.include("FreeB_Spot");
    // the public works project that is being built
    NextPwpAccessor* project = NextPwpAccessor::Get();
    u32 building = STRUCTURE_EMPTY_SPACE;
    if (project->IsInProgress()) {
        building = project->GetStrcId();
    }
    for (s32 i = 0; i < num; i++) {
        const s32 previous = message;
        const AddressBook::Entry entry = list->Get(i);
        nn::math::VEC3 position;
        FdInfo::ToCenterWorldWithUnitHeight(&position, entry.unitX, entry.unitZ);
        if (box.IsOutside(&position)) {
            continue;
        }
        if (entry.structure == building) {
            continue;
        }
        count++;
        if (Func2FF638(count) != 0) {
            continue;
        }
        const u32 kind = entry.structure;
        bool isValid = true;
        switch (kind) {
        case STRUCTURE_PLAYER_1_HOUSE:
        case STRUCTURE_PLAYER_2_HOUSE:
        case STRUCTURE_PLAYER_3_HOUSE:
        case STRUCTURE_PLAYER_4_HOUSE: {
            // by the size of the house (exterior1.houseSize)
            switch (GetGardenPlus()->data.GetPlayerHouse(static_cast<u8>(kind))->exterior1.houseSize) {
            case 0:
                message = 5;
                break;
            case 1:
                message = 6;
                break;
            case 2:
                message = 7;
                break;
            case 3:
                message = 8;
                break;
            case 8:
                isValid = false;
                count--;
                break;
            default:
                message = 9;
                break;
            }
            if (!isValid || kind == playerIndex) {
                break;
            }
            message += 5;
            SvPlayer* owner = Func302030(players, static_cast<u8>(kind));
            if (owner != NULL) {
                SetPlayerWord(&owner->playerInfo, 0);
            } else {
                message = previous;
                isValid = false;
                count--;
            }
            break;
        }
        case STRUCTURE_VILLAGER_1_HOUSE:
        case STRUCTURE_VILLAGER_2_HOUSE:
        case STRUCTURE_VILLAGER_3_HOUSE:
        case STRUCTURE_VILLAGER_4_HOUSE:
        case STRUCTURE_VILLAGER_5_HOUSE:
        case STRUCTURE_VILLAGER_6_HOUSE:
        case STRUCTURE_VILLAGER_7_HOUSE:
        case STRUCTURE_VILLAGER_8_HOUSE:
        case STRUCTURE_VILLAGER_9_HOUSE:
        case STRUCTURE_VILLAGER_10_HOUSE: {
            const s32 villager = kind - STRUCTURE_VILLAGER_1_HOUSE;
            const SvNpc* other =
                static_cast<const SvNpc*>(event::Func300928(GetGardenPlus()->data.npcData.villagers.npcs, villager));
            if (other == NULL) {
                isValid = false;
                count--;
            } else if (Func11B244(other)) {
                message = 2;
                SetTownVillagerWord(villager, 0);
            } else if (villager == villagerIndex) {
                message = 3;
            } else {
                message = 4;
                SetTownVillagerWord(villager, 0);
            }
            break;
        }
        case STRUCTURE_POLICE_STATION_MODERN:
        case STRUCTURE_POLICE_STATION_CLASSIC:
            message = 20;
            break;
        case STRUCTURE_CAFE:
            message = 21;
            break;
        case STRUCTURE_TOWN_HALL_CLASSIC:
        case STRUCTURE_TOWN_HALL_ZEN:
        case STRUCTURE_TOWN_HALL_FAIRY_TALE:
        case STRUCTURE_TOWN_HALL_MODERN:
            message = players->FindFirstNamedPlayer() == player ? 22 : 23;
            break;
        case STRUCTURE_STATION_CLASSIC:
        case STRUCTURE_STATION_ZEN:
        case STRUCTURE_STATION_FAIRY_TALE:
        case STRUCTURE_STATION_MODERN:
            message = 18;
            break;
        case STRUCTURE_RECYCLE_SHOP:
            if (&GetGardenPlus()->data.townData.shops.reTail == NULL) {
                isValid = false;
                count--;
                break;
            }
            {
                SvTownShopsUnk13428* shop = &GetGardenPlus()->data.townData.shops.unk_0x13428;
                message = shop != NULL && shop->IsRemakeUnlocked() ? 17 : 16;
            }
            break;
        case STRUCTURE_ISLAND_STORAGE_BIN:
            message = 19;
            break;
        default:
            isValid = false;
            count--;
            break;
        }
        // not the message of the last talk
        if (isValid && isSpot && file->index == message - 1) {
            message = previous;
            count--;
        }
    }
    BsNpcMgr* manager = BsNpcMgr::s_pInstance;
    if (manager != NULL) {
        for (s32 i = 0; i < 2; i++) {
            if (!box.IsOutside(&manager->m_UnknownF0DC[i])) {
                count++;
                if (Func2FF638(count) == 0) {
                    *index = 15;
                    return count != 0;
                }
                break;
            }
        }
    }
    if (message == 1 && Func64A0A0(index)) {
        *topic = 11;
        return true;
    }
    *index = message;
    return count != 0;
}

// 0x0064AD48
bool AcNpcNml::TalkRcpt::Func64AD48(s32* topic)
{
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL || !player->playerFlags.finishedFirstDay) {
        return false;
    }
    // the topic of the part of the day (meanings of the parts unknown)
    const u8 part = event::Func58EE30(time::GetCurrentDate());
    if (event::IsInPartOfDay(part)) {
        switch (part) {
        case 0:
            *topic = 1;
            return true;
        case 4:
            *topic = 2;
            return true;
        case 5:
            *topic = 3;
            return true;
        case 1:
            *topic = 6;
            return true;
        case 2:
            *topic = 5;
            return true;
        case 3:
            if (GetGardenPlus()->data.townData.townFlags.unk_0x1_2) {
                return false;
            }
            *topic = 4;
            return true;
        case 6:
            *topic = 7;
            return true;
        }
    }
    // the topic of a visitor of the town
    if (BsNpcMgr::HasCleaningVisit()) {
        *topic = 11;
        return true;
    }
    if (BsNpcMgr::Func69B99C()) {
        *topic = 9;
        return true;
    }
    if (BsNpcMgr::IsPumpkingPreTime()) {
        *topic = 8;
        return true;
    }
    if (BsNpcMgr::Func699598()) {
        *topic = 10;
        return true;
    }
    return false;
}

// 0x0064AEA0
void AcNpcNml::TalkRcpt::Slot108Q06ATimeover(const Event* event)
{
    if (event->kind != Event::KIND_PLAYER_PASS) {
        return;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return;
    }
    // the player gives the item of the slot (a wrapped present is handed over as mail)
    const u32 index = m_Work.q06a.index;
    SvPlayerInventory* inventory = &player->inventory;
    SvPlayerInventory::ItemAppearance appearance = inventory->GetAppearance(index);
    if (appearance == SvPlayerInventory::ITEM_APPEARANCE_WRAP_PRESENT) {
        appearance = SvPlayerInventory::ITEM_APPEARANCE_MAIL;
    }
    m_ItemCtrl.m_Item = *inventory->GetItem(index, NULL);
    m_ItemCtrl.m_Wrap = appearance;
    Func2BFF98(inventory, index, &SvFgName::s_Empty, 0, 1);
}

// 0x0064AF28
void AcNpcNml::TalkRcpt::MessageFreeFNewyear(script::TalkLabel* message)
{
    SvNpc* npc = GetSvNpc();
    if (npc != NULL) {
        g_NpcNmlTalkValues.race = GetRaceOfEntry(FindVillagerEntry(npc->npc.villagerId));
    } else {
        g_NpcNmlTalkValues.race = RACE_CAT;
    }
    m_pTextCallback = SelectTextFreeFNewyear;
}

// 0x0064AFA4 (name is ours)
void AcNpcNml::TalkRcpt::Func64AFA4(s32* index)
{
    // free topic 7: a person around the player (index: the topic + 1, -1: none)
    //  1 the player (playerFlags.unk_0x8_1 and the birthday not in the last week), 2 the player
    //  3 a player of this town in the records with playerFlags.unk_0x8_1, 4..7 their birthday (next month, in two to
    //  seven days, tomorrow, today), 8 the player of the record is the player (unk_0x8F38 >= 30), 9 another player of
    //  the town with unk_0x8F38 >= 30, 10 a record of today (unk_0xBC_7, unk_0xD6)
    //  11 visiting another town: its first player has playerFlags.unk_0x8_1, 12..15 the birthday of that player (next
    //  month, in two to seven days, tomorrow, today)
    //  16/17 an entry of storageBox.unk_0x14CB4 (unk_0x0 3) with this villager, without / with a marked record
    SvPlayer* me = PlayerGetOwnSvPlayer();
    if (me == NULL) {
        return;
    }
    BitSet32 topics;
    topics.Init(17, false);
    const SvTownId* myTown = &me->playerInfo.townData;
    const nn::fnd::DateTimeParameters* today = time::GetCurrentDate();
    SvPlayerData* players = &GetGardenPlus()->data.players;
    SvPlayer* firstPlayer = Func302030(players, SvGetPlayerSaveNo(netgame::PLAYER_NO_0));
    BitSet32 markedPlayers;
    markedPlayers.Init(16, false);
    BitSet32 nextMonth;
    nextMonth.Init(16, false);
    BitSet32 inWeek;
    inWeek.Init(16, false);
    BitSet32 tomorrow;
    tomorrow.Init(16, false);
    BitSet32 todays;
    todays.Init(16, false);
    s32 playerRecord = -1;
    BitSet32 otherPlayers;
    otherPlayers.Init(16, false);
    BitSet32 todayRecords;
    todayRecords.Init(16, false);
    BitSet32 entriesUnmarked;
    entriesUnmarked.Init(4, false);
    BitSet32 entriesMarked;
    entriesMarked.Init(4, false);
    BitSet32* sets[8] = {&markedPlayers, &nextMonth, &inWeek, &tomorrow, &todays, NULL, &otherPlayers, &todayRecords};
    SvNpc* npc = GetSvNpc();
    SvNpcHomeHistory* self = GetHomeHistory();
    const u32 myIndex = event::Func302218(players);
    if (SvIsNetPlayerSaveNo(SvGetPlayerSaveNo(netgame::GetMyPlayerNo()))) {
        // in another town
        if (firstPlayer != NULL) {
            if (firstPlayer->playerFlags.unk_0x8_1) {
                topics.Add(10);
            }
            const s32 distance = GetBirthdayDistance(firstPlayer);
            if (distance >= 0) {
                topics.Add(distance + 11);
            }
        }
    } else {
        if (me->playerFlags.unk_0x8_1) {
            nn::fnd::DateTimeParameters now = *time::GetCurrentDate();
            time::Func308EF0(&now);
            nn::fnd::DateTimeParameters weekAgo = now;
            time::Func30A5AC(&weekAgo, -7, 0, 0, 0);
            u32 birthday = (me->birthMonth << 16) | me->birthDay;
            if (birthday == ((2 << 16) | 29) && !event::IsLeapYear(now.year)) {
                birthday = (2 << 16) | 28;
            }
            const u32 from = (weekAgo.month << 16) | weekAgo.day;
            const u32 to = (now.month << 16) | now.day;
            bool isInLastWeek;
            if (now.year == weekAgo.year) {
                isInLastWeek = birthday >= from && birthday <= to;
            } else {
                isInLastWeek = !(from > birthday && birthday > to);
            }
            if (!isInLastWeek) {
                topics.Add(0);
            }
        }
        topics.Add(1);
        for (u32 i = 0; i < 16; i++) {
            SvNpcHomeHistory* history = Func1198E8(npc, i);
            if (history == NULL || history == self || !IsSameTown(history->unk_0x0.townData, *myTown)) {
                continue;
            }
            SvPlayer* player = players->Find(&history->unk_0x0.playerData);
            if (player == NULL) {
                continue;
            }
            if (player->playerFlags.unk_0x8_1) {
                topics.Add(2);
                markedPlayers.Add(i);
            }
            const s32 distance = GetBirthdayDistance(player);
            if (distance >= 0) {
                topics.Add(distance + 3);
                sets[distance + 1]->Add(i);
            }
            if (player->unk_0x8F38 >= 30) {
                if (players->GetIndex(players->Find(&player->playerInfo.playerData)) == myIndex) {
                    topics.Add(7);
                    playerRecord = i;
                } else {
                    topics.Add(8);
                    otherPlayers.Add(i);
                }
            }
            if (history->unk_0xBC_7 && time::SvTimeIsValid(&history->unk_0xD6)) {
                nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&history->unk_0xD6);
                if (date.year == today->year && date.month == today->month && date.day == today->day) {
                    todayRecords.Add(i);
                    topics.Add(9);
                }
            }
        }
        SvStorageDataUnk14CB4Entry* entries = GetGardenPlus()->sharedData.storageBox.unk_0x14CB4.unk_0x0;
        const u16 villagerId = npc->npc.villagerId;
        const s32 villagerIndex = static_cast<AcNpcNml*>(m_pNpc)->m_VillagerIndex;
        for (u32 i = 0; i < 4; i++) {
            SvStorageDataUnk14CB4Entry* entry = &entries[i];
            if (entry->unk_0x0 != 3 || entry->unk_0x4C[villagerIndex] != villagerId) {
                continue;
            }
            const SvNpcHomeHistory* history = Func309D90(npc, &entry->unk_0x4);
            if (history == NULL || !history->unk_0xBC_7) {
                topics.Add(15);
                entriesUnmarked.Add(i);
            } else {
                topics.Add(16);
                entriesMarked.Add(i);
            }
        }
    }
    if (topics.count <= 0) {
        *index = -1;
        return;
    }
    *index = topics.PickRandom() + 1;
    const SvNpcHomeHistory* history = NULL;
    SvPlayer* person = NULL;
    switch (*index) {
    case 1:
    case 2:
        history = self;
        person = me;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 9:
        history = Func1198E8(npc, sets[*index - 3]->PickRandom());
        if (history != NULL) {
            person = players->Find(&history->unk_0x0.playerData);
        }
        break;
    case 8:
        history = Func1198E8(npc, playerRecord);
        if (history != NULL) {
            person = players->Find(&history->unk_0x0.playerData);
        }
        break;
    case 10:
        history = Func1198E8(npc, todayRecords.PickRandom());
        if (history != NULL) {
            person = players->Find(&history->unk_0x0.playerData);
        }
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        person = firstPlayer;
        if (person != NULL) {
            history = Func309D90(npc, &person->playerInfo);
        }
        break;
    case 16: {
        SvStorageDataUnk14CB4Entry* entry =
            &GetGardenPlus()->sharedData.storageBox.unk_0x14CB4.unk_0x0[entriesUnmarked.PickRandom()];
        SetPlayerWord(&entry->unk_0x4, 0);
        SetTownWord(&entry->unk_0x4.townData, 0);
        SetImpressionWord(&entry->unk_0x4, entry->unk_0x60, 0);
        break;
    }
    case 17: {
        SvStorageDataUnk14CB4Entry* entry =
            &GetGardenPlus()->sharedData.storageBox.unk_0x14CB4.unk_0x0[entriesMarked.PickRandom()];
        SetPlayerWord(&entry->unk_0x4, 0);
        SetTownWord(&entry->unk_0x4.townData, 0);
        SetImpressionWord(&entry->unk_0x4, entry->unk_0x60, 0);
        break;
    }
    }
    const s32 topic = *index;
    if (topic == 1 || topic == 3 || topic == 11) {
        if (person == NULL) {
            goto useHistory;
        }
        SetTag5_32(script::WordCPtrSv(person->bDayWish, 33), 11);
    } else {
        if (topic == 2 && history != NULL) {
            SetImpressionWord(&history->unk_0x0, history->unk_0xF0, 0);
        }
        if (person == NULL) {
            goto useHistory;
        }
    }
    SetTownWord(&person->playerInfo.townData, 0);
    SetPlayerWord(&person->playerInfo, 0);
    {
        script::TalkPhrase* phrase = GetPhrase();
        if (phrase == NULL) {
            return;
        }
        phrase->SetMonth(person->birthMonth, 0);
        phrase->SetDay(person->birthDay, 0);
    }
    return;
useHistory:
    if (history == NULL) {
        return;
    }
    SetTownWord(&history->unk_0x0.townData, 0);
    SetPlayerWord(&history->unk_0x0, 0);
}

// 0x0064B9F0 (name is ours)
void AcNpcNml::TalkRcpt::Func64B9F0(s32* index)
{
    // topic 19: the soonest of the events of s_UpcomingEvents in the coming days (index by the event and whether it is
    // tomorrow; the fireworks show only in its first week or tomorrow, Weeding Day only with SvLeifShop::unlockStatus >= 2);
    // none: 1..3 at random
    u32 event = event::EVENT_ID_NONE;
    s32 soonest = 365;
    bool isTomorrow = false;
    for (u32 i = 0; i < 10; i++) {
        const UpcomingEvent& entry = s_UpcomingEvents[i];
        nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
        time::Func308EF0(&date);
        if (!IsEventInDays(entry.id, date, entry.from, entry.to, 0)) {
            continue;
        }
        s32 days = 0;
        do {
            event::AddDays(&date, 1);
            days++;
        } while (!event::IsEventOnDate(entry.id, date, false));
        if (days >= soonest) {
            continue;
        }
        if (entry.id == event::EVENT_ID_FIREWORKS_SHOW) {
            if (days != 1 && date.day > 7) {
                continue;
            }
        } else if (entry.id == event::EVENT_ID_WEEDING_DAY) {
            if (GetGardenPlus()->data.townData.shops.leif.unlockStatus < 2) {
                continue;
            }
        }
        event = entry.id;
        soonest = days;
        isTomorrow = days == 1;
    }
    switch (event) {
    case event::EVENT_ID_FISHING_TOURNEY:
        *index = isTomorrow ? 5 : 4;
        break;
    case event::EVENT_ID_BUG_OFF:
        *index = isTomorrow ? 7 : 6;
        break;
    case event::EVENT_ID_FESTIVALE:
        *index = isTomorrow ? 9 : 8;
        break;
    case event::EVENT_ID_BUNNY_DAY:
        *index = isTomorrow ? 11 : 10;
        break;
    case event::EVENT_ID_WEEDING_DAY:
        *index = isTomorrow ? 17 : 16;
        break;
    case event::EVENT_ID_HALLOWEEN:
        *index = isTomorrow ? 19 : 18;
        break;
    case event::EVENT_ID_HARVEST_FESTIVAL:
        *index = isTomorrow ? 21 : 20;
        break;
    case event::EVENT_ID_COUNTDOWN:
        *index = isTomorrow ? 23 : 22;
        break;
    case event::EVENT_ID_TOY_DAY:
        *index = isTomorrow ? 25 : 24;
        break;
    case event::EVENT_ID_FIREWORKS_SHOW:
        if (!isTomorrow) {
            *index = 12;
        } else {
            nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
            time::Func308EF0(&date);
            event::AddDays(&date, 1);
            if (date.day <= 7) {
                *index = 13;
            } else if (date.day >= 25) {
                *index = 15;
            } else {
                *index = 14;
            }
        }
        break;
    default:
        *index = Func2FF638(3) + 1;
        break;
    }
}

// 0x0064BC58
void AcNpcNml::TalkRcpt::Func64BC58(s32* index)
{
    // free topic 3: two villagers of the town at random and how they get along (Func51D838). With the villager itself:
    // 10 (same gender as the other) or 17 (not) + 0/3/6 by the relation, + 0/2/1 by the relation fields; with two
    // others: 1/4/7 by the relation + 2 for different genders (gender 0 first) or + gender of the first
    SvNpc* npcs = GetGardenPlus()->data.npcData.villagers.npcs;
    BitSet32 villagers;
    villagers.Init(10, false);
    for (s32 i = 0; i < 10; i++) {
        const SvNpc* npc = static_cast<const SvNpc*>(event::Func300928(npcs, i));
        if (npc != NULL && !npc->Func11A1E0() && !npc->Func119900()) {
            villagers.Add(i);
        }
    }
    const s32 self = static_cast<AcNpcNml*>(m_pNpc)->m_VillagerIndex;
    s32 tries = 0;
    s32 first;
    s32 second;
    u32 relation;
    while (true) {
        BitSet32 rest;
        rest = villagers;
        first = rest.PickRandom();
        rest.Remove(first);
        second = rest.PickRandom();
        relation = Func51D838(first, second);
        if (relation != 2 || (first != self && second != self)) {
            break;
        }
        const SvNpc* npc = static_cast<const SvNpc*>(event::Func300928(npcs, first));
        if (npc == NULL || npc->unk_0x2515 == second) {
            break;
        }
        // the villager itself and a villager it does not get along with: at most once more with it
        tries++;
        if (tries == 2) {
            villagers.Remove(self);
        }
    }
    SvNpc* npcFirst = static_cast<SvNpc*>(event::Func300928(npcs, first));
    SvNpc* npcSecond = static_cast<SvNpc*>(event::Func300928(npcs, second));
    if (npcFirst == NULL || npcSecond == NULL) {
        return;
    }
    const bool isOtherGender = npcFirst->npc.GetNpcGender() != npcSecond->npc.GetNpcGender();
    const bool isUnk2515 = npcFirst->unk_0x2515 == second;
    const bool isUnk2516 = npcFirst->unk_0x2516 == second;
    if (first == self || second == self) {
        s32 message = isOtherGender ? 17 : 10;
        if (relation == 0 || relation == 1) {
            if (relation == 1) {
                message += 3;
            }
            if (isUnk2515) {
                *index = message;
            } else {
                *index = message + (isUnk2516 ? 2 : 1);
            }
        } else if (relation == 2) {
            *index = message + 6;
        }
        SetTownVillagerWord(first != self ? first : second, 0);
        return;
    }
    s32 message = 1;
    if (relation == 0) {
        message = 1;
    } else if (relation == 1) {
        message = 4;
    } else if (relation == 2) {
        message = 7;
    }
    if (isOtherGender) {
        *index = message + 2;
        if (npcSecond->npc.GetNpcGender() == 0) {
            SvNpc* swap = npcSecond;
            npcSecond = npcFirst;
            npcFirst = swap;
        }
    } else {
        *index = npcFirst->npc.GetNpcGender() != 0 ? message + 1 : message;
    }
    SetVillagerWord(&npcFirst->npc, 0);
    SetVillagerWord(&npcSecond->npc, 1);
}

// 0x0064BF18
void AcNpcNml::TalkRcpt::Func64BF18(s32* index)
{
    // free topic 5: a person of the home history of the villager, one of them at random (index: the topic + 1).
    // Topics: 0 none (only without a record of someone else than the player), 1 the record of the player with a
    // letter of the player, 2 the player (no letter), 3..5 a player of the town by Func1141BC(unk_0xB9_1), 6 the letter
    // of a player of the town (or letter 4 of its sender), 7 its item unk_0xA2, 8 someone of another town, 9 the sender
    // of letter 4 from another town, 10..12 someone of another town with unk_0xB6_6 by Func1141BC(unk_0xB9_1), 13 the
    // town of the villager (status.unk_0x1_0)
    SvNpc* npc = GetSvNpc();
    const SvPersonalId* me = &PlayerGetOwnSvPlayer()->playerInfo;
    SvPlayerData* players = &GetGardenPlus()->data.players;
    if (npc == NULL) {
        *index = 1;
        return;
    }
    u32 bits = 1;
    if (npc->status.unk_0x1_0) {
        bits |= bits << 13;
    }
    // no "none" topic with a record of someone else than the player who is from another town or a player of this town
    for (u32 i = 0; i < 16; i++) {
        SvNpcHomeHistory* history = Func1198E8(npc, i);
        if (history == NULL || !history->unk_0x0.IsValid() || history->unk_0x0.IsSamePersonalId(me)) {
            continue;
        }
        if (!IsSameTown(history->unk_0x0.townData, npc->npc.townData1) ||
            Func2FF70C(players, &history->unk_0x0.playerData)) {
            bits &= ~1;
            break;
        }
    }
    SvMail* lastLetter = &npc->letter[4];
    s32 count = 0;
    s32 chosen = -1;
    const SvPersonalId* lastSender = lastLetter->Func311C40();
    SvMail* playerLetter = NULL;
    SvMail* townLetter = NULL;
    SvMail* otherLetter = NULL;
    *index = 1;
    for (u32 i = 0; i < 16; i++) {
        SvNpcHomeHistory* history = Func1198E8(npc, i);
        BitSet32 topics(14, bits);
        if (history == NULL || !history->unk_0x0.IsValid()) {
            continue;
        }
        SvMail* letter = NULL;
        if (history->unk_0x0.IsSamePersonalId(me)) {
            // the player: a letter of the player to the villager
            if (!PlayerIsOwnSaveValid()) {
                continue;
            }
            SvMail* mail = npc->Func11A068(players->GetIndex(players->Find(&history->unk_0x0.playerData)));
            if (mail == NULL || mail->GetStatus() == SvMail::STATUS_UNKNOWN_0 ||
                !mail->Func311C40()->IsSamePersonalId(&history->unk_0x0)) {
                continue;
            }
            topics.Add(1);
            playerLetter = mail;
        } else if (!IsSameTown(history->unk_0x0.townData, npc->npc.townData1)) {
            // someone of another town
            if (lastSender != NULL && lastSender->IsSamePersonalId(&history->unk_0x0)) {
                topics.Add(9);
                otherLetter = lastLetter;
            }
            if (history->unk_0xB6_6) {
                switch (Func1141BC(history->unk_0xB9_1)) {
                case 0:
                case 1:
                    topics.Add(10);
                    break;
                case 2:
                case 3:
                    topics.Add(11);
                    break;
                case 4:
                case 5:
                    topics.Add(12);
                    break;
                }
            } else {
                topics.Add(8);
            }
        } else {
            // a player of the town
            if (!Func2FF70C(players, &history->unk_0x0.playerData)) {
                continue;
            }
            switch (Func1141BC(history->unk_0xB9_1)) {
            case 0:
            case 1:
                topics.Add(3);
                break;
            case 2:
            case 3:
                topics.Add(4);
                break;
            case 4:
            case 5:
                topics.Add(5);
                break;
            }
            SvMail* mail = npc->Func11A068(players->GetIndex(players->Find(&history->unk_0x0.playerData)));
            if (mail != NULL && mail->GetStatus() != SvMail::STATUS_UNKNOWN_0) {
                topics.Add(6);
                if (lastSender != NULL && lastSender->IsSamePersonalId(&history->unk_0x0) && Func2FF638(2) == 0) {
                    letter = lastLetter;
                } else {
                    letter = mail;
                }
            }
            SvFgName item(history->unk_0xA2);
            if (!item.IsEmpty()) {
                topics.Add(7);
            }
        }
        // (one of the records at random)
        count++;
        if (Func2FF638(count) == 0) {
            *index = topics.PickRandom() + 1;
            chosen = i;
            if (*index == 7) {
                townLetter = letter;
            }
        }
    }
    if (static_cast<u32>(chosen) < 16) {
        SvNpcHomeHistory* history = Func1198E8(npc, chosen);
        if (history != NULL) {
            SetPlayerWord(&history->unk_0x0, 0);
            SetTownWord(&history->unk_0x0.townData, 0);
            switch (*index) {
            case 2:
                m_pMail = playerLetter;
                break;
            case 3:
                break;
            case 7:
                m_pMail = townLetter;
                break;
            case 10:
                m_pMail = otherLetter;
                break;
            case 8: {
                SvFgName item(history->unk_0xA2);
                SetItemWord(&item, 0);
                break;
            }
            case 4:
            case 5:
            case 6:
            case 9:
            case 11:
            case 12:
            case 13:
                SetImpressionWord(&history->unk_0x0, history->unk_0xF0, 0);
                break;
            }
        }
    } else {
        BitSet32 topics(14, bits);
        if (topics.count > 0) {
            *index = topics.PickRandom() + 1;
        }
    }
    if (*index == 14) {
        SetTownWord(&npc->townId1, 0);
    }
}

// 0x0064C57C
void AcNpcNml::TalkRcpt::Func64C57C(s32* index)
{
    // free topic 8: another villager of the town, one of eight kinds at random (index: the kind + 1; 0 none,
    // 1 the villager of Func30977C, 2/3 unk_0x2508 with Func119900 (3: also Func11A1E0), 4 status.unk_0x1_3 below the
    // own one (not the visitor of the current house), 5 the villager of unk_0x19766, 6/7 Func11A1E0 and Func119FE4
    // (7: a home history with unk_0xBC_5)); the villager becomes the word
    SvNpc* npcs = GetGardenPlus()->data.npcData.villagers.npcs;
    const s32 self = static_cast<AcNpcNml*>(m_pNpc)->m_VillagerIndex;
    BitSet32 kinds;
    kinds.Init(8, false);
    s32 villagers[8];
    villagers[0] = 0;
    villagers[2] = 0;
    villagers[3] = 0;
    villagers[4] = 0;
    villagers[5] = 0;
    villagers[6] = 0;
    villagers[7] = 0;
    villagers[1] = GetSickVillager(npcs, false);
    if (villagers[1] != -1 && villagers[1] != self) {
        kinds.Add(1);
    }
    villagers[5] = static_cast<s8>(GetGardenPlus()->data.npcData.villagers.unk_0x19762);
    if (villagers[5] != -1 && villagers[5] != self) {
        const SvNpc* npc = static_cast<const SvNpc*>(event::Func300928(npcs, villagers[5]));
        if (npc != NULL && !npc->Func11A1E0()) {
            kinds.Add(5);
        }
    }
    // the villager visiting the house of the current stage
    s32 visitor = -1;
    if (static_cast<u32>(stage::GetNpcHouseIndex(stage::GetCurrent())) < 10 &&
        static_cast<s32>(BsNpcMgr::s_CounterPeriod) >= 2) {
        BsNpcMgr* manager = BsNpcMgr::s_pInstance;
        if (manager != NULL) {
            GetVisitNpcIdxCB func(stage::GetNpcHouseIndex(stage::GetCurrent()));
            manager->ForeachImpl(func);
            if (func.m_VisitorIndex != -1) {
                visitor = func.m_VisitorIndex;
            }
        }
    }
    u32 ownValue = 0;
    if (m_pNpc != NULL) {
        const SvNpc* own = static_cast<AcNpcNml*>(m_pNpc)->m_pSvNpc;
        if (own != NULL) {
            ownValue = own->status.unk_0x1_3;
        }
    }
    for (s32 i = 0; i < 10; i++) {
        if (i == self) {
            continue;
        }
        SvNpc* npc = static_cast<SvNpc*>(event::Func300928(npcs, i));
        if (npc == NULL) {
            continue;
        }
        if (npc->unk_0x2508 != 0) {
            if (npc->Func119900()) {
                if (npc->Func11A1E0()) {
                    villagers[3] = i;
                    kinds.Add(3);
                } else {
                    villagers[2] = i;
                    kinds.Add(2);
                }
            } else if (i != visitor) {
                const s32 value = npc->status.unk_0x1_3;
                if (value <= 3 && value < static_cast<s32>(ownValue)) {
                    villagers[4] = i;
                    kinds.Add(4);
                }
            }
        }
        if (!npc->Func11A1E0() || !Func119FE4(npc)) {
            continue;
        }
        // (bits 9..10 of the status as one value)
        if (npc->status.unk_0x1_1 == 2) {
            continue;
        }
        bool isFound = false;
        for (u32 j = 0; j < 16; j++) {
            SvNpcHomeHistory* history = Func1198E8(npc, j);
            if (history != NULL && history->unk_0x0.IsValid() && history->unk_0xBC_5) {
                villagers[7] = i;
                kinds.Add(7);
                isFound = true;
                break;
            }
        }
        if (!isFound) {
            villagers[6] = i;
            kinds.Add(6);
        }
    }
    if (kinds.count == 0) {
        kinds.Add(0);
    }
    const s32 kind = kinds.PickRandom();
    *index = kind + 1;
    if (kind != 0 && static_cast<u32>(kind) < 8 && static_cast<u32>(villagers[kind]) < 10) {
        SetTownVillagerWord(villagers[kind], 0);
    }
}

// 0x0064C940
void AcNpcNml::TalkRcpt::MessageFreeAClothesP(script::TalkLabel* message)
{
    SvNpcHomeHistory* history = GetHomeHistory();
    if (history != NULL) {
        event::Func30F6DC(&history->date4, time::GetCurrentDate());
        history->unk_0xEE = g_NpcNmlTalkValues.unk_0x8;
    }
    m_pTextCallback = SelectTextNotLastTopic;
}

// 0x0064C984
void AcNpcNml::TalkRcpt::MessageFlowEvAprilfoolHint(script::TalkLabel* message)
{
    SvNpc* npc = GetSvNpc();
    if (npc != NULL) {
        SetVillagerProfileWords(npc->npc.villagerId);
    }
}

// 0x0064C9AC
void AcNpcNml::TalkRcpt::Func64C9AC(const SvFgName* item, u32 b, bool isNpc)
{
    SetPocketItemAndNotify(item, b);
    SvNpcHomeHistory* history = GetHomeHistory();
    if (history != NULL) {
        Func11438C(history->unk_0x62, item);
    }
    if (isNpc) {
        SvNpc* npc = GetSvNpc();
        if (npc != NULL) {
            Func112728(npc, item);
        }
    }
}

// 0x0064CA10
void AcNpcNml::TalkRcpt::Func64CA10(s32* index)
{
    // free topic 1: the shirt of the villager. A design of the player 11, of another player of the town 12, of
    // someone else 13 (with the creator, the town and the design as words); else the fashion looks of the shirt
    // (1..10 when they are the ones of the villager, else 0) with the shirt as word. The message is the kind + 1.
    s32 kind = 0;
    SvNpc* npc = GetSvNpc();
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc->npc.villagerId);
    Func51D36C(Func2FE510(npc));
    SvFgName shirt(npc->shirt);
    if (shirt.Func30F704()) {
        const SvPersonalId* creator = &npc->pattern.creatorData;
        if (creator->playerData.pid == PlayerGetOwnSvPlayer()->playerInfo.playerData.pid) {
            kind = 11;
        } else if (Func2FF70C(&GetGardenPlus()->data.players, &creator->playerData)) {
            kind = 12;
        } else {
            kind = 13;
        }
    } else if (Func112E0C(entry) == Func769284(&shirt)) {
        switch (Func769284(&shirt)) {
        case 1:
            kind = 1;
            break;
        case 2:
            kind = 2;
            break;
        case 3:
            kind = 3;
            break;
        case 4:
            kind = 4;
            break;
        case 5:
            kind = 5;
            break;
        case 6:
            kind = 6;
            break;
        case 7:
            kind = 7;
            break;
        case 8:
            kind = 8;
            break;
        case 9:
            kind = 9;
            break;
        case 10:
            kind = 10;
            break;
        }
    }
    if (kind == 11 || kind == 12 || kind == 13) {
        const SvPersonalId* creator = &npc->pattern.creatorData;
        SetPlayerWord(creator, 0);
        SetTownWord(&creator->townData, 0);
        SetDesignWord(&npc->pattern);
    } else {
        SetFashionLooksWord(Func769284(&shirt));
        SetItemWord(&shirt, 0);
    }
    *index = kind + 1;
}

// 0x0064CC08
void AcNpcNml::TalkRcpt::MessageReNewyearPatrick(script::TalkLabel* message)
{
    if (PlayerGetOwnSvPlayer() != NULL && PlayerGetOwnSvPlayer()->playerFlags.hasBeeSting) {
        NpcNmlRecord* record = static_cast<AcNpcNml*>(m_pNpc)->m_pRecord;
        if (record != NULL) {
            record->bits1E |= 0x10;
        }
    }
    // a bad feeling of the villager ends
    NpcNmlRecord* record = static_cast<AcNpcNml*>(m_pNpc)->m_pRecord;
    if (record != NULL && record->feeling.GetKind() >= NpcFeeling::KIND_ANGRY) {
        record->feeling.Set(NpcFeeling::KIND_NORMAL, 0, 0);
    }
}

// 0x0064CC98 slot 0xD8
void AcNpcNml::TalkRcpt::OnTag11(const script::Tag* tag)
{
    // another NPC speaks: its tag
    NpcTalkRecept* speaker = m_pSpeaker;
    if (speaker != this && speaker != NULL) {
        speaker->OnTag11(tag);
        return;
    }
    // the feeling of the tag (index: NpcFeeling::Kind, argument: the minutes)
    u8 minutes;
    ScriptTagGetArg_2(tag, &minutes);
    u8 kind;
    AcNpcNml* npc = static_cast<AcNpcNml*>(m_pNpc);
    switch (tag->index) {
    case NpcFeeling::KIND_NORMAL:
    default:
        kind = NpcFeeling::KIND_NORMAL;
        break;
    case NpcFeeling::KIND_HAPPY:
        kind = NpcFeeling::KIND_HAPPY;
        break;
    case NpcFeeling::KIND_ANGRY:
        kind = NpcFeeling::KIND_ANGRY;
        break;
    case NpcFeeling::KIND_SAD:
        kind = NpcFeeling::KIND_SAD;
        break;
    case NpcFeeling::KIND_UNKNOWN_4:
        kind = NpcFeeling::KIND_UNKNOWN_4;
        break;
    case NpcFeeling::KIND_WORRY:
        kind = NpcFeeling::KIND_WORRY;
        break;
    }
    npc->m_Feeling.End(npc);
    npc->m_Feeling.Start(kind, minutes, 0);
}

// 0x0064CD50
AcNpcNml::TalkRcpt::TalkRcpt(AcNpc* npc) : NpcTalkRecept(npc)
{
    m_Flags = 0;
    m_Unknown2D2 = 0;
    Func63644C();
}

// 0x0064CE00 slot 0x00 | slot vf_0x00 of script::ITalkRecept
// 0x0064CDA4 (deleting dtor)
// 0x00773F7C (thunk)
// 0x00773F24 (deleting thunk)
AcNpcNml::TalkRcpt::~TalkRcpt()
{
    // (only the members are destroyed)
}

// 0x00761668 slot 0xF4
s32 AcNpcNml::TalkRcpt::GetMood()
{
    if (HasMood()) {
        return GetMoodValue();
    }
    NpcNmlRecord* record = static_cast<AcNpcNml*>(m_pNpc)->m_pRecord;
    if (record == NULL) {
        return 0;
    }
    return s_FeelingMoods[record->feeling.GetKind()];
}

// (a copy of an inline function; called by BranchApproach) whether the villager invites the player to its house: fine
// weather, no other invitation, between 8:00 and 19:59 at home (name is ours)
// 0x00761758
bool AcNpcNml::TalkRcpt::Func761758()
{
    if (netgame::IsMultiPlayer() || weather::GetTodayForecast() != weather::FORECAST_FINE) {
        return false;
    }
    SvNpcDataUnk173F0& record = GetGardenPlus()->data.npcData.villagers.unk_0x173EC;
    if (record.unk_0x46.Func309DC8() && record.unk_0x46.unk_0x9 < 4) {
        return false;
    }
    if (BsNpcMgr::Func699598()) {
        return false;
    }
    const u8 part = event::Func58EE30(time::GetCurrentDate());
    if (event::IsInPartOfDay(part) && part == 5) {
        return false;
    }
    if (Func5BC218() >= 10) {
        return false;
    }
    AcNpcNml* npc = GetNml(m_pNpc);
    if (npc->m_pSvNpc->unk_0x250E != 1) {
        return false;
    }
    const s8 hour = time::GetCurrentDate()->hour;
    if (hour < 8 || hour >= 20) {
        return false;
    }
    return stage::GetCurrent() == stage::NAME_NPC_HOUSE_0 + npc->m_VillagerIndex;
}

// 0x0076184C slot 0x138 | virtual slot, introduced by NpcTalkRecept
bool AcNpcNml::TalkRcpt::GetName(script::WordFix<9>* name, u8* mode)
{
    AcNpc* npc = m_pNpc;
    if (npc == NULL) {
        return false;
    }
    const u16 villager = GetNpcVillagerId(npc);
    script::WordFix<9> word;
    Func56E35C(&word, &villager);
    // male / female
    switch (GetNpcVillagerPersonality(npc)) {
    case 0:
    case 1:
    case 2:
    case 3:
        *mode = 0;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        *mode = 1;
        break;
    }
    static_cast<script::IWord*>(name)->Copy(word);
    return true;
}

// (a copy of an inline function; request is unused) the kind of an item the villager is given (name is ours)
// 0x00761914
s32 AcNpcNml::TalkRcpt::Func761914(const SvFgName* item, const SvPlayerUnk8D5C* request)
{
    (void)request;
    if (SvGetCurrentPlayer() == NULL) {
        return 9;
    }
    if (item->IsName(SvFgName::NAME_COCONUT)) {
        return 5;
    }
    if (item->IsName(SvFgName::NAME_BIRTHDAY_CAKE)) {
        return 6;
    }
    item->GetKind(); // (the original calls it twice)
    switch (item->GetKind()) {
    case item::KIND_GOOD_FRUIT: {
        // a perfect fruit of the town
        SvFgName fruit(GetGardenPlus()->data.townData.dayInfo.townFruit);
        fruit.ToPerfectFruit();
        return Func2FE704(item, &fruit) ? 1 : 0;
    }
    case item::KIND_INSECT:
        return 8;
    case item::KIND_FISH:
    case item::KIND_DIVE_FISH:
        return 7;
    case item::KIND_FRUIT: {
        if (item->IsName(SvFgName::NAME_BAMBOO_SHOOT)) {
            return 9;
        }
        SvFgName fruit(GetGardenPlus()->data.townData.dayInfo.townFruit);
        return Func2FE704(item, &fruit) ? 3 : 2;
    }
    case item::KIND_BAD_FRUIT:
        return 4;
    case item::KIND_MT_FRUIT:
    case item::KIND_GOOD_MT_FRUIT:
        return 10;
    default:
        return 9;
    }
}

// (a copy of an inline function; called by BranchApproach) (name is ours)
// 0x00761A88
bool AcNpcNml::TalkRcpt::Func761A88()
{
    if (netgame::IsMultiPlayer()) {
        return false;
    }
    SvNpcData* npcData = &GetGardenPlus()->data.npcData;
    SvNpcDataUnk173A4* a = &npcData->villagers.unk_0x173C6;
    SvNpcDataUnk173A4* b = &npcData->villagers.unk_0x173A0;
    if (!a->Func3097CC() && a->unk_0x16.unk_0x8 != 15 && a->unk_0x16.unk_0x8 != 17) {
        return false;
    }
    if (!b->Func3097CC() && b->unk_0x16.unk_0x8 != 15 && b->unk_0x16.unk_0x8 != 17) {
        return false;
    }
    if (!stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
        return false;
    }
    if (g_Byte0x951155 != 0) {
        return false;
    }
    if (BsNpcMgr::Func699598()) {
        return false;
    }
    const u8 part = event::Func58EE30(time::GetCurrentDate());
    if (event::IsInPartOfDay(part) && part == 5) {
        return false;
    }
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL) {
        return false;
    }
    if (player->unk_0x8F28 < 4) {
        return false;
    }
    if (player->unk_0x8F77.unk_0x9_6) {
        return false;
    }
    SvPlayerUnk8DFA* data = &player->unk_0x8DFA;
    if (data->Func309DC8() && data->unk_0x9 != 3) {
        return false;
    }
    if (event::IsActive(event::EVENT_ID_WEEDING_DAY)) {
        return false;
    }
    if (BsNpcMgr::HasCleaningVisit()) {
        return false;
    }
    AcNpc* npc = m_pNpc;
    if (npc != NULL && player->filledWithFF.villagerIds[4] == npc->m_Info.villager.id) {
        return false;
    }
    const s8 hour = time::GetCurrentDate()->hour;
    if (hour < 6 || hour >= 22) {
        return false;
    }
    s32 count = 0;
    for (s32 i = 0; i < VILLAGER_NUM; i++) {
        void* other = event::Func300928(npcData->villagers.npcs, i);
        if (other != NULL && Func11A6F0(other)) {
            count++;
        }
    }
    return count > 1;
}

// (inline) a bit of the player's flags by its byte and its number: the original shifts the bit out (lsls), a test of the
// bit field would be a tst
static inline bool IsPlayerFlagBit(const SvPlayer* player, u32 byte, u16 bit)
{
    return (reinterpret_cast<const u8*>(&player->playerFlags)[byte] >> bit) & 1;
}

// (a copy of an inline function; called by BranchApproach) (name is ours)
// 0x00761C8C
bool AcNpcNml::TalkRcpt::Func761C8C(bool flag)
{
    if (!Func762ACC(flag)) {
        return false;
    }
    SvPlayer* player = PlayerGetOwnSvPlayer();
    const u32 saveNo = SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO);
    if (GetGardenPlus()->data.GetPlayerHouse(saveNo)->GetRoomSize(0) < 3) {
        if (player == NULL || !IsPlayerFlagBit(player, 0x15, 4) /* isabelleWallpaperGiftForGettingHouse */) {
            return false;
        }
    }
    AcNpc* npc = m_pNpc;
    if (player == NULL || npc == NULL) {
        return false;
    }
    SvPlayerUnk8DFA* data = &player->unk_0x8DFA;
    if (data->Func309DC8() && data->unk_0x9 != 3) {
        return false;
    }
    const u16 id = npc->m_Info.villager.id;
    if (player->filledWithFF.villagerIds[2] == id) {
        return false;
    }
    SvNpc* svNpc = GetNml(npc)->m_pSvNpc;
    return svNpc != NULL && svNpc->unk_0x250F == 0;
}

// (a copy of an inline function; called by BranchApproach) (name is ours)
// 0x00761D7C
bool AcNpcNml::TalkRcpt::Func761D7C()
{
    if (netgame::IsMultiPlayer() || g_Byte0x951155 != 0) {
        return false;
    }
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL || player->inventory.FindEmptySlot() < 0) {
        return false;
    }
    if (m_pNpc == NULL) {
        return false;
    }
    AcNpcNml* npc = GetNml(m_pNpc);
    NpcNmlRecord* record = npc->m_pRecord;
    if (record == NULL) {
        return false;
    }
    const u8 topic = record->unk_0x24;
    if (Func5BE604(topic) != 5) {
        return false;
    }
    SvNpc* svNpc = npc->m_pSvNpc;
    if (svNpc == NULL) {
        return false;
    }
    const s32 other = GetSickVillager(GetGardenData()->GetNpcData()->villagers.npcs, false);
    const s32 self = npc->m_VillagerIndex;
    if (topic == 8) {
        if (Func51D530(svNpc->unk_0x2516, other, self)) {
            Func51E248(1);
            return true;
        }
        return false;
    }
    for (s32 i = 0; i < VILLAGER_NUM; i++) {
        if (Func51D530(i, other, self)) {
            Func51E248(1);
            return true;
        }
    }
    return false;
}

// (a copy of an inline function; called by BranchApproach) (name is ours)
// 0x00761E98
bool AcNpcNml::TalkRcpt::Func761E98()
{
    SvPlayer* player = SvGetCurrentPlayer();
    const s8 hour = time::GetCurrentDate()->hour;
    if (!player->playerFlags.unk_0x5_2) {
        return false;
    }
    if (hour >= 2 && hour < 6) {
        return false;
    }
    if (!netgame::IsHost()) {
        return false;
    }
    if (Func51D33C() != 0 && event::IsActive(event::EVENT_ID_HALLOWEEN)) {
        return false;
    }
    if (event::IsActive(event::EVENT_ID_APRIL_FOOLS_DAY)) {
        return false;
    }
    if (m_pNpc == NULL) {
        return false;
    }
    NpcNmlRecord* record = GetNml(m_pNpc)->m_pRecord;
    if (record == NULL) {
        return false;
    }
    if (!stage::IsKind(stage::KIND_NPC_HOUSE, stage::GetCurrent())) {
        return true;
    }
    return (record->unk_0x44 & 0x18) == 0;
}

// 0x00761F68 slot 0x144 | slot 0x2C of script::IFlowRecept
// 0x00773FD0 (thunk)
bool AcNpcNml::TalkRcpt::vf_0x2C(script::WordFix<33>* word)
{
    if (m_pNpc == NULL) {
        return false;
    }
    SvNpc* npc = static_cast<AcNpcNml*>(m_pNpc)->m_pSvNpc;
    if (npc == NULL) {
        return false;
    }
    static_cast<script::IWord*>(word)->Copy(
        script::WordCPtrSv(npc->catchphrase, sizeof(npc->catchphrase) / sizeof(npc->catchphrase[0])));
    return true;
}

// 0x00761FE8 slot 0x14C | slot 0x34 of script::IFlowRecept
// 0x00774048 (thunk)
bool AcNpcNml::TalkRcpt::vf_0x34(script::WordFix<33>* word)
{
    const SvNpcHomeHistory* history = FindHomeHistoryOf(this);
    if (history == NULL) {
        return true;
    }
    static_cast<script::IWord*>(word)->Copy(
        script::WordCPtrSv(history->unk_0x2E, sizeof(history->unk_0x2E) / sizeof(history->unk_0x2E[0])));
    return true;
}

// 0x00762090 slot 0x140 | slot 0x20 of script::IFlowRecept
// 0x00762088 (thunk)
void AcNpcNml::TalkRcpt::OnStartMessage(sead::FixedSafeString<32>* file)
{
    // 0x009856F4 (guard 0x0094E97C)
    static sead::FixedSafeString<4> s_Prefix("BO_");
    if (file == NULL || file->compare(s_Prefix, PREFIX_LENGTH) != 0) {
        return;
    }
    // "<code>_" and the rest of the name
    sead::FixedSafeString<32> format("%s_");
    format.append(file->getPart(s_Prefix.getLength()), -1);
    const u32 personality = GetPersonality();
    if (personality >= PERSONALITY_NUM) {
        return;
    }
    file->format(format.getCString(), s_PersonalityCodes[personality]);
    if (m_pNpc == NULL) {
        return;
    }
    AcNpcNml* partner = static_cast<AcNpcNml*>(m_pNpc)->m_pPartner;
    if (partner == NULL) {
        return;
    }
    // a talk of three: the end "3P_Bo" becomes the code of the partner
    // 0x00985704 (guard 0x0094E980)
    static sead::FixedSafeString<6> s_PartnerSuffix("3P_Bo");
    s32 index = -1;
    const s32 length = s_PartnerSuffix.getLength();
    for (s32 i = format.getLength() - length; i >= 0; i--) {
        if (sead::SafeStringBase<char>(format.getCString() + i).compare(s_PartnerSuffix, length) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        return;
    }
    format.trimEnd(s_PartnerSuffix.getLength());
    const u32 partnerPersonality = Func2FE510(partner->m_pSvNpc);
    format.append(sead::SafeStringBase<char>("3P_%s"), -1);
    file->format(format.getCString(), s_PersonalityCodes[personality], s_PartnerPersonalityCodes[partnerPersonality]);
}

// 0x007628F0 slot 0x148 | slot 0x30 of script::IFlowRecept
// 0x007740F0 (thunk)
bool AcNpcNml::TalkRcpt::vf_0x30(script::WordFix<33>* word)
{
    const SvNpcHomeHistory* history = FindHomeHistoryOf(this);
    if (history == NULL) {
        return false;
    }
    static_cast<script::IWord*>(word)->Copy(
        script::WordCPtrSv(history->unk_0x50, sizeof(history->unk_0x50) / sizeof(history->unk_0x50[0])));
    return true;
}

// (a copy of an inline function; called by BranchApproach) whether the villager asks for the time capsule (not during
// an event; name is ours)
// 0x00762990
bool AcNpcNml::TalkRcpt::Func762990()
{
    if (netgame::IsMultiPlayer()) {
        return false;
    }
    AcNpc* npc = m_pNpc;
    if (npc == NULL) {
        return false;
    }
    const u8 event = Func3189EC();
    switch (event) {
    case event::EVENT_ID_FISHING_TOURNEY:
    case event::EVENT_ID_BUG_OFF:
        if (event::IsAfterEnd(event, time::GetCurrentDate())) {
            return false;
        }
        // fall through
    case event::EVENT_ID_HALLOWEEN:
    case event::EVENT_ID_TOY_DAY:
    case event::EVENT_ID_HARVEST_FESTIVAL:
    case event::EVENT_ID_COUNTDOWN:
    case event::EVENT_ID_FIREWORKS_SHOW:
    case event::EVENT_ID_FESTIVALE:
        if (Func309C6C(event, time::GetCurrentDate())) {
            return false;
        }
        break;
    }
    if (FindBirthdayVillager(GetNml(npc)->m_VillagerIndex) >= 0) {
        return false;
    }
    AcNpcNml* nml = GetNml(m_pNpc);
    SvTimeCapsuleList* capsules = &GetGardenPlus()->data.npcData.villagers.unk_0x17448;
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (Func757254(capsules, nml, player)) {
        return false;
    }
    if (!Func75739C(capsules, player)) {
        return false;
    }
    return Func71E954(player->letters) >= 0;
}

// (a copy of an inline function) (name is ours)
// 0x00762ACC
bool AcNpcNml::TalkRcpt::Func762ACC(bool flag)
{
    if (netgame::IsMultiPlayer()) {
        return false;
    }
    if (!flag) {
        SvNpcDataUnk1764E* data = &GetGardenPlus()->data.npcData.villagers.unk_0x173EC.unk_0x46;
        if (data->Func309DC8() && data->unk_0x9 < 4) {
            return false;
        }
    }
    BsNpcMgr* mgr = BsNpcMgr::s_pInstance;
    if (flag) {
        if (mgr != NULL && mgr->IsPlayerInUnknownRects()) {
            return false;
        }
        if (Func22A20C() > 0) {
            return false;
        }
    }
    if (!stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
        return false;
    }
    bool isBusy = true;
    if (!BsNpcMgr::Func699598()) {
        const u8 part = event::Func58EE30(time::GetCurrentDate());
        if (!event::IsInPartOfDay(part) || part != 5) {
            isBusy = false;
        }
    }
    if (isBusy || g_Byte0x951155 != 0) {
        return false;
    }
    const s8 hour = time::GetCurrentDate()->hour;
    return hour >= 6 && hour < 18;
}

// 0x00762BE8 slot 0x118 | virtual slot, introduced by NpcTalkRecept
u32 AcNpcNml::TalkRcpt::GetVoice()
{
    return s_PersonalityVoices[GetPersonality()];
}

// (the this is unused) the message about the outfit of the player: the best matching row of s_OutfitParts among the
// topics of the personality (a random one of equally good rows; a new tops must differ from the last one the villager
// commented, history->unk_0xEE: the message for the same row again); g_NpcNmlTalkValues.unk_0x8 = the row (name is ours)
// 0x00762C64
bool AcNpcNml::TalkRcpt::Func762C64(s32* index, SvNpc* npc, SvNpcHomeHistory* history)
{
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (index == NULL || npc == NULL || history == NULL || player == NULL) {
        return false;
    }
    const u32 personality = Func2FE510(npc);
    if (personality >= 8) {
        return false;
    }
    const OutfitTopic* topic = s_OutfitTopics[personality];
    if (topic == NULL) {
        return false;
    }
    const u16 lastRow = history->unk_0xEE;
    const SvFgName lastTops(npc->shirt);
    const SvPlayerOutfit* outfit = &player->playerAppearance.playerOutfit;
    const SvFgName parts[6] = {*outfit->GetHat(), *outfit->GetAccessory(), *outfit->GetTopWear(),
                               *outfit->GetShownBottomWear(), *outfit->GetShownSocks(), *outfit->GetShoes()};
    const s32 count = s_OutfitTopicCounts[personality];
    u32 sameCount = 0;
    s32 best = 0;
    bool isFound = false;
    for (s32 i = 0; i < count; i++, topic++) {
        const u16* row = s_OutfitParts[topic->row];
        s32 matches = 0;
        s32 k;
        for (k = 0; k < 6; k++) {
            if (row[k] != SvFgName::NAME_EMPTY && !parts[k].IsName(row[k])) {
                break;
            }
            if (k == 2 && Func2FE704(&lastTops, &parts[2])) {
                break;
            }
            if (row[k] != SvFgName::NAME_EMPTY) {
                matches++;
            }
        }
        if (k < 6) {
            continue;
        }
        if (matches > best) {
            sameCount = 0;
            best = matches;
        } else if (matches != best) {
            continue;
        } else {
            sameCount++;
            if (Func2FF638(sameCount) != 0) {
                continue;
            }
        }
        isFound = true;
        *index = topic->row == lastRow ? topic->messageAgain : topic->message;
        g_NpcNmlTalkValues.unk_0x8 = topic->row;
    }
    return isFound;
}

// 0x00762F7C (name is ours)
u32 AcNpcNml::TalkRcpt::GetPersonality() const
{
    if (m_pNpc != NULL) {
        const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(m_pNpc->m_Info.villager.id);
        if (entry != NULL && (entry->kinds >> 4) < PERSONALITY_NUM) {
            return entry->kinds >> 4;
        }
    }
    return 0;
}
