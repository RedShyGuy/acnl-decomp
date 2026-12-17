#include "Sv/dSvPlayer.h"

#include "Other/dRegion.h"
#include "script/dScriptExtern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"

// The Dream Address of a player (the code 0x006F0728..0x006F088C; all names are ours).

// 0x006F0728 (name is ours)
void SvDreamAddress::ClearIsSet()
{
    flags &= ~FLAG_IS_SET;
}

// 0x006F0738 (name is ours)
void SvDreamAddress::Set(u64 code, bool isResetPart3)
{
    flags |= FLAG_IS_SET;
    if (this->code != code) {
        this->code = code;
        if (isResetPart3) {
            dcPart3 = 0;
        }
    }
}

// 0x006F077C (name is ours)
SvDreamAddress& SvDreamAddress::operator=(const SvDreamAddress& other)
{
    code = other.code;
    dcPart3 = other.dcPart3;
    flags = other.flags;
    return *this;
}

// 0x006F0798 (name is ours)
void SvDreamAddress::InitPart3()
{
    u32 high;
    switch (GetGardenPlus()->data.townData.region >> 4) {
    case REGION_INDEX_JAPAN:
        high = GetRandom(3) + 1;
        break;
    case REGION_INDEX_AMERICAS:
        high = GetRandom(2) + 4;
        break;
    case REGION_INDEX_EUROPE:
        high = GetRandom(2) + 6;
        break;
    case REGION_INDEX_KOREA:
        high = 8;
        break;
    default:
        high = 9;
        break;
    }
    dcPart3 = (GetRandom(6) + 10) | (high << 4);
}

// 0x006F082C (name is ours)
void SvDreamAddress::Clear()
{
    code = 0;
    dcPart3 = 0;
    flags = 0;
}

// 0x006F0844 (name is ours)
SvDreamAddress::SvDreamAddress(const SvU64& address, bool isSet)
{
    code = address & 0xFFFFFFFFFFull;
    dcPart3 = static_cast<u8>(address >> 40);
    flags = 0;
    if (isSet) {
        flags = FLAG_IS_SET;
    }
}

// 0x006F0874 (name is ours)
SvDreamAddress::SvDreamAddress()
{
    code = 0;
    dcPart3 = 0;
    flags = 0;
}

// 0x006F088C (name is ours)
SvDreamAddress::~SvDreamAddress()
{
    // empty (in the original too)
}
