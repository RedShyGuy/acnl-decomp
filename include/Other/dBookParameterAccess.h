#pragma once

#include "decomp.h"
#include "math/dAngle16.h"
#include "nn/math/math_Vector3.h"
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

    // an entry of the tables: how AcObjectShow::ShowInBook places the model in front of the sub camera (the rotations
    // are applied in the order y, z, x after the offset)
    struct Entry
    {
        math::Angle16 rotationX; // 0x00
        math::Angle16 rotationY; // 0x02
        math::Angle16 rotationZ; // 0x04
        u16 _unk06;
        nn::math::VEC3_ offset;  // 0x08 added to AcObjectShow::s_BookPosition
        f32 scale;               // 0x14
    };

    // the entries of the two tables of the file: from +0x10 the insects (item::InsectID, 73 of them), from +0x6E8 the
    // fish and sea creatures (item::FishID) (AcObjectShow::ShowInBook)
    static const Entry* GetSecondEntry(u32 index); // 0x002EEF90
    static const Entry* GetFirstEntry(u32 index); // 0x002EEFB8

    static BookParameterAccess* s_pInstance;

    ssys::ma::FileData m_File; // 0x04
    const u8* m_pData;         // 0x14 the data of the file
};
ASSERT_SIZE(BookParameterAccess, 0x18);
ASSERT_SIZE(BookParameterAccess::Entry, 0x18);
