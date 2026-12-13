#pragma once

#include "decomp.h"
#include "g3d/dSkeletalAnim.h"
#include "g3d/dSkeletalModel.h"
#include "Npc/dNpcSimpleModel.h"

// The model of Resetti (AcNpcSpResetsan): the NPC model and the second model of the same file (an object that
// plays "obj_mol_0" when he comes up and "obj_mol_1" when he leaves). Class name after the RTTI, all
// other names are ours.
// RTTI 13NpcResetModel @ 0x008CBA20
// vtable 0x008EF370 (vptr 0x008EF378), offset_to_top 0, 20 entries
class NpcResetModel : public ::NpcSimpleModel
{
public:
    // the index of the object in the models of the file
    static const int OBJ_MODEL_INDEX = 1;

    // (inline)
    NpcResetModel() : m_IsObjLoaded(false), m_IsObjAnimPlaying(false) {}
    // (the frames of NpcModel)
    void vf_0x08() override; // 0x00230310 slot 0x08
    // then the animations of the object
    void vf_0x0C() override; // 0x002304F0 slot 0x0C
    void vf_0x10() override; // 0x0023052C slot 0x10
    void vf_0x14() override; // 0x00230370 slot 0x14
    virtual ~NpcResetModel(); // 0x002305D4 slot 0x1C
    // 0x002305A4 slot 0x20 (deleting dtor)
    // the object gets a matrix made of some elements of the one of the NPC (x axis = (1, 0, 0), then the rotation
    // about x from m11 / m21)
    void SetMtx(const nn::math::MTX34* mtx) override; // 0x002301FC slot 0x24
    // then the object of the same file
    bool StartLoad(const stage::NpcInfo* info, u16 modelIndex) override; // 0x002303F0 slot 0x30
    bool Unload() override; // 0x006AD00C slot 0x34

    // the animation of the name on the object (it is shown from then on)
    void PlayObjAnim(const char* name); // 0x00230274

    g3d::SkeletalModel m_ObjModel; // 0x4D4
    g3d::SkeletalAnim m_ObjAnim;   // 0x4E0
    bool m_IsObjLoaded;            // 0x4F8
    bool m_IsObjAnimPlaying;       // 0x4F9 (the object is shown)
};
ASSERT_OFFSET(NpcResetModel, m_ObjModel, 0x4D4);
ASSERT_OFFSET(NpcResetModel, m_ObjAnim, 0x4E0);
ASSERT_OFFSET(NpcResetModel, m_IsObjLoaded, 0x4F8);
ASSERT_SIZE(NpcResetModel, 0x4FC);
