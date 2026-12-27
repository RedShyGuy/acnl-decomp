#pragma once

#include "decomp.h"
#include "script/dWordCPtr.h"

namespace script {
// a constant text of the save data
// RTTI N6script10WordCPtrSvE @ 0x008D3768
// vtable 0x00909CC0 (vptr 0x00909CC8), offset_to_top 0, 12 entries
class WordCPtrSv : public ::script::WordCPtr
{
public:
    WordCPtrSv(const char16* word, u32 size); // 0x005D914C (name is ours)
    // (name is ours) a constant word on a character array of 9 characters of the save data (like the array
    // constructors of WordPtrSv; the original falls into the copy 0x00756D70 of the constructor above; no caller in
    // code.bin is known)
    WordCPtrSv(const char16 (&word)[9]); // 0x00756D6C
    virtual ~WordCPtrSv(); // 0x005D9168 slot 0x00
    // 0x005D9164 slot 0x04 (deleting dtor)
    virtual bool IsSv() const; // 0x0075B9FC slot 0x2C
};
} // namespace script
