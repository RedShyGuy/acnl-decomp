#include "Other/dObjTalkRecept.h"
#include "Bs/dBsBalloonChatExtern.h"
#include "Bs/dBsMenuMain.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsTimeBelWindow.h"
#include "demo/demo_Api.h"
#include "event/event_Extern.h"
#include "libms/FlowNodeEvent.h"
#include "Other/dOrderList.h"
#include "Other/dPWorkList.h"
#include "script/dFlowSeq.h"
#include "script/dFlowSystem.h"
#include "script/dMgr.h"
#include "script/dScriptExtern.h"
#include "script/dStrMgr.h"
#include "script/dTalkPhrase.h"
#include "script/dTalkSystem.h"
#include "script/dWordNumDigit.h"
#include "script/dWordRes.h"
#include "Search/dSearchCand.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvPersonalId.h"

namespace {

// the format of the numbers (WordNumDigit::Func312CD4, as in NpcTalkRecept)
const u32 NUMBER_ARG_3 = 4;

} // namespace

inline script::TalkPhrase* ObjTalkRecept::GetPhrase() const
{
    return ITalkRecept::GetOwner() != NULL ? ITalkRecept::GetOwner()->GetPhrase() : NULL;
}

// 0x0023B374 slot 0xFC
void ObjTalkRecept::vf_0xFC()
{
    // empty (in the original too)
}

// 0x0023B378 slot 0x10C | slot 0x10 of script::IFlowRecept
// 0x0077364C (thunk)
s32 ObjTalkRecept::OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = IFlowRecept::OnEvent(flow, node);
    if (result != RESULT_NONE) {
        return result;
    }
    if (node.GetId() == EVENT_MONEY) {
        if (node.GetParam() != 0) {
            if (m_Flags.Test(FLAG_MONEY)) {
                m_Flags.Set(FLAG_MONEY, false);
                BsTimeBelWindow::HideMoney();
            }
        } else if (!BsTimeBelWindow::IsMoneyShown()) {
            m_Flags.Set(FLAG_MONEY, true);
            BsTimeBelWindow::ShowMoney(BsTimeBelWindow::MONEY_KIND_INVENTORY);
        }
        result = RESULT_DONE;
    }
    return result;
}

// (inline) the message or the flow starts
inline void ObjTalkRecept_StartTalk(ObjTalkRecept* recept)
{
    script::Mgr* mgr = script::Mgr::s_pInstance;
    if (recept->IFlowRecept::m_File.isEmpty()) {
        mgr->GetTalk()->SetRecept(recept);
        recept->ITalkRecept::GetOwner()->Next(true);
        recept->m_Flags.Set(ObjTalkRecept::FLAG_TALKING, true);
    } else {
        script::TalkSystem* talk = mgr->GetTalk();
        mgr->GetFlow()->SetRecept(recept, talk);
        recept->IFlowRecept::GetOwner()->Start(NULL, NULL);
    }
}

// 0x0023B420 (name is ours)
void ObjTalkRecept::StartTalk()
{
    ObjTalkRecept_StartTalk(this);
    OnStartTalk();
}

// 0x0023B4D8 slot 0x118 (name is ours)
void ObjTalkRecept::ReleaseTalk()
{
    script::Mgr* mgr = script::Mgr::s_pInstance;
    if (IFlowRecept::GetOwner() != NULL) {
        mgr->GetFlow()->ReleaseRecept();
    } else {
        mgr->GetTalk()->ReleaseRecept();
    }
}

// 0x0023B524 (name is ours)
void ObjTalkRecept::BeginAndStartTalk()
{
    BeginTalk();
    SetupTalk();
    ObjTalkRecept_StartTalk(this);
    OnStartTalk();
}

// 0x0023B5FC (name is ours)
bool ObjTalkRecept::SetNumberWord(s32 value, u32 index, u32 a, u32 b)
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

// 0x0023B690 (name is ours)
bool ObjTalkRecept::SetStringWord(const char* name, s32 number, u32 index, u32 subIndex)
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

// 0x0023B720 (name is ours)
bool ObjTalkRecept::SetWord(const script::IWord& word, u32 index, u32 subIndex)
{
    script::TalkPhrase* phrase = GetPhrase();
    if (phrase == NULL) {
        return false;
    }
    phrase->SetWord2AC(word, index, subIndex);
    return true;
}

