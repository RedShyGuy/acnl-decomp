// (the one translation unit with the copies of the NpcCampingCarInfo getters)
#define NPC_CAMPING_CAR_INFO_EMIT_COPY DECOMP_EMIT_COPY

#include "Npc/dNpcCampingCarInfoLoader.h"
#include "Npc/npc_Extern.h"
#include "Other/dHeapInit.h"
#include "sead/seadExpHeap.h"
#include "sead/seadFixedSafeString.h"
#include "ssys/ma/dFile.h"
#include "ssys/ma/dLoadSplit.h"

// 0x003358DC (name is ours)
bool NpcCampingCarInfoLoader::Cancel()
{
    if (m_InfoState == STATE_NONE) {
        return true;
    }
    if (!RequestCancel()) {
        return false;
    }
    m_InfoState = STATE_NONE;
    return true;
}

// 0x00335914 (name is ours)
bool NpcCampingCarInfoLoader::Load(const char* model, sead::Heap* heap, u32 unused)
{
    (void)unused;
    if (model == NULL || m_InfoState >= STATE_LOADING) {
        return true;
    }
    sead::FixedSafeString<128> path;
    switch (m_InfoState) {
    case STATE_NONE:
        path.format("NpcCampingCarInfo/camp_%s.bin", model);
        if (ssys::ma::File::IsExist(path)) {
            m_InfoState = STATE_FOUND;
            break;
        }
        m_InfoState = STATE_FALLBACK;
        // fall through
    case STATE_FALLBACK:
        path.format("NpcCampingCarInfo/camp_%s.bin", "wol04");
        break;
    }
    if (heap == NULL) {
        heap = HeapInit::s_pStageHeap;
    }
    if (!Read(path, heap)) {
        return false;
    }
    m_InfoState = STATE_LOADING;
    return true;
}

// 0x00335A28 (name is ours)
bool NpcCampingCarInfoLoader::LoadForNpc(u16 npcId, sead::Heap* heap, u32 unused)
{
    const char* model;
    if (!IsValidNpcId(npcId) || (model = GetCampingCarModelName(npcId)) == NULL) {
        model = "wol04";
    }
    return Load(model, heap, unused);
}

// 0x00335AB0 slot 0x00
// 0x00335AA0 (deleting dtor)
NpcCampingCarInfoLoader::~NpcCampingCarInfoLoader()
{
    // empty (in the original too)
}

// (in the collection area 0x725xxx; called from the Thumb code through the veneer 0x0030A1A0)
// 0x00725244 (name is ours)
char* GetCampingCarInfoModelName(NpcCampingCarInfo* info)
{
    info->modelNameEnd = '\0';
    return info->modelName;
}

namespace {
// the getters of the fields of an element (the copies in the shared area, called through the tables of the accessors)
typedef u16 (NpcCampingCarInfo::*U16Getter)() const;
typedef s8 (NpcCampingCarInfo::*S8Getter)() const;
typedef u8 (NpcCampingCarInfo::*U8Getter)() const;
} // namespace

