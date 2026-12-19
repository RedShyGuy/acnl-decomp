#pragma once

#include "decomp.h"
#include "Item/item_Api.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvPlayer.h"

// The clothes of the player (SvPlayerOutfit) or of a mannequin (SvMannequin), whichever is set (all names are ours). The
// getters give the item of the part only if it fits there (else SvFgName::s_Empty; a wet suit leaves no bottom and no
// socks); the item window puts the clothes of the pockets on with it (ItemDragWindow::Equip).
class OutfitAccessor
{
public:
    OutfitAccessor(SvMannequin* mannequin); // 0x001AD88C
    OutfitAccessor(SvPlayerOutfit* outfit); // 0x001AD89C

    // (inline, copies in the shared area; the original calls them)
    DECOMP_EMIT_COPY DECOMP_NOINLINE inline const SvFgName* GetBottom() const; // 0x0070BAD8
    DECOMP_EMIT_COPY DECOMP_NOINLINE inline const SvFgName* GetHat() const; // 0x0070BB3C
    DECOMP_EMIT_COPY DECOMP_NOINLINE inline const SvFgName* GetAccessory() const; // 0x0070BB94
    DECOMP_EMIT_COPY DECOMP_NOINLINE inline const SvFgName* GetHeldItem() const; // 0x0070BBD8
    DECOMP_EMIT_COPY DECOMP_NOINLINE inline const SvFgName* GetTops() const; // 0x0070BC08
    DECOMP_EMIT_COPY DECOMP_NOINLINE inline const SvFgName* GetShoes() const; // 0x0070BC4C
    DECOMP_EMIT_COPY DECOMP_NOINLINE inline const SvFgName* GetSocks() const; // 0x0070BC90

    void SetBottom(const SvFgName& item); // 0x001AD788
    void SetHat(const SvFgName& item); // 0x001AD7B4
    void SetAccessory(const SvFgName& item); // 0x001AD7DC
    void SetTops(const SvFgName& item); // 0x001AD808
    void SetShoes(const SvFgName& item); // 0x001AD834
    void SetSocks(const SvFgName& item); // 0x001AD860

    SvPlayerOutfit* m_pOutfit;   // 0x0
    SvMannequin* m_pMannequin;   // 0x4
};
ASSERT_SIZE(OutfitAccessor, 0x8);

// a wet suit as tops: no bottom and no socks
inline bool IsWetSuitTops(const SvPlayerOutfit* outfit)
{
    const SvFgName* tops = GetItemClothesPart(&outfit->topWear) == item::CLOTHES_PART_TOPS ? &outfit->topWear : &SvFgName::s_Empty;
    return tops->GetKind() == item::KIND_TOPS_WET_SUIT;
}

inline const SvFgName* OutfitAccessor::GetBottom() const
{
    if (m_pOutfit != NULL) {
        if (!IsWetSuitTops(m_pOutfit) && GetItemClothesPart(&m_pOutfit->bottomWear) == item::CLOTHES_PART_BOTTOMS) {
            return &m_pOutfit->bottomWear;
        }
        return &SvFgName::s_Empty;
    }
    if (m_pMannequin == NULL) {
        return &SvFgName::s_Empty;
    }
    return m_pMannequin->GetBottom();
}

inline const SvFgName* OutfitAccessor::GetHat() const
{
    if (m_pOutfit != NULL) {
        if (IsMiiMask(&m_pOutfit->hat) || GetItemClothesPart(&m_pOutfit->hat) == item::CLOTHES_PART_HAT) {
            return &m_pOutfit->hat;
        }
        return &SvFgName::s_Empty;
    }
    if (m_pMannequin == NULL) {
        return &SvFgName::s_Empty;
    }
    return m_pMannequin->GetHat();
}

inline const SvFgName* OutfitAccessor::GetAccessory() const
{
    if (m_pOutfit != NULL) {
        if (GetItemClothesPart(&m_pOutfit->accessory) == item::CLOTHES_PART_ACCESSORY) {
            return &m_pOutfit->accessory;
        }
        return &SvFgName::s_Empty;
    }
    if (m_pMannequin == NULL) {
        return &SvFgName::s_Empty;
    }
    return m_pMannequin->GetAccessory();
}

inline const SvFgName* OutfitAccessor::GetHeldItem() const
{
    if (m_pOutfit != NULL && m_pOutfit->heldItem.Func30BB68()) {
        return &m_pOutfit->heldItem;
    }
    return &SvFgName::s_Empty;
}

inline const SvFgName* OutfitAccessor::GetTops() const
{
    if (m_pOutfit != NULL) {
        if (GetItemClothesPart(&m_pOutfit->topWear) == item::CLOTHES_PART_TOPS) {
            return &m_pOutfit->topWear;
        }
        return &SvFgName::s_Empty;
    }
    if (m_pMannequin == NULL) {
        return &SvFgName::s_Empty;
    }
    return m_pMannequin->GetTops();
}

inline const SvFgName* OutfitAccessor::GetShoes() const
{
    if (m_pOutfit != NULL) {
        if (GetItemClothesPart(&m_pOutfit->shoes) == item::CLOTHES_PART_SHOES) {
            return &m_pOutfit->shoes;
        }
        return &SvFgName::s_Empty;
    }
    if (m_pMannequin == NULL) {
        return &SvFgName::s_Empty;
    }
    return m_pMannequin->GetShoes();
}

inline const SvFgName* OutfitAccessor::GetSocks() const
{
    if (m_pOutfit != NULL) {
        if (!IsWetSuitTops(m_pOutfit) && GetItemClothesPart(&m_pOutfit->socks) == item::CLOTHES_PART_SOCKS) {
            return &m_pOutfit->socks;
        }
        return &SvFgName::s_Empty;
    }
    if (m_pMannequin == NULL) {
        return &SvFgName::s_Empty;
    }
    return m_pMannequin->GetSocks();
}
