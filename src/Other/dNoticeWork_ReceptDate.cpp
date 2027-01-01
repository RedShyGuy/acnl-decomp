#include "script/dIUiRecept.h"
#include "script/dWordNumDigit.h"
#include "Other/dNoticeWork_ReceptDate.h"
#include "Sv/dSvTown.h"

// ctor address unknown
NoticeWork::ReceptDate::ReceptDate()
{
}

// 0x00600F18 slot 0x00
// 0x001AEC1C slot 0x04 (deleting dtor)
NoticeWork::ReceptDate::~ReceptDate()
{
}

// 0x001AEB98 slot 0x08
void NoticeWork::ReceptDate::GetNumber(script::WordNumDigit* number, s32 digits, u32 index)
{
    const SvDate* date = &m_pMessage->messageDate;
    switch (index) {
    case 0: { const s32 value = date->year; number->Func312CD4(value, 4, 4, 4); break; }
    case 1: { const s32 value = date->month; number->Func312CD4(value, 2, 6, 4); break; }
    case 2: { const s32 value = date->day; number->Func312CD4(value, 2, 6, 4); break; }
    }
}
