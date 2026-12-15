#pragma once

#include "decomp.h"
#include "Exchange/dExchangeModelBank.h"
#include "Item/dResLoader.h"
#include "Item/item_Api.h"

// The bank of the bottoms of the player (class name from the RTTI; the member name is ours): per slot the model file
// (loader 0) and the item file (loader 1). Items that are not bottoms (item::CLOTHES_PART_BOTTOMS) are replaced by
// NAME_NO_BOTTOMS_MALE or NAME_NO_BOTTOMS_FEMALE (m_IsMale).
// RTTI 17PlayerBottomsBank @ 0x008CC528
// vtable 0x008F3BB4 (vptr 0x008F3BBC), offset_to_top 0, 11 entries
// vtable 0x008F3BE8 (vptr 0x008F3BF0), offset_to_top -1160, 3 entries
class PlayerBottomsBank
    : public ::ExchangeModelBank<17829u, BankVramConfig<500u, 2u, 2800u, 2u, false>,
                                 ExchangeBankKeywordFgNameEx<SvFgName::NAME_BANK_KEYWORD_EMPTY>, item::ResLoader, 2u, true>
{
public:
    typedef ExchangeBankKeywordFgNameEx<SvFgName::NAME_BANK_KEYWORD_EMPTY> Keyword;

    PlayerBottomsBank(); // 0x002D0C98
    virtual ~PlayerBottomsBank(); // 0x002D0E88 slot 0x00

    virtual bool LoadResource(const Keyword& keyword, u32 slot) override; // 0x002D0728 slot 0x10
    virtual s32 LoadResourceSplit(const Keyword& keyword, u32 slot) override; // 0x002D0AD8 slot 0x14
    virtual bool Initialize(const Keyword& keyword, u32 slot, bool isReady) override; // 0x002D0888 slot 0x18
    virtual bool Finalize(const Keyword& keyword, u32 slot) override; // 0x002D0A78 slot 0x1C
    // the shown model is drawn this frame (BsPlayerMgr::MODEL_LIST_BOTTOMS)
    void RequestDraw(u32 sceneIdx); // (sceneIdx: not read, PlayerModel passes 0) 0x002D06D4

private:
    // (inline) the item that is loaded for keyword
    void GetItem(SvFgName* item) const
    {
        if (GetItemClothesPart(item) != item::CLOTHES_PART_BOTTOMS) {
            if (m_IsMale) {
                *item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_NO_BOTTOMS_MALE));
            } else {
                *item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_NO_BOTTOMS_FEMALE));
            }
        }
    }

public:
    bool m_IsMale; // 0x4A8 (PlayerModel::Setup: 1 & ~SvPlayerId::gender)
};
ASSERT_SIZE(PlayerBottomsBank, 0x4AC);
