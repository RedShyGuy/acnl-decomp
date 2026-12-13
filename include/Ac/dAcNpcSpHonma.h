#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"
#include "Npc/dNpcSpTalkRecept.h"
#include "Npc/dNpcSimpleModel.h"
#include "script/dStrSpNpcHonmaHraLabel.h"
#include "script/dNpcHonma3PLabel.h"
#include "Sv/dSvFgName.h"

// Lyle (STR_SPNPC_NAME_LYLE; model "ott") of the Happy Home Academy. In the town he comes to the player once to make the
// player a VIP of the Happy Home Academy (the flow NPC_Honma_Vip), then he wanders; in the real estate agency he stands at his
// desk (NPC_Honma_Exhibition: the theme challenge, the gold exteriors, the stories with Tom Nook; NPC_Honma_Commentary:
// the evaluation of the house). Class names after the RTTI, all other names are ours.
// RTTI 12AcNpcSpHonma @ 0x008CB3A8
// vtable 0x008ECFE8 (vptr 0x008ECFF0), offset_to_top 0, 89 entries
class AcNpcSpHonma : public ::AcNpcSp
{
public:
    // the talk of Lyle: the flows NPC_Honma_Vip, NPC_Honma_Exhibition, NPC_Honma_Commentary and NPC_Honma_Theme; the
    // event 7 and the branches 96, 98 and 102 by the flow
    // RTTI N12AcNpcSpHonma10TalkReceptE @ 0x008CD900
    // vtable 0x008FAE5C (vptr 0x008FAE64), offset_to_top 0, 91 entries
    // vtable 0x008FAFD0 (vptr 0x008FAFD8), offset_to_top -124, 14 entries
    class TalkRecept : public ::NpcSpTalkRecept
    {
    public:
        // the parameters of the event 7 in NPC_Honma_Vip (steps over several frames with GetEventState)
        enum EventVip
        {
            EVENT_VIP_THEME_CHOICE = 0,     // the choice of the themes (SetupThemeChoice)
            EVENT_VIP_THEME_MESSAGE = 1,    // the message of the chosen theme
            EVENT_VIP_SET_THEME = 2,        // the chosen theme becomes the theme of the house (or none)
            EVENT_VIP_END = 3,              // the first talk with Lyle is over
        };
        // the parameters of the event 7 in NPC_Honma_Theme
        enum EventTheme
        {
            EVENT_THEME_CHOICE = 0,
            EVENT_THEME_MESSAGE = 1,        // the message of the chosen theme, then its name as the word 17
            EVENT_THEME_SET = 2,            // the chosen theme (the previous one is kept in SvPlayer::hhaUnk2)
        };
        // the parameters of the event 7 in NPC_Honma_Exhibition
        enum EventExhibition
        {
            EVENT_EXHIBITION_THEME_CHOICE = 0,
            EVENT_EXHIBITION_THEME_MESSAGE = 1,
            EVENT_EXHIBITION_SET_THEME = 2,
            EVENT_EXHIBITION_UNKNOWN_3 = 3,     // (nothing)
            EVENT_EXHIBITION_STORY = 4,         // the next story with Tom Nook (NPC_Honma_3P)
            EVENT_EXHIBITION_GOLD_CHOICE = 5,   // the choice of the gold exteriors that the player has unlocked
            EVENT_EXHIBITION_GOLD_MESSAGE = 6,  // the message of the number of gold exteriors
            EVENT_EXHIBITION_GOLD_ORDER = 7,    // the chosen gold exterior goes on the house (SvPlayerHouse::exterior2)
            EVENT_EXHIBITION_POINTS = 8,        // the message of the points of the house
        };
        // the parameters of the event 7 in NPC_Honma_Commentary (the comments on the evaluation of the house)
        enum EventCommentary
        {
            EVENT_COMMENTARY_ITEM_1 = 0,        // the comment on hhaItem1 (kind houseUnk3, value houseUnk4)
            EVENT_COMMENTARY_ITEM_2 = 1,        // the comment on hhaItem2 (kind houseUnk5, value houseUnk6)
            EVENT_COMMENTARY_ITEM_3 = 2,        // the points of hhaItem3 (kind houseUnk7)
            EVENT_COMMENTARY_ITEM_4 = 3,        // the points of hhaItem4 (kind houseUnk8)
            EVENT_COMMENTARY_BONUS = 4,         // the bonus or the deduction of hhaItem5 (kind houseUnk9)
            EVENT_COMMENTARY_NECESSITIES = 5,   // the necessities and the deductions (SvPlayer::hasDeductions)
            EVENT_COMMENTARY_ADVICE = 6,        // the advice (futureAdvice)
            EVENT_COMMENTARY_THEME_BONUS = 7,   // the bonus of hhaItem7 in a theme challenge
        };
        // the parameters of the branch 96 in NPC_Honma_Exhibition (BranchExhibition)
        enum BranchExhibition
        {
            BRANCH_EXHIBITION_GREETED = 0,          // 0: m_IsGreeted was set (it is set now)
            BRANCH_EXHIBITION_EVALUATION_TYPE = 1,  // bit 1 of evaluationType
            BRANCH_EXHIBITION_UNKNOWN_2 = 2,        // 0: SvPlayerFlags::unk_0xE_5
            BRANCH_EXHIBITION_POINTS = 3,           // the points as the word 0; 0: lyleFlag.hasHeardEvaluation was not set
            BRANCH_EXHIBITION_STORY = 4,            // 0: the next story with Tom Nook can be told (HasNextStory)
            BRANCH_EXHIBITION_GOLD = 5,             // 0: a VIP with gold exteriors
            BRANCH_EXHIBITION_NEW_GOLD = 6,         // 0: a new gold exterior was unlocked
            BRANCH_EXHIBITION_ALL_GOLD = 7,         // 0: a part of the house is not gold
            BRANCH_EXHIBITION_THEME = 8,            // 1: the theme as the word 17
            BRANCH_EXHIBITION_EXTERIOR_SAME = 9,    // 1: the two exteriors of the house are the same
            BRANCH_EXHIBITION_AWARD = 10,           // 0: a new award (by the points)
            BRANCH_EXHIBITION_GOLD_ON_HOUSE = 11,   // 1: Func725CCC of the chosen gold exterior
            BRANCH_EXHIBITION_EVALUATION_BIT_0 = 12, // 0: bit 0 of evaluationType
            BRANCH_EXHIBITION_LAST_THEME = 13,      // 1: the last theme as the word 17
        };
        // the parameters of the branch 96 in NPC_Honma_Commentary (BranchCommentary)
        enum BranchCommentary
        {
            BRANCH_COMMENTARY_EVALUATION_TYPE = 0,  // 1: bit 1 of evaluationType
            BRANCH_COMMENTARY_SMALL_HOUSE = 1,      // 1: the upstairs room has the size 1 (or there is no house)
            BRANCH_COMMENTARY_ROOM_3 = 2,           // 0: houseUnk2 is 3 (the room as the word 16)
            BRANCH_COMMENTARY_ROOM_2 = 3,           // 0: houseUnk2 is 2
            BRANCH_COMMENTARY_ROOM_1 = 4,           // 0: houseUnk2 is 1
            BRANCH_COMMENTARY_ROOM_0 = 5,           // 1: houseUnk0 is 0, else the room as the word 16
            BRANCH_COMMENTARY_UNKNOWN_6 = 6,        // (none)
            BRANCH_COMMENTARY_ITEM = 7,             // 0: the next item has a comment (m_CommentItem)
            BRANCH_COMMENTARY_ITEM_4 = 8,           // 0: houseUnk8 is not 5
            BRANCH_COMMENTARY_THEME_ITEM = 9,       // 0: there is a hhaItem7
            BRANCH_COMMENTARY_BONUS = 10,           // 0: houseUnk9 is not 0
        };
        // the parameters of the branch 98 in NPC_Honma_Commentary (BranchCommentary98)
        enum BranchCommentary98
        {
            BRANCH_COMMENTARY_98_ROOM = 6,          // houseUnk0: 0 -> 3, 1..3 -> 0..2
            BRANCH_COMMENTARY_98_EXTERIOR = 8,      // houseExteriorObeyingTheme (the item and the theme as words)
            BRANCH_COMMENTARY_98_INTERIOR = 9,      // houseInteriorObeyingTheme (and the impressive room)
        };
        // the parameter of the branch 102 in NPC_Honma_Commentary: the level of the points (0..7)
        static const u32 BRANCH_COMMENTARY_102_POINTS = 10;
        // the parameter of the branch 96 in NPC_Honma_Vip and NPC_Honma_Theme
        static const u32 BRANCH_FIRST_TIME = 1;

