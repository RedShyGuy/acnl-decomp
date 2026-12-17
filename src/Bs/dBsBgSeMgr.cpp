#include "Bs/dBsBgSeMgr.h"
#include "Audio/dAudioObjFgBase.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "field/dFieldRect.h"
#include "Other/dFieldSeData.h"
#include "Other/dHeapInit.h"
#include "sead/seadExpHeap.h"
#include "Sound/dSoundMgr.h"
#include "stage/stage_Api.h"

// 0x0094FDE0
BsBgSeMgr* BsBgSeMgr::s_pInstance;

namespace {

// the size of the heap
const u32 HEAP_SIZE = 0x2000;
// the sound sources of one background model at most
const u32 BG_SOURCE_MAX = 30;
// the kinds of BgSoundSource
const u16 BG_SOURCE_RIVER = 'r';
const u16 BG_SOURCE_FALL = 'f';
const u16 BG_SOURCE_POND = 'p';

// the stages with the environment sounds (outdoors, not the prologue)
DECOMP_ALWAYS_INLINE bool HasEnvSound()
{
    return stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) &&
           stage::GetCurrent() != stage::NAME_VILLAGE_PROLOGUE;
}

// a sound source of the kind at position
DECOMP_ALWAYS_INLINE void StartSource(BsBgSeMgr::Source* source, ssys::ma::HeapAllocator* allocator,
                                      const nn::math::VEC3& position, u32 kind)
{
    source->position = position;
    // (the allocator is passed as the argument: SoundCreateArg reads the heap behind the vptr)
    source->pObj = AudioObjFgBase::Create(reinterpret_cast<const SoundCreateArg*>(allocator), kind);
    if (source->pObj != NULL) {
        source->pObj->Start(&source->position);
    }
}

} // namespace

// 0x006D1398 (name is ours)
BsBgSeMgr* BsBgSeMgr::GetInstance()
{
    return s_pInstance;
}

// 0x006D13A8
oml::framework::Result BsBgSeMgr::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x006D13B0
oml::framework::Result BsBgSeMgr::Initialize()
{
    if (HasEnvSound()) {
        SoundMgr::SCreateEnvMgrs();
    }
    m_Allocator.CreateExpHeap(HEAP_SIZE, HeapInit::s_pStageHeap, sead::SafeStringBase<char>("BsBgSeMgr"),
                              sead::Heap::HEAP_DIRECTION_FORWARD, false);
    Field* field = FdInfo::GetCurrentField();
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) &&
        stage::GetCurrent() != stage::NAME_VILLAGE_PROLOGUE && field != NULL) {
        BgSoundSource sources[BG_SOURCE_MAX];
        const FieldRect rect(field->GetBlockBounds());
        const FieldRect::iterator end = rect.end();
        for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
            const Vector2i& block = *it;
            BgInfo* bg = field->GetBg(block.x, block.y);
            if (bg == NULL) {
                continue;
            }
            const u32 num = GetFieldSeSources(sources, sizeof(sources), bg->GetName());
            for (u32 i = 0; i < num; i++) {
                const BgSoundSource& source = sources[i];
                nn::math::VEC3 position;
                FdInfo::ToWorldOfBlock(&position, block);
                position.x += static_cast<f32>(source.x);
                position.y += static_cast<f32>(source.y);
                position.z += static_cast<f32>(source.z);
                if (!stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
                    continue;
                }
                u32 kind = AudioObjFgBase::KIND_NUM;
                if (source.kind == BG_SOURCE_RIVER) {
                    kind = AudioObjFgBase::KIND_RIVER;
                } else if (source.kind == BG_SOURCE_FALL) {
                    kind = AudioObjFgBase::KIND_FALL;
                } else if (source.kind == BG_SOURCE_POND) {
                    kind = AudioObjFgBase::KIND_POND;
                }
                if (kind == AudioObjFgBase::KIND_FALL) {
                    if (m_FallNum < FALL_NUM) {
                        StartSource(&m_Falls[m_FallNum], &m_Allocator, position, kind);
                        m_FallNum++;
                    }
                } else if (kind != AudioObjFgBase::KIND_NUM) {
                    StartSource(&m_Sources[m_SourceNum], &m_Allocator, position, kind);
                    m_SourceNum++;
                }
            }
        }
    }
    s_pInstance = this;
    return oml::framework::RESULT_SUCCESS;
}

// 0x006D16D8
oml::framework::Result BsBgSeMgr::Calc()
{
    for (u32 i = 0; i < m_SourceNum; i++) {
        Source& source = m_Sources[i];
        if (source.pObj != NULL) {
            source.pObj->SetPosition(&source.position);
        }
    }
    for (u32 i = 0; i < m_FallNum; i++) {
        Source& source = m_Falls[i];
        if (source.pObj != NULL) {
            source.pObj->SetPosition(&source.position);
        }
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x006D177C
oml::framework::Result BsBgSeMgr::Finalize()
{
    s_pInstance = NULL;
    for (u32 i = 0; i < m_SourceNum; i++) {
        Source& source = m_Sources[i];
        if (source.pObj != NULL) {
            source.pObj->Stop();
            AudioObjFgBase::Destroy(source.pObj);
        }
    }
    for (u32 i = 0; i < m_FallNum; i++) {
        Source& source = m_Falls[i];
        if (source.pObj != NULL) {
            source.pObj->Stop();
            AudioObjFgBase::Destroy(source.pObj);
        }
    }
    if (HasEnvSound()) {
        SoundMgr::SDestroyEnvMgrs();
    }
    m_Allocator.DestroyHeap();
    return oml::framework::RESULT_SUCCESS;
}

// 0x006D186C
BsBgSeMgr::BsBgSeMgr() : m_SourceNum(0), m_FallNum(0)
{
}

// 0x006D18FC
// 0x006D18C8 (deleting dtor)
BsBgSeMgr::~BsBgSeMgr()
{
    s_pInstance = NULL;
}
