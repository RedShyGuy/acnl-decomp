#include "Ac/dAcPlayer.h"
#include "Human/dHumanAnimName.h"
#include "Other/dSeadParticle.h"
#include "Particle/dParticleId.h"
#include "Player/player_Extern.h"
#include "field/dFdInfo.h"

// The constants of the player code that the original loads from .rodata (in their own file, otherwise GCC folds them).

// 0x00887A84
extern const f32 PLAYER_CONST_887A84 = 5.0f;
// 0x00887B64
extern const s32 PLAYER_CONST_887B64 = 54;
// 0x00887CE4
extern const f32 PLAYER_CONST_887CE4 = 0.375f;
// 0x00887A54
extern const f32 PLAYER_CONST_887A54 = 13.0f;
// 0x00887924
extern const u32 PLAYER_CONST_887924 = 14;
// 0x00887928
extern const u32 PLAYER_CONST_887928 = 12;
// 0x0088792C
extern const u32 PLAYER_CONST_88792C = 6;
// 0x00887930
extern const f32 PLAYER_CONST_887930 = -0.45f;
// 0x00887934
extern const u32 PLAYER_CONST_887934 = 30;
// 0x00887938
extern const u32 PLAYER_CONST_887938 = 42;
// 0x0088793C
extern const f32 PLAYER_CONST_88793C = 0.15f;
// 0x00887940
extern const f32 PLAYER_CONST_887940 = 0.08f;
// 0x0088794C
extern const f32 PLAYER_CONST_88794C = 0.13f;
// 0x00887950
extern const f32 PLAYER_CONST_887950 = 22.0f;
// 0x00887958
extern const f32 PLAYER_CONST_887958 = 0.42f;
// 0x00887964
extern const u32 PLAYER_CONST_887964 = 50;
// 0x00887968
extern const u32 PLAYER_CONST_887968 = 26;
// 0x0088796C
extern const u32 PLAYER_CONST_88796C = 46;
// 0x008879AC
extern const u32 PLAYER_CONST_8879AC = 30;
// 0x008879B8
extern const s32 PLAYER_CONST_8879B8 = 700;
// 0x008879C0
extern const f32 PLAYER_CONST_8879C0 = 5.0f;
// 0x00887A40
extern const u32 PLAYER_CONST_887A40 = 13;
// 0x00887A44
extern const f32 PLAYER_CONST_887A44 = 12.0f;
// 0x00887A48
extern const u32 PLAYER_CONST_887A48 = 36;
// 0x008879B0
extern const u32 PLAYER_CONST_8879B0 = 30;
// 0x00887A28
extern const f32 PLAYER_CONST_887A28 = 5.0f;
// 0x008878C0
extern const u32 PLAYER_CONST_8878C0 = 12;
// 0x008878C4
extern const f32 PLAYER_CONST_8878C4 = 0.52f;
// 0x008878C8
extern const f32 PLAYER_CONST_8878C8 = 12.0f;
// 0x008878CC
extern const f32 PLAYER_CONST_8878CC = 75.0f;
// 0x008878F8
extern const f32 PLAYER_CONST_8878F8 = -20.0f;
// 0x008878FC
extern const f32 PLAYER_CONST_8878FC = 15.0f;
// 0x00887900
extern const f32 PLAYER_CONST_887900 = 12.0f;
// 0x008878BC
extern const f32 PLAYER_CONST_8878BC = -2.0f;
// 0x008879B4
extern const u32 PLAYER_CONST_8879B4 = 30;
// 0x00887970
extern const u32 PLAYER_CONST_887970 = 90;
// 0x00887884
extern const f32 PLAYER_CONST_887884 = 3.2f;
// 0x008878B0
extern const u16 PLAYER_CONST_8878B0 = 2200;

// 0x00843BE3
const AcPlayer::ItemMoveFrames AcPlayer::s_ShowOffFrames = {0, 0, 20, 15};
// 0x00843BE7
const AcPlayer::ItemMoveFrames AcPlayer::s_PickUpShowOffFrames = {6, 10, 0, 0};
// 0x00843BEB
const AcPlayer::ItemMoveFrames AcPlayer::s_NetCatchFrames = {0, 0, 43, 33};
// 0x00843C00
const u16 AcPlayer::s_EatAnims[3] = {HumanAnimName::MENU_EAT_1, HumanAnimName::MENU_EAT_2, HumanAnimName::MENU_EAT_3};
// 0x00843C06
const AcPlayer::ItemMoveFrames AcPlayer::s_PickUpFrames[2] = {{6, 10, 11, 23}, {8, 13, 13, 46}};

