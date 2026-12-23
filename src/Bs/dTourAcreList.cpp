#include "Bs/dTourAcreList.h"
#include "sead/seadSafeStringBase.h"
#include <string.h>

namespace {

// the size of an entry
const u32 ENTRY_SIZE = TourAcreList::ACRE_KIND_NUM * sizeof(u16);
// the alignment of the file
const u32 FILE_ALIGNMENT = 4;

} // namespace

// 0x002EEE30
void TourAcreList::Copy(u16* kinds, u32 index) const
{
    if (m_File.m_pData != NULL && index < m_Num) {
        std::memcpy(kinds, m_File.m_pData + index * ENTRY_SIZE, ENTRY_SIZE);
    }
}

// 0x002EEE64
bool TourAcreList::LoadSync(const char* path, sead::Heap* heap)
{
    if (m_File.m_pData != NULL) {
        return true;
    }
    if (m_File.Load(sead::SafeStringBase<char>(path), heap, FILE_ALIGNMENT)) {
        m_Num = m_File.m_Size / ENTRY_SIZE;
        return true;
    }
    m_File.Reset();
    m_Num = 0;
    return false;
}

// 0x002EEEE8
bool TourAcreList::Unload()
{
    m_File.Reset();
    m_Num = 0;
    return true;
}

// 0x002EEF04
bool TourAcreList::Load(const char* path, sead::Heap* heap)
{
    const bool isLoaded = m_File.Read(sead::SafeStringBase<char>(path), heap, FILE_ALIGNMENT);
    if (isLoaded) {
        m_Num = m_File.m_Size / ENTRY_SIZE;
    }
    return isLoaded;
}

// 0x002EEF5C
TourAcreList::TourAcreList() : m_Num(0)
{
}

// 0x002EEF70
TourAcreList::~TourAcreList()
{
    m_File.Reset();
    m_Num = 0;
}
