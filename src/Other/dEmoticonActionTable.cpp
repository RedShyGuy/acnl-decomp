#include "Other/dEmoticonAction.h"
#include "Sound/dSoundLabel.h"

// (the tables of EmoticonAction, generated from the binary; in a file of their own so that GCC does not fold them)

namespace {
// 0x0095274C
EmoticonAction::Step s_Steps0[1] = {
    {HumanAnimName::NML_WAIT_1, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952758
EmoticonAction::Step s_Steps1[1] = {
    {HumanAnimName::MR_NIKO_1, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_01_NIKO},
};
// 0x00952764
EmoticonAction::Step s_Steps2[2] = {
    {HumanAnimName::MR_SMILE_1, EmoticonAction::EFFECT_STOP_ALL, 0, 0, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
    {HumanAnimName::MR_SMILE_2, 3, 0, 1, 0, EmoticonAction::Step::HOOK_UPDATE, 0, SE_MR_02_SMILE_LV},
};
// 0x0095277C
EmoticonAction::Step s_Steps3[2] = {
    {HumanAnimName::MR_HAPPY_1, EmoticonAction::EFFECT_STOP_ALL, 0, 0, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
    {HumanAnimName::MR_HAPPY_2, 13, 0, 1, 0, EmoticonAction::Step::HOOK_UPDATE, 0, SE_MR_03_HAPPY_LV},
};
// 0x00952794
EmoticonAction::Step s_Steps4[2] = {
    {HumanAnimName::MR_LOVE_1, 5, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_04_LOVE},
    {HumanAnimName::MR_LOVE_2, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x009527AC
EmoticonAction::Step s_Steps5[2] = {
    {HumanAnimName::MR_UKI_1, 22, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_05_UKI},
    {HumanAnimName::MR_UKI_2, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x009527C4
EmoticonAction::Step s_Steps6[1] = {
    {HumanAnimName::MR_MUSU_1, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_06_MUSU},
};
// 0x009527D0
EmoticonAction::Step s_Steps7[2] = {
    {HumanAnimName::MR_MUKA_1, 11, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_07_MUKA},
    {HumanAnimName::MR_MUKA_2, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x009527E8
EmoticonAction::Step s_Steps8[2] = {
    {HumanAnimName::MR_PUN_1, EmoticonAction::EFFECT_STOP_ALL, 0, 0, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
    {HumanAnimName::MR_PUN_2, 10, 0, 2, 1, EmoticonAction::Step::HOOK_START, 0, SE_MR_08_PUN},
};
// 0x00952800
EmoticonAction::Step s_Steps9[1] = {
    {HumanAnimName::MR_KOMARI_1, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_09_KOMARI},
};
// 0x0095280C
EmoticonAction::Step s_Steps10[2] = {
    {HumanAnimName::MR_TAME_1, 15, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_10_TAME},
    {HumanAnimName::MR_TAME_2, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952824
EmoticonAction::Step s_Steps11[2] = {
    {HumanAnimName::MR_MU_1, 16, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_11_MU},
    {HumanAnimName::MR_MU_2, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x0095283C
EmoticonAction::Step s_Steps12[2] = {
    {HumanAnimName::MR_OCHI_1, 8, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_12_OCHI},
    {HumanAnimName::MR_OCHI_2, EmoticonAction::EFFECT_NONE, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952854
EmoticonAction::Step s_Steps13[2] = {
    {HumanAnimName::MR_ASERU_1, EmoticonAction::EFFECT_STOP_ALL, 0, 0, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
    {HumanAnimName::MR_ASERU_2, 4, 0, 2, 0, EmoticonAction::Step::HOOK_UPDATE, 0, SE_MR_13_ASERU_LV},
};
// 0x0095286C
EmoticonAction::Step s_Steps14[2] = {
    {HumanAnimName::MR_NAKU_1, EmoticonAction::EFFECT_STOP_ALL, 0, 0, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
    {HumanAnimName::MR_NAKU_2, 6, 0, 0, 0, EmoticonAction::Step::HOOK_UPDATE, 0, SE_MR_14_NAKU_LV},
};
// 0x00952884
EmoticonAction::Step s_Steps15[2] = {
    {HumanAnimName::MR_HA_1, 14, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_15_HA},
    {HumanAnimName::MR_HA_2, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x0095289C
EmoticonAction::Step s_Steps16[2] = {
    {HumanAnimName::MR_A_1, 1, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_16_A},
    {HumanAnimName::MR_A_2, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x009528B4
EmoticonAction::Step s_Steps17[2] = {
    {HumanAnimName::MR_HIKU_1, 12, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_17_HIKU},
    {HumanAnimName::MR_HIKU_2, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x009528CC
EmoticonAction::Step s_Steps18[2] = {
    {HumanAnimName::MR_GAN_1, 2, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_18_GAN},
    {HumanAnimName::MR_GAN_2, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x009528E4
EmoticonAction::Step s_Steps19[2] = {
    {HumanAnimName::MR_HYU_1, 19, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_19_HYU},
    {HumanAnimName::MR_HYU_2, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x009528FC
EmoticonAction::Step s_Steps20[2] = {
    {HumanAnimName::MR_BURU_1, EmoticonAction::EFFECT_STOP_ALL, 0, 0, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
    {HumanAnimName::MR_BURU_2, 9, 0, 2, 0, EmoticonAction::Step::HOOK_UPDATE, 0, SE_MR_20_BURU_LV},
};
// 0x00952914
EmoticonAction::Step s_Steps21[2] = {
    {HumanAnimName::MR_UNA_1, EmoticonAction::EFFECT_STOP_ALL, 0, 0, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
    {HumanAnimName::MR_UNA_2, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 1, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x0095292C
EmoticonAction::Step s_Steps22[2] = {
    {HumanAnimName::MR_PIKON_1, 7, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_22_PIKON},
    {HumanAnimName::MR_PIKON_2, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952944
EmoticonAction::Step s_Steps23[2] = {
    {HumanAnimName::MR_HATENA_1, 0, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_23_HATENA},
    {HumanAnimName::MR_HATENA_2, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x0095295C
EmoticonAction::Step s_Steps24[2] = {
    {HumanAnimName::MR_SITUREN_1, 17, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_24_SITUREN},
    {HumanAnimName::MR_SITUREN_2, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952974
EmoticonAction::Step s_Steps25[2] = {
    {HumanAnimName::MR_NEBOKE_1, 21, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_25_NEBOKE},
    {HumanAnimName::MR_NEBOKE_2, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x0095298C
EmoticonAction::Step s_Steps26[2] = {
    {HumanAnimName::MR_TERE_1, 20, 0, 0, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
    {HumanAnimName::MR_TERE_2, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_UPDATE, 0, SE_MR_26_TERE_LV},
};
// 0x009529A4
EmoticonAction::Step s_Steps27[2] = {
    {HumanAnimName::MR_YARE_1, EmoticonAction::EFFECT_STOP_ALL, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_27_YARE},
    {HumanAnimName::MR_YARE_2, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x009529BC
EmoticonAction::Step s_Steps28[2] = {
    {HumanAnimName::MR_WARU_1, 18, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_28_WARU},
    {HumanAnimName::MR_WARU_2, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x009529D4
EmoticonAction::Step s_Steps29[1] = {
    {HumanAnimName::MR_CLAP_1, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 1, EmoticonAction::Step::HOOK_START, 0, SE_MR_29_CLAP},
};
// 0x009529E0
EmoticonAction::Step s_Steps30[2] = {
    {HumanAnimName::MR_SNEEZE_1, 23, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_30_SNEEZE},
    {HumanAnimName::MR_SNEEZE_2, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x009529F8
EmoticonAction::Step s_Steps31[2] = {
    {HumanAnimName::MR_CHEER_1, 26, 0, 0, 0, EmoticonAction::Step::HOOK_UPDATE, 0, SE_MR_31_CHEER_LV},
    {HumanAnimName::MR_CHEER_2, EmoticonAction::EFFECT_NONE, 0, 1, 0, EmoticonAction::Step::HOOK_UPDATE, 0, SE_MR_31_CHEER_LV},
};
// 0x00952A10
EmoticonAction::Step s_Steps32[2] = {
    {HumanAnimName::MR_GREETING_1, EmoticonAction::EFFECT_STOP_ALL, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_32_GREETING},
    {HumanAnimName::MR_GREETING_2, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952A28
EmoticonAction::Step s_Steps33[2] = {
    {HumanAnimName::MR_SMUGFACE_1, 25, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_33_SMUG_FACE},
    {HumanAnimName::MR_SMUGFACE_2, EmoticonAction::EFFECT_NONE, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952A40
EmoticonAction::Step s_Steps34[2] = {
    {HumanAnimName::MR_HOT_1, 24, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_34_HOT},
    {HumanAnimName::MR_HOT_2, EmoticonAction::EFFECT_NONE, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952A58
EmoticonAction::Step s_Steps35[2] = {
    {HumanAnimName::MR_GRIN_1, 30, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_35_GRIN},
    {HumanAnimName::MR_GRIN_2, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952A70
EmoticonAction::Step s_Steps36[1] = {
    {HumanAnimName::MR_WRYSMILE_1, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_UPDATE, 0, SE_MR_36_WRY_SMILE_LV},
};
// 0x00952A7C
EmoticonAction::Step s_Steps37[1] = {
    {HumanAnimName::MR_FAINTSMILE_1, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952A88
EmoticonAction::Step s_Steps38[2] = {
    {HumanAnimName::MR_BIGSMILE_1, 28, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_38_BIG_SMILE},
    {HumanAnimName::MR_BIGSMILE_2, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952AA0
EmoticonAction::Step s_Steps39[2] = {
    {HumanAnimName::MR_HESITATE_1, EmoticonAction::EFFECT_STOP_ALL, 0, 0, 0, EmoticonAction::Step::HOOK_UPDATE, 0, SE_MR_39_HESITATE_LV},
    {HumanAnimName::MR_HESITATE_2, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_UPDATE, 0, SE_MR_39_HESITATE_LV},
};
// 0x00952AB8
EmoticonAction::Step s_Steps40[2] = {
    {HumanAnimName::MR_NEGATIVE_1, EmoticonAction::EFFECT_STOP_ALL, 0, 0, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
    {HumanAnimName::MR_NEGATIVE_2, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952AD0
EmoticonAction::Step s_Steps41[2] = {
    {HumanAnimName::MR_OOPS_1, 29, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_41_OOPS},
    {HumanAnimName::MR_OOPS_2, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952AE8
EmoticonAction::Step s_Steps42[2] = {
    {HumanAnimName::MR_DANCE_1, 33, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_42_DANCE},
    {HumanAnimName::MR_DANCE_2, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952B00
EmoticonAction::Step s_Steps43[2] = {
    {HumanAnimName::MR_ABSENT_1, 27, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_43_ABSENT},
    {HumanAnimName::MR_ABSENT_2, EmoticonAction::EFFECT_NONE, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952B18
EmoticonAction::Step s_Steps44[2] = {
    {HumanAnimName::MR_SHAKI_1, 32, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_44_SHAKI},
    {HumanAnimName::MR_SHAKI_2, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952B30
EmoticonAction::Step s_Steps45[1] = {
    {HumanAnimName::MR_SLEEP_1, 31, 0, 0, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952B3C
EmoticonAction::Step s_Steps46[2] = {
    {HumanAnimName::MR_SPECIAL_1, EmoticonAction::EFFECT_STOP_ALL, 0, 0, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
    {HumanAnimName::MR_SPECIAL_2, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952B54
EmoticonAction::Step s_Steps47[1] = {
    {HumanAnimName::MR_SEG_1, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952B60
EmoticonAction::Step s_Steps48[2] = {
    {HumanAnimName::MR_MOL_1, EmoticonAction::EFFECT_STOP_ALL, 0, 0, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
    {HumanAnimName::MR_MOL_2, 10, 0, 2, 1, EmoticonAction::Step::HOOK_START, 0, SE_MR_08_PUN},
};
// 0x00952B78
EmoticonAction::Step s_Steps49[1] = {
    {HumanAnimName::MR_MOL_3, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_06_MUSU},
};
// 0x00952B84
EmoticonAction::Step s_Steps50[2] = {
    {HumanAnimName::MR_MOL_4, 19, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_19_HYU},
    {HumanAnimName::MR_MOL_5, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952B9C
EmoticonAction::Step s_Steps51[2] = {
    {HumanAnimName::MR_MOL_6, 1, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_16_A},
    {HumanAnimName::MR_MOL_7, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952BB4
EmoticonAction::Step s_Steps52[2] = {
    {HumanAnimName::MR_MOL_8, EmoticonAction::EFFECT_STOP_ALL, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_27_YARE},
    {HumanAnimName::MR_MOL_9, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952BCC
EmoticonAction::Step s_Steps53[2] = {
    {HumanAnimName::MR_MOL_10, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_06_MUSU},
    {HumanAnimName::MR_MOL_11, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952BE4
EmoticonAction::Step s_Steps54[2] = {
    {HumanAnimName::MR_MOL_12, 34, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
    {HumanAnimName::MR_MOL_13, EmoticonAction::EFFECT_NONE, 0, 1, 1, EmoticonAction::Step::HOOK_START, 0, SE_MR_SPNPC_MOL_GEKIDO},
};
// 0x00952BFC
EmoticonAction::Step s_Steps55[1] = {
    {HumanAnimName::MR_MOL_GENTLE, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952C08
EmoticonAction::Step s_Steps56[2] = {
    {HumanAnimName::MR_PLC_SALUTE_1, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_SPNPC_PLC_SALUTE},
    {HumanAnimName::MR_PLC_SALUTE_2, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952C20
EmoticonAction::Step s_Steps57[1] = {
    {HumanAnimName::MR_MOO_HUKIGEN_1, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952C2C
EmoticonAction::Step s_Steps58[2] = {
    {HumanAnimName::MR_MOO_AKIRE_1, EmoticonAction::EFFECT_STOP_ALL, 0, 0, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
    {HumanAnimName::MR_MOO_AKIRE_2, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952C44
EmoticonAction::Step s_Steps59[2] = {
    {HumanAnimName::MR_MOO_BIKKURI_1, 1, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_16_A},
    {HumanAnimName::MR_MOO_BIKKURI_2, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952C5C
EmoticonAction::Step s_Steps60[1] = {
    {HumanAnimName::MR_MOO_MOGAKU_1, EmoticonAction::EFFECT_STOP_ALL, 0, 2, 0, EmoticonAction::Step::HOOK_UPDATE, 0, SE_MR_SPNPC_MOO_MOGAKU_LV},
};
// 0x00952C68
EmoticonAction::Step s_Steps61[2] = {
    {HumanAnimName::MR_BPT_SPELL_1, EmoticonAction::EFFECT_STOP_ALL, 0, 0, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
    {HumanAnimName::MR_BPT_SPELL_2, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952C80
EmoticonAction::Step s_Steps62[2] = {
    {HumanAnimName::MR_BPT_DIVINE_1, 35, 0, 0, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_SPNPC_BPT_DIVINE},
    {HumanAnimName::MR_BPT_DIVINE_2, EmoticonAction::EFFECT_NONE, 0, 2, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952C98
EmoticonAction::Step s_Steps63[2] = {
    {HumanAnimName::BEV_ESTIMATE_1, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_START, 0, SE_MR_SPNPC_BEV_ESTIMATE},
    {HumanAnimName::NML_WAIT_1, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
// 0x00952CB0
EmoticonAction::Step s_Steps64[2] = {
    {HumanAnimName::MR_OTT_TABLET_1, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
    {HumanAnimName::MR_OTT_TABLET_2, EmoticonAction::EFFECT_STOP_ALL, 0, 1, 0, EmoticonAction::Step::HOOK_NONE, 0, 0},
};
} // namespace

// 0x00952CCC
EmoticonAction::Info EmoticonAction::s_Infos[EMOTICON_NUM] = {
    {s_Steps0, 1, 0},
    {s_Steps1, 1, 22},
    {s_Steps2, 2, 30},
    {s_Steps3, 2, 66},
    {s_Steps4, 2, 45},
    {s_Steps5, 2, 54},
    {s_Steps6, 1, 22},
    {s_Steps7, 2, 22},
    {s_Steps8, 2, 51},
    {s_Steps9, 1, 22},
    {s_Steps10, 2, 60},
    {s_Steps11, 2, 66},
    {s_Steps12, 2, 42},
    {s_Steps13, 2, 51},
    {s_Steps14, 2, 51},
    {s_Steps15, 2, 22},
    {s_Steps16, 2, 30},
    {s_Steps17, 2, 22},
    {s_Steps18, 2, 22},
    {s_Steps19, 2, 51},
    {s_Steps20, 2, 37},
    {s_Steps21, 2, 40},
    {s_Steps22, 2, 30},
    {s_Steps23, 2, 30},
    {s_Steps24, 2, 36},
    {s_Steps25, 2, 58},
    {s_Steps26, 2, 60},
    {s_Steps27, 2, 52},
    {s_Steps28, 2, 39},
    {s_Steps29, 1, 30},
    {s_Steps30, 2, 50},
    {s_Steps31, 2, 27},
    {s_Steps32, 2, 36},
    {s_Steps33, 2, 47},
    {s_Steps34, 2, 61},
    {s_Steps35, 2, 31},
    {s_Steps36, 1, 29},
    {s_Steps37, 1, 17},
    {s_Steps38, 2, 28},
    {s_Steps39, 2, 56},
    {s_Steps40, 2, 31},
    {s_Steps41, 2, 39},
    {s_Steps42, 2, 49},
    {s_Steps43, 2, 30},
    {s_Steps44, 2, 38},
    {s_Steps45, 1, 30},
    {s_Steps46, 2, 126},
    {s_Steps47, 1, 60},
    {s_Steps48, 2, 60},
    {s_Steps49, 1, 60},
    {s_Steps50, 2, 60},
    {s_Steps51, 2, 60},
    {s_Steps52, 2, 60},
    {s_Steps53, 2, 60},
    {s_Steps54, 2, 60},
    {s_Steps55, 1, 60},
    {s_Steps56, 2, 60},
    {s_Steps57, 1, 60},
    {s_Steps58, 2, 60},
    {s_Steps59, 2, 60},
    {s_Steps60, 1, 60},
    {s_Steps61, 2, 60},
    {s_Steps62, 2, 60},
    {s_Steps63, 2, 60},
    {s_Steps64, 2, 60},
};

namespace {
// 0x0085F444
const u32 s_EffectParts0[1] = {0x20404};
// 0x0085F448
const EmoticonAction::EffectInfo s_EffectInfo0 = {s_EffectParts0, 1};
// 0x0085F450
const u32 s_EffectParts1[1] = {0x20401};
// 0x0085F454
const EmoticonAction::EffectInfo s_EffectInfo1 = {s_EffectParts1, 1};
// 0x0085F330
const u32 s_EffectParts2[1] = {0x512};
// 0x0085F334
const EmoticonAction::EffectInfo s_EffectInfo2 = {s_EffectParts2, 1};
// 0x0085F3DC
const u32 s_EffectParts3[1] = {0x926};
// 0x0085F3E0
const EmoticonAction::EffectInfo s_EffectInfo3 = {s_EffectParts3, 1};
// 0x0085F3D0
const u32 s_EffectParts4[1] = {0x50E};
// 0x0085F3D4
const EmoticonAction::EffectInfo s_EffectInfo4 = {s_EffectParts4, 1};
// 0x0085F33C
const u32 s_EffectParts5[1] = {0x20805};
// 0x0085F340
const EmoticonAction::EffectInfo s_EffectInfo5 = {s_EffectParts5, 1};
// 0x0085F354
const u32 s_EffectParts6[2] = {0x4110, 0x8111};
// 0x0085F35C
const EmoticonAction::EffectInfo s_EffectInfo6 = {s_EffectParts6, 2};
// 0x0085F418
const u32 s_EffectParts7[2] = {0x20407, 0x51D};
// 0x0085F420
const EmoticonAction::EffectInfo s_EffectInfo7 = {s_EffectParts7, 2};
// 0x0085F364
const u32 s_EffectParts8[1] = {0x91F};
// 0x0085F368
const EmoticonAction::EffectInfo s_EffectInfo8 = {s_EffectParts8, 1};
// 0x0085F3E8
const u32 s_EffectParts9[1] = {0x90F};
// 0x0085F3EC
const EmoticonAction::EffectInfo s_EffectInfo9 = {s_EffectParts9, 1};
// 0x0085F37C
const u32 s_EffectParts10[2] = {0x91E, 0x90D};
// 0x0085F384
const EmoticonAction::EffectInfo s_EffectInfo10 = {s_EffectParts10, 2};
// 0x0085F38C
const u32 s_EffectParts11[2] = {0x518, 0x90D};
// 0x0085F394
const EmoticonAction::EffectInfo s_EffectInfo11 = {s_EffectParts11, 2};
// 0x0085F39C
const u32 s_EffectParts12[1] = {0x514};
// 0x0085F3A0
const EmoticonAction::EffectInfo s_EffectInfo12 = {s_EffectParts12, 1};
// 0x0085F370
const u32 s_EffectParts13[1] = {0x913};
// 0x0085F374
const EmoticonAction::EffectInfo s_EffectInfo13 = {s_EffectParts13, 1};
// 0x0085F45C
const u32 s_EffectParts14[2] = {0x21402, 0x22403};
// 0x0085F464
const EmoticonAction::EffectInfo s_EffectInfo14 = {s_EffectParts14, 2};
// 0x0085F3A8
const u32 s_EffectParts15[1] = {0x10120};
// 0x0085F3AC
const EmoticonAction::EffectInfo s_EffectInfo15 = {s_EffectParts15, 1};
// 0x0085F3B4
const u32 s_EffectParts16[1] = {0x517};
// 0x0085F3B8
const EmoticonAction::EffectInfo s_EffectInfo16 = {s_EffectParts16, 1};
// 0x0085F348
const u32 s_EffectParts17[1] = {0x20806};
// 0x0085F34C
const EmoticonAction::EffectInfo s_EffectInfo17 = {s_EffectParts17, 1};
// 0x0085F3F4
const u32 s_EffectParts18[2] = {0x1927, 0x2928};
// 0x0085F3FC
const EmoticonAction::EffectInfo s_EffectInfo18 = {s_EffectParts18, 2};
// 0x0085F3C0
const u32 s_EffectParts19[2] = {0x1915, 0x2916};
// 0x0085F3C8
const EmoticonAction::EffectInfo s_EffectInfo19 = {s_EffectParts19, 2};
// 0x0085F404
const u32 s_EffectParts20[3] = {0x921, 0x4123, 0x8122};
// 0x0085F410
const EmoticonAction::EffectInfo s_EffectInfo20 = {s_EffectParts20, 3};
// 0x0085F428
const u32 s_EffectParts21[1] = {0x119};
// 0x0085F42C
const EmoticonAction::EffectInfo s_EffectInfo21 = {s_EffectParts21, 1};
// 0x0085F434
const u32 s_EffectParts22[2] = {0x1524, 0x2525};
// 0x0085F43C
const EmoticonAction::EffectInfo s_EffectInfo22 = {s_EffectParts22, 2};
// 0x0085F46C
const u32 s_EffectParts23[1] = {0x22C};
// 0x0085F470
const EmoticonAction::EffectInfo s_EffectInfo23 = {s_EffectParts23, 1};
// 0x0085F478
const u32 s_EffectParts24[1] = {0x225};
// 0x0085F47C
const EmoticonAction::EffectInfo s_EffectInfo24 = {s_EffectParts24, 1};
// 0x0085F484
const u32 s_EffectParts25[1] = {0xA2B};
// 0x0085F488
const EmoticonAction::EffectInfo s_EffectInfo25 = {s_EffectParts25, 1};
// 0x0085F490
const u32 s_EffectParts26[1] = {0xA20};
// 0x0085F494
const EmoticonAction::EffectInfo s_EffectInfo26 = {s_EffectParts26, 1};
// 0x0085F49C
const u32 s_EffectParts27[1] = {0x622};
// 0x0085F4A0
const EmoticonAction::EffectInfo s_EffectInfo27 = {s_EffectParts27, 1};
// 0x0085F4A8
const u32 s_EffectParts28[1] = {0x21F};
// 0x0085F4AC
const EmoticonAction::EffectInfo s_EffectInfo28 = {s_EffectParts28, 1};
// 0x0085F4B4
const u32 s_EffectParts29[1] = {0x229};
// 0x0085F4B8
const EmoticonAction::EffectInfo s_EffectInfo29 = {s_EffectParts29, 1};
// 0x0085F4C0
const u32 s_EffectParts30[1] = {0x224};
// 0x0085F4C4
const EmoticonAction::EffectInfo s_EffectInfo30 = {s_EffectParts30, 1};
// 0x0085F4CC
const u32 s_EffectParts31[1] = {0x12D};
// 0x0085F4D0
const EmoticonAction::EffectInfo s_EffectInfo31 = {s_EffectParts31, 1};
// 0x0085F4D8
const u32 s_EffectParts32[1] = {0xA2A};
// 0x0085F4DC
const EmoticonAction::EffectInfo s_EffectInfo32 = {s_EffectParts32, 1};
// 0x0085F4E4
const u32 s_EffectParts33[1] = {0xA21};
// 0x0085F4E8
const EmoticonAction::EffectInfo s_EffectInfo33 = {s_EffectParts33, 1};
// 0x0085F4F0
const u32 s_EffectParts34[2] = {0xA28, 0xA27};
// 0x0085F4F8
const EmoticonAction::EffectInfo s_EffectInfo34 = {s_EffectParts34, 2};
// 0x0085F500
const u32 s_EffectParts35[1] = {0xD2A};
// 0x0085F504
const EmoticonAction::EffectInfo s_EffectInfo35 = {s_EffectParts35, 1};
} // namespace

// 0x00952FE4
const EmoticonAction::EffectInfo* EmoticonAction::s_Effects[EFFECT_NUM] = {
    &s_EffectInfo0,
    &s_EffectInfo1,
    &s_EffectInfo2,
    &s_EffectInfo3,
    &s_EffectInfo4,
    &s_EffectInfo5,
    &s_EffectInfo6,
    &s_EffectInfo7,
    &s_EffectInfo8,
    &s_EffectInfo9,
    &s_EffectInfo10,
    &s_EffectInfo11,
    &s_EffectInfo12,
    &s_EffectInfo13,
    &s_EffectInfo14,
    &s_EffectInfo15,
    &s_EffectInfo16,
    &s_EffectInfo17,
    &s_EffectInfo18,
    &s_EffectInfo19,
    &s_EffectInfo20,
    &s_EffectInfo21,
    &s_EffectInfo22,
    &s_EffectInfo23,
    &s_EffectInfo24,
    &s_EffectInfo25,
    &s_EffectInfo26,
    &s_EffectInfo27,
    &s_EffectInfo28,
    &s_EffectInfo29,
    &s_EffectInfo30,
    &s_EffectInfo31,
    &s_EffectInfo32,
    &s_EffectInfo33,
    &s_EffectInfo34,
    &s_EffectInfo35,
};

// 0x00881B4C
const f32 EmoticonAction::s_AnimSpeed = 1.0f;
// 0x00881B48
const f32 EmoticonAction::s_StartMorphDuration = 10.0f;
