#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBase.h"
#include "sead/seadCheckedArray.h"
#include "ssys/ma/dHeapAllocator.h"

class AudioObjFgBase;

// The background sounds of the field (class name after the RTTI, the rest is ours): on outdoor stages it creates a sound
// source (AudioObjFgBase: river, water fall, pond) for every source the background models of the blocks of the field have,
// and gives them their positions every frame. Outdoors (not in the prologue) it also creates the environment sound
// managers of SoundMgr.
// RTTI 9BsBgSeMgr @ 0x008CD6BC
// vtable 0x008FA2AC (vptr 0x008FA2B4), offset_to_top 0, 16 entries
class BsBgSeMgr : public ::Base
{
public:
    // the sound sources (rivers and ponds) and the water falls
    static const u32 SOURCE_NUM = 50;
    static const u32 FALL_NUM = 10;

    // a sound source at a position
    struct Source
    {
        DECOMP_NOINLINE Source() : pObj(NULL) {} // 0x006D1770

        nn::math::VEC3 position; // 0x00
        AudioObjFgBase* pObj;    // 0x0C
    };

    BsBgSeMgr(); // 0x006D186C
    virtual ~BsBgSeMgr(); // slot 0x00 (deleting: slot 0x04)
    oml::framework::Result Initialize() override; // 0x006D13B0 slot 0x0C
    oml::framework::Result Finalize() override; // 0x006D177C slot 0x18
    oml::framework::Result Calc() override; // 0x006D16D8 slot 0x24
    oml::framework::Result Draw() override; // 0x006D13A8 slot 0x30

    static BsBgSeMgr* GetInstance(); // 0x006D1398

    static BsBgSeMgr* s_pInstance;

    ssys::ma::HeapAllocator m_Allocator;                    // 0x014 "BsBgSeMgr"
    u32 m_SourceNum;                                        // 0x01C
    u32 m_FallNum;                                          // 0x020
    sead::CheckedArray<Source, SOURCE_NUM> m_Sources;       // 0x024
    sead::CheckedArray<Source, FALL_NUM> m_Falls;           // 0x344
};
ASSERT_OFFSET(BsBgSeMgr, m_Falls, 0x344);
ASSERT_SIZE(BsBgSeMgr, 0x3E4);

// a sound source of a background model (kind: 'r' river, 'f' water fall, 'p' pond; the position in the block)
struct BgSoundSource
{
    u16 kind; // 0x0
    u16 x;    // 0x2
    u16 y;    // 0x4
    u16 z;    // 0x6
};
// (game code, not decompiled yet; name is ours) the sound sources of a background model into a buffer of size bytes (the
// number)
u32 Func6EF918(BgSoundSource* sources, u32 size, u16 bgName); // 0x006EF918
