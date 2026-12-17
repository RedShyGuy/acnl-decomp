#pragma once

#include "decomp.h"
#include "stage/stage_Api.h"

class SvFgName;

// The items of the field that are changed or removed, and their effects (names are ours).

// the item at the unit x, z of layer on stage becomes item (NAME_CURRENT: the current stage); outdoors a watered flower
// keeps being watered, other items lose the flag (bit 14 of the item)
void ReplaceFieldItem(s32 x, s32 z, u8 layer, stage::Name stage, const SvFgName& item); // 0x00168E20

namespace fgobj {
// the flowers from NAME_RED_TULIPS_009F to NAME_JACOBS_LADDER_WILTED have a step effect
extern const s16 s_FlowerStepParticles[];   // (index: the item minus NAME_RED_TULIPS_009F; -1: none)
extern const s16 s_FlowerTrampleParticles[]; // (the second effect of a trampled flower; -1: none)
// the soil that flies up from a pulled weed or clover, by the ground of the season (SEASON_COLUMN_GROUND)
extern s32 s_SoilParticles[];
// the offsets of the effect of the four weeds NAME_WEED_A..D in x / z
extern const f32 s_WeedEffectOffsetX[];
extern const f32 s_WeedEffectOffsetZ[];
} // namespace fgobj

// the sound and the effect of the flower fg at the unit x, z that the player walks through (isTrampled: it is
// trampled and removed, otherwise it only sways)
void PlayFlowerStepEffect(const SvFgName* fg, s32 x, s32 z, bool isTrampled); // 0x001703C0
// the effect of the item fg that was removed from the unit x, z (isDug: dug up with the shovel, a hole is left; otherwise
// pulled or removed): wilted flowers (and dug flowers) are trampled, weeds and clovers throw grass, and without isDug
// the soil of the season flies up
void PlayFieldItemRemoveEffect(const SvFgName* fg, s32 x, s32 z, bool isDug); // 0x001758B0
