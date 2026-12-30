#include "script/dWordRes.h"

namespace script {
// 0x005FDAA8
script::WordRes::WordRes() : WordCPtr(NULL, 0)
{
}

// 0x005FDAC8 slot 0x00
// 0x005FDAC4 slot 0x04 (deleting dtor)
script::WordRes::~WordRes()
{
    // empty (in the original too)
}

// 0x005FDA8C
script::WordRes::WordRes(const char16* text) : WordCPtr(text, SIZE_UNLIMITED)
{
}

} // namespace script