// 0x00843A00
const s32 AcPlayer::s_RunSmokeEffects[EFFECT_GROUND_NUM] = {
    -1,                         // EFFECT_GROUND_NONE
    PARTICLE_CG_PLRS_SMOKE,     // EFFECT_GROUND_STONE
    PARTICLE_CG_PLRS_SMOKE,     // EFFECT_GROUND_SOIL
    PARTICLE_CG_PLRS_SOIL,      // EFFECT_GROUND_BARE_SOIL
    PARTICLE_CG_PLRS_SNOW,      // EFFECT_GROUND_SNOW
    PARTICLE_CG_PLRS_SAND,      // EFFECT_GROUND_SAND
    PARTICLE_CG_PLRS_MOD,       // EFFECT_GROUND_WET_SAND
    PARTICLE_CG_PLRS_WATER,     // EFFECT_GROUND_WET_BARE_SOIL
    PARTICLE_CG_PLRS_WATER,     // EFFECT_GROUND_WET
    PARTICLE_CG_PLRS_SEA,       // EFFECT_GROUND_WATER
};

// 0x00843B18
const AcPlayer::GroundEffect AcPlayer::s_DownEffects[EFFECT_GROUND_NUM] = {
    {-1, NULL},                                                  // EFFECT_GROUND_NONE
    {PARTICLE_CGU_PLY_DOWN_DUST, NULL},                          // EFFECT_GROUND_STONE
    {PARTICLE_CGU_PLY_DOWN_DUST, NULL},                          // EFFECT_GROUND_SOIL
    {PARTICLE_CGU_PLY_DOWN_DUST, NULL},                          // EFFECT_GROUND_BARE_SOIL
    {PARTICLE_CGU_PLY_DOWN_SNOW, NULL},                          // EFFECT_GROUND_SNOW
    {PARTICLE_CGU_PLY_DOWN_SAND, NULL},                          // EFFECT_GROUND_SAND
    {PARTICLE_CGU_PLY_DOWN_RAIN, &AcPlayer::DownRainLandCallback}, // EFFECT_GROUND_WET_SAND
    {PARTICLE_CGU_PLY_DOWN_RAIN, &AcPlayer::DownRainLandCallback}, // EFFECT_GROUND_WET_BARE_SOIL
    {PARTICLE_CGU_PLY_DOWN_RAIN, &AcPlayer::DownRainLandCallback}, // EFFECT_GROUND_WET
    {PARTICLE_CGU_PLY_DOWN_RAIN, &AcPlayer::DownRainLandCallback}, // EFFECT_GROUND_WATER
};

// 0x00844560
const AcPlayer::TransactionAnims AcPlayer::s_TransactionAnims[4] = {
    {HumanAnimName::TRANS_PASS_1, HumanAnimName::TRANS_PASS_2, HumanAnimName::TRANS_PASS_3,
     HumanAnimName::TRANS_PASS_WAIT_1, HumanAnimName::TRANS_RECEIVE_1, HumanAnimName::TRANS_RECEIVE_2,
     HumanAnimName::TRANS_RECEIVE_WAIT_1, HumanAnimName::TRANS_PUTAWAY_1},
    {HumanAnimName::TRANS_PASS1, HumanAnimName::TRANS_PASS2, HumanAnimName::TRANS_PASS3,
     HumanAnimName::TRANS_PASS_WAIT1, HumanAnimName::TRANS_RECEIVE1, HumanAnimName::TRANS_RECEIVE2,
     HumanAnimName::TRANS_RECEIVE_WAIT1, HumanAnimName::TRANS_PUTAWAY1},
    {HumanAnimName::MAIL_PASS_1, HumanAnimName::COUNT, HumanAnimName::COUNT, HumanAnimName::COUNT,
     HumanAnimName::COUNT, HumanAnimName::MAIL_PUTAWAY_1, HumanAnimName::MAIL_RECEIVE_1,
     HumanAnimName::MAIL_RECEIVE_2},
    {HumanAnimName::TRANS_PASS_1, HumanAnimName::TRANS_PASS_2, HumanAnimName::TRANS_PASS_3,
     HumanAnimName::TRANS_PASS_WAIT_1, HumanAnimName::TRANS_RECEIVE_1, HumanAnimName::TRANS_RECEIVE_2,
     HumanAnimName::TRANS_RECEIVE_WAIT_1, HumanAnimName::TRANS_PUTAWAY_1},
};

// 0x00843B68
// 0x008445AC
const u16 AcPlayer::s_DoorEnterAnims[7] = {
    HumanAnimName::DOOR_IN_1,     HumanAnimName::NODOOR_IN_1,   HumanAnimName::NODOOR_TENT_IN_1,
    HumanAnimName::RESET_IN_1,    HumanAnimName::PHOTOBOX_IN_1, HumanAnimName::DEPART_IN_1,
    HumanAnimName::R_VCAR_IN_1,
};

