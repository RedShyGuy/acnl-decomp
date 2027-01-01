#include "script/dMsgEngine.h"
#include "Other/dMailWork_HeadUpdateEngine.h"
#include "script/dIWord.h"
#include "script/dRenderTag.h"

namespace {
// 0x0075C958
__declspec(noinline) bool IsNewLine(const script::CharInfo* info)
{
    return info->units == '\n';
}

__declspec(noinline) void DestroyTagText(script::TagText* tag)
{
}
} // namespace

// ctor address unknown
MailWork::HeadUpdateEngine::HeadUpdateEngine()
{
}

// 0x006AB160 slot 0x00
// 0x006AB134 (deleting dtor)
MailWork::HeadUpdateEngine::~HeadUpdateEngine()
{
}

// 0x006AB06C slot 0x08
void MailWork::HeadUpdateEngine::Begin()
{
    if (m_CharCount == m_UpdatePos) {
        if (m_IsColorEnabled) {
            script::TagText tag = script::GetRgbaTag(m_Color);
            PushText(&tag.pText, &s_pNoStop);
            DestroyTagText(&tag);
        }
        PushWord(m_pWord);
        if (m_IsColorEnabled) {
            script::TagText tag = script::GetColorTag(0xFFFF);
            PushText(&tag.pText, &s_pNoStop);
            DestroyTagText(&tag);
        }
    } else if (m_IsColorEnabled) {
        script::TagText tag = script::GetRgbaTag(m_Color);
        PushText(&tag.pText, &s_pNoStop);
        DestroyTagText(&tag);
    }
}

// 0x006AB02C slot 0x0C
void MailWork::HeadUpdateEngine::End()
{
}

// 0x006AAF6C slot 0x14
void MailWork::HeadUpdateEngine::OnChar(const script::CharInfo* info)
{
    if (IsNewLine(info)) {
        return;
    }
    script::PutChar(&m_pWrite, &m_pLast, info);
    m_CharCount++;
    if (m_CharCount != m_UpdatePos) {
        return;
    }
    if (m_IsColorEnabled) {
        script::TagText tag = script::GetRgbaTag(m_Color);
        PushText(&tag.pText, &s_pNoStop);
        DestroyTagText(&tag);
    }
    PushWord(m_pWord);
    if (m_IsColorEnabled) {
        script::TagText tag = script::GetColorTag(0xFFFF);
        PushText(&tag.pText, &s_pNoStop);
        DestroyTagText(&tag);
    }
}

// 0x006AB030 slot 0x18
void MailWork::HeadUpdateEngine::OnTag(const script::Tag* tag)
{
    s32 group = tag->group;
    s32 index = tag->index;
    if ((group == 0 && index == 3) || (group == 0xFF && index == 6)) {
        script::PutTag(&m_pWrite, &m_pLast, tag);
    }
}

