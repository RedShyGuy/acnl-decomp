#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"
#include "g3d/dModel.h"
#include "g3d/dResourceLoader.h"
#include "g3d/dSkeletalModel.h"
#include "Item/dResLoader.h"
#include "ssys/ma/dHeapAllocator.h"

class AcPlayer;
struct SvMannequin;

// RTTI 14AcFtrMannequin @ ModuleFtr.cro +0x23E3C
// vtable +0x28068 in ModuleFtr.cro, offset_to_top 0, 69 entries
// vtable +0x28184 in ModuleFtr.cro, offset_to_top -104, 4 entries (bgcheck::MoveBg)
// vtable +0x2819C in ModuleFtr.cro, offset_to_top -176, 72 entries (script::ITalkRecept of ObjTalkRecept)
// vtable +0x282C4 in ModuleFtr.cro, offset_to_top -300, 14 entries (script::IFlowRecept of ObjTalkRecept)
// The mannequin furniture (class name after the RTTI of the module, all other names are ours): it shows the outfit of
// one of the mannequins of the save data (the four of a player, SvPlayer::mannequins, or the two of GracieGrace on
// NAME_DEPARTMENT_STORE_3F, SvTownShops::gracieMannequins) as models: socks, tops, hat (as a model and as a skeletal model), shoes, bottom and accessory. Each part keeps two
// sets of loaders and models and swaps them, so that the old one stays until the new one is built. The class is in
// ModuleFtr, which has its vtables, destructor and most functions; the factory (with the constructor, which only
// builds the parts after the zeroed memory) and the functions the player and the menus call are in the main program,
// and they reach the module through the import table of static.crs. The vtable overrides of the module: the
// destructor, slots 0x50, 0xB8, 0xCC, 0xD0, 0xE8, 0xEC and the talk slots OnPageEnd/OnChoice (new primary slots
// 0x10C/0x110); 0xB0 and 0xC4 are in the main program. The other module entries are copies of the functions of AcFtr
// with the same code as in the main program.
class AcFtrMannequin : public ::AcFtr
{
public:
    // the number of the mannequins (index of s_Mannequins, by the item; see GetIndex)
    static const s32 MANNEQUIN_NUM = 4;

    // A part of the outfit with its resources: two loaders of the item resources and the resources of the models,
    // two models (index m_Current) and their allocators; one copy of the code per part (template, the argument is
    // ours: the order of the members)
    template <s32 N>
    class ItemModelPart
    {
    public:
        void Setup();    // (module; the instances below)
        void Finalize(); // (module)

        ssys::ma::HeapAllocator m_Allocators[2]; // 0x000
        g3d::ResourceLoader m_Resources[2];      // 0x010
        item::ResLoader m_ItemResources[2];      // 0x220
        g3d::Model m_Models[2];                  // 0x448
        u8 m_IsLoaded[2];                        // 0x460
        u8 m_Current;                            // 0x462
    };

    // the hat as a model (no item resource)
    class HatPart
    {
    public:
        void Setup();    // 0x0014FF38 (ModuleFtr.cro +0x019174)
        void Finalize(); // 0x0014FF00 (ModuleFtr.cro +0x019240)

        ssys::ma::HeapAllocator m_Allocators[2]; // 0x000
        g3d::ResourceLoader m_Resources[2];      // 0x010
        g3d::Model m_Models[2];                  // 0x220
        u8 m_IsLoaded[2];                        // 0x238
        u8 m_Current;                            // 0x23A
    };

    // the hat as a skeletal model (two item resources)
    class HatSkeletalPart
    {
    public:
        void Setup();    // 0x0014FF40 (ModuleFtr.cro +0x0128CC)
        void Finalize(); // 0x0014FF08 (ModuleFtr.cro +0x018508)

        ssys::ma::HeapAllocator m_Allocators[2];  // 0x000
        item::ResLoader m_ItemResources[2];       // 0x010
        item::ResLoader m_ItemResources2[2];      // 0x238
        g3d::SkeletalModel m_Models[2];           // 0x460
        u8 m_IsLoaded[2];                         // 0x478
        u8 m_Unknown47A[2];                       // 0x47A
        u8 m_Current;                             // 0x47C
    };

    // the accessory (only an item resource)
    class AccessoryPart
    {
    public:
        void Setup();    // 0x0014FF48 (ModuleFtr.cro +0x018D78)
        void Finalize(); // 0x0014FF10 (ModuleFtr.cro +0x018E48)

