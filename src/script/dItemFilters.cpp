#include "script/dItemFilters.h"

#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Ac/dAcPlayer.h"
#include "Item/item_Api.h"
#include "Player/dPlayerWork.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvMuseum.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvPlayerInventory.h"
#include "script/dScriptExtern.h"

namespace {
// the case of the request of NNPC_Q01_Req in SvPlayerUnk8D4C::unk_0xE (the case of the branch 97, +3 with the
// parameter 1; the value unk_0xC is an item id or the group of an insect / a fish; names are ours)
enum Q01RequestKind {
    Q01_REQUEST_ITEM_0 = 0,
    Q01_REQUEST_ITEM_1 = 1,
    Q01_REQUEST_INSECT_GROUP = 2, // an insect of the group (Func76ABE0)
    Q01_REQUEST_ITEM_3 = 3,
    Q01_REQUEST_ITEM_4 = 4,
    Q01_REQUEST_FISH_GROUP = 5, // a fish of the group (Func76A30C)
};

const u32 APPEARANCE_DEFAULT = SvPlayerInventory::ITEM_APPEARANCE_DEFAULT;
} // namespace

// 0x001769F8 (name is ours)
bool FilterFish(const SvFgName* item, u32 appearance)
{
    if (appearance == APPEARANCE_DEFAULT && item->IsUsual() &&
        (item->GetKind() == item::KIND_FISH || item->GetKind() == item::KIND_DIVE_FISH)) {
        return false;
    }
    return true;
}

// 0x00176A44 (name is ours)
bool Func176A44(const SvFgName* item, u32 appearance)
{
    if (appearance == APPEARANCE_DEFAULT && item->IsUsual() && Func76D4F4(item)) {
        return false;
    }
    return true;
}

// 0x00179AA8 (name is ours)
bool FilterBeforeFossil(const SvFgName* item, u32 appearance)
{
    if (appearance == APPEARANCE_DEFAULT && item->IsUsual() && item->GetKind() == item::KIND_BEFORE_FOSSIL) {
        return false;
    }
    return true;
}

// 0x00179AE0 (name is ours)
// the mountain fruit and the items with an eating kind (GetItemEatKind)
bool FilterEatable(const SvFgName* item, u32 appearance)
{
    if (appearance == APPEARANCE_DEFAULT && item->IsUsual()) {
        const item::Kind kind = item->GetKind();
        if (kind == item::KIND_MT_FRUIT || kind == item::KIND_GOOD_MT_FRUIT || item->GetItemEatKind() != 0) {
            return false;
        }
    }
    return true;
}

// 0x0017A280 (name is ours)
// the creatures, fossils and art the museum does not have yet (a fake piece counts as its real one)
bool FilterMuseumDonation(const SvFgName* item, u32 appearance)
{
    if (appearance == APPEARANCE_DEFAULT && item->IsUsual()) {
        switch (item->GetKind()) {
        case item::KIND_INSECT:
        case item::KIND_FISH:
        case item::KIND_DIVE_FISH:
        case item::KIND_FOSSIL:
        case item::KIND_PICTURE:
        case item::KIND_SCULPTURE:
            if (!GetGardenPlus()->data.townData.museum.IsDonated(*item)) {
                return false;
            }
            break;
        case item::KIND_FAKE_PICTURE:
        case item::KIND_FAKE_SCULPTURE: {
            const SvFgName genuine = GetGenuineArt(*item);
            if (!GetGardenPlus()->data.townData.museum.IsDonated(genuine)) {
                return false;
            }
            break;
        }
        default:
            break;
        }
    }
    return true;
}

// 0x0017A360 (name is ours)
bool FilterInsect(const SvFgName* item, u32 appearance)
{
    if (appearance == APPEARANCE_DEFAULT && item->IsUsual() && item->GetKind() == item::KIND_INSECT) {
        return false;
    }
    return true;
}

// 0x0017A398 (name is ours)
// the items that are furniture (Func769774: Re-Tail creates their furniture actor)
bool FilterFtr(const SvFgName* item, u32 appearance)
{
    if (appearance == APPEARANCE_DEFAULT && item->IsUsual()) {
        return !Func769774(item);
    }
    return true;
}

// 0x0017C528 (name is ours)
bool FilterFortunePaper(const SvFgName* item, u32 appearance)
{
    if (appearance == APPEARANCE_DEFAULT && item->IsUsual() && item->GetKind() == item::KIND_PAPER_FORTUNE) {
        return false;
    }
    return true;
}

// 0x0017C560 (name is ours)
bool Func17C560(const SvFgName* item, u32 appearance)
{
    return !Func3105F8(item, appearance);
}

