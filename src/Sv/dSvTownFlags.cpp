#include "Sv/dSvTownFlags.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"
#include "Npc/dNpcFeeling.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvTown.h"

// The town flags (all names are ours). The value IDs (SvTownFlagId) follow the fields in their order.

namespace {
// (inline in the original) a counter plus a value: above the maximum it becomes the maximum for a positive value,
// else 0 (the sum is compared unsigned, so a negative result also counts as above it)
DECOMP_ALWAYS_INLINE u32 AddClamped(u32 counter, s32 value, u32 max)
{
    u32 sum = counter + value;
    if (sum > max) {
        sum = value > 0 ? max : 0;
    }
    return sum;
}
} // namespace

// 0x006F485C (name is ours)
void SvTownFlags::Init()
{
    for (s32 i = 0; i < TOWN_FLAG_NUM; i++) {
        switch (i) {
        case TOWN_FLAG_UNK_0x0_0:
            unk_0x0_0 = 0;
            break;
        case TOWN_FLAG_EARLY_BIRD_ORDINANCE:
            earlyBirdOrdinance = 0;
            break;
        case TOWN_FLAG_NIGHT_OWL_ORDINANCE:
            nightOwlOrdinance = 0;
            break;
        case TOWN_FLAG_BELL_BOOM_ORDINANCE:
            bellBoomOrdinance = 0;
            break;
        case TOWN_FLAG_BEAUTIFUL_ORDINANCE:
            beautifulOrdinance = 0;
            break;
        case TOWN_FLAG_UNK_0x0_5:
            unk_0x0_5 = 0;
            break;
        case TOWN_FLAG_UNK_0x1_0:
            unk_0x1_0 = 0;
            break;
        case TOWN_FLAG_UNK_0x1_1:
            unk_0x1_1 = 0;
            break;
        case TOWN_FLAG_UNK_0x1_2:
            unk_0x1_2 = 0;
            break;
        case TOWN_FLAG_UNK_0x1_3:
            unk_0x1_3 = 0;
            break;
        case TOWN_FLAG_UNK_0x1_4:
            unk_0x1_4 = 0;
            break;
        case TOWN_FLAG_UNK_0x1_5:
            unk_0x1_5 = 0;
            break;
        case TOWN_FLAG_UNK_0x1_6:
            unk_0x1_6 = 0;
            break;
        case TOWN_FLAG_UNK_0x1_7:
            unk_0x1_7 = 0;
            break;
        case TOWN_FLAG_UNK_0x2_4:
            unk_0x2_4 = 0;
            break;
        case TOWN_FLAG_UNK_0x2_5:
            unk_0x2_5 = 0;
            break;
        case TOWN_FLAG_UNK_0x2_6:
            unk_0x2_6 = 0;
            break;
        case TOWN_FLAG_UNK_0x2_7:
            unk_0x2_7 = 0;
            break;
        case TOWN_FLAG_UNK_0x3_0:
            unk_0x3_0 = 0;
            break;
        case TOWN_FLAG_UNK_0x3_1:
            unk_0x3_1 = 0;
            break;
        case TOWN_FLAG_UNK_0x3_2:
            unk_0x3_2 = 0;
            break;
        case TOWN_FLAG_UNK_0x3_3:
            unk_0x3_3 = 0;
            break;
        case TOWN_FLAG_UNK_0x3_4:
            unk_0x3_4 = 0;
            break;
        case TOWN_FLAG_UNK_0x3_5:
            unk_0x3_5 = 0;
            break;
        case TOWN_FLAG_UNK_0x3_6:
            unk_0x3_6 = 0;
            break;
        case TOWN_FLAG_UNK_0x3_7:
            unk_0x3_7 = 0;
            break;
        case TOWN_FLAG_UNK_0x4_0:
            unk_0x4_0 = 0;
            break;
        case TOWN_FLAG_UNK_0x4_1:
            unk_0x4_1 = 0;
            break;
        case TOWN_FLAG_UNK_0x4_2:
            unk_0x4_2 = 0;
            break;
        case TOWN_FLAG_UNK_0x4_3:
            unk_0x4_3 = 0;
            break;
        case TOWN_FLAG_NEXT_ORDINANCE:
            nextOrdinance = ORDINANCE_NONE;
            break;
        case TOWN_FLAG_UNK_0x4_7:
            unk_0x4_7 = 0;
            break;
        case TOWN_FLAG_UNK_0x5_3:
            unk_0x5_3 = 0;
            break;
        case TOWN_FLAG_UNK_0x6_1:
            unk_0x6_1 = 0;
            break;
        case TOWN_FLAG_UNK_0x6_2:
            unk_0x6_2 = 0;
            break;
        case TOWN_FLAG_UNK_0x6_3:
            unk_0x6_3 = 0;
            break;
        case TOWN_FLAG_QR_MACHINE_UNLOCKED:
            qrMachineUnlocked = 0;
            break;
        case TOWN_FLAG_UNK_0x7_0:
            unk_0x7_0 = 0;
            break;
        case TOWN_FLAG_UNK_0x7_1:
            unk_0x7_1 = 0;
            break;
        case TOWN_FLAG_UNK_0x7_2:
            unk_0x7_2 = 0;
            break;
        case TOWN_FLAG_VISIT_COUNT:
            visitCount = 0;
            break;
        case TOWN_FLAG_UNK_0x8_5:
            unk_0x8_5 = 0;
            break;
        case TOWN_FLAG_UNK_0x8_6:
            unk_0x8_6 = 0;
            break;
        case TOWN_FLAG_UNK_0x8_7:
            unk_0x8_7 = 0;
            break;
        case TOWN_FLAG_UNK_0x9_0:
            unk_0x9_0 = 7;
            break;
        case TOWN_FLAG_UNK_0x9_3:
            unk_0x9_3 = 0;
            break;
        case TOWN_FLAG_UNK_0x9_4:
            unk_0x9_4 = 0;
            break;
        case TOWN_FLAG_UNK_0xA_6:
            unk_0xA_6 = 0;
            break;
        case TOWN_FLAG_OPEN_PUBLIC_WORK_PROJECT:
            openPublicWorkProject = 0;
            break;
        case TOWN_FLAG_UNK_0xB_0:
            unk_0xB_0 = 0;
            break;
        case TOWN_FLAG_UNK_0xB_1:
            unk_0xB_1 = 0;
            break;
        case TOWN_FLAG_UNK_0xB_4:
            unk_0xB_4 = 0;
            break;
        case TOWN_FLAG_UNK_0xB_5:
            unk_0xB_5 = 0;
            break;
        case TOWN_FLAG_UNK_0xB_6:
            unk_0xB_6 = 0;
            break;
        case TOWN_FLAG_UNK_0xB_7:
            unk_0xB_7 = 0;
            break;
        case TOWN_FLAG_UNK_0xC_0:
            unk_0xC_0 = 0;
            break;
        case TOWN_FLAG_UNK_0xC_1:
            unk_0xC_1 = 0;
            break;
        case TOWN_FLAG_UNK_0xC_7:
            unk_0xC_7 = 0;
            break;
        case TOWN_FLAG_HHS_STAND_UNLOCKED:
            hhsStandUnlocked = 0;
            break;
        case TOWN_FLAG_UNK_0xD_1:
            unk_0xD_1 = 0;
            break;
        case TOWN_FLAG_UNK_0xD_2:
            unk_0xD_2 = 0;
            break;
        case TOWN_FLAG_UNK_0xD_3:
            unk_0xD_3 = 0;
            break;
        case TOWN_FLAG_UNK_0xD_4:
            unk_0xD_4 = 0;
            break;
        case TOWN_FLAG_UNK_0xD_5:
            unk_0xD_5 = 0;
            break;
        case TOWN_FLAG_UNK_0xD_6:
            unk_0xD_6 = 0;
            break;
        case TOWN_FLAG_UNK_0xD_7:
            unk_0xD_7 = 0;
            break;
        case TOWN_FLAG_UNK_0xE_0:
            unk_0xE_0 = 0;
            break;
        case TOWN_FLAG_UNK_0xE_1:
            unk_0xE_1 = 0;
            break;
        case TOWN_FLAG_UNK_0xE_2:
            unk_0xE_2 = 0;
            break;
        case TOWN_FLAG_UNK_0xE_3:
            unk_0xE_3 = 0;
            break;
        case TOWN_FLAG_UNK_0xE_4:
            unk_0xE_4 = 0;
            break;
        case TOWN_FLAG_UNK_0xE_5:
            unk_0xE_5 = 0;
            break;
        case TOWN_FLAG_UNK_0xE_6:
            unk_0xE_6 = 0;
            break;
        case TOWN_FLAG_UNK_0xE_7:
            unk_0xE_7 = 0;
            break;
        case TOWN_FLAG_UNK_0xF_0:
            unk_0xF_0 = 0;
            break;
        case TOWN_FLAG_UNK_0xF_1:
            unk_0xF_1 = 0;
            break;
        case TOWN_FLAG_UNK_0xF_2:
            unk_0xF_2 = 0;
            break;
        case TOWN_FLAG_UNK_0xF_3:
            unk_0xF_3 = 0;
            break;
        case TOWN_FLAG_UNK_0xF_4:
            unk_0xF_4 = 0;
            break;
        case TOWN_FLAG_UNK_0xF_5:
            unk_0xF_5 = 0;
            break;
        case TOWN_FLAG_UNK_0xF_6:
            unk_0xF_6 = 0;
            break;
        case TOWN_FLAG_UNK_0xF_7:
            unk_0xF_7 = 0;
            break;
        case TOWN_FLAG_UNK_0x10_0:
            unk_0x10_0 = 0;
            break;
        case TOWN_FLAG_UNK_0x10_1:
            unk_0x10_1 = 0;
            break;
        case TOWN_FLAG_UNK_0x10_2:
            unk_0x10_2 = 0;
            break;
        }
    }
}