        ssys::ma::HeapAllocator m_Allocators[2]; // 0x000
        item::ResLoader m_ItemResources[2];      // 0x010
        g3d::Model m_Models[2];                  // 0x238
        u8 m_IsLoaded[2];                        // 0x250
        u8 m_Current;                            // 0x252
    };

    virtual ~AcFtrMannequin(); // ModuleFtr.cro +0x0117BC slot 0x00
    // ModuleFtr.cro +0x00CE08 slot 0x04 (deleting dtor)

    // (module) from the mannequin heap of BsFtrMgr (cleared), without BsFtrMgr from the process memory; the deleting
    // destructor frees there
    static void* operator new(size_t size); // 0x00150768 (ModuleFtr.cro +0x00CE54)

    void vf_0x50(u8 message, netgame::PlayerNo player) override;              // ModuleFtr.cro +0x00CC20 slot 0x50
    // builds the parts and registers the mannequin in s_Mannequins
    bool OnModelBuilt() override;                                             // 0x0024F734 slot 0xB0
    bool OnCalc() override;                                                   // ModuleFtr.cro +0x00C1B8 slot 0xB8
    // removes the mannequin from s_Mannequins and finalizes the parts
    bool OnEndFinalize() override;                                            // 0x0024F6C4 slot 0xC4
    void AddToScene() override;                                               // ModuleFtr.cro +0x00AB08 slot 0xCC
    void UpdateModelMatrix() override;                                        // ModuleFtr.cro +0x00AEA4 slot 0xD0
    bool LoadExtra(const SvFgName* item, sead::Heap* heap) override;          // ModuleFtr.cro +0x00B2C0 slot 0xE8
    bool LoadExtraAsync(const SvFgName* item, sead::Heap* heap) override;     // ModuleFtr.cro +0x00C6D8 slot 0xEC
    // calls the member function in m_OnPageEnd once and clears it
    void OnPageEnd(u8 value) override;                                        // ModuleFtr.cro +0x00B264 slot 0x10C
    // ModuleFtr.cro +0x02041C (thunk 176, with a copy of the body)
    void OnChoice(const script::ChoiceItem* item, s32 cursor) override;       // ModuleFtr.cro +0x00B738 slot 0x110
    // ModuleFtr.cro +0x00B730 (thunk 176)

    // (module) the index of the mannequin: by the item of the furniture (0x76ACDC; -1 becomes 0)
    s32 GetIndex(); // 0x0014FEE8 (ModuleFtr.cro +0x00C654)
    // (module) loads all parts again from the outfit of the mannequin (GetMannequin)
    void ReloadOutfit(); // 0x0014FEC8 (ModuleFtr.cro +0x00A73C)
    // (module) sends the outfit to the other players (only in a game with several players)
    void SendOutfit(); // 0x0014FED0 (ModuleFtr.cro +0x011D34)
    // (module) starts the sound at the audio object of the furniture (if there is one)
    void StartSound(u32 soundId); // 0x0014FED8 (ModuleFtr.cro +0x00CC04)
    // (module) loads the hat and the tops again (after a My Design was removed from them)
    void ReloadDesignParts(); // 0x0014FEE0 (ModuleFtr.cro +0x00B114)

    // the mannequin data of the index: on NAME_DEPARTMENT_STORE_3F one of the two of GracieGrace (0 or another index),
    // else the mannequin of the player whose house it is (Func6FB8CC, else the current player)
    static SvMannequin* GetMannequin(u32 index); // 0x0024F530
    // the player has put on (dressed) the mannequin of the index: loads and sends its outfit (SE_OBJ_MANNEQUIN_ON)
    static void OnDressed(u32 index); // 0x0024F58C
    // a My Design of the player was changed: the hat and the tops of the player's mannequins that show the design of
    // the index are taken off; with isReload the changed mannequins load their parts again
    static void RemoveDesign(u32 saveNo, u32 index, bool isReload); // 0x0024F5CC
    // the outfit of the mannequin of the index was changed by the player (ModuleIndoor; the player is not used)
    static void OnOutfitChanged(const AcPlayer* player, u32 index); // 0x0024F7A4
    // loads the outfit of the mannequin of the index again; for another player's change with SE_OBJ_MANNEQUIN_CHANGE_REMOTE
    DECOMP_NOINLINE static void OnOutfitChanged(u32 index, bool isRemote); // 0x0024F7B0