// 0x0071FF94 (name is ours)
// (the tables of member function pointers are local arrays: items 0x00881CD4, flags 0x00881D94, x 0x00881E54,
// z 0x00881F14, layers 0x00881FD4)
FgPlacement NpcCampingCarInfo::GetPlacement(u32 index) const
{
    const U16Getter items[PLACED_ITEM_NUM] = {
        &NpcCampingCarInfo::GetPlacedItem0, &NpcCampingCarInfo::GetPlacedItem1, &NpcCampingCarInfo::GetPlacedItem2,
        &NpcCampingCarInfo::GetPlacedItem3, &NpcCampingCarInfo::GetPlacedItem4, &NpcCampingCarInfo::GetPlacedItem5,
        &NpcCampingCarInfo::GetPlacedItem6, &NpcCampingCarInfo::GetPlacedItem7, &NpcCampingCarInfo::GetPlacedItem8,
        &NpcCampingCarInfo::GetPlacedItem9, &NpcCampingCarInfo::GetPlacedItem10, &NpcCampingCarInfo::GetPlacedItem11,
        &NpcCampingCarInfo::GetPlacedItem12, &NpcCampingCarInfo::GetPlacedItem13, &NpcCampingCarInfo::GetPlacedItem14,
        &NpcCampingCarInfo::GetPlacedItem15, &NpcCampingCarInfo::GetPlacedItem16, &NpcCampingCarInfo::GetPlacedItem17,
        &NpcCampingCarInfo::GetPlacedItem18, &NpcCampingCarInfo::GetPlacedItem19, &NpcCampingCarInfo::GetPlacedItem20,
        &NpcCampingCarInfo::GetPlacedItem21, &NpcCampingCarInfo::GetPlacedItem22, &NpcCampingCarInfo::GetPlacedItem23,
    };
    const U16Getter flags[PLACED_ITEM_NUM] = {
        &NpcCampingCarInfo::GetPlacedItemFlags0, &NpcCampingCarInfo::GetPlacedItemFlags1,
        &NpcCampingCarInfo::GetPlacedItemFlags2, &NpcCampingCarInfo::GetPlacedItemFlags3,
        &NpcCampingCarInfo::GetPlacedItemFlags4, &NpcCampingCarInfo::GetPlacedItemFlags5,
        &NpcCampingCarInfo::GetPlacedItemFlags6, &NpcCampingCarInfo::GetPlacedItemFlags7,
        &NpcCampingCarInfo::GetPlacedItemFlags8, &NpcCampingCarInfo::GetPlacedItemFlags9,
        &NpcCampingCarInfo::GetPlacedItemFlags10, &NpcCampingCarInfo::GetPlacedItemFlags11,
        &NpcCampingCarInfo::GetPlacedItemFlags12, &NpcCampingCarInfo::GetPlacedItemFlags13,
        &NpcCampingCarInfo::GetPlacedItemFlags14, &NpcCampingCarInfo::GetPlacedItemFlags15,
        &NpcCampingCarInfo::GetPlacedItemFlags16, &NpcCampingCarInfo::GetPlacedItemFlags17,
        &NpcCampingCarInfo::GetPlacedItemFlags18, &NpcCampingCarInfo::GetPlacedItemFlags19,
        &NpcCampingCarInfo::GetPlacedItemFlags20, &NpcCampingCarInfo::GetPlacedItemFlags21,
        &NpcCampingCarInfo::GetPlacedItemFlags22, &NpcCampingCarInfo::GetPlacedItemFlags23,
    };
    const S8Getter xs[PLACED_ITEM_NUM] = {
        &NpcCampingCarInfo::GetPlacedItemX0, &NpcCampingCarInfo::GetPlacedItemX1, &NpcCampingCarInfo::GetPlacedItemX2,
        &NpcCampingCarInfo::GetPlacedItemX3, &NpcCampingCarInfo::GetPlacedItemX4, &NpcCampingCarInfo::GetPlacedItemX5,
        &NpcCampingCarInfo::GetPlacedItemX6, &NpcCampingCarInfo::GetPlacedItemX7, &NpcCampingCarInfo::GetPlacedItemX8,
        &NpcCampingCarInfo::GetPlacedItemX9, &NpcCampingCarInfo::GetPlacedItemX10,
        &NpcCampingCarInfo::GetPlacedItemX11, &NpcCampingCarInfo::GetPlacedItemX12,
        &NpcCampingCarInfo::GetPlacedItemX13, &NpcCampingCarInfo::GetPlacedItemX14,
        &NpcCampingCarInfo::GetPlacedItemX15, &NpcCampingCarInfo::GetPlacedItemX16,
        &NpcCampingCarInfo::GetPlacedItemX17, &NpcCampingCarInfo::GetPlacedItemX18,
        &NpcCampingCarInfo::GetPlacedItemX19, &NpcCampingCarInfo::GetPlacedItemX20,
        &NpcCampingCarInfo::GetPlacedItemX21, &NpcCampingCarInfo::GetPlacedItemX22,
        &NpcCampingCarInfo::GetPlacedItemX23,
    };
    const S8Getter zs[PLACED_ITEM_NUM] = {
        &NpcCampingCarInfo::GetPlacedItemZ0, &NpcCampingCarInfo::GetPlacedItemZ1, &NpcCampingCarInfo::GetPlacedItemZ2,
        &NpcCampingCarInfo::GetPlacedItemZ3, &NpcCampingCarInfo::GetPlacedItemZ4, &NpcCampingCarInfo::GetPlacedItemZ5,
        &NpcCampingCarInfo::GetPlacedItemZ6, &NpcCampingCarInfo::GetPlacedItemZ7, &NpcCampingCarInfo::GetPlacedItemZ8,
        &NpcCampingCarInfo::GetPlacedItemZ9, &NpcCampingCarInfo::GetPlacedItemZ10,
        &NpcCampingCarInfo::GetPlacedItemZ11, &NpcCampingCarInfo::GetPlacedItemZ12,
        &NpcCampingCarInfo::GetPlacedItemZ13, &NpcCampingCarInfo::GetPlacedItemZ14,
        &NpcCampingCarInfo::GetPlacedItemZ15, &NpcCampingCarInfo::GetPlacedItemZ16,
        &NpcCampingCarInfo::GetPlacedItemZ17, &NpcCampingCarInfo::GetPlacedItemZ18,
        &NpcCampingCarInfo::GetPlacedItemZ19, &NpcCampingCarInfo::GetPlacedItemZ20,
        &NpcCampingCarInfo::GetPlacedItemZ21, &NpcCampingCarInfo::GetPlacedItemZ22,
        &NpcCampingCarInfo::GetPlacedItemZ23,
    };
    const U8Getter layers[PLACED_ITEM_NUM] = {
        &NpcCampingCarInfo::GetPlacedItemLayer0, &NpcCampingCarInfo::GetPlacedItemLayer1,
        &NpcCampingCarInfo::GetPlacedItemLayer2, &NpcCampingCarInfo::GetPlacedItemLayer3,
        &NpcCampingCarInfo::GetPlacedItemLayer4, &NpcCampingCarInfo::GetPlacedItemLayer5,
        &NpcCampingCarInfo::GetPlacedItemLayer6, &NpcCampingCarInfo::GetPlacedItemLayer7,
        &NpcCampingCarInfo::GetPlacedItemLayer8, &NpcCampingCarInfo::GetPlacedItemLayer9,
        &NpcCampingCarInfo::GetPlacedItemLayer10, &NpcCampingCarInfo::GetPlacedItemLayer11,
        &NpcCampingCarInfo::GetPlacedItemLayer12, &NpcCampingCarInfo::GetPlacedItemLayer13,
        &NpcCampingCarInfo::GetPlacedItemLayer14, &NpcCampingCarInfo::GetPlacedItemLayer15,
        &NpcCampingCarInfo::GetPlacedItemLayer16, &NpcCampingCarInfo::GetPlacedItemLayer17,
        &NpcCampingCarInfo::GetPlacedItemLayer18, &NpcCampingCarInfo::GetPlacedItemLayer19,
        &NpcCampingCarInfo::GetPlacedItemLayer20, &NpcCampingCarInfo::GetPlacedItemLayer21,
        &NpcCampingCarInfo::GetPlacedItemLayer22, &NpcCampingCarInfo::GetPlacedItemLayer23,
    };
    FgPlacement placement = {SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY)), 0, 0, 0};
    if (index < PLACED_ITEM_NUM) {
        const u16 id = (this->*items[index])();
        const u16 itemFlags = (this->*flags[index])();
        const s8 x = (this->*xs[index])();
        const s8 z = (this->*zs[index])();
        const u8 layer = (this->*layers[index])();
        SvFgName item(static_cast<SvFgName::ID>(id));
        item.flags = itemFlags;
        placement.item = item;
        placement.layer = layer;
        placement.x = x + 7;
        placement.z = z + 9;
    }
    return placement;
}

