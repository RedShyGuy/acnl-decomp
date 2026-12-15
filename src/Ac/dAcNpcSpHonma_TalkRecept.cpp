// The talk of Lyle (AcNpcSpHonma::TalkRecept).
#include "Ac/dAcNpcSpHonma.h"
#include "Player/dPlayerApi.h"
#include "Ac/dAcNpcSpHonmaExtern.h"
#include "Item/item_Api.h"
#include "netgame/netgame_Api.h"
#include "script/dChoiceStandard.h"
#include "script/dChoiceStandardWin.h"
#include "script/dFlowSeq.h"
#include "script/dFlowSystem.h"
#include "script/dNpcHonmaCommentaryLabel.h"
#include "script/dNpcHonmaExhibitionLabel.h"
#include "script/dScriptExtern.h"
#include "script/dStrMgr.h"
#include "script/dStrSelectSpNpcLabel.h"
#include "script/dStrSpNpcNameLabel.h"
#include "script/dTalkPhrase.h"
#include "script/dTalkSystem.h"
#include "script/dWordFix.h"
#include "script/dWordRes.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvProcExtern.h"
#include "time/time_Api.h"

namespace {
// the flows of Lyle
const char* const FILE_VIP = "NPC_Honma_Vip";
const char* const FILE_EXHIBITION = "NPC_Honma_Exhibition";
const char* const FILE_COMMENTARY = "NPC_Honma_Commentary";
const char* const FILE_THEME = "NPC_Honma_Theme";
const char* const FILE_3P = "NPC_Honma_3P";
// the string lists of the words
const char* const STR_SELECT_SPNPC = "STR_Select_SPnpc";
const char* const STR_COLOR = "STR_Color";
const char* const STR_ITEM_SERIES = "STR_Item_series";
const char* const STR_SPNPC_HONMA_HRA = "STR_SPNpc_honma_HRA";

// the message of a theme: the chosen theme (m_Theme) + 13. The flows NPC_Honma_Vip and NPC_Honma_Exhibition both use it,
// but only NPC_Honma_Exhibition has the explanations of the themes at 14..21 (NPC_Honma_Vip has other texts there).
const s32 THEME_MESSAGE_OFFSET = 13;
// the story of NPC_Honma_3P: the remarks follow the 13 stories in s_StoryMessages
const u32 STORY_NUM = 13;
// the choice of the themes: four themes, "choose another one" and "never mind"
const s32 THEME_CHOICE_THEMES = 4;
const s32 THEME_CHOICE_NUM = 6;
const s32 THEME_CHOICE_CANCEL = 5;
const s32 THEME_CHOICE_PAGES = 2;
// m_Theme of "choose another one" in the choice (ChoiceItemData::data)
const s32 THEME_CHOICE_ANOTHER = 5;
// the gold exteriors in the choice
const u32 GOLD_EXTERIOR_NUM = 5;

// the indices of the words of the messages
const u32 WORD_POINTS = 0;  // a number
const u32 WORD_ITEM = 1;    // the item of the comment
const u32 WORD_COLOR = 15;  // STR_Color
const u32 WORD_ROOM = 16;   // STR_SPNpc_honma_HRA
const u32 WORD_THEME = 17;  // STR_Select_SPnpc
const u32 WORD_SERIES = 18; // STR_Item_series
// the digits of the number word (SetNumberWord)
const u32 NUMBER_DIGITS = 10;
// the villager IDs (item::GetIndex of a villager picture) that have a name
const u32 VILLAGER_ID_NUM = 0x18F;

// the kind of the comment on hhaItem1/hhaItem2 (houseUnk3/houseUnk5; the value is houseUnk4/houseUnk6)
enum CommentKind
{
    COMMENT_KIND_NONE = 0,
    COMMENT_KIND_THEME = 1,      // the interior theme (value: the theme)
    COMMENT_KIND_FULL_SET = 2,
    COMMENT_KIND_COLOR = 3,      // value: the color + 1 in STR_Color
    COMMENT_KIND_LUCKY = 4,      // value: the direction of the lucky item
    COMMENT_KIND_SERIES_3 = 5,
    COMMENT_KIND_SERIES_2 = 6,
    COMMENT_KIND_SERIES_1 = 7,
    COMMENT_KIND_COLLECTION = 8, // value: 5..9 = the collection
    COMMENT_KIND_NUM = 9,
};
// the values of COMMENT_KIND_LUCKY
enum LuckyDirection
{
    LUCKY_YELLOW_WEST = 1,
    LUCKY_RED_EAST = 2,
    LUCKY_GREEN_SOUTH = 4,
};
// the first value of COMMENT_KIND_COLLECTION
const u8 COLLECTION_FIRST = 5;

// the kind of the points of hhaItem3/hhaItem4 (houseUnk7/houseUnk8)
enum PointsKind
{
    POINTS_KIND_POINTS = 0,
    POINTS_KIND_HARD_TO_OBTAIN = 1,
    POINTS_KIND_COLLECTORS_PIECE = 2,
    POINTS_KIND_EMPTY_99 = 3,
    POINTS_KIND_EMPTY_100 = 4,
    POINTS_KIND_NUM = 5,
};

// the bonus or the deduction of hhaItem5 (houseUnk9)
enum BonusKind
{
    BONUS_KIND_NONE = 0,
    BONUS_KIND_SEA_CREATURE = 1,
    BONUS_KIND_MONTH = 2,
    BONUS_KIND_BIRTHDAY = 3,
    BONUS_KIND_LUCKY_COLOR = 4,
    BONUS_KIND_FRIENDSHIP = 5,   // a picture of a villager (the villager as a word)
    BONUS_KIND_BUG = 6,
    BONUS_KIND_NECESSITIES_MORE = 7,
    BONUS_KIND_NECESSITIES = 8,
    BONUS_KIND_DEDUCTION_FLOOR = 9,
    BONUS_KIND_DEDUCTION_WALL = 10,
    BONUS_KIND_NUM = 11,
};

// the kind of the happy item bonus of hhaItem7 (Func6FC1BC)
enum HappyKind
{
    HAPPY_KIND_NONE = 0,
    HAPPY_KIND_LUCKY_COLOR = 1,
    HAPPY_KIND_BIRTHDAY = 2,
    HAPPY_KIND_FRIENDSHIP = 3,
    HAPPY_KIND_SEA_CREATURE_FIRST = 4,
    HAPPY_KIND_SEA_CREATURE_LAST = 7,
    HAPPY_KIND_BUG_FIRST = 8,
    HAPPY_KIND_BUG_LAST = 11,
    HAPPY_KIND_FEBRUARY = 12,
    HAPPY_KIND_MARCH = 13,
    HAPPY_KIND_APRIL = 14,
    HAPPY_KIND_MAY = 15,
    HAPPY_KIND_JUNE = 16,
    HAPPY_KIND_AUGUST = 17,
    HAPPY_KIND_OCTOBER = 18,
    HAPPY_KIND_NOVEMBER = 19,
    HAPPY_KIND_DECEMBER = 20,
};

// the steps of the necessities (SvPlayer::hasDeductions bits 4-5)
const u8 NECESSITIES_MASK = 0x30;
const u8 NECESSITIES_SHIFT = 4;
const u8 NECESSITIES_STEP_FIRST = 0;   // the bonus is chosen
const u8 NECESSITIES_STEP_BONUS = 1;   // the bonus message
const u8 NECESSITIES_STEP_DEDUCTION = 2; // the deduction message
// the bonus chosen in the first step (written to hasDeductions)
const u8 NECESSITIES_FIRST_BONUS = 0x10;
const u8 NECESSITIES_FIRST_DEDUCTION = 0x20;
const u8 NECESSITIES_FIRST_NONE = 0x30;
// the half of the random number (0..99) that chooses between the bonus and the deduction
const u32 NECESSITIES_RANDOM = 100;
const u32 NECESSITIES_RANDOM_HALF = 50;

// SvHhaEvaluation::evaluationType: bit 1 = a VIP (the theme challenge; the VIP points), bit 0 = ?
const u8 EVALUATION_TYPE_BIT_0 = 1 << 0;
const u8 EVALUATION_TYPE_VIP = 1 << 1;
// SvPlayer::hhaUnk2: the theme before the challenge (bit 7: set; bits 0-3: the theme)
const u8 LAST_THEME_SET = 0x80;
const u8 LAST_THEME_MASK = 0x0F;
// SvHhaEvaluation::currentHouseTheme of no theme
const u8 THEME_NONE = 8;
// SvPlayer::lyleFlag bits (hasHeardEvaluation, hasAskedWhatsNew, hasHeardFirstEvaluation)
const u8 LYLE_FLAG_HEARD_EVALUATION = 1 << 0;
const u8 LYLE_FLAG_ASKED_WHATS_NEW = 1 << 1;
const u8 LYLE_FLAG_HEARD_FIRST_EVALUATION = 1 << 2;
// SvPlayer::hhaUnk1 bits that HasNextStory tests
const u8 HHA_UNK1_BIT_0 = 1 << 0;
const u8 HHA_UNK1_BIT_1 = 1 << 1;
const u8 HHA_UNK1_BIT_2 = 1 << 2;
const u8 HHA_UNK1_BIT_3 = 1 << 3;
// the value of SvPlayerFlags::unk_0x17_3 from which the stories with Tom Nook come
const u8 STORY_START = 5;
// the camping car on the campground in which no story comes (SvTownShops::campgroundCampingCar[1])
const u16 CAMPING_CAR_NO_STORY = 0x2004;
// the evaluation of houseUnk0 in BRANCH_COMMENTARY_98_ROOM
const u8 ROOM_KIND_NUM = 4;
// the level of the theme in BRANCH_COMMENTARY_98_EXTERIOR/INTERIOR (houseExteriorObeyingTheme/houseInteriorObeyingTheme)
const u8 THEME_LEVEL_NONE = 0;
const u8 THEME_LEVEL_1 = 1;
const u8 THEME_LEVEL_2 = 2;
const u8 THEME_LEVEL_4 = 4;
const u8 THEME_LEVEL_5 = 5;
// the room of hhaItem8 that has no comment (houseUnk8)
const u8 ITEM_4_NO_COMMENT = 5;
// the rooms of houseUnk2 (BRANCH_COMMENTARY_ROOM_*)
const u8 HOUSE_ROOM_1 = 1;
const u8 HOUSE_ROOM_2 = 2;
const u8 HOUSE_ROOM_3 = 3;
// the size of a room that is not built
const u8 ROOM_SIZE_NONE = 1;

// the levels of the points (BRANCH_COMMENTARY_102_POINTS)
const u32 POINTS_LEVEL_0 = 40000;
const u32 POINTS_LEVEL_1 = 70000;
const u32 POINTS_LEVEL_2 = 150000;
const u32 POINTS_LEVEL_3 = 300000;
const u32 POINTS_LEVEL_4 = 500000;
const u32 POINTS_LEVEL_5 = 700000;
const u32 POINTS_LEVEL_6 = 1100000;
// the points of the awards (VIP and normal)
const u32 POINTS_10000 = 10000;
const u32 POINTS_20000 = 20000;
const u32 POINTS_30000 = 30000;
const u32 POINTS_50000 = 50000;
const u32 POINTS_70000 = 70000;
const u32 POINTS_90000 = 90000;
const u32 POINTS_100000 = 100000;
const u32 POINTS_150000 = 150000;
const u32 POINTS_300000 = 300000;
const u32 POINTS_500000 = 500000;
const u32 POINTS_700000 = 700000;
const u32 POINTS_900000 = 900000;
const u32 POINTS_1100000 = 1100000;

// the months of time::GetCurrentDate
enum Month
{
    MONTH_FEBRUARY = 2,
    MONTH_MARCH = 3,
    MONTH_APRIL = 4,
    MONTH_MAY = 5,
    MONTH_JUNE = 6,
    MONTH_AUGUST = 8,
    MONTH_OCTOBER = 10,
    MONTH_NOVEMBER = 11,
    MONTH_DECEMBER = 12,
};

// the current flow sequence of recept
inline script::FlowSeq* GetFlowSeq(script::IFlowRecept* recept)
{
    return recept->GetOwner()->GetCurrent();
}
} // namespace

