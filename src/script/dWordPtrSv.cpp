#include "script/dWordPtrSv.h"

namespace script {
// (9 and 17: ARMCC falls into a copy of the constructor (char16*, u32) that follows directly; GCC embeds it)
// 0x00308854 (name is ours)
WordPtrSv::WordPtrSv(char16 (&buffer)[9]) : WordPtrSv(buffer, 9)
{
}

// 0x0030827C (name is ours)
WordPtrSv::WordPtrSv(char16 (&buffer)[11]) : WordPtrSv(buffer, 11)
{
}

// 0x005B8168 (name is ours)
WordPtrSv::WordPtrSv(char16 (&buffer)[17]) : WordPtrSv(buffer, 17)
{
}

// 0x00308298 (name is ours)
void WordPtrSv::CopyFrom(const IWord& src)
{
    Copy(src);
}

// 0x003082F4 slot 0x00 | slot vf_0x00 of script::WordPtr
// 0x00605378 (deleting dtor)
WordPtrSv::~WordPtrSv()
{
    // empty (in the original too)
}

// 0x0075E140 slot 0x2C
bool WordPtrSv::IsSv() const
{
    return true;
}
} // namespace script
