#include "field/dStrcPlacer.h"
#include "Other/dAddressBook.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "field/dFieldRect.h"
#include "field/dJmpBlock.h"
#include "field/field_Extern.h"
#include "Other/dHeapInit.h"
#include "sead/seadExpHeap.h"
#include "sead/seadHeap.h"
#include "sead/seadObjArray.h"
#include "sead/seadRandom.h"
#include "sead/seadSafeStringBase.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "strcbld/dChecker.h"
#include "strcbld/dStrcbld.h"
#include <cstring>
#include "field/dStrcMap.h"

// 0x00958236 (name is ours)
StrcPlacer g_StrcPlacer;
// 0x00AC4750 (name is ours)
dLoadSplit g_StrcData;
// (the static initializer 0x007963A0 also builds 0x00AC483C and 0x00AC4928, which nothing uses)

namespace {
// (inline) the first object of [first, last) that the predicate accepts (like std::find_if)
template <typename T>
DECOMP_ALWAYS_INLINE AddressBook::Iterator FindObject(AddressBook::Iterator first, AddressBook::Iterator last, T predicate)
{
    for (; first != last; ++first) {
        if (predicate(*first)) {
            break;
        }
    }
    return first;
}

// (inline) the house of the player in the town slot in the block
struct PlayerHouseOfInBlock {
    PlayerHouseOfInBlock(const Vector2i& block, s32 townSlot) : m_X(block.x), m_Z(block.y), m_TownSlot(townSlot) {}
    bool operator()(const AddressBook::Entry& entry) const
    {
        if (!IsPlayerHouseStructureOf(entry.structure, m_TownSlot)) {
            return false;
        }
        s32 blockX = 0;
        s32 blockZ = 0;
        FdInfo::ToBlock(blockX, blockZ, entry.unitX, entry.unitZ);
        return m_X == blockX && m_Z == blockZ;
    }
    s32 m_X;
    s32 m_Z;
    s32 m_TownSlot;
};

// (inline) a player house in the block
struct PlayerHouseInBlock {
    explicit PlayerHouseInBlock(const Vector2i& block) : m_X(block.x), m_Z(block.y) {}
    bool operator()(const AddressBook::Entry& entry) const
    {
        if (!IsPlayerHouseStructure(entry.structure)) {
            return false;
        }
        s32 blockX = 0;
        s32 blockZ = 0;
        FdInfo::ToBlock(blockX, blockZ, entry.unitX, entry.unitZ);
        return m_X == blockX && m_Z == blockZ;
    }
    s32 m_X;
    s32 m_Z;
};

// (inline) an object of the list in the block
DECOMP_ALWAYS_INLINE bool HasObjectInBlock(AddressBook* list, const Vector2i& block)
{
    const AddressBook::Iterator first(list);
    const AddressBook::Iterator last = GetAddressBookEnd(list);
    return FindObject(first, last, ObjectInBlock(block.x, block.y)) != last;
}

// (inline) the blocks of rect with a villager house and those without one
DECOMP_ALWAYS_INLINE void SplitByVillagerHouse(sead::FixedObjArray<Vector2i, 20>* with,
                                               sead::FixedObjArray<Vector2i, 20>* without, const FieldRect& rect)
{
    const FieldRect::iterator end = rect.end();
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        const Vector2i block(*it);
        if (strcbld::HasVillagerHouseInBlock(block)) {
            with->pushBack(block);
        } else {
            without->pushBack(block);
        }
    }
}
} // namespace

// 0x0070E334 (name is ours)
bool ObjectInBlock::operator()(const AddressBook::Entry& entry) const
{
    s32 blockX = 0;
    s32 blockZ = 0;
    FdInfo::ToBlock(blockX, blockZ, entry.unitX, entry.unitZ);
    return m_X == blockX && m_Z == blockZ;
}

// 0x001DBDAC (name is ours)
bool StrcPlacer::PlaceTownBridge(u8 design, sead::Random* random)
{
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field == NULL) {
        return false;
    }
    sead::FixedObjArray<Vector2i, 20> blocks;
    const FieldRect rect(Vector2i(2, 2), Vector2i(4, 3));
    const FieldRect::iterator end = rect.end();
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        if (Func6D0004((*it).x, (*it).y, FIELD_NAME_TOWN)) {
            blocks.pushBack(Vector2i(*it));
        }
    }
    blocks.shuffle(random);
    bool isPlaced = false;
    while (blocks.size() > 0) {
        const Vector2i* block = blocks.front();
        BgInfo* bg = field->GetBg(block->x, block->y);
        if (bg != NULL && strcbld::PlaceTownBridgeInBlock(*block, bg->GetName(), design, random)) {
            isPlaced = true;
            blocks.erase(0);
            break;
        }
        blocks.erase(0);
    }
    return isPlaced;
}

