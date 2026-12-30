#include "Sv/dSvPlayer.h"
#include "Player/dPlayerApi.h"

#include <string.h>

#include "Bs/dBsSvMgr.h"
#include "Item/item_Api.h"
#include "Item/dOutfitAccessor.h"
#include "Player/player_Extern.h"
#include "Search/dSearchCand.h"
#include "Other/dCatalogList.h"
#include "script/dPhrase.h"
#include "script/dScriptExtern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvShared.h"
#include "Sv/dSvHolder.h"
#include "Sv/dSvProcExtern.h"
#include "Insect/dInsect.h"
#include "field/dFdInfo.h"
#include "netgame/netgame_Api.h"
#include "Other/dMailLoadAdapt.h"
#include "script/dMailPhrase.h"
#include "script/dWordFix.h"
#include "Other/dDayHelpers.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Npc/dNpcId.h"
#include "Other/dAddressBook.h"
#include "Other/dDayHelpers2.h"
#include "Other/dPlayerScoreRecord.h"
#include "Other/dHelpers31.h"
#include "Sv/dSvDayChange.h"
#include "Sv/dSvGardenPlus.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvNpcRef.h"
#include "Sv/dSvNpcMove.h"
#include "Sv/dSvPlayerInventory.h"
#include "Sv/dSvInitiative.h"
#include "event/event_Extern.h"
#include "Ac/dAcFtr.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvFgName.h"
#include "nn/fnd/fnd_DateTime.h"
#include "Sv/dSvPlayerActivity.h"
#include "event/dEventBase.h"
#include "field/dFieldGrowth.h"
#include "decomp.h"
#include "Player/dPlayerWork.h"
#include "Bs/dBsGrowUpExtern.h"
#include "hha/dHha.h"
#include "netgame/dGameFunctions.h"

// 0x0088FF58
extern const u32 SV_HAIR_COLOR_NUM = 16;
// 0x0088FF5C
extern const u32 SV_EYE_COLOR_NUM = 6;

// 0x0020D43C (name is ours)
void SvPlayerFeatures::SetHairColor(u32 color)
{
    if (color < 16) {
        hairColor = color;
    }
}

// 0x0020D430 (name is ours)
void SvPlayerFeatures::SetEyeColor(u32 color)
{
    if (color < 6) {
        eyeColor = color;
    }
}

// The globals of the file (names are ours). The static initializer computes g_Unknown95D2E8, builds s_MailItem and
// registers its destructor (GCC builds both constantly).
// 0x00788374 (static initializer)

namespace {
// the seconds of the play time below a full minute (AddPlaytime)
// 0x0095D2E0
u32 s_PlaytimeSeconds;
// the item of the letter that is written (name is ours)
// 0x0095D2E4
SvFgName s_MailItem;
} // namespace

// (FdInfo::UNIT_WORLD_SIZE_XF / 5, through u16; nothing in code.bin reads it, the same value as g_Unknown95D36C of dSvProc.cpp)
// 0x0095D2E8
f32 g_Unknown95D2E8 = static_cast<u16>(FdInfo::UNIT_WORLD_SIZE_XF * 0.2f);

namespace {
// the most bells of the savings
const u32 SAVINGS_MAX = 999999999;

// the name of the item is the word 2C0/0 of the letter (name is ours)
// 0x006BE894
void SetMailItemWord(script::Phrase* phrase)
{
    phrase->SetWord2C0(s_MailItem.GetName(NULL), 0);
}
} // namespace

// 0x006BD500 (name is ours)
void SvPlayer::PrepareSend()
{
    Func5836A8(this);
}

// 0x006BD504 (name is ours)
void SvPlayer::AddPlaytime(s64 time)
{
    const u64 sum = static_cast<u64>(playtime) + static_cast<u64>(time);
    if (sum <= 0x7FFFFFFFFFFFFFFFull) {
        playtime = sum;
    } else {
        playtime = 0x7FFFFFFFFFFFFFFFll;
    }
    SvAddActivity(SV_ACTIVITY_PLAY_MINUTES, static_cast<s32>(time / 60));
    s_PlaytimeSeconds += static_cast<u32>(time % 60);
    if (s_PlaytimeSeconds >= 60) {
        SvAddActivity(SV_ACTIVITY_PLAY_MINUTES, 1);
        s_PlaytimeSeconds -= 60;
    }
}

// 0x002FB9EC (name is ours)
// 0x00302030 (copy)
SvPlayer* SvPlayerData::Get(u32 index)
{
    if (index >= 4) {
        return NULL;
    }
    return &players[index];
}

// 0x0071AC00 (name is ours)
// 0x0030DB0C (copy)
SvPlayer* SvPlayerData::Find(const SvPlayerId* id)
{
    for (SvPlayer* player = players; player < &players[4]; player++) {
        if (IsSamePlayer(&player->playerInfo.playerData, id)) {
            return player;
        }
    }
    return NULL;
}

// 0x0071AC58 (name is ours)
u32 SvPlayerData::CountValid()
{
    u32 count = 0;
    for (SvPlayer* player = players; player < &players[4]; player++) {
        if (player->playerInfo.IsValid()) {
            count++;
        }
    }
    return count;
}

// 0x0071ACA0 (name is ours)
u16 SvPlayerData::MakeUniquePid()
{
    u16 pid;
    bool isUsed;
    do {
        pid = MakeRandomPlayerPid();
        isUsed = false;
        for (s32 i = 0; i < 4; i++) {
            SvPlayer* player = Get(static_cast<u8>(i));
            if (player != NULL && player->playerInfo.IsValid() && player->playerInfo.playerData.pid == pid) {
                isUsed = true;
                break;
            }
        }
    } while (isUsed);
    return pid;
}

// 0x0071AD24 (name is ours)
u8 SvPlayerData::GetFreeIndex()
{
    u8 index = 4;
    for (s32 i = 0; i < 4; i++) {
        if (!Get(static_cast<u8>(i))->playerInfo.IsValid()) {
            index = static_cast<u8>(i);
            break;
        }
    }
    return index;
}

// 0x0071AD8C (name is ours)
SvPlayer* SvPlayerData::FindFirstNamedPlayer()
{
    for (s32 i = 0; i < 4; i++) {
        SvPlayer* player = &players[i];
        if (player->playerInfo.IsValid() && player->playerFlags.playerSetNameAndTownName) {
            return Get(static_cast<u8>(i));
        }
    }
    return NULL;
}

// 0x006BD90C (name is ours)
void SvPlayer::UpdateDebt()
{
    debtAmount.Set(Func76E7CC(this));
    unk_0x8F77.unk_0xC_4 = 1;
}

// 0x006BD940 (name is ours)
void SvPlayer::FinishSend()
{
    Func58381C(this);
}

// (falls through into SvCopyPlayer)
// 0x006BD944 (name is ours)
void SvCopyPlayerToMovePlayerPls(SvMovePlayerPls* data, const SvPlayer* player)
{
    SvCopyPlayer(&data->player, player);
}

// 0x006BD94C (name is ours)
void SvCopyPlayer(SvPlayer* dst, const SvPlayer* src)
{
    const s32 distance = reinterpret_cast<u8*>(dst) - reinterpret_cast<const u8*>(src);
    if (distance > 0 && static_cast<s32>(sizeof(SvPlayer)) > distance) {
        u8* to = reinterpret_cast<u8*>(dst);
        const u8* from = reinterpret_cast<const u8*>(src);
        for (u32 i = 0; i < sizeof(SvPlayer); i++) {
            to[i] = from[i];
        }
        return;
    }
    std::memmove(static_cast<void*>(dst), src, sizeof(SvPlayer));
}

// 0x006BD9A0 (name is ours)
void SvPlayer::Func6BD9A0(const SvFgName& item)
{
    if (item.GetKind() != 44) {
        return;
    }
    const s32 index = item::GetIndex(item);
    if (index >= 67) {
        return;
    }
    const u32 byte = index >> 3;
    if (byte < sizeof(unk_0x8F6E)) {
        unk_0x8F6E[byte] |= 1 << (index & 7);
    }
}

// 0x006BD9FC (name is ours)
void SvPlayer::AddBellsFromReese(u32 value)
{
    bellsFromReeseAmount.Add(value, 0xFFFFFFFF);
}

// 0x006BDA0C (name is ours)
void SvPlayer::Func6BDA0C()
{
    std::memset(unk_0x8F6E, 0, sizeof(unk_0x8F6E));
}

// 0x006BDB48 (name is ours)
void SvPlayer::CollectInitiativeCoupons()
{
    SvEncValue* coupons = &meowCouponData.meowCoupons;
    meowCouponData.Func2BF528();
    coupons->Add(initiative.CollectCoupons(), 99999);
}

// 0x006BDB84 (name is ours)
void SvPlayer::SetDebt(u32 value)
{
    debtAmount.Set(value);
    unk_0x8F77.unk_0xC_4 = 1;
}

// 0x006BDBB0 (name is ours)
SvCampgroundOrder::SvCampgroundOrder() : item(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY))
{
    unk_0x4 = 0;
}

// 0x006BDBCC (name is ours)
void SvPlayer::Func6BDBCC(u32 index)
{
    if (index >= 0x18F) {
        return;
    }
    const u32 byte = index >> 3;
    if (byte < sizeof(unk_0x8F3C)) {
        unk_0x8F3C[byte] |= 1 << (index & 7);
    }
}

