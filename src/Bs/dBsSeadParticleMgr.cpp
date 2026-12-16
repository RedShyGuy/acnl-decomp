#include "Bs/dBsSeadParticleMgr.h"
#include "Bs/dBsSeadParticleMgrHioNode.h"
#include "fgobj/fgobj_Extern.h"
#include "Player/dPlayerWork.h"
#include "Other/dHeapInit.h"
#include "Other/dSeadParticleHandle.h"
#include "sead/seadExpHeap.h"
#include "sead/seadSafeStringBase.h"
#include "stage/stage_Api.h"

namespace {
// 0x0099622C
BsSeadParticleMgrHioNode s_SeadParticleMgrHioNode;
} // namespace

// 0x00996280
ProcName BsSeadParticleMgr::s_DrawProcNames[SeadParticle::GROUP_NUM] = {
    PROC_BS_SEAD_PARTICLE_DRAW_DEFAULT, PROC_BS_SEAD_PARTICLE_DRAW_FOOTMARK, PROC_BS_SEAD_PARTICLE_DRAW_FIREWORKS,
    PROC_BS_SEAD_PARTICLE_DRAW_MINIGAME, PROC_BS_SEAD_PARTICLE_DRAW_2D,
};
// 0x009513FC
BsSeadParticleMgr* BsSeadParticleMgr::s_pInstance = NULL;

// the process names of the draw processes and the node
// 0x0079C5EC (static initializer)

// 0x002C96B8 (name is ours)
BsSeadParticleMgr* BsSeadParticleMgr::GetInstance()
{
    return s_pInstance;
}

// 0x002C96C8 (name is ours)
oml::framework::Result BsSeadParticleMgr::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C96D0 (name is ours)
oml::framework::Result BsSeadParticleMgr::Initialize()
{
    s_pInstance = this;
    sead::ptcl::PtclSystem* system = SeadParticle::GetInstance()->m_pSystem;
    if (system != NULL) {
        SeadParticle::SetPerspectiveFactor(system);
    }
    m_Allocator.CreateExpHeap(HeapInit::s_pSeadParticleHeap->getMaxAllocatableSize(4), HeapInit::s_pSeadParticleHeap,
                              sead::SafeStringBase<char>("BsSeadParticleMgr"), sead::Heap::HEAP_DIRECTION_FORWARD, false);
    m_Allocator.Adjust();
    for (s32 group = 0; group < SeadParticle::GROUP_NUM; group++) {
        if (group == SeadParticle::GROUP_MINIGAME && !stage::IsKind(stage::KIND_MINI_GAME, stage::GetCurrent())) {
            group = SeadParticle::GROUP_2D;
        }
        if (group == SeadParticle::GROUP_2D && stage::GetCurrent() != stage::NAME_MINI_GAME_1) {
            break;
        }
        ProcMgr::Create(s_DrawProcNames[group], this, group, PROC_TYPE_BASE);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C9834 (name is ours)
oml::framework::Result BsSeadParticleMgr::Calc()
{
    g_PlayerWork.stage.unitMarks[1].Clear();
    SeadParticleHandle::UpdateAll();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C9870 (name is ours)
oml::framework::Result BsSeadParticleMgr::Finalize()
{
    SeadParticle::GetInstance()->ResumeCalc();
    SeadParticle::GetInstance()->m_pSystem->killAll();
    m_Allocator.DestroyHeap();
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C98B4 (name is ours)
BsSeadParticleMgr::BsSeadParticleMgr()
{
    // (only the members are constructed)
}

// 0x002C98F8 slot 0x00
// 0x002C98D4 (deleting dtor)
BsSeadParticleMgr::~BsSeadParticleMgr()
{
    // (only the members are destroyed)
}
