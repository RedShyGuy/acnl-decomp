#include "script/dIWord.h"

namespace script {
// 0x005EB0A0 slot 0x24
WordInfo* IWord::GetInfo()
{
    return NULL;
}

// 0x005EB110 (name is ours)
void IWord::ClearText()
{
    Clear();
}

// 0x0075C8BC slot 0x28
const WordInfo* IWord::GetInfo() const
{
    return NULL;
}

// 0x0075C8C4 slot 0x2C
bool IWord::IsSv() const
{
    return false;
}

// 0x0075C908
bool IWord::IsEmpty() const
{
    const char16* text = GetWord();
    u32 size = GetSize();
    bool isEmpty = true;
    if (text != NULL && size != 0 && *text != 0) {
        isEmpty = false;
    }
    return isEmpty;
}

// 0x0075C7B4
u32 IWord::GetLength() const
{
    u32 size = GetSize();
    const char16* text = GetWord();
    s32 count = (text + size - 1) - text + 1;
    u32 length = 0;
    for (s32 i = 1; i < count && *text != 0; i++, text++) {
        length++;
    }
    return length;
}
} // namespace script
