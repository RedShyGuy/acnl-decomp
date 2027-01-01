#include "Sv/dSvPlayerFlags.h"

namespace {
// (inline in the original) a counter plus a value: above the maximum it becomes the maximum for a positive value,
// else 0 (the sum is compared unsigned, so a negative result also counts as above it)
template <u32 MAX>
inline u32 AddClamped(u32 counter, s32 value)
{
    u32 sum = counter + value;
    if (sum > MAX) {
        sum = value > 0 ? MAX : 0;
    }
    return sum;
}
} // namespace

// 0x001E092C (name is ours)
void SvPlayerFlags::InitValue(u32 index)
{
    switch (index) {
    case PLAYER_FLAG_UNK_0x0_0:
        unk_0x0_0 = 0;
        break;
    case PLAYER_FLAG_PLAYER_SET_NAME_AND_TOWN_NAME:
        playerSetNameAndTownName = 0;
        break;
    case PLAYER_FLAG_REDD_INTRODUCED:
        reddIntroduced = 0;
        break;
    case PLAYER_FLAG_UNK_0x0_6:
        unk_0x0_6 = 0;
        break;
    case PLAYER_FLAG_UNK_0x0_7:
        unk_0x0_7 = 0;
        break;
    case PLAYER_FLAG_UNK_0x1_0:
        unk_0x1_0 = 0;
        break;
    case PLAYER_FLAG_FINISHED_FIRST_DAY:
        finishedFirstDay = 0;
        break;
    case PLAYER_FLAG_UNK_0x1_2:
        unk_0x1_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0x1_3:
        unk_0x1_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2_0:
        unk_0x2_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2_1:
        unk_0x2_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2_2:
        unk_0x2_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2_3:
        unk_0x2_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2_4:
        unk_0x2_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2_5:
        unk_0x2_5 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2_6:
        unk_0x2_6 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2_7:
        unk_0x2_7 = 0;
        break;
    case PLAYER_FLAG_UNK_0x3_0:
        unk_0x3_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x3_1:
        unk_0x3_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x3_2:
        unk_0x3_2 = 0;
        break;
    case PLAYER_FLAG_TOM_NOOK_INTRODUCED:
        tomNookIntroduced = 0;
        break;
    case PLAYER_FLAG_BLATHERS_INTRODUCED:
        blathersIntroduced = 0;
        break;
    case PLAYER_FLAG_UNK_0x3_5:
        unk_0x3_5 = 0;
        break;
    case PLAYER_FLAG_CELESTE_INTRODUCED:
        celesteIntroduced = 0;
        break;
    case PLAYER_FLAG_CYRUS_INTRODUCED:
        cyrusIntroduced = 0;
        break;
    case PLAYER_FLAG_UNK_0x4_0:
        unk_0x4_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x4_1:
        unk_0x4_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x4_2:
        unk_0x4_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0x4_3:
        unk_0x4_3 = 0;
        break;
    case PLAYER_FLAG_TOM_NOOK_DOWN_FIRST_PAYMENT:
        tomNookDownFirstPayment = 0;
        break;
    case PLAYER_FLAG_CHOOSE_HOUSE_LOCATION:
        chooseHouseLocation = 0;
        break;
    case PLAYER_FLAG_MAIN_STREET_UNLOCKED:
        mainStreetUnlocked = 0;
        break;
    case PLAYER_FLAG_HOUSE_LOCATION_CHOSEN:
        houseLocationChosen = 0;
        break;
    case PLAYER_FLAG_KNOW_ISABELLE_NAME:
        knowIsabelleName = 0;
        break;
    case PLAYER_FLAG_KNOW_KAPPN:
        knowKappn = 0;
        break;
    case PLAYER_FLAG_UNK_0x5_2:
        unk_0x5_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0x5_3:
        unk_0x5_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x5_4:
        unk_0x5_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x5_5:
        unk_0x5_5 = 0;
        break;
    case PLAYER_FLAG_UNK_0x5_6:
        unk_0x5_6 = 0;
        break;
    case PLAYER_FLAG_UNK_0x5_7:
        unk_0x5_7 = 0;
        break;
    case PLAYER_FLAG_UNK_0x6_0:
        unk_0x6_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x6_1:
        unk_0x6_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x6_5:
        unk_0x6_5 = 0;
        break;
    case PLAYER_FLAG_UNK_0x6_6:
        unk_0x6_6 = 0;
        break;
    case PLAYER_FLAG_UNK_0x6_7:
        unk_0x6_7 = 0;
        break;
    case PLAYER_FLAG_UNK_0x7_0:
        unk_0x7_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x7_1:
        unk_0x7_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x7_2:
        unk_0x7_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0x7_3:
        unk_0x7_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x7_4:
        unk_0x7_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x7_5:
        unk_0x7_5 = 0;
        break;
    case PLAYER_FLAG_UNK_0x7_6:
        unk_0x7_6 = 0;
        break;
    case PLAYER_FLAG_UNK_0x7_7:
        unk_0x7_7 = 0;
        break;
    case PLAYER_FLAG_UNK_0x8_0:
        unk_0x8_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x8_1:
        unk_0x8_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x8_2:
        unk_0x8_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0x8_3:
        unk_0x8_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x8_4:
        unk_0x8_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x8_5:
        unk_0x8_5 = 0;
        break;
    case PLAYER_FLAG_UNK_0x8_6:
        unk_0x8_6 = 0;
        break;
    case PLAYER_FLAG_UNK_0x8_7:
        unk_0x8_7 = 0;
        break;
    case PLAYER_FLAG_UNK_0x9_0:
        unk_0x9_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x9_1:
        unk_0x9_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x9_2:
        unk_0x9_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0x9_3:
        unk_0x9_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x9_4:
        unk_0x9_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x9_5:
        SetUnk_0x9_5(0);
        break;
    case PLAYER_FLAG_RESET_PENDING:
        resetPending = 0;
        break;
    case PLAYER_FLAG_UNK_0xA_2:
        unk_0xA_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0xA_6:
        unk_0xA_6 = 0;
        break;
    case PLAYER_FLAG_PETE_INTRODUCTION:
        peteIntroduction = 0;
        break;
    case PLAYER_FLAG_UNK_0xB_0:
        unk_0xB_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0xB_1:
        unk_0xB_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0xB_2:
        unk_0xB_2 = 0;
        break;
    case PLAYER_FLAG_EXTERIOR_RENOVATIONS_UNLOCKED:
        exteriorRenovationsUnlocked = 0;
        break;
    case PLAYER_FLAG_HOUSE_LOAN_REPAID:
        houseLoanRepaid = 0;
        break;
    case PLAYER_FLAG_UNK_0xB_5:
        unk_0xB_5 = 0;
        break;
    case PLAYER_FLAG_UNK_0xB_6:
        unk_0xB_6 = 0;
        break;
    case PLAYER_FLAG_HOUSE_UPGRADE_FINISHED:
        houseUpgradeFinished = 0;
        break;
    case PLAYER_FLAG_UNK_0xC_0:
        unk_0xC_0 = 0;
        break;
    case PLAYER_FLAG_MUSEUM_EXHIBIT_EXPLAINED:
        museumExhibitExplained = 0;
        break;
    case PLAYER_FLAG_UNK_0xC_6:
        unk_0xC_6 = 0;
        break;
    case PLAYER_FLAG_UNK_0xC_7:
        unk_0xC_7 = 0;
        break;
    case PLAYER_FLAG_PERMIT_APPROVAL_ARRIVED:
        permitApprovalArrived = 0;
        break;
    case PLAYER_FLAG_MAYOR_JOB_INTRODUCTION:
        mayorJobIntroduction = 0;
        break;
    case PLAYER_FLAG_PERMIT_APPROVAL:
        permitApproval = 0;
        break;
    case PLAYER_FLAG_PERMIT_INTRODUCTION:
        permitIntroduction = 0;
        break;
    case PLAYER_FLAG_CITIZEN_SATISFACTION_EXPLAINED:
        citizenSatisfactionExplained = 0;
        break;
    case PLAYER_FLAG_TOWN_FLAG_EXPLAINED:
        townFlagExplained = 0;
        break;
    case PLAYER_FLAG_TOWN_TUNE_EXPLAINED:
        townTuneExplained = 0;
        break;
    case PLAYER_FLAG_PWP_EXPLAINED:
        pwpExplained = 0;
        break;
    case PLAYER_FLAG_ORDINANCE_EXPLAINED:
        ordinanceExplained = 0;
        break;
    case PLAYER_FLAG_UNK_0xE_1:
        unk_0xE_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0xE_2:
        unk_0xE_2 = 0;
        break;
    case PLAYER_FLAG_PERMIT_FINISHED:
        permitFinished = 0;
        break;
    case PLAYER_FLAG_UNK_0xE_4:
        unk_0xE_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0xE_5:
        unk_0xE_5 = 0;
        break;
    case PLAYER_FLAG_HAS_BEE_STING:
        hasBeeSting = 0;
        break;
    case PLAYER_FLAG_UNK_0xE_7:
        unk_0xE_7 = 0;
        break;
    case PLAYER_FLAG_EDIT_DESIGN_INTRO:
        editDesignIntro = 0;
        break;
    case PLAYER_FLAG_UNK_0xF_1:
        unk_0xF_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0xF_2:
        unk_0xF_2 = 0;
        break;
    case PLAYER_FLAG_CAN_TRAVEL:
        canTravel = 0;
        break;
    case PLAYER_FLAG_HAS_TPC_PICTURE:
        hasTpcPicture = 0;
        break;
    case PLAYER_FLAG_UNK_0xF_5:
        unk_0xF_5 = 0;
        break;
    case PLAYER_FLAG_UNK_0xF_6:
        unk_0xF_6 = 0;
        break;
    case PLAYER_FLAG_UNK_0xF_7:
        unk_0xF_7 = 0;
        break;
    case PLAYER_FLAG_UNK_0x10_0:
        unk_0x10_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x10_1:
        unk_0x10_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x10_2:
        unk_0x10_2 = 0;
        break;
    case PLAYER_FLAG_BEFRIEND_SABLE:
        befriendSable = 0;
        break;
    case PLAYER_FLAG_UNK_0x10_7:
        unk_0x10_7 = 0;
        break;
    case PLAYER_FLAG_BEFRIEND_SABLE3:
        befriendSable3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x11_1:
        unk_0x11_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x11_2:
        unk_0x11_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0x11_3:
        unk_0x11_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x11_4:
        unk_0x11_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x12_0:
        unk_0x12_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x12_1:
        unk_0x12_1 = 0;
        break;
    case PLAYER_FLAG_TALK_TO_LYLE_FOR_THE_FIRST_TIME:
        talkToLyleForTheFirstTime = 0;
        break;
    case PLAYER_FLAG_UNK_0x12_3:
        unk_0x12_3 = 1;
        break;
    case PLAYER_FLAG_UNK_0x12_4:
        unk_0x12_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x12_5:
        unk_0x12_5 = 0;
        break;
    case PLAYER_FLAG_UNK_0x12_6:
        unk_0x12_6 = 0;
        break;
    case PLAYER_FLAG_UNLOCKED_KAPPN:
        unlockedKappn = 0;
        break;
    case PLAYER_FLAG_LYLE_INTRODUCTION:
        lyleIntroduction = 0;
        break;
    case PLAYER_FLAG_UNK_0x13_1:
        unk_0x13_1 = 0;
        break;
    case PLAYER_FLAG_RECEIVED_HHS_INTRO:
        receivedHhsIntro = 0;
        break;
    case PLAYER_FLAG_UNK_0x13_3:
        unk_0x13_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x13_4:
        unk_0x13_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x13_5:
        unk_0x13_5 = 0;
        break;
    case PLAYER_FLAG_UNK_0x13_6:
        unk_0x13_6 = 0;
        break;
    case PLAYER_FLAG_UNK_0x13_7:
        unk_0x13_7 = 0;
        break;
    case PLAYER_FLAG_UNK_0x14_0:
        unk_0x14_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x14_1:
        unk_0x14_1 = 0;
        break;
    case PLAYER_FLAG_FINISHED_SHRUNK_SIGNATURES:
        finishedShrunkSignatures = 0;
        break;
    case PLAYER_FLAG_UNK_0x14_3:
        unk_0x14_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x14_4:
        unk_0x14_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x14_5:
        unk_0x14_5 = 0;
        break;
    case PLAYER_FLAG_UNK_0x14_6:
        unk_0x14_6 = 0;
        break;
    case PLAYER_FLAG_UNK_0x14_7:
        unk_0x14_7 = 0;
        break;
    case PLAYER_FLAG_UNK_0x15_0:
        unk_0x15_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x15_1:
        unk_0x15_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x15_2:
        unk_0x15_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0x15_3:
        unk_0x15_3 = 0;
        break;
    case PLAYER_FLAG_ISABELLE_WALLPAPER_GIFT_FOR_GETTING_HOUSE:
        isabelleWallpaperGiftForGettingHouse = 0;
        break;
    case PLAYER_FLAG_KICK_INTRODUCED:
        kickIntroduced = 0;
        break;
    case PLAYER_FLAG_UNK_0x15_6:
        unk_0x15_6 = 0;
        break;
    case PLAYER_FLAG_UNK_0x15_7:
        unk_0x15_7 = 0;
        break;
    case PLAYER_FLAG_UNK_0x16_0:
        unk_0x16_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x16_1:
        unk_0x16_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x16_2:
        unk_0x16_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0x16_3:
        unk_0x16_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x16_4:
        SetUnk_0x16_4(0);
        break;
    case PLAYER_FLAG_UNK_0x17_3:
        unk_0x17_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x17_6:
        unk_0x17_6 = 0;
        break;
    case PLAYER_FLAG_UNK_0x17_7:
        SetUnk_0x17_7(0);
        break;
    case PLAYER_FLAG_UNK_0x18_3:
        unk_0x18_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x18_4:
        unk_0x18_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x18_5:
        SetUnk_0x18_5(0);
        break;
    case PLAYER_FLAG_UNK_0x19_1:
        unk_0x19_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x19_2:
        unk_0x19_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0x19_3:
        unk_0x19_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x19_4:
        unk_0x19_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x19_5:
        unk_0x19_5 = 0;
        break;
    case PLAYER_FLAG_UNK_0x19_6:
        unk_0x19_6 = 0;
        break;
    case PLAYER_FLAG_KNOWS_PERMIT_REQUIREMENTS:
        knowsPermitRequirements = 0;
        break;
    case PLAYER_FLAG_TOM_NOOK_TOLD_YOU_FIRST_PAYMENT:
        tomNookToldYouFirstPayment = 0;
        break;
    case PLAYER_FLAG_PERMIT_POINTS:
        SetPermitPoints(0);
        break;
    case PLAYER_FLAG_UNK_0x1B_3:
        unk_0x1B_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x1B_4:
        SetUnk_0x1B_4(0);
        break;
    case PLAYER_FLAG_UNK_0x1C_3:
        SetUnk_0x1C_3(0);
        break;
    case PLAYER_FLAG_UNK_0x1D_2:
        SetUnk_0x1D_2(0);
        break;
    case PLAYER_FLAG_UNK_0x1E_1:
        unk_0x1E_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x1E_5:
        SetUnk_0x1E_5(0);
        break;
    case PLAYER_FLAG_UNK_0x1F_1:
        unk_0x1F_1 = 0;
        break;
    case PLAYER_FLAG_HAS_CLUB_TORTIMER_MEMBERSHIP:
        hasClubTortimerMembership = 0;
        break;
    case PLAYER_FLAG_CLUB_TORTIMER_FIRST_ASKED:
        clubTortimerFirstAsked = 0;
        break;
    case PLAYER_FLAG_CLUB_TORTIMER_RULES_EXPLAINED:
        clubTortimerRulesExplained = 0;
        break;
    case PLAYER_FLAG_UNK_0x1F_5:
        unk_0x1F_5 = 0;
        break;
    case PLAYER_FLAG_BEST_FRIEND_LIST_EXPLAINED:
        bestFriendListExplained = 0;
        break;
    case PLAYER_FLAG_UNK_0x1F_7:
        unk_0x1F_7 = 0;
        break;
    case PLAYER_FLAG_HAS_DUG_UP_FOSSIL:
        hasDugUpFossil = 0;
        break;
    case PLAYER_FLAG_UNK_0x20_1:
        unk_0x20_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x20_2:
        unk_0x20_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0x20_3:
        unk_0x20_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x20_4:
        unk_0x20_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x20_5:
        unk_0x20_5 = 0;
        break;
    case PLAYER_FLAG_UNK_0x20_6:
        unk_0x20_6 = 0;
        break;
    case PLAYER_FLAG_UNK_0x20_7:
        unk_0x20_7 = 0;
        break;
    case PLAYER_FLAG_UNK_0x21_0:
        unk_0x21_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x21_1:
        unk_0x21_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x21_2:
        unk_0x21_2 = 0;
        break;
    case PLAYER_FLAG_PEOPLE_HERE_EXPLAINED:
        peopleHereExplained = 0;
        break;
    case PLAYER_FLAG_RECEIVED_BULLETIN_BOARD_PERMIT_POINTS:
        receivedBulletinBoardPermitPoints = 0;
        break;
    case PLAYER_FLAG_UNK_0x21_5:
        unk_0x21_5 = 0;
        break;
    case PLAYER_FLAG_PEOPLE_HERE_ISLAND_EXPLAINED:
        peopleHereIslandExplained = 0;
        break;
    case PLAYER_FLAG_UNK_0x22_1:
        unk_0x22_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x23_0:
        unk_0x23_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x23_1:
        unk_0x23_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x23_2:
        unk_0x23_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0x23_3:
        unk_0x23_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x23_4:
        unk_0x23_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x23_5:
        unk_0x23_5 = 0;
        break;
    case PLAYER_FLAG_UNK_0x23_6:
        unk_0x23_6 = 0;
        break;
    case PLAYER_FLAG_UNK_0x23_7:
        unk_0x23_7 = 0;
        break;
    case PLAYER_FLAG_UNK_0x24_0:
        unk_0x24_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x24_1:
        unk_0x24_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x24_2:
        unk_0x24_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0x24_3:
        unk_0x24_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x24_4:
        unk_0x24_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x24_5:
        unk_0x24_5 = 0;
        break;
    case PLAYER_FLAG_UNK_0x24_6:
        unk_0x24_6 = 0;
        break;
    case PLAYER_FLAG_UNK_0x24_7:
        unk_0x24_7 = 0;
        break;
    case PLAYER_FLAG_UNK_0x25_0:
        unk_0x25_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x25_1:
        unk_0x25_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x25_2:
        unk_0x25_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0x25_3:
        unk_0x25_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x25_4:
        unk_0x25_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x25_5:
        unk_0x25_5 = 7;
        break;
    case PLAYER_FLAG_UNK_0x26_0:
        unk_0x26_0 = 0;
        break;
    case PLAYER_FLAG_FRIEND_CARD_EXPLAINED:
        friendCardExplained = 0;
        break;
    case PLAYER_FLAG_HAS_FIRST_BEST_FRIEND:
        hasFirstBestFriend = 0;
        break;
    case PLAYER_FLAG_UNK_0x26_3:
        unk_0x26_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x26_4:
        unk_0x26_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x26_5:
        unk_0x26_5 = 0;
        break;
    case PLAYER_FLAG_TPC_EXPLAINED:
        tpcExplained = 0;
        break;
    case PLAYER_FLAG_UNK_0x26_7:
        unk_0x26_7 = 0;
        break;
    case PLAYER_FLAG_UNK_0x27_0:
        unk_0x27_0 = 0;
        break;
    case PLAYER_FLAG_USED_IMAGE_SHARE:
        usedImageShare = 0;
        break;
    case PLAYER_FLAG_SECRET_STORAGE_EXPLAINED:
        secretStorageExplained = 0;
        break;
    case PLAYER_FLAG_UNK_0x27_3:
        unk_0x27_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x27_4:
        unk_0x27_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x27_5:
        unk_0x27_5 = 0;
        break;
    case PLAYER_FLAG_BUILDING_SECRET_STORAGE:
        buildingSecretStorage = 0;
        break;
    case PLAYER_FLAG_UNLOCKED_SECRET_STORAGE:
        unlockedSecretStorage = 0;
        break;
    case PLAYER_FLAG_UNK_0x28_0:
        unk_0x28_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x28_1:
        unk_0x28_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x28_2:
        SetUnk_0x28_2(0);
        break;
    case PLAYER_FLAG_UNK_0x29_4:
        SetUnk_0x29_4(0);
        break;
    case PLAYER_FLAG_UNK_0x2A_6:
        unk_0x2A_6 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2A_7:
        unk_0x2A_7 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2B_0:
        unk_0x2B_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2B_1:
        unk_0x2B_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2B_2:
        unk_0x2B_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2B_3:
        unk_0x2B_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2B_4:
        unk_0x2B_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2B_5:
        unk_0x2B_5 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2B_6:
        unk_0x2B_6 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2B_7:
        unk_0x2B_7 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2C_0:
        unk_0x2C_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2C_1:
        unk_0x2C_1 = 0;
        break;
    case PLAYER_FLAG_UNLOCKED_HOUSE_EDITOR:
        unlockedHouseEditor = 0;
        break;
    case PLAYER_FLAG_UNK_0x2C_4:
        unk_0x2C_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2C_5:
        unk_0x2C_5 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2C_6:
        unk_0x2C_6 = 0;
        break;
    case PLAYER_FLAG_RECEIVED_CAT_INTRO:
        receivedCatIntro = 0;
        break;
    case PLAYER_FLAG_UNK_0x2D_0:
        unk_0x2D_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2D_1:
        unk_0x2D_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2D_2:
        unk_0x2D_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2D_3:
        unk_0x2D_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2D_4:
        unk_0x2D_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2D_5:
        unk_0x2D_5 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2D_6:
        unk_0x2D_6 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2D_7:
        unk_0x2D_7 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2E_0:
        unk_0x2E_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2E_1:
        unk_0x2E_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2E_2:
        unk_0x2E_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2E_3:
        unk_0x2E_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2E_4:
        unk_0x2E_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2E_5:
        unk_0x2E_5 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2E_6:
        unk_0x2E_6 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2E_7:
        unk_0x2E_7 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2F_0:
        unk_0x2F_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2F_1:
        unk_0x2F_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2F_2:
        unk_0x2F_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2F_3:
        unk_0x2F_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2F_4:
        unk_0x2F_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x2F_5:
        unk_0x2F_5 = 0;
        break;
    case PLAYER_FLAG_CAN_USE_CENSUS_MENU:
        canUseCensusMenu = 0;
        break;
    case PLAYER_FLAG_UNK_0x2F_7:
        unk_0x2F_7 = 0;
        break;
    case PLAYER_FLAG_INITIATIVE_INTRO_EXPLAINED:
        initiativeIntroExplained = 0;
        break;
    case PLAYER_FLAG_STAMP_EXPLAINED:
        stampExplained = 0;
        break;
    case PLAYER_FLAG_COUPON_KICKOFF_EXPLAINED:
        couponKickoffExplained = 0;
        break;
    case PLAYER_FLAG_UNK_0x30_3:
        unk_0x30_3 = 0;
        break;
    case PLAYER_FLAG_TPC_INITIATIVES_EXPLAINED:
        tpcInitiativesExplained = 0;
        break;
    case PLAYER_FLAG_UNK_0x30_5:
        unk_0x30_5 = 0;
        break;
    case PLAYER_FLAG_UNK_0x30_6:
        unk_0x30_6 = 0;
        break;
    case PLAYER_FLAG_UNK_0x30_7:
        unk_0x30_7 = 0;
        break;
    case PLAYER_FLAG_UNK_0x31_0:
        unk_0x31_0 = 0;
        break;
    case PLAYER_FLAG_UNK_0x31_1:
        unk_0x31_1 = 0;
        break;
    case PLAYER_FLAG_UNK_0x31_2:
        unk_0x31_2 = 0;
        break;
    case PLAYER_FLAG_UNK_0x31_3:
        unk_0x31_3 = 0;
        break;
    case PLAYER_FLAG_UNK_0x31_4:
        unk_0x31_4 = 0;
        break;
    case PLAYER_FLAG_UNK_0x31_5:
        unk_0x31_5 = 0;
        break;
    case PLAYER_FLAG_CHAT_BUTTON_EXPLAINED:
        chatButtonExplained = 0;
        break;
    case PLAYER_FLAG_UNK_0x31_7:
        unk_0x31_7 = 0;
        break;
    case PLAYER_FLAG_UNK_0x32_0:
        unk_0x32_0 = 0;
        break;
    case PLAYER_FLAG_INITIATIVES_EXPLAINED:
        initiativesExplained = 0;
        break;
    }
}

