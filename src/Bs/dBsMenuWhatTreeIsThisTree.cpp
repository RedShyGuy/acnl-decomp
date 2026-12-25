#include "Bs/dBsMenuWhatTreeIsThisTree.h"

#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "event/event_Extern.h"
#include "font/dMgr.h"
#include "netgame/netgame_Api.h"
#include "nn/svc/svc_Api.h"
#include "Other/dPWorkList.h"
#include "sead/seadHeap.h"
#include "script/dScriptExtern.h"
#include "script/dSysTreeLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordFix.h"
#include "script/dWordNumDigit.h"
#include "ssys/ma/dAllocator.h"
#include "ssys/ma/lyt/lyt_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvPlayer.h"

namespace {
// the command cache size of the layouts of the lines
const u32 CMD_CACHE_SIZE = 0x3000;
// the layer of the layouts
const u8 LAYER = 130;
// m_Distance below it: the next line
const f32 NEXT_LINE_DISTANCE = 0.1f;
// the most visitors the counter shows
const u32 VISITOR_NUM_MAX = 1000;
} // namespace

// 0x00854C88
const BsMenuWhatTreeIsThisTree::Info BsMenuWhatTreeIsThisTree::s_StateInfos[5] = {
    {"RollLandData", &BsMenuWhatTreeIsThisTree::Trans_RollLandData, &BsMenuWhatTreeIsThisTree::State_RollLandData},
    {"RollHistory", &BsMenuWhatTreeIsThisTree::Trans_RollHistory, &BsMenuWhatTreeIsThisTree::State_RollHistory},
    {"RollWait", &BsMenuWhatTreeIsThisTree::Trans_RollWait, &BsMenuWhatTreeIsThisTree::State_RollWait},
    {"StartLicence", &BsMenuWhatTreeIsThisTree::Trans_StartLicence, &BsMenuWhatTreeIsThisTree::State_StartLicence},
    {"Idle", &BsMenuWhatTreeIsThisTree::Trans_Idle, &BsMenuWhatTreeIsThisTree::State_Idle},
};

// 0x0095109C
BsMenuWhatTreeIsThisTree::Spacing BsMenuWhatTreeIsThisTree::s_Spacing = {23.0f, 23.0f, 60.0f};

inline void BsMenuWhatTreeIsThisTree::StartHeading(const script::IWord* word)
{
    RollTextDate& heading = m_Headings[FindIdleHeading()];
    heading.SetText(word);
    heading.Change(&RollText::State_Move);
    heading.SetY(RollText::START_Y);
}

inline void BsMenuWhatTreeIsThisTree::StartLine(const script::IWord* word, f32 y)
{
    RollTextHistory& line = m_Lines[FindIdleLine()];
    line.SetText(word);
    line.Change(&RollText::State_Move);
    line.SetY(y);
}

inline void BsMenuWhatTreeIsThisTree::AddLabelLine(u32 label)
{
    script::WordFix<RollTextHistory::TEXT_LENGTH> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_Tree", label, 0);
    script::UiMgr::s_pInstance->End();
    AddLine(&text);
}

