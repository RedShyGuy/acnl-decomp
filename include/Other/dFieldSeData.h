#pragma once

#include "decomp.h"
#include "Other/ddLoadSplit.h"

// The sound sources of the background models of the field (SeData/field/field.bin, read into the field heap): a u16 number
// of background models, a u8 number of sources per model, then the sources of all models in that order. Names are ours.

// a sound source of a background model (kind: 'r' river, 'f' water fall, 'p' pond; the position in the block)
struct BgSoundSource
{
    u16 kind; // 0x0
    u16 x;    // 0x2
    u16 y;    // 0x4
    u16 z;    // 0x6
};
ASSERT_SIZE(BgSoundSource, 0x8);

// the file (true without a field heap)
bool LoadFieldSeData(); // 0x006EF8B0
// the sound sources of a background model into a buffer of size bytes (the number; 0 without the file or when they do
// not fit)
u32 GetFieldSeSources(BgSoundSource* sources, u32 size, u16 bgName); // 0x006EF918

extern dLoadSplit g_FieldSeData;