// 0x00720184 (name is ours)
// (the tables of member function pointers are local arrays: 0x00881B54 items, 0x00881BD4 / 0x00881C54 the item bits)
SvFgName NpcCampingCarInfo::GetOtherItem(u32 index) const
{
    const U16Getter items[OTHER_ITEM_NUM] = {
        &NpcCampingCarInfo::GetOtherItem0, &NpcCampingCarInfo::GetOtherItem1, &NpcCampingCarInfo::GetOtherItem2,
        &NpcCampingCarInfo::GetOtherItem3, &NpcCampingCarInfo::GetOtherItem4, &NpcCampingCarInfo::GetOtherItem5,
        &NpcCampingCarInfo::GetOtherItem6, &NpcCampingCarInfo::GetOtherItem7, &NpcCampingCarInfo::GetOtherItem8,
        &NpcCampingCarInfo::GetOtherItem9, &NpcCampingCarInfo::GetOtherItem10, &NpcCampingCarInfo::GetOtherItem11,
        &NpcCampingCarInfo::GetOtherItem12, &NpcCampingCarInfo::GetOtherItem13, &NpcCampingCarInfo::GetOtherItem14,
        &NpcCampingCarInfo::GetOtherItem15,
    };
    const S8Getter highs[OTHER_ITEM_NUM] = {
        &NpcCampingCarInfo::GetOtherItemBitsHigh0, &NpcCampingCarInfo::GetOtherItemBitsHigh1,
        &NpcCampingCarInfo::GetOtherItemBitsHigh2, &NpcCampingCarInfo::GetOtherItemBitsHigh3,
        &NpcCampingCarInfo::GetOtherItemBitsHigh4, &NpcCampingCarInfo::GetOtherItemBitsHigh5,
        &NpcCampingCarInfo::GetOtherItemBitsHigh6, &NpcCampingCarInfo::GetOtherItemBitsHigh7,
        &NpcCampingCarInfo::GetOtherItemBitsHigh8, &NpcCampingCarInfo::GetOtherItemBitsHigh9,
        &NpcCampingCarInfo::GetOtherItemBitsHigh10, &NpcCampingCarInfo::GetOtherItemBitsHigh11,
        &NpcCampingCarInfo::GetOtherItemBitsHigh12, &NpcCampingCarInfo::GetOtherItemBitsHigh13,
        &NpcCampingCarInfo::GetOtherItemBitsHigh14, &NpcCampingCarInfo::GetOtherItemBitsHigh15,
    };
    const S8Getter lows[OTHER_ITEM_NUM] = {
        &NpcCampingCarInfo::GetOtherItemBitsLow0, &NpcCampingCarInfo::GetOtherItemBitsLow1,
        &NpcCampingCarInfo::GetOtherItemBitsLow2, &NpcCampingCarInfo::GetOtherItemBitsLow3,
        &NpcCampingCarInfo::GetOtherItemBitsLow4, &NpcCampingCarInfo::GetOtherItemBitsLow5,
        &NpcCampingCarInfo::GetOtherItemBitsLow6, &NpcCampingCarInfo::GetOtherItemBitsLow7,
        &NpcCampingCarInfo::GetOtherItemBitsLow8, &NpcCampingCarInfo::GetOtherItemBitsLow9,
        &NpcCampingCarInfo::GetOtherItemBitsLow10, &NpcCampingCarInfo::GetOtherItemBitsLow11,
        &NpcCampingCarInfo::GetOtherItemBitsLow12, &NpcCampingCarInfo::GetOtherItemBitsLow13,
        &NpcCampingCarInfo::GetOtherItemBitsLow14, &NpcCampingCarInfo::GetOtherItemBitsLow15,
    };
    if (index >= OTHER_ITEM_NUM) {
        return SvFgName::s_Empty;
    }
    const u16 id = (this->*items[index])();
    const s8 high = (this->*highs[index])();
    const s8 low = (this->*lows[index])();
    SvFgName item(static_cast<SvFgName::ID>(id));
    if (item.Func7694C0()) {
        item.Func6BAC1C(high, low);
    }
    return item;
}

// 0x002FCC0C (name is ours)
SvFgName NpcCampingCarInfo::GetWallpaper() const
{
    return SvFgName(static_cast<SvFgName::ID>(wallpaper));
}

// 0x007202FC (name is ours)
SvFgName NpcCampingCarInfo::GetCarpet() const
{
    return SvFgName(static_cast<SvFgName::ID>(carpet));
}

// 0x00720324 (name is ours)
SvFgName NpcCampingCarInfo::GetSong() const
{
    return SvFgName(static_cast<SvFgName::ID>(song));
}
