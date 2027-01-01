#include "Other/dHeapInit.h"

#include "Other/dHeapUtil.h"
#include "Other/dRegion.h"
#include "nn/os/os_MemoryBlock.h"
#include "sead/seadExpHeap.h"
#include "sead/seadHeapMgr.h"
#include "sead/seadNew.h"
#include "ssys/ma/dAllocator.h"
#include "Sv/dSvApi.h"
#include "Sc/dScStage.h"
#include "script/dMgr.h"
#include "sead/seadUnitHeap.h"

namespace HeapInit {
__attribute__((noinline)) u32 GetUgcHeapSize();
__attribute__((noinline)) u32 GetPhotoHeapSize();
} // namespace
namespace HeapInit {
// 0x00953C48
sead::ExpHeap* s_pNoDeviceRootHeap = NULL;
// 0x00953C4C
sead::ExpHeap* s_pStageHeap = NULL;
// 0x00953C50
sead::ExpHeap* s_pVillageSeasonHeap = NULL;
// 0x00953C54
sead::ExpHeap* s_pVrBoxHeap = NULL;
// 0x00953C58
sead::ExpHeap* s_pWeatherHeap = NULL;
// 0x00953C5C
sead::ExpHeap* s_pFieldHeap = NULL;
// 0x00953C60
sead::ExpHeap* s_pIslandFieldHeap = NULL;
// 0x00953C64
sead::ExpHeap* s_pRealEstateHeap = NULL;
// 0x00953C68
sead::ExpHeap* s_pBgHeap = NULL;
// 0x00953C6C
sead::ExpHeap* s_pStrcHeap = NULL;
// 0x00953C70
sead::ExpHeap* s_pMyDesignWorkHeap = NULL;
// 0x00953C74
sead::ExpHeap* s_pHumanAnimBankHeap = NULL;
// 0x00953C78
sead::ExpHeap* s_pSeadParticleHeap = NULL;
// 0x00953C7C
sead::UnitHeap* s_pParticleHandleHeap = NULL;
// 0x00953C80
sead::UnitHeap* s_pModelEffectUnitHeap = NULL;
// 0x00953C84
sead::ExpHeap* s_pModelEffectResHeap = NULL;
// the heap of the parameter files lies in the block of this file, so something here used it in the original (ARMCC
// moves variables a file never uses out of its block; here it is unused, and the heaps behind it are addressed 4
// bytes lower than in the original); nothing sets it
// 0x00953C88 (name is ours)
sead::Heap* s_pParameterFileHeap = NULL;
// 0x00953C8C
sead::ExpHeap* s_pFaderHeap = NULL;
// 0x00953C90
sead::ExpHeap* s_pUgcHeap = NULL;
// 0x00953C94
sead::ExpHeap* s_pScriptHeap = NULL;
// 0x00953C98
sead::ExpHeap* s_pFontHeap = NULL;
// 0x00953C9C
sead::ExpHeap* s_pPhotoHeap = NULL;
// 0x00953CA0
sead::ExpHeap* s_pSaveHeap = NULL;
// 0x00953CA4
sead::ExpHeap* s_pSoundHeap = NULL;
// 0x00953CA8
sead::ExpHeap* s_pSoundExtStageHeap = NULL;
// 0x00953CAC
sead::ExpHeap* s_pNetHeap = NULL;
// 0x00953CB0
sead::ExpHeap* s_pNetGameHeap = NULL;
// 0x00953CB4
sead::ExpHeap* s_pExhibitionParkHeap = NULL;
// 0x00953CB8
sead::ExpHeap* s_pDLLHeap = NULL;
// 0x00953CBC
sead::ExpHeap* s_pWorkHeap = NULL;
// 0x00953CC4
sead::Heap* s_pUnknown953CC4 = NULL;

// 0x00A1967C
nn::os::MemoryBlock s_MemoryBlock;
// the memory block of the root heap is constructed and its destructor registered
// 0x007A0ACC (static initializer)

namespace {
// the size of the memory block of the root heap
const u32 ROOT_MEMORY_SIZE = 0x3CD800;
// the size of the heap "SaveAllocator"
const u32 SAVE_ALLOCATOR_SIZE = 0xBB800;
} // namespace

// 0x0011D5C0
#pragma no_inline
void CreateAllHeaps()
{
    s_pParameterFileHeap = NULL;
    s_MemoryBlock.AllocateBlock(ROOT_MEMORY_SIZE);
    sead::ExpHeap* root = CreateNoDeviceRootHeap(&s_MemoryBlock);
    sead::Heap* heap = sead::HeapMgr::s_pInstance->getCurrentHeap();
    CreateDLLHeap(root);
    CreateWorkHeap(heap);
    CreateStageHeap(heap);
    CreateFieldHeap(heap);
    CreateRealEstateHeap(heap);
    CreateHumanAnimBankHeap(heap);
    CreateWeatherHeap(heap);
    CreateSeadParticleHeap(heap);
    CreateParticleHandleHeap(s_pSeadParticleHeap);
    // (armlink replaced a call with NULL here by its result 0)
    CreateModelEffectUnitHeap(heap);
    CreateModelEffectResHeap(heap);
    CreateFaderHeap(heap);
    CreateUgcHeap(heap);
    CreateScriptHeap(heap);
    CreateFontHeap(heap);
    // (armlink replaced a call with heap here by its result 0)
    CreateSoundHeap(heap);
    CreateSaveHeap(heap);
    CreateSaveAllocator(SAVE_ALLOCATOR_SIZE, heap);
    CreateNetHeap(root);
    CreateNetGameHeap(heap);
    CreatePhotoHeap(heap);
}

// 0x0012C00C (name is ours)
void DestroyAllHeaps()
{
    DestroyWorkHeap();
    DestroyFieldHeap();
    DestroyRealEstateHeap();
    DestroyHumanAnimBankHeap();
    DestroyWeatherHeap();
    DestroyParticleHandleHeap();
    DestroySeadParticleHeap();
    // (armlink removed a call here)
    DestroyModelEffectUnitHeap();
    DestroyModelEffectResHeap();
    DestroyFaderHeap();
    DestroyUgcHeap();
    DestroyScriptHeap();
    DestroyFontHeap();
    // (armlink removed a call here)
    DestroySoundHeap();
    DestroySaveHeap();
    DestroySaveAllocator();
    if (g_UnknownAC2930.unk_0x3) {
        DestroyNetHeap();
    }
    DestroyPhotoHeap();
}

// 0x00133C14 (name is ours)
void DestroySaveAllocator()
{
    ssys::ma::Allocator* allocator = g_SvSaveMemory.pAllocator;
    if (allocator == NULL) {
        return;
    }
    sead::Heap* heap = allocator->m_pHeap;
    if (heap != NULL) {
        allocator->SetHeap(NULL);
        heap->destroy();
    }
    g_SvSaveMemory.pAllocator = NULL;
}

// 0x0011EEC8
bool CreateSaveAllocator(u32 size, sead::Heap* parent)
{
    sead::ExpHeap* heap = HeapUtil::CreateExpHeapWithCName(size, parent, "SaveAllocator", 128);
    g_SvSaveMemory.pAllocator = new (heap, 4) ssys::ma::Allocator();
    return g_SvSaveMemory.pAllocator->SetHeap(heap);
}

// 0x00120760 (name is ours)
u32 GetFontHeapSize()
{
    const u32 japanSize = 0x145000;
    return GetRegionIndex() == REGION_INDEX_JAPAN ? japanSize : 0xF0000;
}
} // namespace HeapInit