// 0x006BDA24 (name is ours)
s32 SvPlayer::SellPocketsToBank()
{
    s32 total = 0;
    if (!IsRentalItem(playerAppearance.playerOutfit.GetHeldItem())) {
        const s32 value = Func76A018(playerAppearance.playerOutfit.GetHeldItem());
        if (value > 0) {
            bankAmount.Add(value, 999999999);
            total = value;
        }
    }
    playerAppearance.playerOutfit.heldItem = SvFgName::s_Empty;
    for (u32 i = 0; i < SvPlayerInventory::SIZE; i++) {
        const SvFgName* item = inventory.GetItem(i);
        if (!item->IsEmpty()) {
            const s32 value = Func76A018(item);
            if (value > 0) {
                bankAmount.Add(value, 999999999);
                total += value;
            }
        }
        inventory.SetItem(i, SvFgName::s_Empty, SvPlayerInventory::ITEM_APPEARANCE_DEFAULT, NULL);
    }
    return total;
}

// 0x006BDC0C (name is ours)
void SvPlayer::SendCampgroundOrders()
{
    SvLetterPool* letters = &GetSharedData()->storageBox.letterPool;
    for (s32 i = 0; i < 3; i++) {
        const s32 index = letters->FindFreeLetter();
        if (index > -1) {
            SvMail mail;
            SvFgName* item = &campgroundOrders[i].item;
            if (item->IsUsual()) {
                s_MailItem = *item;
                const SvFgName paper(static_cast<SvFgName::ID>(SvFgName::NAME_CAMPGROUND_PAPER));
                if (mail.LoadPlayer("Mail_SP_Autocamp", 1, &playerInfo, &paper, 32, &SetMailItemWord)) {
                    mail.Func769154(*item, 0);
                    letters->SetLetter(index, &mail);
                    *item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY));
                    campgroundOrders[i].unk_0x4 = 0;
                }
            }
        }
    }

    s32 to = 0;
    s32 from = 0;
    do {
        if (!campgroundOrders[to].item.IsUsual()) {
            if (to != from && campgroundOrders[from].item.IsUsual()) {
                campgroundOrders[to] = campgroundOrders[from];
                campgroundOrders[from].item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY));
                to++;
                campgroundOrders[from].unk_0x4 = 0;
            }
            from++;
            if (from >= 3) {
                return;
            }
        } else {
            to++;
        }
    } while (to < 3);
}

inline u16 SvPlayer::GetEncyclopediaSize(item::Kind kind, u32 index) const
{
    switch (kind) {
    case item::KIND_INSECT:
        if (index < 72) {
            return encyclopediaSizes.insects[index];
        }
        break;
    case item::KIND_FISH:
        if (index < 72) {
            return encyclopediaSizes.fish[index];
        }
        break;
    case item::KIND_DIVE_FISH:
        if (index < 30) {
            return encyclopediaSizes.seaCreatures[index];
        }
        break;
    default:
        break;
    }
    return 0;
}

// 0x006BDE18 (name is ours)
u16 SvPlayer::GetCreatureSize(const SvFgName& item) const
{
    switch (item.GetKind()) {
    case item::KIND_INSECT:
        return GetEncyclopediaSize(item::KIND_INSECT, GetInsectId(item));
    case item::KIND_FISH:
    case item::KIND_DIVE_FISH: {
        s32 index = 0;
        item::Kind kind = item::KIND_FISH;
        Func617740(&index, &kind, Func61643C(item));
        return GetEncyclopediaSize(kind, index);
    }
    default:
        return 0;
    }
}

// 0x006BDF08 (name is ours)
void SvPlayer::Func6BDF08(s32 value)
{
    if (value > 0) {
        const s32 sum = value + unk_0x8F28;
        unk_0x8F28 = sum >= 0xFFFF ? 0xFFFF : sum;
    }
}

// 0x006BDF34 (name is ours)
void SvPlayer::AddCampgroundOrder(const SvFgName& item, u16 value)
{
    for (s32 i = 0; i < 3; i++) {
        if (!campgroundOrders[i].item.IsUsual()) {
            campgroundOrders[i].item = item;
            campgroundOrders[i].unk_0x4 = value;
            return;
        }
    }
}

// 0x006BDFA0 (name is ours)
bool SvPlayer::HasFreeCampgroundOrder()
{
    for (s32 i = 0; i < 3; i++) {
        if (!campgroundOrders[i].item.IsUsual()) {
            campgroundOrders[i].item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY));
            campgroundOrders[i].unk_0x4 = 0;
            return true;
        }
    }
    return false;
}

// 0x006BE028 (name is ours)
void SvPlayer::Func6BE028(u32 index)
{
    if (index != 0xFFFF && index < 512) {
        unk_0xA3E4[index >> 3] |= 1 << (index & 7);
    }
}

// 0x006BE05C (name is ours)
void SvPlayer::Func6BE05C(u32 index)
{
    if (index != 0xFFFF && index < 512) {
        unk_0xA424[index >> 3] |= 1 << (index & 7);
    }
}

// 0x006BE090 (name is ours)
void SvPlayer::Func6BE090()
{
    std::memset(unk_0x8F3C, 0, sizeof(unk_0x8F3C));
}

// 0x006BE0A0 (name is ours)
SvPlayerUnk8D84* SvPlayer::Func6BE0A0(const SvNpcRef* npc, s32 index)
{
    if (this->Func76EE94(npc, index)) {
        return &unk_0x8D84;
    }
    return NULL;
}

// 0x006BE0BC (name is ours)
void SvPlayer::UpdateCreatureSize(const SvFgName& item)
{
    const u16 size = Func76981C(item);
    const item::Kind itemKind = item.GetKind();
    if (itemKind == item::KIND_INSECT) {
        const u32 index = GetInsectId(item);
        if (index < 72 && encyclopediaSizes.insects[index] < size) {
            encyclopediaSizes.insects[index] = size;
        }
    } else if (itemKind == item::KIND_FISH || itemKind == item::KIND_DIVE_FISH) {
        s32 index = 0;
        item::Kind kind = item::KIND_FISH;
        Func617740(&index, &kind, Func61643C(item));
        if (GetEncyclopediaSize(kind, index) < size) {
            if (itemKind == item::KIND_FISH) {
                if (static_cast<u32>(index) < 72) {
                    encyclopediaSizes.fish[index] = size;
                }
            } else if (itemKind == item::KIND_DIVE_FISH) {
                if (static_cast<u32>(index) < 30) {
                    encyclopediaSizes.seaCreatures[index] = size;
                }
            }
        }
    }
}

// 0x006BE210 (name is ours)
void SvPlayer::Func6BE210()
{
    s32* value = &unk_0xA464;
    const s32 old = *value;
    if (old < 0) {
        *value = GetRandom(5);
        return;
    }
    s32 random = GetRandom(4);
    *value = random;
    if (old <= random) {
        *value = random + 1;
    }
}

// 0x006BE254 (name is ours)
void SvPlayer::ClearCreatureSizes()
{
    std::memset(encyclopediaSizes.insects, 0, sizeof(encyclopediaSizes.insects));
    std::memset(encyclopediaSizes.fish, 0, sizeof(encyclopediaSizes.fish));
    std::memset(encyclopediaSizes.seaCreatures, 0, sizeof(encyclopediaSizes.seaCreatures));
}

// 0x006BE2C4 (name is ours)
void SvPlayer::InitializeNew(u32 a, u32 b, u32 c, const SvTownId* town, u32 townSlot)
{
    Clear(true);
    Func20C8AC(this, a, b, c, town, townSlot);
    if (town != NULL) {
        townData2 = *town;
    }
    Func24E2B4(&emotes);
    activity.SetNew();
    inventory.Clear();
    unlockedItems.Clear();
    pocketMoney.Set(0);
    Func24CE14(&specialMail);
    initiative.Reset();
    for (s32 i = 0; i < 3; i++) {
        campgroundOrders[i].item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY));
        campgroundOrders[i].unk_0x4 = 0;
    }
    townFruit.item = SvFgName::s_Empty;
    meowCouponData.meowCoupons.Add(10, 99999);
    GetCensus()->AddMeowCouponsEarnedForSlot(townSlot, 10);
}

// 0x006BE460 (name is ours)
void SvPlayer::Clear(bool keepBunnyDayYear)
{
    const u16 saved = bunnyDayYear;
    std::memset(static_cast<void*>(this), 0, sizeof(SvPlayer));
    Func20CABC(this);
    activity.ClearCounts();
    inventory.Clear();
    pocketMoney.Set(0);
    if (PlayerGetOwnSvPlayer() != NULL && &PlayerGetOwnSvPlayer()->inventory == &inventory) {
        Func5C7230();
    }
    bankAmount.Set(0);
    debtAmount.Set(0);
    medalAmount.Set(0);
    meowCouponData.Clear();
    bellsFromReeseAmount.Set(0);
    playtime = 0;
    for (SvFgName* item = islandBox; item < islandBox + 0x28; item++) {
        *item = SvFgName::s_Empty;
    }
    u8* lock = islandInventoryItemLocks;
    for (SvFgName* item = islandInventory; item < islandInventory + 0x10; item++) {
        *item = SvFgName::s_Empty;
        *lock++ = 0;
    }
    unk_0x7000 = SvFgName::s_Empty;
    unk_0x7004 = SvFgName::s_Empty;
    for (u32 i = 0; i < 0xA; i++) {
        letters[i].Clear();
    }
    letterTexts.Clear();
    Func24E2D0(&emotes);
    for (s32 i = 0; i < 0x20; i++) {
        spotpassDlcReceivedIds.ids[i] = 0xFFFF;
    }
    Func24CE90(&specialMail);
    unk_0x8F0A = SvFgName::s_Empty;
    unk_0x8F0E = SvFgName::s_Empty;
    ClearTownId(&unk_0x8F12);
    unk_0x8F28 = 0;
    unk_0x8D4C.Func5BDB2C();
    unk_0x8D5C.Func5BDD70();
    unk_0x8D6C.Func5BE334();
    unk_0x8D84.Func5BEBCC();
    unk_0x8DFA.Func30A834();
    unk_0x8E08.Func5BD6CC(this);
    filledWithFF.Func5BF34C();
    Func20C3D8(&unk_0x8EE0);
    unk_0x8F2A = 2011;
    bunnyDayYear = keepBunnyDayYear ? saved : 2011;
    std::memset(unk_0x8F3C, 0, sizeof(unk_0x8F3C));
    std::memset(unk_0x8F6E, 0, sizeof(unk_0x8F6E));
    unk_0x8F34 = 0;
    unk_0x8F38 = 0;
    unk_0x8F77.Init();
    addedSongs[0] = 0;
    addedSongs[1] = 0;
    addedSongs[2] = 0;
    Func6CD8A4(dressers);
    std::memset(bDayWish, 0, sizeof(bDayWish));
    std::memset(encyclopediaSizes.insects, 0, sizeof(encyclopediaSizes.insects));
    std::memset(encyclopediaSizes.fish, 0, sizeof(encyclopediaSizes.fish));
    std::memset(encyclopediaSizes.seaCreatures, 0, sizeof(encyclopediaSizes.seaCreatures));
    SvClearSantaBag(santaBagInv);
    std::memset(unk_0xA3E4, 0, sizeof(unk_0xA3E4));
    std::memset(unk_0xA424, 0, sizeof(unk_0xA424));
    unk_0xA464 = -1;
    initiative.Clear();
    for (s32 i = 0; i < 3; i++) {
        campgroundOrders[i].item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY));
        campgroundOrders[i].unk_0x4 = 0;
    }
    townFruit.item = SvFgName::s_Empty;
}