// 0x001DC02C (name is ours)
bool StrcPlacer::PlaceInInnerBlock(u8 structure, sead::Random* random)
{
    sead::FixedObjArray<Vector2i, 20> blocks;
    const FieldRect& rect = strcbld::GetInnerBlockRect();
    const FieldRect::iterator end = rect.end();
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        blocks.pushBack(Vector2i(*it));
    }
    bool isPlaced = false;
    blocks.shuffle(random);
    while (blocks.size() > 0) {
        if (strcbld::PlaceStructureInBlock(*blocks.front(), structure, random)) {
            isPlaced = true;
            break;
        }
        blocks.erase(0);
    }
    return isPlaced;
}

// 0x001DC1C0 (name is ours)
bool StrcPlacer::PlaceInVillagerBlock(u8 structure, sead::Random* random)
{
    sead::FixedObjArray<Vector2i, 20> blocks;
    const FieldRect& rect = strcbld::GetInnerBlockRect();
    const FieldRect::iterator end = rect.end();
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        if (strcbld::HasVillagerHouseInBlock(*it)) {
            blocks.pushBack(Vector2i(*it));
        }
    }
    bool isPlaced = false;
    blocks.shuffle(random);
    while (blocks.size() > 0) {
        if (strcbld::PlaceStructureInBlock(*blocks.front(), structure, random)) {
            isPlaced = true;
            break;
        }
        blocks.erase(0);
    }
    return isPlaced;
}

// 0x001DC370 (name is ours)
bool StrcPlacer::PlaceTourBridges(sead::Random* random)
{
    Field* field = stage::GetField(FIELD_NAME_TOUR);
    if (field == NULL) {
        return false;
    }
    sead::FixedObjArray<Vector2i, 42> blocks;
    const FieldRect& rect = field->GetBlockBounds();
    const FieldRect::iterator end = rect.end();
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        if (Func6D0004((*it).x, (*it).y, FIELD_NAME_TOUR)) {
            blocks.pushBack(Vector2i(*it));
        }
    }
    if (blocks.size() < 2) {
        return false;
    }
    blocks.shuffle(random);
    Vector2i first;
    while (blocks.size() > 0) {
        const Vector2i* block = blocks.front();
        BgInfo* bg = field->GetBg(block->x, block->y);
        if (bg != NULL && strcbld::PlaceTourBridgeInBlock(*block, bg->GetName(), random)) {
            first = *block;
            blocks.erase(0);
            while (blocks.size() > 0) {
                const Vector2i* second = blocks.front();
                const s32 dx = second->x - first.x;
                const s32 dz = second->y - first.y;
                if ((dx < 0 ? -dx : dx) + (dz < 0 ? -dz : dz) >= 2) {
                    BgInfo* secondBg = field->GetBg(second->x, second->y);
                    if (secondBg != NULL && strcbld::PlaceTourBridgeInBlock(*second, secondBg->GetName(), random)) {
                        blocks.erase(0);
                        return true;
                    }
                }
                blocks.erase(0);
            }
            break;
        }
        blocks.erase(0);
    }
    return false;
}

// 0x001DC77C (name is ours)
bool StrcPlacer::PlaceInTourBlock(u8 structure, sead::Random* random)
{
    sead::FixedObjArray<Vector2i, 20> blocks;
    const FieldRect& rect = strcbld::GetInnerBlockRect();
    const FieldRect::iterator end = rect.end();
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        blocks.pushBack(Vector2i(*it));
    }
    bool isPlaced = false;
    blocks.shuffle(random);
    while (blocks.size() > 0) {
        if (strcbld::PlaceTourStructureInBlock(*blocks.front(), structure, random)) {
            isPlaced = true;
            break;
        }
        blocks.erase(0);
    }
    return isPlaced;
}