// 0x006F4E7C (name is ours)
bool SvTownFlags::AddValue(u32 index, s32 value)
{
    switch (index) {
    case TOWN_FLAG_UNK_0x0_5:
        unk_0x0_5 = AddClamped(unk_0x0_5, value, 4);
        break;
    case TOWN_FLAG_UNK_0x1_7:
        unk_0x1_7 = AddClamped(unk_0x1_7, value, 20);
        break;
    case TOWN_FLAG_NEXT_ORDINANCE:
        nextOrdinance = AddClamped(nextOrdinance, value, 4);
        break;
    case TOWN_FLAG_UNK_0x4_7:
        unk_0x4_7 = AddClamped(unk_0x4_7, value, 15);
        break;
    case TOWN_FLAG_UNK_0x5_3:
        unk_0x5_3 = AddClamped(unk_0x5_3, value, 63);
        break;
    case TOWN_FLAG_UNK_0x6_3:
        unk_0x6_3 = AddClamped(unk_0x6_3, value, 10);
        break;
    case TOWN_FLAG_VISIT_COUNT:
        visitCount = AddClamped(visitCount, value, 1000);
        break;
    case TOWN_FLAG_UNK_0x9_0:
        unk_0x9_0 = AddClamped(unk_0x9_0, value, 7);
        break;
    case TOWN_FLAG_UNK_0x9_4:
        unk_0x9_4 = AddClamped(unk_0x9_4, value, 1000);
        break;
    case TOWN_FLAG_UNK_0xB_1:
        unk_0xB_1 = AddClamped(unk_0xB_1, value, 7);
        break;
    case TOWN_FLAG_UNK_0xC_1:
        unk_0xC_1 = AddClamped(unk_0xC_1, value, 50);
        break;
    default:
        return false;
    }
    return true;
}

