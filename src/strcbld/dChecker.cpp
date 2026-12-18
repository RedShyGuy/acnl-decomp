#include "strcbld/dChecker.h"
#include "field/dField.h"
#include "field/dFieldAttribute.h"
#include "field/dJmpBlock.h"
#include "field/dJmpBlock_Visitor.h"
#include <new>

namespace strcbld {
// 0x0062F8F4 slot 0x00
bool strcbld::Checker::Visit(JmpBlock* block, s32 unitX, s32 unitZ)
{
    if (!BgInfo::IsInside(unitX + 1, unitZ) || !BgInfo::IsInside(unitX - 2, unitZ) ||
        !BgInfo::IsInside(unitX - 1, unitZ) || !BgInfo::IsInside(unitX - 2, unitZ + 1) ||
        !BgInfo::IsInside(unitX - 1, unitZ + 1) || !BgInfo::IsInside(unitX, unitZ + 1) ||
        !BgInfo::IsInside(unitX + 1, unitZ + 1)) {
        return false;
    }
    if (block->GetAttribute(unitX, unitZ) != FIELD_ATTRIBUTE_UNKNOWN_36 ||
        block->GetAttribute(unitX - 1, unitZ) != FIELD_ATTRIBUTE_UNKNOWN_36 ||
        block->GetAttribute(unitX - 2, unitZ) != FIELD_ATTRIBUTE_UNKNOWN_36 ||
        block->GetAttribute(unitX + 1, unitZ) != FIELD_ATTRIBUTE_UNKNOWN_36) {
        return false;
    }
    const FieldAttribute attribute0 = block->GetAttribute(unitX - 2, unitZ + 1);
    const FieldAttribute attribute1 = block->GetAttribute(unitX - 1, unitZ + 1);
    const FieldAttribute attribute2 = block->GetAttribute(unitX, unitZ + 1);
    const FieldAttribute attribute3 = block->GetAttribute(unitX + 1, unitZ + 1);
    if (GetAttribute95E93E(attribute0) != 2 || GetAttribute95E93E(attribute1) != 2 ||
        GetAttribute95E93E(attribute2) != 2 || GetAttribute95E93E(attribute3) != 2) {
        return false;
    }
    void* memory = m_Allocator.Alloc(sizeof(Vector2i), 4);
    if (memory == NULL) {
        return false;
    }
    Vector2i* unit = new (memory) Vector2i(unitX, unitZ);
    m_Units.pushBack(unit);
    return false;
}

} // namespace strcbld
