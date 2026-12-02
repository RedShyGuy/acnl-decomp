#include "Other/dNameList.h"

namespace {
// the most characters of a name
const u32 TEXT_LENGTH = 21;
// m_Id: no entry
const u8 ID_NONE = 255;
} // namespace

// 0x006ABD78 (name after the RTTI)
NameList::NameList() : m_Text(TEXT_LENGTH), m_pPane(NULL), m_Unknown0xD8(0), m_BaseY(0.0f), m_Id(ID_NONE), m_Kind(0)
{
}

// 0x006ABDDC slot 0x00
// 0x006ABDBC (deleting dtor)
NameList::~NameList()
{
    // (only the members are destroyed)
}