const AcPlayer::GroundEffect AcPlayer::s_SlideEffects[EFFECT_GROUND_NUM] = {
    {-1, NULL},                                                     // EFFECT_GROUND_NONE
    {PARTICLE_CG_SLIPSMOKE, NULL},                                  // EFFECT_GROUND_STONE
    {PARTICLE_CG_SLIPSMOKE, NULL},                                  // EFFECT_GROUND_SOIL
    {PARTICLE_CG_SLIPSOIL, NULL},                                   // EFFECT_GROUND_BARE_SOIL
    {PARTICLE_CG_SLIPSNOW, &AcPlayer::SlideSnowLandCallback},       // EFFECT_GROUND_SNOW
    {PARTICLE_CG_SLIPSAND, &AcPlayer::SlideSandLandCallback},       // EFFECT_GROUND_SAND
    {PARTICLE_CG_SLIPMOD, &SeadParticle::GroundWaterLandCallback},  // EFFECT_GROUND_WET_SAND
    {PARTICLE_CG_SLIPWATER, &AcPlayer::SlideWaterLandCallback},     // EFFECT_GROUND_WET_BARE_SOIL
    {PARTICLE_CG_SLIPWATER, &AcPlayer::SlideWaterLandCallback},     // EFFECT_GROUND_WET
    {PARTICLE_CG_SLIPWATER, &AcPlayer::SlideWaterLandCallback},     // EFFECT_GROUND_WATER
};
// 0x00843A28
const AcPlayer::PatEffect AcPlayer::s_PatEffects[EFFECT_GROUND_NUM] = {
    {{-1, NULL}, {-1, NULL}},                                                    // EFFECT_GROUND_NONE
    {{-1, NULL}, {-1, NULL}},                                                    // EFFECT_GROUND_STONE
    {{PARTICLE_CG_SCP_SMOKEPETA, NULL}, {-1, NULL}},                             // EFFECT_GROUND_SOIL
    {{PARTICLE_CG_SCP_SOILPETA, NULL}, {-1, NULL}},                              // EFFECT_GROUND_BARE_SOIL
    {{PARTICLE_CG_SCP_SNOWPETA, &AcPlayer::SlideSnowLandCallback}, {-1, NULL}},  // EFFECT_GROUND_SNOW
    {{PARTICLE_CG_SCP_SANDPETA, &AcPlayer::SlideSandLandCallback}, {-1, NULL}},  // EFFECT_GROUND_SAND
    {{PARTICLE_CG_SCP_SANDPETA, NULL},
     {PARTICLE_CG_SCP_WATERPETA, &AcPlayer::SlideWaterLandCallback}},            // EFFECT_GROUND_WET_SAND
    {{PARTICLE_CG_SCP_WATERPETA, &AcPlayer::SlideWaterLandCallback}, {-1, NULL}}, // EFFECT_GROUND_WET_BARE_SOIL
    {{PARTICLE_CG_SCP_WATERPETA, &AcPlayer::SlideWaterLandCallback}, {-1, NULL}}, // EFFECT_GROUND_WET
    {{PARTICLE_CG_SCP_WATERPETA, &AcPlayer::SlideWaterLandCallback}, {-1, NULL}}, // EFFECT_GROUND_WATER
};
// 0x00843AC8
const AcPlayer::GroundEffect AcPlayer::s_ChangeEffects[EFFECT_GROUND_NUM] = {
    {-1, NULL},                                                  // EFFECT_GROUND_NONE
    {PARTICLE_CG_CHG_SMOKE, NULL},                               // EFFECT_GROUND_STONE
    {PARTICLE_CG_CHG_SMOKE, NULL},                               // EFFECT_GROUND_SOIL
    {PARTICLE_CG_CHG_SOIL, NULL},                                // EFFECT_GROUND_BARE_SOIL
    {PARTICLE_CG_CHG_SNOW, &AcPlayer::SlideSnowLandCallback},    // EFFECT_GROUND_SNOW
    {PARTICLE_CG_CHG_SAND, &AcPlayer::SlideSandLandCallback},    // EFFECT_GROUND_SAND
    {PARTICLE_CG_CHG_MOD, &AcPlayer::SlideWaterLandCallback},    // EFFECT_GROUND_WET_SAND
    {PARTICLE_CG_CHG_WATER, &AcPlayer::SlideWaterLandCallback},  // EFFECT_GROUND_WET_BARE_SOIL
    {PARTICLE_CG_CHG_WATER, &AcPlayer::SlideWaterLandCallback},  // EFFECT_GROUND_WET
    {PARTICLE_CG_CHG_WATER, &AcPlayer::SlideWaterLandCallback},  // EFFECT_GROUND_WATER
};
// (the owner of this object is not decompiled yet)
// 0x009C9FD4
Unknown9C9FD4 g_Unknown9C9FD4;
// 0x00887A74
extern const f32 PLAYER_CONST_887A74 = 5.0f;
// 0x00887CFC
extern const u32 PLAYER_CONST_887CFC = 2;
// 0x00887A68
extern const f32 PLAYER_CONST_887A68 = 2.0f;
// 0x00887A6C
extern const f32 PLAYER_CONST_887A6C = 17.0f;
// 0x00887A70
extern const f32 PLAYER_CONST_887A70 = 12.0f;
// 0x00887A78
extern const f32 PLAYER_CONST_887A78 = 6.0f;
// 0x00887A7C
extern const f32 PLAYER_CONST_887A7C = 1.2f;
// 0x00887A80
extern const f32 PLAYER_CONST_887A80 = 0.5f;
// 0x00887B68
extern const s32 PLAYER_CONST_887B68 = 0;
// 0x00887B48
extern const s32 PLAYER_CONST_887B48 = 45;
// 0x00887A50
extern const u32 PLAYER_CONST_887A50 = 10;
// 0x00887870
extern const f32 PLAYER_CONST_887870 = 0.4f;
// 0x00887874
extern const f32 PLAYER_CONST_887874 = 0.4f;
// 0x00887878
extern const f32 PLAYER_CONST_887878 = 0.25f;
// 0x0088787C
extern const f32 PLAYER_CONST_88787C = 0.25f;
// 0x00887B6C
extern const f32 PLAYER_CONST_887B6C = 16.0f;