// 0x001E2258 (name is ours)
bool SvPlayerFlags::AddValue(u32 index, s32 value)
{
    switch (index) {
    case PLAYER_FLAG_UNK_0x0_0:
        unk_0x0_0 = AddClamped<15>(unk_0x0_0, value);
        break;
    case PLAYER_FLAG_UNK_0x1_3:
        unk_0x1_3 = AddClamped<31>(unk_0x1_3, value);
        break;
    case PLAYER_FLAG_UNK_0x6_1:
        unk_0x6_1 = AddClamped<10>(unk_0x6_1, value);
        break;
    case PLAYER_FLAG_UNK_0x9_5:
        SetUnk_0x9_5(AddClamped<15>(GetUnk_0x9_5(), value));
        break;
    case PLAYER_FLAG_UNK_0xA_2:
        unk_0xA_2 = AddClamped<9>(unk_0xA_2, value);
        break;
    case PLAYER_FLAG_UNK_0xC_0:
        unk_0xC_0 = AddClamped<31>(unk_0xC_0, value);
        break;
    case PLAYER_FLAG_BEFRIEND_SABLE:
        befriendSable = AddClamped<10>(befriendSable, value);
        break;
    case PLAYER_FLAG_UNK_0x11_4:
        unk_0x11_4 = AddClamped<14>(unk_0x11_4, value);
        break;
    case PLAYER_FLAG_UNK_0x16_4:
        SetUnk_0x16_4(AddClamped<127>(GetUnk_0x16_4(), value));
        break;
    case PLAYER_FLAG_UNK_0x17_3:
        unk_0x17_3 = AddClamped<5>(unk_0x17_3, value);
        break;
    case PLAYER_FLAG_UNK_0x17_7:
        SetUnk_0x17_7(AddClamped<15>(GetUnk_0x17_7(), value));
        break;
    case PLAYER_FLAG_UNK_0x18_5:
        SetUnk_0x18_5(AddClamped<14>(GetUnk_0x18_5(), value));
        break;
    case PLAYER_FLAG_PERMIT_POINTS:
        SetPermitPoints(AddClamped<100>(GetPermitPoints(), value));
        break;
    case PLAYER_FLAG_UNK_0x1B_4:
        SetUnk_0x1B_4(AddClamped<127>(GetUnk_0x1B_4(), value));
        break;
    case PLAYER_FLAG_UNK_0x1C_3:
        SetUnk_0x1C_3(AddClamped<127>(GetUnk_0x1C_3(), value));
        break;
    case PLAYER_FLAG_UNK_0x1D_2:
        SetUnk_0x1D_2(AddClamped<127>(GetUnk_0x1D_2(), value));
        break;
    case PLAYER_FLAG_UNK_0x1E_1:
        unk_0x1E_1 = AddClamped<8>(unk_0x1E_1, value);
        break;
    case PLAYER_FLAG_UNK_0x1E_5:
        SetUnk_0x1E_5(AddClamped<8>(GetUnk_0x1E_5(), value));
        break;
    case PLAYER_FLAG_UNK_0x21_5:
        unk_0x21_5 = AddClamped<7>(unk_0x21_5, value);
        break;
    case PLAYER_FLAG_UNK_0x22_1:
        unk_0x22_1 = AddClamped<127>(unk_0x22_1, value);
        break;
    case PLAYER_FLAG_UNK_0x28_2:
        SetUnk_0x28_2(AddClamped<1023>(GetUnk_0x28_2(), value));
        break;
    case PLAYER_FLAG_UNK_0x29_4:
        SetUnk_0x29_4(AddClamped<1023>(GetUnk_0x29_4(), value));
        break;
    case PLAYER_FLAG_UNK_0x2C_1:
        unk_0x2C_1 = AddClamped<3>(unk_0x2C_1, value);
        break;
    default:
        return false;
    }
    return true;
}

