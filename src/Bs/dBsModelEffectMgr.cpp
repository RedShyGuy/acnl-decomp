#include "Bs/dBsModelEffectMgr.h"
#include "Bs/dBsModelEffectMgrHioNode.h"
#include "g3d/modelEffect/dModelEffectContainer.h"
#include "g3d/modelEffect/dModelEffectHandle.h"
#include "Other/dHeapInit.h"
#include "sead/seadExpHeap.h"
#include "sead/seadNew.h"
#include "sead/seadSafeStringBase.h"
#include "sead/seadUnitHeap.h"

using g3d::modelEffect::ModelEffectContainer;
using g3d::modelEffect::ModelEffectHandle;

// 0x009510A8
s32 BsModelEffectMgr::s_Serial = 0;
// 0x009510AC
BsModelEffectMgr* BsModelEffectMgr::s_pInstance = NULL;

namespace {
// 0x00993F94
BsModelEffectMgrHioNode s_ModelEffectMgrHioNode;
} // namespace

// the node
// 0x0079BD1C (static initializer)

namespace {
// the last serial before it starts at 0 again
const s32 SERIAL_MAX = 0x7FFFFFFF;
} // namespace

// 0x002B6590 (name is ours)
BsModelEffectMgr* BsModelEffectMgr::GetInstance()
{
    return s_pInstance;
}

inline void BsModelEffectMgr::SetSerial(s32 index, ModelEffectHandle* handle)
{
    if (handle != NULL) {
        handle->m_Index = index;
        handle->m_Serial = s_Serial;
    }
    m_Serials[index] = s_Serial;
    s_Serial++;
    if (s_Serial == SERIAL_MAX) {
        s_Serial = 0;
    }
}

inline bool BsModelEffectMgr::BuildEffect(s32 index, ModelEffectHandle* handle, u8 resourceIdx, const char* modelName,
                                          const char* animName)
{
    sead::Heap* parent = HeapInit::s_pModelEffectUnitHeap;
    sead::ExpHeap* heap = sead::ExpHeap::tryCreate(parent->getMaxAllocatableSize(4), sead::SafeStringBase<char>("ModelEffectExp"),
                                                   HeapInit::s_pModelEffectUnitHeap, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    if (heap == NULL) {
        return false;
    }
    ModelEffectContainer* container = new (heap, 4) ModelEffectContainer(heap);
    if (container == NULL) {
        return false;
    }
    if (!container->Build(resourceIdx, modelName, animName)) {
        return false;
    }
    m_pContainers[index] = container;
    SetSerial(index, handle);
    return true;
}

inline void BsModelEffectMgr::DestroyEffect(s32 index)
{
    ModelEffectContainer* container = m_pContainers[index];
    sead::Heap* heap = container->m_pHeap;
    delete container;
    heap->destroy();
    m_pContainers[index] = NULL;
    m_Serials[index] = -1;
}

// 0x002B65A0 (name is ours)
bool BsModelEffectMgr::CreateEffect(ModelEffectHandle* handle, u8 resourceIdx, const char* modelName, const char* animName)
{
    if (handle != NULL) {
        ModelEffectContainer* container = handle->GetContainer();
        if (container != NULL && container->m_State == ModelEffectContainer::STATE_PLAYING &&
            container->m_ResourceIdx == resourceIdx) {
            return true;
        }
    }
    // a finished effect of the same file plays again (not for the soil and the My Design fireworks)
    if (resourceIdx != g3d::modelEffect::RESOURCE_MYDESIGN_FIREWORKS && resourceIdx != g3d::modelEffect::RESOURCE_GRD_SOIL) {
        for (s32 i = 0; i < SLOT_NUM; i++) {
            ModelEffectContainer* container = m_pContainers[i];
            if (container != NULL && container->m_ResourceIdx == resourceIdx &&
                container->m_State == ModelEffectContainer::STATE_FINISHED && container->Restart()) {
                SetSerial(i, handle);
                return true;
            }
        }
    }
    // a free slot
    for (s32 i = 0; i < SLOT_NUM; i++) {
        if (m_pContainers[i] == NULL) {
            return BuildEffect(i, handle, resourceIdx, modelName, animName);
        }
    }
    // else the oldest finished effect is replaced
    s32 minSerial = -1;
    s32 index = -1;
    for (s32 i = 0; i < SLOT_NUM; i++) {
        if (m_pContainers[i] != NULL && m_pContainers[i]->m_State == ModelEffectContainer::STATE_FINISHED) {
            if (minSerial < 0 || minSerial > m_Serials[i]) {
                index = i;
                minSerial = m_Serials[i];
            }
        }
    }
    if (minSerial < 0) {
        return false;
    }
    DestroyEffect(index);
    return BuildEffect(index, handle, resourceIdx, modelName, animName);
}

// 0x002B6914 (name is ours)
oml::framework::Result BsModelEffectMgr::Draw()
{
    if (!m_IsDrawPaused) {
        for (s32 i = 0; i < SLOT_NUM; i++) {
            if (m_pContainers[i] != NULL) {
                m_pContainers[i]->AddToScene(0);
            }
        }
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002B6958 (name is ours)
oml::framework::Result BsModelEffectMgr::Initialize()
{
    s_pInstance = this;
    for (s32 i = 0; i < SLOT_NUM; i++) {
        m_pContainers[i] = NULL;
    }
    for (s32 i = 0; i < SLOT_NUM; i++) {
        m_Serials[i] = -1;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002B69AC (name is ours)
oml::framework::Result BsModelEffectMgr::Calc()
{
    if (!m_IsCalcPaused) {
        for (s32 i = 0; i < SLOT_NUM; i++) {
            if (m_pContainers[i] != NULL) {
                m_pContainers[i]->Update();
            }
        }
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002B69F0 (name is ours)
oml::framework::Result BsModelEffectMgr::Finalize()
{
    for (s32 i = 0; i < SLOT_NUM; i++) {
        if (m_pContainers[i] != NULL) {
            DestroyEffect(i);
        }
    }
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002B6A74 (name is ours)
void BsModelEffectMgr::PauseCalc()
{
    m_IsCalcPaused = true;
}

// 0x002B6A80 (name is ours)
void BsModelEffectMgr::ResumeCalc()
{
    m_IsCalcPaused = false;
}

// 0x002B6A8C (name is ours)
BsModelEffectMgr::BsModelEffectMgr() : m_IsCalcPaused(false), m_IsDrawPaused(false)
{
}

// 0x002B6AC0
// 0x002B6AB0 (deleting dtor)
BsModelEffectMgr::~BsModelEffectMgr()
{
    // empty (in the original too)
}

// 0x0071D904 (name is ours)
ModelEffectContainer* BsModelEffectMgr::FindEffect(s32 index, s32 serial)
{
    if (index >= 0 && index < SLOT_NUM && m_Serials[index] == serial &&
        m_pContainers[index]->m_State == ModelEffectContainer::STATE_PLAYING) {
        return m_pContainers[index];
    }
    return NULL;
}

// 0x007F0388
template oml::framework::Process* oml::framework::Process::Create<BsModelEffectMgr>();
