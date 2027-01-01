#include "Other/ddLoadSplit.h"
#include "Other/dGmoLoader.h"

// ctor address unknown
GmoLoader::GmoLoader()
{
}

struct GmoEntry
{
    u32 unk0;
    u32 unk4;
    u32 unk8;
};

// 0x006E56BC slot 0x08 | virtual slot, introduced by ssys::ma::LoadSplit
void GmoLoader::vf_0x08()
{
    u8* self = reinterpret_cast<u8*>(this);
    m_pEntriesF0 = static_cast<u8*>(m_pData) + 16;
    *reinterpret_cast<const void**>(self + 0xEC) = m_pData;
    const u8 count = static_cast<const u8*>(m_pFileEC)[4];
    GmoEntry* end = static_cast<GmoEntry*>(m_pEntriesF0) + count;
    for (GmoEntry* entry = static_cast<GmoEntry*>(m_pEntriesF0); entry != end; entry++) {
        entry->unk0 = reinterpret_cast<u32>(static_cast<const u8*>(m_pFileEC) +
                   *reinterpret_cast<const u32*>(static_cast<const u8*>(m_pFileEC) + 12)) + entry->unk0;
        entry->unk8 = reinterpret_cast<u32>(static_cast<const u8*>(m_pFileEC) +
                   *reinterpret_cast<const u32*>(static_cast<const u8*>(m_pFileEC) + 8)) + entry->unk8;
    }
}
