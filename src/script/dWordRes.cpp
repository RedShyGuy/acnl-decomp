#include "script/dWordRes.h"

namespace script {
// 0x005FDAA8
script::WordRes::WordRes() : WordCPtr(NULL, 0)
{
}

// 0x005FDAC8 slot 0x00
// 0x005FDAC4 (deleting dtor)
WordRes::~WordRes()
{
    // empty (in the original too)
}
} // namespace script