// 0x001E1E50 (name is ours)
void SvPlayerFlags::SetUnk_0x31_5(u32 isSet)
{
    unk_0x31_5 = isSet != 0;
}

// 0x001E1E68 (name is ours)
// (no caller in code.bin; maybe a CRO module) unk_0x17_7 plus a value, clamped like AddValue (0..15)
void SvPlayerFlags::AddUnk_0x17_7(s32 value)
{
    SetUnk_0x17_7(AddClamped<15>(GetUnk_0x17_7(), value));
}

// 0x001E29AC (name is ours)
void SvPlayerFlags::SetUnk_0xA_6(u32 isSet)
{
    unk_0xA_6 = isSet != 0;
}

// 0x001E29C4 (name is ours)
bool SvPlayerFlags::SetValue(u32 index, u32 value)
{
    bool result = true;
    u8 v17;
    switch (index) {
    case PLAYER_FLAG_UNK_0x0_0:
        unk_0x0_0 = value;
        break;
    case PLAYER_FLAG_PLAYER_SET_NAME_AND_TOWN_NAME:
        playerSetNameAndTownName = value != 0;
        break;
    case PLAYER_FLAG_REDD_INTRODUCED:
        reddIntroduced = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x0_6:
        unk_0x0_6 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x0_7:
        unk_0x0_7 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x1_0:
        unk_0x1_0 = value != 0;
        break;
    case PLAYER_FLAG_FINISHED_FIRST_DAY:
        finishedFirstDay = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x1_2:
        unk_0x1_2 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x1_3:
        byte0x1 = (byte0x1 & ~0xF8) | (value << 3);
        break;
    case PLAYER_FLAG_UNK_0x2_0:
        unk_0x2_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2_1:
        unk_0x2_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2_2:
        unk_0x2_2 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2_3:
        unk_0x2_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2_4:
        unk_0x2_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2_5:
        unk_0x2_5 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2_6:
        unk_0x2_6 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2_7:
        unk_0x2_7 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x3_0:
        unk_0x3_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x3_1:
        unk_0x3_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x3_2:
        unk_0x3_2 = value != 0;
        break;
    case PLAYER_FLAG_TOM_NOOK_INTRODUCED:
        tomNookIntroduced = value != 0;
        break;
    case PLAYER_FLAG_BLATHERS_INTRODUCED:
        blathersIntroduced = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x3_5:
        unk_0x3_5 = value != 0;
        break;
    case PLAYER_FLAG_CELESTE_INTRODUCED:
        celesteIntroduced = value != 0;
        break;
    case PLAYER_FLAG_CYRUS_INTRODUCED:
        cyrusIntroduced = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x4_0:
        unk_0x4_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x4_1:
        unk_0x4_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x4_2:
        unk_0x4_2 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x4_3:
        unk_0x4_3 = value != 0;
        break;
    case PLAYER_FLAG_TOM_NOOK_DOWN_FIRST_PAYMENT:
        tomNookDownFirstPayment = value != 0;
        break;
    case PLAYER_FLAG_CHOOSE_HOUSE_LOCATION:
        chooseHouseLocation = value != 0;
        break;
    case PLAYER_FLAG_MAIN_STREET_UNLOCKED:
        mainStreetUnlocked = value != 0;
        break;
    case PLAYER_FLAG_HOUSE_LOCATION_CHOSEN:
        houseLocationChosen = value != 0;
        break;
    case PLAYER_FLAG_KNOW_ISABELLE_NAME:
        knowIsabelleName = value != 0;
        break;
    case PLAYER_FLAG_KNOW_KAPPN:
        knowKappn = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x5_2:
        unk_0x5_2 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x5_3:
        unk_0x5_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x5_4:
        unk_0x5_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x5_5:
        unk_0x5_5 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x5_6:
        unk_0x5_6 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x5_7:
        unk_0x5_7 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x6_0:
        unk_0x6_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x6_1:
        byte0x6 = (byte0x6 & ~0x1E) | ((value & 0xF) << 1);
        break;
    case PLAYER_FLAG_UNK_0x6_5:
        unk_0x6_5 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x6_6:
        unk_0x6_6 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x6_7:
        unk_0x6_7 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x7_0:
        unk_0x7_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x7_1:
        unk_0x7_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x7_2:
        unk_0x7_2 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x7_3:
        unk_0x7_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x7_4:
        unk_0x7_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x7_5:
        unk_0x7_5 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x7_6:
        unk_0x7_6 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x7_7:
        unk_0x7_7 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x8_0:
        unk_0x8_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x8_1:
        unk_0x8_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x8_2:
        unk_0x8_2 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x8_3:
        unk_0x8_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x8_4:
        unk_0x8_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x8_5:
        unk_0x8_5 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x8_6:
        unk_0x8_6 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x8_7:
        unk_0x8_7 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x9_0:
        unk_0x9_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x9_1:
        unk_0x9_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x9_2:
        unk_0x9_2 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x9_3:
        unk_0x9_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x9_4:
        unk_0x9_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x9_5:
        SetUnk_0x9_5(value);
        break;
    case PLAYER_FLAG_RESET_PENDING:
        resetPending = value != 0;
        break;
    case PLAYER_FLAG_UNK_0xA_2:
        byte0xA = (byte0xA & ~0x3C) | ((value & 0xF) << 2);
        break;
    case PLAYER_FLAG_UNK_0xA_6:
        unk_0xA_6 = value != 0;
        break;
    case PLAYER_FLAG_PETE_INTRODUCTION:
        peteIntroduction = value != 0;
        break;
    case PLAYER_FLAG_UNK_0xB_0:
        unk_0xB_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0xB_1:
        unk_0xB_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0xB_2:
        unk_0xB_2 = value != 0;
        break;
    case PLAYER_FLAG_EXTERIOR_RENOVATIONS_UNLOCKED:
        exteriorRenovationsUnlocked = value != 0;
        break;
    case PLAYER_FLAG_HOUSE_LOAN_REPAID:
        houseLoanRepaid = value != 0;
        break;
    case PLAYER_FLAG_UNK_0xB_5:
        unk_0xB_5 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0xB_6:
        unk_0xB_6 = value != 0;
        break;
    case PLAYER_FLAG_HOUSE_UPGRADE_FINISHED:
        houseUpgradeFinished = value != 0;
        break;
    case PLAYER_FLAG_UNK_0xC_0:
        unk_0xC_0 = value;
        break;
    case PLAYER_FLAG_MUSEUM_EXHIBIT_EXPLAINED:
        museumExhibitExplained = value != 0;
        break;
    case PLAYER_FLAG_UNK_0xC_6:
        unk_0xC_6 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0xC_7:
        unk_0xC_7 = value != 0;
        break;
    case PLAYER_FLAG_PERMIT_APPROVAL_ARRIVED:
        permitApprovalArrived = value != 0;
        break;
    case PLAYER_FLAG_MAYOR_JOB_INTRODUCTION:
        mayorJobIntroduction = value != 0;
        break;
    case PLAYER_FLAG_PERMIT_APPROVAL:
        permitApproval = value != 0;
        break;
    case PLAYER_FLAG_PERMIT_INTRODUCTION:
        permitIntroduction = value != 0;
        break;
    case PLAYER_FLAG_CITIZEN_SATISFACTION_EXPLAINED:
        citizenSatisfactionExplained = value != 0;
        break;
    case PLAYER_FLAG_TOWN_FLAG_EXPLAINED:
        townFlagExplained = value != 0;
        break;
    case PLAYER_FLAG_TOWN_TUNE_EXPLAINED:
        townTuneExplained = value != 0;
        break;
    case PLAYER_FLAG_PWP_EXPLAINED:
        pwpExplained = value != 0;
        break;
    case PLAYER_FLAG_ORDINANCE_EXPLAINED:
        ordinanceExplained = value != 0;
        break;
    case PLAYER_FLAG_UNK_0xE_1:
        unk_0xE_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0xE_2:
        unk_0xE_2 = value != 0;
        break;
    case PLAYER_FLAG_PERMIT_FINISHED:
        permitFinished = value != 0;
        break;
    case PLAYER_FLAG_UNK_0xE_4:
        unk_0xE_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0xE_5:
        unk_0xE_5 = value != 0;
        break;
    case PLAYER_FLAG_HAS_BEE_STING:
        hasBeeSting = value != 0;
        break;
    case PLAYER_FLAG_UNK_0xE_7:
        unk_0xE_7 = value != 0;
        break;
    case PLAYER_FLAG_EDIT_DESIGN_INTRO:
        editDesignIntro = value != 0;
        break;
    case PLAYER_FLAG_UNK_0xF_1:
        unk_0xF_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0xF_2:
        unk_0xF_2 = value != 0;
        break;
    case PLAYER_FLAG_CAN_TRAVEL:
        canTravel = value != 0;
        break;
    case PLAYER_FLAG_HAS_TPC_PICTURE:
        hasTpcPicture = value != 0;
        break;
    case PLAYER_FLAG_UNK_0xF_5:
        unk_0xF_5 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0xF_6:
        unk_0xF_6 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0xF_7:
        unk_0xF_7 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x10_0:
        unk_0x10_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x10_1:
        unk_0x10_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x10_2:
        unk_0x10_2 = value != 0;
        break;
    case PLAYER_FLAG_BEFRIEND_SABLE:
        byte0x10 = (byte0x10 & ~0x78) | ((value & 0xF) << 3);
        break;
    case PLAYER_FLAG_UNK_0x10_7:
        unk_0x10_7 = value != 0;
        break;
    case PLAYER_FLAG_BEFRIEND_SABLE3:
        befriendSable3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x11_1:
        unk_0x11_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x11_2:
        unk_0x11_2 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x11_3:
        unk_0x11_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x11_4:
        byte0x11 = (byte0x11 & ~0xF0) | (value << 4);
        break;
    case PLAYER_FLAG_UNK_0x12_0:
        unk_0x12_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x12_1:
        unk_0x12_1 = value != 0;
        break;
    case PLAYER_FLAG_TALK_TO_LYLE_FOR_THE_FIRST_TIME:
        talkToLyleForTheFirstTime = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x12_3:
        unk_0x12_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x12_4:
        unk_0x12_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x12_5:
        unk_0x12_5 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x12_6:
        unk_0x12_6 = value != 0;
        break;
    case PLAYER_FLAG_UNLOCKED_KAPPN:
        unlockedKappn = value != 0;
        break;
    case PLAYER_FLAG_LYLE_INTRODUCTION:
        lyleIntroduction = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x13_1:
        unk_0x13_1 = value != 0;
        break;
    case PLAYER_FLAG_RECEIVED_HHS_INTRO:
        receivedHhsIntro = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x13_3:
        unk_0x13_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x13_4:
        unk_0x13_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x13_5:
        unk_0x13_5 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x13_6:
        unk_0x13_6 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x13_7:
        unk_0x13_7 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x14_0:
        unk_0x14_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x14_1:
        unk_0x14_1 = value != 0;
        break;
    case PLAYER_FLAG_FINISHED_SHRUNK_SIGNATURES:
        finishedShrunkSignatures = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x14_3:
        unk_0x14_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x14_4:
        unk_0x14_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x14_5:
        unk_0x14_5 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x14_6:
        unk_0x14_6 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x14_7:
        unk_0x14_7 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x15_0:
        unk_0x15_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x15_1:
        unk_0x15_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x15_2:
        unk_0x15_2 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x15_3:
        unk_0x15_3 = value != 0;
        break;
    case PLAYER_FLAG_ISABELLE_WALLPAPER_GIFT_FOR_GETTING_HOUSE:
        isabelleWallpaperGiftForGettingHouse = value != 0;
        break;
    case PLAYER_FLAG_KICK_INTRODUCED:
        kickIntroduced = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x15_6:
        unk_0x15_6 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x15_7:
        unk_0x15_7 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x16_0:
        unk_0x16_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x16_1:
        unk_0x16_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x16_2:
        unk_0x16_2 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x16_3:
        unk_0x16_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x16_4: {
        u8 n17 = byte0x17 & ~0x7;
        u8 n16 = byte0x16 & ~0xF0;
        n17 |= (value & 0x70) >> 4;
        n16 |= (value & 0xF) << 4;
        byte0x16 = n16;
        v17 = n17;
        goto setByte17;
    }
    case PLAYER_FLAG_UNK_0x17_3:
        v17 = (byte0x17 & ~0x38) | ((value & 0x7) << 3);
    setByte17:
        byte0x17 = v17;
        break;
    case PLAYER_FLAG_UNK_0x17_6:
        v17 = value != 0 ? (byte0x17 | 0x40) : (byte0x17 & ~0x40);
        goto setByte17;
    case PLAYER_FLAG_UNK_0x17_7:
        byte0x17 = (byte0x17 & ~0x80) | ((value & 0x1) << 7);
        byte0x18 = (byte0x18 & ~0x7) | ((value & 0xE) >> 1);
        break;
    case PLAYER_FLAG_UNK_0x18_3:
        unk_0x18_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x18_4:
        unk_0x18_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x18_5:
        SetUnk_0x18_5(value);
        break;
    case PLAYER_FLAG_UNK_0x19_1:
        unk_0x19_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x19_2:
        unk_0x19_2 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x19_3:
        unk_0x19_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x19_4:
        unk_0x19_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x19_5:
        unk_0x19_5 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x19_6:
        unk_0x19_6 = value != 0;
        break;
    case PLAYER_FLAG_KNOWS_PERMIT_REQUIREMENTS:
        knowsPermitRequirements = value != 0;
        break;
    case PLAYER_FLAG_TOM_NOOK_TOLD_YOU_FIRST_PAYMENT:
        tomNookToldYouFirstPayment = value != 0;
        break;
    case PLAYER_FLAG_PERMIT_POINTS:
        SetPermitPoints(value);
        break;
    case PLAYER_FLAG_UNK_0x1B_3:
        unk_0x1B_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x1B_4:
        SetUnk_0x1B_4(value);
        break;
    case PLAYER_FLAG_UNK_0x1C_3:
        SetUnk_0x1C_3(value);
        break;
    case PLAYER_FLAG_UNK_0x1D_2:
        SetUnk_0x1D_2(value);
        break;
    case PLAYER_FLAG_UNK_0x1E_1:
        byte0x1E = (byte0x1E & ~0x1E) | ((value & 0xF) << 1);
        break;
    case PLAYER_FLAG_UNK_0x1E_5:
        SetUnk_0x1E_5(value);
        break;
    case PLAYER_FLAG_UNK_0x1F_1:
        unk_0x1F_1 = value != 0;
        break;
    case PLAYER_FLAG_HAS_CLUB_TORTIMER_MEMBERSHIP:
        hasClubTortimerMembership = value != 0;
        break;
    case PLAYER_FLAG_CLUB_TORTIMER_FIRST_ASKED:
        clubTortimerFirstAsked = value != 0;
        break;
    case PLAYER_FLAG_CLUB_TORTIMER_RULES_EXPLAINED:
        clubTortimerRulesExplained = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x1F_5:
        unk_0x1F_5 = value != 0;
        break;
    case PLAYER_FLAG_BEST_FRIEND_LIST_EXPLAINED:
        bestFriendListExplained = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x1F_7:
        unk_0x1F_7 = value != 0;
        break;
    case PLAYER_FLAG_HAS_DUG_UP_FOSSIL:
        hasDugUpFossil = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x20_1:
        unk_0x20_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x20_2:
        unk_0x20_2 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x20_3:
        unk_0x20_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x20_4:
        unk_0x20_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x20_5:
        unk_0x20_5 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x20_6:
        unk_0x20_6 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x20_7:
        unk_0x20_7 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x21_0:
        unk_0x21_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x21_1:
        unk_0x21_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x21_2:
        unk_0x21_2 = value != 0;
        break;
    case PLAYER_FLAG_PEOPLE_HERE_EXPLAINED:
        peopleHereExplained = value != 0;
        break;
    case PLAYER_FLAG_RECEIVED_BULLETIN_BOARD_PERMIT_POINTS:
        receivedBulletinBoardPermitPoints = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x21_5:
        byte0x21 = (byte0x21 & ~0xE0) | (value << 5);
        break;
    case PLAYER_FLAG_PEOPLE_HERE_ISLAND_EXPLAINED:
        peopleHereIslandExplained = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x22_1:
        byte0x22 = (byte0x22 & ~0xFE) | (value << 1);
        break;
    case PLAYER_FLAG_UNK_0x23_0:
        unk_0x23_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x23_1:
        unk_0x23_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x23_2:
        unk_0x23_2 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x23_3:
        unk_0x23_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x23_4:
        unk_0x23_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x23_5:
        unk_0x23_5 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x23_6:
        unk_0x23_6 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x23_7:
        unk_0x23_7 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x24_0:
        unk_0x24_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x24_1:
        unk_0x24_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x24_2:
        unk_0x24_2 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x24_3:
        unk_0x24_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x24_4:
        unk_0x24_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x24_5:
        unk_0x24_5 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x24_6:
        unk_0x24_6 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x24_7:
        unk_0x24_7 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x25_0:
        unk_0x25_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x25_1:
        unk_0x25_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x25_2:
        unk_0x25_2 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x25_3:
        unk_0x25_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x25_4:
        unk_0x25_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x25_5:
        byte0x25 = (byte0x25 & ~0xE0) | (value << 5);
        break;
    case PLAYER_FLAG_UNK_0x26_0:
        unk_0x26_0 = value != 0;
        break;
    case PLAYER_FLAG_FRIEND_CARD_EXPLAINED:
        friendCardExplained = value != 0;
        break;
    case PLAYER_FLAG_HAS_FIRST_BEST_FRIEND:
        hasFirstBestFriend = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x26_3:
        unk_0x26_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x26_4:
        unk_0x26_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x26_5:
        unk_0x26_5 = value != 0;
        break;
    case PLAYER_FLAG_TPC_EXPLAINED:
        tpcExplained = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x26_7:
        unk_0x26_7 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x27_0:
        unk_0x27_0 = value != 0;
        break;
    case PLAYER_FLAG_USED_IMAGE_SHARE:
        usedImageShare = value != 0;
        break;
    case PLAYER_FLAG_SECRET_STORAGE_EXPLAINED:
        secretStorageExplained = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x27_3:
        unk_0x27_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x27_4:
        unk_0x27_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x27_5:
        unk_0x27_5 = value != 0;
        break;
    case PLAYER_FLAG_BUILDING_SECRET_STORAGE:
        buildingSecretStorage = value != 0;
        break;
    case PLAYER_FLAG_UNLOCKED_SECRET_STORAGE:
        unlockedSecretStorage = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x28_0:
        unk_0x28_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x28_1:
        unk_0x28_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x28_2:
        SetUnk_0x28_2(value);
        break;
    case PLAYER_FLAG_UNK_0x29_4:
        SetUnk_0x29_4(value);
        break;
    case PLAYER_FLAG_UNK_0x2A_6:
        unk_0x2A_6 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2A_7:
        unk_0x2A_7 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2B_0:
        unk_0x2B_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2B_1:
        unk_0x2B_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2B_2:
        unk_0x2B_2 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2B_3:
        unk_0x2B_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2B_4:
        unk_0x2B_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2B_5:
        unk_0x2B_5 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2B_6:
        unk_0x2B_6 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2B_7:
        unk_0x2B_7 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2C_0:
        unk_0x2C_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2C_1:
        byte0x2C = (byte0x2C & ~0x6) | ((value & 0x3) << 1);
        break;
    case PLAYER_FLAG_UNLOCKED_HOUSE_EDITOR:
        unlockedHouseEditor = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2C_4:
        unk_0x2C_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2C_5:
        unk_0x2C_5 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2C_6:
        unk_0x2C_6 = value != 0;
        break;
    case PLAYER_FLAG_RECEIVED_CAT_INTRO:
        receivedCatIntro = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2D_0:
        unk_0x2D_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2D_1:
        unk_0x2D_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2D_2:
        unk_0x2D_2 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2D_3:
        unk_0x2D_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2D_4:
        unk_0x2D_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2D_5:
        unk_0x2D_5 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2D_6:
        unk_0x2D_6 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2D_7:
        unk_0x2D_7 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2E_0:
        unk_0x2E_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2E_1:
        unk_0x2E_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2E_2:
        unk_0x2E_2 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2E_3:
        unk_0x2E_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2E_4:
        unk_0x2E_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2E_5:
        unk_0x2E_5 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2E_6:
        unk_0x2E_6 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2E_7:
        unk_0x2E_7 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2F_0:
        unk_0x2F_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2F_1:
        unk_0x2F_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2F_2:
        unk_0x2F_2 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2F_3:
        unk_0x2F_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2F_4:
        unk_0x2F_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2F_5:
        unk_0x2F_5 = value != 0;
        break;
    case PLAYER_FLAG_CAN_USE_CENSUS_MENU:
        canUseCensusMenu = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x2F_7:
        unk_0x2F_7 = value != 0;
        break;
    case PLAYER_FLAG_INITIATIVE_INTRO_EXPLAINED:
        initiativeIntroExplained = value != 0;
        break;
    case PLAYER_FLAG_STAMP_EXPLAINED:
        stampExplained = value != 0;
        break;
    case PLAYER_FLAG_COUPON_KICKOFF_EXPLAINED:
        couponKickoffExplained = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x30_3:
        unk_0x30_3 = value != 0;
        break;
    case PLAYER_FLAG_TPC_INITIATIVES_EXPLAINED:
        tpcInitiativesExplained = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x30_5:
        unk_0x30_5 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x30_6:
        unk_0x30_6 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x30_7:
        unk_0x30_7 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x31_0:
        unk_0x31_0 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x31_1:
        unk_0x31_1 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x31_2:
        unk_0x31_2 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x31_3:
        unk_0x31_3 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x31_4:
        unk_0x31_4 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x31_5:
        unk_0x31_5 = value != 0;
        break;
    case PLAYER_FLAG_CHAT_BUTTON_EXPLAINED:
        chatButtonExplained = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x31_7:
        unk_0x31_7 = value != 0;
        break;
    case PLAYER_FLAG_UNK_0x32_0:
        unk_0x32_0 = value != 0;
        break;
    case PLAYER_FLAG_INITIATIVES_EXPLAINED:
        initiativesExplained = value != 0;
        break;
    default:
        result = false;
        break;
    }
    return result;
}