// 0x006F51C4 (name is ours)
bool SvTownFlags::SetValue(u32 index, u32 value)
{
    switch (index) {
    case TOWN_FLAG_UNK_0x0_0:
        unk_0x0_0 = value != 0;
        break;
    case TOWN_FLAG_EARLY_BIRD_ORDINANCE:
        earlyBirdOrdinance = value != 0;
        break;
    case TOWN_FLAG_NIGHT_OWL_ORDINANCE:
        nightOwlOrdinance = value != 0;
        break;
    case TOWN_FLAG_BELL_BOOM_ORDINANCE:
        bellBoomOrdinance = value != 0;
        break;
    case TOWN_FLAG_BEAUTIFUL_ORDINANCE:
        beautifulOrdinance = value != 0;
        break;
    case TOWN_FLAG_UNK_0x0_5:
        unk_0x0_5 = value;
        break;
    case TOWN_FLAG_UNK_0x1_0:
        unk_0x1_0 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x1_1:
        unk_0x1_1 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x1_2:
        unk_0x1_2 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x1_3:
        unk_0x1_3 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x1_4:
        unk_0x1_4 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x1_5:
        unk_0x1_5 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x1_6:
        unk_0x1_6 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x1_7:
        unk_0x1_7 = value;
        break;
    case TOWN_FLAG_UNK_0x2_4:
        unk_0x2_4 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x2_5:
        unk_0x2_5 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x2_6:
        unk_0x2_6 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x2_7:
        unk_0x2_7 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x3_0:
        unk_0x3_0 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x3_1:
        unk_0x3_1 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x3_2:
        unk_0x3_2 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x3_3:
        unk_0x3_3 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x3_4:
        unk_0x3_4 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x3_5:
        unk_0x3_5 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x3_6:
        unk_0x3_6 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x3_7:
        unk_0x3_7 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x4_0:
        unk_0x4_0 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x4_1:
        unk_0x4_1 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x4_2:
        unk_0x4_2 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x4_3:
        unk_0x4_3 = value != 0;
        break;
    case TOWN_FLAG_NEXT_ORDINANCE:
        nextOrdinance = value;
        break;
    case TOWN_FLAG_UNK_0x4_7:
        unk_0x4_7 = value;
        break;
    case TOWN_FLAG_UNK_0x5_3:
        unk_0x5_3 = value;
        break;
    case TOWN_FLAG_UNK_0x6_1:
        unk_0x6_1 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x6_2:
        unk_0x6_2 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x6_3:
        unk_0x6_3 = value;
        break;
    case TOWN_FLAG_QR_MACHINE_UNLOCKED:
        qrMachineUnlocked = value != 0;
        break;
    case TOWN_FLAG_UNK_0x7_0:
        unk_0x7_0 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x7_1:
        unk_0x7_1 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x7_2:
        unk_0x7_2 = value != 0;
        break;
    case TOWN_FLAG_VISIT_COUNT:
        visitCount = value;
        break;
    case TOWN_FLAG_UNK_0x8_5:
        unk_0x8_5 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x8_6:
        unk_0x8_6 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x8_7:
        unk_0x8_7 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x9_0:
        unk_0x9_0 = value;
        break;
    case TOWN_FLAG_UNK_0x9_3:
        unk_0x9_3 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x9_4:
        unk_0x9_4 = value;
        break;
    case TOWN_FLAG_UNK_0xA_6:
        unk_0xA_6 = value != 0;
        break;
    case TOWN_FLAG_OPEN_PUBLIC_WORK_PROJECT:
        openPublicWorkProject = value != 0;
        break;
    case TOWN_FLAG_UNK_0xB_0:
        unk_0xB_0 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xB_1:
        unk_0xB_1 = value;
        break;
    case TOWN_FLAG_UNK_0xB_4:
        unk_0xB_4 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xB_5:
        unk_0xB_5 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xB_6:
        unk_0xB_6 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xB_7:
        unk_0xB_7 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xC_0:
        unk_0xC_0 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xC_1:
        unk_0xC_1 = value;
        break;
    case TOWN_FLAG_UNK_0xC_7:
        unk_0xC_7 = value != 0;
        break;
    case TOWN_FLAG_HHS_STAND_UNLOCKED:
        hhsStandUnlocked = value != 0;
        break;
    case TOWN_FLAG_UNK_0xD_1:
        unk_0xD_1 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xD_2:
        unk_0xD_2 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xD_3:
        unk_0xD_3 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xD_4:
        unk_0xD_4 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xD_5:
        unk_0xD_5 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xD_6:
        unk_0xD_6 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xD_7:
        unk_0xD_7 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xE_0:
        unk_0xE_0 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xE_1:
        unk_0xE_1 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xE_2:
        unk_0xE_2 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xE_3:
        unk_0xE_3 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xE_4:
        unk_0xE_4 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xE_5:
        unk_0xE_5 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xE_6:
        unk_0xE_6 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xE_7:
        unk_0xE_7 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xF_0:
        unk_0xF_0 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xF_1:
        unk_0xF_1 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xF_2:
        unk_0xF_2 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xF_3:
        unk_0xF_3 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xF_4:
        unk_0xF_4 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xF_5:
        unk_0xF_5 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xF_6:
        unk_0xF_6 = value != 0;
        break;
    case TOWN_FLAG_UNK_0xF_7:
        unk_0xF_7 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x10_0:
        unk_0x10_0 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x10_1:
        unk_0x10_1 = value != 0;
        break;
    case TOWN_FLAG_UNK_0x10_2:
        unk_0x10_2 = value != 0;
        break;
    default:
        return false;
    }
    return true;
}