// 0x0084367A
const u8 AcNpcSpHonma::TalkRecept::s_StoryMessages[26] = {
    NPC_HONMA_3P_STORY_ABLE_SISTERS,   NPC_HONMA_3P_STORY_LEIF,           NPC_HONMA_3P_STORY_NOOKLINGS,
    NPC_HONMA_3P_STORY_GRACIE,         NPC_HONMA_3P_STORY_SHAMPOODLE,     NPC_HONMA_3P_STORY_CLUB_LOL,
    NPC_HONMA_3P_STORY_KK_SLIDER,      NPC_HONMA_3P_STORY_PHYLLIS,        NPC_HONMA_3P_STORY_CELESTE,
    NPC_HONMA_3P_STORY_RESET_CENTER,   NPC_HONMA_3P_STORY_CHESS,          NPC_HONMA_3P_STORY_DAUGHTERS,
    NPC_HONMA_3P_STORY_TREATS,         NPC_HONMA_3P_REMARK_ABLE_SISTERS,  NPC_HONMA_3P_REMARK_LEIF,
    NPC_HONMA_3P_REMARK_NOOKLINGS,     NPC_HONMA_3P_REMARK_GRACIE,        NPC_HONMA_3P_REMARK_SHAMPOODLE,
    NPC_HONMA_3P_REMARK_CLUB_LOL,      NPC_HONMA_3P_REMARK_KK_SLIDER,     NPC_HONMA_3P_REMARK_PHYLLIS,
    NPC_HONMA_3P_REMARK_CELESTE,       NPC_HONMA_3P_REMARK_RESET_CENTER,  NPC_HONMA_3P_REMARK_CHESS,
    NPC_HONMA_3P_REMARK_DAUGHTERS,     NPC_HONMA_3P_REMARK_SHOP,
};

// 0x00843670
const u16 AcNpcSpHonma::TalkRecept::s_GoldExteriors[5] = {
    SvFgName::NAME_GOLDEN_ROOF,  SvFgName::NAME_GOLDEN_EXTERIOR, SvFgName::NAME_ARCHED_GOLDEN_DOOR,
    SvFgName::NAME_GOLDEN_FENCE, SvFgName::NAME_GOLDEN_MAILBOX,
};

// 0x001F1CA0 (a b into the destructor of NpcTalkRecept)
// 0x001F1C74 (deleting dtor)
// 0x007735CC (thunk)
// 0x007735A0 (deleting thunk)
AcNpcSpHonma::TalkRecept::~TalkRecept()
{
    // (only the bases are destroyed)
}

// 0x0029DFE8 slot 0x120 | slot 0x0C of script::IFlowRecept (a nop that falls into NpcSpTalkRecept::OnBranch)
// 0x00773598 (thunk)
s32 AcNpcSpHonma::TalkRecept::OnBranch(u32* index, const libms::FlowNodeBranch& node)
{
    return NpcSpTalkRecept::OnBranch(index, node);
}

inline void AcNpcSpHonma::TalkRecept::SetPhraseWord(const char* label, s32 number, u32 index)
{
    script::TalkSystem* talk = ITalkRecept::m_pOwner;
    if (talk != NULL) {
        script::TalkPhrase* phrase = talk->m_pPhrase;
        script::StrMgr* mgr = script::StrMgr::s_pInstance;
        if (phrase != NULL && mgr != NULL) {
            script::WordRes word;
            mgr->Find(&word, label, number);
            phrase->SetTag5_32(word, index);
        }
    }
}

// 0x001EDC5C
bool AcNpcSpHonma::TalkRecept::HasNextStory()
{
    if (netgame::IsMultiplePlayer()) {
        return false;
    }
    const SvTownShops* shops = &GetGardenPlus()->data.townData.shops;
    const SvFgName* items = shops->campgroundShopItems;
    if (items != NULL && shops->campgroundCampingCar[1] == CAMPING_CAR_NO_STORY) {
        return false;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return false;
    }
    if (player->playerFlags.unk_0x17_3 != STORY_START) {
        return false;
    }
    bool result = true;
    // the player knows the place or the character of the story
    switch (player->lyleFlag.lyleWhatsNew) {
    case 0:
        if (!player->playerFlags.unk_0xF_6) {
            result = false;
        }
        break;
    case 1:
        if (!(player->playerFlags.unk_0x19_1 | player->playerFlags.unk_0x19_2 | player->playerFlags.unk_0x19_3)) {
            result = false;
        }
        break;
    case 2:
        if (!player->playerFlags.unk_0x1_2) {
            result = false;
        }
        break;
    case 3:
        if (!player->playerFlags.unk_0xB_2) {
            result = false;
        }
        break;
    case 4:
        if (!player->playerFlags.unk_0x9_0) {
            result = false;
        }
        break;
    case 5:
        if (!(player->hhaUnk1 & HHA_UNK1_BIT_0)) {
            result = false;
        }
        break;
    case 6:
        if (!(player->hhaUnk1 & HHA_UNK1_BIT_3)) {
            result = false;
        }
        break;
    case 7:
        if (!((player->hhaUnk1 & HHA_UNK1_BIT_1) && (player->hhaUnk1 & HHA_UNK1_BIT_2))) {
            result = false;
        }
        break;
    case 8:
        if (!player->playerFlags.celesteIntroduced) {
            result = false;
        }
        break;
    case 9:
        if (player->playerFlags.unk_0x6_1 == 0) {
            result = false;
        }
        break;
    }
    return result;
}

// 0x001EDE2C
void AcNpcSpHonma::TalkRecept::vf_0x104()
{
    UpdateName();
    SvPlayer* player = SvGetCurrentPlayer();
    if (stage::GetCurrent() == stage::NAME_REAL_ESTATE_AGENCY) {
        SetStart(FILE_EXHIBITION, FILE_EXHIBITION);
    } else {
        if (player != NULL) {
            player->playerFlags.unk_0xE_5 = 1;
        }
        SetStart(FILE_VIP, FILE_VIP);
    }
    m_Page = 0;
    m_IsFirstPage = true;
    m_IsSecondItem = false;
    m_IsGreeted = false;
    m_Message = 0;
    m_IsSecondMessage = false;
    m_ItemComment = ITEM_COMMENT_NONE;
    if (player != NULL && (!player->playerFlags.talkToLyleForTheFirstTime || !player->unk_0x8F77.unk_0x10_4)) {
        m_IsGreeted = true;
    }
}

// 0x001EDF14
s32 AcNpcSpHonma::TalkRecept::vf_0x140(u16 param0, u16 param1)
{
    const sead::FixedSafeString<32>* name = GetFlowName();
    if (name == NULL) {
        return RESULT_NONE;
    }
    if (name->compare(sead::SafeStringBase<char>(FILE_VIP)) == 0) {
        return EventVip(param0, param1);
    }
    if (name->compare(sead::SafeStringBase<char>(FILE_EXHIBITION)) == 0) {
        return EventExhibition(param0, param1);
    }
    if (name->compare(sead::SafeStringBase<char>(FILE_COMMENTARY)) == 0) {
        return EventCommentary(param0, param1);
    }
    if (name->compare(sead::SafeStringBase<char>(FILE_THEME)) == 0) {
        return EventTheme(param0, param1);
    }
    return RESULT_NONE;
}

