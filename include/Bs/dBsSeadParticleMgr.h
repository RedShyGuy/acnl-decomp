#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Other/dProcMgr.h"
#include "Other/dSeadParticle.h"
#include "ssys/ma/dHeapAllocator.h"

// The manager of the particles of a stage (the process of SeadParticle): a heap of the SeadParticleHeap for the draw
// processes, one BsSeadParticleDraw* child for each group of SeadParticle (the minigame group only on minigame stages,
// the 2D group only in Puzzle League). Calc updates the particle handles. Member and function names are ours.
// RTTI 17BsSeadParticleMgr @ 0x008CC4C0
// vtable 0x008F35F0 (vptr 0x008F35F8), offset_to_top 0, 16 entries
class BsSeadParticleMgr : public ::Base
{
public:
    BsSeadParticleMgr(); // 0x002C98B4
    virtual ~BsSeadParticleMgr(); // 0x002C98F8 slot 0x00
    // 0x002C98D4 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x002C96D0 slot 0x0C
    oml::framework::Result Finalize() override; // 0x002C9870 slot 0x18
    oml::framework::Result Calc() override; // 0x002C9834 slot 0x24
    oml::framework::Result Draw() override; // 0x002C96C8 slot 0x30

    // the instance (NULL: none)
    static BsSeadParticleMgr* GetInstance(); // 0x002C96B8
    // (empty: armlink removed the call in g3d::Render)
    void DrawScene(u32 /*drawMode*/) {}

    // the process of each group
    static ProcName s_DrawProcNames[SeadParticle::GROUP_NUM];
    static BsSeadParticleMgr* s_pInstance;

    ssys::ma::HeapAllocator m_Allocator; // 0x14 the heap of the draw processes
};
ASSERT_SIZE(BsSeadParticleMgr, 0x1C);
