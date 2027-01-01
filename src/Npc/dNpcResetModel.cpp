// The model of Resetti (NpcResetModel): the NPC model and the object of the same file.
#define virtual __attribute__((notailcall)) virtual
#include "Npc/dNpcSimpleModel.h"
#undef virtual
#include "Npc/dNpcResetModel.h"

// The special model destructors call the NpcModel destructor directly through the inline empty base destructor.
inline NpcSimpleModel::~NpcSimpleModel()
{
}

// 0x00230310
void NpcResetModel::vf_0x08()
{
    // (ARMCC inlines the slot of NpcModel)
    NpcModel::vf_0x08();
}

// 0x002304F0
void NpcResetModel::vf_0x0C()
{
    NpcModel::vf_0x0C();
    if (m_IsObjAnimPlaying) {
        m_ObjModel.UpdateAnims();
    }
}

// 0x0023052C
void NpcResetModel::vf_0x10()
{
    NpcModel::vf_0x10();
    if (m_IsObjAnimPlaying) {
        m_ObjModel.Update();
    }
}

// 0x00230370
void NpcResetModel::vf_0x14()
{
    NpcModel::vf_0x14();
    if (m_IsObjAnimPlaying) {
        m_ObjModel.AddToScene(0);
    }
}

// 0x002301FC
void NpcResetModel::SetMtx(const nn::math::MTX34* mtx)
{
    NpcModelBase::SetMtx(mtx);
    if (m_IsObjAnimPlaying) {
        const nn::math::MTX34 objMtx(1.0f, mtx->m[0][1], 0.0f, mtx->m[0][3], 0.0f, mtx->m[1][1], -mtx->m[2][1],
                                     mtx->m[1][3], 0.0f, mtx->m[2][1], mtx->m[1][1], mtx->m[2][3]);
        m_ObjModel.SetMatrix(objMtx);
    }
}

// 0x002303F0
bool NpcResetModel::StartLoad(const stage::NpcInfo* info, u16 modelIndex)
{
    const bool result = NpcModel::StartLoad(info, modelIndex);
    if (!result || m_IsObjLoaded) {
        return result;
    }
    ssys::ma::Allocator* allocator = GetModelAllocator(&m_ModelHandle);
    if (!m_ObjModel.Create(nw::gfx::res::ResSceneObject(m_ResourceLoader.GetGraphicsFile().GetModels(OBJ_MODEL_INDEX)),
                           allocator, allocator, 0, true, 1)) {
        return false;
    }
    const nw::gfx::res::ResGraphicsFile file = m_ResourceLoader.GetGraphicsFile();
    if (file.GetSkeletalAnimsCount() != 0 && file.ptr()->models.count != 0) {
        void* anim = file.GetSkeletalAnims(0);
        if (anim != NULL) {
            m_ObjAnim.Build(&m_ObjModel, nw::anim::res::ResAnim(anim), allocator, 0);
            m_ObjModel.SetSkeletalAnim(&m_ObjAnim);
        }
    }
    m_IsObjLoaded = true;
    return result;
}

// 0x006AD00C
bool NpcResetModel::Unload()
{
    if (m_IsObjLoaded == true) {
        m_ObjAnim.Finalize();
        m_ObjModel.Finalize();
        m_IsObjLoaded = false;
    }
    // (a nop that falls into the slot of NpcModel)
    return NpcModel::Unload();
}

// 0x00230274 (name is ours)
void NpcResetModel::PlayObjAnim(const char* name)
{
    const nw::gfx::res::ResGraphicsFile file = m_ResourceLoader.GetGraphicsFile();
    if (file.GetSkeletalAnimsCount() == 0 || file.ptr()->models.count == 0) {
        return;
    }
    // (the lookup of GetSkeletalAnims inlined)
    void* anim = file.ptr()->skeletalAnims.GetData(name);
    if (anim != NULL) {
        m_ObjAnim.ChangeAnim(nw::anim::res::ResAnim(anim));
        m_IsObjAnimPlaying = true;
    }
}
