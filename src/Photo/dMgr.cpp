#include "photo/dMgr.h"
#include "sead/seadIDisposer.h"
#include "photo/dMgr_SingletonDisposer_.h"
#include "imgdb/imgdb_Api.h"
#include "imgdb/JpegSaver.h"
#include "imgdb/MpSaver.h"
#include "Other/dHeapInit.h"
#include "sead/seadExpHeap.h"

namespace photo {
// 0x00954F0C
s8 Mgr::s_Unknown954F0C;
// 0x00954F10
Mgr* Mgr::s_pInstance;
// 0x00954F14
Mgr::SingletonDisposer_* Mgr::s_pDisposer;
// 0x00954F18
s32 Mgr::s_MpQuality;
// 0x00954F1C
f32 Mgr::s_Unknown954F1C;
// 0x00954F20
s32 Mgr::s_JpegQuality;

namespace {
const u32 BUFFER_SIZE = 0x2EE00;
} // namespace

// 0x005B321C (name is ours)
void Mgr::Func5B321C()
{
    imgdb::Initialize(*reinterpret_cast<nn::fnd::IAllocator*>(m_Allocator));
    {
        imgdb::JpegMpBaseSaver saver;
        s_Unknown954F0C = saver.GetHandleTypeBit4();
    }
    {
        imgdb::MpSaver saver;
        s_MpQuality = saver.m_Quality;
        s_Unknown954F1C = saver._30;
    }
    {
        imgdb::JpegSaver saver;
        s_JpegQuality = saver.m_Quality;
    }
    void* buffer0 = HeapInit::s_pPhotoHeap->tryAlloc(BUFFER_SIZE, 4);
    void* buffer1 = HeapInit::s_pPhotoHeap->tryAlloc(BUFFER_SIZE, 4);
    m_Unknown24 = 0;
    m_pBuffer0 = buffer0;
    m_Unknown28 = 0;
    m_Unknown2C = 0;
    m_Unknown30 = 0;
    m_pBuffer1 = buffer1;
    m_BufferSize = BUFFER_SIZE;
    if (m_pEncoderWork == NULL) {
        const size_t size = nn::jpeg::CTR::JpegMpEncoder::GetWorkBufferSize(0);
        m_pEncoderWork = HeapInit::s_pPhotoHeap->tryAlloc(size, 4);
        m_Encoder.Initialize(m_pEncoderWork, size, 0);
    }
    if (m_pDecoderWork == NULL) {
        const size_t size = nn::jpeg::CTR::JpegMpDecoder::GetWorkBufferSize();
        m_pDecoderWork = HeapInit::s_pPhotoHeap->tryAlloc(size, 4);
        m_Decoder.Initialize(m_pDecoderWork, size);
    }
    m_IsReady = 1;
    m_Unknown150 = 0;
}

// ctor address unknown
photo::Mgr::SingletonDisposer_::SingletonDisposer_()
{
}

// 0x005B3554 slot 0x00 | slot vf_0x00 of sead::IDisposer
photo::Mgr::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pDisposer) {
        s_pDisposer = NULL;
        s_pInstance->~Mgr();
        s_pInstance = NULL;
    }
}
} // namespace photo
