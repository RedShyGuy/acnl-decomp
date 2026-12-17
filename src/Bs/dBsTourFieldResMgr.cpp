#include "Bs/dBsTourFieldResMgr.h"
#include "Other/dHeapInit.h"
#include "Other/dSaveProcess.h"
#include "sead/seadExpHeap.h"
#include "Sc/dScStageExtern.h"
#include "Sv/dSvChecksum.h"
#include <cstring>
#include "field/dBgJmpData.h"

// 0x009517FC (name is ours)
BsTourFieldResMgr* BsTourFieldResMgr::s_pInstance;

namespace {

// the texture of the bald grass
const char* const GRASS_BALDNESS_PATH = "Bg/Outdoor/Textures/GrassBaldness.bcres";

// the key of a resource path (the CRC of the path)
DECOMP_ALWAYS_INLINE mutil::ResourceKey MakeKey(const char* path)
{
    mutil::ResourceKey key;
    key.Set(SvCalcCrc32C(path, std::strlen(path), 0xFFFFFFFF, 0xFFFFFFFF));
    return key;
}

} // namespace

// 0x002CA610
bool BsTourFieldResMgr::EndInitialize()
{
    s_pInstance = this;
    return true;
}

// 0x002CA624
oml::framework::Result BsTourFieldResMgr::UpdateInitialize()
{
    sead::Heap* heap = HeapInit::s_pStageHeap;
    bool isLoaded = m_TextureMgr.Load(GRASS_BALDNESS_PATH).IsValid();
    // (the image of the array at 0x00857D48)
    const char* const names[FG_DATA_NUM] = {
        "FgDataTour/Default.bin", "FgDataTour/A0.bin", "FgDataTour/C0.bin", "FgDataTour/F0.bin",
        "FgDataTour/F1.bin",      "FgDataTour/F2.bin", "FgDataTour/F3.bin", "FgDataTour/F4.bin",
        "FgDataTour/F5.bin",      "FgDataTour/G0.bin", "FgDataTour/G1.bin", "FgDataTour/G2.bin",
        "FgDataTour/H0.bin",      "FgDataTour/H1.bin", "FgDataTour/H2.bin", "FgDataTour/H3.bin",
        "FgDataTour/J0.bin",      "FgDataTour/L0.bin",
    };
    for (u32 i = 0; i < FG_DATA_NUM; i++) {
        isLoaded &= m_FgDataMgr.Load(names[i]).IsValid();
    }
    isLoaded &= m_VillageLeftAcreList.Load("TemplateData/village/sea_side_left.bin", heap);
    isLoaded &= m_VillageRightAcreList.Load("TemplateData/village/sea_side_right.bin", heap);
    isLoaded &= m_PeninsulaAcreList.Load("TemplateData/island/peninsula_type.bin", heap);
    isLoaded &= m_IslandAcreList.Load("TemplateData/island/island_type.bin", heap);
    if (BgJmpData::GetInstance()->ReadIndoor(heap) & isLoaded) {
        return oml::framework::RESULT_SUCCESS;
    }
    return oml::framework::RESULT_RETRY;
}

// 0x002CACCC
bool BsTourFieldResMgr::StartInitialize()
{
    sead::Heap* heap = HeapInit::s_pStageHeap;
    if (heap != NULL) {
        m_TextureMgr.Initialize(heap, mutil::BaseResourceMgr<g3d::ResourceLoader, 1u>::DEFAULT_HEAP_SIZE);
        m_FgDataMgr.Initialize(heap, mutil::BaseResourceMgr<FgDataLoader, FG_DATA_NUM>::DEFAULT_HEAP_SIZE);
    }
    return true;
}

// 0x002CAEC0
bool BsTourFieldResMgr::EndFinalize()
{
    BgJmpData::GetInstance()->UnloadIndoor();
    m_VillageLeftAcreList.Unload();
    m_VillageRightAcreList.Unload();
    m_PeninsulaAcreList.Unload();
    m_IslandAcreList.Unload();
    m_FgDataMgr.Finalize();
    m_TextureMgr.Finalize();
    return true;
}

// 0x002CB058
BsTourFieldResMgr* BsTourFieldResMgr::GetInstance()
{
    return s_pInstance;
}

// 0x002CB068
oml::framework::Result BsTourFieldResMgr::UpdateFinalize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x002CB070
bool BsTourFieldResMgr::StartFinalize()
{
    s_pInstance = NULL;
    return true;
}

// 0x002CB088
FgDataLoader* BsTourFieldResMgr::GetFgData(const char* name)
{
    return m_FgDataMgr.Get(MakeKey(name));
}

// 0x002CB144
g3d::ResourceLoader* BsTourFieldResMgr::GetGrassBaldness()
{
    return m_TextureMgr.Get(MakeKey(GRASS_BALDNESS_PATH));
}

// 0x002CB220
TourAcreList* BsTourFieldResMgr::GetIslandAcreList()
{
    return &m_IslandAcreList;
}

// 0x002CB22C
TourAcreList* BsTourFieldResMgr::GetPeninsulaAcreList()
{
    return &m_PeninsulaAcreList;
}

// 0x002CB238
TourAcreList* BsTourFieldResMgr::GetVillageLeftAcreList()
{
    return &m_VillageLeftAcreList;
}

// 0x002CB244
TourAcreList* BsTourFieldResMgr::GetVillageRightAcreList()
{
    return &m_VillageRightAcreList;
}

// 0x002CB250
oml::framework::Result BsTourFieldResMgr::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x002CB258
oml::framework::Result BsTourFieldResMgr::Calc()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x002CB260
BsTourFieldResMgr::BsTourFieldResMgr()
{
    // (only the members are constructed)
}

// 0x002CB3A8
// 0x002CB314 (deleting dtor)
BsTourFieldResMgr::~BsTourFieldResMgr()
{
    // (only the members are destroyed)
}
