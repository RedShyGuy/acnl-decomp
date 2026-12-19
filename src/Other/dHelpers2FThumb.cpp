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
            SvFgName* item = Func2FAECC(map, blockX, blockZ)->GetFg(0, 0);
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
        void* project = Func30CEDC();
        if (Func314A50(project)) {
            sumB -= Func3149CC(Func302704(project));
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
        void* project = Func30CEDC();
        if (Func314A50(project)) {
            sumC -= Func314A90(Func302704(project));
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

// 0x002FB714 (Thumb) (name is ours)
void SpoilAllTurnips()
{
    ForEachTownItem(SpoilTownTurnip, NULL);
    ForEachIslandItem(SpoilTownTurnip, NULL);
    const SvFgName spoiled(SvFgName::NAME_SPOILED_TURNIPS);
    SvPlayerData* players = &GetGardenData()->players;
    for (u32 i = 0; i < 4; i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (!player->playerInfo.IsValid()) {
            continue;
        }
        for (u32 slot = 0; slot < 16; slot++) {
            if (player->inventory.GetItem(slot)->GetKind() == item::KIND_KABU) {
                Func2BFF98(&player->inventory, slot, &spoiled, 0, 1);
            }
        }
        for (u32 index = 0; index < 40; index++) {
            if (Func720E88(player->islandBox, index)->GetKind() == item::KIND_KABU) {
                Func2D4FA4(player->islandBox, index, spoiled);
            }
        }
        for (u32 holder = 0; holder < 3; holder++) {
            for (u32 page = 0; page < 6; page++) {
                for (u32 slot = 0; slot < 10; slot++) {
                    if (Func76FEE0(player->dressers, holder, page, slot)->GetKind() == item::KIND_KABU) {
                        Func6CD864(player->dressers, holder, page, slot, &spoiled);
                    }
                }
            }
        }
        SvSecretStorage* storage = GetSecretStorage(GetSharedData(), static_cast<u8>(i));
        for (u32 holder = 0; holder < 4; holder++) {
            for (u32 page = 0; page < 9; page++) {
                for (u32 slot = 0; slot < 10; slot++) {
                    if (GetSecretStorageItem(storage, holder, page, slot)->GetKind() == item::KIND_KABU) {
                        Func6CDAC0(storage, holder, page, slot, &spoiled);
                    }
                }
            }
        }
    }
    // the houses of the players and the rooms of the museum
    for (s32 name = FIELD_NAME_PLAYER_HOUSE_0_1F; name < FIELD_NAME_MUSEUM_SHOWROOM_1; name++) {
        Field* field = stage::GetField(static_cast<FieldName>(static_cast<u8>(name)));
        if (field == NULL) {
            continue;
        }
        for (s32 z = 0; z < 16; z++) {
            for (s32 x = 0; x < 16; x++) {
                const SvFgName* item = field->GetFg(x, z, 0);
                if (item != NULL && item->GetKind() == item::KIND_KABU) {
                    field->PlaceItem(spoiled, x, z, 0);
                }
                item = field->GetFg(x, z, 1);
                if (item != NULL && item->GetKind() == item::KIND_KABU) {
                    field->PlaceItem(spoiled, x, z, 1);
                }
            }
        }
    }
    for (s32 name = FIELD_NAME_MUSEUM_SHOWROOM_1; name <= FIELD_NAME_MUSEUM_SHOWROOM_4; name++) {
        Field* field = stage::GetField(static_cast<FieldName>(static_cast<u8>(name)));
        if (field == NULL) {
            continue;
        }
        for (s32 z = 0; z < 16; z++) {
            for (s32 x = 0; x < 16; x++) {
                const SvFgName* item = field->GetFg(x, z, 0);
                if (item != NULL && item->GetKind() == item::KIND_KABU) {
                    field->PlaceItem(spoiled, x, z, 0);
                }
                item = field->GetFg(x, z, 1);
                if (item != NULL && item->GetKind() == item::KIND_KABU) {
                    field->PlaceItem(spoiled, x, z, 1);
                }
            }
        }
    }
    // the lost and found
    SvLostAndFound* lostAndFound = &GetGardenData()->townData.lostAndFound;
    for (u32 index = 0; index < 16; index++) {
        if (GetLostAndFoundItem(lostAndFound, index)->GetKind() == item::KIND_KABU) {
            lostAndFound->SetAtKeepValue(index, spoiled);
        }
    }
}

// 0x002FE468 (Thumb) (name is ours)
s32 BitSet32::PickRandom() const
{
    if (count != 0) {
        u32 n = Func2FF638(count);
        for (s32 i = 0; i < static_cast<s32>(num); i++) {
            if (bits & (1u << i)) {
                if (n == 0) {
                    return i;
                }
                n--;
            }
        }
    }
    return -1;
}