// 0x006BE8E8 (name is ours)
void SvPlayer::PayDebt(u32 value)
{
    SvEncValue* debt = &debtAmount;
    if (debt->Get() < value) {
        debt->Set(0);
    } else {
        debt->Sub(value);
    }
}

// 0x00305B84 (name is ours)
void SvPlayer::AddSavings(u32 value)
{
    bankAmount.Add(value, SAVINGS_MAX);
}

// 0x00614804 (name is ours)
void SvPlayer::SubSavings(u32 value)
{
    bankAmount.Sub(value);
}

// 0x006BE928 (name is ours)
void SvPlayer::AddMedals(u32 value)
{
    medalAmount.Add(value, 99999);
}

// 0x006BE93C (name is ours)
void SvPlayer::Func6BE93C()
{
    playerFlags.hasBeeSting = 0;
    if (playerFlags.unk_0x20_3) {
        if (playerFlags.unk_0x18_3) {
            if (!PlayerSendStarMail(this)) {
                goto skip;
            }
            playerFlags.unk_0x18_3 = 0;
        }
        playerFlags.unk_0x20_3 = 0;
    }
skip:
    if (playerFlags.unk_0x26_7 && PlayerSendAnniversaryMail(this)) {
        playerFlags.unk_0x26_7 = 0;
    }
}

// 0x006BE9E8 (name is ours)
void SvPlayer::SubMedals(u32 value)
{
    medalAmount.Sub(value);
}

// 0x006BE9F4 (name is ours)
void SvPlayer::Func6BE9F4(const SvTownId* town, u32 b, u8 c)
{
    Func20CBD8(this, town, b, c);
    Func3238AC(&inventory, b);
    Func6CD8D0(dressers, b);
    Func2D5004(islandBox, b);
    Func6CDB2C(GetSecretStorage(GetSharedData(), c), b);
    Func332E88(&unk_0x9604, town, &playerInfo, b);
    for (u32 i = 0; i < 0xA; i++) {
        if (letters[i].letterType & 0x80) {
            letters[i].Clear();
        } else {
            Func6BC774(&letters[i], town, &playerInfo, b);
        }
    }
    Func24DD34(&specialMail);
    const u8 bit = unk_0x8F77.unk_0xC_4;
    unk_0x8F77.Init();
    if (bit) {
        unk_0x8F77.unk_0xC_4 = 1;
    } else {
        unk_0x8F77.unk_0xC_4 = 0;
    }
    unk_0x8F28 = 0;
    unk_0x8F2A = 2011;
    unk_0x8D4C.Func5BDB2C();
    unk_0x8D5C.Func5BDD70();
    unk_0x8D6C.Func5BE334();
    unk_0x8D84.Func5BEBCC();
    unk_0x8DFA.Func30A834();
    unk_0x8E08.Func5BD8D4(this);
    filledWithFF.Func5BF34C();
    std::memset(unk_0x8F3C, 0, sizeof(unk_0x8F3C));
    activity.ClearCounts();
    activity.SetNew();
    bunnyDayYear = 2011;
}

// (the base, the members and their default values are built in order; the parts without a constructor stay as they
// are)
// 0x006BEBB0 (name is ours)
SvPlayer::SvPlayer() : unk_0x8F2A(2011), bunnyDayYear(2011), unk_0xA3E4(), unk_0xA424()
{
    // (only the base and the members are constructed)
}

// 0x0071B33C (name is ours)
const SvFgName* SvPlayerOutfit::GetHat() const
{
    if (IsMiiMask(&hat) || GetItemClothesPart(&hat) == item::CLOTHES_PART_HAT) {
        return &hat;
    }
    return &SvFgName::s_Empty;
}

// 0x0071B370 (name is ours)
const SvFgName* SvPlayerOutfit::GetAccessory() const
{
    return GetItemClothesPart(&accessory) == item::CLOTHES_PART_ACCESSORY ? &accessory : &SvFgName::s_Empty;
}

// 0x0071B3B8 (name is ours)
const SvFgName* SvPlayerOutfit::GetTopWear() const
{
    return GetItemClothesPart(&topWear) == item::CLOTHES_PART_TOPS ? &topWear : &SvFgName::s_Empty;
}

// 0x0071B0C8 (name is ours)
const SvFgName* SvPlayerOutfit::GetUnderTopWear() const
{
    return GetItemClothesPart(&underTopWear) == item::CLOTHES_PART_TOPS ? &underTopWear : &SvFgName::s_Empty;
}

// 0x0071B208 (name is ours)
const SvFgName* SvPlayerOutfit::GetBottomWear() const
{
    return GetItemClothesPart(&bottomWear) == item::CLOTHES_PART_BOTTOMS ? &bottomWear : &SvFgName::s_Empty;
}

// 0x0071B1E4 (name is ours)
const SvFgName* SvPlayerOutfit::GetSocks() const
{
    return GetItemClothesPart(&socks) == item::CLOTHES_PART_SOCKS ? &socks : &SvFgName::s_Empty;
}

// 0x0071B3DC (name is ours)
const SvFgName* SvPlayerOutfit::GetShoes() const
{
    return GetItemClothesPart(&shoes) == item::CLOTHES_PART_SHOES ? &shoes : &SvFgName::s_Empty;
}

// 0x0071B394 (name is ours)
const SvFgName* SvPlayerOutfit::GetHeldItem() const
{
    return heldItem.Func30BB68() ? &heldItem : &SvFgName::s_Empty;
}

// 0x0071AEF8 (name is ours)
const SvFgName* SvPlayerOutfit::GetShownBottomWear() const
{
    if (!IsWetSuitTops(this) && GetItemClothesPart(&bottomWear) == item::CLOTHES_PART_BOTTOMS) {
        return &bottomWear;
    }
    return &SvFgName::s_Empty;
}

// 0x0071B400 (name is ours)
const SvFgName* SvPlayerOutfit::GetShownSocks() const
{
    if (!IsWetSuitTops(this) && GetItemClothesPart(&socks) == item::CLOTHES_PART_SOCKS) {
        return &socks;
    }
    return &SvFgName::s_Empty;
}

// 0x005838A0 (name is ours)
SvPlayerMii::SvPlayerMii()
{
    hasMii = 0;
}

// 0x00713768 (name is ours)
u8 GetValidHairStyle(const SvPlayerAppearance* appearance)
{
    const u32 HAIR_STYLE_NUM = 34;
    return appearance->playerFeatures.hairStyle < HAIR_STYLE_NUM ? appearance->playerFeatures.hairStyle : 0;
}

// 0x00713778 (name is ours)
u8 GetValidEyeColor(const SvPlayerAppearance* appearance)
{
    return appearance->playerFeatures.eyeColor < 6 ? appearance->playerFeatures.eyeColor : 0;
}

// 0x00713788 (name is ours)
u8 GetValidHairColor(const SvPlayerAppearance* appearance)
{
    return appearance->playerFeatures.hairColor < 16 ? appearance->playerFeatures.hairColor : 0;
}

// 0x00770E84 (name is ours)
u32 SvPlayerUnlockedItems::CountOfKind(u8 kind, bool isMarkedOnly) const
{
    const ItemNameRange* range = Func5360A8(kind);
    const u32 first = range->first;
    const u32 last = range->last;
    const SvFgName firstItem(static_cast<SvFgName::ID>(first));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(firstItem);
    if (entry == NULL) {
        return 0;
    }
    u32 count = 0;
    for (u32 name = first; name <= last; name++, entry++) {
        if (isMarkedOnly && (entry->unk_0x1B[1] & 0x10) == 0) {
            continue;
        }
        const SvFgName item(static_cast<SvFgName::ID>(name));
        const s32 index = item.GetIndex();
        if (index >= 0 && static_cast<u32>(index >> 5) < 0xBA && ((bits[index >> 5] >> (index & 31)) & 1) != 0) {
            count++;
        }
    }
    return count;
}

// 0x00702310 (name is ours)
void UpdateCaughtInsectSize(const SvFgName& insect)
{
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL && insect.GetKind() == item::KIND_INSECT) {
        player->UpdateCreatureSize(insect);
    }
}

