// The secret storage and the dressers of the players (SvSecretStorage; names are ours).

#include "Ac/dAcFtr.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Other/dAddressBook.h"
#include "Other/dHelpers31.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvShared.h"
#include "script/dIWord.h"

// 0x006CD864
SvFgName Func6CD864(SvFgName* dressers, u32 holder, u32 page, u32 slot, const SvFgName* item)
{
    SvFgName* entry = &dressers[(holder * 6 + page) * 10 + slot];
    SvFgName old(*entry);
    *entry = *item;
    return old;
}

// 0x006CDAC0
SvFgName SvSecretStorage::Func6CDAC0(u32 holder, u32 page, u32 slot, const SvFgName* item)
{
    SvFgName* entry = &storageItems[(holder * 9 + page) * 10 + slot];
    SvFgName old(*entry);
    *entry = *item;
    return old;
}

// (the item of a slot of a page of a holder of the dressers: three holders of six pages of ten items)
// 0x0076FEE0
const SvFgName* Func76FEE0(const SvFgName* dressers, u32 a, u32 b, u32 c)
{
    return &dressers[(a * 6 + b) * 10 + c];
}

// 0x0076FEF8 (name is ours; a copy of a header inline function in the original, no caller in code.bin)
// the number of empty slots of the dressers (180 items)
u32 CountEmptyDresserSlots(const SvFgName* dressers)
{
    u32 count = 0;
    for (u32 i = 0; i < 180; i++) {
        if (dressers[i].IsEmpty()) {
            count++;
        }
    }
    return count;
}