// 0x006F431C (name is ours)
void SvTownFlags::SetUnk_0xB_6(u32 value)
{
    unk_0xB_6 = value != 0;
}

// 0x006F4334 (name is ours)
void SvTownFlags::SetUnk_0x1_2(u32 value)
{
    unk_0x1_2 = value != 0;
}

// 0x006F434C (name is ours)
void SvTownFlags::SetUnk_0xD_6(u32 value)
{
    unk_0xD_6 = value != 0;
}

// 0x006F4364 (name is ours)
void SvTownFlags::SetUnk_0xD_3(u32 value)
{
    unk_0xD_3 = value != 0;
}

// 0x006F437C (name is ours)
void SvTownFlags::SetUnk_0xD_4(u32 value)
{
    unk_0xD_4 = value != 0;
}

// 0x006F4394 (name is ours)
void SvTownFlags::SetUnk_0x9_3(u32 value)
{
    unk_0x9_3 = value != 0;
}

// 0x006F43AC (name is ours)
void SvTownFlags::SetHhsStandUnlocked(u32 value)
{
    hhsStandUnlocked = value != 0;
}

// 0x006F43C4 (name is ours)
void SvTownFlags::SetUnk_0xD_2(u32 value)
{
    unk_0xD_2 = value != 0;
}

