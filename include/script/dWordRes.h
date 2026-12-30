#pragma once

#include "decomp.h"
#include "script/dWordCPtr.h"

namespace script {
// a constant text of a message resource (no size: 0x3FFFFFFF characters)
// RTTI N6script7WordResE @ 0x008D3DDC
// vtable 0x0090B694 (vptr 0x0090B69C), offset_to_top 0, 12 entries
class WordRes : public ::script::WordCPtr
{
public:
    static const u32 SIZE_UNLIMITED = 0x3FFFFFFF;

    // (defined in the .cpp: the original calls it everywhere)
    WordRes(); // 0x005FDAA8
    explicit WordRes(const char16* text); // 0x005FDA8C
    // (empty and out of line: the other files call it, armlink replaced the calls by nops)
    virtual ~WordRes(); // 0x005FDAC8 slot 0x00
};
} // namespace script