namespace {
// the receiver kind of a letter to the future (SvMailPerson::SetKindFuture)
const u8 MAIL_PERSON_KIND_FUTURE = 6;
const s32 DEFAULT_LETTER_LABEL = 3;
const s32 DEFAULT_FUTURE_LETTER_LABEL = 4;

// (inline) SvPlayerLetterTexts::SetFromLetter
inline void SetLetterTextsFrom(SvPlayerLetterTexts* texts, const SvMail* mail)
{
    std::memcpy(texts->letterSignature, mail->signature, sizeof(texts->letterSignature));
    if (mail->receiver.kind == MAIL_PERSON_KIND_FUTURE) {
        texts->defaultFutureLtrReceiverNameIndent = mail->receiverNameIndent;
        std::memcpy(texts->futureLetterHeader, mail->header, sizeof(texts->futureLetterHeader));
    } else {
        texts->defaultLtrReceiverNameIndent = mail->receiverNameIndent;
        std::memcpy(texts->letterHeader, mail->header, sizeof(texts->letterHeader));
    }
}
} // namespace

// 0x001B29AC (name is ours)
void SvPlayerLetterTexts::SetDefault()
{
    defaultFutureLtrReceiverNameIndent = 0;
    defaultLtrReceiverNameIndent = 0;
    MailLoadAdapt adapt;
    SvMail mail;
    adapt.Begin();
    {
        script::WordFix<9> name;
        Func56DE5C(&name, netgame::PLAYER_NO_MY_NO);
        adapt.GetPhrase()->SetWord2B4(name, 0);
    }
    adapt.LoadPlayerTexts(&mail, "Mail_SP_First", DEFAULT_LETTER_LABEL, false, NULL);
    SetLetterTextsFrom(this, &mail);
    SvPlayer* player = SvGetCurrentPlayer();
    adapt.LoadPlayerTexts(&mail, "Mail_SP_First", DEFAULT_FUTURE_LETTER_LABEL, true,
                          player != NULL ? &player->playerInfo : NULL);
    SetLetterTextsFrom(this, &mail);
    adapt.End();
}

// 0x002F859C (name is ours)
void SvPlayerLetterTexts::SetFromLetter(const SvMail* mail)
{
    SetLetterTextsFrom(this, mail);
}

// 0x001B2C08
void SvPlayerLetterTexts::Clear()
{
    std::memset(this, 0, sizeof(*this));
    defaultFutureLtrReceiverNameIndent = 0xFF;
    defaultLtrReceiverNameIndent = 0xFF;
}

// 0x001B2C28
SvPlayerLetterTexts::SvPlayerLetterTexts()
{
    std::memset(this, 0, sizeof(*this));
    defaultFutureLtrReceiverNameIndent = 0xFF;
    defaultLtrReceiverNameIndent = 0xFF;
}

namespace {
// the players of the town
const u32 TOWN_PLAYER_NUM = 4;

// (inline; IsSameTownId 0x002FF684) the same town
inline bool IsSameTownIdInline(const SvTownId* town, const SvTownId* other)
{
    return town->tid == other->tid && town->region == other->region &&
           std::memcmp(town->dataTownName, other->dataTownName, sizeof(town->dataTownName)) == 0;
}

// (inline) the same villager of the same towns
inline bool IsSameNpcRef(const SvNpcRef* npc, const SvNpcRef* other)
{
    return npc->villagerId == other->villagerId && IsSameTownIdInline(&npc->townData1, &other->townData1) &&
           IsSameTownIdInline(&npc->townData2, &other->townData2);
}
} // namespace

// 0x0024BE64
void SvPlayerBadges::Func24BE64(u32 index, u32 value)
{
    if (index < 24) {
        badgeValues[index].Add(value, 0xFFFFFFFF);
    }
}

// 0x0024BE84 (name is ours; no caller in code.bin)
// the first badge whose value reaches the threshold of its next level goes up one level (at most gold, 3)
void SvPlayerBadges::RaiseFirstReachedLevel()
{
    for (s32 i = 0; i < 24; i++) {
        if (IsLevelReached(i)) {
            const u8 index = i;
            if (index < 24 && badges[index] < LEVEL_GOLD) {
                badges[index]++;
            }
            return;
        }
    }
}

// 0x0024BEE0 (name is ours; no caller in code.bin)
// unk_0xE0 goes up by value; once it reaches unk_0xD8, unk_0xD8 is taken from it and unk_0xD8 becomes 0
void SvPlayerBadges::AddBadgesUnkE0(u32 value)
{
    unk_0xE0.Add(value, 0xFFFFFFFF);
    if (unk_0xE0.Get() >= unk_0xD8.Get()) {
        unk_0xE0.Sub(unk_0xD8.Get());
        unk_0xD8.Set(0);
    }
}

// 0x0027AAB0
void Func27AAB0(SvPlayerData* players, s32 days, const nn::fnd::DateTimeParameters* today)
{
    Func5C7230();
    for (u32 i = 0; i < TOWN_PLAYER_NUM; i++) {
        SvPlayer* player = &players->players[i];
        if (player->playerInfo.IsValid()) {
            Func6BD5A8(player, days, today, static_cast<u8>(i));
        }
    }
}

// 0x0027AC80
SvPlayer* Func27AC80(SvPlayerData* players, const SvNpcRef* npc)
{
    if (!npc->Func302050()) {
        return NULL;
    }
    for (s32 i = 0; i < static_cast<s32>(TOWN_PLAYER_NUM); i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player == NULL || !npc->Func302050()) {
            continue;
        }
        SvPlayerUnk8E08* data = &player->unk_0x8E08;
        if (data->Func309DC8() && data->unk_0x9 < 3 && data->IsVillagerOfPlayerUnk8E08(npc) && data != NULL) {
            return player;
        }
    }
    return NULL;
}

// 0x0027AD3C
SvPlayer* Func27AD3C(SvPlayerData* players, const SvNpcRef* npc)
{
    if (!npc->Func302050()) {
        return NULL;
    }
    for (s32 i = 0; i < static_cast<s32>(TOWN_PLAYER_NUM); i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player == NULL || !npc->Func302050()) {
            continue;
        }
        const s32 villager = GetGardenPlus()->data.npcData.villagers.Func118CB4(npc);
        SvPlayerUnk8D4C* data = &player->unk_0x8D4C;
        if (data->Func309DC8() && data->unk_0x9 == 0 && data->unk_0xF == villager && data != NULL) {
            return player;
        }
    }
    return NULL;
}

// 0x0027AE14
SvPlayer* Func27AE14(SvPlayerData* players, const SvNpcRef* npc)
{
    if (!npc->Func302050()) {
        return NULL;
    }
    for (s32 i = 0; i < static_cast<s32>(TOWN_PLAYER_NUM); i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player == NULL || !npc->Func302050()) {
            continue;
        }
        const s32 villager = GetGardenPlus()->data.npcData.villagers.Func118CB4(npc);
        SvPlayerUnk8D5C* data = &player->unk_0x8D5C;
        if (data->Func309DC8() && data->unk_0x9 < 2 && data->unk_0xF == villager && data != NULL) {
            return player;
        }
    }
    return NULL;
}

// 0x0027AEEC (the test of Func309DC8 is called, its result not used)
SvPlayer* Func27AEEC(SvPlayerData* players, const SvNpcRef* npc)
{
    if (!npc->Func302050()) {
        return NULL;
    }
    for (s32 i = 0; i < static_cast<s32>(TOWN_PLAYER_NUM); i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player == NULL || !npc->Func302050()) {
            continue;
        }
        const s32 villager = GetGardenPlus()->data.npcData.villagers.Func118CB4(npc);
        SvPlayerUnk8D6C* data = &player->unk_0x8D6C;
        data->Func309DC8();
        if (data->unk_0x9 != 1 && data->unk_0x14 == villager && data != NULL) {
            return player;
        }
    }
    return NULL;
}

// 0x0027AFB8
SvPlayer* Func27AFB8(SvPlayerData* players, const SvNpcRef* npc, u32 index)
{
    if (!npc->Func302050()) {
        return NULL;
    }
    for (s32 i = 0; i < static_cast<s32>(TOWN_PLAYER_NUM); i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player == NULL) {
            continue;
        }
        if (player->Func76EE94(npc, index) && &player->unk_0x8D84 != NULL) {
            return player;
        }
    }
    return NULL;
}

// 0x0027B07C
void Func27B07C(SvPlayerData* players, s32 days, const nn::fnd::DateTimeParameters* today)
{
    Func5C7230();
    for (u32 i = 0; i < TOWN_PLAYER_NUM; i++) {
        SvPlayer* player = &players->players[i];
        if (player->playerInfo.IsValid()) {
            Func1187E4(player, days, today, static_cast<u8>(i));
        }
    }
}

// 0x0027B138 (name is ours)
void SvPlayerOutfit::Clear()
{
    hat = SvFgName::s_Empty;
    accessory = SvFgName::s_Empty;
    topWear = SvFgName::s_Empty;
    underTopWear = SvFgName::s_Empty;
    bottomWear = SvFgName::s_Empty;
    socks = SvFgName::s_Empty;
    shoes = SvFgName::s_Empty;
    heldItem = SvFgName::s_Empty;
    unk_0x20 = 1;
}

// 0x0027B1AC (name after the address)
void SvPlayerOutfit::Func27B1AC()
{
    if (GetItemParamKind(GetTopWear()) == item::PARAM_KIND_DANDELION_PUFFS) {
        bottomWear = SvFgName::s_Empty;
    }
}

