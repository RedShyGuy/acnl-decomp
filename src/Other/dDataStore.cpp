#include "Other/dDataStore.h"
#include "sead/seadIDisposer.h"
#include "Other/dDataStore_SingletonDisposer_.h"
#include "Other/dHeapInit.h"
#include "Player/dPlayerApi.h"
#include "Player/dPlayerWork.h"
#include "Sv/dSvPlayer.h"
#include "nn/friends/CTR/detail/detail_Api.h"
#include "sead/seadExpHeap.h"

#include <stddef.h>

// 0x009526A4
u8 DataStore::s_Unknown9526A4;
// 0x009526A8
DataStore* DataStore::s_pInstance;
// 0x009526AC
DataStore::SingletonDisposer_* DataStore::s_pDisposer;

inline DataStore::~DataStore()
{
    sead::ExpHeap* heap = HeapInit::s_pStageHeap;
    if (m_pUnknown0x276C != NULL) {
        heap->free(m_pUnknown0x276C);
        m_pUnknown0x276C = NULL;
    }
    if (m_pUnknown0x2768 != NULL) {
        heap->free(m_pUnknown0x2768);
        m_pUnknown0x2768 = NULL;
    }
}

// 0x006E2FCC
void DataStore::Func6E2FCC()
{
    PlayerSetSaveNo(0, s_Unknown9526A4, NULL);
    s_Unknown9526A4 = 8;
}

// (inline in DataStore::createInstance 0x006E3148)
DataStore::SingletonDisposer_::SingletonDisposer_()
{
}

// 0x006E3DF8 slot 0x00 | slot vf_0x00 of sead::IDisposer
// 0x006E3D38 (deleting dtor)
DataStore::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pDisposer) {
        s_pDisposer = NULL;
        s_pInstance->~DataStore();
        s_pInstance = NULL;
    }
}

// 0x00770494 slot 0x14
// (the copies of the arguments and the shared "return false" give the original's register use and block order. It is
// in this file because the original loads s_pInstance over the address of s_Unknown9526A4)
bool DataStore::DataInfo::OnSet(u32 ownerId, u64 dataId, u16 dataType)
{
    const DataStore* dataStore = s_pInstance;
    const u64 id = dataId;
    const u32 owner = ownerId;
    if (id == static_cast<u64>(dataStore->m_ResultFilter.m_ExcludedDataId)) {
    refuse:
        return false;
    }
    if (dataStore->m_ResultFilter.m_IsFiltered) {
        if (nn::friends::CTR::detail::GetMyPrincipalId() == owner) {
            goto refuse;
        }
        if ((dataType >> 15) != 0 && PlayerGetOwnSvPlayer()->unk_0x8FD0.Contains(id)) {
            goto refuse;
        }
    }
    return true;
}
