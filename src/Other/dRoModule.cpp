#include "nn/ro/ro_Module.h"
#include "Other/dHeapInit.h"
#include "Other/ddLoadSplit.h"
#include "Other/dRoModule.h"
#include "sead/seadExpHeap.h"

namespace {
// the alignment of .data and .bss of a module
const s32 BUFFER_ALIGNMENT = 8;
// the part of the module that stays after loading
const u32 FIX_LEVEL = 1;
} // namespace

// (inline in the users: 0x006A5ACC)
RoModule::RoModule(const sead::SafeStringBase<char>& name)
    : m_Name(name), m_pModule(NULL), m_pBuffer(NULL), m_State(0)
{
}

// 0x006B2200 slot 0x00 | slot vf_0x00 of ssys::st::ListNode
// 0x006B21E4 (deleting dtor)
RoModule::~RoModule()
{
}

// 0x006B20F0 slot 0x08 | virtual slot, introduced by ssys::ma::LoadSplit
void RoModule::OnLoaded()
{
    // (the thread of LoadSplitMgr writes it; the volatile read also keeps the two loads apart as in the original)
    const u8* cro = *const_cast<u8* volatile*>(&m_pData);
    const u32 croSize = m_Size;
    nn::ro::SizeInfo info;
    nn::ro::Module::GetSizeInfo(&info, cro);
    void* buffer = HeapInit::s_pDLLHeap->tryAlloc(info.m_BufferSize, BUFFER_ALIGNMENT);
    nn::ro::Module* module =
        nn::ro::Module::Load(cro, croSize, buffer, info.m_BufferSize, true, FIX_LEVEL, 0);
    if (module != NULL) {
        m_pModule = module;
        m_pBuffer = buffer;
        module->DoInitialize();
    } else {
        HeapInit::s_pDLLHeap->free(buffer);
        Reset();
    }
}

// 0x006B2198 slot 0x0C | virtual slot, introduced by ssys::ma::LoadSplit
void RoModule::OnReset()
{
    if (m_pModule != NULL) {
        m_pModule->DoFinalize();
        m_pModule->Unload();
        HeapInit::s_pDLLHeap->free(m_pBuffer);
        m_pBuffer = NULL;
        m_pModule = NULL;
    }
}