// 0x001EE0A8
s32 AcNpcSpHonma::TalkRecept::SetupThemeChoice()
{
    script::TalkSystem* talk = ITalkRecept::m_pOwner;
    switch (GetEventState()) {
    case 0: {
        SvHhaEvaluation* hha = &SvGetCurrentPlayer()->hhaHouse;
        // the theme of the house + 1 (0: none); its place is taken by "quit the challenge"
        const s32 theme = hha->HasTheme() ? hha->currentHouseTheme + 1 : 0;
        if (!m_IsFirstPage) {
            m_Page++;
            if (m_Page == THEME_CHOICE_PAGES) {
                m_Page = 0;
            }
        }
        if (talk == NULL) {
            return RESULT_WAIT;
        }
        if (talk->m_pChoice != NULL) {
            talk->StartChoice(THEME_CHOICE_NUM, THEME_CHOICE_CANCEL);
            s32 skip = 0;
            for (s32 i = 0; i < THEME_CHOICE_THEMES; i++) {
                if (static_cast<s32>(i + m_Page * THEME_CHOICE_THEMES) >= theme) {
                    skip = 1;
                }
                const s32 number = i + m_Page * THEME_CHOICE_THEMES + skip + STR_SELECT_SPNPC_QUIT_CHALLENGE;
                script::ChoiceItemData data;
                data.SetLabel(STR_SELECT_SPNPC, number, 0, 0, i + m_Page * THEME_CHOICE_THEMES + skip, 0);
                if (static_cast<u32>(number - STR_SELECT_SPNPC_THEME_HARMONIOUS) <=
                    STR_SELECT_SPNPC_THEME_QUIRKY - STR_SELECT_SPNPC_THEME_HARMONIOUS) {
                    data.SetPunctuation(2);
                }
                if (theme != 0 && m_Page == 0) {
                    // "quit the challenge" comes last on the first page
                    if (i == 0) {
                        talk->SetChoiceItem(THEME_CHOICE_THEMES - 1, &data);
                    } else {
                        talk->SetChoiceItem(i - 1, &data);
                    }
                } else {
                    talk->SetChoiceItem(i, &data);
                }
            }
            {
                script::ChoiceItemData data;
                data.SetLabel(STR_SELECT_SPNPC, STR_SELECT_SPNPC_CHOOSE_ANOTHER, 0, 0, THEME_CHOICE_ANOTHER, 0);
                talk->SetChoiceItem(THEME_CHOICE_THEMES, &data);
            }
            {
                script::ChoiceItemData data;
                data.SetLabel(STR_SELECT_SPNPC, STR_SELECT_SPNPC_NEVER_MIND, 0, 0, 0, 0);
                talk->SetChoiceItem(THEME_CHOICE_CANCEL, &data);
            }
        }
        talk->StopChoice();
        NextEventState();
        m_IsFirstPage = false;
        return RESULT_WAIT;
    }
    case 1:
        if (talk != NULL && talk->IsChoiceEnded()) {
            return RESULT_DONE;
        }
        return RESULT_WAIT;
    }
    return RESULT_NONE;
}

// 0x001EE338
s32 AcNpcSpHonma::TalkRecept::vf_0x144(u32* index, u32 param)
{
    const sead::FixedSafeString<32>* name = GetFlowName();
    if (name == NULL) {
        return RESULT_NONE;
    }
    if (name->compare(sead::SafeStringBase<char>(FILE_VIP)) == 0) {
        if (param == 0 || param != BRANCH_FIRST_TIME) {
            return RESULT_NONE;
        }
        if (Func2FC0D0()[FLAG_VIP_ASKED] != 0) {
            *index = 0;
        } else {
            *index = 1;
            Func2FC0D0()[FLAG_VIP_ASKED] = 1;
        }
        return RESULT_DONE;
    }
    if (name->compare(sead::SafeStringBase<char>(FILE_EXHIBITION)) == 0) {
        return BranchExhibition(index, param);
    }
    if (name->compare(sead::SafeStringBase<char>(FILE_COMMENTARY)) == 0) {
        return BranchCommentary(index, param);
    }
    if (name->compare(sead::SafeStringBase<char>(FILE_THEME)) == 0 && param == BRANCH_FIRST_TIME) {
        *index = m_Theme != 0 ? 0 : 1;
        return RESULT_DONE;
    }
    return RESULT_NONE;
}

// 0x001EE504
s32 AcNpcSpHonma::TalkRecept::vf_0x14C(u32* index, u32 param)
{
    const sead::FixedSafeString<32>* name = GetFlowName();
    if (name != NULL && name->compare(sead::SafeStringBase<char>(FILE_COMMENTARY)) == 0) {
        return BranchCommentary98(index, param);
    }
    return RESULT_NONE;
}

// 0x001EE590
s32 AcNpcSpHonma::TalkRecept::vf_0x15C(u32* index, u32 param)
{
    const sead::FixedSafeString<32>* name = GetFlowName();
    if (name == NULL || name->compare(sead::SafeStringBase<char>(FILE_COMMENTARY)) != 0 ||
        param != BRANCH_COMMENTARY_102_POINTS) {
        return RESULT_NONE;
    }
    *index = 0;
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return RESULT_NONE;
    }
    const u32 points = player->hhaHouse.hhaHousePoints;
    if (points <= POINTS_LEVEL_0) {
        *index = 0;
    } else if (points <= POINTS_LEVEL_1) {
        *index = 1;
    } else if (points <= POINTS_LEVEL_2) {
        *index = 2;
    } else if (points <= POINTS_LEVEL_3) {
        *index = 3;
    } else if (points <= POINTS_LEVEL_4) {
        *index = 4;
    } else if (points <= POINTS_LEVEL_5) {
        *index = 5;
    } else if (points < POINTS_LEVEL_6) {
        *index = 6;
    } else {
        *index = 7;
    }
    return RESULT_DONE;
}

// 0x001EE6CC
StrSpNpcHonmaHraLabel AcNpcSpHonma::TalkRecept::GetRoomWord(u32 room)
{
    StrSpNpcHonmaHraLabel word = STR_SPNPC_HONMA_HRA_FIRST_FLOOR_MAIN_ROOM;
    switch (room) {
    case SV_ROOM_MAIN: {
        // the main room of a house without side rooms is "the first-floor room"
        word = STR_SPNPC_HONMA_HRA_FIRST_FLOOR_ROOM;
        SvPlayerHouse* house = PlayerGetOwnHouse();
        if (house != NULL &&
            (house->GetRoomSize(SV_ROOM_RIGHT) != ROOM_SIZE_NONE ||
             house->GetRoomSize(SV_ROOM_LEFT) != ROOM_SIZE_NONE ||
             house->GetRoomSize(SV_ROOM_BACK) != ROOM_SIZE_NONE)) {
            word = STR_SPNPC_HONMA_HRA_FIRST_FLOOR_MAIN_ROOM;
        }
        break;
    }
    case SV_ROOM_UPSTAIRS:
        word = STR_SPNPC_HONMA_HRA_SECOND_FLOOR_ROOM;
        break;
    case SV_ROOM_RIGHT:
        word = STR_SPNPC_HONMA_HRA_RIGHT_WING;
        break;
    case SV_ROOM_LEFT:
        word = STR_SPNPC_HONMA_HRA_LEFT_WING;
        break;
    case SV_ROOM_BACK:
        word = STR_SPNPC_HONMA_HRA_BACK_ROOM;
        break;
    }
    return word;
}

// 0x001EE77C
s32 AcNpcSpHonma::TalkRecept::EventVip(u16 param0, u16 /* param1 */)
{
    switch (param0) {
    case EVENT_VIP_THEME_CHOICE:
        return SetupThemeChoice();
    case EVENT_VIP_THEME_MESSAGE: {
        s32 result = RESULT_NONE;
        switch (GetEventState()) {
        case 0: {
            const s32 theme = ITalkRecept::m_pOwner->m_pChoice->CallGetChosenItem()->m_Data;
            m_Theme = theme;
            m_ThemeMessage = theme + THEME_MESSAGE_OFFSET;
            sead::FixedSafeString<32> file{sead::SafeStringBase<char>(FILE_VIP)};
            if (GetFlowSeq(this) != NULL) {
                GetFlowSeq(this)->StartMessage(file, m_ThemeMessage);
            }
            m_IsFirstPage = true;
            NextEventState();
            result = RESULT_WAIT;
            break;
        }
        case 1: {
            sead::FixedSafeString<32> file{sead::SafeStringBase<char>(FILE_VIP)};
            if (GetFlowSeq(this) != NULL) {
                result = GetFlowSeq(this)->StartMessage(file, m_ThemeMessage);
                if (result == RESULT_DONE) {
                    NextEventState();
                    result = RESULT_WAIT;
                }
            }
            break;
        }
        case 2: {
            script::TalkSystem* talk = ITalkRecept::m_pOwner;
            if (talk != NULL) {
                talk->IsChoiceEnded();
            }
            result = RESULT_WAIT;
            break;
        }
        }
        return result;
    }
    case EVENT_VIP_SET_THEME: {
        SvPlayer* player = SvGetCurrentPlayer();
        if (m_Theme != 0) {
            player->hhaHouse.currentHouseTheme = m_Theme - 1;
        } else {
            player->hhaHouse.ClearTheme();
        }
        return RESULT_DONE;
    }
    case EVENT_VIP_END:
        m_Name = STR_SPNPC_NAME_LYLE;
        SetJumpName();
        SvGetCurrentPlayer()->playerFlags.talkToLyleForTheFirstTime = 1;
        return RESULT_DONE;
    }
    return RESULT_NONE;
}