// 0x0033AF00 (name is ours)
void BsMenuWhatTreeIsThisTree::RollResidents()
{
    if (m_SubStep == 0) {
        script::WordFix<RollTextDate::TEXT_LENGTH> heading;
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->ReadWord(&heading, "SYS_Tree", SYS_TREE_RESIDENTS, 0);
        script::UiMgr::s_pInstance->End();
        StartHeading(&heading);
        m_Distance += s_Spacing.heading;
        m_SubStep++;
        return;
    }
    if (m_PlayerIndex < PLAYER_NUM) {
        const u32 mayor = event::Func302218(&GetGardenData()->players);
        for (s32 i = m_PlayerIndex; i < PLAYER_NUM; i++) {
            m_PlayerIndex = i + 1;
            if (static_cast<u8>(i) == mayor) {
                continue;
            }
            SvPlayer* player = SvGetPlayer(static_cast<PlayerSaveNumber>(i & 0xFF));
            // (the original tests the id before the pointer)
            if (!(player->playerInfo.IsValid() && player != NULL)) {
                continue;
            }
            script::WordFix<9> name;
            Func56DE5C(&name, 4);
            MakePlayerName(&name, player->playerInfo.playerData.playerName, player->playerInfo.playerData.gender & 1);
            script::WordFix<RollTextHistory::TEXT_LENGTH> text;
            script::UiMgr::s_pInstance->Begin(NULL);
            script::UiMgr::s_pInstance->GetPhrase()->SetWord2B4(name, 0);
            script::UiMgr::s_pInstance->ReadWord(&text, "SYS_Tree", SYS_TREE_PLAYER_NAME, 0);
            script::UiMgr::s_pInstance->End();
            StartLine(&text, RollText::START_Y);
            m_SubStep++;
            m_Distance += s_Spacing.line;
            return;
        }
    }
    for (s32 i = m_VillagerIndex; i < VILLAGER_NUM; i++) {
        SvNpc* npc = static_cast<SvNpc*>(event::Func300928(GetGardenPlus()->data.npcData.villagers.npcs, i));
        if (npc == NULL) {
            continue;
        }
        const u8* table = event::g_UnknownA84AEC.table;
        const u16 id = npc->npc.villagerId;
        const u8* info = table != NULL && id < 399 ? table + id * 34 : NULL;
        if (!(npc->Func2FE4C0() && info != NULL)) {
            continue;
        }
        if (!Func312888(npc)) {
            continue;
        }
        script::WordFix<RollTextHistory::TEXT_LENGTH> text;
        script::WordFix<9> name;
        Func56E310(&name, npc);
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->GetPhrase()->SetWord2B8(name, 0);
        script::UiMgr::s_pInstance->ReadWord(&text, "SYS_Tree", SYS_TREE_VILLAGER_NAME, 0);
        script::UiMgr::s_pInstance->End();
        StartLine(&text, RollText::START_Y);
        m_VillagerIndex = i + 1;
        m_SubStep++;
        m_Distance += s_Spacing.line;
        return;
    }
    m_Step++;
    m_SubStep = 0;
    m_Distance += s_Spacing.group - s_Spacing.line;
}

// 0x0033B7C4 (name is ours)
void BsMenuWhatTreeIsThisTree::RollTown()
{
    script::WordFix<9> town;
    GetTownName(&town);
    script::WordFix<RollTextHistory::TEXT_LENGTH> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->GetPhrase()->SetWord2B4(town, 0);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_Tree", SYS_TREE_TOWN, 0);
    script::UiMgr::s_pInstance->End();
    StartLine(&text, RollText::START_Y);
    m_Distance = s_Spacing.group;
    m_Step++;
    m_SubStep = 0;
}

// 0x0033B8FC (name is ours)
void BsMenuWhatTreeIsThisTree::RollHistoryTitle()
{
    script::WordFix<9> town;
    GetTownName(&town);
    script::WordFix<100> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->GetPhrase()->SetWord2B4(town, 0);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_Tree", SYS_TREE_HISTORY_TITLE, 0);
    script::UiMgr::s_pInstance->End();
    StartLine(&text, RollText::START_Y);
    m_Step++;
    m_SubStep = 0;
    m_Distance = s_Spacing.group;
}

// 0x0033BA8C (name from the state table)
void BsMenuWhatTreeIsThisTree::State_Idle()
{
    // empty (in the original too)
}

// 0x0033BA90 (name from the state table)
void BsMenuWhatTreeIsThisTree::Trans_Idle()
{
    // empty (in the original too)
}