// 0x00887B70
extern const s32 PLAYER_CONST_887B70 = 45;
// 0x00887B74
extern const f32 PLAYER_CONST_887B74 = 15.0f;
// 0x00887B78
extern const f32 PLAYER_CONST_887B78 = -11.0f;
// 0x00887B7C
extern const f32 PLAYER_CONST_887B7C = 9.0f;
// 0x00887B80
extern const f32 PLAYER_CONST_887B80 = 15.0f;
// 0x00887B84
extern const f32 PLAYER_CONST_887B84 = -11.0f;
// 0x00887B88
extern const f32 PLAYER_CONST_887B88 = 15.0f;
// 0x00887B8C
extern const f32 PLAYER_CONST_887B8C = 15.0f;
// 0x00887B90
extern const f32 PLAYER_CONST_887B90 = -11.0f;
// 0x00887B94
extern const f32 PLAYER_CONST_887B94 = 10.0f;
// 0x00887B98
extern const f32 PLAYER_CONST_887B98 = 10.0f;
// 0x00887B9C
extern const f32 PLAYER_CONST_887B9C = 8.0f;
// 0x00887BA0
extern const f32 PLAYER_CONST_887BA0 = 28.0f;
// 0x00887BA4
extern const f32 PLAYER_CONST_887BA4 = 15.0f;
// 0x00887BA8
extern const f32 PLAYER_CONST_887BA8 = -10.0f;
// 0x00887BAC
extern const f32 PLAYER_CONST_887BAC = 4.0f;
// 0x00887BB0
extern const f32 PLAYER_CONST_887BB0 = 0.0f;
// 0x00887BB4
extern const f32 PLAYER_CONST_887BB4 = -15.0f;
// 0x00887BB8
extern const f32 PLAYER_CONST_887BB8 = 15.0f;
// 0x00887BBC
extern const f32 PLAYER_CONST_887BBC = 15.0f;
// 0x00887BC0
extern const f32 PLAYER_CONST_887BC0 = -6.0f;
// 0x00887BC4
extern const f32 PLAYER_CONST_887BC4 = 26.0f;
// 0x00887BC8
extern const f32 PLAYER_CONST_887BC8 = 15.0f;
// 0x00887BCC
extern const f32 PLAYER_CONST_887BCC = -7.0f;
// 0x00887BD0
extern const f32 PLAYER_CONST_887BD0 = 10.0f;
// 0x00887BD4
extern const f32 PLAYER_CONST_887BD4 = 5.0f;
// 0x00887BD8
extern const f32 PLAYER_CONST_887BD8 = -9.0f;
// 0x00887BDC
extern const f32 PLAYER_CONST_887BDC = 28.0f;
// 0x00887BE0
extern const f32 PLAYER_CONST_887BE0 = 5.0f;
// 0x00887BE4
extern const f32 PLAYER_CONST_887BE4 = -13.0f;
// 0x00887BE8
extern const f32 PLAYER_CONST_887BE8 = 16.0f;
// 0x00887BEC
extern const f32 PLAYER_CONST_887BEC = 6.0f;
// 0x00887BF0
extern const f32 PLAYER_CONST_887BF0 = -8.0f;
// 0x00887BF4
extern const f32 PLAYER_CONST_887BF4 = -10.0f;
// 0x00887BF8
extern const f32 PLAYER_CONST_887BF8 = -20.0f;
// 0x00887BFC
extern const f32 PLAYER_CONST_887BFC = 0.0f;
// 0x00887C00
extern const f32 PLAYER_CONST_887C00 = -15.0f;
// 0x00887AD0
extern const f32 PLAYER_CONST_887AD0 = 15.0f;
// 0x00887AD4
extern const f32 PLAYER_CONST_887AD4 = 10.0f;
// 0x00887AD8
extern const f32 PLAYER_CONST_887AD8 = 40.0f;
// 0x00887ADC
extern const f32 PLAYER_CONST_887ADC = 8.0f;
// 0x0088789C
extern const f32 PLAYER_CONST_88789C = 0.3f;
// 0x00887880
extern const f32 PLAYER_CONST_887880 = 0.97f;
// 0x00887898
extern const f32 PLAYER_CONST_887898 = 0.8f;
// 0x00887954
extern const f32 PLAYER_CONST_887954 = 1.3f;
// 0x0088795C
extern const f32 PLAYER_CONST_88795C = 0.965f;
// 0x00887A8C
extern const u32 PLAYER_CONST_887A8C = 10;
// 0x00887C4C
extern const u32 PLAYER_CONST_887C4C = 8;
// 0x00887C48
extern const f32 PLAYER_CONST_887C48 = 5.0f;
// 0x00887A4C
extern const f32 PLAYER_CONST_887A4C = 12.0f;
// 0x00887C04
extern const s32 PLAYER_CONST_887C04 = 4;
// 0x00887C08
extern const s32 PLAYER_CONST_887C08 = 4;
// 0x00887C0C
extern const f32 PLAYER_CONST_887C0C = 8.0f;
// 0x00887C10
extern const f32 PLAYER_CONST_887C10 = 16.0f;
// 0x00887C14
extern const f32 PLAYER_CONST_887C14 = 0.0f;
// 0x00887C18
extern const f32 PLAYER_CONST_887C18 = 0.0f;
// 0x008878B4
extern const f32 PLAYER_CONST_8878B4 = 4.0f;
// 0x00887974
extern const s32 SWIM_RIPPLE_INTERVAL_FAST = 5;
// 0x00887978
extern const s32 SWIM_RIPPLE_INTERVAL_SLOW = 14;
// 0x0088797C
extern const f32 SWIM_RIPPLE_MIN_DEPTH = 30.0f;
// 0x00887A94
extern const u32 SLINGSHOT_SPEED = 10;
// 0x00887A98
extern const u32 SLINGSHOT_SHOT_RADIUS = 3;
// 0x00887A9C
extern const u32 SLINGSHOT_AIM_MIN_DEGREES = 0;
// 0x00887AA0
extern const u32 SLINGSHOT_AIM_MAX_DEGREES = 45;
// 0x00887AA4
extern const u32 SLINGSHOT_FAN_DEGREES = 7;
// 0x00887AAC
extern const f32 SLINGSHOT_RANGE = 240.0f;
// 0x00887AB0
extern const f32 SLINGSHOT_TARGET_WIDTH = 8.0f;
// 0x00887AB4
extern const f32 SLINGSHOT_SILVER_SPACING = 6.0f;
// 0x00887904
extern const f32 INSECT_ZOOM_ROTATE_X = -130.0f;
// 0x00887908
extern const f32 INSECT_ZOOM_ROTATE_Y = -125.0f;
// 0x0088790C
extern const f32 INSECT_ZOOM_ROTATE_Z = -100.0f;
// 0x008878B8
extern const f32 AXE_HIT_INTERRUPT_FRAME = 16.0f;
// 0x00887C9C
extern const f32 AXE_SPARK_OFFSET_X = 0.0f;
// 0x00887CA0
extern const f32 AXE_SPARK_OFFSET_Y = 16.0f;
// 0x00887CA4
extern const f32 AXE_SPARK_OFFSET_Z = 24.0f;
// 0x00887CA8
extern const s32 AXE_SPARK_ROTATE_X = 0;
// 0x00887CAC
extern const s32 AXE_SPARK_ROTATE_Y = 0;
// 0x00887CB0
extern const s32 AXE_SPARK_ROTATE_Z = 0;
// 0x00887C84
extern const f32 SCOOP_SPARK_OFFSET_X = 0.0f;
// 0x00887C88
extern const f32 SCOOP_SPARK_OFFSET_Y = 5.0f;
// 0x00887C8C
extern const f32 SCOOP_SPARK_OFFSET_Z = 32.0f;
// 0x00887C90
extern const s32 SCOOP_SPARK_ROTATE_X = 0;
// 0x00887C94
extern const s32 SCOOP_SPARK_ROTATE_Y = 0;
// 0x00887C98
extern const s32 SCOOP_SPARK_ROTATE_Z = 0;
// 0x00887A90
extern const u32 PLAYER_CONST_887A90 = 22;
// 0x00887C50
extern const u32 PLAYER_CONST_887C50 = 6;
// 0x00887C54
extern const u32 PLAYER_CONST_887C54 = 30;
// 0x00887CB4
extern const u32 PLAYER_CONST_887CB4 = 12;
// 0x00887CB8
extern const f32 PLAYER_CONST_887CB8 = 4.0f;
// 0x00887AA8
extern const f32 PLAYER_CONST_887AA8 = 0.35f;
// 0x00887AB8
extern const f32 PLAYER_CONST_887AB8 = 28.0f;
// 0x00887ABC
extern const u32 PLAYER_CONST_887ABC = 12;
// 0x00887AC0
extern const f32 PLAYER_CONST_887AC0 = 0.26f;
// 0x00887AC4
extern const u32 PLAYER_CONST_887AC4 = 6;
// 0x00887AC8
extern const u32 PLAYER_CONST_887AC8 = 5;
// 0x00887ACC
extern const u32 PLAYER_CONST_887ACC = 5;
// 0x00887944
extern const u32 PLAYER_CONST_887944 = 86;
// 0x0088791C
extern const u32 PLAYER_CONST_88791C = 2;
// 0x00887920
extern const u32 PLAYER_CONST_887920 = 12;
// 0x008879BC
extern const u32 PLAYER_CONST_8879BC = 10;
// 0x00887C2C
extern const f32 PLAYER_CONST_887C2C = 0.0f;
// 0x00887C34
extern const f32 PLAYER_CONST_887C34 = 13.0f;
// 0x00887C38
extern const f32 PLAYER_CONST_887C38 = 7.0f;
// 0x00887C3C
extern const f32 PLAYER_CONST_887C3C = -20.5f;
// 0x00887C30
extern const f32 PLAYER_CONST_887C30 = 9.0f;
// 0x00887C58
extern const u32 PLAYER_CONST_887C58 = 23;
// 0x00887C5C
extern const u32 PLAYER_CONST_887C5C = 14;
// 0x00887AE0
extern const u32 PLAYER_CONST_887AE0 = 6;
// 0x00887AE4
extern const u32 PLAYER_CONST_887AE4 = 16;
// 0x00887AE8
extern const f32 PLAYER_CONST_887AE8 = -0.4f;
// 0x00887AEC
extern const u32 PLAYER_CONST_887AEC = 14;
// 0x00887AF0
extern const u32 PLAYER_CONST_887AF0 = 29;
// 0x00887AF4
extern const f32 PLAYER_CONST_887AF4 = -0.25f;
// 0x00887AF8
extern const u32 PLAYER_CONST_887AF8 = 13;
// 0x00887AFC
extern const u32 PLAYER_CONST_887AFC = 18;
// 0x00887B00
extern const u32 PLAYER_CONST_887B00 = 16;
// 0x00887B04
extern const f32 PLAYER_CONST_887B04 = -0.55f;
// 0x00887B08
extern const u32 PLAYER_CONST_887B08 = 24;
// 0x00887B0C
extern const u32 PLAYER_CONST_887B0C = 14;
// 0x00887B10
extern const f32 PLAYER_CONST_887B10 = -0.6f;
// 0x00887B14
extern const f32 PLAYER_CONST_887B14 = 0.0f;
// 0x00887B18
extern const f32 PLAYER_CONST_887B18 = 76.0f;
// 0x00887B1C
extern const f32 PLAYER_CONST_887B1C = 8.0f;
// 0x00887B20
extern const f32 PLAYER_CONST_887B20 = 20.0f;
// 0x00887B24
extern const f32 PLAYER_CONST_887B24 = 6.0f;
// 0x00887B28
extern const f32 PLAYER_CONST_887B28 = 20.0f;
// 0x00887B2C
extern const f32 PLAYER_CONST_887B2C = 59.0f;
// 0x00887B30
extern const f32 PLAYER_CONST_887B30 = 42.5f;
// 0x00887B34
extern const f32 PLAYER_CONST_887B34 = 16.0f;
// 0x00887B38
extern const f32 PLAYER_CONST_887B38 = -28.0f;
// 0x00887B3C
extern const f32 PLAYER_CONST_887B3C = 16.0f;
// 0x00887B40
extern const f32 PLAYER_CONST_887B40 = -28.0f;
// 0x00887B44
extern const f32 PLAYER_CONST_887B44 = 26.0f;
// 0x008439F8
const AcPlayer::StartActionBit AcPlayer::s_StartActionBits[4] = {
    {AcPlayer::Stamp::INPUT_DPAD_UP, 0},
    {AcPlayer::Stamp::INPUT_DPAD_DOWN, 1},
    {AcPlayer::Stamp::INPUT_DPAD_RIGHT, 2},
    {AcPlayer::Stamp::INPUT_DPAD_LEFT, 3},
};
// 0x00887D04
extern const u32 PLAYER_CONST_887D04 = 70;
// 0x00887960
extern const u32 PLAYER_CONST_887960 = 6;
// 0x008878A4
extern const u32 PLAYER_CONST_8878A4 = 20;
// 0x008878A8
extern const u16 PLAYER_CONST_8878A8 = 0x0D00;
// 0x008878A0
extern const f32 PLAYER_CONST_8878A0 = 0.31f;
// 0x00846004
extern const s32 PLAYER_CONST_846004 = 20;