// 0x001DC910 (name is ours)
bool StrcPlacer::PlaceInFreeTourBlock(u8 structure, sead::Random* random)
{
    sead::FixedObjArray<Vector2i, 20> blocks;
    Vector2i excluded;
    Func6FAD4C(&excluded.x, &excluded.y);
    Field* field = stage::GetField(FIELD_NAME_TOUR);
    const FieldRect& bounds = field->GetBlockBounds();
    const FieldRect rect(bounds.min + Vector2i(1, 1), bounds.max + Vector2i(-1, -1));
    const FieldRect::iterator end = rect.end();
    AddressBook* list = GetAddressBook(ADDRESS_BOOK_TOUR_ISLAND);
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        const bool hasObject = HasObjectInBlock(list, *it);
        if (!(hasObject | (excluded == *it))) {
            blocks.pushBack(Vector2i(*it));
        }
    }
    bool isPlaced = false;
    blocks.shuffle(random);
    while (blocks.size() > 0) {
        if (strcbld::PlaceTourStructureInBlock(*blocks.front(), structure, random)) {
            isPlaced = true;
            break;
        }
        blocks.erase(0);
    }
    return isPlaced;
}

// 0x001DCCA4 (name is ours)
bool StrcPlacer::PlaceInInnerBlockBest(u8 structure, sead::Random* random, bool avoidPatterns)
{
    sead::FixedObjArray<Vector2i, 20> blocks;
    const FieldRect& rect = strcbld::GetInnerBlockRect();
    const FieldRect::iterator end = rect.end();
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        blocks.pushBack(Vector2i(*it));
    }
    bool isPlaced = false;
    blocks.shuffle(random);
    while (blocks.size() > 0) {
        if (strcbld::PlaceStructureInBlockBest(*blocks.front(), structure, random, avoidPatterns)) {
            isPlaced = true;
            break;
        }
        blocks.erase(0);
    }
    return isPlaced;
}

// 0x001DCE38 (name is ours)
bool StrcPlacer::PlaceApartFromVillagers(u8 structure, sead::Random* random)
{
    sead::FixedObjArray<Vector2i, 20> with;
    sead::FixedObjArray<Vector2i, 20> without;
    sead::FixedObjArray<Vector2i, 20> blocks;
    SplitByVillagerHouse(&with, &without, strcbld::GetInnerBlockRect());
    while (without.size() > 0) {
        const Vector2i* candidate = without.front();
        for (sead::ObjArray<Vector2i>::iterator it = with.begin(); it != with.end(); ++it) {
            if (!strcbld::IsDiagonalBlock(*it, *candidate)) {
                blocks.pushBack(Vector2i(*candidate));
                break;
            }
        }
        without.erase(0);
    }
    bool isPlaced = false;
    blocks.shuffle(random);
    while (blocks.size() > 0) {
        if (strcbld::PlaceStructureInBlock(*blocks.front(), structure, random)) {
            isPlaced = true;
            break;
        }
        blocks.erase(0);
    }
    return isPlaced;
}

// 0x001DD14C (name is ours)
bool StrcPlacer::PlaceDiagonalToVillagers(u8 structure, sead::Random* random)
{
    sead::FixedObjArray<Vector2i, 20> with;
    sead::FixedObjArray<Vector2i, 20> without;
    sead::FixedObjArray<Vector2i, 20> blocks;
    SplitByVillagerHouse(&with, &without, strcbld::GetInnerBlockRect());
    while (without.size() > 0) {
        const Vector2i* candidate = without.front();
        for (sead::ObjArray<Vector2i>::iterator it = with.begin(); it != with.end(); ++it) {
            if (strcbld::IsDiagonalBlock(*it, *candidate)) {
                blocks.pushBack(Vector2i(*candidate));
                break;
            }
        }
        without.erase(0);
    }
    bool isPlaced = false;
    blocks.shuffle(random);
    while (blocks.size() > 0) {
        if (strcbld::PlaceStructureInBlock(*blocks.front(), structure, random)) {
            isPlaced = true;
            break;
        }
        blocks.erase(0);
    }
    return isPlaced;
}

// 0x001DD460 (name is ours)
bool StrcPlacer::PlaceInVillagerBlockBest(u8 structure, sead::Random* random, bool avoidPatterns)
{
    sead::FixedObjArray<Vector2i, 20> blocks;
    const FieldRect& rect = strcbld::GetInnerBlockRect();
    const FieldRect::iterator end = rect.end();
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        if (strcbld::HasVillagerHouseInBlock(*it)) {
            blocks.pushBack(Vector2i(*it));
        }
    }
    bool isPlaced = false;
    blocks.shuffle(random);
    while (blocks.size() > 0) {
        if (strcbld::PlaceStructureInBlockBest(*blocks.front(), structure, random, avoidPatterns)) {
            isPlaced = true;
            break;
        }
        blocks.erase(0);
    }
    return isPlaced;
}

