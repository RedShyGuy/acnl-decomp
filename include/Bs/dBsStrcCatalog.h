#pragma once

#include "decomp.h"
#include "g3d/dMaterialAnim.h"
#include "g3d/dModel.h"
#include "g3d/dResourceLoader.h"
#include "g3d/dSkeletalAnim.h"
#include "g3d/dSkeletalModel.h"
#include "Item/dResLoader.h"
#include "Other/dBase.h"
#include "Other/dClockHands.h"
#include "Audio/dAudioObj1.h"
#include "ssys/ma/dHeapAllocator.h"
#include "Utl/dUtlBase.h"

// The model of a structure in the list of the public works projects (PWorkList, PWorkDeleteList): the selected project
// is shown on a base (fobj_base, fobj_base_S for the field objects, fobj_base_bridge for the bridges); while the next
// model loads, the last one stays (two slots). Three projects show a question mark (fobj_hatena). Only the class name is
// from the RTTI, all other names are ours.
// RTTI 13BsStrcCatalog @ 0x008CB97C
// vtable 0x008EF0EC (vptr 0x008EF0F4), offset_to_top 0, 22 entries
class BsStrcCatalog : public ::UtlBase<Base>
{
public:
    // m_Current, m_Next: no slot
    static const u8 SLOT_NONE = 2;

    BsStrcCatalog(); // 0x00229204
    virtual ~BsStrcCatalog(); // 0x002293A8 slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x00229398 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Calc(); // 0x0022904C slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x002278FC slot 0x30 | slot vf_0x30 of oml::framework::Process
    bool StartInitialize() override; // 0x00227764 slot 0x40
    oml::framework::Result UpdateInitialize() override; // 0x00227564 slot 0x44
    bool EndInitialize() override; // 0x002270E0 slot 0x48
    bool StartFinalize() override; // 0x002278E4 slot 0x4C
    oml::framework::Result UpdateFinalize() override; // 0x002278D4 slot 0x50
    bool EndFinalize() override; // 0x002277FC slot 0x54

    // (names are ours) the models of both slots go
    void Clear(); // 0x002274A4
    // the model of the next slot (when its files are there; Draw calls it again until they are)
    void LoadModel(); // 0x00227DBC
    // the structure of a project is shown
    void SetProject(u8 project); // 0x00229054

    // (name after libgarden for the other managers)
    static BsStrcCatalog* s_pInstance;

    ssys::ma::HeapAllocator m_Allocator;       // 0x0014 "BsStrcCatalog"
    ssys::ma::HeapAllocator m_TexAllocator;    // 0x001C "BsStrcCatalogTex"
    g3d::ResourceLoader m_StrcLut;             // 0x0024 Strc/sobj/lut/Lut_sobj.bcres
    g3d::ResourceLoader m_FieldObjLut;         // 0x012C Strc/fobj/lut/Lut_fieldobj.bcres
    u8 m_Current;                              // 0x0234 the slot that is shown
    u8 m_Next;                                 // 0x0235 the slot that loads
    u8 m_Structures[2];                        // 0x0236 the structure of each slot (stage::StructureId)
    g3d::SkeletalModel m_Models[2];            // 0x0238
    g3d::SkeletalModel m_SubModels[2];         // 0x0250 (a second model of the file)
    g3d::MaterialAnim m_MaterialAnims[2];      // 0x0268 the first texture animation of the file
    g3d::SkeletalAnim m_SkeletalAnims[2];      // 0x02A8 the first skeletal animation of the file
    g3d::ResourceLoader m_ModelFiles[2];       // 0x02D8
    g3d::ResourceLoader m_TextureFiles[2];     // 0x04E8 season00
    g3d::ResourceLoader m_RegionTextureFiles[2]; // 0x06F8 season00<region suffix> (if there is one)
    ClockHands m_ClockHands[2];                // 0x0908 (not used)
    u8 m_Unknown9E8[8];                        // 0x09E8
    bool m_HasSubModels[2];                    // 0x09F0 (Draw waits for the sub model too; never set)
    u8 m_Unknown9F2[2];                        // 0x09F2
    item::ResLoader m_DesignFiles[2];          // 0x09F4 the design of the custom design sign / the standee
    AudioObj1 m_Sounds[2];                     // 0x0C1C (not used)
    bool m_HasRegionTextures[2];               // 0x0CDC
    s8 m_IsQuestionMark;                       // 0x0CDE
    g3d::ResourceLoader m_BaseFile;            // 0x0CE0 Strc/fobj/fobj_base
    g3d::Model m_Base;                         // 0x0DE8
    g3d::ResourceLoader m_SmallBaseFile;       // 0x0DF4 Strc/fobj/fobj_base_S
    g3d::Model m_SmallBase;                    // 0x0EFC
    g3d::ResourceLoader m_BridgeBaseFile;      // 0x0F08 Strc/fobj/fobj_base_bridge
    g3d::SkeletalModel m_BridgeBase;           // 0x1010
    g3d::ResourceLoader m_QuestionMarkFile;    // 0x101C Strc/fobj/fobj_hatena
    g3d::SkeletalModel m_QuestionMark;         // 0x1124
    g3d::MaterialAnim m_QuestionMarkMaterialAnim; // 0x1130
    g3d::SkeletalAnim m_QuestionMarkSkeletalAnim; // 0x1150
};
ASSERT_OFFSET(BsStrcCatalog, m_Allocator, 0x14);
ASSERT_OFFSET(BsStrcCatalog, m_Current, 0x234);
ASSERT_OFFSET(BsStrcCatalog, m_Models, 0x238);
ASSERT_OFFSET(BsStrcCatalog, m_ModelFiles, 0x2D8);
ASSERT_OFFSET(BsStrcCatalog, m_ClockHands, 0x908);
ASSERT_OFFSET(BsStrcCatalog, m_DesignFiles, 0x9F4);
ASSERT_OFFSET(BsStrcCatalog, m_Sounds, 0xC1C);
ASSERT_OFFSET(BsStrcCatalog, m_HasRegionTextures, 0xCDC);
ASSERT_OFFSET(BsStrcCatalog, m_BaseFile, 0xCE0);
ASSERT_OFFSET(BsStrcCatalog, m_QuestionMark, 0x1124);
ASSERT_SIZE(BsStrcCatalog, 0x1168);
