#pragma once

#include "decomp.h"
#include "script/dWordPtr.h"
#include <string.h>

class SvFgName;

namespace script {
// the additional data of the fixed words (libgarden: WordFix::Info with color, begin, buf; values as the code sets them)
struct WordInfo
{
    WordInfo(); // 0x005F56CC
    // empty and out of line: the destructors of the WordFix instances call it, armlink replaced the calls by
    // nop and removed its body (no address)
    ~WordInfo();

    WordInfo& operator=(const WordInfo& info); // 0x005F565C
    void Reset(); // 0x005F56AC (name is ours)
    void SetColor(u8 color); // 0x005F56C4 (name is ours)

    // the inflection of the word from its tag 14/0 (InflectEngine); the grammar tags of SeqEngine use it
    u8 color;   // 0x0 the grammatical gender (GENDER tags: 1, 2, 3 select the 1st, 2nd, 3rd form; 4 by default = unknown)
    s32 begin;  // 0x4 the article of the ARTICLE tags of kind 1 (index of STR_Article; -1 by default)
    s32 buf;    // 0x8 the article of kind 2 (-1 by default)
};
ASSERT_SIZE(WordInfo, 0xC);

// a word with a buffer of N characters (names after libgarden; the constructor has copies in the template area
// for some sizes, the other users have it inline). Instances found in the binary: 1, 2, 4, 8-22, 24, 25, 29, 30,
// 32, 33, 36, 38, 40, 41, 45, 50, 57, 60, 64, 65, 69, 70, 75, 85, 94, 100, 109, 111, 120, 128, 188, 193, 197, 256,
// 350, 400, 450, 512, 1536.
template <u32 N>
class WordFix : public WordPtr
{
public:
    WordFix() : WordPtr(m_Buffer, N)
    {
        std::memset(m_Buffer, 0, sizeof(m_Buffer));
        char16* p = m_Buffer;
        u32 i = N;
        do {
            *p++ = WORD_NULL_CHAR;
        } while (--i != 0);
    }
    // the name of an item (only WordFix<33>; the same code as SvFgName::GetName, armlink folded the two: the
    // callers of the constructor take the word from r0)
    WordFix(const ::SvFgName& item, void* myDesign);
    virtual ~WordFix() {}
    virtual void Copy(const IWord& src)
    {
        WordPtr::Copy(src);
        const WordInfo* info = src.GetInfo();
        if (info != NULL) {
            m_Info = *info;
        } else {
            m_Info.Reset();
        }
    }
    virtual void Clear()
    {
        WordPtr::Clear();
        m_Info.Reset();
    }
    virtual WordInfo* GetInfo() { return &m_Info; }
    virtual const WordInfo* GetInfo() const { return &m_Info; }

    WordInfo m_Info;        // 0x0C
    char16 m_Buffer[N];     // 0x18
};
// the sizes whose constructor the original calls (a copy in the template area); the others have it inline
template <>
WordFix<4u>::WordFix();
template <>
WordFix<9u>::WordFix();
template <>
WordFix<11u>::WordFix();
template <>
WordFix<12u>::WordFix();
template <>
WordFix<13u>::WordFix();
template <>
WordFix<20u>::WordFix();
template <>
WordFix<21u>::WordFix();
template <>
WordFix<22u>::WordFix();
template <>
WordFix<33u>::WordFix();
template <>
WordFix<36u>::WordFix();
template <>
WordFix<45u>::WordFix();
template <>
WordFix<50u>::WordFix();
template <>
WordFix<60u>::WordFix();
template <>
WordFix<64u>::WordFix();
template <>
WordFix<70u>::WordFix();
template <>
WordFix<109u>::WordFix();
template <>
WordFix<33u>::WordFix(const ::SvFgName& item, void* myDesign); // 0x002FEA78
} // namespace script