// 0x001EE9F4
s32 AcNpcSpHonma::TalkRecept::EventTheme(u16 param0, u16 /* param1 */)
{
    switch (param0) {
    case EVENT_THEME_CHOICE:
        return SetupThemeChoice();
    case EVENT_THEME_MESSAGE: {
        s32 result = RESULT_NONE;
        switch (GetEventState()) {
        case 0: {
            const s32 theme = ITalkRecept::m_pOwner->m_pChoice->CallGetChosenItem()->m_Data;
            m_Theme = theme;
            m_ThemeMessage = theme + THEME_MESSAGE_OFFSET;
            sead::FixedSafeString<32> file{sead::SafeStringBase<char>(FILE_EXHIBITION)};
            if (GetFlowSeq(this) != NULL) {
                GetFlowSeq(this)->StartMessage(file, m_ThemeMessage);
            }
            m_IsFirstPage = true;
            NextEventState();
            result = RESULT_WAIT;
            break;
        }
        case 1: {
            sead::FixedSafeString<32> file{sead::SafeStringBase<char>(FILE_EXHIBITION)};
            if (GetFlowSeq(this) != NULL) {
                result = GetFlowSeq(this)->StartMessage(file, m_ThemeMessage);
                if (result == RESULT_DONE) {
                    NextEventState();
                    result = RESULT_WAIT;
                }
            }
            break;
        }
        case 2: {
            result = RESULT_WAIT;
            script::TalkSystem* talk = ITalkRecept::m_pOwner;
            if (talk != NULL && talk->IsChoiceEnded()) {
                // the name of the chosen theme (m_Theme 0 is "quit the challenge")
                SetPhraseWord(STR_SELECT_SPNPC, m_Theme + STR_SELECT_SPNPC_QUIT_CHALLENGE, WORD_THEME);
                result = RESULT_DONE;
            }
            break;
        }
        }
        return result;
    }
    case EVENT_THEME_SET: {
        SvPlayer* player = SvGetCurrentPlayer();
        if (m_Theme == 0) {
            if (!(player->hhaUnk2 & LAST_THEME_SET)) {
                player->hhaUnk2 = player->hhaHouse.currentHouseTheme | LAST_THEME_SET;
            }
            player->hhaHouse.ClearTheme();
        } else {
            if (!(player->hhaUnk2 & LAST_THEME_SET)) {
                u8 theme = player->hhaHouse.currentHouseTheme;
                if (!(player->hhaHouse.evaluationType & EVALUATION_TYPE_VIP)) {
                    theme = THEME_NONE;
                }
                player->hhaUnk2 = theme | LAST_THEME_SET;
            }
            player->hhaHouse.currentHouseTheme = m_Theme - 1;
        }
        return RESULT_DONE;
    }
    }
    return RESULT_NONE;
}

inline s32 AcNpcSpHonma::TalkRecept::CommentItem(u16 item, u8 kind, u8 value)
{
    script::FlowSeq* seq = GetFlowSeq(this);
    sead::FixedSafeString<32> file{sead::SafeStringBase<char>(FILE_COMMENTARY)};
    if (seq == NULL) {
        return RESULT_WAIT;
    }
    if (IsFirstCall()) {
        m_Message = NPC_HONMA_COMMENTARY_INTERIOR_THEME;
        switch (kind) {
        case COMMENT_KIND_THEME: {
            SvFgName name(static_cast<SvFgName::ID>(item));
            SetItemWord(&name, WORD_ITEM);
            SetPhraseWord(STR_SELECT_SPNPC, value + STR_SELECT_SPNPC_THEME_HARMONIOUS, WORD_THEME);
            break;
        }
        case COMMENT_KIND_FULL_SET: {
            m_Message = NPC_HONMA_COMMENTARY_FULL_SET;
            SvFgName name(static_cast<SvFgName::ID>(item));
            SetItemWord(&name, WORD_ITEM);
            break;
        }
        case COMMENT_KIND_COLOR: {
            m_Message = NPC_HONMA_COMMENTARY_COLOR;
            SvFgName name(static_cast<SvFgName::ID>(item));
            SetItemWord(&name, WORD_ITEM);
            SetPhraseWord(STR_COLOR, value - 1, WORD_COLOR);
            break;
        }
        case COMMENT_KIND_LUCKY: {
            SvFgName name(static_cast<SvFgName::ID>(item));
            SetItemWord(&name, WORD_ITEM);
            if (value == LUCKY_YELLOW_WEST) {
                m_Message = NPC_HONMA_COMMENTARY_LUCKY_YELLOW_WEST;
            } else if (value == LUCKY_RED_EAST) {
                m_Message = NPC_HONMA_COMMENTARY_LUCKY_RED_EAST;
            } else if (value == LUCKY_GREEN_SOUTH) {
                m_Message = NPC_HONMA_COMMENTARY_LUCKY_GREEN_SOUTH;
            }
            break;
        }
        case COMMENT_KIND_SERIES_3: {
            m_Message = NPC_HONMA_COMMENTARY_SERIES_3;
            SvFgName name(static_cast<SvFgName::ID>(item));
            SetItemWord(&name, WORD_ITEM);
            SetPhraseWord(STR_ITEM_SERIES, Func769B68(&name), WORD_SERIES);
            break;
        }
        case COMMENT_KIND_SERIES_2: {
            m_Message = NPC_HONMA_COMMENTARY_SERIES_2;
            SvFgName name(static_cast<SvFgName::ID>(item));
            SetItemWord(&name, WORD_ITEM);
            SetPhraseWord(STR_ITEM_SERIES, Func769B68(&name), WORD_SERIES);
            break;
        }
        case COMMENT_KIND_SERIES_1: {
            m_Message = NPC_HONMA_COMMENTARY_SERIES_1;
            SvFgName name(static_cast<SvFgName::ID>(item));
            SetItemWord(&name, WORD_ITEM);
            SetPhraseWord(STR_ITEM_SERIES, Func769B68(&name), WORD_SERIES);
            break;
        }
        case COMMENT_KIND_COLLECTION: {
            SvFgName name(static_cast<SvFgName::ID>(item));
            SetItemWord(&name, WORD_ITEM);
            switch (value - COLLECTION_FIRST) {
            case 0:
                m_Message = NPC_HONMA_COMMENTARY_COLLECTION_INSTRUMENTS;
                break;
            case 1:
                m_Message = NPC_HONMA_COMMENTARY_COLLECTION_ART;
                break;
            case 2:
                m_Message = NPC_HONMA_COMMENTARY_COLLECTION_MODELS;
                break;
            case 3:
                m_Message = NPC_HONMA_COMMENTARY_COLLECTION_PLANTS;
                break;
            case 4:
                m_Message = NPC_HONMA_COMMENTARY_COLLECTION_DOLLS;
                break;
            }
            break;
        }
        }
    }
    return seq->StartMessage(file, m_Message);
}

inline s32 AcNpcSpHonma::TalkRecept::CommentPoints(u16 item, u8 kind)
{
    script::FlowSeq* seq = GetFlowSeq(this);
    sead::FixedSafeString<32> file{sead::SafeStringBase<char>(FILE_COMMENTARY)};
    if (seq == NULL) {
        return RESULT_NONE;
    }
    if (IsFirstCall()) {
        switch (kind) {
        case POINTS_KIND_POINTS: {
            m_Message = NPC_HONMA_COMMENTARY_ITEM_POINTS;
            SvFgName name(static_cast<SvFgName::ID>(item));
            u32 points = 0;
            const item::ParamItemEntry* entry = item::GetParamItemEntry(name);
            if (entry != NULL) {
                points = Func74926C(entry);
            }
            SetItemWord(&name, WORD_ITEM);
            SetNumberWord(points, WORD_POINTS, NUMBER_DIGITS, NUMBER_DIGITS);
            break;
        }
        case POINTS_KIND_HARD_TO_OBTAIN: {
            m_Message = NPC_HONMA_COMMENTARY_ITEM_HARD_TO_OBTAIN;
            SvFgName name(static_cast<SvFgName::ID>(item));
            SetItemWord(&name, WORD_ITEM);
            break;
        }
        case POINTS_KIND_COLLECTORS_PIECE: {
            m_Message = NPC_HONMA_COMMENTARY_ITEM_COLLECTORS_PIECE;
            SvFgName name(static_cast<SvFgName::ID>(item));
            SetItemWord(&name, WORD_ITEM);
            break;
        }
        case POINTS_KIND_EMPTY_99: {
            m_Message = NPC_HONMA_COMMENTARY_ITEM_EMPTY_99;
            SvFgName name(static_cast<SvFgName::ID>(item));
            SetItemWord(&name, WORD_ITEM);
            break;
        }
        case POINTS_KIND_EMPTY_100: {
            m_Message = NPC_HONMA_COMMENTARY_ITEM_EMPTY_100;
            SvFgName name(static_cast<SvFgName::ID>(item));
            SetItemWord(&name, WORD_ITEM);
            break;
        }
        }
    }
    return seq->StartMessage(file, m_Message);
}