// 0x006F43DC (name is ours)
void SvTownFlags::SetUnk_0xC_1(u32 value)
{
    unk_0xC_1 = value;
}

// 0x006F43F4 (name is ours)
void SvTownFlags::SetUnk_0xE_2(u32 value)
{
    unk_0xE_2 = value != 0;
}

// 0x006F440C (name is ours)
void SvTownFlags::SetUnk_0x1_1(u32 value)
{
    unk_0x1_1 = value != 0;
}

// 0x006F4424 (name is ours)
void SvTownFlags::SetUnk_0x8_7(u32 value)
{
    unk_0x8_7 = value != 0;
}

// 0x006F443C (name is ours)
void SvTownFlags::SetUnk_0xA_6(u32 value)
{
    unk_0xA_6 = value != 0;
}

// 0x006F4454 (name is ours)
void SvTownFlags::SetUnk_0xE_6(u32 value)
{
    unk_0xE_6 = value != 0;
}

// 0x006F446C (name is ours)
void SvTownFlags::SetUnk_0xC_0(u32 value)
{
    unk_0xC_0 = value != 0;
}

// 0x006F4484 (name is ours)
void SvTownFlags::SetUnk_0xF_2(u32 value)
{
    unk_0xF_2 = value != 0;
}

// 0x006F449C (name is ours)
void SvTownFlags::SetUnk_0xF_4(u32 value)
{
    unk_0xF_4 = value != 0;
}

