#pragma once

#include "decomp.h"
#include "Other/dMailWork.h"
#include "script/dMsgEngine.h"
#include "nw/ut/ut_Color8.h"

// RTTI N8MailWork16HeadUpdateEngineE @ 0x008D401C
// vtable 0x0090C0BC (vptr 0x0090C0C4), offset_to_top 0, 8 entries
class MailWork::HeadUpdateEngine : public ::script::MsgEngine
{
public:
    HeadUpdateEngine(); // ctor address unknown
    virtual ~HeadUpdateEngine(); // 0x006AB160 slot 0x00
    // 0x006AB134 slot 0x04 (deleting dtor)
    virtual void Begin(); // 0x006AB06C slot 0x08
    virtual void End(); // 0x006AB02C slot 0x0C
    virtual void OnChar(const script::CharInfo* info); // 0x006AAF6C slot 0x14
    virtual void OnTag(const script::Tag* tag); // 0x006AB030 slot 0x18

    const script::IWord* m_pWord; // 0x60 the word inserted at the update position
    bool m_IsColorEnabled;        // 0x64
    nw::ut::Color8 m_Color;       // 0x65 the color tag around the inserted word
    char16* m_pWrite;             // 0x6C
    char16* m_pLast;              // 0x70
    u32 m_UpdatePos;              // 0x74 the character position of the word
    u32 m_CharCount;              // 0x78
};
ASSERT_SIZE(MailWork::HeadUpdateEngine, 0x7C);