// 0x001EED38
s32 AcNpcSpHonma::TalkRecept::EventCommentary(u16 param0, u16 /* param1 */)
{
    SvPlayer* player = g_pSvCurrentPlayer;
    if (player == NULL) {
        return RESULT_NONE;
    }
    SvHhaEvaluation* hha = &player->hhaHouse;
    switch (param0) {
    case EVENT_COMMENTARY_ITEM_1:
        return CommentItem(hha->hhaItem1, hha->houseUnk3, hha->houseUnk4);
    case EVENT_COMMENTARY_ITEM_2:
        return CommentItem(hha->hhaItem2, hha->houseUnk5, hha->houseUnk6);
    case EVENT_COMMENTARY_ITEM_3:
        return CommentPoints(hha->hhaItem3, hha->houseUnk7);
    case EVENT_COMMENTARY_ITEM_4:
        return CommentPoints(hha->hhaItem4, hha->houseUnk8);
    case EVENT_COMMENTARY_BONUS: {
        script::FlowSeq* seq = GetFlowSeq(this);
        sead::FixedSafeString<32> file{sead::SafeStringBase<char>(FILE_COMMENTARY)};
        if (seq == NULL) {
            return RESULT_NONE;
        }
        if (GetEventState() == 0) {
            bool isItemWord = true;
            switch (hha->houseUnk9) {
            case BONUS_KIND_SEA_CREATURE:
                m_Message = NPC_HONMA_COMMENTARY_BONUS_SEA_CREATURE;
                break;
            case BONUS_KIND_MONTH:
                m_Message = NPC_HONMA_COMMENTARY_BONUS_FEBRUARY;
                switch (time::GetCurrentDate()->month) {
                case MONTH_FEBRUARY:
                    m_Message = NPC_HONMA_COMMENTARY_BONUS_FEBRUARY;
                    break;
                case MONTH_MARCH:
                    m_Message = NPC_HONMA_COMMENTARY_BONUS_MARCH;
                    break;
                case MONTH_APRIL:
                    m_Message = NPC_HONMA_COMMENTARY_BONUS_APRIL;
                    break;
                case MONTH_MAY:
                    m_Message = NPC_HONMA_COMMENTARY_BONUS_MAY;
                    break;
                case MONTH_JUNE:
                    m_Message = NPC_HONMA_COMMENTARY_BONUS_JUNE;
                    break;
                case MONTH_AUGUST:
                    m_Message = NPC_HONMA_COMMENTARY_BONUS_AUGUST;
                    break;
                case MONTH_OCTOBER:
                    m_Message = NPC_HONMA_COMMENTARY_BONUS_OCTOBER;
                    break;
                case MONTH_NOVEMBER:
                    m_Message = NPC_HONMA_COMMENTARY_BONUS_NOVEMBER;
                    break;
                case MONTH_DECEMBER:
                    m_Message = NPC_HONMA_COMMENTARY_BONUS_DECEMBER;
                    break;
                }
                break;
            case BONUS_KIND_BIRTHDAY:
                m_Message = NPC_HONMA_COMMENTARY_BONUS_BIRTHDAY;
                break;
            case BONUS_KIND_LUCKY_COLOR:
                m_Message = NPC_HONMA_COMMENTARY_BONUS_LUCKY_COLOR;
                break;
            case BONUS_KIND_FRIENDSHIP: {
                // the villager of the picture
                m_Message = NPC_HONMA_COMMENTARY_BONUS_FRIENDSHIP;
                SvFgName name(static_cast<SvFgName::ID>(hha->hhaItem5));
                SetItemWord(&name, WORD_ITEM);
                const u32 villager = item::GetIndex(name);
                if (villager < VILLAGER_ID_NUM) {
                    SetVillagerIdWord(villager, 0);
                }
                isItemWord = false;
                break;
            }
            case BONUS_KIND_BUG:
                m_Message = NPC_HONMA_COMMENTARY_BONUS_BUG;
                break;
            case BONUS_KIND_NECESSITIES_MORE:
                if (m_IsSecondMessage) {
                    m_IsSecondMessage = false;
                    m_Message = NPC_HONMA_COMMENTARY_NECESSITIES_BONUS_MORE;
                    isItemWord = false;
                } else {
                    m_Message = NPC_HONMA_COMMENTARY_NECESSITIES;
                    m_IsSecondMessage = true;
                }
                break;
            case BONUS_KIND_NECESSITIES:
                if (m_IsSecondMessage) {
                    m_IsSecondMessage = false;
                    m_Message = NPC_HONMA_COMMENTARY_NECESSITIES_BONUS;
                    isItemWord = false;
                } else {
                    m_Message = NPC_HONMA_COMMENTARY_NECESSITIES;
                    m_IsSecondMessage = true;
                }
                break;
            case BONUS_KIND_DEDUCTION_FLOOR: {
                SvPlayerHouse* house = static_cast<SvPlayerHouse*>(PlayerGetOwnHouse2());
                if (house != NULL) {
                    if (house->GetRoomSize(SV_ROOM_UPSTAIRS) == ROOM_SIZE_NONE) {
                        m_Message = NPC_HONMA_COMMENTARY_DEDUCTION_FLOOR;
                    } else {
                        m_Message = NPC_HONMA_COMMENTARY_DEDUCTION_FLOOR_ROOM;
                        SetPhraseWord(STR_SPNPC_HONMA_HRA, GetRoomWord(hha->houseUnk10), WORD_ROOM);
                    }
                }
                break;
            }
            case BONUS_KIND_DEDUCTION_WALL: {
                SvPlayerHouse* house = static_cast<SvPlayerHouse*>(PlayerGetOwnHouse2());
                if (house != NULL) {
                    if (house->GetRoomSize(SV_ROOM_UPSTAIRS) == ROOM_SIZE_NONE) {
                        m_Message = NPC_HONMA_COMMENTARY_DEDUCTION_WALL;
                    } else {
                        m_Message = NPC_HONMA_COMMENTARY_DEDUCTION_WALL_ROOM;
                        SetPhraseWord(STR_SPNPC_HONMA_HRA, GetRoomWord(hha->houseUnk10), WORD_ROOM);
                    }
                }
                break;
            }
            default:
                // no bonus
                m_Message = 0;
                return RESULT_DONE;
            }
            if (isItemWord) {
                SvFgName name(static_cast<SvFgName::ID>(hha->hhaItem5));
                SetItemWord(&name, WORD_ITEM);
            }
            SetEventState(1);
        }
        if (m_Message == 0) {
            return RESULT_NONE;
        }
        const s32 result = seq->StartMessage(file, m_Message);
        if (result == RESULT_DONE && m_IsSecondMessage) {
            // the second message of the necessities follows
            SetEventState(0);
            return RESULT_WAIT;
        }
        return result;
    }
    case EVENT_COMMENTARY_NECESSITIES: {
        script::FlowSeq* seq = GetFlowSeq(this);
        sead::FixedSafeString<32> file{sead::SafeStringBase<char>(FILE_COMMENTARY)};
        if (seq == NULL) {
            return RESULT_NONE;
        }
        if (GetEventState() == 0) {
            switch ((player->hasDeductions & NECESSITIES_MASK) >> NECESSITIES_SHIFT) {
            case NECESSITIES_STEP_FIRST: {
                // the bonus or the deduction comes by chance if both are possible
                const u32 random = GetRandom(NECESSITIES_RANDOM);
                const bool isBonus = Func70F9F0(hha);
                const bool isDeduction = Func70F9FC(hha);
                if ((isBonus && !isDeduction) || (isBonus && isDeduction && random < NECESSITIES_RANDOM_HALF)) {
                    SvPlayer* current = SvGetCurrentPlayer();
                    if (current != NULL) {
                        current->hasDeductions |= NECESSITIES_FIRST_BONUS;
                    }
                } else if ((isDeduction && !isBonus) ||
                           (isBonus && isDeduction && random - NECESSITIES_RANDOM_HALF < NECESSITIES_RANDOM_HALF)) {
                    SvPlayer* current = SvGetCurrentPlayer();
                    if (current != NULL) {
                        current->hasDeductions |= NECESSITIES_FIRST_DEDUCTION;
                    }
                } else {
                    SvPlayer* current = SvGetCurrentPlayer();
                    if (current != NULL) {
                        current->hasDeductions |= NECESSITIES_FIRST_NONE;
                    }
                }
                SetEventState(0);
                return RESULT_WAIT;
            }
            case NECESSITIES_STEP_BONUS:
                if (Func70F9E0(hha)) {
                    if (m_IsSecondMessage) {
                        m_IsSecondMessage = false;
                        m_Message = NPC_HONMA_COMMENTARY_NECESSITIES_BONUS_MORE;
                        SetEventState(1);
                        break;
                    }
                } else if (m_IsSecondMessage) {
                    m_IsSecondMessage = false;
                    m_Message = NPC_HONMA_COMMENTARY_NECESSITIES_BONUS;
                    SetEventState(1);
                    break;
                }
                {
                    m_Message = NPC_HONMA_COMMENTARY_NECESSITIES;
                    m_IsSecondMessage = true;
                    SvFgName name(static_cast<SvFgName::ID>(hha->hhaItem5));
                    SetItemWord(&name, WORD_ITEM);
                }
                SetEventState(1);
                break;
            case NECESSITIES_STEP_DEDUCTION: {
                if (hha->houseUnk9 == BONUS_KIND_DEDUCTION_FLOOR) {
                    SvPlayerHouse* house = static_cast<SvPlayerHouse*>(PlayerGetOwnHouse2());
                    if (house != NULL) {
                        if (house->GetRoomSize(SV_ROOM_UPSTAIRS) == ROOM_SIZE_NONE) {
                            m_Message = NPC_HONMA_COMMENTARY_DEDUCTION_FLOOR;
                        } else {
                            m_Message = NPC_HONMA_COMMENTARY_DEDUCTION_FLOOR_ROOM;
                            SetPhraseWord(STR_SPNPC_HONMA_HRA, GetRoomWord(hha->houseUnk10), WORD_ROOM);
                        }
                    }
                } else {
                    SvPlayerHouse* house = static_cast<SvPlayerHouse*>(PlayerGetOwnHouse2());
                    if (house != NULL) {
                        if (house->GetRoomSize(SV_ROOM_UPSTAIRS) == ROOM_SIZE_NONE) {
                            m_Message = NPC_HONMA_COMMENTARY_DEDUCTION_WALL;
                        } else {
                            m_Message = NPC_HONMA_COMMENTARY_DEDUCTION_WALL_ROOM;
                            SetPhraseWord(STR_SPNPC_HONMA_HRA, GetRoomWord(hha->houseUnk10), WORD_ROOM);
                        }
                    }
                }
                SvFgName name(static_cast<SvFgName::ID>(hha->hhaItem5));
                SetItemWord(&name, WORD_ITEM);
                SetEventState(1);
                break;
            }
            default:
                return RESULT_DONE;
            }
        }
        const s32 result = seq->StartMessage(file, m_Message);
        if (result != RESULT_DONE) {
            return result;
        }
        if (m_IsSecondMessage) {
            SetEventState(0);
            return RESULT_WAIT;
        }
        return result;
    }
    case EVENT_COMMENTARY_ADVICE: {
        script::FlowSeq* seq = GetFlowSeq(this);
        sead::FixedSafeString<32> file{sead::SafeStringBase<char>(FILE_COMMENTARY)};
        if (seq == NULL) {
            return RESULT_NONE;
        }
        if (GetEventState() == 0) {
            switch (hha->futureAdvice) {
            case 0:
                m_Message = NPC_HONMA_COMMENTARY_ADVICE_POINTS;
                break;
            case 1:
                m_Message = NPC_HONMA_COMMENTARY_ADVICE_THEMES;
                break;
            case 2:
                m_Message = NPC_HONMA_COMMENTARY_ADVICE_SETS;
                break;
            case 3:
                m_Message = NPC_HONMA_COMMENTARY_ADVICE_COLOR;
                break;
            case 4:
                m_Message = NPC_HONMA_COMMENTARY_ADVICE_FENG_SHUI;
                break;
            case 5:
                m_Message = NPC_HONMA_COMMENTARY_ADVICE_SERIES;
                break;
            case 6:
                m_Message = NPC_HONMA_COMMENTARY_ADVICE_HAPPY_ITEMS;
                break;
            case 7:
                m_Message = NPC_HONMA_COMMENTARY_ADVICE_NECESSITIES;
                break;
            case 8:
                m_Message = NPC_HONMA_COMMENTARY_ADVICE_CATEGORIES;
                break;
            case 9:
                m_Message = NPC_HONMA_COMMENTARY_ADVICE_NEATNESS;
                break;
            }
        }
        return seq->StartMessage(file, m_Message);
    }
    case EVENT_COMMENTARY_THEME_BONUS: {
        script::FlowSeq* seq = GetFlowSeq(this);
        sead::FixedSafeString<32> file{sead::SafeStringBase<char>(FILE_COMMENTARY)};
        if (seq == NULL) {
            return RESULT_NONE;
        }
        if (GetEventState() == 0) {
            const u16 item = hha->hhaItem7;
            u32 kind;
            {
                SvFgName name(static_cast<SvFgName::ID>(item));
                kind = Func6FC1BC(&name);
            }
            switch (kind) {
            case HAPPY_KIND_LUCKY_COLOR:
                m_Message = NPC_HONMA_COMMENTARY_BONUS_LUCKY_COLOR;
                break;
            case HAPPY_KIND_BIRTHDAY:
                m_Message = NPC_HONMA_COMMENTARY_BONUS_BIRTHDAY;
                break;
            case HAPPY_KIND_FRIENDSHIP: {
                m_Message = NPC_HONMA_COMMENTARY_BONUS_FRIENDSHIP;
                SvFgName name(static_cast<SvFgName::ID>(item));
                const u32 villager = item::GetIndex(name);
                if (villager < VILLAGER_ID_NUM) {
                    SetVillagerIdWord(villager, 0);
                }
                break;
            }
            case HAPPY_KIND_SEA_CREATURE_FIRST:
            case HAPPY_KIND_SEA_CREATURE_FIRST + 1:
            case HAPPY_KIND_SEA_CREATURE_FIRST + 2:
            case HAPPY_KIND_SEA_CREATURE_LAST:
                m_Message = NPC_HONMA_COMMENTARY_BONUS_SEA_CREATURE;
                break;
            case HAPPY_KIND_BUG_FIRST:
            case HAPPY_KIND_BUG_FIRST + 1:
            case HAPPY_KIND_BUG_FIRST + 2:
            case HAPPY_KIND_BUG_LAST:
                m_Message = NPC_HONMA_COMMENTARY_BONUS_BUG;
                break;
            case HAPPY_KIND_FEBRUARY:
                m_Message = NPC_HONMA_COMMENTARY_BONUS_FEBRUARY;
                break;
            case HAPPY_KIND_MARCH:
                m_Message = NPC_HONMA_COMMENTARY_BONUS_MARCH;
                break;
            case HAPPY_KIND_APRIL:
                m_Message = NPC_HONMA_COMMENTARY_BONUS_APRIL;
                break;
            case HAPPY_KIND_MAY:
                m_Message = NPC_HONMA_COMMENTARY_BONUS_MAY;
                break;
            case HAPPY_KIND_JUNE:
                m_Message = NPC_HONMA_COMMENTARY_BONUS_JUNE;
                break;
            case HAPPY_KIND_AUGUST:
                m_Message = NPC_HONMA_COMMENTARY_BONUS_AUGUST;
                break;
            case HAPPY_KIND_OCTOBER:
                m_Message = NPC_HONMA_COMMENTARY_BONUS_OCTOBER;
                break;
            case HAPPY_KIND_NOVEMBER:
                m_Message = NPC_HONMA_COMMENTARY_BONUS_NOVEMBER;
                break;
            case HAPPY_KIND_DECEMBER:
                m_Message = NPC_HONMA_COMMENTARY_BONUS_DECEMBER;
                break;
            }
            SvFgName name(static_cast<SvFgName::ID>(item));
            SetItemWord(&name, WORD_ITEM);
        }
        return seq->StartMessage(file, m_Message);
    }
    }
    return RESULT_NONE;
}

