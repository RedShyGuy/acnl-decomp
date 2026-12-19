#pragma once

#include "decomp.h"
#include "script/dWordPtr.h"

namespace script {
// a word on a buffer of the save data: copies into it drop the tags
// RTTI N6script9WordPtrSvE @ 0x008D3EA0
// vtable 0x0090BC00 (vptr 0x0090BC08), offset_to_top 0, 12 entries
class WordPtrSv : public ::script::WordPtr
{
public:
    // (two copies, both call the WordPtr constructor)
    // 0x005B816C (copy)
    // 0x00308858 (copy)
    DECOMP_EMIT_COPY WordPtrSv(char16* buffer, u32 size) : WordPtr(buffer, size) {} // 0x00605360
    // (names are ours) a word on a character array of the save data, as long as the array; the original has one
    // out-of-line function for each length (those for 9 and 17 fall into the copies 0x00308858/0x005B816C of the
    // constructor above, the one for 11 embeds it)
    WordPtrSv(char16 (&buffer)[9]); // 0x00308854
    WordPtrSv(char16 (&buffer)[11]); // 0x0030827C
    WordPtrSv(char16 (&buffer)[17]); // 0x005B8168
    virtual ~WordPtrSv(); // 0x003082F4 slot 0x00 | slot vf_0x00 of script::WordPtr
    // 0x00605378 slot 0x04 (deleting dtor)
    virtual bool IsSv() const; // 0x0075E140 slot 0x2C

    // (name is ours) the word is copied in (the virtual Copy; out of line, called from the Thumb code)
    void CopyFrom(const IWord& src); // 0x00308298
};
} // namespace script