// 0x006F44B4 (name is ours)
void SvTownFlags::SetUnk_0xF_0(u32 value)
{
    unk_0xF_0 = value != 0;
}

// 0x006F44CC (name is ours)
void SvTownFlags::SetUnk_0xB_5(u32 value)
{
    unk_0xB_5 = value != 0;
}

// 0x006F44E4 (name is ours)
void SvTownFlags::SetUnk_0x8_6(u32 value)
{
    unk_0x8_6 = value != 0;
}

// 0x006F44FC (name is ours)
void SvTownFlags::SetUnk_0xF_6(u32 value)
{
    unk_0xF_6 = value != 0;
}

// 0x006F4514 (name is ours)
void SvTownFlags::SetUnk_0xE_4(u32 value)
{
    unk_0xE_4 = value != 0;
}

// 0x006F452C (name is ours)
void SvTownFlags::SetUnk_0x4_1(u32 value)
{
    unk_0x4_1 = value != 0;
}

// 0x006F4544 (name is ours)
void SvTownFlags::SetUnk_0x4_2(u32 value)
{
    unk_0x4_2 = value != 0;
}

// 0x006F455C (name is ours)
void SvTownFlags::SetUnk_0x3_2(u32 value)
{
    unk_0x3_2 = value != 0;
}

// 0x006F4574 (name is ours)
void SvTownFlags::SetOpenPublicWorkProject(u32 value)
{
    openPublicWorkProject = value != 0;
}

// 0x006F458C (name is ours)
void SvTownFlags::SetUnk_0xF_3(u32 value)
{
    unk_0xF_3 = value != 0;
}

// 0x006F45A4 (name is ours)
void SvTownFlags::SetUnk_0x10_2(u32 value)
{
    unk_0x10_2 = value != 0;
}

// 0x006F45BC (name is ours)
void SvTownFlags::SetUnk_0xF_5(u32 value)
{
    unk_0xF_5 = value != 0;
}

// 0x006F45D4 (name is ours)
void SvTownFlags::SetUnk_0xE_5(u32 value)
{
    unk_0xE_5 = value != 0;
}

// 0x006F45EC (name is ours)
void SvTownFlags::SetUnk_0xD_5(u32 value)
{
    unk_0xD_5 = value != 0;
}

// 0x006F4604 (name is ours)
void SvTownFlags::SetUnk_0x9_4(u32 value)
{
    unk_0x9_4 = value;
}

// 0x006F462C (name is ours)
void SvTownFlags::SetUnk_0xD_1(u32 value)
{
    unk_0xD_1 = value != 0;
}

// 0x006F4644 (name is ours)
void SvTownFlags::AddUnk_0xB_1(s32 value)
{
    unk_0xB_1 = AddClamped(unk_0xB_1, value, 7);
}

// 0x006F4678 (name is ours)
void SvTownFlags::SetUnk_0xE_7(u32 value)
{
    unk_0xE_7 = value != 0;
}

// 0x006F4690 (name is ours)
void SvTownFlags::SetUnk_0xE_1(u32 value)
{
    unk_0xE_1 = value != 0;
}

// 0x006F46A8 (name is ours)
void SvTownFlags::SetUnk_0xC_7(u32 value)
{
    unk_0xC_7 = value != 0;
}

// 0x006F46C0 (name is ours)
void SvTownFlags::SetUnk_0x2_4(u32 value)
{
    unk_0x2_4 = value != 0;
}