// 0x001F04D4
s32 AcNpcSpHonma::TalkRecept::EventExhibition(u16 param0, u16 /* param1 */)
{
    switch (param0) {
    case EVENT_EXHIBITION_THEME_CHOICE:
        return SetupThemeChoice();
    case EVENT_EXHIBITION_THEME_MESSAGE: {
        s32 result = RESULT_NONE;
        switch (GetEventState()) {
        case 0: {
            const s32 theme = ITalkRecept::m_pOwner->m_pChoice->CallGetChosenItem()->m_Data;
            m_Theme = theme;
            m_ThemeMessage = theme + THEME_MESSAGE_OFFSET;
            sead::FixedSafeString<32> file{sead::SafeStringBase<char>(FILE_EXHIBITION)};
            if (GetFlowSeq(this) != NULL) {
                GetFlowSeq(this)->StartMessage(file, m_ThemeMessage);
            }
            m_IsFirstPage = true;
            NextEventState();
            result = RESULT_WAIT;
            break;
        }
        case 1: {
            sead::FixedSafeString<32> file{sead::SafeStringBase<char>(FILE_EXHIBITION)};
            if (GetFlowSeq(this) != NULL) {
                result = GetFlowSeq(this)->StartMessage(file, m_ThemeMessage);
                if (result == RESULT_DONE) {
                    NextEventState();
                    result = RESULT_WAIT;
                }
            }
            break;
        }
        case 2: {
            result = RESULT_WAIT;
            script::TalkSystem* talk = ITalkRecept::m_pOwner;
            if (talk != NULL && talk->IsChoiceEnded()) {
                SetPhraseWord(STR_SELECT_SPNPC, m_Theme + STR_SELECT_SPNPC_QUIT_CHALLENGE, WORD_THEME);
                result = RESULT_DONE;
            }
            break;
        }
        }
        return result;
    }
    case EVENT_EXHIBITION_SET_THEME: {
        SvPlayer* player = SvGetCurrentPlayer();
        if (m_Theme != 0) {
            player->hhaHouse.currentHouseTheme = m_Theme - 1;
        } else {
            player->hhaHouse.ClearTheme();
        }
        return RESULT_DONE;
    }
    case EVENT_EXHIBITION_UNKNOWN_3:
        return RESULT_DONE;
    case EVENT_EXHIBITION_STORY: {
        SvPlayer* player = SvGetCurrentPlayer();
        u32 story = player->lyleFlag.lyleWhatsNew;
        if (player->lyleFlag.hasAskedWhatsNew) {
            story += STORY_NUM;
        }
        sead::FixedSafeString<32> file{sead::SafeStringBase<char>(FILE_3P)};
        const s32 result = GetFlowSeq(this)->StartMessage(file, s_StoryMessages[story]);
        if (result == RESULT_DONE) {
            player->lyleFlag.hasAskedWhatsNew = 1;
        }
        return result;
    }
    case EVENT_EXHIBITION_GOLD_CHOICE: {
        script::TalkSystem* talk = ITalkRecept::m_pOwner;
        switch (GetEventState()) {
        case 0: {
            SvPlayer* player = SvGetCurrentPlayer();
            if (player == NULL) {
                return RESULT_NONE;
            }
            u32 num = player->hhaHouse.goldExteriorsUnlocked;
            if (num > GOLD_EXTERIOR_NUM) {
                num = GOLD_EXTERIOR_NUM;
            }
            if (talk == NULL) {
                return RESULT_WAIT;
            }
            if (talk->m_pChoice != NULL) {
                talk->StartChoice(num, -1);
                for (u32 i = 0; i < num; i++) {
                    script::ChoiceItemData data;
                    SvFgName item(static_cast<SvFgName::ID>(s_GoldExteriors[i]));
                    script::WordFix<33> word = item.GetName(NULL);
                    data.SetWord(&word, 0, 0, i, 0);
                    data.SetPunctuation(0);
                    talk->SetChoiceItem(i, &data);
                }
            }
            talk->StopChoice();
            NextEventState();
            return RESULT_WAIT;
        }
        case 1:
            if (talk == NULL || !talk->IsChoiceEnded()) {
                return RESULT_WAIT;
            } else {
                const u32 chosen = talk->m_pChoice->CallGetChosenItem()->m_Data;
                if (chosen < GOLD_EXTERIOR_NUM) {
                    m_GoldItem = SvFgName(static_cast<SvFgName::ID>(s_GoldExteriors[chosen]));
                    SetItemWord(&m_GoldItem, 0);
                }
            }
            return RESULT_DONE;
        }
        return RESULT_NONE;
    }
    case EVENT_EXHIBITION_GOLD_MESSAGE: {
        script::FlowSeq* seq = GetFlowSeq(this);
        sead::FixedSafeString<32> file{sead::SafeStringBase<char>(FILE_EXHIBITION)};
        if (seq == NULL) {
            return RESULT_WAIT;
        }
        if (IsFirstCall()) {
            SvPlayer* player = SvGetCurrentPlayer();
            if (player != NULL) {
                switch (player->hhaHouse.goldExteriorsUnlocked) {
                case 1:
                    m_Message = NPC_HONMA_EXHIBITION_GOLD_EXTERIOR_1;
                    break;
                case 2:
                    m_Message = NPC_HONMA_EXHIBITION_GOLD_EXTERIOR_2;
                    break;
                case 3:
                    m_Message = NPC_HONMA_EXHIBITION_GOLD_EXTERIOR_3;
                    break;
                case 4:
                    m_Message = NPC_HONMA_EXHIBITION_GOLD_EXTERIOR_4;
                    break;
                case 5:
                    m_Message = NPC_HONMA_EXHIBITION_GOLD_EXTERIOR_5;
                    break;
                }
            }
        }
        return seq->StartMessage(file, m_Message);
    }
    case EVENT_EXHIBITION_GOLD_ORDER: {
        SvPlayerHouse* house = PlayerGetOwnHouse();
        if (house == NULL || m_GoldItem.IsEmpty()) {
            return RESULT_DONE;
        }
        switch (m_GoldItem.GetKind()) {
        case item::KIND_HOUSE_POST:
            house->SetExterior2Mailbox(&m_GoldItem);
            break;
        case item::KIND_HOUSE_CIRCLE_DOOR:
        case item::KIND_HOUSE_RECTANGLE_DOOR:
            house->SetExterior2Door(&m_GoldItem);
            break;
        case item::KIND_HOUSE_ROOF:
            house->SetExterior2Roof(&m_GoldItem);
            break;
        case item::KIND_HOUSE_FENCE:
            house->SetExterior2Fence(&m_GoldItem);
            break;
        case item::KIND_HOUSE_WALL:
            house->SetExterior2Wall(&m_GoldItem);
            break;
        default:
            return RESULT_NONE;
        }
        return RESULT_DONE;
    }
    case EVENT_EXHIBITION_POINTS: {
        script::FlowSeq* seq = GetFlowSeq(this);
        sead::FixedSafeString<32> file{sead::SafeStringBase<char>(FILE_EXHIBITION)};
        if (seq == NULL) {
            return RESULT_WAIT;
        }
        if (IsFirstCall()) {
            SvPlayer* player = SvGetCurrentPlayer();
            if (player != NULL) {
                const u32 points = player->hhaHouse.hhaHousePoints;
                if (player->hhaHouse.evaluationType & EVALUATION_TYPE_VIP) {
                    if (points >= POINTS_1100000) {
                        m_Message = NPC_HONMA_EXHIBITION_POINTS_1100000;
                    } else if (points >= POINTS_900000) {
                        m_Message = NPC_HONMA_EXHIBITION_POINTS_900000;
                    } else if (points >= POINTS_700000) {
                        m_Message = NPC_HONMA_EXHIBITION_POINTS_700000;
                    } else if (points >= POINTS_500000) {
                        m_Message = NPC_HONMA_EXHIBITION_POINTS_500000;
                    } else if (points >= POINTS_300000) {
                        m_Message = NPC_HONMA_EXHIBITION_POINTS_300000;
                    }
                } else {
                    if (points >= POINTS_150000) {
                        m_Message = NPC_HONMA_EXHIBITION_POINTS_150000;
                    } else if (points >= POINTS_100000) {
                        m_Message = NPC_HONMA_EXHIBITION_POINTS_100000;
                    } else if (points >= POINTS_90000) {
                        m_Message = NPC_HONMA_EXHIBITION_POINTS_90000;
                    } else if (points >= POINTS_70000) {
                        m_Message = NPC_HONMA_EXHIBITION_POINTS_70000;
                    } else if (points >= POINTS_50000) {
                        m_Message = NPC_HONMA_EXHIBITION_POINTS_50000;
                    } else if (points >= POINTS_30000) {
                        m_Message = NPC_HONMA_EXHIBITION_POINTS_30000;
                    } else if (points >= POINTS_20000) {
                        m_Message = NPC_HONMA_EXHIBITION_POINTS_20000;
                    } else if (points >= POINTS_10000) {
                        m_Message = NPC_HONMA_EXHIBITION_POINTS_10000;
                    }
                }
            }
        }
        return seq->StartMessage(file, m_Message);
    }
    }
    return RESULT_NONE;
}

