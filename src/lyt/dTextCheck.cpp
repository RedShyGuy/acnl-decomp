#include "lyt/dTextAreaMail.h"

// The check of a text by the UGC filter (lyt::TextCheck, names are ours). IsDone 0x00524B80 and Update 0x00524BF0
// ask ugc::Mgr and are not written yet.

namespace lyt {

// 0x00524BD4 (name is ours)
void TextCheck::Start(script::IWord* text)
{
    m_pStartText = text;
    m_pBeginText = NULL;
    m_Unknown0x8 = 0;
    m_Unknown0x9 = 0;
    m_Unknown0xA = 0;
    m_Result = 0;
}

// 0x00524C44 (name is ours)
void TextCheck::Begin(script::IWord* text)
{
    m_pStartText = NULL;
    m_Unknown0x8 = 1;
    m_Unknown0x9 = 0;
    m_Unknown0xA = 0;
    m_Result = 0;
    m_pBeginText = text;
}

// 0x00524C68 (name is ours)
TextCheck::TextCheck()
    : m_pStartText(NULL), m_pBeginText(NULL), m_Unknown0x8(0), m_Unknown0x9(0), m_Unknown0xA(0), m_Result(0)
{
}

// 0x00524C88 (name is ours)
TextCheck::~TextCheck()
{
    // empty (in the original too)
}

} // namespace lyt
