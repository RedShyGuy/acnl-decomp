// The Thumb part of the game helpers of the area 0x2F.. (Other/dHelpers2F.h; built with -mthumb -mfloat-abi=softfp, see
// CMakeLists.txt).
asm(".eabi_attribute Tag_ABI_VFP_args, 3");

#include "Other/dHelpers2F.h"
#include "Other/dRandomPlacer.h"

#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Item/item_Api.h"
#include "Other/dAddressBook.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvDayChange.h"
#include "Sv/dSvFgBlock.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvPlayerInventory.h"
#include "Sv/dSvShared.h"
#include "Sv/dSvTown.h"
#include "field/dField.h"
#include "field/field_Extern.h"
#include "script/dScriptExtern.h"
#include "stage/stage_Api.h"

namespace {
// (inline) the rank 0..3 of a score: from best (at least best) to worst (below low)
DECOMP_ALWAYS_INLINE u8 GetRank(s32 score, s32 best)
{
    if (score >= best) {
        return 0;
    }
    if (score >= 95) {
        return 1;
    }
    if (score >= 80) {
        return 2;
    }
    return 3;
}
} // namespace

// 0x002FAF88 (Thumb) (name is ours)
void Func2FAF88(TownEvaluation* result)
{
    s32 trash = 0;
    s32 clutter = 0;
    s32 weeds = 0;
    s32 rafflesias = 0;
    s32 flowers = 0;
    s32 trees = 0;
    SvTownMap* map = &GetGardenPlus()->data.townData.townMap;
    for (u32 blockZ = 0; blockZ < 4; blockZ++) {
        for (u32 blockX = 0; blockX < 5; blockX++) {
            SvFgName* item = map->Func2FAECC(blockX, blockZ)->GetFg(0, 0);
            for (u32 z = 0; z < 16; z++) {
                for (u32 x = 0; x < 16; x++, item++) {
                    if (item->IsUsual()) {
                        const item::Kind kind = item->GetKind();
                        if (kind == item::KIND_DUST || kind == item::KIND_BAD_KABU) {
                            trash++;
                        } else if (!item->IsBuried() && kind != item::KIND_SHELL && kind != item::KIND_FRUIT &&
                                   kind != item::KIND_MUSHROOM && kind != item::KIND_MUSH_FTR) {
                            clutter++;
                        }
                    } else if (item->IsFg()) {
                        const u8 fgKind = item->GetFgKind();
                        if (SvFgName::IsFlowerFgKind(fgKind)) {
                            flowers++;
                        } else if (SvFgName::IsGrownTreeFgKind(fgKind)) {
                            trees++;
                        } else if (fgKind == SvFgName::FG_KIND_WILTED_FLOWER) {
                            flowers++;
                        } else if (fgKind == SvFgName::FG_KIND_RAFFLESIA) {
                            if (item->IsName(SvFgName::NAME_RAFFLESIA)) {
                                rafflesias++;
                            }
                        } else if (fgKind == SvFgName::FG_KIND_WEED) {
                            weeds++;
                        }
                    }
                }
            }
        }
    }

    // the items: weeds and items lying around over 10, trash and rafflesias
    s32 itemScore = 100;
    if (weeds > 10) {
        itemScore = itemScore - weeds + 10;
    }
    if (clutter > 10) {
        itemScore = itemScore - clutter + 10;
    }
    if (trash > 0) {
        itemScore -= trash * 3;
    }
    if (rafflesias > 0) {
        itemScore -= rafflesias * 10;
    }
    const u8 itemRank = GetRank(itemScore, 100);
    result->itemScore = itemScore;
    result->itemRank = itemRank;

    // the trees (110..200 are right) and the flowers (over 50, at most 25 more)
    s32 base = 100;
    result->treeState = TownEvaluation::TREE_STATE_OK;
    if (trees > 200) {
        base = base - trees + 200;
        result->treeState = TownEvaluation::TREE_STATE_TOO_MANY;
    } else if (trees < 110) {
        base -= 110 - trees;
        result->treeState = TownEvaluation::TREE_STATE_TOO_FEW;
    }
    if (flowers > 50) {
        if (flowers < 75) {
            base = base + flowers - 50;
        } else {
            base += 25;
        }
    }

    // the structures of the town after Func3149CC (without the public works project being built)
    s32 sumB = 0;
    {
        AddressBook* book = GetAddressBook(ADDRESS_BOOK_VILLAGE);
        const AddressBook::Iterator end = GetAddressBookEnd(book);
        for (AddressBook::Iterator it(book); it != end; ++it) {
            sumB += Func3149CC(it->structure);
        }
        NextPwpAccessor* project = NextPwpAccessor::Get();
        if (project->IsInProgress()) {
            sumB -= Func3149CC(project->GetStrcId());
        }
    }
    const s32 scoreB = sumB + base;
    const u8 rankB = GetRank(scoreB, 101);
    result->scoreB = scoreB;
    result->rankB = rankB;

    // the structures of the town after Func314A90
    s32 sumC = 0;
    {
        AddressBook* book = GetAddressBook(ADDRESS_BOOK_VILLAGE);
        const AddressBook::Iterator end = GetAddressBookEnd(book);
        for (AddressBook::Iterator it(book); it != end; ++it) {
            sumC += Func314A90(it->structure);
        }
        NextPwpAccessor* project = NextPwpAccessor::Get();
        if (project->IsInProgress()) {
            sumC -= Func314A90(project->GetStrcId());
        }
    }
    const s32 scoreC = sumC + 100;
    const u8 rankC = GetRank(scoreC, 100);
    result->scoreC = scoreC;
    result->rankC = rankC;

    // the overall rank
    const u8 rankA = result->itemRank;
    if (rankC == 3) {
        if (rankA == 3 && result->rankB == 3) {
            result->overallRank = 4;
        } else {
            result->overallRank = 3;
        }
    } else if (rankA == 3 || result->rankB == 3) {
        result->overallRank = 3;
    } else if (rankC == 0) {
        if (rankA == 0 && result->rankB == 0) {
            result->overallRank = 0;
        } else {
            result->overallRank = 2;
        }
    } else if (rankA == 0 || result->rankB == 0) {
        result->overallRank = 2;
    } else {
        result->overallRank = 1;
    }
}