// 0x0023B768 slot 0x114 | slot 0x24 of script::IFlowRecept
// 0x007736F0 (thunk)
void ObjTalkRecept::OnFlowEnd()
{
    // empty (in the original too)
}

// 0x0023B76C slot 0xA0
void ObjTalkRecept::OnBegin(u8)
{
    // empty (in the original too)
}

// 0x0023B770 (name is ours)
bool ObjTalkRecept::IsTalking()
{
    if (IFlowRecept::GetOwner() != NULL && !IFlowRecept::GetOwner()->IsFinished()) {
        return true;
    }
    if (m_Flags.Test(FLAG_MESSAGE_WAIT)) {
        return true;
    }
    if (ITalkRecept::GetOwner() == NULL) {
        return false;
    }
    return !ITalkRecept::GetOwner()->IsFinished();
}

// 0x0023B7D0 slot 0x11C (name is ours)
void ObjTalkRecept::OnStartTalk()
{
    // empty (in the original too)
}

// 0x0023B7D4 slot 0x104 (name is ours)
void ObjTalkRecept::SetupTalk()
{
    // empty (in the original too)
}

// 0x0023B7D8 slot 0x108 (name is ours)
void ObjTalkRecept::EndTalk()
{
    if (m_Flags.Test(FLAG_MONEY)) {
        m_Flags.Set(FLAG_MONEY, false);
        BsTimeBelWindow::HideMoney();
    }
}

// 0x0023B804 (name is ours)
void ObjTalkRecept::SetNameString(const char* name, s32 number, u8 mode)
{
    script::StrMgr* strings = script::StrMgr::s_pInstance;
    if (strings == NULL) {
        return;
    }
    script::WordRes word;
    strings->Find(&word, name, number);
    SetName(word, mode);
}

// 0x0023B86C slot 0xA4
void ObjTalkRecept::OnPageEnd(u8)
{
    // empty (in the original too)
}

// 0x0023B870 slot 0x100 (name is ours)
void ObjTalkRecept::BeginTalk()
{
    // empty (in the original too)
}

