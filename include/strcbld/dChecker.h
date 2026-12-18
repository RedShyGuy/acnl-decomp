#pragma once

#include "decomp.h"
#include "field/dFieldTypes.h"
#include "field/dJmpBlock.h"
#include "field/dJmpBlock_Visitor.h"
#include "sead/seadPtrArrayImpl.h"
#include "ssys/ma/dHeapAllocator.h"

namespace strcbld {
// RTTI N7strcbld7CheckerE @ 0x008D3FA0
// vtable 0x0090BD9C (vptr 0x0090BDA4), offset_to_top 0, 1 entries
// Collects the units of a block for StrcPlacer::PlaceIslandStorageBin (member names are ours; the constructor is inline)
class Checker : public ::JmpBlock::Visitor
{
public:
    static const s32 UNIT_NUM = 256;

    Checker() { m_Units.setBuffer(UNIT_NUM, m_Buffer); }

    // the units x - 2..x + 1 of the row have the attribute FIELD_ATTRIBUTE_UNKNOWN_36 and the four units of the next row
    // (z + 1) the class 2 of GetAttribute95E93E, all inside of the block: the unit is added (always false: all units
    // are visited)
    bool Visit(JmpBlock* block, s32 unitX, s32 unitZ) override; // 0x0062F8F4 slot 0x00

    ssys::ma::HeapAllocator m_Allocator; // 0x4 the memory of the units
    sead::PtrArray<Vector2i> m_Units;    // 0xC
    void* m_Buffer[UNIT_NUM];            // 0x18
};
ASSERT_SIZE(Checker, 0x418);
} // namespace strcbld