// 0x0027B1EC (name is ours)
void SvPlayerOutfit::RestoreUnderTopWear()
{
    SetTopWear(underTopWear);
}

// 0x0027B1F4 (name is ours)
void SvPlayerOutfit::SetTopWear(const SvFgName& item)
{
    SvFgName current(topWear);
    const item::Kind currentKind = current.GetKind();
    SvFgName next(item);
    if (next.GetKind() == item::KIND_TOPS_WET_SUIT) {
        // a wet suit goes over the tops, which are kept below it
        if (currentKind == item::KIND_TOPS_WET_SUIT) {
            topWear = item;
        } else if (GetItemClothesPart(&current) == item::CLOTHES_PART_TOPS) {
            underTopWear = topWear;
            topWear = item;
        } else {
            topWear = item;
            underTopWear = SvFgName(SvFgName::s_Empty);
        }
    } else {
        if (GetItemClothesPart(&next) != item::CLOTHES_PART_TOPS && currentKind == item::KIND_TOPS_WET_SUIT) {
            // the wet suit comes off: the tops below it are worn again
            topWear = underTopWear;
        } else {
            topWear = item;
        }
        underTopWear = SvFgName::s_Empty;
    }
}

// 0x0027B318 (name is ours)
void SvPlayerOutfit::SwapWithMannequin(SvMannequin* mannequin, bool withShoes)
{
    // 0x00AD65C0 (guard 0x0095D2F4)
    static SvMannequin s_Mannequin;
    s_Mannequin = *mannequin;
    bool takesHat = true;
    if (IsMiiMask(GetHat())) {
        // a Mii mask stays on when the mannequin has neither a hat nor an accessory
        if (!s_Mannequin.GetHat()->IsEmpty() || !s_Mannequin.GetAccessory()->IsEmpty()) {
            mannequin->hat = SvFgName::s_Empty;
            mannequin->accessory = SvFgName::s_Empty;
        } else {
            takesHat = false;
        }
    } else {
        mannequin->hat = *GetHat();
        mannequin->accessory = *GetAccessory();
    }
    if (Func76B014(GetTopWear())) {
        mannequin->topWear = *GetUnderTopWear();
        mannequin->bottomWear = *GetBottomWear();
    } else {
        mannequin->topWear = *GetTopWear();
        mannequin->bottomWear = *GetShownBottomWear();
    }
    if (withShoes) {
        mannequin->shoes = *GetShoes();
        if (Func76B014(GetTopWear())) {
            mannequin->socks = *GetSocks();
        } else {
            mannequin->socks = *GetShownSocks();
        }
    }

    if (takesHat) {
        hat = *s_Mannequin.GetHat();
        accessory = *s_Mannequin.GetAccessory();
    }
    if (Func76B014(GetTopWear())) {
        underTopWear = *s_Mannequin.GetTops();
    } else {
        SetTopWear(*s_Mannequin.GetTops());
    }
    bottomWear = *s_Mannequin.GetBottom();
    if (withShoes) {
        shoes = *s_Mannequin.GetShoes();
        socks = *s_Mannequin.GetSocks();
    }
}

// 0x0027B744 (name after the address; SvFgName::Func6BC820 for the items of the outfit: a Mii mask comes off, the
// hat, the tops and the held item go through SvFgName::Func76C010, a Santa sack in the hand becomes its dust)
void SvPlayerOutfit::Func27B744(u32 value)
{
    if (IsMiiMask(GetHat())) {
        hat = SvFgName::s_Empty;
    }
    if (!GetHat()->IsEmpty()) {
        hat = GetHat()->Func76C010(value);
    }
    if (!GetTopWear()->IsEmpty()) {
        SetTopWear(GetTopWear()->Func76C010(value));
    }
    if (!GetHeldItem()->IsEmpty()) {
        heldItem = GetHeldItem()->Func76C010(value);
    }
    if (GetHeldItem()->GetKind() == item::KIND_SANTA_SACK) {
        SvFgName item(*GetHeldItem());
        item.ChangeKind(item::KIND_SANTA_SACK, item::KIND_SANTA_SACK_DUST);
        heldItem = item;
    }
}

// 0x0027B964 (name is ours)
SvPlayerOutfit::SvPlayerOutfit(const SvFgName& hat, const SvFgName& accessory, const SvFgName& topWear,
                               const SvFgName& bottomWear, const SvFgName& socks, const SvFgName& shoes,
                               const SvFgName& heldItem)
    : hat(hat), accessory(accessory), topWear(topWear), underTopWear(SvFgName::s_Empty), bottomWear(bottomWear),
      socks(socks), shoes(shoes), heldItem(heldItem), unk_0x20(1)
{
}

// 0x0027B9E4 (name is ours)
SvPlayerOutfit::SvPlayerOutfit()
{
    Clear();
}

// 0x002FF70C (name is ours)
bool Func2FF70C(SvPlayerData* players, const SvPlayerId* player)
{
    return players->Find(player) != NULL;
}

// 0x0030EBF0 (name is ours)
SvPlayer* Func30EBF0(SvPlayerData* players, const SvNpcRef* npc)
{
    if (!npc->Func302050()) {
        return NULL;
    }
    for (u32 i = 0; i < 4; i++) {
        SvPlayer* player = static_cast<u8>(i) < 4 ? &players->players[static_cast<u8>(i)] : NULL;
        if (player == NULL || !npc->Func302050()) {
            continue;
        }
        SvPlayerUnk8DFA* record = &player->unk_0x8DFA;
        if (!record->Func309DC8() || record->unk_0x9 == 3) {
            continue;
        }
        s32 index = GetGardenPlus()->data.npcData.villagers.Func118CB4(npc);
        if ((record->villager == index || record->unk_0xC == index) && record != NULL) {
            return player;
        }
    }
    return NULL;
}

// 0x0030FA34 (name is ours)
bool IsPlayerBirthday(const SvPlayer* player, const nn::fnd::DateTimeParameters* date)
{
    if (!player->playerFlags.unk_0x5_3) {
        return false;
    }
    if (player->birthDay == 29 && player->birthMonth == 2 && !event::IsLeapYear(date->year)) {
        // the 29th of February counts as the 28th in other years
        return date->day == 28 && date->month == 2;
    }
    return player->birthMonth == date->month && player->birthDay == date->day;
}

// 0x005BC064 (name is ours)
void SvPlayer::SendMysteryCatLetter()
{
    SvMail mail;
    SvFgName paper(SvFgName::NAME_BUTTERFLY_PAPER);
    mail.Func306374("Mail_SP_Mysterycat", 1, &playerInfo, &paper, 25, NULL);
    mail.Func769154(SvFgName(SvFgName::NAME_PIC_OF_BLANCA), 1);
    if (!mail.Func2FF418(3, 0, NULL)) {
        // (399: no villager)
        filledWithFF.Func30D960(9, NPC_ID_VILLAGER_NUM, 0, 0);
    }
}

// 0x007168FC (name is ours)
bool SvPlayerBadges::IsLevelReached(u8 index) const
{
    if (badges[index] >= LEVEL_GOLD) {
        return false;
    }
    const u32 level = badges[index];
    const SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL) {
        return false;
    }
    const u32 threshold = GetBadgeParameterFile()->entries[index].thresholds[level];
    switch (index) {
    case 0:
    case 1:
    case 2:
    case 6:
    case 7:
    case 8:
    case 9:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 19:
    case 22:
    case 23:
        return threshold != 0 && threshold <= badgeValues[index].Get();
    case 3:
        // the share of the fish in the encyclopedia
        return GetUnlockedPercentOfKind(&player->unlockedItems, item::KIND_FISH) >= threshold;
    case 4:
        return GetUnlockedPercentOfKind(&player->unlockedItems, item::KIND_INSECT) >= threshold;
    case 5:
        return GetUnlockedPercentOfKind(&player->unlockedItems, item::KIND_DIVE_FISH) >= threshold;
    case 10:
        return PlayerGetOwnSvPlayer()->bankAmount.Get() >= threshold;
    case 11:
        return threshold != 0 && threshold <= unk_0xE0.Get();
    case 18:
        return GetUnlockedMarkedPercent(&player->unlockedItems, NULL, NULL) >= threshold;
    case 20: {
        // the awards of the Happy Home Academy (the level is not compared with the threshold)
        const u8 awards = player->hhaHouse.hhaAwardsUnlocked;
        if (level == 2) {
            return awards >= 8;
        }
        if (level == 1) {
            return awards >= 7;
        }
        if (level == 0) {
            return awards >= 4;
        }
        return false;
    }
    case 21:
        // the play time in hours
        return player->playtime / 3600 >= static_cast<s64>(threshold);
    }
    return false;
}

// 0x00716B94 (name is ours)
u32 SvPlayerBadges::GetHolePane(u32 index) const
{
    return GetBadgeParameterFile()->entries[index].panes[0];
}

// 0x00716BB0 (name is ours)
u32 SvPlayerBadges::CalcScore() const
{
    const u32 BRONZE_SCORE = 50000;
    const u32 SILVER_SCORE = 100000;
    const u32 GOLD_SCORE = 200000;
    u32 score = 0;
    s32 gold = 0;
    s32 silver = 0;
    s32 bronze = 0;
    for (s32 i = 0; i < static_cast<s32>(BADGE_NUM); i++) {
        switch (badges[static_cast<u8>(i)]) {
        case LEVEL_GOLD:
            score += GOLD_SCORE;
            gold++;
            // fall through
        case LEVEL_SILVER:
            score += SILVER_SCORE;
            silver++;
            // fall through
        case LEVEL_BRONZE:
            score += BRONZE_SCORE;
            bronze++;
            break;
        }
    }
    PlayerScoreRecord* record = GetPlayerScoreRecord();
    record->goldBadges = gold;
    record->silverBadges = silver;
    record->bronzeBadges = bronze;
    return score;
}