// 0x0033BA94 (name is ours)
void BsMenuWhatTreeIsThisTree::RollMayor()
{
    {
        script::WordFix<RollTextDate::TEXT_LENGTH> heading;
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->ReadWord(&heading, "SYS_Tree", SYS_TREE_MAYOR, 0);
        script::UiMgr::s_pInstance->End();
        StartHeading(&heading);
    }
    SvPlayer* mayor = Func27AC0C(&GetGardenData()->players);
    script::WordFix<9> name;
    Func56DE5C(&name, 4);
    MakePlayerName(&name, mayor->playerInfo.playerData.playerName, mayor->playerInfo.playerData.gender & 1);
    script::WordFix<RollTextHistory::TEXT_LENGTH> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->GetPhrase()->SetWord2B4(name, 0);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_Tree", SYS_TREE_MAYOR_NAME, 0);
    script::UiMgr::s_pInstance->End();
    AddLine(&text);
    m_Step++;
    m_SubStep = 0;
}

// 0x0033BD34 (name is ours)
void BsMenuWhatTreeIsThisTree::AddLine(const script::IWord* word)
{
    StartLine(word, RollText::START_Y - s_Spacing.heading);
    m_Distance = s_Spacing.group + s_Spacing.heading;
}

// 0x0033BDB0 (name is ours)
void BsMenuWhatTreeIsThisTree::RollMayorTookOffice()
{
    SvPlayer* mayor = Func27AC0C(&GetGardenData()->players);
    AddDate(reinterpret_cast<const SvDate*>(&mayor->yearRegistered));
    script::WordFix<9> name;
    Func56DE5C(&name, 4);
    MakePlayerName(&name, mayor->playerInfo.playerData.playerName, mayor->playerInfo.playerData.gender & 1);
    script::WordFix<RollTextHistory::TEXT_LENGTH> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->GetPhrase()->SetWord2B4(name, 0);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_Tree", SYS_TREE_MAYOR_TOOK_OFFICE, 0);
    script::UiMgr::s_pInstance->End();
    AddLine(&text);
    m_Step++;
    m_SubStep = 0;
}

// 0x0033BF40 (name from the state table)
void BsMenuWhatTreeIsThisTree::State_RollWait()
{
    for (s32 i = 0; i < LINE_NUM; i++) {
        if (!m_Lines[i].IsIdle()) {
            return;
        }
    }
    for (s32 i = 0; i < HEADING_NUM; i++) {
        if (!m_Headings[i].IsIdle()) {
            return;
        }
    }
    ChangeInline(&BsMenuWhatTreeIsThisTree::State_StartLicence);
}

// 0x0033C110 (name from the state table)
void BsMenuWhatTreeIsThisTree::Trans_RollWait()
{
    // empty (in the original too)
}