// 0x008439E4
extern const f32 PLAYER_CONST_8439E4 = 16.0f;
// 0x008439E8
extern const f32 PLAYER_CONST_8439E8 = 15.0f;
// 0x008439EC
const u8 AcPlayer::s_IsLoweredForMoveTest[5] = {1, 0, 1, 0, 1};
// 0x008439F2
const u16 AcPlayer::s_TumbleCheckAngles[3] = {0xE000, 0x0000, 0x2000};
// 0x00843BF4
const u16 AcPlayer::s_SitdownAnimIds[3] = {
    HumanAnimName::CHAIR_SITDOWN_F_1,
    HumanAnimName::CHAIR_SITDOWN_L_1,
    HumanAnimName::CHAIR_SITDOWN_R_1,
};
// 0x00843BFA
const u16 AcPlayer::s_StandupAnimIds[3] = {
    HumanAnimName::CHAIR_STANDUP_F_1,
    HumanAnimName::CHAIR_STANDUP_L_1,
    HumanAnimName::CHAIR_STANDUP_R_1,
};

// 0x00887890
extern const f32 PLAYER_CONST_887890 = 0.32f;
// 0x00887888
extern const f32 PLAYER_CONST_887888 = 1.05f;
// 0x0088788C
extern const f32 PLAYER_CONST_88788C = 0.01f;
// 0x00887894
extern const f32 PLAYER_CONST_887894 = 0.4f;
// 0x008878F4
extern const f32 PLAYER_CONST_8878F4 = 0.25f;
// 0x00887910
extern const f32 PLAYER_CONST_887910 = 0.4f;
// 0x00887D34
extern const f32 PLAYER_CONST_887D34 = 1.0f;
// 0x00887914
extern const f32 PLAYER_CONST_887914 = 27.0f;
// 0x00887918
extern const u32 PLAYER_CONST_887918 = 5;
// 0x00887C60
extern const s32 PLAYER_CONST_887C60 = 3500;
// 0x00887C64
extern const s32 PLAYER_CONST_887C64 = 120;
// 0x00887C68
extern const s32 PLAYER_CONST_887C68 = 777;
// 0x00887C6C
extern const f32 PLAYER_CONST_887C6C = 0.85f;
// 0x00887C70
extern const f32 PLAYER_CONST_887C70 = 0.04f;
// 0x00887C74
extern const u32 PLAYER_CONST_887C74 = 0;
// 0x00887C78
extern const u32 PLAYER_CONST_887C78 = 12;
// 0x00887C7C
extern const f32 PLAYER_CONST_887C7C = 0.45f;
// 0x00887C80
extern const f32 PLAYER_CONST_887C80 = 0.01f;
// 0x00887CE8
extern const u32 PLAYER_CONST_887CE8 = 5;
// 0x00887CEC
extern const u32 PLAYER_CONST_887CEC = 30;
// 0x00887CF0
extern const u32 PLAYER_CONST_887CF0 = 10;
// 0x00887CF4
extern const u32 PLAYER_CONST_887CF4 = 30;
// 0x00887CF8
extern const u32 PLAYER_CONST_887CF8 = 10;
// 0x00887B50
extern const f32 PLAYER_CONST_887B50 = 10.0f;
// 0x00887B54
extern const f32 PLAYER_CONST_887B54 = 0.0f;
// 0x00887B58
extern const f32 PLAYER_CONST_887B58 = 0.0f;
// 0x00887B5C
extern const f32 PLAYER_CONST_887B5C = 6.0f;
// 0x00887B60
extern const u32 PLAYER_CONST_887B60 = 90;
// 0x008878AC
extern const f32 PLAYER_CONST_8878AC = 1.8f;
// 0x00887D08
extern const u32 PLAYER_CONST_887D08 = 15;