// 0x00716C38 (name is ours; no caller in code.bin)
u8 SvPlayerBadges::FindReachedLevel() const
{
    for (s32 i = 0; i < static_cast<s32>(BADGE_NUM); i++) {
        if (IsLevelReached(i)) {
            return i;
        }
    }
    return BADGE_NUM;
}

// 0x00716C78 (name is ours)
bool SvPlayerBadges::IsAnyLevelReached() const
{
    for (s32 i = 0; i < static_cast<s32>(BADGE_NUM); i++) {
        if (IsLevelReached(i)) {
            return true;
        }
    }
    return false;
}

// 0x00716CB8 (name is ours)
u32 SvPlayerBadges::GetMessage(u32 index, u32 level) const
{
    return GetBadgeParameterFile()->entries[index].messages[level - 1];
}

// 0x00716CDC (name is ours)
u32 SvPlayerBadges::GetPane(u32 index, u32 level) const
{
    return GetBadgeParameterFile()->entries[index].panes[level];
}

// (the villager is mini1 (index 0), mini2 (1) or one of both (2) of unk_0x8D84 of the player; false if Func302050 or
// Func309DC8 does not hold)
// 0x0076EE94
bool SvPlayer::Func76EE94(const SvNpcRef* npc, s32 index)
{
    if (!npc->Func302050()) {
        return false;
    }
    SvPlayerUnk8D84* data = &unk_0x8D84;
    if (!data->Func309DC8()) {
        return false;
    }
    for (s32 i = 0; i < 2; i++) {
        if (index == 2 || index == i) {
            if (IsSameNpcRef(data->GetMini(static_cast<u8>(i)), npc)) {
                return true;
            }
        }
    }
    return false;
}

namespace netgame {
// (the player of a save number: of the town or a copy of a player of another town; NULL for others)
// 0x003038EC
SvPlayer* Func3038EC(u32 saveNo)
{
    const PlayerSaveNumber save = static_cast<PlayerSaveNumber>(saveNo);
    if (SvIsValidPlayerSaveNo(save)) {
        return Func302030(&GetGardenPlus()->data.players, saveNo);
    }
    if (SvIsNetPlayerSaveNo(save)) {
        const u32 slot = SvGetNetPlayerSlot(save);
        if (slot < 4) {
            return &g_PlayerWork.netPlayerList.players.players[slot];
        }
    }
    return NULL;
}
} // namespace netgame

// 0x003091E4
PlayerOwnWork* Func3091E4()
{
    return &g_PlayerWork.own;
}

// 0x003091F0
SvPlayer* Func3091F0(PlayerOwnWork* work)
{
    return work->pPlayer;
}

// 0x0030A1FC
u32 SvPlayerData::GetIndex(const SvPlayer* player)
{
    if (player != NULL) {
        if (&players[0] == player) {
            return 0;
        }
        if (&players[1] == player) {
            return 1;
        }
        if (&players[2] == player) {
            return 2;
        }
        if (&players[3] == player) {
            return 3;
        }
    }
    return 4;
}

// 0x00716468 (name is ours)
bool SvPlayerUnk8FD0::Contains(s64 value) const
{
    if (value == 0) {
        return false;
    }
    for (u32 i = 0; i < 100; i++) {
        if (unk_0x0[i] == value) {
            return true;
        }
        if (unk_0x0[i] == 0) {
            break;
        }
    }
    return false;
}

// 0x007164BC (name is ours)
s32 SvPlayerUnk8FD0::GetCount() const
{
    s32 i;
    for (i = 0; i < 100; i++) {
        if (unk_0x0[i] == 0) {
            break;
        }
    }
    return i;
}

namespace {
// (inline) the row of s_HarvestIngredients of the dish: five dishes per group; the group 4 uses the rows of the
// group 3 (STR_Harvest has the four groups 0..3)
inline u32 GetHarvestDishRow(u8 dish)
{
    const u32 group = dish & 7;
    const u32 index = group * 5 + ((dish & 0x38) >> 3);
    if (group == 4) {
        return index - 5;
    }
    return index;
}
} // namespace

// 0x00716D00 (name is ours)
SvFgName SvPlayerSpecialMail::GetLastHarvestIngredient() const
{
    const u8 dish = harvestDish;
    const u32 group = dish & 7;
    u32 index = group * 5 + ((dish & 0x38) >> 3);
    if (group == 4) {
        index -= 5;
        if (index >= HARVEST_DISH_NUM) {
            return SvFgName(SvFgName::NAME_EMPTY);
        }
    }
    const SvFgName ingredient(static_cast<SvFgName::ID>(s_HarvestIngredients[index][HARVEST_INGREDIENT_NUM - 1]));
    return ingredient;
}

// 0x00716D78 (name is ours)
u16 SvPlayerSpecialMail::GetEntryValue(u32 kind) const
{
    for (s32 i = 0; i < static_cast<s32>(ENTRY_NUM); i++) {
        if (kind == (entries[i].flags & 0xF)) {
            return entries[i].value;
        }
    }
    return 0;
}

// 0x00716DB0 (name is ours)
SvFgName SvPlayerSpecialMail::PickHarvestIngredient(const SvFgName& exclude) const
{
    const u16* ingredients = s_HarvestIngredients[GetHarvestDishRow(harvestDish)];
    SearchCand<HARVEST_INGREDIENT_NUM> cand;
    cand.Reset();
    const SvPlayer* player = SvGetCurrentPlayer();
    for (u32 i = 0; i < HARVEST_INGREDIENT_NUM; i++) {
        const u16 ingredient = ingredients[i];
        bool isRemoved;
        if (SvFgName(static_cast<SvFgName::ID>(ingredient)).GetKind() == item::KIND_FISH ||
            SvFgName(static_cast<SvFgName::ID>(ingredient)).GetKind() == item::KIND_DIVE_FISH ||
            (!exclude.IsEmpty() && exclude.IsName(ingredient))) {
            isRemoved = true;
        } else {
            isRemoved = false;
        }
        if (!isRemoved) {
            if (player == NULL) {
                continue;
            }
            for (u32 slot = 0; slot < SvPlayerInventory::SIZE; slot++) {
                if (player->inventory.GetItem(slot, NULL)->IsName(ingredient)) {
                    isRemoved = true;
                    break;
                }
            }
        }
        if (isRemoved) {
            cand.Remove(i);
        }
    }
    if (cand.m_RestNum != 0) {
        const SvFgName ingredient(static_cast<SvFgName::ID>(ingredients[cand.Pick()]));
        return ingredient;
    }
    return SvFgName(SvFgName::NAME_EMPTY);
}

// 0x00716F90 (name is ours)
bool SvPlayerSpecialMail::IsEntryFlag5Set(u32 kind) const
{
    for (s32 i = 0; i < static_cast<s32>(ENTRY_NUM); i++) {
        if (kind == (entries[i].flags & 0xF)) {
            return (entries[i].flags & 0x20) >> 5;
        }
    }
    return false;
}

// 0x00716FD0 (name is ours)
bool SvPlayerSpecialMail::IsEntryFlag6Set(u32 kind) const
{
    for (s32 i = 0; i < static_cast<s32>(ENTRY_NUM); i++) {
        if (kind == (entries[i].flags & 0xF)) {
            return (entries[i].flags & 0x40) >> 6;
        }
    }
    return false;
}

// 0x00713758 (name is ours)
u8 GetValidFace(const SvPlayerAppearance* appearance)
{
    const u32 FACE_NUM = 12;
    return appearance->playerFeatures.face < FACE_NUM ? appearance->playerFeatures.face : 0;
}

// 0x00713798 (name is ours)
u8 GetTanLevel(const SvPlayerAppearance* appearance)
{
    const u32 TAN_NUM = 16;
    const u32 TAN_LEVEL_NUM = 8;
    const u8 tan = static_cast<u8>(appearance->playerFeatures.tan);
    const u32 level = (tan < TAN_NUM ? tan : 0) / 2;
    return level < TAN_LEVEL_NUM ? level : 0;
}

// 0x00713404 (name is ours)
bool SvPlayer::HasHatOrAccessoryFlag20() const
{
    const SvFgName hat = *playerAppearance.playerOutfit.GetHat();
    const item::ParamItemEntry* entry = item::GetParamItemEntry(hat);
    if (entry != NULL && (entry->unk_0x1B[1] & 0x20)) {
        return true;
    }
    const SvFgName accessory = *playerAppearance.playerOutfit.GetAccessory();
    entry = item::GetParamItemEntry(accessory);
    return entry != NULL && (entry->unk_0x1B[1] & 0x20);
}

// 0x0076E7C0 (name is ours)
u32 SvPlayer::GetDebtAmount() const
{
    return debtAmount.Get();
}

