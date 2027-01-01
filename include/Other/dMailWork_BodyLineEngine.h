#pragma once

#include "decomp.h"
#include "Other/dMailWork.h"
#include "script/dMsgEngine.h"

// RTTI N8MailWork14BodyLineEngineE @ 0x008D4010
// vtable 0x0090C094 (vptr 0x0090C09C), offset_to_top 0, 8 entries
class MailWork::BodyLineEngine : public ::script::MsgEngine
{
public:
    // A pointer to a text of the message; the destructor is empty and out of line (the original calls it).
    struct TagText
    {
        TagText& operator=(const TagText& text)
        {
            pText = text.pText;
            return *this;
        }
        __declspec(noinline) ~TagText();

        const char16* pText;  // 0x0
    };
    ASSERT_SIZE(TagText, 0x04);

    BodyLineEngine(); // ctor candidate(s) 0x006AA7DC, 0x006AAEB8 (unverified)
    virtual ~BodyLineEngine(); // 0x006AAF44 slot 0x00
    // 0x006AAF18 slot 0x04 (deleting dtor)
    virtual void Begin(); // 0x006AAE7C slot 0x08
    virtual bool IsContinue(); // 0x006AAEA4 slot 0x10
    virtual void OnChar(const script::CharInfo* info); // 0x006AAD70 slot 0x14
    virtual void OnTag(const script::Tag* tag); // 0x006AAE54 slot 0x18

    u8 m_Unknown60[0x18];           // 0x60 the members of the engine (not decompiled yet)
    TagText m_CurrentText;          // 0x78
    u8 m_Unknown7C[0x04];           // 0x7C
    bool m_IsFinished;              // 0x80 (a newline or the end of the line: IsContinue stops)
};
ASSERT_SIZE(MailWork::BodyLineEngine, 0x84);