// 0x0033C114 (name from the state table)
void BsMenuWhatTreeIsThisTree::State_RollHistory()
{
    if (!(m_Distance < NEXT_LINE_DISTANCE)) {
        return;
    }
    SvTownHistory* history = &GetGardenPlus()->data.townData.history;
    if (m_Step >= history->count) {
        RollVisitors();
        ChangeInline(&BsMenuWhatTreeIsThisTree::State_RollWait);
        return;
    }
    const SvTownHistory::Entry* entry = history->GetEntry(m_Step);
    m_Step++;
    // (the result is not used, in the original too)
    FindIdleLine();
    AddDate(&entry->date);
    switch (entry->kind) {
    case SvTownHistory::KIND_PLAYER_MOVED_IN: {
        SvPlayer* player = SvGetPlayer(static_cast<PlayerSaveNumber>(static_cast<u8>(entry->index)));
        script::WordFix<9> name;
        Func56DE5C(&name, 4);
        MakePlayerName(&name, player->playerInfo.playerData.playerName, player->playerInfo.playerData.gender & 1);
        script::WordFix<RollTextHistory::TEXT_LENGTH> text;
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->GetPhrase()->SetWord2B4(name, 0);
        script::UiMgr::s_pInstance->ReadWord(&text, "SYS_Tree", SYS_TREE_PLAYER_MOVED_IN, 0);
        script::UiMgr::s_pInstance->End();
        AddLine(&text);
        return;
    }
    case SvTownHistory::KIND_VILLAGER_MOVED_IN: {
        SvNpc* npc = static_cast<SvNpc*>(event::Func300928(GetGardenPlus()->data.npcData.villagers.npcs, entry->index));
        if (npc != NULL) {
            // (the result is not used, in the original too)
            npc->Func2FE4C0();
        }
        script::WordFix<RollTextHistory::TEXT_LENGTH> text;
        script::WordFix<9> name;
        Func56E310(&name, npc);
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->GetPhrase()->SetWord2B8(name, 0);
        script::UiMgr::s_pInstance->ReadWord(&text, "SYS_Tree", SYS_TREE_VILLAGER_MOVED_IN, 0);
        script::UiMgr::s_pInstance->End();
        AddLine(&text);
        return;
    }
    case SvTownHistory::KIND_POLICE_STATION:
        AddLabelLine(SYS_TREE_OPENED_POLICE_STATION);
        return;
    case SvTownHistory::KIND_ROOST:
        AddLabelLine(SYS_TREE_OPENED_ROOST);
        return;
    case SvTownHistory::KIND_RESET_CENTER:
        AddLabelLine(SYS_TREE_OPENED_RESET_CENTER);
        return;
    case SvTownHistory::KIND_FORTUNE_TELLER:
        AddLabelLine(SYS_TREE_OPENED_FORTUNE_TELLER);
        return;
    case SvTownHistory::KIND_DREAM_SUITE:
        AddLabelLine(SYS_TREE_OPENED_DREAM_SUITE);
        return;
    case SvTownHistory::KIND_CLUB_LOL:
        AddLabelLine(SYS_TREE_OPENED_CLUB_LOL);
        return;
    case SvTownHistory::KIND_MUSEUM_2F:
        AddLabelLine(SYS_TREE_OPENED_MUSEUM_2F);
        return;
    case SvTownHistory::KIND_TT_MART:
        AddLabelLine(SYS_TREE_OPENED_TT_MART);
        return;
    case SvTownHistory::KIND_SUPER_TT:
        AddLabelLine(SYS_TREE_OPENED_SUPER_TT);
        return;
    case SvTownHistory::KIND_TIY:
        AddLabelLine(SYS_TREE_OPENED_TIY);
        return;
    case SvTownHistory::KIND_TT_EMPORIUM:
        AddLabelLine(SYS_TREE_OPENED_TT_EMPORIUM);
        return;
    case SvTownHistory::KIND_GARDEN_SHOP:
        AddLabelLine(SYS_TREE_OPENED_GARDEN_SHOP);
        return;
    case SvTownHistory::KIND_KICKS:
        AddLabelLine(SYS_TREE_OPENED_KICKS);
        return;
    case SvTownHistory::KIND_SHAMPOODLE:
        AddLabelLine(SYS_TREE_OPENED_SHAMPOODLE);
        return;
    default: {
        // a completed public works project
        script::WordFix<RollTextHistory::TEXT_LENGTH> text;
        const u8 structure = history->GetStructureOfKind(entry->kind);
        script::WordFix<38> name;
        Func56E4B4(&name, structure);
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->GetPhrase()->SetWord2CC(name, 0);
        script::UiMgr::s_pInstance->ReadWord(&text, "SYS_Tree", SYS_TREE_PROJECT_COMPLETED, 0);
        script::UiMgr::s_pInstance->End();
        AddLine(&text);
        return;
    }
    }
}

// 0x0033CBEC (name from the state table)
void BsMenuWhatTreeIsThisTree::Trans_RollHistory()
{
    m_Step = 0;
}

// 0x0033CC00 (name from the state table)
void BsMenuWhatTreeIsThisTree::State_RollLandData()
{
    if (m_Step > STEP_MAYOR_TOOK_OFFICE) {
        ChangeInline(&BsMenuWhatTreeIsThisTree::State_RollHistory);
        return;
    }
    if (!(m_Distance < NEXT_LINE_DISTANCE)) {
        return;
    }
    switch (m_Step) {
    case STEP_TOWN:
        RollTown();
        break;
    case STEP_MAYOR:
        RollMayor();
        break;
    case STEP_RESIDENTS:
        RollResidents();
        break;
    case STEP_HISTORY_TITLE:
        RollHistoryTitle();
        break;
    case STEP_MAYOR_TOOK_OFFICE:
        RollMayorTookOffice();
        break;
    }
}

