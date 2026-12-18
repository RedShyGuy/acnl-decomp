#include "Player/dPlayerLegsBank.h"
#include "Player/dPlayerApi.h"
#include "Player/dPlayerModel.h"
#include "Bs/dBsPlayerMgr.h"

#include "sead/seadSafeStringBase.h"

// 0x00954F98
const char* PlayerLegsBank::s_ModelPath = "Player/legs_mdl/Common.bcres";

// 0x00272980 slot 0x10 (name is ours)
bool PlayerLegsBank::LoadResource(const Keyword& keyword, u32 slot)
{
    const bool isSocks = keyword.m_Name.GetKind() == item::KIND_SOCKS;
    sead::Heap* heap = GetAllocator(slot)->m_pHeap;
    if (s_ModelPath == NULL ||
        GetLoader(slot, 0)->g3d::ResourceLoader::Load(sead::SafeStringBase<char>(s_ModelPath), heap, 128) != true) {
        return false;
    }
    item::ResLoader* textures = GetLoader(slot, 1);
    if (isSocks && !textures->Load(&keyword.m_Name, heap, 0, 0, 0, true, 0)) {
        return false;
    }
    return true;
}

// 0x00272A7C slot 0x18 (name is ours)
bool PlayerLegsBank::Initialize(const Keyword& keyword, u32 slot, bool isReady)
{
    if (!isReady) {
        return false;
    }
    ssys::ma::HeapAllocator* allocator = GetAllocator(slot);
    item::ResLoader* model = GetLoader(slot, 0);
    item::ResLoader* textures = GetLoader(slot, 1);
    const bool isSocks = keyword.m_Name.GetKind() == item::KIND_SOCKS;
    if (isSocks) {
        textures->Read(0x10000, 0x30000, 0x20000);
        textures->SetHeaps(GetVramAHeap(slot), GetVramBHeap(slot), NULL);
    }
    model->Read(0x10000, 0x30000, 0x20000);
    model->SetHeaps(GetVramAHeap(slot), GetVramBHeap(slot), NULL);
    if (m_pAppearance != NULL) {
        PlayerModel::SetModelColors(static_cast<const nw::gfx::res::ResModelData*>(model->GetGraphicsFile().GetModels(0)),
                   GetValidHairColor(m_pAppearance), GetValidEyeColor(m_pAppearance), &keyword.m_UnknownC, 16);
    }
    if (isSocks) {
        textures->InitializeCgfx(allocator, NULL, true);
    }
    model->InitializeCgfx(allocator, PlayerGetLutLoader(), true);
    model->InitializeCgfx(allocator, Func536700(), true);
    if (isSocks) {
        model->InitializeCgfx(allocator, textures, true);
    } else {
        model->InitializeCgfx(allocator, PlayerGetLegsTexLoader(), true);
    }
    model->InitializeCgfx(allocator, NULL, true);
    g3d::SetLightSetIndex(static_cast<const nw::gfx::res::ResModelData*>(model->GetGraphicsFile().GetModels(0)),
                          env::GetLightSetIndexEntry());
    return m_Models[slot].Create(nw::gfx::res::ResSceneObject(model->GetGraphicsFile().GetModels(0)), allocator,
                                 allocator, 0, true, 1);
}

// 0x00272D3C slot 0x1C (name is ours)
bool PlayerLegsBank::Finalize(const Keyword& keyword, u32 slot)
{
    m_Models[slot].Finalize();
    GetLoader(slot, 1)->Release();
    GetLoader(slot, 0)->Release();
    return true;
}

// 0x00272D98 slot 0x14 (name is ours)
s32 PlayerLegsBank::LoadResourceSplit(const Keyword& keyword, u32 slot)
{
    const bool isSocks = keyword.m_Name.GetKind() == item::KIND_SOCKS;
    if (s_ModelPath == NULL) {
        return 2;
    }
    sead::Heap* heap = GetAllocator(slot)->m_pHeap;
    item::ResLoader* model = GetLoader(slot, 0);
    bool isLoaded = model->LoadAsync(sead::SafeStringBase<char>(s_ModelPath), heap, 128);
    item::ResLoader* textures = GetLoader(slot, 1);
    if (isSocks) {
        isLoaded &= textures->Func536B74(&keyword.m_Name, heap, 0, 0, 0, 1, 0);
    }
    if (!isLoaded) {
        return 0;
    }
    if (model->IsLoadFailed() || textures->IsLoadFailed()) {
        model->g3d::ResourceLoader::Unload();
        textures->Release();
        return 2;
    }
    return 1;
}

// 0x00272ED0 (name is ours)
PlayerLegsBank::PlayerLegsBank() : m_pAppearance(NULL)
{
}

// 0x00273184 slot 0x00
// 0x00273118 (deleting dtor)
PlayerLegsBank::~PlayerLegsBank()
{
    // (only the bases and the members are destroyed)
}

// 0x00272868 (name is ours)
void PlayerLegsBank::RequestDraw(u32 /* sceneIdx */)
{
    g3d::SkeletalModel* model = GetCurrentModel();
    if (model == NULL) {
        return;
    }
    BsPlayerMgr::AddModel(BsPlayerMgr::MODEL_LIST_LEGS, model);
}

// 0x002728BC (name is ours)
bool PlayerLegsBank::SetColors(const ExchangeBankKeywordUnknown3* colors)
{
    if (m_pAppearance == NULL) {
        return false;
    }
    item::ResLoader* loader = GetLoader(GetCurrentSlot(), 0);
    if (loader->m_SetupResult == g3d::ResourceSet::SETUP_RESULT_NONE || !loader->m_GraphicsFile.IsValid() ||
        loader->m_GraphicsFile.ptr()->models.count == 0) {
        return false;
    }
    const nw::gfx::res::ResModelData* model =
        static_cast<const nw::gfx::res::ResModelData*>(loader->GetGraphicsFile().GetModels(0));
    PlayerModel::SetModelColors(model, GetValidHairColor(m_pAppearance), GetValidEyeColor(m_pAppearance), colors, 16);
    return true;
}
