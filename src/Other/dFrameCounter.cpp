#include "Other/dFrameCounter.h"

// 0x00952680 (name is ours)
s32 g_FrameCounter;

// 0x00952684 (name is ours)
s32 g_StageFrameCounter;

// 0x0011DA78 (name is ours)
void ResetFrameCounter()
{
    g_FrameCounter = 0;
}

// 0x0060D024 (name is ours)
void ResetStageFrameCounter()
{
    g_StageFrameCounter = 0;
}
