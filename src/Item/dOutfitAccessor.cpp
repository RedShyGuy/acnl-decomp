#include "Item/dOutfitAccessor.h"

// 0x001AD788 (name is ours)
void OutfitAccessor::SetBottom(const SvFgName& item)
{
    if (m_pOutfit != NULL) {
        m_pOutfit->bottomWear = item;
    } else if (m_pMannequin != NULL) {
        m_pMannequin->bottomWear = item;
    }
}

// 0x001AD7B4 (name is ours)
void OutfitAccessor::SetHat(const SvFgName& item)
{
    if (m_pOutfit != NULL) {
        m_pOutfit->hat = item;
    } else if (m_pMannequin != NULL) {
        m_pMannequin->hat = item;
    }
}

// 0x001AD7DC (name is ours)
void OutfitAccessor::SetAccessory(const SvFgName& item)
{
    if (m_pOutfit != NULL) {
        m_pOutfit->accessory = item;
    } else if (m_pMannequin != NULL) {
        m_pMannequin->accessory = item;
    }
}

// 0x001AD808 (name is ours)
void OutfitAccessor::SetTops(const SvFgName& item)
{
    if (m_pOutfit != NULL) {
        m_pOutfit->SetTopWear(item);
    } else if (m_pMannequin != NULL) {
        m_pMannequin->topWear = item;
    }
}

// 0x001AD834 (name is ours)
void OutfitAccessor::SetShoes(const SvFgName& item)
{
    if (m_pOutfit != NULL) {
        m_pOutfit->shoes = item;
    } else if (m_pMannequin != NULL) {
        m_pMannequin->shoes = item;
    }
}

// 0x001AD860 (name is ours)
void OutfitAccessor::SetSocks(const SvFgName& item)
{
    if (m_pOutfit != NULL) {
        m_pOutfit->socks = item;
    } else if (m_pMannequin != NULL) {
        m_pMannequin->socks = item;
    }
}

// 0x001AD88C (name is ours)
OutfitAccessor::OutfitAccessor(SvMannequin* mannequin) : m_pOutfit(NULL), m_pMannequin(mannequin)
{
}

// 0x001AD89C (name is ours)
OutfitAccessor::OutfitAccessor(SvPlayerOutfit* outfit) : m_pOutfit(outfit), m_pMannequin(NULL)
{
}
