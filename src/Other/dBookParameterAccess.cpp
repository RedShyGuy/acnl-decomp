#include "Other/dBookParameterAccess.h"
#include "Other/dHeapInit.h"
#include "sead/seadExpHeap.h"

// 0x0094FD50
BookParameterAccess* BookParameterAccess::s_pInstance;

namespace {

// the tables of the file and the size of an entry
const u32 FIRST_TABLE_OFFSET = 0x10;
const u32 SECOND_TABLE_OFFSET = 0x6E8;
const u32 ENTRY_SIZE = 24;

} // namespace

// 0x002EEF90 (name is ours)
const BookParameterAccess::Entry* BookParameterAccess::GetSecondEntry(u32 index)
{
    return reinterpret_cast<const Entry*>(s_pInstance->m_pData + SECOND_TABLE_OFFSET + index * ENTRY_SIZE);
}

// 0x002EEFB8 (name is ours)
const BookParameterAccess::Entry* BookParameterAccess::GetFirstEntry(u32 index)
{
    return reinterpret_cast<const Entry*>(s_pInstance->m_pData + FIRST_TABLE_OFFSET + index * ENTRY_SIZE);
}

// 0x002EEFDC
BookParameterAccess::BookParameterAccess()
{
    m_File.Load("Insect/InsectFishBookParam.bin", HeapInit::s_pStageHeap, 0);
    m_pData = static_cast<const u8*>(m_File.m_pData);
    s_pInstance = this;
}

// 0x002EF070
// 0x002EF030 (deleting dtor)
BookParameterAccess::~BookParameterAccess()
{
    s_pInstance = NULL;
    m_File.Unload();
}