// (a variable of another file of the game)
// 0x00AC2930
UnknownAC2930 g_UnknownAC2930;

// The Thumb part of HeapInit: the functions that make the heaps of the game (names after libgarden). Each heap gets the
// name of its variable; ARMCC calls ARM copies of the SafeString constructor (0x002F6D78), of ExpHeap::create, of the
// SafeString destructor and of PtrArray::pushBack (0x00122BB0) from here.
#pragma thumb

namespace HeapInit {
namespace {
// an ExpHeap of parent at its front (inline)
inline sead::ExpHeap* CreateExpHeap(u32 size, const char* name, sead::Heap* parent, bool enableLock)
{
    return sead::ExpHeap::create(size, name, parent, sead::Heap::HEAP_DIRECTION_FORWARD, enableLock);
}

} // namespace

// 0x00100400
#pragma inline
__attribute__((noinline)) sead::ExpHeap* CreateNoDeviceRootHeap(nn::os::MemoryBlock* block)
{
    const u32 size = block->GetSize();
    void* address = reinterpret_cast<void*>(block->GetAddress());
    {
        const sead::SafeStringBase<char>& name = sead::SafeStringBase<char>("NoDevice");
        s_pNoDeviceRootHeap = sead::ExpHeap::CreateRoot(address, size, &name, false);
    }
    sead::HeapMgr::s_RootHeaps.pushBack(s_pNoDeviceRootHeap);
    return s_pNoDeviceRootHeap;
}
#pragma no_inline

// 0x00100048
sead::ExpHeap* CreateDLLHeap(sead::Heap* parent)
{
    const u32 size = 0x1B8000;
    s_pDLLHeap = sead::ExpHeap::create(size, "DLLHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return s_pDLLHeap;
}

// 0x00100088
sead::ExpHeap* CreateNetHeap(sead::Heap* parent)
{
    s_pNetHeap = sead::ExpHeap::create(0x215800, "NetHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, true);
    return s_pNetHeap;
}

// 0x001000C4
sead::ExpHeap* CreateUgcHeap(sead::Heap* parent)
{
    (void)&GetUgcHeapSize;
    const u32 size = GetUgcHeapSize();
    s_pUgcHeap = sead::ExpHeap::create(size, "UgcHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return s_pUgcHeap;
}

// 0x00100104
sead::ExpHeap* CreateFontHeap(sead::Heap* parent)
{
    const u32 size = GetFontHeapSize();
    s_pFontHeap = sead::ExpHeap::create(size, "FontHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return s_pFontHeap;
}

// 0x00100148
sead::ExpHeap* CreateSaveHeap(sead::Heap* parent)
{
    const u32 size = 0x8000;
    s_pSaveHeap = sead::ExpHeap::create(size, "SaveHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return s_pSaveHeap;
}

// 0x0010018C
sead::ExpHeap* CreateWorkHeap(sead::Heap* parent)
{
    const u32 size = 0x19000;
    s_pWorkHeap = sead::ExpHeap::create(size, "WorkHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return s_pWorkHeap;
}

// 0x001001D0
sead::ExpHeap* CreateFaderHeap(sead::Heap* parent)
{
    const u32 size = 0x400;
    s_pFaderHeap = sead::ExpHeap::create(size, "FaderHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return s_pFaderHeap;
}

// 0x00100214
sead::ExpHeap* CreateFieldHeap(sead::Heap* parent)
{
    const u32 size = 0x133000;
    s_pFieldHeap = sead::ExpHeap::create(size, "FieldHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return s_pFieldHeap;
}

// 0x00100260
sead::ExpHeap* CreatePhotoHeap(sead::Heap* parent)
{
    (void)&GetPhotoHeapSize;
    const u32 size = GetPhotoHeapSize();
    s_pPhotoHeap = sead::ExpHeap::create(size, "PhotoHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return s_pPhotoHeap;
}

// 0x001002A4
sead::ExpHeap* CreateSoundHeap(sead::Heap* parent)
{
    const u32 size = 0x580000;
    s_pSoundHeap = sead::ExpHeap::create(size, "SoundHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return s_pSoundHeap;
}

// 0x001002E8
sead::ExpHeap* CreateStageHeap(sead::Heap* parent)
{
    const u32 size = 0xEB8000;
    s_pStageHeap = sead::ExpHeap::create(size, "StageHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, true);
    return s_pStageHeap;
}

// 0x0010032C
sead::ExpHeap* CreateScriptHeap(sead::Heap* parent)
{
    const u32 size = script::Mgr::GetHeapSize();
    s_pScriptHeap = sead::ExpHeap::create(size, "ScriptHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    script::Mgr::CreateHeaps(s_pScriptHeap);
    return s_pScriptHeap;
}

// 0x00100378
sead::ExpHeap* CreateNetGameHeap(sead::Heap* parent)
{
    const u32 size = 0xD4800;
    s_pNetGameHeap = sead::ExpHeap::create(size, "NetGameHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, true);
    return s_pNetGameHeap;
}

// 0x001003BC
sead::ExpHeap* CreateWeatherHeap(sead::Heap* parent)
{
    const u32 size = 0x7600;
    s_pWeatherHeap = sead::ExpHeap::create(size, "WeatherHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return s_pWeatherHeap;
}

// 0x00100448
sead::ExpHeap* CreateRealEstateHeap(sead::Heap* parent)
{
    const u32 size = 0xA5000;
    s_pRealEstateHeap =
        sead::ExpHeap::create(size, "RealEstateHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return s_pRealEstateHeap;
}

// 0x00100490
sead::UnitHeap* CreateModelEffectUnitHeap(sead::Heap* parent)
{
    s_pModelEffectUnitHeap = sead::UnitHeap::tryCreateWithBlockNum(10000, 9, "ModelEffectUnitHeap", 4, parent, false);
    return s_pModelEffectUnitHeap;
}

// 0x001004DC
sead::ExpHeap* CreateSeadParticleHeap(sead::Heap* parent)
{
    const u32 size = 0x23FC00;
    s_pSeadParticleHeap =
        sead::ExpHeap::create(size, "SeadParticleHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return s_pSeadParticleHeap;
}

// 0x00100528
sead::ExpHeap* CreateHumanAnimBankHeap(sead::Heap* parent)
{
    const u32 size = 0x238333;
    s_pHumanAnimBankHeap =
        sead::ExpHeap::create(size, "HumanAnimBankHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return s_pHumanAnimBankHeap;
}

// 0x00100574
sead::ExpHeap* CreateModelEffectResHeap(sead::Heap* parent)
{
    const u32 size = 0x3C000;
    s_pModelEffectResHeap =
        sead::ExpHeap::create(size, "ModelEffectResHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return s_pModelEffectResHeap;
}

// 0x001005C0
sead::UnitHeap* CreateParticleHandleHeap(sead::Heap* parent)
{
    s_pParticleHandleHeap = sead::UnitHeap::tryCreateWithBlockNum(24, 16, "ParticleHandleHeap", 4, parent, false);
    return s_pParticleHandleHeap;
}
// 0x0010C2E4 (name is ours)
sead::ExpHeap* CreateBgHeap(sead::Heap* parent, u32 size)
{
    const u32 heapSize = size;
    s_pBgHeap = sead::ExpHeap::create(heapSize, "BgHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return s_pBgHeap;
}

// 0x0010C338 (name is ours)
sead::ExpHeap* CreateStrcHeap(sead::Heap* parent, u32 size)
{
    const u32 heapSize = size;
    s_pStrcHeap = sead::ExpHeap::create(heapSize, "StrcHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return s_pStrcHeap;
}

// 0x0010C380 (name is ours)
sead::ExpHeap* CreateVrBoxHeap(sead::Heap* parent)
{
    const u32 size = 0x8C00;
    s_pVrBoxHeap = sead::ExpHeap::create(size, "VrBoxHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return s_pVrBoxHeap;
}

// 0x0010C454 (name is ours)
sead::ExpHeap* CreateMyDesignWorkHeap(sead::Heap* parent, u32 size)
{
    const u32 heapSize = size;
    s_pMyDesignWorkHeap =
        sead::ExpHeap::create(heapSize, "MyDesignWorkHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, true);
    return s_pMyDesignWorkHeap;
}

// 0x0010C4B4 (name is ours)
sead::ExpHeap* CreateSoundExtStageHeap(sead::Heap* parent, u32 size)
{
    const u32 DEFAULT_SIZE = 0x140000;
    u32 heapSize = size;
    if (heapSize == 0) {
        heapSize = DEFAULT_SIZE;
    }
    s_pSoundExtStageHeap =
        sead::ExpHeap::create(heapSize, "SoundExtStageHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return s_pSoundExtStageHeap;
}

// 0x0010C510 (name is ours)
sead::ExpHeap* CreateVillageSeasonHeap(sead::Heap* parent)
{
    const u32 size = 0x1D800;
    s_pVillageSeasonHeap =
        sead::ExpHeap::create(size, "VillageSeasonHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return s_pVillageSeasonHeap;
}

// 0x0010C584 (name is ours)
sead::ExpHeap* CreateExhibitionParkHeap(sead::Heap* parent)
{
    const u32 size = 0x180000;
    s_pExhibitionParkHeap =
        sead::ExpHeap::create(size, "ExhibitionParkHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return s_pExhibitionParkHeap;
}

// 0x001007C0 (name is ours)
void DestroyDLLHeap()
{
    if (s_pDLLHeap != NULL) {
        s_pDLLHeap->destroy();
    }
    s_pDLLHeap = NULL;
}

// 0x001008E8 (name is ours)
void DestroyNetHeap()
{
    s_pNetHeap->destroy();
    s_pNetHeap = NULL;
}

// 0x00100900 (name is ours)
void DestroyUgcHeap()
{
    s_pUgcHeap->destroy();
    s_pUgcHeap = NULL;
}

// 0x00100918 (name is ours)
void DestroyFontHeap()
{
    s_pFontHeap->destroy();
    s_pFontHeap = NULL;
}

// 0x00100930 (name is ours)
void DestroySaveHeap()
{
    s_pSaveHeap->destroy();
    s_pSaveHeap = NULL;
}

// 0x00100948 (name is ours)
void DestroyWorkHeap()
{
    s_pWorkHeap->destroy();
    s_pWorkHeap = NULL;
}

// 0x00100960 (name is ours)
void DestroyFaderHeap()
{
    s_pFaderHeap->destroy();
    s_pFaderHeap = NULL;
}

// 0x00100978 (name is ours)
void DestroyFieldHeap()
{
    s_pFieldHeap->destroy();
    s_pFieldHeap = NULL;
}

// 0x00100998 (name is ours)
void DestroyPhotoHeap()
{
    s_pPhotoHeap->destroy();
    s_pPhotoHeap = NULL;
}

// 0x001009B0 (name is ours)
void DestroySoundHeap()
{
    s_pSoundHeap->destroy();
    s_pSoundHeap = NULL;
}

// 0x001009C8 (name is ours)
void DestroyScriptHeap()
{
    script::Mgr::DestroyHeaps();
    s_pScriptHeap->destroy();
    s_pScriptHeap = NULL;
}

// 0x001009E4 (name is ours)
void DestroyWeatherHeap()
{
    s_pWeatherHeap->destroy();
    s_pWeatherHeap = NULL;
}

// 0x001009FC (name is ours)
void DestroyRealEstateHeap()
{
    s_pRealEstateHeap->destroy();
    s_pRealEstateHeap = NULL;
}

// 0x00100A14 (name is ours)
void DestroyModelEffectUnitHeap()
{
    s_pModelEffectUnitHeap->destroy();
    s_pModelEffectUnitHeap = NULL;
}

// 0x00100A2C (name is ours)
void DestroySeadParticleHeap()
{
    s_pSeadParticleHeap->destroy();
    s_pSeadParticleHeap = NULL;
}

// 0x00100A44 (name is ours)
void DestroyHumanAnimBankHeap()
{
    s_pHumanAnimBankHeap->destroy();
    s_pHumanAnimBankHeap = NULL;
}

// 0x00100A5C (name is ours)
void DestroyModelEffectResHeap()
{
    s_pModelEffectResHeap->destroy();
    s_pModelEffectResHeap = NULL;
}

// 0x00100A74 (name is ours)
void DestroyParticleHandleHeap()
{
    s_pParticleHandleHeap->destroy();
    s_pParticleHandleHeap = NULL;
}

// 0x0010C320 (name is ours)
void DestroyBgHeap()
{
    s_pBgHeap->destroy();
    s_pBgHeap = NULL;
}

// 0x0010C3CC (name is ours)
void DestroyStrcHeap()
{
    s_pStrcHeap->destroy();
    s_pStrcHeap = NULL;
}

// 0x0010C3EC (name is ours)
void DestroyVrBoxHeap()
{
    s_pVrBoxHeap->destroy();
    s_pVrBoxHeap = NULL;
}

// 0x0010C49C (name is ours)
void DestroyIslandFieldHeap()
{
    s_pIslandFieldHeap->destroy();
    s_pIslandFieldHeap = NULL;
}

// 0x0010C564 (name is ours)
void DestroyMyDesignWorkHeap()
{
    s_pMyDesignWorkHeap->destroy();
    s_pMyDesignWorkHeap = NULL;
}

// 0x0010C5D8 (name is ours)
void DestroySoundExtStageHeap()
{
    s_pSoundExtStageHeap->destroy();
    s_pSoundExtStageHeap = NULL;
}

// 0x0010C5F8 (name is ours)
void DestroyVillageSeasonHeap()
{
    s_pVillageSeasonHeap->destroy();
    s_pVillageSeasonHeap = NULL;
}

// 0x0010C610 (name is ours)
void DestroyExhibitionParkHeap()
{
    if (s_pExhibitionParkHeap != NULL) {
        s_pExhibitionParkHeap->destroy();
    }
    s_pExhibitionParkHeap = NULL;
}
} // namespace HeapInit

// 0x0010C40C | libgarden [tier A]
sead::ExpHeap* ScStage::CreateIslandFieldHeap(sead::Heap* parent)
{
    const u32 size = 0x100000;
    HeapInit::s_pIslandFieldHeap =
        sead::ExpHeap::create(size, "IslandFieldHeap", parent, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return HeapInit::s_pIslandFieldHeap;
}

#pragma arm
