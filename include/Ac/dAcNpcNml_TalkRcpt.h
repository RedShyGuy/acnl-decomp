#pragma once

#include "decomp.h"
#include "Ac/dAcNpcNml.h"
#include "Npc/dNpcTalkRecept.h"
#include "lyt/dTextAreaMail.h"
#include "script/dWordFix.h"
#include "Sv/dSvFgName.h"

// RTTI N8AcNpcNml8TalkRcptE @ 0x008D3FAC
// vtable 0x0090BDA8 (vptr 0x0090BDB0), offset_to_top 0, 85 entries
// vtable 0x0090BF04 (vptr 0x0090BF0C), offset_to_top -124, 14 entries
struct SvNpc;
struct SvNpcHomeHistory;
struct SvPlayerUnk8D5C;
struct BitSet32;

// the original has a second copy of script::Tag::GetArg(u8*) (same code); OnTag11 of the villagers calls this one (name
// is ours)
void ScriptTagGetArg_2(const script::Tag* tag, u8* value); // 0x0075B928

// The talk of the villagers (normal NPCs): the flows NNPC_* of the villagers (approach, requests Qnn, events Ev_*,
// reactions Re_*) with handlers by the name of the flow or the suffix of the label, as in NpcTalkRecept. Names
// except the class are ours (the handlers after their flow or label).
class AcNpcNml::TalkRcpt : public ::NpcTalkRecept
{
public:
    // the handlers by the name of the flow (FlowHandler of NpcTalkRecept)
    typedef s32 (TalkRcpt::*EventFunc)(libms::Flow* flow, const libms::FlowNodeEvent& node);
    typedef s32 (TalkRcpt::*BranchFunc)(u32* index, const libms::FlowNodeBranch& node);
    typedef void (TalkRcpt::*FlowEndFunc)();
    typedef void (TalkRcpt::*SlotEventFunc)(const Event* event);
    typedef void (TalkRcpt::*NumberFunc)(script::WordNumDigit* number, s32 digits, u32 index);
    typedef s32 (TalkRcpt::*IndexFunc)(script::IWord* word);
    // the handlers by the name of the flow or the suffix of the label of the message
    typedef void (TalkRcpt::*MessageFunc)(script::TalkLabel* message);
    // the functions kept in the recept (0x2B8..0x2C8); they get the value of OnBegin / OnPageEnd (0x2C0 is called by
    // OnBegin, 0x2C8 by OnPageEnd, both once)
    typedef void (TalkRcpt::*Func)(u8 value);
    // the function of OnBegin: a type of its own (the original has a second null constant for it)
    typedef void (NpcTalkRecept::*BeginFunc)(u8 value);
    // the function kept in the recept for the next choice (0x2B8, called once by OnChoice)
    typedef void (TalkRcpt::*ChoiceHandler)(const script::ChoiceItem* item, s32 cursor);

