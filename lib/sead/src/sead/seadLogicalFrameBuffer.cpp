#include "sead/seadLogicalFrameBuffer.h"

namespace sead {

// 0x00549FD0 slot 0x08
// 0x00549FCC (deleting dtor)
sead::LogicalFrameBuffer::~LogicalFrameBuffer()
{
    // empty (in the original too)
}

} // namespace sead