// 0x001DD618 (name is ours)
bool StrcPlacer::PlaceHutPair(u8 first, u8 second, sead::Random* random)
{
    sead::FixedObjArray<Vector2i, 20> blocks;
    Vector2i excluded;
    Func6FAD4C(&excluded.x, &excluded.y);
    const FieldRect& rect = strcbld::GetInnerBlockRect();
    const FieldRect::iterator end = rect.end();
    AddressBook* list = GetAddressBook(ADDRESS_BOOK_TOUR_ISLAND);
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        if (HasObjectInBlock(list, *it)) {
            continue;
        }
        if (!Func6D0004((*it).x, (*it).y, FIELD_NAME_TOUR)) {
            continue;
        }
        if (!(excluded == *it)) {
            blocks.pushBack(Vector2i(*it));
        }
    }
    bool isPlaced = false;
    while (blocks.size() > 0) {
        if (strcbld::PlaceHutPair(*blocks.front(), first, second, random)) {
            isPlaced = true;
            break;
        }
        blocks.erase(0);
    }
    return isPlaced;
}

// 0x001DD8F4 (name is ours)
bool StrcPlacer::CanPlaceVillagerHouse()
{
    sead::FixedObjArray<Vector2i, 20> blocks;
    const FieldRect& rect = strcbld::GetInnerBlockRect();
    const FieldRect::iterator end = rect.end();
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        blocks.pushBack(Vector2i(*it));
    }
    while (blocks.size() > 0) {
        if (strcbld::CanPlaceVillagerHouseInBlock(*blocks.front())) {
            return true;
        }
        blocks.erase(0);
    }
    return false;
}

// 0x001DDA68 (name is ours)
bool StrcPlacer::PlaceInPlayerBlockBest(u8 structure, sead::Random* random, s32 townSlot, bool avoidPatterns)
{
    sead::FixedObjArray<Vector2i, 20> blocks;
    const FieldRect& rect = strcbld::GetInnerBlockRect();
    const FieldRect::iterator end = rect.end();
    if (townSlot != -1) {
        for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
            AddressBook* list = GetAddressBook(ADDRESS_BOOK_VILLAGE);
            const AddressBook::Iterator first(list);
            const AddressBook::Iterator last = GetAddressBookEnd(list);
            if (FindObject(first, last, PlayerHouseOfInBlock(*it, townSlot)) != last) {
                blocks.pushBack(Vector2i(*it));
            }
        }
    } else {
        for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
            AddressBook* list = GetAddressBook(ADDRESS_BOOK_VILLAGE);
            const AddressBook::Iterator first(list);
            const AddressBook::Iterator last = GetAddressBookEnd(list);
            if (FindObject(first, last, PlayerHouseInBlock(*it)) != last) {
                blocks.pushBack(Vector2i(*it));
            }
        }
    }
    bool isPlaced = false;
    blocks.shuffle(random);
    while (blocks.size() > 0) {
        if (strcbld::PlaceStructureInBlockBest(*blocks.front(), structure, random, avoidPatterns)) {
            isPlaced = true;
            break;
        }
        blocks.erase(0);
    }
    return isPlaced;
}

// 0x001DDF58 (name is ours)
bool StrcPlacer::PlaceApartFromVillagersBest(u8 structure, sead::Random* random, bool avoidPatterns)
{
    sead::FixedObjArray<Vector2i, 20> with;
    sead::FixedObjArray<Vector2i, 20> without;
    sead::FixedObjArray<Vector2i, 20> blocks;
    SplitByVillagerHouse(&with, &without, strcbld::GetInnerBlockRect());
    while (without.size() > 0) {
        const Vector2i* candidate = without.front();
        for (sead::ObjArray<Vector2i>::iterator it = with.begin(); it != with.end(); ++it) {
            if (!strcbld::IsDiagonalBlock(*it, *candidate)) {
                blocks.pushBack(Vector2i(*candidate));
                break;
            }
        }
        without.erase(0);
    }
    bool isPlaced = false;
    blocks.shuffle(random);
    while (blocks.size() > 0) {
        if (strcbld::PlaceStructureInBlockBest(*blocks.front(), structure, random, avoidPatterns)) {
            isPlaced = true;
            break;
        }
        blocks.erase(0);
    }
    return isPlaced;
}