        // the bytes of Func2FC0D0 that Lyle uses
        enum Flag
        {
            FLAG_VIP_ASKED = 20,    // the branch 96 of NPC_Honma_Vip came once (cleared when the day changes?)
        };

        // m_ItemComment
        enum ItemComment
        {
            ITEM_COMMENT_NONE = 0,
            ITEM_COMMENT_2 = 1,     // hhaItem2 (houseUnk5)
            ITEM_COMMENT_1 = 2,     // hhaItem1 (houseUnk3)
        };

        explicit TalkRecept(AcNpc* npc)
            : NpcSpTalkRecept(npc, -1), m_IsGreeted(false), m_Page(0), m_IsFirstPage(false), m_Theme(0), m_ThemeMessage(0)
        {
            m_Unknown275 = false;
        }
        // (the destructor is the one of NpcTalkRecept)
        // 0x001F1C74 slot 0x04 (deleting dtor)
        ~TalkRecept() override;
        // the name; the flow NPC_Honma_Exhibition in the real estate agency, else NPC_Honma_Vip
        void vf_0x104() override; // 0x001EDE2C slot 0x104
        // (only the call of the base; a nop that falls into NpcSpTalkRecept::OnBranch)
        s32 OnBranch(u32* index, const libms::FlowNodeBranch& node) override; // 0x0029DFE8 slot 0x120
        // the event 7 by the flow
        s32 vf_0x140(u16 param0, u16 param1) override; // 0x001EDF14 slot 0x140
        // the branches 96, 98 and 102 by the flow
        s32 vf_0x144(u32* index, u32 param) override; // 0x001EE338 slot 0x144
        s32 vf_0x14C(u32* index, u32 param) override; // 0x001EE504 slot 0x14C
        s32 vf_0x15C(u32* index, u32 param) override; // 0x001EE590 slot 0x15C

