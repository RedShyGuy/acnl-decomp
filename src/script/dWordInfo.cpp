#include "script/dWordFix.h"

// The functions of WordInfo (name of the file is ours). The original calls them from everywhere, also from the
// WordFix instances (none of them is inlined): they had a file of their own.

namespace script {
// 0x005F56CC (name is ours)
WordInfo::WordInfo() : color(4), begin(-1), buf(-1)
{
}

// (no address: armlink removed it and replaced its calls by nop)
WordInfo::~WordInfo()
{
    // empty (in the original too)
}

// (the whole 12 bytes with the padding byte: the original copies them as a block)
// 0x005F565C (name is ours)
WordInfo& WordInfo::operator=(const WordInfo& info)
{
    std::memcpy(this, &info, sizeof(*this));
    return *this;
}

// 0x005F56AC (name is ours)
void WordInfo::Reset()
{
    color = 4;
    begin = -1;
    buf = -1;
}

// 0x005F56C4 (name is ours)
void WordInfo::SetColor(u8 c)
{
    color = c;
}

// The instances of WordFix that the original made in this file: their constructors, Copy and Clear have the
// functions of WordInfo inline (the other sizes call them, dWordFix.cpp).

// 0x0081E1C0 slot 0x00
// 0x0081E1B0 (deleting dtor)
template script::WordFix<1u>::~WordFix();
// 0x0081E13C slot 0x14
template void script::WordFix<1u>::Copy(const IWord& src);
// 0x0081E18C slot 0x1C
template void script::WordFix<1u>::Clear();
// 0x0081E134 slot 0x24
template WordInfo* script::WordFix<1u>::GetInfo();
// 0x0082DAA8 slot 0x28
template const WordInfo* script::WordFix<1u>::GetInfo() const;

// 0x0081E814 slot 0x00
// 0x0081E804 (deleting dtor)
template script::WordFix<2u>::~WordFix();
// 0x0081E790 slot 0x14
template void script::WordFix<2u>::Copy(const IWord& src);
// 0x0081E7E0 slot 0x1C
template void script::WordFix<2u>::Clear();
// 0x0081E788 slot 0x24
template WordInfo* script::WordFix<2u>::GetInfo();
// 0x0082DAE8 slot 0x28
template const WordInfo* script::WordFix<2u>::GetInfo() const;

// 0x0081DABC
template <>
WordFix<13u>::WordFix() : WordPtr(m_Buffer, 13)
{
    std::memset(m_Buffer, 0, sizeof(m_Buffer));
    char16* p = m_Buffer;
    u32 i = 13;
    do {
        *p++ = WORD_NULL_CHAR;
    } while (--i != 0);
}
// 0x0081DB34 slot 0x00
// 0x0081DB24 (deleting dtor)
template script::WordFix<13u>::~WordFix();
// 0x0081DA48 slot 0x14
template void script::WordFix<13u>::Copy(const IWord& src);
// 0x0081DA98 slot 0x1C
template void script::WordFix<13u>::Clear();
// 0x0081DA40 slot 0x24
template WordInfo* script::WordFix<13u>::GetInfo();
// 0x0082DA50 slot 0x28
template const WordInfo* script::WordFix<13u>::GetInfo() const;

// 0x0081DE28 slot 0x00
// 0x0081DE18 (deleting dtor)
template script::WordFix<17u>::~WordFix();
// 0x0081DDA4 slot 0x14
template void script::WordFix<17u>::Copy(const IWord& src);
// 0x0081DDF4 slot 0x1C
template void script::WordFix<17u>::Clear();
// 0x0081DD9C slot 0x24
template WordInfo* script::WordFix<17u>::GetInfo();
// 0x0082DA78 slot 0x28
template const WordInfo* script::WordFix<17u>::GetInfo() const;

// 0x0081E470
template <>
WordFix<22u>::WordFix() : WordPtr(m_Buffer, 22)
{
    std::memset(m_Buffer, 0, sizeof(m_Buffer));
    char16* p = m_Buffer;
    u32 i = 22;
    do {
        *p++ = WORD_NULL_CHAR;
    } while (--i != 0);
}
// 0x0081E4FC slot 0x00
// 0x0081E4EC (deleting dtor)
template script::WordFix<22u>::~WordFix();
// 0x0081E3FC slot 0x14
template void script::WordFix<22u>::Copy(const IWord& src);
// 0x0081E44C slot 0x1C
template void script::WordFix<22u>::Clear();
// 0x0081E3F4 slot 0x24
template WordInfo* script::WordFix<22u>::GetInfo();
// 0x0082DAC0 slot 0x28
template const WordInfo* script::WordFix<22u>::GetInfo() const;

// 0x0081E778 slot 0x00
// 0x0081E768 (deleting dtor)
template script::WordFix<29u>::~WordFix();
// 0x0081E6F4 slot 0x14
template void script::WordFix<29u>::Copy(const IWord& src);
// 0x0081E744 slot 0x1C
template void script::WordFix<29u>::Clear();
// 0x0081E6EC slot 0x24
template WordInfo* script::WordFix<29u>::GetInfo();
// 0x0082DAE0 slot 0x28
template const WordInfo* script::WordFix<29u>::GetInfo() const;

// 0x0081EB68
template <>
WordFix<36u>::WordFix() : WordPtr(m_Buffer, 36)
{
    std::memset(m_Buffer, 0, sizeof(m_Buffer));
    char16* p = m_Buffer;
    u32 i = 36;
    do {
        *p++ = WORD_NULL_CHAR;
    } while (--i != 0);
}
// 0x0081EBDC slot 0x00
// 0x0081EBCC (deleting dtor)
template script::WordFix<36u>::~WordFix();
// 0x0081EAF4 slot 0x14
template void script::WordFix<36u>::Copy(const IWord& src);
// 0x0081EB44 slot 0x1C
template void script::WordFix<36u>::Clear();
// 0x0081EAEC slot 0x24
template WordInfo* script::WordFix<36u>::GetInfo();
// 0x0082DB10 slot 0x28
template const WordInfo* script::WordFix<36u>::GetInfo() const;

// 0x0081EF64
template <>
WordFix<45u>::WordFix() : WordPtr(m_Buffer, 45)
{
    std::memset(m_Buffer, 0, sizeof(m_Buffer));
    char16* p = m_Buffer;
    u32 i = 45;
    do {
        *p++ = WORD_NULL_CHAR;
    } while (--i != 0);
}
// 0x0081EFDC slot 0x00
// 0x0081EFCC (deleting dtor)
template script::WordFix<45u>::~WordFix();
// 0x0081EEF0 slot 0x14
template void script::WordFix<45u>::Copy(const IWord& src);
// 0x0081EF40 slot 0x1C
template void script::WordFix<45u>::Clear();
// 0x0081EEE8 slot 0x24
template WordInfo* script::WordFix<45u>::GetInfo();
// 0x0082DB40 slot 0x28
template const WordInfo* script::WordFix<45u>::GetInfo() const;

// 0x0081F2F0 slot 0x00
// 0x0081F2E0 (deleting dtor)
template script::WordFix<57u>::~WordFix();
// 0x0081F26C slot 0x14
template void script::WordFix<57u>::Copy(const IWord& src);
// 0x0081F2BC slot 0x1C
template void script::WordFix<57u>::Clear();
// 0x0081F264 slot 0x24
template WordInfo* script::WordFix<57u>::GetInfo();
// 0x0082DB60 slot 0x28
template const WordInfo* script::WordFix<57u>::GetInfo() const;

// 0x0081F824 slot 0x00
// 0x0081F814 (deleting dtor)
template script::WordFix<85u>::~WordFix();
// 0x0081F7A0 slot 0x14
template void script::WordFix<85u>::Copy(const IWord& src);
// 0x0081F7F0 slot 0x1C
template void script::WordFix<85u>::Clear();
// 0x0081F798 slot 0x24
template WordInfo* script::WordFix<85u>::GetInfo();
// 0x0082DB98 slot 0x28
template const WordInfo* script::WordFix<85u>::GetInfo() const;

// 0x0081D570
template <>
WordFix<109u>::WordFix() : WordPtr(m_Buffer, 109)
{
    std::memset(m_Buffer, 0, sizeof(m_Buffer));
    char16* p = m_Buffer;
    u32 i = 109;
    do {
        *p++ = WORD_NULL_CHAR;
    } while (--i != 0);
}
// 0x0081D5E8 slot 0x00
// 0x0081D5D8 (deleting dtor)
template script::WordFix<109u>::~WordFix();
// 0x0081D4FC slot 0x14
template void script::WordFix<109u>::Copy(const IWord& src);
// 0x0081D54C slot 0x1C
template void script::WordFix<109u>::Clear();
// 0x0081D4F4 slot 0x24
template WordInfo* script::WordFix<109u>::GetInfo();
// 0x0082DA18 slot 0x28
template const WordInfo* script::WordFix<109u>::GetInfo() const;

// 0x0081ECF8 slot 0x00
// 0x0081ECE8 (deleting dtor)
template script::WordFix<400u>::~WordFix();
// 0x0081EC74 slot 0x14
template void script::WordFix<400u>::Copy(const IWord& src);
// 0x0081ECC4 slot 0x1C
template void script::WordFix<400u>::Clear();
// 0x0081EC6C slot 0x24
template WordInfo* script::WordFix<400u>::GetInfo();
// 0x0082DB20 slot 0x28
template const WordInfo* script::WordFix<400u>::GetInfo() const;

// 0x0081DC70 slot 0x00
// 0x0081DC60 (deleting dtor)
template script::WordFix<1536u>::~WordFix();
// 0x0081DBEC slot 0x14
template void script::WordFix<1536u>::Copy(const IWord& src);
// 0x0081DC3C slot 0x1C
template void script::WordFix<1536u>::Clear();
// 0x0081DBE4 slot 0x24
template WordInfo* script::WordFix<1536u>::GetInfo();
// 0x0082DA60 slot 0x28
template const WordInfo* script::WordFix<1536u>::GetInfo() const;
} // namespace script