// 0x0017D6B0 (name is ours)
// (the appearance is not tested)
bool FilterSignatureSheet(const SvFgName* item, u32)
{
    return !item->IsName(SvFgName::NAME_SIGNATURE_SHEET);
}

// 0x0018069C (name is ours)
bool FilterMusicFtr(const SvFgName* item, u32 appearance)
{
    if (appearance == APPEARANCE_DEFAULT && item->IsUsual() && Func769774(item) && item->GetKind() == item::KIND_MUSIC) {
        return false;
    }
    return true;
}

// 0x001806E4 (name is ours)
bool FilterShellFtr(const SvFgName* item, u32 appearance)
{
    if (appearance == APPEARANCE_DEFAULT && item->IsUsual() && Func769774(item) && item->GetKind() == item::KIND_SHELL) {
        return false;
    }
    return true;
}

// 0x00180A9C (name is ours)
bool FilterSellable(const SvFgName* item, u32 appearance)
{
    if (appearance == APPEARANCE_DEFAULT && item->IsUsual() && Func76A0F8(item)) {
        return false;
    }
    return true;
}

// 0x001811A0 (name is ours)
bool FilterShell(const SvFgName* item, u32 appearance)
{
    if (appearance == APPEARANCE_DEFAULT && item->IsUsual() && item->GetKind() == item::KIND_SHELL) {
        return false;
    }
    return true;
}

// 0x00181C6C (name is ours)
bool FilterTsunekichiPaper(const SvFgName* item, u32 appearance)
{
    if (appearance == APPEARANCE_DEFAULT && item->IsUsual() && item->GetKind() == item::KIND_PAPER_TSUNEKICHI) {
        return false;
    }
    return true;
}

// 0x0017D6D0 (name is ours)
// NNPC_Ev_Harvest: not wrapped, eatable (GetItemEatKind), fish or sea creatures
bool FilterHarvestFood(const SvFgName* item, u32 appearance)
{
    if (appearance == APPEARANCE_DEFAULT && !item->Func769190() && item->IsUsual()) {
        const item::Kind kind = item->GetKind();
        if (item->GetItemEatKind() != 0 || kind == item::KIND_FISH || kind == item::KIND_DIVE_FISH) {
            return false;
        }
    }
    return true;
}

// 0x0017EFE4 (name is ours)
// NNPC_Ev_NpcbdayH: the item (unwrapped) has a model on the field, and is no quest item, present box, mannequin or
// the lamp of Yutaro
bool FilterNpcBirthdayPresent(const SvFgName* item, u32 appearance)
{
    if (appearance != APPEARANCE_DEFAULT) {
        return true;
    }
    SvFgName present(*item);
    present.Unwrap();
    if (present.IsUsual()) {
        switch (present.GetKind()) {
        case item::KIND_DUMMY_FTR:
            if (present.Func3132A8()) {
                return true;
            }
            break;
        case item::KIND_SIGNATURE_QUEST:
        case item::KIND_SIGNATURE_QUEST_DUST:
        case item::KIND_LOST_QUEST:
        case item::KIND_LOST_QUEST_DUST:
        case item::KIND_PRESENT_BOX_QUEST:
        case item::KIND_MANNEQUIN:
        case item::KIND_YUTARO_LAMP:
            return true;
        default:
            break;
        }
        const item::ParamItemEntry* entry = item::GetParamItemEntry(present);
        if (entry != NULL && entry->modelID < item::MODEL_ID_COUNT && entry->modelID != item::MODEL_ID_DEFAULT) {
            return false;
        }
    }
    return true;
}

// 0x0017F168 (name is ours)
bool Func17F168(const SvFgName* item, u32 appearance)
{
    return AcPlayer::IsGoldenTool(item) || AcPlayer::IsSilverTool(item) || !Func76A83C(item) ||
           appearance == SvPlayerInventory::ITEM_APPEARANCE_PRESENT ||
           appearance == SvPlayerInventory::ITEM_APPEARANCE_MAIL || item->Func769190();
}

// 0x0017F244 (name is ours)
// NNPC_Ev_HalloweenA
bool FilterCandy(const SvFgName* item, u32 appearance)
{
    if (appearance == APPEARANCE_DEFAULT && !item->Func769190() && item->IsUsual() &&
        (item->GetKind() == item::KIND_CANDY || item->GetKind() == item::KIND_LOLLIPOP)) {
        return false;
    }
    return true;
}