// 0x0033CD90 (name from the state table)
void BsMenuWhatTreeIsThisTree::State_StartLicence()
{
    if (m_Licence.IsIdle()) {
        BsMenuMgr::s_IsCreditsEnd = 1;
        StopSelf();
    }
    m_Licence.Calc();
}

// 0x0033CE04 (name from the state table)
void BsMenuWhatTreeIsThisTree::Trans_RollLandData()
{
    m_Step = 0;
}

// 0x0033CE18 (name from the state table)
void BsMenuWhatTreeIsThisTree::Trans_StartLicence()
{
    m_Licence.ChangeInline(&RollTextLicence::State_In);
}

// 0x0033CF38 (name is ours)
void BsMenuWhatTreeIsThisTree::RollVisitors()
{
    {
        script::WordFix<RollTextDate::TEXT_LENGTH> heading;
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->ReadWord(&heading, "SYS_Tree", SYS_TREE_VISITORS, 0);
        script::UiMgr::s_pInstance->End();
        StartHeading(&heading);
    }
    script::WordFix<RollTextHistory::TEXT_LENGTH> text;
    u32 count = GetGardenPlus()->data.townData.townFlags.visitCount;
    if (netgame::IsMultiplePlayer()) {
        // the players here count too
        count = count + netgame::GetPlayerCount() - 1;
    }
    SysTreeLabel label = SYS_TREE_VISITOR_COUNT;
    if (count > VISITOR_NUM_MAX) {
        count = VISITOR_NUM_MAX;
        label = SYS_TREE_VISITOR_COUNT_MAX;
    }
    script::WordNumDigit number;
    number.Func312CD4(count, 10, 10, 4);
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->GetPhrase()->SetTag4_6(number, 0);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_Tree", label, 0);
    script::UiMgr::s_pInstance->End();
    StartLine(&text, RollText::START_Y - s_Spacing.heading);
}

// 0x0033D1B8 slot 0x30 (name after libgarden)
oml::framework::Result BsMenuWhatTreeIsThisTree::Draw()
{
    for (s32 i = 0; i < LINE_NUM; i++) {
        m_Lines[i].Draw();
    }
    for (s32 i = 0; i < HEADING_NUM; i++) {
        m_Headings[i].Draw();
    }
    m_Licence.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0033D220 slot 0x0C (name after libgarden)
oml::framework::Result BsMenuWhatTreeIsThisTree::Initialize()
{
    if (!m_Reader.ReadArc("Layout/credit/credit.arc")) {
        return oml::framework::RESULT_RETRY;
    }
    // (the results are not used, in the original too)
    ssys::ma::lyt::GetAllocator()->m_pHeap->getFreeSize();
    ssys::ma::lyt::GetAllocator()->m_pHeap->getMaxAllocatableSize(4);
    ssys::ma::lyt::GetDeviceAllocator()->m_pHeap->getFreeSize();
    ssys::ma::lyt::GetDeviceAllocator()->m_pHeap->getMaxAllocatableSize(4);
    font::Mgr* fonts = font::Mgr::s_pInstance;
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                   fonts->GetFont(font::GARDEN_MSG_16));
    for (s32 i = 0; i < LINE_NUM; i++) {
        RollTextHistory& line = m_Lines[i];
        line.m_Layout.SetArcResAccReader(&m_Reader);
        line.m_Layout.Build("crdt_history.bclyt", NULL, CMD_CACHE_SIZE);
        line.m_Layout.SetLayer(LAYER);
        line.m_FadeOutAnim.Initialize("crdt_history_fade_out.bclan", &m_Reader);
        const char* const names[] = {"T_name_00", "T_name_01"};
        for (s32 j = 0; j < 2; j++) {
            line.SetTextBoxes(j, line.m_Layout.FindTextBox(names[j]), NULL);
        }
        line.m_Layout.BindAnimation(&line.m_FadeOutAnim, line.m_Layout.FindGroup("G_name_00"), false);
        line.StartStates();
    }
    for (s32 i = 0; i < HEADING_NUM; i++) {
        RollTextDate& heading = m_Headings[i];
        heading.m_Layout.SetArcResAccReader(&m_Reader);
        heading.m_Layout.Build("crdt_time.bclyt", NULL, CMD_CACHE_SIZE);
        heading.m_Layout.SetLayer(LAYER);
        heading.m_FadeOutAnim.Initialize("crdt_time_fade_out.bclan", &m_Reader);
        const char* const names[] = {"T_credit_00", "T_credit_01"};
        for (s32 j = 0; j < 2; j++) {
            heading.SetTextBoxes(j, heading.m_Layout.FindTextBox(names[j]), NULL);
        }
        heading.m_Layout.BindAnimation(&heading.m_FadeOutAnim, heading.m_Layout.FindGroup("G_credit_00"), false);
        heading.StartStates();
    }
    m_Licence.Initialize(&m_Reader);
    RollText::s_Speed = 0.8f;
    RollText::s_FadeOutY = 101.0f;
    BsMenuMgr::s_IsCreditsEnd = 0;
    m_StartTick = nn::svc::GetSystemTick();
    m_FrameCount = 0;
    Start("BsMenuWhatTreeIsThisTree", s_StateInfos, 5);
    return oml::framework::RESULT_SUCCESS;
}