// 0x00887D0C
extern const u32 PLAYER_CONST_887D0C = 42;
// 0x00887CD0
extern const u32 PLAYER_CONST_887CD0 = 15;
// 0x00887CCC
extern const u32 PLAYER_CONST_887CCC = 10;
// 0x008879C4
extern const f32 PLAYER_CONST_8879C4 = -4.0f;
// 0x00887C44
extern const u32 PLAYER_CONST_887C44 = 0;
// 0x00887C40
extern const u32 PLAYER_CONST_887C40 = 32;
// 0x00887D10
extern const f32 PLAYER_CONST_887D10 = 256.0f;
// 0x00887CD8
extern const u32 PLAYER_CONST_887CD8 = 18;
// 0x00887CD4
extern const u32 PLAYER_CONST_887CD4 = 10;
// 0x00887CC8
extern const u32 PLAYER_CONST_887CC8 = 18;
// 0x00887CC4
extern const u32 PLAYER_CONST_887CC4 = 10;
// 0x00887CDC
extern const u32 PLAYER_CONST_887CDC = 0;
// 0x00887CE0
extern const u32 PLAYER_CONST_887CE0 = 30;
// 0x00887CC0
extern const u32 PLAYER_CONST_887CC0 = 15;
// 0x00887CBC
extern const u32 PLAYER_CONST_887CBC = 0;
// 0x00887D14
extern const f32 PLAYER_CONST_887D14 = 336.0f;