// 0x001DE270 (name is ours)
bool StrcPlacer::PlaceDiagonalToVillagersBest(u8 structure, sead::Random* random, bool avoidPatterns)
{
    sead::FixedObjArray<Vector2i, 20> with;
    sead::FixedObjArray<Vector2i, 20> without;
    sead::FixedObjArray<Vector2i, 20> blocks;
    SplitByVillagerHouse(&with, &without, strcbld::GetInnerBlockRect());
    while (without.size() > 0) {
        const Vector2i* candidate = without.front();
        for (sead::ObjArray<Vector2i>::iterator it = with.begin(); it != with.end(); ++it) {
            if (strcbld::IsDiagonalBlock(*it, *candidate)) {
                blocks.pushBack(Vector2i(*candidate));
                break;
            }
        }
        without.erase(0);
    }
    bool isPlaced = false;
    blocks.shuffle(random);
    while (blocks.size() > 0) {
        if (strcbld::PlaceStructureInBlockBest(*blocks.front(), structure, random, avoidPatterns)) {
            isPlaced = true;
            break;
        }
        blocks.erase(0);
    }
    return isPlaced;
}

// 0x001DE588 (name is ours)
bool StrcPlacer::PlaceIslandStorageBin(sead::Random* random)
{
    sead::FixedObjArray<Vector2i, 20> inner;
    sead::FixedObjArray<Vector2i, 20> blocks;
    const FieldRect& rect = strcbld::GetInnerBlockRect();
    const FieldRect::iterator end = rect.end();
    for (FieldRect::iterator it = rect.begin(); it != end; ++it) {
        inner.pushBack(Vector2i(*it));
    }
    for (sead::ObjArray<Vector2i>::iterator it = inner.begin(); it != inner.end(); ++it) {
        if (Func6CFDAC((*it).x, (*it).y, FIELD_NAME_TOWN)) {
            blocks.pushBack(Vector2i(*it));
        }
    }
    blocks.shuffle(random);
    bool isPlaced = false;
    while (blocks.size() > 0) {
        const Vector2i* block = blocks.front();
        if (IsTownBlock(block->x, block->y)) {
            JmpBlock* jmpBlock = stage::GetField(FIELD_NAME_TOWN)->GetJmpBlock(block->x, block->y);
            strcbld::Checker checker;
            checker.m_Allocator.CreateExpHeap(15360, HeapInit::s_pWorkHeap, sead::SafeStringBase<char>("Checker"),
                                              sead::Heap::HEAP_DIRECTION_FORWARD, false);
            jmpBlock->Accept(&checker);
            if (checker.m_Units.size() != 0) {
                checker.m_Units.shuffle(random);
                const Vector2i* unit = checker.m_Units.popFront();
                s32 x = 0;
                s32 z = 0;
                FdInfo::ToUnit(x, z, block->x, block->y, unit->x, unit->y);
                PlaceTownStructure(x, z, STRUCTURE_ISLAND_STORAGE_BIN);
                checker.m_Allocator.DestroyHeap();
                isPlaced = true;
                break;
            }
            checker.m_Allocator.DestroyHeap();
        }
        blocks.erase(0);
    }
    return isPlaced;
}

// 0x001DE954 (name is ours)
StrcPlacer::~StrcPlacer()
{
    // empty (in the original too)
}

// 0x001DE958 (name is ours)
bool LoadStrcData()
{
    sead::Heap* heap = HeapInit::s_pRealEstateHeap;
    if (heap == NULL) {
        return true;
    }
    return g_StrcData.Read(sead::SafeStringBase<char>("StrcData/strc.bin"), heap, 0);
}

// 0x001DE9BC (name is ours)
u32 GetStrcDataEntries(StrcDataEntry* entries, u32 size, u16 bgName)
{
    if (g_StrcData.m_pData == NULL) {
        return 0;
    }
    const u8* counts = g_StrcData.m_pData + sizeof(u16);
    const u8 num = counts[bgName];
    const u16 bgNum = *reinterpret_cast<const u16*>(g_StrcData.m_pData);
    u32 first = 0;
    for (u32 i = 0; i < bgName; i++) {
        first += counts[i];
    }
    if (size < num * sizeof(StrcDataEntry)) {
        return 0;
    }
    std::memcpy(entries, g_StrcData.m_pData + sizeof(u16) + bgNum + first * sizeof(StrcDataEntry),
                num * sizeof(StrcDataEntry));
    return num;
}