// 0x007101D4 (name is ours)
u32 SvPlayerFlags::GetValue(u32 index) const
{
    switch (index) {
    case PLAYER_FLAG_UNK_0x0_0:
        return unk_0x0_0;
    case PLAYER_FLAG_PLAYER_SET_NAME_AND_TOWN_NAME:
        return playerSetNameAndTownName;
    case PLAYER_FLAG_REDD_INTRODUCED:
        return reddIntroduced;
    case PLAYER_FLAG_UNK_0x0_6:
        return unk_0x0_6;
    case PLAYER_FLAG_UNK_0x0_7:
        return unk_0x0_7;
    case PLAYER_FLAG_UNK_0x1_0:
        return unk_0x1_0;
    case PLAYER_FLAG_FINISHED_FIRST_DAY:
        return finishedFirstDay;
    case PLAYER_FLAG_UNK_0x1_2:
        return unk_0x1_2;
    case PLAYER_FLAG_UNK_0x1_3:
        return unk_0x1_3;
    case PLAYER_FLAG_UNK_0x2_0:
        return unk_0x2_0;
    case PLAYER_FLAG_UNK_0x2_1:
        return unk_0x2_1;
    case PLAYER_FLAG_UNK_0x2_2:
        return unk_0x2_2;
    case PLAYER_FLAG_UNK_0x2_3:
        return unk_0x2_3;
    case PLAYER_FLAG_UNK_0x2_4:
        return unk_0x2_4;
    case PLAYER_FLAG_UNK_0x2_5:
        return unk_0x2_5;
    case PLAYER_FLAG_UNK_0x2_6:
        return unk_0x2_6;
    case PLAYER_FLAG_UNK_0x2_7:
        return unk_0x2_7;
    case PLAYER_FLAG_UNK_0x3_0:
        return unk_0x3_0;
    case PLAYER_FLAG_UNK_0x3_1:
        return unk_0x3_1;
    case PLAYER_FLAG_UNK_0x3_2:
        return unk_0x3_2;
    case PLAYER_FLAG_TOM_NOOK_INTRODUCED:
        return tomNookIntroduced;
    case PLAYER_FLAG_BLATHERS_INTRODUCED:
        return blathersIntroduced;
    case PLAYER_FLAG_UNK_0x3_5:
        return unk_0x3_5;
    case PLAYER_FLAG_CELESTE_INTRODUCED:
        return celesteIntroduced;
    case PLAYER_FLAG_CYRUS_INTRODUCED:
        return cyrusIntroduced;
    case PLAYER_FLAG_UNK_0x4_0:
        return unk_0x4_0;
    case PLAYER_FLAG_UNK_0x4_1:
        return unk_0x4_1;
    case PLAYER_FLAG_UNK_0x4_2:
        return unk_0x4_2;
    case PLAYER_FLAG_UNK_0x4_3:
        return unk_0x4_3;
    case PLAYER_FLAG_TOM_NOOK_DOWN_FIRST_PAYMENT:
        return tomNookDownFirstPayment;
    case PLAYER_FLAG_CHOOSE_HOUSE_LOCATION:
        return chooseHouseLocation;
    case PLAYER_FLAG_MAIN_STREET_UNLOCKED:
        return mainStreetUnlocked;
    case PLAYER_FLAG_HOUSE_LOCATION_CHOSEN:
        return houseLocationChosen;
    case PLAYER_FLAG_KNOW_ISABELLE_NAME:
        return knowIsabelleName;
    case PLAYER_FLAG_KNOW_KAPPN:
        return knowKappn;
    case PLAYER_FLAG_UNK_0x5_2:
        return unk_0x5_2;
    case PLAYER_FLAG_UNK_0x5_3:
        return unk_0x5_3;
    case PLAYER_FLAG_UNK_0x5_4:
        return unk_0x5_4;
    case PLAYER_FLAG_UNK_0x5_5:
        return unk_0x5_5;
    case PLAYER_FLAG_UNK_0x5_6:
        return unk_0x5_6;
    case PLAYER_FLAG_UNK_0x5_7:
        return unk_0x5_7;
    case PLAYER_FLAG_UNK_0x6_0:
        return unk_0x6_0;
    case PLAYER_FLAG_UNK_0x6_1:
        return unk_0x6_1;
    case PLAYER_FLAG_UNK_0x6_5:
        return unk_0x6_5;
    case PLAYER_FLAG_UNK_0x6_6:
        return unk_0x6_6;
    case PLAYER_FLAG_UNK_0x6_7:
        return unk_0x6_7;
    case PLAYER_FLAG_UNK_0x7_0:
        return unk_0x7_0;
    case PLAYER_FLAG_UNK_0x7_1:
        return unk_0x7_1;
    case PLAYER_FLAG_UNK_0x7_2:
        return unk_0x7_2;
    case PLAYER_FLAG_UNK_0x7_3:
        return unk_0x7_3;
    case PLAYER_FLAG_UNK_0x7_4:
        return unk_0x7_4;
    case PLAYER_FLAG_UNK_0x7_5:
        return unk_0x7_5;
    case PLAYER_FLAG_UNK_0x7_6:
        return unk_0x7_6;
    case PLAYER_FLAG_UNK_0x7_7:
        return unk_0x7_7;
    case PLAYER_FLAG_UNK_0x8_0:
        return unk_0x8_0;
    case PLAYER_FLAG_UNK_0x8_1:
        return unk_0x8_1;
    case PLAYER_FLAG_UNK_0x8_2:
        return unk_0x8_2;
    case PLAYER_FLAG_UNK_0x8_3:
        return unk_0x8_3;
    case PLAYER_FLAG_UNK_0x8_4:
        return unk_0x8_4;
    case PLAYER_FLAG_UNK_0x8_5:
        return unk_0x8_5;
    case PLAYER_FLAG_UNK_0x8_6:
        return unk_0x8_6;
    case PLAYER_FLAG_UNK_0x8_7:
        return unk_0x8_7;
    case PLAYER_FLAG_UNK_0x9_0:
        return unk_0x9_0;
    case PLAYER_FLAG_UNK_0x9_1:
        return unk_0x9_1;
    case PLAYER_FLAG_UNK_0x9_2:
        return unk_0x9_2;
    case PLAYER_FLAG_UNK_0x9_3:
        return unk_0x9_3;
    case PLAYER_FLAG_UNK_0x9_4:
        return unk_0x9_4;
    case PLAYER_FLAG_UNK_0x9_5:
        return GetUnk_0x9_5();
    case PLAYER_FLAG_RESET_PENDING:
        return resetPending;
    case PLAYER_FLAG_UNK_0xA_2:
        return unk_0xA_2;
    case PLAYER_FLAG_UNK_0xA_6:
        return unk_0xA_6;
    case PLAYER_FLAG_PETE_INTRODUCTION:
        return peteIntroduction;
    case PLAYER_FLAG_UNK_0xB_0:
        return unk_0xB_0;
    case PLAYER_FLAG_UNK_0xB_1:
        return unk_0xB_1;
    case PLAYER_FLAG_UNK_0xB_2:
        return unk_0xB_2;
    case PLAYER_FLAG_EXTERIOR_RENOVATIONS_UNLOCKED:
        return exteriorRenovationsUnlocked;
    case PLAYER_FLAG_HOUSE_LOAN_REPAID:
        return houseLoanRepaid;
    case PLAYER_FLAG_UNK_0xB_5:
        return unk_0xB_5;
    case PLAYER_FLAG_UNK_0xB_6:
        return unk_0xB_6;
    case PLAYER_FLAG_HOUSE_UPGRADE_FINISHED:
        return houseUpgradeFinished;
    case PLAYER_FLAG_UNK_0xC_0:
        return unk_0xC_0;
    case PLAYER_FLAG_MUSEUM_EXHIBIT_EXPLAINED:
        return museumExhibitExplained;
    case PLAYER_FLAG_UNK_0xC_6:
        return unk_0xC_6;
    case PLAYER_FLAG_UNK_0xC_7:
        return unk_0xC_7;
    case PLAYER_FLAG_PERMIT_APPROVAL_ARRIVED:
        return permitApprovalArrived;
    case PLAYER_FLAG_MAYOR_JOB_INTRODUCTION:
        return mayorJobIntroduction;
    case PLAYER_FLAG_PERMIT_APPROVAL:
        return permitApproval;
    case PLAYER_FLAG_PERMIT_INTRODUCTION:
        return permitIntroduction;
    case PLAYER_FLAG_CITIZEN_SATISFACTION_EXPLAINED:
        return citizenSatisfactionExplained;
    case PLAYER_FLAG_TOWN_FLAG_EXPLAINED:
        return townFlagExplained;
    case PLAYER_FLAG_TOWN_TUNE_EXPLAINED:
        return townTuneExplained;
    case PLAYER_FLAG_PWP_EXPLAINED:
        return pwpExplained;
    case PLAYER_FLAG_ORDINANCE_EXPLAINED:
        return ordinanceExplained;
    case PLAYER_FLAG_UNK_0xE_1:
        return unk_0xE_1;
    case PLAYER_FLAG_UNK_0xE_2:
        return unk_0xE_2;
    case PLAYER_FLAG_PERMIT_FINISHED:
        return permitFinished;
    case PLAYER_FLAG_UNK_0xE_4:
        return unk_0xE_4;
    case PLAYER_FLAG_UNK_0xE_5:
        return unk_0xE_5;
    case PLAYER_FLAG_HAS_BEE_STING:
        return hasBeeSting;
    case PLAYER_FLAG_UNK_0xE_7:
        return unk_0xE_7;
    case PLAYER_FLAG_EDIT_DESIGN_INTRO:
        return editDesignIntro;
    case PLAYER_FLAG_UNK_0xF_1:
        return unk_0xF_1;
    case PLAYER_FLAG_UNK_0xF_2:
        return unk_0xF_2;
    case PLAYER_FLAG_CAN_TRAVEL:
        return canTravel;
    case PLAYER_FLAG_HAS_TPC_PICTURE:
        return hasTpcPicture;
    case PLAYER_FLAG_UNK_0xF_5:
        return unk_0xF_5;
    case PLAYER_FLAG_UNK_0xF_6:
        return unk_0xF_6;
    case PLAYER_FLAG_UNK_0xF_7:
        return unk_0xF_7;
    case PLAYER_FLAG_UNK_0x10_0:
        return unk_0x10_0;
    case PLAYER_FLAG_UNK_0x10_1:
        return unk_0x10_1;
    case PLAYER_FLAG_UNK_0x10_2:
        return unk_0x10_2;
    case PLAYER_FLAG_BEFRIEND_SABLE:
        return befriendSable;
    case PLAYER_FLAG_UNK_0x10_7:
        return unk_0x10_7;
    case PLAYER_FLAG_BEFRIEND_SABLE3:
        return befriendSable3;
    case PLAYER_FLAG_UNK_0x11_1:
        return unk_0x11_1;
    case PLAYER_FLAG_UNK_0x11_2:
        return unk_0x11_2;
    case PLAYER_FLAG_UNK_0x11_3:
        return unk_0x11_3;
    case PLAYER_FLAG_UNK_0x11_4:
        return unk_0x11_4;
    case PLAYER_FLAG_UNK_0x12_0:
        return unk_0x12_0;
    case PLAYER_FLAG_UNK_0x12_1:
        return unk_0x12_1;
    case PLAYER_FLAG_TALK_TO_LYLE_FOR_THE_FIRST_TIME:
        return talkToLyleForTheFirstTime;
    case PLAYER_FLAG_UNK_0x12_3:
        return unk_0x12_3;
    case PLAYER_FLAG_UNK_0x12_4:
        return unk_0x12_4;
    case PLAYER_FLAG_UNK_0x12_5:
        return unk_0x12_5;
    case PLAYER_FLAG_UNK_0x12_6:
        return unk_0x12_6;
    case PLAYER_FLAG_UNLOCKED_KAPPN:
        return unlockedKappn;
    case PLAYER_FLAG_LYLE_INTRODUCTION:
        return lyleIntroduction;
    case PLAYER_FLAG_UNK_0x13_1:
        return unk_0x13_1;
    case PLAYER_FLAG_RECEIVED_HHS_INTRO:
        return receivedHhsIntro;
    case PLAYER_FLAG_UNK_0x13_3:
        return unk_0x13_3;
    case PLAYER_FLAG_UNK_0x13_4:
        return unk_0x13_4;
    case PLAYER_FLAG_UNK_0x13_5:
        return unk_0x13_5;
    case PLAYER_FLAG_UNK_0x13_6:
        return unk_0x13_6;
    case PLAYER_FLAG_UNK_0x13_7:
        return unk_0x13_7;
    case PLAYER_FLAG_UNK_0x14_0:
        return unk_0x14_0;
    case PLAYER_FLAG_UNK_0x14_1:
        return unk_0x14_1;
    case PLAYER_FLAG_FINISHED_SHRUNK_SIGNATURES:
        return finishedShrunkSignatures;
    case PLAYER_FLAG_UNK_0x14_3:
        return unk_0x14_3;
    case PLAYER_FLAG_UNK_0x14_4:
        return unk_0x14_4;
    case PLAYER_FLAG_UNK_0x14_5:
        return unk_0x14_5;
    case PLAYER_FLAG_UNK_0x14_6:
        return unk_0x14_6;
    case PLAYER_FLAG_UNK_0x14_7:
        return unk_0x14_7;
    case PLAYER_FLAG_UNK_0x15_0:
        return unk_0x15_0;
    case PLAYER_FLAG_UNK_0x15_1:
        return unk_0x15_1;
    case PLAYER_FLAG_UNK_0x15_2:
        return unk_0x15_2;
    case PLAYER_FLAG_UNK_0x15_3:
        return unk_0x15_3;
    case PLAYER_FLAG_ISABELLE_WALLPAPER_GIFT_FOR_GETTING_HOUSE:
        return isabelleWallpaperGiftForGettingHouse;
    case PLAYER_FLAG_KICK_INTRODUCED:
        return kickIntroduced;
    case PLAYER_FLAG_UNK_0x15_6:
        return unk_0x15_6;
    case PLAYER_FLAG_UNK_0x15_7:
        return unk_0x15_7;
    case PLAYER_FLAG_UNK_0x16_0:
        return unk_0x16_0;
    case PLAYER_FLAG_UNK_0x16_1:
        return unk_0x16_1;
    case PLAYER_FLAG_UNK_0x16_2:
        return unk_0x16_2;
    case PLAYER_FLAG_UNK_0x16_3:
        return unk_0x16_3;
    case PLAYER_FLAG_UNK_0x16_4:
        return GetUnk_0x16_4();
    case PLAYER_FLAG_UNK_0x17_3:
        return unk_0x17_3;
    case PLAYER_FLAG_UNK_0x17_6:
        return unk_0x17_6;
    case PLAYER_FLAG_UNK_0x17_7:
        return GetUnk_0x17_7();
    case PLAYER_FLAG_UNK_0x18_3:
        return unk_0x18_3;
    case PLAYER_FLAG_UNK_0x18_4:
        return unk_0x18_4;
    case PLAYER_FLAG_UNK_0x18_5:
        return GetUnk_0x18_5();
    case PLAYER_FLAG_UNK_0x19_1:
        return unk_0x19_1;
    case PLAYER_FLAG_UNK_0x19_2:
        return unk_0x19_2;
    case PLAYER_FLAG_UNK_0x19_3:
        return unk_0x19_3;
    case PLAYER_FLAG_UNK_0x19_4:
        return unk_0x19_4;
    case PLAYER_FLAG_UNK_0x19_5:
        return unk_0x19_5;
    case PLAYER_FLAG_UNK_0x19_6:
        return unk_0x19_6;
    case PLAYER_FLAG_KNOWS_PERMIT_REQUIREMENTS:
        return knowsPermitRequirements;
    case PLAYER_FLAG_TOM_NOOK_TOLD_YOU_FIRST_PAYMENT:
        return tomNookToldYouFirstPayment;
    case PLAYER_FLAG_PERMIT_POINTS:
        return GetPermitPoints();
    case PLAYER_FLAG_UNK_0x1B_3:
        return unk_0x1B_3;
    case PLAYER_FLAG_UNK_0x1B_4:
        return GetUnk_0x1B_4();
    case PLAYER_FLAG_UNK_0x1C_3:
        return GetUnk_0x1C_3();
    case PLAYER_FLAG_UNK_0x1D_2:
        return GetUnk_0x1D_2();
    case PLAYER_FLAG_UNK_0x1E_1:
        return unk_0x1E_1;
    case PLAYER_FLAG_UNK_0x1E_5:
        return GetUnk_0x1E_5();
    case PLAYER_FLAG_UNK_0x1F_1:
        return unk_0x1F_1;
    case PLAYER_FLAG_HAS_CLUB_TORTIMER_MEMBERSHIP:
        return hasClubTortimerMembership;
    case PLAYER_FLAG_CLUB_TORTIMER_FIRST_ASKED:
        return clubTortimerFirstAsked;
    case PLAYER_FLAG_CLUB_TORTIMER_RULES_EXPLAINED:
        return clubTortimerRulesExplained;
    case PLAYER_FLAG_UNK_0x1F_5:
        return unk_0x1F_5;
    case PLAYER_FLAG_BEST_FRIEND_LIST_EXPLAINED:
        return bestFriendListExplained;
    case PLAYER_FLAG_UNK_0x1F_7:
        return unk_0x1F_7;
    case PLAYER_FLAG_HAS_DUG_UP_FOSSIL:
        return hasDugUpFossil;
    case PLAYER_FLAG_UNK_0x20_1:
        return unk_0x20_1;
    case PLAYER_FLAG_UNK_0x20_2:
        return unk_0x20_2;
    case PLAYER_FLAG_UNK_0x20_3:
        return unk_0x20_3;
    case PLAYER_FLAG_UNK_0x20_4:
        return unk_0x20_4;
    case PLAYER_FLAG_UNK_0x20_5:
        return unk_0x20_5;
    case PLAYER_FLAG_UNK_0x20_6:
        return unk_0x20_6;
    case PLAYER_FLAG_UNK_0x20_7:
        return unk_0x20_7;
    case PLAYER_FLAG_UNK_0x21_0:
        return unk_0x21_0;
    case PLAYER_FLAG_UNK_0x21_1:
        return unk_0x21_1;
    case PLAYER_FLAG_UNK_0x21_2:
        return unk_0x21_2;
    case PLAYER_FLAG_PEOPLE_HERE_EXPLAINED:
        return peopleHereExplained;
    case PLAYER_FLAG_RECEIVED_BULLETIN_BOARD_PERMIT_POINTS:
        return receivedBulletinBoardPermitPoints;
    case PLAYER_FLAG_UNK_0x21_5:
        return unk_0x21_5;
    case PLAYER_FLAG_PEOPLE_HERE_ISLAND_EXPLAINED:
        return peopleHereIslandExplained;
    case PLAYER_FLAG_UNK_0x22_1:
        return unk_0x22_1;
    case PLAYER_FLAG_UNK_0x23_0:
        return unk_0x23_0;
    case PLAYER_FLAG_UNK_0x23_1:
        return unk_0x23_1;
    case PLAYER_FLAG_UNK_0x23_2:
        return unk_0x23_2;
    case PLAYER_FLAG_UNK_0x23_3:
        return unk_0x23_3;
    case PLAYER_FLAG_UNK_0x23_4:
        return unk_0x23_4;
    case PLAYER_FLAG_UNK_0x23_5:
        return unk_0x23_5;
    case PLAYER_FLAG_UNK_0x23_6:
        return unk_0x23_6;
    case PLAYER_FLAG_UNK_0x23_7:
        return unk_0x23_7;
    case PLAYER_FLAG_UNK_0x24_0:
        return unk_0x24_0;
    case PLAYER_FLAG_UNK_0x24_1:
        return unk_0x24_1;
    case PLAYER_FLAG_UNK_0x24_2:
        return unk_0x24_2;
    case PLAYER_FLAG_UNK_0x24_3:
        return unk_0x24_3;
    case PLAYER_FLAG_UNK_0x24_4:
        return unk_0x24_4;
    case PLAYER_FLAG_UNK_0x24_5:
        return unk_0x24_5;
    case PLAYER_FLAG_UNK_0x24_6:
        return unk_0x24_6;
    case PLAYER_FLAG_UNK_0x24_7:
        return unk_0x24_7;
    case PLAYER_FLAG_UNK_0x25_0:
        return unk_0x25_0;
    case PLAYER_FLAG_UNK_0x25_1:
        return unk_0x25_1;
    case PLAYER_FLAG_UNK_0x25_2:
        return unk_0x25_2;
    case PLAYER_FLAG_UNK_0x25_3:
        return unk_0x25_3;
    case PLAYER_FLAG_UNK_0x25_4:
        return unk_0x25_4;
    case PLAYER_FLAG_UNK_0x25_5:
        return unk_0x25_5;
    case PLAYER_FLAG_UNK_0x26_0:
        return unk_0x26_0;
    case PLAYER_FLAG_FRIEND_CARD_EXPLAINED:
        return friendCardExplained;
    case PLAYER_FLAG_HAS_FIRST_BEST_FRIEND:
        return hasFirstBestFriend;
    case PLAYER_FLAG_UNK_0x26_3:
        return unk_0x26_3;
    case PLAYER_FLAG_UNK_0x26_4:
        return unk_0x26_4;
    case PLAYER_FLAG_UNK_0x26_5:
        return unk_0x26_5;
    case PLAYER_FLAG_TPC_EXPLAINED:
        return tpcExplained;
    case PLAYER_FLAG_UNK_0x26_7:
        return unk_0x26_7;
    case PLAYER_FLAG_UNK_0x27_0:
        return unk_0x27_0;
    case PLAYER_FLAG_USED_IMAGE_SHARE:
        return usedImageShare;
    case PLAYER_FLAG_SECRET_STORAGE_EXPLAINED:
        return secretStorageExplained;
    case PLAYER_FLAG_UNK_0x27_3:
        return unk_0x27_3;
    case PLAYER_FLAG_UNK_0x27_4:
        return unk_0x27_4;
    case PLAYER_FLAG_UNK_0x27_5:
        return unk_0x27_5;
    case PLAYER_FLAG_BUILDING_SECRET_STORAGE:
        return buildingSecretStorage;
    case PLAYER_FLAG_UNLOCKED_SECRET_STORAGE:
        return unlockedSecretStorage;
    case PLAYER_FLAG_UNK_0x28_0:
        return unk_0x28_0;
    case PLAYER_FLAG_UNK_0x28_1:
        return unk_0x28_1;
    case PLAYER_FLAG_UNK_0x28_2:
        return GetUnk_0x28_2();
    case PLAYER_FLAG_UNK_0x29_4:
        return GetUnk_0x29_4();
    case PLAYER_FLAG_UNK_0x2A_6:
        return unk_0x2A_6;
    case PLAYER_FLAG_UNK_0x2A_7:
        return unk_0x2A_7;
    case PLAYER_FLAG_UNK_0x2B_0:
        return unk_0x2B_0;
    case PLAYER_FLAG_UNK_0x2B_1:
        return unk_0x2B_1;
    case PLAYER_FLAG_UNK_0x2B_2:
        return unk_0x2B_2;
    case PLAYER_FLAG_UNK_0x2B_3:
        return unk_0x2B_3;
    case PLAYER_FLAG_UNK_0x2B_4:
        return unk_0x2B_4;
    case PLAYER_FLAG_UNK_0x2B_5:
        return unk_0x2B_5;
    case PLAYER_FLAG_UNK_0x2B_6:
        return unk_0x2B_6;
    case PLAYER_FLAG_UNK_0x2B_7:
        return unk_0x2B_7;
    case PLAYER_FLAG_UNK_0x2C_0:
        return unk_0x2C_0;
    case PLAYER_FLAG_UNK_0x2C_1:
        return unk_0x2C_1;
    case PLAYER_FLAG_UNLOCKED_HOUSE_EDITOR:
        return unlockedHouseEditor;
    case PLAYER_FLAG_UNK_0x2C_4:
        return unk_0x2C_4;
    case PLAYER_FLAG_UNK_0x2C_5:
        return unk_0x2C_5;
    case PLAYER_FLAG_UNK_0x2C_6:
        return unk_0x2C_6;
    case PLAYER_FLAG_RECEIVED_CAT_INTRO:
        return receivedCatIntro;
    case PLAYER_FLAG_UNK_0x2D_0:
        return unk_0x2D_0;
    case PLAYER_FLAG_UNK_0x2D_1:
        return unk_0x2D_1;
    case PLAYER_FLAG_UNK_0x2D_2:
        return unk_0x2D_2;
    case PLAYER_FLAG_UNK_0x2D_3:
        return unk_0x2D_3;
    case PLAYER_FLAG_UNK_0x2D_4:
        return unk_0x2D_4;
    case PLAYER_FLAG_UNK_0x2D_5:
        return unk_0x2D_5;
    case PLAYER_FLAG_UNK_0x2D_6:
        return unk_0x2D_6;
    case PLAYER_FLAG_UNK_0x2D_7:
        return unk_0x2D_7;
    case PLAYER_FLAG_UNK_0x2E_0:
        return unk_0x2E_0;
    case PLAYER_FLAG_UNK_0x2E_1:
        return unk_0x2E_1;
    case PLAYER_FLAG_UNK_0x2E_2:
        return unk_0x2E_2;
    case PLAYER_FLAG_UNK_0x2E_3:
        return unk_0x2E_3;
    case PLAYER_FLAG_UNK_0x2E_4:
        return unk_0x2E_4;
    case PLAYER_FLAG_UNK_0x2E_5:
        return unk_0x2E_5;
    case PLAYER_FLAG_UNK_0x2E_6:
        return unk_0x2E_6;
    case PLAYER_FLAG_UNK_0x2E_7:
        return unk_0x2E_7;
    case PLAYER_FLAG_UNK_0x2F_0:
        return unk_0x2F_0;
    case PLAYER_FLAG_UNK_0x2F_1:
        return unk_0x2F_1;
    case PLAYER_FLAG_UNK_0x2F_2:
        return unk_0x2F_2;
    case PLAYER_FLAG_UNK_0x2F_3:
        return unk_0x2F_3;
    case PLAYER_FLAG_UNK_0x2F_4:
        return unk_0x2F_4;
    case PLAYER_FLAG_UNK_0x2F_5:
        return unk_0x2F_5;
    case PLAYER_FLAG_CAN_USE_CENSUS_MENU:
        return canUseCensusMenu;
    case PLAYER_FLAG_UNK_0x2F_7:
        return unk_0x2F_7;
    case PLAYER_FLAG_INITIATIVE_INTRO_EXPLAINED:
        return initiativeIntroExplained;
    case PLAYER_FLAG_STAMP_EXPLAINED:
        return stampExplained;
    case PLAYER_FLAG_COUPON_KICKOFF_EXPLAINED:
        return couponKickoffExplained;
    case PLAYER_FLAG_UNK_0x30_3:
        return unk_0x30_3;
    case PLAYER_FLAG_TPC_INITIATIVES_EXPLAINED:
        return tpcInitiativesExplained;
    case PLAYER_FLAG_UNK_0x30_5:
        return unk_0x30_5;
    case PLAYER_FLAG_UNK_0x30_6:
        return unk_0x30_6;
    case PLAYER_FLAG_UNK_0x30_7:
        return unk_0x30_7;
    case PLAYER_FLAG_UNK_0x31_0:
        return unk_0x31_0;
    case PLAYER_FLAG_UNK_0x31_1:
        return unk_0x31_1;
    case PLAYER_FLAG_UNK_0x31_2:
        return unk_0x31_2;
    case PLAYER_FLAG_UNK_0x31_3:
        return unk_0x31_3;
    case PLAYER_FLAG_UNK_0x31_4:
        return unk_0x31_4;
    case PLAYER_FLAG_UNK_0x31_5:
        return unk_0x31_5;
    case PLAYER_FLAG_CHAT_BUTTON_EXPLAINED:
        return chatButtonExplained;
    case PLAYER_FLAG_UNK_0x31_7:
        return unk_0x31_7;
    case PLAYER_FLAG_UNK_0x32_0:
        return unk_0x32_0;
    case PLAYER_FLAG_INITIATIVES_EXPLAINED:
        return initiativesExplained;
    default:
        return 0xFFFFFFFF;
    }
}
