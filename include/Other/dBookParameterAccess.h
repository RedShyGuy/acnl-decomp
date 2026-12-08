#pragma once

#include "decomp.h"
#include "sead/hostio/seadNode.h"
#include "ssys/ma/dFileData.h"

// The parameters of the fish and insects for the book (class name after the RTTI, the rest is ours): it loads
// Insect/InsectFishBookParam.bin into the stage heap (BsShowMgr creates it).
// RTTI 19BookParameterAccess @ 0x008CC940
// vtable 0x008F4D7C (vptr 0x008F4D84), offset_to_top 0, 3 entries
class BookParameterAccess : public ::sead::hostio::Node
{
public:
    BookParameterAccess(); // 0x002EEFDC
    virtual ~BookParameterAccess(); // slot 0x04 (deleting: slot 0x08)

    // the entries (24 bytes) of the two tables of the file (from +0x10, 73 of them, and from +0x6E8; probably the insects
    // and the fish, not checked)
    static const u8* GetSecondEntry(u32 index); // 0x002EEF90
    static const u8* GetFirstEntry(u32 index); // 0x002EEFB8

    static BookParameterAccess* s_pInstance;

    ssys::ma::FileData m_File; // 0x04
    const u8* m_pData;         // 0x14 the data of the file
};
ASSERT_SIZE(BookParameterAccess, 0x18);