    explicit TalkRcpt(AcNpc* npc); // 0x0064CD50
    TalkRcpt(); // (placeholder for the derived classes that are not decompiled yet)
    virtual ~TalkRcpt(); // 0x0064CE00 slot 0x00 | slot vf_0x00 of script::ITalkRecept
    // 0x0064CDA4 slot 0x04 | slot vf_0x04 of script::ITalkRecept (deleting dtor)
    virtual void GetNumber(script::WordNumDigit* number, s32 digits, u32 index); // 0x00634F08 slot 0x08
    virtual void GetTag5_2(script::IWord* word); // 0x0063A3C4 slot 0x24
    virtual void GetTag5_3(script::IWord* word); // 0x0063A2F8 slot 0x28
    virtual void GetWord228(script::WordKey<9, int>* words, u32 index); // 0x0063E7E0 slot 0x2C
    virtual void GetTag5_7(script::IWord* word); // 0x00635400 slot 0x30
    virtual void GetWord238(script::IWord* word); // 0x00637738 slot 0x34
    virtual void GetTag5_12(script::IWord* word); // 0x00643C60 slot 0x38
    virtual void GetTag5_31(script::IWord* word, u32 index); // 0x0063567C slot 0x3C
    virtual void GetWord298(script::WordKey<9, int>* words, u32 index); // 0x0063A0DC slot 0x40
    virtual void GetTag5_35(script::IWord* word, u32 index); // 0x006413BC slot 0x44
    virtual void GetTag5_32(script::IWord* word, u32 index); // 0x00636C88 slot 0x48
    virtual void GetWord2AC(script::IWord* word, u32 index, u32 subIndex); // 0x0063570C slot 0x4C
    virtual s32 GetValue88(u8 gender); // 0x00639FE0 slot 0x88
    virtual void OnMessageStart(script::TalkLabel* message); // 0x00636828 slot 0x9C
    virtual void OnBegin(u8 value); // 0x00634DB4 slot 0xA0
    virtual void OnPageEnd(u8 value); // 0x00636518 slot 0xA4
    virtual void OnChoice(const script::ChoiceItem* item, s32 cursor); // 0x00639E28 slot 0xA8
    virtual void OnEnd(); // 0x00639E9C slot 0xAC
    virtual void GetWord198(script::IWord* word); // 0x0063D280 slot 0xB8
    virtual void OnTag7(u32 index); // 0x00641180 slot 0xBC
    virtual void OnTag7_18(u8 a, u8 b, u16 c, u16 d); // 0x00642D60 slot 0xC0
    virtual s32 GetBranch10_0(const script::Tag* tag); // 0x0063E734 slot 0xC4
    virtual s32 GetBranch10_11(const script::Tag* tag); // 0x00634EA4 slot 0xC8
    virtual s32 GetBranch10_23(const script::Tag* tag); // 0x0063D424 slot 0xCC
    virtual s32 GetBranch10_30(const script::Tag* tag); // 0x0063A070 slot 0xD4
    virtual void OnTag11(const script::Tag* tag); // 0x0064CC98 slot 0xD8
    virtual bool ProcessTag13_3(const script::Tag* tag); // 0x006412E0 slot 0xE8
    virtual s32 GetMood(); // 0x00761668 slot 0xF4
    virtual void vf_0x100(); // 0x00636584 slot 0x100 | virtual slot, introduced by NpcTalkRecept
    virtual void vf_0x104(); // 0x00635930 slot 0x104 | virtual slot, introduced by NpcTalkRecept
    virtual void vf_0x108(const Event* event); // 0x006407A4 slot 0x108 | virtual slot, introduced by NpcTalkRecept
    virtual void vf_0x10C(const Event* event); // 0x0063CE9C slot 0x10C | virtual slot, introduced by NpcTalkRecept
    virtual u32 GetVoice(); // 0x00762BE8 slot 0x118 | virtual slot, introduced by NpcTalkRecept
    virtual s32 OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x006335F8 slot 0x11C | virtual slot, introduced by NpcTalkRecept
    virtual s32 OnBranch(u32* index, const libms::FlowNodeBranch& node); // 0x00633C90 slot 0x120 | virtual slot, introduced by NpcTalkRecept
    virtual void vf_0x128(bool isLost); // 0x0064A600 slot 0x128 | virtual slot, introduced by NpcTalkRecept
    virtual void OnFlowEnd(); // 0x00633BC4 slot 0x12C | virtual slot, introduced by NpcTalkRecept
    virtual void vf_0x130(); // 0x00230A50 slot 0x130 | virtual slot, introduced by NpcTalkRecept
    virtual bool GetName(script::WordFix<9>* name, u8* mode); // 0x0076184C slot 0x138 | virtual slot, introduced by NpcTalkRecept
    // (the overriders of IFlowRecept get their own slots in the primary vtable: 0x140..0x14C)
    // the file of the message: the prefix "BO_" becomes the code of the personality of the villager, "3P_Bo" at the end
    // the one of its partner
    void OnStartMessage(sead::FixedSafeString<32>* file); // 0x00762090 slot 0x140 | slot 0x20 of script::IFlowRecept
    // the catchphrase of the villager
    bool vf_0x2C(script::WordFix<33>* word); // 0x00761F68 slot 0x144 | slot 0x2C of script::IFlowRecept
    // the name of the record of the player at the villager (SvNpcHomeHistory::unk_0x50)
    bool vf_0x30(script::WordFix<33>* word); // 0x007628F0 slot 0x148 | slot 0x30 of script::IFlowRecept
    // the text of the record of the player at the villager (SvNpcHomeHistory::unk_0x2E)
    bool vf_0x34(script::WordFix<33>* word); // 0x00761FE8 slot 0x14C | slot 0x34 of script::IFlowRecept

    // the save data of the villager (NULL: no NPC)
    SvNpc* GetSvNpc() const; // 0x00633590
    // the record of the current player at the villager (NULL: none)
    SvNpcHomeHistory* GetHomeHistory() const; // 0x006335A4
    // the personality of the villager (0..3: male, 4..7: female; 0 without an entry)
    u32 GetPersonality() const; // 0x00762F7C

