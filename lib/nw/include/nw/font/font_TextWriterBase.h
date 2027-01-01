#pragma once

#include "decomp.h"
#include "nw/font/font_CharWriter.h"
#include "nw/font/font_Font.h"
#include "nw/font/font_TagProcessorBase.h"
#include "nw/ut/ut_Rect.h"

namespace nw {
namespace font {
// A CharWriter for strings: line feeds and tabs through the tag processor, alignment of the
// lines, a line width limit with wrapping. The class name and the names of the functions are
// from the reference symbols; member names are ours.
template <typename T>
class TextWriterBase : public CharWriter
{
public:
    // the bits of m_DrawFlag (names are ours)
    enum DrawFlag
    {
        HORIZONTAL_ALIGN_LEFT = 0x0,
        HORIZONTAL_ALIGN_CENTER = 0x1,
        HORIZONTAL_ALIGN_RIGHT = 0x2,
        HORIZONTAL_ALIGN_MASK = 0x3,
        HORIZONTAL_ORIGIN_LEFT = 0x00,
        HORIZONTAL_ORIGIN_CENTER = 0x10,
        HORIZONTAL_ORIGIN_RIGHT = 0x20,
        HORIZONTAL_ORIGIN_MASK = 0x30,
        VERTICAL_ORIGIN_TOP = 0x000,
        VERTICAL_ORIGIN_MIDDLE = 0x100,
        VERTICAL_ORIGIN_BOTTOM = 0x200,
        VERTICAL_ORIGIN_BASELINE = 0x300,
        VERTICAL_ORIGIN_MASK = 0x300
    };
    static const int DEFAULT_TAB_WIDTH = 4;

    TextWriterBase();
    ~TextWriterBase();

    // the string at the cursor; the width of the text
    f32 Print(const T* str, int length) const;

    // the height of a line (the line feed of the font and the line space)
    f32 GetLineHeight() const
    {
        const int linefeed = m_pFont != NULL ? m_pFont->GetLineFeed() : 0;
        return m_LineSpace + linefeed * m_ScaleV;
    }

    // the width of a string (on a copy of the writer; name is ours)
    f32 CalcStringWidth(const T* str, int length) const
    {
        nw::ut::Rect rect(0.0f, 0.0f, 0.0f, 0.0f);
        TextWriterBase<T> writer(*this);
        writer.CalcStringRectImpl(&rect, str, length);
        return rect.right - rect.left;
    }

    // the height of a string (on a copy of the writer; name is ours)
    f32 CalcStringHeight(const T* str, int length) const
    {
        nw::ut::Rect rect(0.0f, 0.0f, 0.0f, 0.0f);
        TextWriterBase<T> writer(*this);
        writer.CalcStringRectImpl(&rect, str, length);
        return rect.bottom - rect.top;
    }

    // (inline) the x is set through a reference: ARMCC then keeps it in a VFP register across the call of
    // GetLineHeight in TagProcessorBase::ProcessLinefeed (names are ours)
    void SetCursorX(const f32& x) { m_CursorX = x; }
    void SetCursor(f32 x, f32 y)
    {
        SetCursorX(x);
        m_CursorY = y;
    }

    // the rectangle of a string, calculated on a copy of the writer (name is ours)
    void CalcStringRect(nw::ut::Rect* pRect, const T* str, int length) const
    {
        TextWriterBase<T> writer(*this);
        writer.CalcStringRectImpl(pRect, str, length);
    }

    // (inline; the constants are passed by reference: ARMCC then loads the mask before the flags; name is ours)
    bool IsDrawFlagSet(const u32& mask, const u32& flag) const { return (m_DrawFlag & mask) == flag; }

    f32 PrintImpl(const T* str, int length);
    // the cursor is moved for the origin and the alignment; the width of the text
    f32 AdjustCursor(f32* pX, f32* pY, const T* str, int length);
    f32 CalcLineWidth(const T* str, int length);
    // the rectangle of a line; the string is set behind the line; true: the line was wrapped
    bool CalcLineRectImpl(nw::ut::Rect* pRect, const T** pStr, int length);
    void CalcStringRectImpl(nw::ut::Rect* pRect, const T* str, int length);

    // the processor of strings without one of their own (name is ours)
    static TagProcessorBase<T> s_DefaultTagProcessor;

    f32 m_WidthLimit;                    // 0x4C
    f32 m_CharSpace;                     // 0x50
    f32 m_LineSpace;                     // 0x54
    int m_TabWidth;                      // 0x58 in characters
    u32 m_DrawFlag;                      // 0x5C
    TagProcessorBase<T>* m_pTagProcessor; // 0x60
};

// (the tab and line feed of the tag processors, inline; also used by the processors of the game)
template <typename T>
inline void TagProcessorBase<T>::ProcessTab(PrintContext<T>* pContext)
{
    TextWriterBase<T>* pWriter = pContext->writer;
    const int tabWidth = pWriter->m_TabWidth;
    if (tabWidth > 0) {
        const f32 charWidth = pWriter->m_IsWidthFixed ? pWriter->m_FixedWidth : pWriter->GetFontWidth();
        const f32 dx = pWriter->m_CursorX - pContext->xOrigin;
        const f32 tabPixel = tabWidth * charWidth;
        const int numTab = static_cast<int>(dx / tabPixel) + 1;
        pWriter->m_CursorX = pContext->xOrigin + tabPixel * numTab;
    }
}

template <typename T>
inline void TagProcessorBase<T>::ProcessLinefeed(PrintContext<T>* pContext)
{
    TextWriterBase<T>* pWriter = pContext->writer;
    const f32 x = pContext->xOrigin;
    const f32 y = pWriter->m_CursorY + pWriter->GetLineHeight();
    pWriter->SetCursor(x, y);
}
} // namespace font
} // namespace nw