// 0x0033D5A8 slot 0x24 (name after libgarden)
oml::framework::Result BsMenuWhatTreeIsThisTree::Calc()
{
    if (BsMenuMgr::s_IsCreditsEnd) {
        StopSelf();
    }
    Call();
    for (s32 i = 0; i < LINE_NUM; i++) {
        m_Lines[i].Calc();
    }
    for (s32 i = 0; i < HEADING_NUM; i++) {
        m_Headings[i].Calc();
    }
    m_FrameCount++;
    m_Distance -= RollText::s_Speed;
    return oml::framework::RESULT_SUCCESS;
}

// 0x0033D6CC slot 0x18 (name after libgarden)
oml::framework::Result BsMenuWhatTreeIsThisTree::Finalize()
{
    m_Reader.Clear();
    for (s32 i = 0; i < LINE_NUM; i++) {
        m_Lines[i].Finalize();
    }
    for (s32 i = 0; i < HEADING_NUM; i++) {
        m_Headings[i].Finalize();
    }
    m_Licence.Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0033D73C (name is ours)
void BsMenuWhatTreeIsThisTree::AddDate(const SvDate* date)
{
    script::WordFix<RollTextDate::TEXT_LENGTH> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->GetPhrase()->SetTag4_13(date->year, 0);
    script::UiMgr::s_pInstance->GetPhrase()->SetMonth(date->month, 0);
    script::UiMgr::s_pInstance->GetPhrase()->SetDay(date->day, 0);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_Tree", SYS_TREE_DATE, 0);
    script::UiMgr::s_pInstance->End();
    StartHeading(&text);
}

// 0x0033D89C (name after the RTTI)
BsMenuWhatTreeIsThisTree::BsMenuWhatTreeIsThisTree()
    : m_Distance(0.0f), m_StartTick(nn::svc::GetSystemTick()), m_FrameCount(0), m_Step(0), m_SubStep(0),
      m_PlayerIndex(0), m_VillagerIndex(0)
{
}

// 0x0033DAA0 (name after the RTTI)
// 0x0033D9EC (deleting dtor)
// 0x00777F44 (thunk)
// 0x00777E90 (deleting thunk)
BsMenuWhatTreeIsThisTree::~BsMenuWhatTreeIsThisTree()
{
    // (only the members are destroyed)
}

// 0x0072668C
s32 BsMenuWhatTreeIsThisTree::FindIdleLine() const
{
    for (s32 i = 0; i < LINE_NUM; i++) {
        if (m_Lines[i].IsIdle()) {
            return i;
        }
    }
    return -1;
}