// 0x0071E9A4 (name is ours, after SvPlayerFlags::GetValue)
u32 SvPlayerUnk8F77::GetValue(u32 index) const
{
    switch (index) {
    case PLAYER_8F77_UNK_0x0_0:
        return unk_0x0_0;
    case PLAYER_8F77_UNK_0x0_1:
        return unk_0x0_1;
    case PLAYER_8F77_UNK_0x0_2:
        return unk_0x0_2;
    case PLAYER_8F77_UNK_0x0_3:
        return unk_0x0_3;
    case PLAYER_8F77_UNK_0x0_4:
        return unk_0x0_4;
    case PLAYER_8F77_UNK_0x0_5:
        return unk_0x0_5;
    case PLAYER_8F77_UNK_0x0_6:
        return unk_0x0_6;
    case PLAYER_8F77_UNK_0x0_7:
        return unk_0x0_7;
    case PLAYER_8F77_UNK_0x1_0:
        return unk_0x1_0;
    case PLAYER_8F77_UNK_0x1_1:
        return unk_0x1_1;
    case PLAYER_8F77_UNK_0x1_2:
        return unk_0x1_2;
    case PLAYER_8F77_UNK_0x1_3:
        return unk_0x1_3;
    case PLAYER_8F77_UNK_0x1_4:
        return unk_0x1_4;
    case PLAYER_8F77_UNK_0x1_5:
        return unk_0x1_5;
    case PLAYER_8F77_UNK_0x1_6:
        return unk_0x1_6;
    case PLAYER_8F77_UNK_0x1_7:
        return unk_0x1_7;
    case PLAYER_8F77_UNK_0x2_0:
        return unk_0x2_0;
    case PLAYER_8F77_UNK_0x2_1:
        return unk_0x2_1;
    case PLAYER_8F77_UNK_0x2_2:
        return unk_0x2_2;
    case PLAYER_8F77_UNK_0x2_3:
        return unk_0x2_3;
    case PLAYER_8F77_UNK_0x2_4:
        return unk_0x2_4;
    case PLAYER_8F77_UNK_0x2_5:
        return unk_0x2_5;
    case PLAYER_8F77_UNK_0x2_6:
        return unk_0x2_6;
    case PLAYER_8F77_UNK_0x2_7:
        return unk_0x2_7;
    case PLAYER_8F77_UNK_0x3_0:
        return unk_0x3_0;
    case PLAYER_8F77_UNK_0x3_1:
        return unk_0x3_1;
    case PLAYER_8F77_UNK_0x3_2:
        return unk_0x3_2;
    case PLAYER_8F77_UNK_0x3_3:
        return unk_0x3_3;
    case PLAYER_8F77_UNK_0x3_4:
        return unk_0x3_4;
    case PLAYER_8F77_UNK_0x3_5:
        return unk_0x3_5;
    case PLAYER_8F77_UNK_0x3_6:
        return unk_0x3_6;
    case PLAYER_8F77_UNK_0x3_7:
        return unk_0x3_7;
    case PLAYER_8F77_UNK_0x4_0:
        return unk_0x4_0;
    case PLAYER_8F77_UNK_0x4_1:
        return unk_0x4_1;
    case PLAYER_8F77_UNK_0x4_2:
        return unk_0x4_2;
    case PLAYER_8F77_UNK_0x4_3:
        return unk_0x4_3;
    case PLAYER_8F77_UNK_0x4_4:
        return unk_0x4_4;
    case PLAYER_8F77_UNK_0x4_5:
        return unk_0x4_5;
    case PLAYER_8F77_UNK_0x4_6:
        return unk_0x4_6;
    case PLAYER_8F77_UNK_0x4_7:
        return unk_0x4_7;
    case PLAYER_8F77_UNK_0x5_0:
        return unk_0x5_0;
    case PLAYER_8F77_UNK_0x5_1:
        return unk_0x5_1;
    case PLAYER_8F77_UNK_0x5_2:
        return unk_0x5_2;
    case PLAYER_8F77_UNK_0x5_3:
        return unk_0x5_3;
    case PLAYER_8F77_UNK_0x5_4:
        return unk_0x5_4;
    case PLAYER_8F77_UNK_0x5_5:
        return unk_0x5_5;
    case PLAYER_8F77_UNK_0x5_6:
        return unk_0x5_6;
    case PLAYER_8F77_UNK_0x5_7:
        return unk_0x5_7;
    case PLAYER_8F77_UNK_0x6_0:
        return unk_0x6_0;
    case PLAYER_8F77_UNK_0x6_1:
        return unk_0x6_1;
    case PLAYER_8F77_UNK_0x6_2:
        return unk_0x6_2;
    case PLAYER_8F77_UNK_0x6_3:
        return unk_0x6_3;
    case PLAYER_8F77_UNK_0x6_4:
        return unk_0x6_4;
    case PLAYER_8F77_UNK_0x6_5:
        return unk_0x6_5;
    case PLAYER_8F77_UNK_0x6_6:
        return unk_0x6_6;
    case PLAYER_8F77_UNK_0x6_7:
        return unk_0x6_7;
    case PLAYER_8F77_UNK_0x7_0:
        return unk_0x7_0;
    case PLAYER_8F77_UNK_0x7_5:
        return unk_0x7_5;
    case PLAYER_8F77_UNK_0x7_6:
        return unk_0x7_6;
    case PLAYER_8F77_UNK_0x7_7:
        return unk_0x7_7;
    case PLAYER_8F77_UNK_0x8_0:
        return unk_0x8_0;
    case PLAYER_8F77_UNK_0x8_1:
        return unk_0x8_1;
    case PLAYER_8F77_UNK_0x8_2:
        return unk_0x8_2;
    case PLAYER_8F77_UNK_0x8_3:
        return unk_0x8_3;
    case PLAYER_8F77_UNK_0x8_4:
        return unk_0x8_4;
    case PLAYER_8F77_UNK_0x8_5:
        return unk_0x8_5;
    case PLAYER_8F77_UNK_0x8_6:
        return unk_0x8_6;
    case PLAYER_8F77_UNK_0x8_7:
        return unk_0x8_7;
    case PLAYER_8F77_UNK_0x9_0:
        return unk_0x9_0;
    case PLAYER_8F77_UNK_0x9_1:
        return unk_0x9_1;
    case PLAYER_8F77_UNK_0x9_2:
        return unk_0x9_2;
    case PLAYER_8F77_UNK_0x9_3:
        return unk_0x9_3;
    case PLAYER_8F77_UNK_0x9_4:
        return unk_0x9_4;
    case PLAYER_8F77_UNK_0x9_5:
        return unk_0x9_5;
    case PLAYER_8F77_UNK_0x9_6:
        return unk_0x9_6;
    case PLAYER_8F77_UNK_0x9_7:
        return unk_0x9_7;
    case PLAYER_8F77_UNK_0xA_0:
        return unk_0xA_0;
    case PLAYER_8F77_UNK_0xA_1:
        return unk_0xA_1;
    case PLAYER_8F77_UNK_0xA_2:
        return unk_0xA_2;
    case PLAYER_8F77_UNK_0xA_3:
        return unk_0xA_3;
    case PLAYER_8F77_UNK_0xA_4:
        return unk_0xA_4;
    case PLAYER_8F77_UNK_0xA_5:
        return unk_0xA_5;
    case PLAYER_8F77_UNK_0xA_6:
        return unk_0xA_6;
    case PLAYER_8F77_UNK_0xA_7:
        return unk_0xA_7;
    case PLAYER_8F77_UNK_0xB_0:
        return unk_0xB_0;
    case PLAYER_8F77_UNK_0xB_1:
        return unk_0xB_1;
    case PLAYER_8F77_UNK_0xB_2:
        return unk_0xB_2;
    case PLAYER_8F77_UNK_0xB_3:
        return unk_0xB_3;
    case PLAYER_8F77_UNK_0xB_4:
        return unk_0xB_4;
    case PLAYER_8F77_UNK_0xB_5:
        return unk_0xB_5;
    case PLAYER_8F77_UNK_0xB_6:
        return unk_0xB_6;
    case PLAYER_8F77_UNK_0xB_7:
        return unk_0xB_7;
    case PLAYER_8F77_UNK_0xC_0:
        return unk_0xC_0;
    case PLAYER_8F77_UNK_0xC_1:
        return unk_0xC_1;
    case PLAYER_8F77_UNK_0xC_2:
        return unk_0xC_2;
    case PLAYER_8F77_UNK_0xC_3:
        return unk_0xC_3;
    case PLAYER_8F77_UNK_0xC_4:
        return unk_0xC_4;
    case PLAYER_8F77_UNK_0xC_5:
        return unk_0xC_5;
    case PLAYER_8F77_UNK_0xC_6:
        return unk_0xC_6;
    case PLAYER_8F77_UNK_0xC_7:
        return unk_0xC_7;
    case PLAYER_8F77_UNK_0xD_0:
        return unk_0xD_0;
    case PLAYER_8F77_UNK_0xD_1:
        return unk_0xD_1;
    case PLAYER_8F77_UNK_0xD_2:
        return unk_0xD_2;
    case PLAYER_8F77_UNK_0xD_3:
        return unk_0xD_3;
    case PLAYER_8F77_UNK_0xD_4:
        return unk_0xD_4;
    case PLAYER_8F77_UNK_0xD_5:
        return unk_0xD_5;
    case PLAYER_8F77_UNK_0xD_6:
        return unk_0xD_6;
    case PLAYER_8F77_UNK_0xD_7:
        return unk_0xD_7;
    case PLAYER_8F77_UNK_0xE_0:
        return unk_0xE_0;
    case PLAYER_8F77_UNK_0xE_1:
        return unk_0xE_1;
    case PLAYER_8F77_UNK_0xE_2:
        return unk_0xE_2;
    case PLAYER_8F77_UNK_0xE_3:
        return unk_0xE_3;
    case PLAYER_8F77_UNK_0xE_4:
        return unk_0xE_4;
    case PLAYER_8F77_UNK_0xE_5:
        return unk_0xE_5;
    case PLAYER_8F77_UNK_0xE_6:
        return unk_0xE_6;
    case PLAYER_8F77_UNK_0xE_7:
        return unk_0xE_7;
    case PLAYER_8F77_UNK_0xF_0:
        return unk_0xF_0;
    case PLAYER_8F77_UNK_0xF_1:
        return unk_0xF_1;
    case PLAYER_8F77_UNK_0xF_2:
        return unk_0xF_2;
    case PLAYER_8F77_UNK_0xF_3:
        return unk_0xF_3;
    case PLAYER_8F77_UNK_0xF_4:
        return unk_0xF_4;
    case PLAYER_8F77_UNK_0xF_5:
        return unk_0xF_5;
    case PLAYER_8F77_UNK_0xF_6:
        return unk_0xF_6;
    case PLAYER_8F77_UNK_0xF_7:
        return unk_0xF_7;
    case PLAYER_8F77_UNK_0x10_0:
        return unk_0x10_0;
    case PLAYER_8F77_UNK_0x10_1:
        return unk_0x10_1;
    case PLAYER_8F77_UNK_0x10_2:
        return unk_0x10_2;
    case PLAYER_8F77_UNK_0x10_3:
        return unk_0x10_3;
    case PLAYER_8F77_UNK_0x10_4:
        return unk_0x10_4;
    case PLAYER_8F77_UNK_0x10_5:
        return unk_0x10_5;
    case PLAYER_8F77_UNK_0x10_6:
        return unk_0x10_6;
    case PLAYER_8F77_UNK_0x10_7:
        return unk_0x10_7;
    case PLAYER_8F77_UNK_0x11_0:
        return unk_0x11_0;
    case PLAYER_8F77_UNK_0x11_1:
        return unk_0x11_1;
    case PLAYER_8F77_UNK_0x11_2:
        return unk_0x11_2;
    case PLAYER_8F77_UNK_0x11_6:
        return unk_0x11_6;
    case PLAYER_8F77_UNK_0x11_7:
        return unk_0x11_7;
    case PLAYER_8F77_UNK_0x12_0:
        return unk_0x12_0;
    case PLAYER_8F77_UNK_0x12_1:
        return unk_0x12_1;
    case PLAYER_8F77_UNK_0x13_3:
        return unk_0x13_3;
    case PLAYER_8F77_UNK_0x14_5:
        return unk_0x14_5;
    case PLAYER_8F77_UNK_0x15_2:
        return unk_0x15_2;
    case PLAYER_8F77_UNK_0x16_2:
        return unk_0x16_2;
    case PLAYER_8F77_UNK_0x17_2:
        return unk_0x17_2;
    case PLAYER_8F77_UNK_0x18_2:
        return unk_0x18_2;
    case PLAYER_8F77_UNK_0x19_3:
        return unk_0x19_3;
    case PLAYER_8F77_UNK_0x19_7:
        return unk_0x19_7;
    case PLAYER_8F77_UNK_0x1A_4:
        return unk_0x1A_4;
    case PLAYER_8F77_UNK_0x1A_5:
        return unk_0x1A_5;
    case PLAYER_8F77_UNK_0x1A_6:
        return unk_0x1A_6;
    case PLAYER_8F77_UNK_0x1A_7:
        return unk_0x1A_7;
    case PLAYER_8F77_UNK_0x1B_0:
        return unk_0x1B_0;
    case PLAYER_8F77_UNK_0x1B_1:
        return unk_0x1B_1;
    case PLAYER_8F77_UNK_0x1B_2:
        return unk_0x1B_2;
    case PLAYER_8F77_UNK_0x1B_3:
        return unk_0x1B_3;
    case PLAYER_8F77_UNK_0x1B_4:
        return unk_0x1B_4;
    case PLAYER_8F77_UNK_0x1B_5:
        return unk_0x1B_5;
    case PLAYER_8F77_UNK_0x1B_6:
        return unk_0x1B_6;
    case PLAYER_8F77_UNK_0x1B_7:
        return unk_0x1B_7;
    case PLAYER_8F77_UNK_0x1C_0:
        return unk_0x1C_0;
    case PLAYER_8F77_UNK_0x1C_1:
        return unk_0x1C_1;
    case PLAYER_8F77_UNK_0x1C_2:
        return unk_0x1C_2;
    case PLAYER_8F77_UNK_0x1C_3:
        return unk_0x1C_3;
    case PLAYER_8F77_UNK_0x1C_4:
        return unk_0x1C_4;
    case PLAYER_8F77_UNK_0x1C_5:
        return unk_0x1C_5;
    case PLAYER_8F77_UNK_0x1C_6:
        return unk_0x1C_6;
    case PLAYER_8F77_UNK_0x1C_7:
        return unk_0x1C_7;
    case PLAYER_8F77_UNK_0x1D_0:
        return unk_0x1D_0;
    case PLAYER_8F77_UNK_0x1D_1:
        return unk_0x1D_1;
    case PLAYER_8F77_UNK_0x1D_2:
        return unk_0x1D_2;
    case PLAYER_8F77_UNK_0x1D_3:
        return unk_0x1D_3;
    case PLAYER_8F77_UNK_0x1D_4:
        return unk_0x1D_4;
    case PLAYER_8F77_UNK_0x1E_6:
        return unk_0x1E_6;
    case PLAYER_8F77_UNK_0x1E_7:
        return unk_0x1E_7;
    case PLAYER_8F77_UNK_0x1F_0:
        return unk_0x1F_0;
    case PLAYER_8F77_UNK_0x1F_1:
        return unk_0x1F_1;
    case PLAYER_8F77_UNK_0x1F_2:
        return unk_0x1F_2;
    case PLAYER_8F77_UNK_0x1F_3:
        return unk_0x1F_3;
    case PLAYER_8F77_UNK_0x1F_4:
        return unk_0x1F_4;
    case PLAYER_8F77_UNK_0x1F_5:
        return unk_0x1F_5;
    case PLAYER_8F77_UNK_0x1F_6:
        return unk_0x1F_6;
    case PLAYER_8F77_UNK_0x1F_7:
        return unk_0x1F_7;
    case PLAYER_8F77_UNK_0x20_0:
        return unk_0x20_0;
    case PLAYER_8F77_UNK_0x20_1:
        return unk_0x20_1;
    case PLAYER_8F77_UNK_0x20_2:
        return unk_0x20_2;
    case PLAYER_8F77_UNK_0x20_3:
        return unk_0x20_3;
    case PLAYER_8F77_UNK_0x20_4:
        return unk_0x20_4;
    case PLAYER_8F77_UNK_0x20_5:
        return unk_0x20_5;
    default:
        return 0xFFFFFFFF;
    }
}

