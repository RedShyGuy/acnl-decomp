#include "script/dMsgEngine.h"
#include "Other/dMailWork_BodyLineEngine.h"

namespace {
__declspec(noinline) MailWork::BodyLineEngine::TagText GetCurrentText(const script::MsgEngine* pEngine);
}

// ctor candidate(s) 0x006AA7DC, 0x006AAEB8 (unverified)
MailWork::BodyLineEngine::BodyLineEngine()
{
}

// 0x006AAF44 slot 0x00
// 0x006AAF18 (deleting dtor)
MailWork::BodyLineEngine::~BodyLineEngine()
{
}

// 0x006AAE7C slot 0x08
void MailWork::BodyLineEngine::Begin()
{
    m_CurrentText = GetCurrentText(this);
}

// 0x006AAEA4 slot 0x10
bool MailWork::BodyLineEngine::IsContinue()
{
    return !m_IsFinished;
}

// 0x006AAD70 slot 0x14
void MailWork::BodyLineEngine::OnChar(const script::CharInfo*)
{
}

// 0x006AAE54 slot 0x18
void MailWork::BodyLineEngine::OnTag(const script::Tag*)
{
    m_CurrentText = GetCurrentText(this);
}


namespace {
// 0x0075DD5C
__declspec(noinline) MailWork::BodyLineEngine::TagText GetCurrentText(const script::MsgEngine* pEngine)
{
    MailWork::BodyLineEngine::TagText text;
    text.pText = pEngine->m_pCur;
    return text;
}
} // namespace

MailWork::BodyLineEngine::TagText::~TagText()
{
}