// 0x006F46D8 (name is ours)
void SvTownFlags::SetUnk_0xB_1(u32 value)
{
    unk_0xB_1 = value;
}

// 0x006F46F0 (name is ours)
void SvTownFlags::AddUnk_0x9_0(s32 value)
{
    unk_0x9_0 = AddClamped(unk_0x9_0, value, 7);
}

// 0x006F4724 (name is ours)
void SvTownFlags::SetUnk_0x1_4(u32 value)
{
    unk_0x1_4 = value != 0;
}

// 0x006F473C (name is ours)
void SvTownFlags::SetUnk_0x9_0(u32 value)
{
    unk_0x9_0 = value;
}

// 0x006F4754 (name is ours)
void SvTownFlags::SetUnk_0xB_7(u32 value)
{
    unk_0xB_7 = value != 0;
}

// 0x006F476C (name is ours)
void SvTownFlags::SetUnk_0xF_1(u32 value)
{
    unk_0xF_1 = value != 0;
}

// 0x006F4784 (name is ours)
void SvTownFlags::AddUnk_0x4_7(s32 value)
{
    unk_0x4_7 = AddClamped(unk_0x4_7, value, 15);
}

// 0x006F47D4 (name is ours)
void SvTownFlags::SetUnk_0x10_0(u32 value)
{
    unk_0x10_0 = value != 0;
}

// 0x006F47EC (name is ours)
void SvTownFlags::SetUnk_0xE_3(u32 value)
{
    unk_0xE_3 = value != 0;
}

// 0x006F4804 (name is ours)
void SvTownFlags::SetUnk_0x3_1(u32 value)
{
    unk_0x3_1 = value != 0;
}

// 0x006F481C (name is ours)
void SvTownFlags::SetUnk_0x4_7(u32 value)
{
    unk_0x4_7 = value;
}

// 0x006F4844 (name is ours)
void SvTownFlags::SetUnk_0x10_1(u32 value)
{
    unk_0x10_1 = value != 0;
}

// 0x001EDADC (name is ours)
void SvTownFlags::UnlockQrMachine()
{
    SvTownFlags& flags = GetGardenData()->townData.townFlags;
    if (flags.qrMachineUnlocked) {
        return;
    }
    for (u32 i = 0; i < 4; i++) {
        const SvPlayer* player = SvGetPlayer(static_cast<PlayerSaveNumber>(i));
        if (player != NULL && player->playerFlags.befriendSable == 10) {
            flags.qrMachineUnlocked = 1;
            return;
        }
    }
}

// 0x002FAF70 (name is ours)
void SvTownFlags::SetUnk_0xF_7(u32 value)
{
    unk_0xF_7 = value != 0;
}

// 0x002FB98C (name is ours)
void SvTownFlags::SetEarlyBirdOrdinance(u32 value)
{
    earlyBirdOrdinance = value != 0;
}

// 0x002FB9A4 (name is ours)
void SvTownFlags::SetNightOwlOrdinance(u32 value)
{
    nightOwlOrdinance = value != 0;
}

// 0x002FB9BC (name is ours)
void SvTownFlags::SetBellBoomOrdinance(u32 value)
{
    bellBoomOrdinance = value != 0;
}

// 0x002FB9D4 (name is ours)
void SvTownFlags::SetBeautifulOrdinance(u32 value)
{
    beautifulOrdinance = value != 0;
}

// 0x002FBF54 (name is ours)
void SvTownFlags::SetUnk_0xB_0(u32 value)
{
    unk_0xB_0 = value != 0;
}

// 0x002FBF98 (name is ours)
void SvTownFlags::SetUnk_0xB_4(u32 value)
{
    unk_0xB_4 = value != 0;
}

// 0x002FC01C (name is ours)
void SvTownFlags::SetUnk_0xD_7(u32 value)
{
    unk_0xD_7 = value != 0;
}

// 0x002FC034 (name is ours)
void SvTownFlags::SetUnk_0xE_0(u32 value)
{
    unk_0xE_0 = value != 0;
}