// 0x001733AC (name is ours)
// NNPC_Q01_Give: the item the villager asked for (SvPlayer::unk_0x8D4C of the player of the console)
bool FilterQ01RequestedItem(const SvFgName* item, u32 appearance)
{
    if (appearance == APPEARANCE_DEFAULT && !item->Func769190()) {
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player != NULL) {
            switch (player->unk_0x8D4C.unk_0xE) {
            case Q01_REQUEST_ITEM_0:
            case Q01_REQUEST_ITEM_1:
            case Q01_REQUEST_ITEM_3:
            case Q01_REQUEST_ITEM_4: {
                const SvFgName requested(static_cast<SvFgName::ID>(player->unk_0x8D4C.unk_0xC));
                if (Func2FE704(item, &requested)) {
                    return false;
                }
                break;
            }
            case Q01_REQUEST_INSECT_GROUP:
                if (item->GetKind() == item::KIND_INSECT && Func76ABE0(item) == player->unk_0x8D4C.unk_0xC) {
                    return false;
                }
                break;
            case Q01_REQUEST_FISH_GROUP:
                if (item->GetKind() == item::KIND_FISH && Func76A30C(item) == player->unk_0x8D4C.unk_0xC) {
                    return false;
                }
                break;
            }
        }
    }
    return true;
}

// 0x001734B4 (name is ours)
// NNPC_Q02_Give: not wrapped; creatures, fruit, turnips, mushrooms or the birthday cake
bool FilterQ02Give(const SvFgName* item, u32 appearance)
{
    if (appearance == APPEARANCE_DEFAULT && !item->Func769190()) {
        switch (item->GetKind()) {
        case item::KIND_INSECT:
        case item::KIND_FISH:
        case item::KIND_DIVE_FISH:
        case item::KIND_FRUIT:
        case item::KIND_GOOD_FRUIT:
        case item::KIND_BAD_FRUIT:
        case item::KIND_KABU:
        case item::KIND_MUSHROOM:
        case item::KIND_MT_FRUIT:
        case item::KIND_GOOD_MT_FRUIT:
            return false;
        default:
            if (item->IsName(SvFgName::NAME_BIRTHDAY_CAKE)) {
                return false;
            }
            break;
        }
    }
    return true;
}

// 0x00173554 (name is ours)
// NNPC_Q05_Give: not wrapped; creatures, fossils, gyroids, music boxes, art and the dummy furniture without
// SvFgName::Func3132A8
bool FilterQ05Give(const SvFgName* item, u32 appearance)
{
    if (appearance != APPEARANCE_DEFAULT || item->Func769190()) {
        return true;
    }
    bool isAccepted;
    switch (item->GetKind()) {
    case item::KIND_INSECT:
    case item::KIND_FISH:
    case item::KIND_DIVE_FISH:
    case item::KIND_FOSSIL:
    case item::KIND_REMAKE_FOSSIL:
    case item::KIND_HANIWA:
    case item::KIND_ORGEL:
    case item::KIND_PICTURE:
    case item::KIND_FAKE_PICTURE:
    case item::KIND_SCULPTURE:
    case item::KIND_FAKE_SCULPTURE:
        isAccepted = true;
        break;
    case item::KIND_DUMMY_FTR:
        isAccepted = !item->Func3132A8();
        break;
    default:
        isAccepted = false;
        break;
    }
    return !isAccepted;
}

// 0x0018072C (name is ours)
// NNPC_Q06_B_Give: the item of the talk (g_NpcNmlTalkItem), not wrapped; with g_NpcNmlTalkValues.unk_0x0 only as a
// letter
bool FilterQ06TalkItem(const SvFgName* item, u32 appearance)
{
    if (!Func2FE704(item, &g_NpcNmlTalkItem) || item->Func769190()) {
        return true;
    }
    if (g_NpcNmlTalkValues.unk_0x0 == 0 || appearance == SvPlayerInventory::ITEM_APPEARANCE_MAIL) {
        return false;
    }
    return true;
}

// 0x0017C570 (name is ours)
// NNPC_Q07_Req (the appearance is not tested)
bool FilterLostQuest(const SvFgName* item, u32)
{
    if (item->GetKind() == item::KIND_LOST_QUEST) {
        return false;
    }
    return true;
}

// 0x0017C588 (name is ours)
// NNPC_Q11_Sick (the appearance is not tested)
bool FilterMedicine(const SvFgName* item, u32)
{
    if (!item->Func769190() && item->IsName(SvFgName::NAME_MEDICINE)) {
        return false;
    }
    return true;
}

// 0x00180CF4 (name is ours)
// NNPC_Q12_End (the appearance is not tested)
bool FilterSignatureQuest(const SvFgName* item, u32)
{
    if (item->GetKind() == item::KIND_SIGNATURE_QUEST) {
        return false;
    }
    return true;
}

// 0x0017C78C (name is ours)
// (the appearance is not tested)
bool FilterHaniwa(const SvFgName* item, u32)
{
    if (item->GetKind() == item::KIND_HANIWA) {
        return false;
    }
    return true;
}