// 0x0020C5E0 (name is ours)
SvPlayerDesigns::SvPlayerDesigns()
{
    // (only the designs are built)
}

// 0x0020C4C8 (name is ours)
// 0x00713388 (copy)
SvMyDesign* SvPlayerDesigns::GetDesign(u32 index)
{
    if (index >= NUM) {
        return patterns;
    }
    return &patterns[index];
}

// 0x0020C50C (name is ours)
// 0x007133B4 (copy)
const SvMyDesign* SvPlayerDesigns::GetDesign(u32 index) const
{
    if (index >= NUM) {
        return patterns;
    }
    return &patterns[index];
}

// 0x0020C4E0 (name is ours)
bool SvPlayerDesigns::SetDesign(u32 index, const SvMyDesign* src)
{
    if (index >= NUM) {
        return false;
    }
    patterns[index].Assign(src);
    return true;
}

// 0x0020C524 (name is ours)
void SvPlayerDesigns::ClearGuestDesignFlags()
{
    for (u32 i = 0; i < NUM; i++) {
        patterns[i].isGuestDesign = 0;
    }
}

// 0x007133CC (name is ours)
bool SvPlayerDesigns::HasGuestDesign() const
{
    for (const SvMyDesign* design = patterns; design < &patterns[NUM]; design++) {
        if (design->isGuestDesign != 0) {
            return true;
        }
    }
    return false;
}

// 0x0020C570 (name is ours)
void SvPlayerDesigns::Reset()
{
    for (u32 i = 0; i < NUM; i++) {
        patterns[i].ResetToTemplate(22);
        patternOrder[i] = i;
    }
}

// 0x0020C5B4 (name is ours)
void SvPlayerDesigns::SwapOrder(u32 a, u32 b)
{
    const u8 place = patternOrder[a];
    patternOrder[a] = patternOrder[b];
    patternOrder[b] = place;
}

// 0x007133A0 (name is ours)
u8 SvPlayerDesigns::GetOrderedIndex(u32 place) const
{
    return patternOrder[place];
}

// 0x0076F0E8
u32 SvPlayer::GetDebt() const
{
    if (unk_0x8F77.unk_0xC_4 || playerFlags.houseUpgradeFinished) {
        return 0;
    }
    return debtAmount.Get();
}

// 0x00312558 (name is ours)
bool AddPermitPoints(SvPlayer* player, s32 points, bool isFromVillager)
{
    SvPlayerFlags* flags = &player->playerFlags;
    if (!flags->playerSetNameAndTownName || points <= 0 || flags->permitFinished) {
        return false;
    }
    u32 total = flags->GetPermitPoints() + points;
    if (flags->knowsPermitRequirements) {
        if (isFromVillager) {
            total += 2;
        }
        if (total > 100) {
            total = 100;
        }
    } else {
        if (!isFromVillager) {
            return false;
        }
        if (total > 50) {
            total = 50;
        }
    }
    flags->SetPermitPoints(total);
    return true;
}

// 0x00717478
bool SvEmoticons::HasAny() const
{
    for (s32 i = 0; i < 0x28; i++) {
        if (emoticons[i] != 0) {
            return true;
        }
    }
    return false;
}

// 0x006F0714
SvPlayerUnlockedItems::SvPlayerUnlockedItems()
{
    Clear();
}

// 0x0024AC40
SvPlayerUnlockedItems& SvPlayerUnlockedItems::operator=(const SvPlayerUnlockedItems& other)
{
    for (u32 i = 0; i < 0xBA; i++) {
        bits[i] = other.bits[i];
    }
    return *this;
}