    // the outfit of a mannequin for the other players (PACKET_MANNEQUIN_OUTFIT, 26 bytes; names are ours)
    struct OutfitPacket
    {
        // the outfit of the mannequin of the index (GetMannequin; called by SendOutfit)
        void Set(u32 index); // 0x0029C618

        SvFgName hat;       // 0x00 (the parts as in SvMannequin)
        SvFgName accessory; // 0x04
        SvFgName tops;      // 0x08
        SvFgName bottom;    // 0x0C
        SvFgName socks;     // 0x10
        SvFgName shoes;     // 0x14
        u8 index;           // 0x18 the mannequin
    };

    // the outfit of a mannequin from the network: it is written into the mannequin of the host (else of the current
    // player), the mannequin loads it again with SE_OBJ_MANNEQUIN_CHANGE_REMOTE
    static void ReceiveOutfit(const OutfitPacket* packet); // 0x0029C560

    // the mannequins that are built, by index
    static AcFtrMannequin* s_Mannequins[MANNEQUIN_NUM];

    ItemModelPart<0> m_Socks;          // 0x0834
    ItemModelPart<1> m_Tops;           // 0x0C98
    HatPart m_Hat;                     // 0x10FC
    ItemModelPart<2> m_Shoes;          // 0x1338
    ItemModelPart<3> m_Bottom;         // 0x179C
    HatSkeletalPart m_HatSkeletal;     // 0x1C00
    AccessoryPart m_Accessory;         // 0x2080
    u8 m_Unknown22D4;                  // 0x22D4 (vf_0x50: 1 for message 4, 0 for 14)
    void (AcFtrMannequin::*m_OnPageEnd)(); // 0x22D8 (OnPageEnd)
    u8 m_Unknown22E0;                  // 0x22E0
    u8 m_Unknown22E1;                  // 0x22E1
    u8 m_Unknown22E2;                  // 0x22E2
    u8 m_Unknown22E3[5];               // 0x22E3 (no access seen; the factory allocates 0x22E8)
};
ASSERT_SIZE(AcFtrMannequin::ItemModelPart<0>, 0x464);
ASSERT_SIZE(AcFtrMannequin::HatPart, 0x23C);
ASSERT_SIZE(AcFtrMannequin::HatSkeletalPart, 0x480);
ASSERT_SIZE(AcFtrMannequin::AccessoryPart, 0x254);
ASSERT_OFFSET(AcFtrMannequin, m_Socks, 0x834);
ASSERT_OFFSET(AcFtrMannequin, m_Hat, 0x10FC);
ASSERT_OFFSET(AcFtrMannequin, m_HatSkeletal, 0x1C00);
ASSERT_OFFSET(AcFtrMannequin, m_Accessory, 0x2080);
ASSERT_OFFSET(AcFtrMannequin, m_OnPageEnd, 0x22D8);
ASSERT_SIZE(AcFtrMannequin, 0x22E8);
ASSERT_SIZE(AcFtrMannequin::OutfitPacket, 26);

// the module instances of the parts
template <> void AcFtrMannequin::ItemModelPart<0>::Setup(); // 0x0014FF28 (ModuleFtr.cro +0x012F78)
template <> void AcFtrMannequin::ItemModelPart<0>::Finalize(); // 0x0014FEF0 (ModuleFtr.cro +0x019360)
template <> void AcFtrMannequin::ItemModelPart<1>::Setup(); // 0x0014FF30 (ModuleFtr.cro +0x012C18)
template <> void AcFtrMannequin::ItemModelPart<1>::Finalize(); // 0x0014FEF8 (ModuleFtr.cro +0x01960C)
template <> void AcFtrMannequin::ItemModelPart<2>::Setup(); // 0x0014FF50 (ModuleFtr.cro +0x012650)
template <> void AcFtrMannequin::ItemModelPart<2>::Finalize(); // 0x0014FF18 (ModuleFtr.cro +0x0197C8)
template <> void AcFtrMannequin::ItemModelPart<3>::Setup(); // 0x0014FF58 (ModuleFtr.cro +0x0123D4)
template <> void AcFtrMannequin::ItemModelPart<3>::Finalize(); // 0x0014FF20 (ModuleFtr.cro +0x018FF0)
