#include "Other/dStrcDataMgr.h"

#include "Bs/dBsStrcCatalogExtern.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "event/event_Extern.h"
#include "field/dFieldQuery.h"
#include "field/field_Extern.h"
#include "mutil/dResourceLoaderMgr.h"
#include "Npc/dNpcVillager.h"
#include "script/dScriptExtern.h"
#include "Other/dHeapInit.h"
#include "sead/seadExpHeap.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadStringFormatter.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvChecksum.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvStrc.h"
#include "Sv/dSvTown.h"
#include <cstring>

namespace strcdata {
namespace {
// the number of structure ids the groups are tested for
const u32 STRUCTURE_ID_NUM = 252;
// the number of sizes of the symbol tree with their own file (SvStrcData::townTreeSize 0..7)
const u32 SYMBOL_TREE_FILE_NUM = 8;
} // namespace

// 0x00AC4A14
HobjMgr s_HobjMgr;
// 0x00AC5E40
SobjMgr s_SobjMgr;
// 0x00AC9C6C
FobjMgr s_FobjMgr;
// 0x00AD0A98
FobjSpMgr s_FobjSpMgr;
// 0x00AD0DC4
PlanMgr s_PlanMgr;
// 0x00AD1FF0
DobjMgr s_DobjMgr;
// the static initializer builds the six managers and registers their destructors
// 0x00792D08 (static initializer)

// (the tables are in .data)
// the symbol tree (sobj, the structure STRUCTURE_TOWN_PLAZA) by its size (the first file before the tree has grown)
// 0x0095CEF4
const char* s_SymbolTreeFiles[1 + SYMBOL_TREE_FILE_NUM] = {
    "Strc/data/sobj_symboltree_pre.bin", "Strc/data/sobj_symboltree00.bin", "Strc/data/sobj_symboltree01.bin",
    "Strc/data/sobj_symboltree02.bin",   "Strc/data/sobj_symboltree03.bin", "Strc/data/sobj_symboltree04.bin",
    "Strc/data/sobj_symboltree05.bin",   "Strc/data/sobj_symboltree06.bin", "Strc/data/sobj_symboltree07.bin",
};

// the files of dobj
// 0x0095CF18
const char* s_DobjFiles[27] = {
    "Strc/data/dobj_acceshop.bin",      "Strc/data/dobj_fortune.bin",       "Strc/data/dobj_shoeshop.bin",
    "Strc/data/dobj_tailor.bin",        "Strc/data/dobj_dream.bin",         "Strc/data/dobj_livehouse.bin",
    "Strc/data/dobj_shop.bin",          "Strc/data/dobj_conveni.bin",       "Strc/data/dobj_homecenter.bin",
    "Strc/data/dobj_super.bin",         "Strc/data/dobj_depart.bin",        "Strc/data/dobj_estate.bin",
    "Strc/data/dobj_museum.bin",        "Strc/data/dobj_garden_grs.bin",    "Strc/data/dobj_garden.bin",
    "Strc/data/dobj_garden_hc.bin",     "Strc/data/dobj_post.bin",          "Strc/data/dobj_shoeshop_grs.bin",
    "Strc/data/dobj_cut.bin",           "Strc/data/dobj_rebuilding_00.bin", "Strc/data/dobj_rebuilding_01.bin",
    "Strc/data/dobj_rebuilding_02.bin", "Strc/data/dobj_rebuilding_03.bin", "Strc/data/dobj_photobox.bin",
    "Strc/data/dobj_dummy.bin",         "Strc/data/dobj_dtn_lamp.bin",      "Strc/data/dobj_dtn_bench.bin",
};

namespace {

// the path of a file (a FixedSafeString<64> on the stack)
DECOMP_ALWAYS_INLINE void FormatPath(sead::BufferedSafeStringBase<char>* path, const char* format, s32 index)
{
    sead::StringFormatter formatter(path);
    formatter.append(format).appendValue(index).flush();
}

// the key of a file: the CRC-32C of its path
DECOMP_ALWAYS_INLINE mutil::ResourceKey MakeKey(const char* path)
{
    const u32 hash = SvCalcCrc32C(path, std::strlen(path), 0xFFFFFFFF, 0xFFFFFFFF);
    mutil::ResourceKey key;
    key.Set(hash);
    return key;
}

// the data of a loaded file (NULL: not loaded)
template <u32 N>
DECOMP_ALWAYS_INLINE u8* GetFileData(mutil::BaseResourceMgr<mutil::LoaderWrapper, N>* mgr, const char* path)
{
    const mutil::ResourceKey key = MakeKey(path);
    mutil::LoaderWrapper* resource = mgr->Get(key);
    if (resource != NULL) {
        return resource->m_pData;
    }
    return NULL;
}

// the same, but the key is looked up in the loaded files first
template <u32 N>
DECOMP_ALWAYS_INLINE u8* GetLoadedFileData(mutil::BaseResourceMgr<mutil::LoaderWrapper, N>* mgr, const char* path)
{
    const mutil::ResourceKey key = MakeKey(path);
    if (mgr->IsLoaded(key)) {
        mutil::LoaderWrapper* resource = mgr->Get(key);
        if (resource != NULL) {
            return resource->m_pData;
        }
    }
    return NULL;
}

// only the tent 1 has a file
DECOMP_ALWAYS_INLINE bool HasTentFile(u8 kind)
{
    return kind == 1;
}

// the data of the house of a player by its exterior: the tent, the house by its size or the largest house by its style
DECOMP_ALWAYS_INLINE u8* GetHouseData(SvPlayerHouse* house)
{
    if (house->exterior1.houseSize == 0) {
        return s_HobjMgr.GetTent(1);
    }
    if (house->exterior1.houseSize < 7) {
        return s_HobjMgr.GetMyHouse(house->exterior1.houseSize);
    }
    return s_HobjMgr.GetMyHouseMax(house->exterior1.houseStyle);
}
} // namespace

// 0x001BC3A8 (name is ours)
u8* DobjMgr::Get(u8 structure)
{
    sead::FixedSafeString<64> path;
    if (structure == STRUCTURE_NOOKLING_STORES) {
        sead::StringFormatter formatter(&path);
        formatter.append("Strc/data/dobj_%s.bin").append(GetShopName()).flush();
    } else if (structure == STRUCTURE_KICKS) {
        sead::StringFormatter formatter(&path);
        formatter.append("Strc/data/dobj_%s.bin").append(GetKicksName()).flush();
    } else if (structure == STRUCTURE_GARDENING_STORE) {
        sead::StringFormatter formatter(&path);
        formatter.append("Strc/data/dobj_%s.bin").append(GetLeifName()).flush();
    } else if (structure == STRUCTURE_SHAMPOODLE) {
        sead::StringFormatter formatter(&path);
        formatter.append("Strc/data/dobj_%s.bin").append(GetShampoodleName()).flush();
    } else {
        sead::StringFormatter formatter(&path);
        formatter.append("Strc/data/%s.bin").append(Func5CA20C(structure)).flush();
    }
    return GetLoadedFileData(this, path.getCString());
}

// 0x001BC6A0 (name is ours)
u8* DobjMgr::GetDummy()
{
    return GetLoadedFileData(this, "Strc/data/dobj_dummy.bin");
}

// 0x001BC7B8 (name is ours)
bool DobjMgr::LoadAll()
{
    bool isLoaded = true;
    mutil::ResourceKey key;
    for (u32 i = 0; i < 27; i++) {
        key = Load(s_DobjFiles[i]);
        isLoaded &= key.IsValid();
    }
    return isLoaded;
}

// 0x001BCAD0 (name is ours)
DobjMgr::~DobjMgr()
{
    // (only the bases are destroyed)
}

// 0x001BCAFC (name is ours)
u8* FobjMgr::Get(u8 structure)
{
    if (std::strlen(Func5CA20C(structure)) == 0) {
        return NULL;
    }
    sead::FixedSafeString<64> path;
    {
        sead::StringFormatter formatter(&path);
        formatter.append("Strc/data/%s.bin").append(Func5CA20C(structure)).flush();
    }
    return GetFileData(this, path.getCString());
}

// 0x001BCC40 (name is ours)
bool FobjMgr::LoadAll()
{
    bool isLoaded = true;
    mutil::ResourceKey key;
    sead::FixedSafeString<64> path;
    for (u32 i = 0; i < STRUCTURE_ID_NUM; i++) {
        const u8 structure = static_cast<u8>(i);
        if (Func5CAF84(structure) && std::strlen(Func5CA20C(structure)) != 0) {
        {
            sead::StringFormatter formatter(&path);
            formatter.append("Strc/data/%s.bin").append(Func5CA20C(structure)).flush();
        }
            key = Load(path.getCString());
            isLoaded &= key.IsValid();
        }
    }
    return isLoaded;
}

// 0x001BCFEC (name is ours)
FobjMgr::~FobjMgr()
{
    // (only the bases are destroyed)
}

// 0x001BD018 (name is ours)
u8* HobjMgr::GetTent(u8 kind)
{
    sead::FixedSafeString<64> path;
    FormatPath(&path, "Strc/data/hobj/tent/hobj_tent_%02d.bin", kind);
    return GetFileData(this, path.getCString());
}

// 0x001BD174 (name is ours)
bool HobjMgr::LoadAll()
{
    bool isLoaded = true;
    mutil::ResourceKey key;
    sead::FixedSafeString<64> path;
    for (u32 i = 0; i < 2; i++) {
        if (HasTentFile(static_cast<u8>(i))) {
            FormatPath(&path, "Strc/data/hobj/tent/hobj_tent_%02d.bin", static_cast<u8>(i));
            key = Load(path.getCString());
            isLoaded &= key.IsValid();
        }
    }
    for (u32 i = 1; i < 7; i++) {
        FormatPath(&path, "Strc/data/hobj/my_house/hobj_myhouse_%02d.bin", static_cast<u8>(i));
        key = Load(path.getCString());
        isLoaded &= key.IsValid();
    }
    for (u32 i = 0; i < 6; i++) {
        FormatPath(&path, "Strc/data/hobj/npc_house/hobj_npchouse_%02d.bin", static_cast<u8>(i));
        key = Load(path.getCString());
        isLoaded &= key.IsValid();
    }
    for (u32 i = 0; i < 4; i++) {
        FormatPath(&path, "Strc/data/hobj/my_house/hobj_myhouse_max_%02d.bin", static_cast<u8>(i));
        key = Load(path.getCString());
        isLoaded &= key.IsValid();
    }
    return isLoaded;
}

// 0x001BD4E0 (name is ours)
u8* HobjMgr::GetMyHouse(u8 size)
{
    sead::FixedSafeString<64> path;
    FormatPath(&path, "Strc/data/hobj/my_house/hobj_myhouse_%02d.bin", size);
    return GetFileData(this, path.getCString());
}

// 0x001BD63C (name is ours)
u8* HobjMgr::GetNpcHouse(u8 kind)
{
    sead::FixedSafeString<64> path;
    FormatPath(&path, "Strc/data/hobj/npc_house/hobj_npchouse_%02d.bin", kind);
    return GetFileData(this, path.getCString());
}

// 0x001BD798 (name is ours)
u8* HobjMgr::GetMyHouseMax(u8 style)
{
    sead::FixedSafeString<64> path;
    FormatPath(&path, "Strc/data/hobj/my_house/hobj_myhouse_max_%02d.bin", style);
    return GetFileData(this, path.getCString());
}

// 0x001BD8F4 (name is ours)
HobjMgr::~HobjMgr()
{
    // (only the bases are destroyed)
}

// 0x001BD920 (name is ours)
u8* SobjMgr::Get(u8 structure)
{
    if (structure == STRUCTURE_TOWN_PLAZA) {
        sead::FixedSafeString<64> path;
        if (Func6CBAA8()) {
            sead::StringFormatter formatter(&path);
            formatter.append("Strc/data/sobj_symboltree_pre.bin").flush();
        } else {
            const u32 size = GetGardenData()->strcData.GetTownTreeSize();
            sead::StringFormatter formatter(&path);
            formatter.append("Strc/data/sobj_symboltree%02d.bin").appendValue(size).flush();
        }
        return GetFileData(this, path.getCString());
    }
    if (std::strlen(Func5CA20C(structure)) == 0) {
        return NULL;
    }
    sead::FixedSafeString<64> path;
    {
        sead::StringFormatter formatter(&path);
        formatter.append("Strc/data/%s.bin").append(Func5CA20C(structure)).flush();
    }
    return GetLoadedFileData(this, path.getCString());
}

// 0x001BDCAC (name is ours)
bool SobjMgr::LoadAll()
{
    bool isLoaded = true;
    mutil::ResourceKey key;
    sead::FixedSafeString<64> path;
    for (u32 i = 0; i < STRUCTURE_ID_NUM; i++) {
        const u8 structure = static_cast<u8>(i);
        if (!Func5CB000(structure)) {
            continue;
        }
        if (structure == STRUCTURE_TOWN_PLAZA) {
            for (u32 j = 0; j < 1 + SYMBOL_TREE_FILE_NUM; j++) {
                key = Load(s_SymbolTreeFiles[j]);
                isLoaded &= key.IsValid();
            }
        } else if (std::strlen(Func5CA20C(structure)) != 0) {
        {
            sead::StringFormatter formatter(&path);
            formatter.append("Strc/data/%s.bin").append(Func5CA20C(structure)).flush();
        }
            key = Load(path.getCString());
            isLoaded &= key.IsValid();
        }
    }
    return isLoaded;
}

// 0x001BE330 (name is ours)
SobjMgr::~SobjMgr()
{
    // (only the bases are destroyed)
}

// 0x001BE35C (name is ours)
u8* FobjSpMgr::Get(u8 structure)
{
    if (std::strlen(Func5CA20C(structure)) == 0) {
        return NULL;
    }
    sead::FixedSafeString<64> path;
    {
        sead::StringFormatter formatter(&path);
        formatter.append("Strc/data/%s.bin").append(Func5CA20C(structure)).flush();
    }
    return GetFileData(this, path.getCString());
}

// 0x001BE498 (name is ours)
bool FobjSpMgr::LoadAll()
{
    bool isLoaded = true;
    mutil::ResourceKey key;
    sead::FixedSafeString<64> path;
    for (u32 i = 0; i < STRUCTURE_ID_NUM; i++) {
        const u8 structure = static_cast<u8>(i);
        if (Func5CB054(structure) && std::strlen(Func5CA20C(structure)) != 0) {
        {
            sead::StringFormatter formatter(&path);
            formatter.append("Strc/data/%s.bin").append(Func5CA20C(structure)).flush();
        }
            key = Load(path.getCString());
            isLoaded &= key.IsValid();
        }
    }
    return isLoaded;
}

// 0x001BE814 (name is ours)
FobjSpMgr::~FobjSpMgr()
{
    // (only the bases are destroyed)
}

// 0x001BE840 (name is ours)
bool PlanMgr::LoadAll()
{
    // (initialization image 0x0088F394)
    const char* const files[18] = {
        "Strc/data/sobj_plan_fence_1x1.bin",    "Strc/data/sobj_plan_fence_1x2.bin",
        "Strc/data/sobj_plan_fence_2x1.bin",    "Strc/data/sobj_plan_fence_2x2.bin",
        "Strc/data/sobj_plan_fence_2x3.bin",    "Strc/data/sobj_plan_fence_3x1.bin",
        "Strc/data/sobj_plan_fence_3x2.bin",    "Strc/data/sobj_plan_fence_3x3.bin",
        "Strc/data/sobj_plan_fence_4x2.bin",    "Strc/data/sobj_plan_fence_5x4.bin",
        "Strc/data/sobj_plan_fence_cafe.bin",   "Strc/data/sobj_plan_fence_npc.bin",
        "Strc/data/sobj_plan_fence_police.bin", "Strc/data/sobj_plan_bridge.bin",
        "Strc/data/sobj_plan_bridge_n_s.bin",   "Strc/data/sobj_plan_bridge_ne_ws.bin",
        "Strc/data/sobj_plan_bridge_nw_es.bin", "Strc/data/sobj_plan_bridge_w_e.bin",
    };
    bool isLoaded = true;
    mutil::ResourceKey key;
    for (u32 i = 0; i < 18; i++) {
        key = Load(files[i]);
        isLoaded &= key.IsValid();
    }
    return isLoaded;
}

// 0x001BEB54 (name is ours)
u8* PlanMgr::Get(u8 structure)
{
    if (IsBridgeStructure(structure)) {
        // the 24 bridges, four directions each
        sead::FixedSafeString<64> path;
        switch (structure) {
        case STRUCTURE_BRIDGE_FIRST + 0:
        case STRUCTURE_BRIDGE_FIRST + 4:
        case STRUCTURE_BRIDGE_FIRST + 8:
        case STRUCTURE_BRIDGE_FIRST + 12:
        case STRUCTURE_BRIDGE_FIRST + 16:
        case STRUCTURE_BRIDGE_FIRST + 20: {
            sead::StringFormatter formatter(&path);
            formatter.append("Strc/data/sobj_plan_bridge_n_s.bin").flush();
            break;
        }
        case STRUCTURE_BRIDGE_FIRST + 1:
        case STRUCTURE_BRIDGE_FIRST + 5:
        case STRUCTURE_BRIDGE_FIRST + 9:
        case STRUCTURE_BRIDGE_FIRST + 13:
        case STRUCTURE_BRIDGE_FIRST + 17:
        case STRUCTURE_BRIDGE_FIRST + 21: {
            sead::StringFormatter formatter(&path);
            formatter.append("Strc/data/sobj_plan_bridge_ne_ws.bin").flush();
            break;
        }
        case STRUCTURE_BRIDGE_FIRST + 2:
        case STRUCTURE_BRIDGE_FIRST + 6:
        case STRUCTURE_BRIDGE_FIRST + 10:
        case STRUCTURE_BRIDGE_FIRST + 14:
        case STRUCTURE_BRIDGE_FIRST + 18:
        case STRUCTURE_BRIDGE_FIRST + 22: {
            sead::StringFormatter formatter(&path);
            formatter.append("Strc/data/sobj_plan_bridge_nw_es.bin").flush();
            break;
        }
        case STRUCTURE_BRIDGE_FIRST + 3:
        case STRUCTURE_BRIDGE_FIRST + 7:
        case STRUCTURE_BRIDGE_FIRST + 11:
        case STRUCTURE_BRIDGE_FIRST + 15:
        case STRUCTURE_BRIDGE_FIRST + 19:
        case STRUCTURE_BRIDGE_FIRST + 23: {
            sead::StringFormatter formatter(&path);
            formatter.append("Strc/data/sobj_plan_bridge_w_e.bin").flush();
            break;
        }
        default:
            break;
        }
        return GetFileData(this, path.getCString());
    }
    sead::FixedSafeString<64> path;
    {
        sead::StringFormatter formatter(&path);
        formatter.append("Strc/data/%s.bin").append(GetPlanFenceName(structure)).flush();
    }
    return GetFileData(this, path.getCString());
}

// 0x001BEF7C (name is ours)
PlanMgr::~PlanMgr()
{
    // (only the bases are destroyed)
}

// 0x0095CEF0
StrcDataMgr s_StrcDataMgr;

// 0x00304540 (name is ours)
StrcDataMgr* StrcDataMgr::GetInstance()
{
    return &s_StrcDataMgr;
}

// 0x001B159C (name is ours)
u8* StrcDataMgr::GetDobjData(u8 structure)
{
    return s_DobjMgr.Get(structure);
}

// 0x001B15A8 (name is ours)
u8* StrcDataMgr::GetFobjData(u8 structure)
{
    return s_FobjMgr.Get(structure);
}

// 0x001B15B4 (name is ours)
u8* StrcDataMgr::GetSobjData(u8 structure)
{
    return s_SobjMgr.Get(structure);
}

// 0x001B15C0 (name is ours)
u8* StrcDataMgr::GetFobjSpData(u8 structure)
{
    return s_FobjSpMgr.Get(structure);
}

// 0x001B15CC (name is ours)
bool StrcDataMgr::Load()
{
    bool isLoaded = s_HobjMgr.LoadAll();
    isLoaded &= s_SobjMgr.LoadAll();
    isLoaded &= s_FobjMgr.LoadAll();
    isLoaded &= s_FobjSpMgr.LoadAll();
    isLoaded &= s_PlanMgr.LoadAll();
    isLoaded &= s_DobjMgr.LoadAll();
    return isLoaded;
}

// 0x001B1634 (name is ours)
u8* StrcDataMgr::GetNpcHouseData(u8 structure)
{
    u8 kind = 0;
    const SvNpc* npc = static_cast<const SvNpc*>(
        event::Func300928(&GetGardenPlus()->data.npcData.villagers.npcs, structure - STRUCTURE_VILLAGER_1_HOUSE));
    if (npc != NULL) {
        const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(npc->npc.villagerId);
        if (entry != NULL) {
            kind = entry->birthMonth & 0xF;
        }
    }
    return s_HobjMgr.GetNpcHouse(kind);
}

// 0x001B16A4 (name is ours)
u8* StrcDataMgr::GetModelHouseData(u8 structure)
{
    ModelHouseData* data = static_cast<ModelHouseData*>(Func6CC658(structure));
    if (data->flags & 1) {
        return GetHouseData(&data->house);
    }
    return s_DobjMgr.GetDummy();
}

// 0x001B1740 (name is ours)
u8* StrcDataMgr::GetPlayerHouseData(u32 index)
{
    return GetHouseData(GetGardenPlus()->data.townData.playerHouses.Get(index));
}

// 0x001B17C4 (name is ours)
u8* StrcDataMgr::GetStructureOrPlanData(u8 x, u8 y, u8 structure)
{
    if (GetGardenPlus()->data.townData.nextPwpToBuild.unk_0x2 != 0 &&
        !GetGardenPlus()->data.townData.nextPwpToBuild.IsState4() &&
        GetGardenPlus()->data.townData.nextPwpToBuild.strcs.xCoord == x &&
        GetGardenPlus()->data.townData.nextPwpToBuild.strcs.yCoord == y &&
        GetGardenPlus()->data.townData.nextPwpToBuild.strcs.GetId() == structure) {
        bool isTownHallOrStation = false;
        if (IsTownHallStructure(structure)) {
            isTownHallOrStation = true;
        }
        if (IsStationStructure(structure)) {
            isTownHallOrStation = true;
        }
        if (structure != STRUCTURE_MUSEUM && !isTownHallOrStation) {
            return GetInstance()->GetPlanData(structure);
        }
    }
    return GetStructureData(structure);
}

// 0x001B18AC (name is ours)
u8* StrcDataMgr::GetPlanData(u8 structure)
{
    return s_PlanMgr.Get(structure);
}

// 0x001B18B8 (name is ours)
u8* StrcDataMgr::GetNpcHouseDataOfKind(u8 kind)
{
    return s_HobjMgr.GetNpcHouse(kind);
}

// 0x001B18C4 (name is ours)
void StrcDataMgr::Initialize()
{
    sead::Heap* heap = HeapInit::s_pRealEstateHeap;
    s_HobjMgr.Initialize(heap, 0xC800);
    s_SobjMgr.Initialize(heap, 0x26C00);
    s_FobjMgr.Initialize(heap, 0x44C00);
    s_FobjSpMgr.Initialize(heap, 0x1E00);
    s_PlanMgr.Initialize(heap, 0xBE00);
    s_DobjMgr.Initialize(heap, 0x12200);
}
} // namespace strcdata