    s32 BranchAi(u32* index, const libms::FlowNodeBranch& node); // 0x00634950
    s32 BranchRe(u32* index, const libms::FlowNodeBranch& node); // 0x00634A80
    // the work of the flow is cleared (at the start of a talk)
    void Func63644C(); // 0x0063644C
    // (m_Work.item) the new shirt of the villager is chosen (state 0) or put on (state 1)
    void Func6365DC(); // 0x006365DC
    s32 EventQ01Req(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x00636EB4
    s32 EventQ02Req(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x00636F58
    s32 EventQ06AReq(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x0063702C
    s32 EventQ12Con(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x006371B0
    s32 EventQ12Req(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x00637280
    // an item of the approach C (kind 0 present, 1 sell, 2 trade, 3 want) as the item word; *topic: the topic of the
    // approach (35..39; may be NULL)
    void Func637350(u32 kind, u8* topic); // 0x00637350
    // (no caller known) a bit of the record of the villager after a flag of the player
    void Func63767C(); // 0x0063767C
    // a choice "STR_Select_Talk" (26 + random 3) at *count, which is counted up
    void Func6376C8(s32* count); // 0x006376C8
    // (the hook s_Hook; the name window of a new catchphrase)
    bool Func637958(); // 0x00637958
    s32 BranchEvXmas(u32* index, const libms::FlowNodeBranch& node); // 0x00637AA4
    s32 BranchQ01Req(u32* index, const libms::FlowNodeBranch& node); // 0x00637DFC
    s32 BranchQ02Req(u32* index, const libms::FlowNodeBranch& node); // 0x00638448
    s32 BranchQ05Con(u32* index, const libms::FlowNodeBranch& node); // 0x00638718
    s32 BranchQ05Req(u32* index, const libms::FlowNodeBranch& node); // 0x006387B0
    s32 BranchQ06ACon(u32* index, const libms::FlowNodeBranch& node); // 0x00638828
    s32 BranchQ06AReq(u32* index, const libms::FlowNodeBranch& node); // 0x006388C0
    s32 BranchQ07Req(u32* index, const libms::FlowNodeBranch& node); // 0x006389D4
    s32 BranchQ08Q09Con(u32* index, const libms::FlowNodeBranch& node); // 0x00638B10
    s32 BranchQ08Q09Req(u32* index, const libms::FlowNodeBranch& node); // 0x00638BE8
    s32 BranchQ12Con(u32* index, const libms::FlowNodeBranch& node); // 0x00639064
    s32 BranchQ12Req(u32* index, const libms::FlowNodeBranch& node); // 0x006390C4
    s32 EventQ03Give(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x00639138
    s32 EventQ04ReqB(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x006393B4
    s32 EventQ05Give(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x0063948C
    s32 EventQ06BGive(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x00639820
    s32 EventQ06BOpen(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x00639C1C
    s32 EventQ12Sign(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x00639CEC
    s32 BranchQ01Give(u32* index, const libms::FlowNodeBranch& node); // 0x0063A560
    s32 BranchQ02Give(u32* index, const libms::FlowNodeBranch& node); // 0x0063A650
    s32 BranchQ03GiveAB(u32* index, const libms::FlowNodeBranch& node); // 0x0063A9E8
    s32 BranchQ03ReqB(u32* index, const libms::FlowNodeBranch& node); // 0x0063AB64
    s32 BranchQ03ReqC(u32* index, const libms::FlowNodeBranch& node); // 0x0063ACD8
    s32 BranchQ04ReqB(u32* index, const libms::FlowNodeBranch& node); // 0x0063AD6C
    s32 BranchQ05Give(u32* index, const libms::FlowNodeBranch& node); // 0x0063ADDC
    s32 BranchQ06BGive(u32* index, const libms::FlowNodeBranch& node); // 0x0063B6C4
    // (the index of the flow NNPC_Ev_NpcbdayG: the house of the villager the stage is; armlink keeps it with the inline
    // functions of the stage, it falls into stage::GetNpcHouseIndex)
    s32 IndexEvNpcbdayG(script::IWord* word); // 0x0031335C

    // (inline, copy in the collection area) NNPC_Q02: the reaction of the villager to the given item for the request
    // (0..10; 10: no reward)
    s32 Func761914(const SvFgName* item, const SvPlayerUnk8D5C* request); // 0x00761914

    // the hook of Func637958
    static ExeHookFunc<TalkRcpt> s_Hook;

    // the message files of the topics of NNPC_Approach
    static const char* s_ApproachFiles[10];
    s32 BranchQ06BOpen(u32* index, const libms::FlowNodeBranch& node); // 0x0063BDC8
    s32 BranchQ12Sign(u32* index, const libms::FlowNodeBranch& node); // 0x0063BF90
    s32 EventApproach(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x0063C068
    s32 EventApBNickname(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x0063C9BC
    // NNPC_Q02_Give: the reward for the item (request: unk_0x8D5C of the player; reaction: Func761914 of the item)
    void Q02GiveReward(SvPlayerUnk8D5C* request, s32 reaction, const SvFgName* item); // 0x0063CF70
    void NumberQ10Req(script::WordNumDigit* number, s32 digits, u32 index); // 0x0063D1C8
    void NumberQ12(script::WordNumDigit* number, s32 digits, u32 index); // 0x0063D234
    // the place (x, z, orientation) for the item index of the room of the villager into m_Work.place (index < 12: an
    // item of the room layout, placed like unk_0x8D6C.unk_0xC of the player; 12..15: Func11AC64)
    bool Func63D4F4(u32 index); // 0x0063D4F4
    // the villager puts on unk_0x6C of SvPlayerUnk8D84 (step 0) or takes it off again (step 1) (name is ours)
    void SwapShirt(); // 0x0063D64C
    // a range [base + a, base + b] by the state of the villager (moving in, moving out, days since date2)
    bool Func63D804(s32* outA, s32* outB, s32 base); // 0x0063D804
    s32 BranchApproach(u32* index, const libms::FlowNodeBranch& node); // 0x0063D8F4
    s32 BranchQ03GiveC(u32* index, const libms::FlowNodeBranch& node); // 0x0063DE3C
    s32 BranchQ06BCloth(u32* index, const libms::FlowNodeBranch& node); // 0x0063DF64
    s32 BranchQ11After(u32* index, const libms::FlowNodeBranch& node); // 0x0063E2D8
    s32 EventReMoveout(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x0063E454
    // NNPC_Q02: no item yet; kind 1 and 2 choose a random fruit of the bits of fruits (bit i: s_Q02Fruits[i]) (name is ours)
    void SetupQ02Item(u32 kind, const u8* fruits); // 0x0063E524
    void NumberQ06B(script::WordNumDigit* number, s32 digits, u32 index); // 0x0063E5C0
    // adds the choices before the last ones of a talk (num: the next index of a choice)
    void Func63E9A8(s32* num); // 0x0063E9A8
    // the topic of a free talk (the April Fools' Day and Harvest Festival topics 41/42, else Func644380; Func644AA0)
    void Func63F90C(u8* topic, s32* index); // 0x0063F90C
    s32 BranchQ06AReport(u32* index, const libms::FlowNodeBranch& node); // 0x0063FB90
    s32 BranchQ06BThanks(u32* index, const libms::FlowNodeBranch& node); // 0x0063FF08
    s32 BranchReMoveout(u32* index, const libms::FlowNodeBranch& node); // 0x006401B0
    s32 EventEvClubSign(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x00640514
    s32 EventEvXmasHint(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x00640660
    s32 EventSpPrologue(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x00640768
    // the item the villager gives (1: a villager item, 2: a
    // painting; else repeated later)
    void Func640918(u8 value); // 0x00640918
    // the bits 5 and 6 of m_Flags by the message file
    void Func640CCC(); // 0x00640CCC
    // m_Work.letter: the time capsule of the index (player * 2 + slot), the letter of the current player in it (-1: it
    // is searched) and its state
    void Func6410CC(u8 capsuleIndex, s32 letterIndex); // 0x006410CC
    // picks and prepares the topic of a free talk (topic: out, 0 = none)
    void Func641474(u8* topic, s32* index); // 0x00641474
    void Func64173C(u8* topic, s32* index); // 0x0064173C
    void Func641790(u8* topic, s32* index); // 0x00641790
    void Func641904(u8* topic, s32* index); // 0x00641904
    void Func641C34(u8* topic, s32* index); // 0x00641C34
    // the villager puts away the item in its hands (an IFlowRecept result; EventQ12Sign and EventEvClubSign return it)
    s32 Func641CF8(); // 0x00641CF8
    s32 BranchEvCarnival(u32* index, const libms::FlowNodeBranch& node); // 0x00641DF0
    s32 BranchEvClubSign(u32* index, const libms::FlowNodeBranch& node); // 0x00642058
    s32 BranchEvSetsubun(u32* index, const libms::FlowNodeBranch& node); // 0x00642170
    s32 BranchEvXmasHint(u32* index, const libms::FlowNodeBranch& node); // 0x00642328
    s32 BranchReBirthday(u32* index, const libms::FlowNodeBranch& node); // 0x0064239C
    s32 BranchSpPrologue(u32* index, const libms::FlowNodeBranch& node); // 0x00642448
    s32 EventEvAprilfool(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x006424B4
    s32 EventQ12Timeover(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x006426F4
    void Func64275C(u8 value); // 0x0064275C
    void Func642800(u8 value); // 0x00642800
    // the profile of a villager as words of the phrase: skill 12, family 10, dream 11, the birthday (month, day)
    void SetVillagerProfileWords(u16 villagerId); // 0x00642A60 (name is ours)
    // a random item of the list Func51DA80 with a value of Func5363CC for the villager (kind 3: the villager of the house
    // of the stage) as the word 0 (value: out, -1: none)
    bool Func642BBC(s32* value, u32 kind); // 0x00642BBC
    // a topic selector of Func644380: the items, structures, sky or room around the villager
    // (TOPIC_FREE_B_ITEM_N..TOPIC_FREE_C_ROOM)
    void Func642DF4(u8* topic, s32* index); // 0x00642DF4
    s32 BranchEvCountdown(u32* index, const libms::FlowNodeBranch& node); // 0x00643500
    s32 BranchQ06ATimeover(u32* index, const libms::FlowNodeBranch& node); // 0x006436BC
    void FlowEndQ12End(); // 0x006438D8
    // (a Func: OnPageEnd; Func64632C calls it through s_AgainConnectHandlers)
    void MessageAgainConnect(u8 value); // 0x00643908
    void Func643A58(u8 value); // 0x00643A58
    void Func643BE0(s32 number, const char* file); // 0x00643BE0
    // (no caller in the binary; copies of inline helpers) the item goes into the list unk_0x62 / unk_0x82 of the record
    void Func643D08(const SvFgName* item); // 0x00643D08
    void Func643D30(const SvFgName* item); // 0x00643D30
    // a choice handler (m_Func2B8): the cursor into m_Work.values[9]
    void Func643D58(const script::ChoiceItem* item, s32 cursor); // 0x00643D58
    void FlowEndQ03Give(); // 0x00643D60
    void FlowEndQ11Sick(); // 0x00643DE8
    // a page-end function (m_Func2C8): it waits for the value 9, then the villager gives medicine (Func64C9AC)
    void Func643E24(u8 value); // 0x00643E24
    // a page-end function (m_Func2C8): 1 starts the hook Func637958 and quits the talk
    void Func643E94(u8 value); // 0x00643E94
    // the item indices first..end-1 of the room of the villager for which Func310588 of its entry is false into set; the
    // first empty one clears set before (true: one was found), without isAll the search ends there (BranchQ05Give)
    bool Func643F08(BitSet32* set, SvNpc* npc, s32 first, s32 end, bool isAll); // 0x00643F08
    // free topic 6: the approach C (present, sell, trade, want)
    // by the pockets and the bells of the player, else Func644380 (mode 2)
    void Func644010(u8* topic, s32* index); // 0x00644010

    // (copies of inline functions in the shared area 0x761xxx, called by BranchApproach and Func644AA0; tests for the
    // topics of NNPC_Approach)
    bool Func761758(); // 0x00761758
    bool Func761A88(); // 0x00761A88
    bool Func761C8C(bool flag); // 0x00761C8C
    bool Func761D7C(); // 0x00761D7C
    bool Func761E98(); // 0x00761E98
    bool Func762990(); // 0x00762990
    bool Func762ACC(bool flag); // 0x00762ACC

    // the letter that the event 6 opens: in NNPC_Q03_Give* the letter of the current player that the villager holds, else
    // m_pMail
    SvMail* vf_0x28(const libms::FlowNodeEvent& node); // 0x00644878 slot 0x150 | slot 0x28 of script::IFlowRecept
    void MessageReQ03(script::TalkLabel* message); // 0x00644628
    void MessageReQ04(script::TalkLabel* message); // 0x00644654
    void MessageReQ08(script::TalkLabel* message); // 0x00644694
    void MessageReQ09(script::TalkLabel* message); // 0x006446D8
    void FlowEndApproach(); // 0x00644724
    // (a Func: OnPageEnd) with 9 the item of m_Work becomes the pocket item and goes to the records (else again)
    void Func6447C0(u8 value); // 0x006447C0
    s32 IndexEvNpcbdayH(script::IWord* word); // 0x0064481C
    s32 EventEvAprilfoolHint(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x006448F0
    void Slot10CQ06BGive(const Event* event); // 0x006449E0
    void Func644AA0(const script::ChoiceItem* item, s32 cursor); // 0x00644AA0
    // the talk of the fishing tourney in Func644AA0 (0: none (no record, already talked or outside 6:00-21:29),
    // 1: the talk file "BO_Ev_Sakanaturi" (vf_0x180 of the villager), 2: the flow "NNPC_Ev_Sakanaturi"; inline, name is ours)
    inline u8 GetFishingTourneyTalk(); // 0x00762ED0
    // the talk of the Bug-Off in Func644AA0 (the record exists and bit 6 of unk_0xBD_0 is clear; inline, name is ours)
    inline bool CanTalkBugOff(); // 0x00762C00
    void MessageAiSpot(script::TalkLabel* message); // 0x0064625C
    void MessageFlowQ05Req(script::TalkLabel* message); // 0x006462B0
    // (a Func: OnPageEnd) the handler by the end of the file name of the message (s_AgainConnectTable), else in NNPC_Ai
    // the message BO_Connect(_G) after the last message
    void Func64632C(u8 value); // 0x0064632C
    // (a Func: OnPageEnd) with 1 sets a bit of the record of the player and values of SvNpcData (else again)
    void Func64660C(u8 value); // 0x0064660C
    // the branch index by the kind of the request data of the player or the record (and the item as the word 0)
    bool Func6466D4(u32* index, SvNpc* npc); // 0x006466D4
    s32 BranchEvAprilfoolHint(u32* index, const libms::FlowNodeBranch& node); // 0x0064687C
    void Slot108EvXmas(const Event* event); // 0x006468C4
    void Slot108Q06AReq(const Event* event); // 0x006469CC
    void Slot108Q07Req(const Event* event); // 0x00646A30
    void Slot108Q12End(const Event* event); // 0x00646C20
    void Slot108Q12Req(const Event* event); // 0x00646DEC
    void MessageApCSell(script::TalkLabel* message); // 0x00646E60
    void MessageApCWant(script::TalkLabel* message); // 0x00646E8C
    void MessageApDStay(script::TalkLabel* message); // 0x00646EA8
    void MessageRe7days(script::TalkLabel* message); // 0x00646F24
    void MessageFlowQ04ReqA(script::TalkLabel* message); // 0x00646FEC
    void MessageFlowQ04ReqB(script::TalkLabel* message); // 0x0064702C
    void MessageFlowQ06BGive(script::TalkLabel* message); // 0x00647060
    void MessageFreeCRoom(script::TalkLabel* message); // 0x00647120
    // the words and values of the talk about the room the villager is in
    void Func647124(); // 0x00647124
    void Slot108Q01Give(const Event* event); // 0x00647268
    void Slot108Q02Give(const Event* event); // 0x006474F8
    void Slot108Q03Give(const Event* event); // 0x006475A8
    void Slot108Q03ReqA(const Event* event); // 0x0064764C
    void Slot108Q03ReqB(const Event* event); // 0x006476D4
    void Slot108Q03ReqC(const Event* event); // 0x0064773C
    void Slot108Q05Give(const Event* event); // 0x006477D0
    void Slot108Q06BGive(const Event* event); // 0x00647C08
    void Slot108Q06BOpen(const Event* event); // 0x00647F80
    void Slot108Q12Sign(const Event* event); // 0x00647FEC
    // (no caller in the binary) the talk at a shop stage after a choice ("BO_Sp_*"), else Func644AA0
    void Func648034(const script::ChoiceItem* item, s32 cursor); // 0x00648034
    void MessageApCTrade(script::TalkLabel* message); // 0x0064836C
    void MessageRe30days(script::TalkLabel* message); // 0x00648388
    void MessageReFirstA(script::TalkLabel* message); // 0x00648450
    void MessageReFirstB(script::TalkLabel* message); // 0x006484C8
    void MessageReFirstC(script::TalkLabel* message); // 0x00648574
    void MessageReFirstD(script::TalkLabel* message); // 0x006487A8
    void MessageReFirstE(script::TalkLabel* message); // 0x00648C00
    void MessageReFirstV(script::TalkLabel* message); // 0x00648CF4
    void MessageSpMuseum(script::TalkLabel* message); // 0x00648D98
    void MessageFlowEvPcbday(script::TalkLabel* message); // 0x00648E3C
    void FlowEndReq(); // 0x00648EA0
    void FlowEndQ06ATimeover(); // 0x00648EBC
    // the weights of the topics of a free talk (indices: 2 Func762C64, 3 "_Friend", 5 "_Memory", 6 "_Regulation"
    // (the ordinances), 7 "_Rumor", 8 "_RumorN"; 0, 1, 4 unknown; name is ours)
    struct FreeTopicWeights
    {
        s32 value[9];
    };
    // the weights for the current talk (0: the topic is not possible; the file of the talk removes its own topic);
    // false: no villager
    bool Func648ECC(FreeTopicWeights* weights, s32* index); // 0x00648ECC
    // (a copy of an inline function) free topic 2: the message about the outfit of the player (index: out)
    bool Func762C64(s32* index, SvNpc* npc, SvNpcHomeHistory* history); // 0x00762C64
    // a topic of an outfit: the row of s_OutfitParts and the messages for it (again: the villager commented this row
    // last time; name is ours)
    struct OutfitTopic
    {
        u16 row;
        u8 message;
        u8 messageAgain;
    };
    // the codes of the personalities in the names of the message files (0..3: male, 4..7: female; also BsMenuSignList)
    static const char* const s_PersonalityCodes[8];
    // the same for the partner of a talk of three ("3P_")
    static const char* const s_PartnerPersonalityCodes[8];
    // the outfit topics by personality (in .data)
    static const OutfitTopic* s_OutfitTopics[8];
    void Slot108Q06BCloth(const Event* event); // 0x00649158
    void Slot108Q11After(const Event* event); // 0x0064916C
    void MessageApALetter(script::TalkLabel* message); // 0x006491F4
    void MessageApDMoving(script::TalkLabel* message); // 0x00649230
    void MessageReBeeface(script::TalkLabel* message); // 0x006493D8
    void MessageReSitting(script::TalkLabel* message); // 0x006493F4
    void MessageReMovein(script::TalkLabel* message); // 0x006495B0
    void Slot108Q06BThanks(const Event* event); // 0x006495F4
    void MessageApCPresent(script::TalkLabel* message); // 0x00649658
    void MessageApDFortune(script::TalkLabel* message); // 0x00649674
    void MessageDreamField(script::TalkLabel* message); // 0x00649B24
    void MessageReBirthday(script::TalkLabel* message); // 0x00649BE8
    void MessageFlowEvNpcbdayG(script::TalkLabel* message); // 0x00649C18
    void MessageFlowEvNpcbdayH(script::TalkLabel* message); // 0x00649CD8
    // the message file: OnStartMessage, then SetFile (called by part A)
    void Func649DCC(const char* file); // 0x00649DCC
    // the tags 13..16 of NNPC_Sp_Prologue (OnTag7; m_Work.item)
    void Func649E30(u32 index); // 0x00649E30
    // the villager keeps an item (inline in Slot108EvXmas; name is ours)
    inline void KeepItem(const SvFgName* item);
    // a structure near the villager as the topic FreeB_Obj (index: its topic; false: none)
    bool Func64A0A0(s32* index); // 0x0064A0A0
    void Slot108EvCarnival(const Event* event); // 0x0064A2A8
    void Slot108ReBirthday(const Event* event); // 0x0064A420
    void MessageEvFireworks(script::TalkLabel* message); // 0x0064A47C
    void MessageFreeDMoving(script::TalkLabel* message); // 0x0064A574
    void MessageReTalkative(script::TalkLabel* message); // 0x0064A598
    void MessageFlowQ04WalkingB(script::TalkLabel* message); // 0x0064A5D8
    // a random topic of NNPC_FreeB that the town allows (1..28)
    void Func64A658(s32* topic); // 0x0064A658
    // a topic of NNPC_FreeB_Spot about a structure near the villager (index: the message; false: none)
    bool Func64A828(u8* topic, s32* index, AcNpcNml* npc); // 0x0064A828
    // a topic of the part of the day or of a visitor (false: none)
    bool Func64AD48(s32* topic); // 0x0064AD48
    void Slot108Q06ATimeover(const Event* event); // 0x0064AEA0
    void MessageFreeFNewyear(script::TalkLabel* message); // 0x0064AF28
    // free topic 7: a person around the player (index: the topic + 1, -1: none)
    void Func64AFA4(s32* index); // 0x0064AFA4
    // topic 19: the soonest event of the coming days
    void Func64B9F0(s32* index); // 0x0064B9F0
    // free topic 3: two villagers of the town and how they get along (index: the message)
    void Func64BC58(s32* index); // 0x0064BC58
    // free topic 5: a person of the home history of the villager (index: the topic + 1)
    void Func64BF18(s32* index); // 0x0064BF18
    // free topic 8: another villager of the town, one of eight kinds at random (index: the kind + 1)
    void Func64C57C(s32* index); // 0x0064C57C
    void MessageFreeAClothesP(script::TalkLabel* message); // 0x0064C940
    void MessageFlowEvAprilfoolHint(script::TalkLabel* message); // 0x0064C984
    // the item becomes the pocket item, goes to the record of the player (unk_0x62) and with isNpc to the villager
    void Func64C9AC(const SvFgName* item, u32 b, bool isNpc); // 0x0064C9AC
    // free topic 1: the shirt of the villager (index: the message)
    void Func64CA10(s32* index); // 0x0064CA10
    void MessageReNewyearPatrick(script::TalkLabel* message); // 0x0064CC08
    // picks one of the seven topic selectors of a free talk by the weights of the mode (0..3)
    void Func644380(u8* topic, s32* index, s32 mode); // 0x00644380

    lyt::TextCheck m_TextCheck;    // 0x260
    // the work of the current flow (0x270..0x283; the flows use the bytes differently, cleared by Func63644C)
    union Work
    {
        u8 values[0x14];                // (the bytes, meaning per flow)
        struct
        {
            const SvFgName* pItem;      // 0x00 the item of the villager (AcNpc +0x5A0) or NULL
            u16 itemId;                 // 0x04 its id (SvFgName::ID)
            u16 newItemId;              // 0x06 the id of the new item
            u8 state;                   // 0x08 0: the item is not chosen yet, 1: chosen
        } item;                         // (Func6365DC)
        struct
        {
            union
            {
                const SvNpcHomeHistory* pHistory; // 0x00 (FlowEndApproach copies its name +0x50 for NNPC_ApB_Nickname)
                u32 pwp;                          // 0x00 the public works project of the topic "BO_ApB_Request"
            };
            u16 nicknames;              // 0x04 NNPC_ApB_Nickname: the bits of the nicknames not tried yet
            u8 unk_0x6;                 // 0x06 (NNPC_Approach: 0 if pHistory is the record of another villager)
            u8 unk_0x7;                 // 0x07
            s8 kind;                    // 0x08 the topic of NNPC_Approach + 1 (0: not chosen yet)
        } approach;
        struct
        {
            u16 itemId;                 // 0x00 the item the villager asked for (compared as a perfect fruit)
            u16 rewardId;               // 0x02 the item the villager gives back (Q02GiveReward)
            u8 kind;                    // 0x04 (SetupQ02Item: 1 and 2 choose a fruit)
        } q02;                          // (NNPC_Q02_Give)
        struct
        {
            u16 itemId;                 // 0x00 the item of the topic of BranchQ11After (SvFgName::ID)
        } q11;
        struct
        {
            u16 itemId;                 // 0x00 the item the villager gives (SvFgName::ID)
            bool isGiven;               // 0x02 it has been given (Slot108Q12End)
        } reward;                       // (Slot108Q07Req, Slot108Q12End)
        struct
        {
            u8 unk_0x0[3];              // 0x00
            u8 x;                       // 0x03 the unit of the place in the room (Func63D4F4)
            u8 z;                       // 0x04
            u8 kind;                    // 0x05 the orientation (0..3; 4: none)
        } place;
        struct
        {
            u16 itemId;                 // 0x00 the shirt the villager wore before (SvFgName::ID)
            u16 giftId;                 // 0x02 the item the player gave (Slot108Q06BGive; SvFgName::ID)
            u16 price;                  // 0x04 the bells the player pays (Slot108Q06BGive, KIND_BUY; EventQ06BGive: the money
                                        // in the inventory)
            u8 unk_0x6;                 // 0x06 (Slot108Q06BGive: the item had an appearance other than 2)
            u8 unk_0x7;                 // 0x07 (Slot108Q06BGive: the present is opened)
            u8 unk_0x8[2];              // 0x08 ([0]: the cursor of the answer that fits the kind of the gift, EventQ06BGive)
            u8 isWorn;                  // 0x0A the villager wears unk_0x6C of SvPlayerUnk8D84
            u8 unk_0xB[5];              // 0x0B the cursor of each answer STR_Select_Talk 51..55 (EventQ06BGive)
            u8 step;                    // 0x10 SwapShirt: 0 put it on, 1 take it off
            u8 unk_0x11;                // 0x11 (Slot108Q06BGive, KIND_NPC_WEAR: 0 if the old shirt is a design)
        } shirt;                        // (SwapShirt and the flows NNPC_Q06B_*)
        struct
        {
            u32 rewardId;               // 0x00 the item the villager gives back (SvFgName::ID; Slot108Q01Give)
        } q01;                          // (NNPC_Q01_Give)
        struct
        {
            u32 value;                  // 0x00 (an item id or a random index; Func5BDB70)
            u8 kind;                    // 0x04 the case of the branch 97 (+3 with the parameter 1)
        } request;                      // (NNPC_Q01_Req, NNPC_Q02_Req)
        struct
        {
            u8 state;                   // 0x00 (Func11B008 of the request; BranchQ05Give: 2/5/...)
            u8 slot;                    // 0x01 the item index of the room the item goes to (Func63D4F4)
            u8 timer;                   // 0x02 the frames before the fade in (EventQ05Give: 50)
            u8 x;                       // 0x03 the unit of the place in the room (as place.x, Func63D4F4)
            u8 z;                       // 0x04
            u8 kind;                    // 0x05 the orientation (as place.kind)
            u8 unk_0x6;                 // 0x06 (0: Func64C9AC with isNpc; EventQ05Give: 1 when an item lay there)
            u8 unk_0x7;                 // 0x07 (0: the item of SvPlayerUnk8D6C goes into the room of the villager)
        } q05;                          // (NNPC_Q05_Give)
        struct
        {
            u8 index;                   // 0x00 the time capsule (Func5BBD70: player * 2 + slot)
            u8 letterIndex;             // 0x01 the letter of the current player (SvPlayer::letters; vf_0x28)
            u8 unk_0x2;                 // 0x02 (BranchQ03GiveC: 0, 2 or another value)
            u8 unk_0x3;                 // 0x03
            u8 unk_0x4;                 // 0x04 (passed to Func64C9AC as isNpc)
            u8 unk_0x5;                 // 0x05
            u16 rewardId;               // 0x06 the item the villager gives (SvFgName::ID; Slot108Q03Give)
        } letter;                       // (vf_0x28 and the time capsule flows NNPC_Q03_*)
        struct
        {
            u32 index;                  // 0x00 the slot of the inventory of the item the player gives
            u16 itemId;                 // 0x04 the feather the villager gives (SvFgName::ID)
            u8 unk_0x6;                 // 0x06 (BranchEvCarnival parameter 5: 0 = the first branch)
        } carnival;                     // (Slot108EvCarnival)
        struct
        {
            u8 unk_0x0[8];              // 0x00
            u8 index;                   // 0x08 the slot of the inventory of the item the player gives
        } q06a;                         // (Slot108Q06ATimeover)
        struct
        {
            u8 unk_0x0[4];              // 0x00
            u32 packedDate;             // 0x04 year << 14 | month << 10 | day << 5 | hour (parameter 0: today, 23 o'clock)
            u8 hour;                    // 0x08 the time the villager names (parameter 1: in 30 to 60 minutes)
            u8 minute;                  // 0x09
            u8 enteredHour;             // 0x0A the time the player entered in BsMenuSetupTime
            u8 enteredMinute;           // 0x0B (in steps of 10)
        } appointment;                  // (NNPC_Q08_Req, NNPC_Q09_Req)
        struct
        {
            s32 price;                  // 0x00 the bells (ApC_Sell: the player pays them, ApC_Want: the player gets them)
            u16 itemId;                 // 0x04 the item of the topic (SvFgName::ID; Func637350)
            u8 unk_0x6;                 // 0x06 (0xFF)
            u8 unk_0x7;                 // 0x07 (0xFF, written by Func1711A8; ApC_Want: the inventory slot of the item, read signed)
        } approachC;                    // (the approach C: present, sell, trade, want)
        struct
        {
            s32 villager;               // 0x00 the index of the villager in the town whose motto is told (EventEvAprilfool)
        } aprilfool;                    // (NNPC_Ev_Aprilfool)
    };
    Work m_Work;                   // 0x270
    SvFgName m_Item284;            // 0x284
    SvFgName m_Item288;            // 0x288
    script::WordFix<9> m_Word28C;  // 0x28C
    ChoiceHandler m_Func2B8;       // 0x2B8 (called once by OnChoice)
    BeginFunc m_Func2C0;           // 0x2C0 (called once by OnBegin)
    Func m_Func2C8;                // 0x2C8 (called once by OnPageEnd)
    u8 m_Unknown2D0;               // 0x2D0 (11 after the reset)
    u8 m_Flags;                    // 0x2D1 (bit 0: event 42; bit 1: the labels by suffix 0x00985884; bit 2: OnBegin; bit 7: the tags 13/14 of NNPC_Sp_Prologue)
    u8 m_Unknown2D2;               // 0x2D2
};
ASSERT_SIZE(AcNpcNml::TalkRcpt, 0x2D4);
