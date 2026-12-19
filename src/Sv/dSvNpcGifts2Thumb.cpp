// The Thumb helpers of the replies of the villagers to the letters of a player (Sv/dSvNpcGifts2.h; all names are ours).

#include "Sv/dSvNpcGifts2.h"

#include "Bs/dBsNpcMgrExtern.h"
#include "Item/item_Api.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvNpcDay.h"
#include "script/dScriptExtern.h"

// 0x001141A4 (name is ours)
void ClearPlayerLetters(SvNpcPlayerLetter* letters)
{
    letters[0].SetWord(g_Unknown88FC64.GetWord());
    letters[1].SetWord(g_Unknown88FC64.GetWord());
    letters[2].SetWord(g_Unknown88FC64.GetWord());
    letters[3].SetWord(g_Unknown88FC64.GetWord());
}

// 0x00105D08 (name is ours)
SvFgName PickReplyPresent(const SvFgName* exclude)
{
    SvFgNameSet set;
    const s32 value = static_cast<s32>(Func2FF638(100));
    if (value < 35) {
        set.AddOfKind(item::KIND_DUMMY_FTR, SvFgNameSet::PICK_BY_SHARE, false);
    } else if (value < 55) {
        set.AddOfKind(item::KIND_DUMMY_WALL, SvFgNameSet::PICK_BY_SHARE, false);
    } else if (value < 75) {
        set.AddOfKind(item::KIND_CARPET, SvFgNameSet::PICK_BY_SHARE, false);
    } else if (value < 90) {
        set.AddOfKind(item::KIND_TOPS, item::GROUP_CLOTHES, false);
    } else {
        set.AddOfKind(item::KIND_FRUIT, 0, false);
    }
    if (!exclude->IsEmpty()) {
        RemoveFgName(&set, exclude);
    }
    return PickFgName(&set);
}
