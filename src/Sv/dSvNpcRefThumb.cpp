// A reference to a villager (SvNpcRef, Sv/dSvNpcRef.h; names are ours). The Thumb part (built with -mthumb -mfloat-
// abi=softfp, see CMakeLists.txt).
asm(".eabi_attribute Tag_ABI_VFP_args, 3");

#include "Sc/dScStageExtern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvNpcDay.h"
#include "Sv/dSvNpcMove.h"
#include "Sv/dSvNpcRef.h"
#include "stage/stage_Api.h"

namespace {
// the villagers of the town
const u32 VILLAGER_NUM = 10;

// the room of a villager: 16 x 16 spots in two layers
const s32 ROOM_SIZE = 16;

const u32 ROOM_LAYER_NUM = 2;
} // namespace

// 0x00319650
void SvNpcRef::Func319650(bool isOn) const
{
    const u32 villager = FindVillagerIndex(this, GetGardenPlus()->data.npcData.villagers.npcs, VILLAGER_NUM);
    if (villager >= VILLAGER_NUM) {
        return;
    }
    u32* bits = &g_NpcDayState.unk_0x8;
    const u32 bit = 1 << villager;
    if (((*bits & bit) != 0) == isOn) {
        return;
    }
    for (s32 z = 0; z < ROOM_SIZE; z++) {
        for (s32 x = 0; x < ROOM_SIZE; x++) {
            for (u32 layer = 0; layer < ROOM_LAYER_NUM; layer++) {
                Func319770(x, z, layer, true, stage::GetCurrent());
            }
        }
    }
    if (isOn) {
        *bits |= bit;
    } else {
        *bits &= ~bit;
    }
    g_UnknownAD655C[villager] = 0;
}
