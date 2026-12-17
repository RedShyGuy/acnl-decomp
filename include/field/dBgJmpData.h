#pragma once

#include "decomp.h"
#include "field/dFieldTypes.h"
#include "field/dJmpBlock.h"
#include "ssys/ma/dLoadSplit.h"

namespace sead {
class Heap;
} // namespace sead

// The default units of every ground (class and function names are ours, after the files Bg/Data/grd_jmp.bin and
// Bg/Data/idr_jmp.bin): one JmpUnit[16][16] (0xA00 bytes) per BgName, the outdoor grounds (IsOutdoorBgName) in the first
// file, the indoor grounds (IsIndoorBgName) in the second. The field copies them into its blocks (FdInfo, the field
// builders, RestoreDefaultJmpUnits). No vtable, one object (GetInstance).
class BgJmpData
{
public:
    static const u32 GROUND_UNIT_NUM = UNIT_BASE_NUM * UNIT_BASE_NUM;

    // (the constructor is implicit: the two LoadSplits)
    ~BgJmpData(); // 0x001C2674

    // the object (a function-local static)
    static BgJmpData* GetInstance(); // 0x003044DC

    // loads the indoor file into heap at once if it is not loaded; true when it is there
    bool LoadIndoor(sead::Heap* heap); // 0x001C2410
    // reads the outdoor file into the field heap (async); true when finished or without a field heap
    bool ReadOutdoor(); // 0x001C2474
    // reads the indoor file into heap (async); true when finished or without a heap
    bool ReadIndoor(sead::Heap* heap); // 0x001C24D8
    // loads the indoor file into heap at once (in pieces); true when finished or without a heap
    bool LoadIndoorBuffered(sead::Heap* heap); // 0x001C2530
    // frees the indoor file
    void UnloadIndoor(); // 0x00139580

    // the units of a ground (NULL if its file is not loaded)
    const JmpUnit* GetUnits(u32 bgName) const; // 0x001C2588
    // the same for an outdoor ground only
    const JmpUnit* GetOutdoorUnits(u32 bgName) const; // 0x001C25FC
    // the same for an indoor ground only
    const JmpUnit* GetIndoorUnits(u32 bgName) const; // 0x001C2630

    ssys::ma::LoadSplit m_Outdoor; // 0x000 grd_jmp.bin
    ssys::ma::LoadSplit m_Indoor;  // 0x0EC idr_jmp.bin
};
ASSERT_SIZE(BgJmpData, 0x1D8);