        // the choice of the themes: four of the eight on a page (the theme of the house is left out), "choose another
        // one" and "never mind"
        DECOMP_NOINLINE s32 SetupThemeChoice(); // 0x001EE0A8
        // the room of the house (SvRoomIndex) in STR_SPNpc_honma_HRA
        DECOMP_NOINLINE StrSpNpcHonmaHraLabel GetRoomWord(u32 room); // 0x001EE6CC
        // the next story with Tom Nook can be told (the player knows the character of it, lyleFlag.lyleWhatsNew)
        DECOMP_NOINLINE bool HasNextStory(); // 0x001EDC5C
        // the events and branches by the flow
        DECOMP_NOINLINE s32 EventVip(u16 param0, u16 param1); // 0x001EE77C
        DECOMP_NOINLINE s32 EventTheme(u16 param0, u16 param1); // 0x001EE9F4
        DECOMP_NOINLINE s32 EventCommentary(u16 param0, u16 param1); // 0x001EED38
        DECOMP_NOINLINE s32 EventExhibition(u16 param0, u16 param1); // 0x001F04D4
        DECOMP_NOINLINE s32 BranchCommentary(u32* index, u32 param); // 0x001F0DE8
        DECOMP_NOINLINE s32 BranchExhibition(u32* index, u32 param); // 0x001F11B4
        DECOMP_NOINLINE s32 BranchCommentary98(u32* index, u32 param); // 0x001F195C
        // (inline; ARMCC has a copy per event) the comment on hhaItem1/hhaItem2 by its kind and value, the points of
        // hhaItem3/hhaItem4 by its kind
        DECOMP_ALWAYS_INLINE s32 CommentItem(u16 item, u8 kind, u8 value);
        DECOMP_ALWAYS_INLINE s32 CommentPoints(u16 item, u8 kind);
        // (inline) the string number of label as the word index of the talk
        DECOMP_ALWAYS_INLINE void SetPhraseWord(const char* label, s32 number, u32 index);

        // the messages of NPC_Honma_3P by lyleFlag.lyleWhatsNew: the stories, then (hasAskedWhatsNew) the remarks
        static const u8 s_StoryMessages[26];
        // the gold exteriors in the order they are unlocked (goldExteriorsUnlocked)
        static const u16 s_GoldExteriors[5];

        bool m_Unknown275;      // 0x275 (cleared by the states of AcNpcSpHonma)
        bool m_IsGreeted;       // 0x276 (BRANCH_EXHIBITION_GREETED)
        u32 m_Page;             // 0x278 the page of the choice of the themes (0, 1)
        bool m_IsFirstPage;     // 0x27C the choice starts with the first page
        u32 m_Theme;            // 0x280 the chosen theme (0: none, else the theme + 1)
        u32 m_ThemeMessage;     // 0x284 its message (m_Theme + 13)
        bool m_IsSecondItem;    // 0x288 BRANCH_COMMENTARY_ITEM came once
        s32 m_Message;          // 0x28C the message of the event that runs over several frames
        bool m_IsSecondMessage; // 0x290 the event shows a second message
        u32 m_ItemComment;      // 0x294 ItemComment
        SvFgName m_GoldItem;    // 0x298 the chosen gold exterior
    };