// 0x001F0DE8
s32 AcNpcSpHonma::TalkRecept::BranchCommentary(u32* index, u32 param)
{
    switch (param) {
    case BRANCH_COMMENTARY_EVALUATION_TYPE: {
        SvPlayer* player = SvGetCurrentPlayer();
        *index = player != NULL && (player->hhaHouse.evaluationType & EVALUATION_TYPE_VIP) ? 1 : 0;
        break;
    }
    case BRANCH_COMMENTARY_SMALL_HOUSE: {
        SvPlayerHouse* house = static_cast<SvPlayerHouse*>(PlayerGetOwnHouse2());
        *index = house == NULL || house->GetRoomSize(SV_ROOM_UPSTAIRS) == ROOM_SIZE_NONE ? 1 : 0;
        break;
    }
    case BRANCH_COMMENTARY_ROOM_3: {
        *index = 1;
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            return RESULT_NONE;
        }
        SvHhaEvaluation* hha = &player->hhaHouse;
        if (hha->houseUnk2 == HOUSE_ROOM_3) {
            *index = 0;
            const StrSpNpcHonmaHraLabel room = GetRoomWord(hha->houseUnk1);
            script::StrMgr* mgr = script::StrMgr::s_pInstance;
            if (mgr != NULL) {
                script::WordRes word;
                mgr->Find(&word, STR_SPNPC_HONMA_HRA, room);
                SetTag5_32(word, WORD_ROOM);
            }
        }
        break;
    }
    case BRANCH_COMMENTARY_ROOM_2: {
        *index = 1;
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            return RESULT_NONE;
        }
        SvHhaEvaluation* hha = &player->hhaHouse;
        if (hha->houseUnk2 == HOUSE_ROOM_2) {
            *index = 0;
            const StrSpNpcHonmaHraLabel room = GetRoomWord(hha->houseUnk1);
            script::StrMgr* mgr = script::StrMgr::s_pInstance;
            if (mgr != NULL) {
                script::WordRes word;
                mgr->Find(&word, STR_SPNPC_HONMA_HRA, room);
                SetTag5_32(word, WORD_ROOM);
            }
        }
        break;
    }
    case BRANCH_COMMENTARY_ROOM_1: {
        *index = 1;
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            return RESULT_NONE;
        }
        SvHhaEvaluation* hha = &player->hhaHouse;
        if (hha->houseUnk2 == HOUSE_ROOM_1) {
            *index = 0;
        }
        const StrSpNpcHonmaHraLabel room = GetRoomWord(hha->houseUnk1);
        script::StrMgr* mgr = script::StrMgr::s_pInstance;
        if (mgr != NULL) {
            script::WordRes word;
            mgr->Find(&word, STR_SPNPC_HONMA_HRA, room);
            SetTag5_32(word, WORD_ROOM);
        }
        break;
    }
    case BRANCH_COMMENTARY_ROOM_0: {
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            break;
        }
        SvHhaEvaluation* hha = &player->hhaHouse;
        if (hha->houseUnk0 == 0) {
            *index = 1;
        } else {
            *index = 0;
            const StrSpNpcHonmaHraLabel room = GetRoomWord(hha->houseUnk1);
            script::StrMgr* mgr = script::StrMgr::s_pInstance;
            if (mgr != NULL) {
                script::WordRes word;
                mgr->Find(&word, STR_SPNPC_HONMA_HRA, room);
                SetTag5_32(word, WORD_ROOM);
            }
        }
        break;
    }
    case BRANCH_COMMENTARY_ITEM: {
        *index = 1;
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            return RESULT_NONE;
        }
        SvHhaEvaluation* hha = &player->hhaHouse;
        if (m_IsSecondItem) {
            if (hha->houseUnk5 != COMMENT_KIND_NONE) {
                *index = 0;
                m_ItemComment = ITEM_COMMENT_2;
            }
        } else {
            if (hha->houseUnk3 != COMMENT_KIND_NONE) {
                *index = 0;
                m_ItemComment = ITEM_COMMENT_1;
            }
            m_IsSecondItem = true;
        }
        break;
    }
    case BRANCH_COMMENTARY_ITEM_4: {
        *index = 1;
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL && player->hhaHouse.houseUnk8 != ITEM_4_NO_COMMENT) {
            *index = 0;
        }
        break;
    }
    case BRANCH_COMMENTARY_THEME_ITEM: {
        *index = 1;
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL && player->hhaHouse.hhaItem7 != SvFgName::NAME_EMPTY) {
            *index = 0;
        }
        break;
    }
    case BRANCH_COMMENTARY_BONUS: {
        *index = 1;
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL && player->hhaHouse.houseUnk9 != BONUS_KIND_NONE) {
            *index = 0;
        }
        break;
    }
    default:
        return RESULT_NONE;
    }
    return RESULT_DONE;
}

