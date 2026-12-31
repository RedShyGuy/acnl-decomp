#pragma once

#include "decomp.h"
#include "script/dInsert.h"
#include "script/dPhrase.h"
#include "script/dPhraseWords.h"
#include "script/dSeqEngine.h"

// The inserted words the tag handlers of the engines derived from SeqEngine share (names are ours, after the slots of
// Insert). The compiler inlined these; the larger ones have their own functions (dSeqEngine_Helpers.cpp).

namespace script {
// a word with the frame of the engine
inline void SeqEngine::InsertWord(InsertFrame& frame, const IWord* word, const Tag* tag)
{
    InsertFrame& target = frame;
    target.InsertWord(word, tag);
}

inline void SeqEngine::InsertWordEx(InsertFrame& frame, const IWord* word, const Tag* tag)
{
    InsertFrame& target = frame;
    target.InsertWordEx(word, tag);
}

inline void SeqEngine::InsertTag5_0(Phrase* phrase, const Tag* tag, u32 isColor)
{
    InsertFrame& frame = m_Frame;
    if (isColor) {
        frame.color = 3;
    }
    frame.InsertWord(phrase->GetTag5_0(), tag);
}

inline void SeqEngine::InsertTag5_1(Phrase* phrase, const Tag* tag, u32 isColor)
{
    InsertFrame& frame = m_Frame;
    if (isColor) {
        frame.color = 4;
    }
    frame.InsertWord(phrase->GetTag5_1(), tag);
}

inline void SeqEngine::InsertTag5_2(Phrase* phrase, const Tag* tag, u32 isColor)
{
    InsertFrame& frame = m_Frame;
    if (isColor) {
        frame.color = 4;
    }
    frame.InsertWord(phrase->GetTag5_2(), tag);
}

inline void SeqEngine::InsertTag5_3(Phrase* phrase, const Tag* tag, u32 isColor)
{
    InsertFrame& frame = m_Frame;
    if (isColor) {
        frame.color = 4;
    }
    frame.InsertWord(phrase->GetTag5_3(), tag);
}

inline void SeqEngine::InsertTag5_5(Phrase* phrase, const Tag* tag, u32 isColor)
{
    InsertFrame& frame = m_Frame;
    if (isColor) {
        frame.color = 1;
    }
    frame.InsertWord(phrase->GetTag5_5(), tag);
}

inline void SeqEngine::InsertTag5_6(Phrase* phrase, const Tag* tag, u32 isColor)
{
    InsertFrame& frame = m_Frame;
    if (isColor) {
        frame.color = 1;
    }
    frame.InsertWord(phrase->GetTag5_6(), tag);
}

inline void SeqEngine::InsertTag5_36(Phrase* phrase, const Tag* tag, u32 isColor)
{
    InsertFrame& frame = m_Frame;
    if (isColor) {
        frame.color = 3;
    }
    frame.InsertWord(phrase->GetTag5_36(), tag);
}

inline void SeqEngine::InsertTag17_5(Phrase* phrase, const Tag* tag, u32 isColor)
{
    InsertFrame& frame = m_Frame;
    if (isColor) {
        frame.color = 2;
    }
    frame.InsertWord(phrase->GetTag17_5(), tag);
}

inline void SeqEngine::InsertTag0_4(Phrase* phrase, const Tag* tag, u32 isColor)
{
    InsertFrame& frame = m_Frame;
    if (isColor) {
        frame.color = 2;
    }
    frame.InsertWord(phrase->GetTag0_4(), tag);
}

inline void SeqEngine::InsertTag17_8(Phrase* phrase, const Tag* tag, u32 isColor)
{
    InsertFrame& frame = m_Frame;
    if (isColor) {
        frame.color = 2;
    }
    frame.InsertWord(phrase->GetTag17_8(), tag);
}

inline void SeqEngine::InsertTag5_32(Phrase* phrase, const Tag* tag, u32 kind, u32 isColor)
{
    InsertFrame& frame = m_Frame;
    if (isColor) {
        frame.color = 2;
    }
    frame.InsertWord(phrase->GetTag5_32(kind), tag);
}
} // namespace script