    // the states (s_States; the names say what a state does)
    enum State
    {
        STATE_DESK = 0,         // NpcAction state 0 (at his desk)
        STATE_WANDER = 1,       // AcNpcSp::StartWander / UpdateWander
        STATE_VISIT = 2,        // he talks to the player in the town (AcNpc::OrderTalk)
        STATE_UNKNOWN_3 = 3,    // NpcAction state 27
        STATE_NUM = 4,
    };

    // the begin and update function of a state
    struct StateFuncs
    {
        void (AcNpcSpHonma::*begin)();
        void (AcNpcSpHonma::*update)();
    };

    AcNpcSpHonma(); // 0x001F1EF4
    virtual ~AcNpcSpHonma(); // 0x001F20B8 slot 0x00
    // 0x001F1FA8 slot 0x04 (deleting dtor)
    // in reach and turned to him; outside the town also in front of his desk
    bool vf_0x4C(DemoActor* actor) override; // 0x007125A4 slot 0x4C
    // at the second home unit of the stage
    bool StartInitialize() override; // 0x00109719 slot 0x78
    oml::framework::Result UpdateInitialize() override; // 0x001096ED slot 0x7C
    bool EndInitialize() override; // 0x00109645 slot 0x80
    oml::framework::Result UpdateFinalize() override; // 0x0010976D slot 0x88
    // the state after a talk
    void vf_0x11C() override; // 0x001F1E20 slot 0x11C
    // Tom Nook (model "rci") takes part in the talk
    void vf_0x120() override; // 0x001F1CDC slot 0x120
    // the update of the state
    bool vf_0x144() override; // 0x001F1DD8 slot 0x144

    // the state: its begin function (the copy is called from the Thumb code)
    DECOMP_NOINLINE void ChangeState(u32 state); // 0x00304028

    // the begin and update functions of the states (s_States)
    void BeginStateVisit(); // 0x001F1CC8
    void UpdateStateUnknown3(); // 0x001F1EB8
    void BeginStateDesk(); // 0x001F1EBC
    void UpdateStateDesk(); // 0x001F1EF0
    void BeginStateWander(); // 0x00605478 (nop entry into StartWander)
    void UpdateStateWander(); // 0x00605518 (nop entry into UpdateWander)
    void UpdateStateVisit(); // 0x00578B38 (nop entry into OrderTalk)

    static StateFuncs s_States[STATE_NUM];

    NpcSimpleModel m_Model;     // 0x1DD4
    TalkRecept m_Recept;        // 0x22A8
    AcNpc* m_pTanukichi;        // 0x2544 Tom Nook in the same stage (vf_0x120)
    u32 m_State;                // 0x2548 State
};
ASSERT_OFFSET(AcNpcSpHonma, m_Model, 0x1DD4);
ASSERT_OFFSET(AcNpcSpHonma, m_Recept, 0x22A8);
ASSERT_OFFSET(AcNpcSpHonma::TalkRecept, m_Unknown275, 0x275);
ASSERT_OFFSET(AcNpcSpHonma::TalkRecept, m_IsGreeted, 0x276);
ASSERT_OFFSET(AcNpcSpHonma::TalkRecept, m_Page, 0x278);
ASSERT_OFFSET(AcNpcSpHonma::TalkRecept, m_IsFirstPage, 0x27C);
ASSERT_OFFSET(AcNpcSpHonma::TalkRecept, m_Theme, 0x280);
ASSERT_OFFSET(AcNpcSpHonma::TalkRecept, m_ThemeMessage, 0x284);
ASSERT_OFFSET(AcNpcSpHonma::TalkRecept, m_IsSecondItem, 0x288);
ASSERT_OFFSET(AcNpcSpHonma::TalkRecept, m_Message, 0x28C);
ASSERT_OFFSET(AcNpcSpHonma::TalkRecept, m_IsSecondMessage, 0x290);
ASSERT_OFFSET(AcNpcSpHonma::TalkRecept, m_ItemComment, 0x294);
ASSERT_OFFSET(AcNpcSpHonma::TalkRecept, m_GoldItem, 0x298);
ASSERT_OFFSET(AcNpcSpHonma, m_pTanukichi, 0x2544);
ASSERT_OFFSET(AcNpcSpHonma, m_State, 0x2548);
ASSERT_SIZE(AcNpcSpHonma, 0x254C);
