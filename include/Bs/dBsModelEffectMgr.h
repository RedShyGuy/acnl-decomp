#pragma once

#include "decomp.h"
#include "Other/dBase.h"

namespace g3d {
namespace modelEffect {
class ModelEffectContainer;
class ModelEffectHandle;
} // namespace modelEffect
} // namespace g3d

// The manager of the model effects (g3d::modelEffect): nine slots, one per block of the ModelEffectUnitHeap; each
// container lives in an expanded heap of its block. A new effect of a file restarts a finished container of the same
// file if there is one (not for the files 0 and 12), else takes a free slot or replaces the oldest finished container.
// Each slot keeps the serial it got when it was filled; a handle refers to the slot and that serial. Member and function
// names are ours.
// RTTI 16BsModelEffectMgr @ 0x008CC2B4
// vtable 0x008F289C (vptr 0x008F28A4), offset_to_top 0, 16 entries
class BsModelEffectMgr : public ::Base
{
public:
    // the containers (the blocks of HeapInit::s_pModelEffectUnitHeap)
    static const s32 SLOT_NUM = 9;

    BsModelEffectMgr(); // 0x002B6A8C
    virtual ~BsModelEffectMgr(); // 0x002B6AC0 slot 0x00
    // 0x002B6AB0 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x002B6958 slot 0x0C
    oml::framework::Result Finalize() override; // 0x002B69F0 slot 0x18
    oml::framework::Result Calc() override; // 0x002B69AC slot 0x24
    oml::framework::Result Draw() override; // 0x002B6914 slot 0x30

    // the instance (NULL: none)
    static BsModelEffectMgr* GetInstance(); // 0x002B6590
    // a new model effect of file resourceIdx for the handle (may be NULL; see
    // g3d::modelEffect::ModelEffectContainer::Build); true at once if the handle already plays an effect of that file;
    // false if there is no slot or it could not be made
    bool CreateEffect(g3d::modelEffect::ModelEffectHandle* handle, u8 resourceIdx, const char* modelName, const char* animName); // 0x002B65A0
    // the container of the slot if it has that serial and plays (NULL: else)
    g3d::modelEffect::ModelEffectContainer* FindEffect(s32 index, s32 serial); // 0x0071D904
    // the effects stop / go on updating (the minigames of ModuleMiniGame1)
    void PauseCalc(); // 0x002B6A74
    void ResumeCalc(); // 0x002B6A80

private:
    // (inline) a new container in a heap of a block for the slot; false if it could not be made
    bool BuildEffect(s32 index, g3d::modelEffect::ModelEffectHandle* handle, u8 resourceIdx, const char* modelName,
                     const char* animName);
    // (inline) the slot takes the next serial (and the handle refers to it)
    void SetSerial(s32 index, g3d::modelEffect::ModelEffectHandle* handle);
    // (inline) the container of the slot and its heap are destroyed
    void DestroyEffect(s32 index);

    // the next serial (0..0x7FFFFFFE)
    static s32 s_Serial;
    static BsModelEffectMgr* s_pInstance;

    g3d::modelEffect::ModelEffectContainer* m_pContainers[SLOT_NUM]; // 0x14
    s32 m_Serials[SLOT_NUM];                                        // 0x38 (-1: none)
    bool m_IsCalcPaused;                                            // 0x5C
    bool m_IsDrawPaused;                                            // 0x5D (never set)
};
ASSERT_SIZE(BsModelEffectMgr, 0x60);
