#pragma once

#include "decomp.h"
#include "Bs/dTourAcreList.h"
#include "field/dFieldBuilderUtil.h"
#include "g3d/dResourceLoader.h"
#include "mutil/dBaseResourceMgr.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// The resources of the tour fields (names are ours): the texture of the bald grass, the item layouts of the 18 tour
// grounds ("FgDataTour/<ground>.bin") and the acre lists of the tour maps. They are loaded into the stage heap.
// RTTI 17BsTourFieldResMgr @ 0x008CC4D8
// vtable 0x008F3680 (vptr 0x008F3688), offset_to_top 0, 22 entries
class BsTourFieldResMgr : public ::UtlBase<Base>
{
public:
    // the number of the tour grounds with an item layout
    static const u32 FG_DATA_NUM = 18;

    BsTourFieldResMgr(); // 0x002CB260
    virtual ~BsTourFieldResMgr(); // slot 0x00 (deleting: slot 0x04)
    oml::framework::Result Calc() override; // 0x002CB258 slot 0x24
    oml::framework::Result Draw() override; // 0x002CB250 slot 0x30
    bool StartInitialize() override; // 0x002CACCC slot 0x40
    oml::framework::Result UpdateInitialize() override; // 0x002CA624 slot 0x44
    bool EndInitialize() override; // 0x002CA610 slot 0x48
    bool StartFinalize() override; // 0x002CB070 slot 0x4C
    oml::framework::Result UpdateFinalize() override; // 0x002CB068 slot 0x50
    bool EndFinalize() override; // 0x002CAEC0 slot 0x54

    static BsTourFieldResMgr* GetInstance(); // 0x002CB058
    // the item layout of a file of the tour (NULL if it is not loaded)
    FgDataLoader* GetFgData(const char* name); // 0x002CB088
    // the texture of the bald grass (NULL if it is not loaded)
    g3d::ResourceLoader* GetGrassBaldness(); // 0x002CB144
    // the acre lists of the tour maps: the village (TourData::m_State 0) with the sea on the left / right side, the
    // peninsula (1), the island (2)
    TourAcreList* GetVillageLeftAcreList(); // 0x002CB238
    TourAcreList* GetVillageRightAcreList(); // 0x002CB244
    TourAcreList* GetPeninsulaAcreList(); // 0x002CB22C
    TourAcreList* GetIslandAcreList(); // 0x002CB220

    static BsTourFieldResMgr* s_pInstance;

    mutil::BaseResourceMgr<g3d::ResourceLoader, 1u> m_TextureMgr;    // 0x0014 Bg/Outdoor/Textures/GrassBaldness.bcres
    mutil::BaseResourceMgr<FgDataLoader, FG_DATA_NUM> m_FgDataMgr;   // 0x015C
    TourAcreList m_VillageLeftAcreList;                              // 0x1388
    TourAcreList m_VillageRightAcreList;                             // 0x1478
    TourAcreList m_PeninsulaAcreList;                                // 0x1568
    TourAcreList m_IslandAcreList;                                   // 0x1658
};
ASSERT_OFFSET(BsTourFieldResMgr, m_TextureMgr, 0x14);
ASSERT_OFFSET(BsTourFieldResMgr, m_FgDataMgr, 0x15C);
ASSERT_OFFSET(BsTourFieldResMgr, m_VillageLeftAcreList, 0x1388);
ASSERT_SIZE(BsTourFieldResMgr, 0x1748);
