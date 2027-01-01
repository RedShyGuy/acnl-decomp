#pragma once

#include "decomp.h"
#include "Other/dNoticeWork.h"
#include "script/dIUiRecept.h"

struct SvBulletinBoardMessage;

// RTTI N10NoticeWork10ReceptFootE @ 0x008CD84C
// vtable 0x008FAA28 (vptr 0x008FAA30), offset_to_top 0, 39 entries
class NoticeWork::ReceptFoot : public ::script::IUiRecept
{
public:
    ReceptFoot(); // ctor address unknown
    virtual ~ReceptFoot(); // 0x001AECF0 slot 0x00
    // 0x001AECE0 slot 0x04 (deleting dtor)
    virtual void GetWord2B4(script::IWord* word, u32 index); // 0x001AEC68 slot 0x50
    virtual void GetWord2B8(script::IWord* word, u32 index); // 0x001AEC2C slot 0x54
    virtual void GetWord2BC(script::IWord* word, u32 index); // 0x001AECA4 slot 0x58

    SvBulletinBoardMessage* m_pMessage; // 0x08
};
ASSERT_OFFSET(NoticeWork::ReceptFoot, m_pMessage, 0x08);
ASSERT_SIZE(NoticeWork::ReceptFoot, 0x0C);