// 0x0023B874 slot 0x9C
void ObjTalkRecept::OnMessageStart(script::TalkLabel* message)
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
        for (s32 i = 0; i < num; i++) {
            attribute = script::TalkAttribute(talk, i);
            if (attribute.IsRandom() && attribute.IsHour(talk) && attribute.IsDay(talk) && attribute.IsMonth(talk) &&
                (m_pTextFilter == NULL || m_pTextFilter(&attribute, i))) {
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
    m_Flags.Set(FLAG_MESSAGE_WAIT, false);
}

// 0x0023BA3C (name is ours)
bool ObjTalkRecept::SetNumberWord(s32 value, u32 index, u32 digits)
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

// 0x0023BAC0 slot 0xAC
void ObjTalkRecept::OnEnd()
{
    // empty (in the original too)
}

// 0x0023BAC4 slot 0x98
void ObjTalkRecept::OnMessage(script::TalkLabel*)
{
    // empty (in the original too)
}

// 0x0023BAC8 (name is ours)
bool ObjTalkRecept::SetPublicWorkName(u8 publicWork, u32 index)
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

// 0x0023BBA8 (name is ours)
bool ObjTalkRecept::SetItemWord(const SvFgName* item, u32 index)
{
    script::TalkPhrase* phrase = GetPhrase();
    if (phrase == NULL) {
        return false;
    }
    phrase->SetWord2C0(script::WordFix<33>(*item, NULL), index);
    return true;
}

// (inline) the name of a villager
inline bool ObjTalkRecept::SetVillagerIdWordInline(u16 villagerId, u32 index)
{
    script::TalkPhrase* phrase = GetPhrase();
    if (phrase == NULL) {
        return false;
    }
    if (event::g_UnknownA84AEC.GetEntry(villagerId) == NULL) {
        return false;
    }
    script::WordFix<9> word;
    Func56E35C(&word, &villagerId);
    phrase->SetWord2B8(word, index);
    return true;
}

// 0x0023BC24 (name is ours)
bool ObjTalkRecept::SetTownVillagerWord(s32 villager, u32 index)
{
    SvGardenPlus* plus = GetGardenPlus();
    const SvNpc* npc = static_cast<const SvNpc*>(event::Func300928(plus->data.npcData.villagers.npcs, villager));
    if (npc == NULL || !npc->npc.Func302050()) {
        return false;
    }
    return SetVillagerIdWordInline(npc->npc.villagerId, index);
}

// 0x0023BD10 (name is ours)
bool ObjTalkRecept::SetVillagerIdWord(u16 villagerId, u32 index)
{
    return SetVillagerIdWordInline(villagerId, index);
}

// 0x0023BDBC (name is ours)
bool ObjTalkRecept::SetSpecialNpcWord(u32 number, u32 index)
{
    script::TalkPhrase* phrase = GetPhrase();
    if (phrase == NULL) {
        return false;
    }
    script::WordFix<9> word;
    GetSpecialNpcName(&word, number);
    phrase->SetWord2B8(word, index);
    return true;
}

// 0x0023BE38 (name is ours)
bool ObjTalkRecept::SetPlayerWord(const SvPersonalId* person, u32 index)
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

// 0x0023BEBC (name is ours)
bool ObjTalkRecept::SetItemWordForStage(const SvFgName* item, u32 index)
{
    script::TalkPhrase* phrase = GetPhrase();
    if (phrase == NULL) {
        return false;
    }
    if (stage::IsKind(stage::KIND_MODEL_HOUSE, stage::GetCurrent())) {
        phrase->SetWord2C0(script::WordFix<33>(*item, Func6FB8CC()), index);
    } else {
        phrase->SetWord2C0(script::WordFix<33>(*item, NULL), index);
    }
    return true;
}

// 0x0023BF98 (name is ours)
bool ObjTalkRecept::Update()
{
    if (!m_Flags.Test(FLAG_TALKING) && !m_Flags.Test(FLAG_MESSAGE_WAIT)) {
        return false;
    }
    if (m_Flags.Test(FLAG_START)) {
        if (!BsMenuMgr::s_pInstance->m_pBsMenuMain->IsWaiting()) {
            return false;
        }
        BeginTalk();
        SetupTalk();
        ObjTalkRecept_StartTalk(this);
        OnStartTalk();
        m_Flags.Set(FLAG_START, false);
        return false;
    }
    if (!IsTalking()) {
        ReleaseTalk();
        demo::EndTalk(m_pActor);
        m_Flags.Set(FLAG_TALKING, false);
    }
    return true;
}

// 0x0023C19C slot 0x94
void ObjTalkRecept::Slot94()
{
    // empty (in the original too)
}

// 0x0023C1A0 (name is ours)
ObjTalkRecept::ObjTalkRecept(DemoActor* actor)
    : IFlowRecept(this), m_pTextFilter(NULL), m_pTextCallback(NULL), m_pActor(actor), m_Voice(0)
{
}

// (placeholder for the derived classes that are not decompiled yet)
ObjTalkRecept::ObjTalkRecept() : IFlowRecept(this), m_pTextFilter(NULL), m_pTextCallback(NULL), m_pActor(NULL), m_Voice(0)
{
}

// 0x0023C208 slot 0x00 | slot vf_0x00 of script::ITalkRecept
// 0x0023C1E8 (deleting dtor)
// 0x00773710 (thunk)
// 0x007736F8 (deleting thunk)
ObjTalkRecept::~ObjTalkRecept()
{
    // (only the bases are destroyed)
}

// 0x0071465C slot 0xF8
void ObjTalkRecept::GetVoices(sead::CheckedArray<u8, 4>* voices)
{
    (*voices)[0] = m_Voice;
}

// 0x00714668 (name is ours)
const sead::FixedSafeString<32>* ObjTalkRecept::GetFlowName() const
{
    if (IFlowRecept::GetOwner() != NULL && IFlowRecept::GetOwner()->GetCurrent() != NULL) {
        return IFlowRecept::GetOwner()->GetCurrent()->GetName();
    }
    return NULL;
}

// 0x005DA270 slot 0x110 | slot 0x0C of script::IFlowRecept
// 0x007736F4 (thunk)
s32 ObjTalkRecept::OnBranch(u32* index, const libms::FlowNodeBranch& node)
{
    return IFlowRecept::OnBranch(index, node);
}
