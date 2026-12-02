#include "Bs/dBsMenuInputComment.h"

#include "Bs/dBsSkb.h"
#include "Other/dProcMgr.h"
#include "script/dWordCPtr.h"
#include "script/dWordPtr.h"
#include "script/dWordPtrSv.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"
#include "sys/dSwkbd.h"
#include "sys/dTextManager.h"

namespace {
// m_Step
const s32 STEP_OUT = 1;
} // namespace

// 0x009509EA
u8 BsMenuInputComment::s_IsOpen;

// 0x007F1088
template oml::framework::Process* oml::framework::Process::Create<BsMenuInputComment>();

// 0x002DA1E8 slot 0x0C
oml::framework::Result BsMenuInputComment::Initialize()
{
    sys::KeyboardParam& param = sys::g_KeyboardParam;
    param._unknown0x004 = 1;
    param._unknown0x115[5] = 0;
    param._unknown0x115[7] = 1;
    param.acceptMode = 2;
    param.maxLength = TEXT_LENGTH_MAX;
    param.flags = sys::KeyboardParam::FLAG_CHECK_NUMBERS;
    param.isNewlineAllowed = false;
    param.isFullWidthMask = false;
    sys::g_KeyboardKind = sys::KEYBOARD_KIND_COMMENT;
    m_Text.clear();
    sys::g_pInitialText = NULL;
    sys::g_pTextBuffer = const_cast<wchar_t*>(m_Text.getCString());
    sys::g_IsBufferOwned = false;
    // the old comment is the initial text
    {
        script::WordPtr comment(reinterpret_cast<char16*>(const_cast<wchar_t*>(m_Comment.getCString())), TEXT_SIZE);
        script::WordPtrSv tpcText(SvGetCurrentPlayer()->tpcText, TEXT_SIZE);
        static_cast<script::IWord&>(comment).Copy(tpcText);
        sys::g_pInitialText = const_cast<wchar_t*>(m_Comment.getCString());
        m_pSkb = static_cast<BsSkb*>(ProcMgr::Create(PROC_BS_SKB, this, 0, PROC_TYPE_BASE));
        s_IsOpen = 1;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DA354 slot 0x24
oml::framework::Result BsMenuInputComment::Calc()
{
    if (m_Step == STEP_OUT) {
        if (BsSkb::s_pInstance == NULL) {
            Stop();
        }
        return oml::framework::RESULT_SUCCESS;
    }
    if (!sys::g_IsFinished) {
        return oml::framework::RESULT_SUCCESS;
    }
    switch (sys::g_KeyboardParam.result) {
    case sys::KEYBOARD_RESULT_OK: {
        // the new comment into the player
        const script::WordCPtr text(reinterpret_cast<const char16*>(m_Text.getCString()), TEXT_SIZE);
        script::WordPtrSv tpcText(SvGetCurrentPlayer()->tpcText, TEXT_SIZE);
        static_cast<script::IWord&>(tpcText).Copy(text);
        sys::g_pTextManager->CommitAll(true);
        sys::SetFinished(false, sys::KEYBOARD_RESULT_NONE);
        m_pSkb->OnClose();
        m_Step++;
        break;
    }
    case sys::KEYBOARD_RESULT_CANCEL:
        m_pSkb->OnClose();
        m_Step++;
        break;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DA4B0 slot 0x18
oml::framework::Result BsMenuInputComment::Finalize()
{
    m_pSkb = NULL;
    s_IsOpen = 0;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002DA4CC
BsMenuInputComment::BsMenuInputComment() : m_pSkb(NULL), m_Step(0)
{
}

// 0x002DA588 slot 0x00
// 0x002DA56C (deleting dtor)
BsMenuInputComment::~BsMenuInputComment()
{
    // (only the members are destroyed)
}