// 0x00887D18
extern const u32 PLAYER_CONST_887D18 = 4;
// 0x00887D1C
extern const u32 PLAYER_CONST_887D1C = 3;
// 0x00887868
extern const f32 PLAYER_CONST_887868 = 32.0f;
// 0x0088786C
extern const f32 PLAYER_CONST_88786C = 80.0f;
// 0x00887A2C
extern const f32 PLAYER_CONST_887A2C = -4.0f;
// 0x00887A30
extern const f32 PLAYER_CONST_887A30 = 0.0f;
// 0x00887A34
extern const f32 PLAYER_CONST_887A34 = -2.0f;
// 0x00887A38
extern const f32 PLAYER_CONST_887A38 = 6.0f;
// 0x00887A3C
extern const f32 PLAYER_CONST_887A3C = 13.0f;
// 0x00887980
extern const f32 PLAYER_CONST_887980 = 0.4f;
// 0x00887984
extern const f32 PLAYER_CONST_887984 = 1.0f;
// 0x00887988
extern const f32 PLAYER_CONST_887988 = 1.6f;
// 0x0088798C
extern const f32 PLAYER_CONST_88798C = 1.6f;
// 0x00887990
extern const u32 PLAYER_CONST_887990 = 2;
// 0x00887994
extern const u32 PLAYER_CONST_887994 = 4;
// 0x00887998
extern const u32 PLAYER_CONST_887998 = 4;
// 0x0088799C
extern const u32 PLAYER_CONST_88799C = 8;
// 0x008879A0
extern const u32 PLAYER_CONST_8879A0 = 29;
// 0x008879A4
extern const u32 PLAYER_CONST_8879A4 = 18;
// 0x008879A8
extern const f32 PLAYER_CONST_8879A8 = 0.24f;
// 0x00887A58
extern const u32 PLAYER_CONST_887A58 = 210;
// 0x00887A5C
extern const s32 PLAYER_CONST_887A5C = 5;
// 0x00887A60
extern const s32 PLAYER_CONST_887A60 = 50;
// 0x00887A64
extern const u32 PLAYER_CONST_887A64 = 90;

// (owner unknown, see player_Extern.h)
// 0x0095457C
MicState g_MicState;

// (the globals of another file of the player that its static initializer computes from the size of a unit; names
// are ours)
// 0x00954F8C
f32 g_ExitWalkDistanceAutoCamp = FdInfo::UNIT_WORLD_SIZE_XF * 4.0f;
// 0x00954F90
f32 g_LeaveWaterSplashDistance = FdInfo::UNIT_WORLD_SIZE_ZF * 2.0f;
// 0x00954F94
f32 g_Unknown954F94 = static_cast<u16>(FdInfo::UNIT_WORLD_SIZE_XF * 0.2f);
// (the static initializer of these globals)
// 0x0078BE5C (static initializer)
