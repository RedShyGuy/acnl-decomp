#include "script/dUiMgr.h"
#include "script/dIUiRecept.h"
#include "script/dInsert.h"
#include "script/dStrMgr.h"
#include "script/dUiPhrase.h"
#include "script/dUiSeq.h"
#include "script/dWordRes.h"
#include "time/time_Api.h"
#include "script/dUiMgr_SingletonDisposer_.h"

namespace script {
// 0x0095EEEC
UiMgr* UiMgr::s_pInstance = NULL;
// 0x0095EEF0
UiMgr::SingletonDisposer_* UiMgr::s_pSingletonDisposer = NULL;

// 0x005EB1D4 slot 0x00 (name after sead)
// 0x005EB134 (deleting dtor)
UiMgr::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == UiMgr::s_pSingletonDisposer) {
        UiMgr::s_pSingletonDisposer = NULL;
        UiMgr::s_pInstance->~UiMgr();
        UiMgr::s_pInstance = NULL;
    }
}

// 0x005EB26C (name is ours)
bool UiMgr::ReadWordByLabel(IWord* word, const char* name, const char* label, u32 isColored)
{
    bool result = false;
    WordRes res;
    bool isFound = StrMgr::s_pInstance->FindByLabel(&res, name, label);
    if (isFound) {
        m_System.m_Text.Copy(res);
    } else {
        m_System.m_Text.Clear();
    }
    if (isFound && m_System.m_pSeq->Run(word, &m_System.m_Text, isColored)) {
        result = true;
    }
    return result;
}

// 0x005EB30C (name is ours)
bool UiMgr::ReadWordNumbered(IWord* word, const char* name, u32 number, u32 isColored)
{
    bool result = false;
    WordRes res;
    bool isFound = StrMgr::s_pInstance->FindNumbered(&res, name, number);
    if (isFound) {
        m_System.m_Text.Copy(res);
    } else {
        m_System.m_Text.Clear();
    }
    if (isFound && m_System.m_pSeq->Run(word, &m_System.m_Text, isColored)) {
        result = true;
    }
    return result;
}

// 0x005EB3C8
void UiMgr::Begin(IUiRecept* recept)
{
    m_pRecept = recept;
    m_System.m_pRecept = recept;
    if (recept != NULL) {
        recept->m_pOwner = &m_System;
    }
    m_System.m_Unknown0x10 = 1;
    *m_System.m_pDate = *time::GetCurrentDate();
    Insert* insert = m_System.m_pPhrase->GetInsert();
    if (insert != NULL) {
        insert->Clear();
    }
    m_System.m_Text.Clear();
}

// 0x005EB3AC
void UiMgr::End(IUiRecept*)
{
    IUiRecept* recept = m_System.m_pRecept;
    if (recept != NULL) {
        recept->m_pOwner = NULL;
        m_System.m_pRecept = NULL;
    }
    m_pRecept = NULL;
}

// 0x005EB434
bool UiMgr::ReadWord(IWord* word, const char* label, u32 index, u32 isColored)
{
    bool result = false;
    if (StrMgr::s_pInstance->GetString(&m_System.m_Text, label, index) &&
        m_System.m_pSeq->Run(word, &m_System.m_Text, isColored)) {
        result = true;
    }
    return result;
}

// 0x005EB488
UiPhrase* UiMgr::GetPhrase()
{
    return m_System.m_pPhrase;
}
} // namespace script
