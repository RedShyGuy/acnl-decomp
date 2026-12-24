#pragma once

#include "decomp.h"

// The frame counters of the game (one file of the original: the two counters lie in one block at 0x00952680, which the
// reset of the stage counter addresses; names are ours). SystemTask counts the frames of the game, ScStage the frames
// of the stage scene; the field objects start animations with the stage counter.

extern s32 g_FrameCounter;
extern s32 g_StageFrameCounter;

void ResetFrameCounter(); // 0x0011DA78 (at the start of the program)
void ResetStageFrameCounter(); // 0x0060D024 (ScStage::EndInitialize, after stage::Build)
