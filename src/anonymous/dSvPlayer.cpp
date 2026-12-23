// Classes from the anonymous namespace of the original dSvPlayer.cpp (and the game code of that file that uses them)

#include "decomp.h"
#include "sead/seadDelegate1.h"
#include "Other/dDayHelpers.h"
#include "Other/dHeapInit.h"
#include "Item/item_Api.h"
#include "script/dPhrase.h"
#include "script/dWordFix.h"
#include "sead/seadExpHeap.h"
#include "script/dScriptExtern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Sv/dSvTown.h"

namespace {

// (names are ours) the delegate of the letter of the Happy Home Designer import ("Mail_SP_Takumi"): the phrase gets the
// name of the item (the delegate is the object itself)
// vtable 0x0088FEFC (vptr 0x0088FF04), offset_to_top 0, 2 entries
class TakumiImportPhrase : public sead::Delegate1<TakumiImportPhrase, script::Phrase*>
{
public:
    explicit TakumiImportPhrase(SvFgName::ID item) : sead::Delegate1<TakumiImportPhrase, script::Phrase*>(this, &TakumiImportPhrase::SetItemName), m_Item(item) {}

    void SetItemName(script::Phrase* phrase); // 0x004DD264

    SvFgName m_Item; // 0x10
};

// 0x004DD264 (name is ours)
inline void TakumiImportPhrase::SetItemName(script::Phrase* phrase)
{
    const script::WordFix<33> name = m_Item.GetName(NULL);
    phrase->SetWord2C0(name, 0);
}

} // namespace

// the instances of the delegate of TakumiImportPhrase
// 0x008146C4 slot 0x00
template void sead::Delegate1<TakumiImportPhrase, script::Phrase*>::invoke(script::Phrase*);
// 0x0082A1D0 slot 0x04
template sead::IDelegate1<script::Phrase*>* sead::Delegate1<TakumiImportPhrase, script::Phrase*>::clone(sead::Heap*) const;

// (names are ours) the letters of the Happy Home Designer import of a player (playerFlags.unk_0x2C_1: 0 none, 1 the first
// letter is due, 2 the first letter was sent, 3 done; with townFlags.unk_0xD_2 also states 0 and 2 go on): the first
// letter (label 1, or label 2 with the item NAME_NOOKS_HOMES_MODEL when the Nooklings' shop is upgraded), then once the shop
// is upgraded the second letter (label 3) and all items of GROUP_HAPPY_HOME_DESIGNER are unlocked in the catalog. The other
// parameters are not read.
// 0x006BD5A8
void Func6BD5A8(SvPlayer* player, s32 days, const nn::fnd::DateTimeParameters* today, u32 index)
{
    (void)days;
    (void)today;
    (void)index;
    if (!(GetGardenPlus()->data.townData.townFlags.unk_0xD_2 && player->playerFlags.unk_0x2C_1 < 3) &&
        player->playerFlags.unk_0x2C_1 != 1) {
        return;
    }
    const u32 state = player->playerFlags.unk_0x2C_1;
    SvMail mail;
    const bool isShopUpgraded = GetGardenPlus()->data.townData.shops.shopZakka.nooklingState != 0;
    TakumiImportPhrase phrase(static_cast<SvFgName::ID>(SvFgName::NAME_NOOKS_HOMES_MODEL));
    switch (state) {
    case 0:
    case 1: {
        player->playerFlags.unk_0x2C_1 = 1;
        bool isWritten;
        if (isShopUpgraded) {
            SvFgName paper(static_cast<SvFgName::ID>(SvFgName::NAME_LOVELY_PAPER));
            isWritten = mail.Func306374("Mail_SP_Takumi", 2, &player->playerInfo, &paper, 31, &phrase);
        } else {
            SvFgName paper(static_cast<SvFgName::ID>(SvFgName::NAME_LOVELY_PAPER));
            isWritten = mail.Func306374("Mail_SP_Takumi", 1, &player->playerInfo, &paper, 31, &phrase);
        }
        if (!isWritten) {
            return;
        }
        mail.Func769154(phrase.m_Item, 0);
        break;
    }
    case 2: {
        if (!isShopUpgraded) {
            return;
        }
        SvFgName paper(static_cast<SvFgName::ID>(SvFgName::NAME_LOVELY_PAPER));
        if (!mail.Func306374("Mail_SP_Takumi", 3, &player->playerInfo, &paper, 31, NULL)) {
            return;
        }
        break;
    }
    }
    if (!mail.Func2FF418(5, 1, NULL)) {
        return;
    }
    if (isShopUpgraded) {
        SvFgNameSet set;
        set.SetupFgNameSet(item::GROUP_HAPPY_HOME_DESIGNER);
        const u32 num = set.Func302FC0();
        SvFgName* items = static_cast<SvFgName*>(HeapInit::s_pWorkHeap->tryAlloc(num * sizeof(SvFgName), 4));
        Func30031C(items, num, &set);
        for (u32 i = 0; i < num; i++) {
            player->unlockedItems.Unlock(items[i], false);
        }
        HeapInit::s_pWorkHeap->free(items);
        player->playerFlags.unk_0x2C_1 = 3;
    } else {
        player->playerFlags.unk_0x2C_1 = 2;
    }
}
