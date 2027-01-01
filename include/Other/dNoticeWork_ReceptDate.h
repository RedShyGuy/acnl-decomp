#pragma once

#include "decomp.h"
#include "Other/dNoticeWork.h"
#include "script/dIUiRecept.h"

struct SvBulletinBoardMessage;

// RTTI N10NoticeWork10ReceptDateE @ 0x008CD840
// vtable 0x008FA984 (vptr 0x008FA98C), offset_to_top 0, 39 entries
class NoticeWork::ReceptDate : public ::script::IUiRecept
{
public:
    ReceptDate(); // ctor address unknown
    virtual ~ReceptDate(); // 0x00600F18 slot 0x00
    // 0x001AEC1C slot 0x04 (deleting dtor)
    virtual void GetNumber(script::WordNumDigit* number, s32 digits, u32 index); // 0x001AEB98 slot 0x08

    SvBulletinBoardMessage* m_pMessage; // 0x08
};
ASSERT_OFFSET(NoticeWork::ReceptDate, m_pMessage, 0x08);
ASSERT_SIZE(NoticeWork::ReceptDate, 0x0C);