// 0x001F11B4
s32 AcNpcSpHonma::TalkRecept::BranchExhibition(u32* index, u32 param)
{
    switch (param) {
    case BRANCH_EXHIBITION_GREETED:
        if (!m_IsGreeted) {
            m_IsGreeted = true;
            *index = 1;
        } else {
            *index = 0;
        }
        break;
    case BRANCH_EXHIBITION_EVALUATION_TYPE:
        // (both ways give 1 in the original)
        if (SvGetCurrentPlayer()->hhaHouse.evaluationType & EVALUATION_TYPE_VIP) {
            *index = 1;
        } else {
            *index = 1;
        }
        break;
    case BRANCH_EXHIBITION_UNKNOWN_2:
        *index = SvGetCurrentPlayer()->playerFlags.unk_0xE_5 ? 0 : 1;
        break;
    case BRANCH_EXHIBITION_POINTS: {
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            *index = 1;
            break;
        }
        SetNumberWord(player->hhaHouse.hhaHousePoints, WORD_POINTS, NUMBER_DIGITS, NUMBER_DIGITS);
        if (player->lyleFlag.hasHeardEvaluation) {
            *index = 1;
        } else {
            player->lyleFlag.hasHeardEvaluation = 1;
            *index = 0;
        }
        break;
    }
    case BRANCH_EXHIBITION_STORY:
        *index = HasNextStory() ? 0 : 1;
        break;
    case BRANCH_EXHIBITION_GOLD: {
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            break;
        }
        *index = player->playerFlags.unk_0x20_1 && player->hhaHouse.goldExteriorsUnlocked != 0 ? 0 : 1;
        break;
    }
    case BRANCH_EXHIBITION_NEW_GOLD: {
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            break;
        }
        const u8 num = player->hhaHouse.goldExteriorsUnlocked;
        if (num > player->goldExteriorsUnlockedDupe) {
            *index = 0;
            player->goldExteriorsUnlockedDupe = num;
        } else {
            *index = 1;
        }
        break;
    }
    case BRANCH_EXHIBITION_ALL_GOLD: {
        SvPlayerHouse* house = static_cast<SvPlayerHouse*>(PlayerGetOwnHouse2());
        if (house == NULL) {
            return RESULT_NONE;
        }
        *index = 1;
        if (!house->GetDoorItem().IsName(SvFgName::NAME_ARCHED_GOLDEN_DOOR)) {
            *index = 0;
        }
        if (!house->GetWallItem().IsName(SvFgName::NAME_GOLDEN_EXTERIOR)) {
            *index = 0;
        }
        if (!house->GetRoofItem().IsName(SvFgName::NAME_GOLDEN_ROOF)) {
            *index = 0;
        }
        if (!house->GetFenceItem().IsName(SvFgName::NAME_GOLDEN_FENCE)) {
            *index = 0;
        }
        if (!house->GetMailboxItem().IsName(SvFgName::NAME_GOLDEN_MAILBOX)) {
            *index = 0;
        }
        break;
    }
    case BRANCH_EXHIBITION_THEME: {
        SvHhaEvaluation* hha = &SvGetCurrentPlayer()->hhaHouse;
        if (!hha->HasTheme()) {
            *index = 0;
            break;
        }
        SetPhraseWord(STR_SELECT_SPNPC, hha->currentHouseTheme + STR_SELECT_SPNPC_THEME_HARMONIOUS, WORD_THEME);
        *index = 1;
        break;
    }
    case BRANCH_EXHIBITION_EXTERIOR_SAME: {
        SvPlayerHouse* house = static_cast<SvPlayerHouse*>(PlayerGetOwnHouse2());
        if (house == NULL) {
            *index = 0;
            return RESULT_NONE;
        }
        *index = house->AreExteriorsEqual() ? 1 : 0;
        break;
    }
    case BRANCH_EXHIBITION_AWARD: {
        // a new award: the level of the points goes up (VIP: 1..5, else 1..8)
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            break;
        }
        if (player->lyleFlag.hasHeardFirstEvaluation) {
            *index = 1;
            break;
        }
        player->lyleFlag.hasHeardFirstEvaluation = 1;
        const u32 points = player->hhaHouse.hhaHousePoints;
        if (player->hhaHouse.evaluationType & EVALUATION_TYPE_VIP) {
            u8* level = &player->goldExteriorsUnlockedDupe;
            const u8 current = *level;
            if (points >= POINTS_1100000 && current < 5) {
                *index = 0;
                *level = 5;
            } else if (points >= POINTS_900000 && current < 4) {
                *index = 0;
                *level = 4;
            } else if (points >= POINTS_700000 && current < 3) {
                *index = 0;
                *level = 3;
            } else if (points >= POINTS_500000 && current < 2) {
                *index = 0;
                *level = 2;
            } else if (points >= POINTS_300000 && current < 1) {
                *index = 0;
                *level = 1;
            } else {
                *index = 1;
            }
        } else {
            u8* level = &player->hhaAwardsUnlockedDupe;
            const u8 current = *level;
            if (points >= POINTS_150000 && current < 8) {
                *index = 0;
                *level = 8;
            } else if (points >= POINTS_100000 && current < 7) {
                *index = 0;
                *level = 7;
            } else if (points >= POINTS_90000 && current < 6) {
                *index = 0;
                *level = 6;
            } else if (points >= POINTS_70000 && current < 5) {
                *index = 0;
                *level = 5;
            } else if (points >= POINTS_50000 && current < 4) {
                *index = 0;
                *level = 4;
            } else if (points >= POINTS_30000 && current < 3) {
                *index = 0;
                *level = 3;
            } else if (points >= POINTS_20000 && current < 2) {
                *index = 0;
                *level = 2;
            } else if (points >= POINTS_10000 && current < 1) {
                *index = 0;
                *level = 1;
            } else {
                *index = 1;
            }
        }
        break;
    }
    case BRANCH_EXHIBITION_GOLD_ON_HOUSE: {
        SvPlayerHouse* house = static_cast<SvPlayerHouse*>(PlayerGetOwnHouse2());
        if (house == NULL || m_GoldItem.IsEmpty()) {
            break;
        }
        *index = house->Func725CCC(&m_GoldItem) ? 1 : 0;
        break;
    }
    case BRANCH_EXHIBITION_EVALUATION_BIT_0: {
        SvPlayer* player = SvGetCurrentPlayer();
        *index = player != NULL && (player->hhaHouse.evaluationType & EVALUATION_TYPE_BIT_0) ? 0 : 1;
        break;
    }
    case BRANCH_EXHIBITION_LAST_THEME: {
        SvPlayer* player = SvGetCurrentPlayer();
        if (!(player->hhaHouse.evaluationType & EVALUATION_TYPE_VIP)) {
            *index = 0;
            break;
        }
        *index = 1;
        u8 theme = player->hhaHouse.currentHouseTheme;
        if (player->hhaUnk2 & LAST_THEME_SET) {
            theme = player->hhaUnk2 & LAST_THEME_MASK;
        }
        SetPhraseWord(STR_SELECT_SPNPC, theme + STR_SELECT_SPNPC_THEME_HARMONIOUS, WORD_THEME);
        break;
    }
    default:
        return RESULT_NONE;
    }
    return RESULT_DONE;
}

// 0x001F195C
s32 AcNpcSpHonma::TalkRecept::BranchCommentary98(u32* index, u32 param)
{
    switch (param) {
    case BRANCH_COMMENTARY_98_ROOM: {
        *index = 0;
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            return RESULT_NONE;
        }
        switch (player->hhaHouse.houseUnk0) {
        case 0:
            *index = ROOM_KIND_NUM - 1;
            break;
        case 1:
            *index = 0;
            break;
        case 2:
            *index = 1;
            break;
        case 3:
            *index = 2;
            break;
        }
        return RESULT_DONE;
    }
    case BRANCH_COMMENTARY_98_EXTERIOR: {
        *index = 0;
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            return RESULT_NONE;
        }
        SvHhaEvaluation* hha = &player->hhaHouse;
        u16 item = SvFgName::NAME_EMPTY;
        switch (hha->houseExteriorObeyingTheme) {
        case THEME_LEVEL_NONE:
            *index = 0;
            break;
        case THEME_LEVEL_1:
            item = hha->itemExterior;
            *index = 1;
            break;
        case THEME_LEVEL_2:
        case THEME_LEVEL_2 + 1:
        case THEME_LEVEL_4:
            item = hha->itemExterior;
            *index = 2;
            break;
        case THEME_LEVEL_5:
            item = hha->itemExterior;
            *index = 3;
            break;
        }
        {
            SvFgName name(static_cast<SvFgName::ID>(item));
            SetItemWord(&name, 0);
        }
        u8 theme = hha->currentHouseTheme;
        if (player->hhaUnk2 & LAST_THEME_SET) {
            theme = player->hhaUnk2 & LAST_THEME_MASK;
        }
        SetPhraseWord(STR_SELECT_SPNPC, theme + STR_SELECT_SPNPC_THEME_HARMONIOUS, WORD_THEME);
        return RESULT_DONE;
    }
    case BRANCH_COMMENTARY_98_INTERIOR: {
        *index = 0;
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            return RESULT_NONE;
        }
        SvHhaEvaluation* hha = &player->hhaHouse;
        u16 item = SvFgName::NAME_EMPTY;
        switch (hha->houseInteriorObeyingTheme) {
        case THEME_LEVEL_NONE:
            *index = 0;
            break;
        case THEME_LEVEL_1:
            item = hha->itemInterior;
            *index = 1;
            break;
        case THEME_LEVEL_2:
        case THEME_LEVEL_2 + 1:
        case THEME_LEVEL_4:
            item = hha->itemInterior;
            *index = 2;
            break;
        case THEME_LEVEL_5:
            item = hha->itemInterior;
            *index = 3;
            break;
        }
        {
            SvFgName name(static_cast<SvFgName::ID>(item));
            SetItemWord(&name, WORD_ITEM);
        }
        const StrSpNpcHonmaHraLabel room = GetRoomWord(hha->whichFloorWasImpressive);
        script::StrMgr* mgr = script::StrMgr::s_pInstance;
        if (mgr != NULL) {
            script::WordRes word;
            mgr->Find(&word, STR_SPNPC_HONMA_HRA, room);
            SetTag5_32(word, WORD_ROOM);
        }
        return RESULT_DONE;
    }
    }
    return RESULT_NONE;
}
