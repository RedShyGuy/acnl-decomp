#include "script/dIUiRecept.h"
#include "Other/dNoticeWork_ReceptFoot.h"
#include "Sv/dSvTown.h"
#include "script/dWordCPtrSv.h"

// ctor address unknown
NoticeWork::ReceptFoot::ReceptFoot()
{
}

// 0x001AECF0 slot 0x00
// 0x001AECE0 slot 0x04 (deleting dtor)
NoticeWork::ReceptFoot::~ReceptFoot()
{
}

// 0x0031B2E0 (folded)
static script::WordCPtrSv MakeSvWord(const char16 (&word)[9])
{
    return script::WordCPtrSv(word);
}

#pragma thumb

// 0x0011B540
static script::WordCPtrSv MakePlayerNameWord(const SvBulletinBoardMessage* message)
{
    return MakeSvWord(message->playerName);
}

// 0x0011B536
static script::WordCPtrSv MakeTownNameWord(const SvBulletinBoardMessage* message)
{
    return MakeSvWord(message->townName);
}

#pragma arm

// 0x001AEC68 slot 0x50
void NoticeWork::ReceptFoot::GetWord2B4(script::IWord* word, u32)
{
    script::WordCPtrSv text = MakePlayerNameWord(m_pMessage);
    word->Copy(text);
}

// 0x001AEC2C slot 0x54
void NoticeWork::ReceptFoot::GetWord2B8(script::IWord* word, u32)
{
    script::WordCPtrSv text = MakePlayerNameWord(m_pMessage);
    word->Copy(text);
}

// 0x001AECA4 slot 0x58
void NoticeWork::ReceptFoot::GetWord2BC(script::IWord* word, u32)
{
    script::WordCPtrSv text = MakeTownNameWord(m_pMessage);
    word->Copy(text);
}
