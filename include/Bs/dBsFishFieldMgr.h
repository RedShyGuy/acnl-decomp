#pragma once

#include "decomp.h"
#include "Audio/dAudioObj1.h"
#include "Bank/dBank.h"
#include "g3d/dMaterialAnim.h"
#include "g3d/dResourceLoader.h"
#include "g3d/dSkeletalAnim.h"
#include "g3d/dSkeletalModel.h"
#include "Item/item_FishId.h"
#include "math/dAngle16.h"
#include "netgame/netgame_Api.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBase.h"
#include "Other/dSeadParticleHandle.h"
#include "ssys/ma/dHeapAllocator.h"

namespace nn {
namespace fnd {
struct DateTimeParameters;
} // namespace fnd
} // namespace nn

class AcFsFdShadow;
class SvFgName;

// The fish of the field and the sea creatures of diving (class, CreateFish, s_pInstance, NetFishState, ListFishEntry,
// IsMyFish, TakeOwnershipOfNetState and GetNetState after libgarden, the other names are ours).
// - Fish: at most 8 actors (river and sea fish counted against limits), spawned every m_SpawnInterval frames from the
//   spawn tables of the date. In a network game each fish has a net state (6 bytes, shared as netgame state 'T'..'[')
//   with an owner: a player or the stage (the host of the stage spawns the fish, the others create them from the states).
// - Sea creatures (water items): their shadows in the sea while diving (7, on the diving tour 15), a model of the model
//   effect cg_sdw_sea each. They appear near the diving player, swim or dash (FishParam) and stay a time once the player
//   came near.
// - A jellyfish (Fish/fsh_kurage.bcres) appears from time to time near the diving player and swims towards them.
// RTTI 14BsFishFieldMgr @ 0x008CBB74
// vtable 0x008EFBCC (vptr 0x008EFBD4), offset_to_top 0, 16 entries
class BsFishFieldMgr : public ::Base
{
public:
    // the most fish
    static const u32 MAX_ENTRY = 8;
    // the most water items
    static const u32 WATER_ITEM_MAX = 15;

    // the owner of a net state that is the stage (else a netgame::PlayerNo)
    static const u32 OWNER_STAGE = 4;

    // the state of a fish in a network game (libgarden: the fields id, state, posX, posZ and owner)
#pragma pack(push, 1)
    struct NetFishState
    {
        // (the six bytes cleared, then Reset)
        DECOMP_EMIT_COPY NetFishState() // 0x001AF368
        {
            u8* bytes = reinterpret_cast<u8*>(this);
            bytes[0] = 0;
            bytes[1] = 0;
            bytes[2] = 0;
            bytes[3] = 0;
            bytes[4] = 0;
            bytes[5] = 0;
            Reset();
        }
        // no fish, owned by the stage
        DECOMP_EMIT_COPY DECOMP_NOINLINE void Reset() // 0x001AF338
        {
            id = item::FISH_ID_INVALID;
            owner = OWNER_STAGE;
        }

        u64 id : 7;       // item::FishID (FISH_ID_INVALID: none)
        u64 state : 4;    // AcFsFdShadow::StateId (GetInitialState when the fish is created)
        u64 posX : 10;    // the position / 4
        u64 posZ : 10;
        u64 owner : 3;    // netgame::PlayerNo or OWNER_STAGE
        u64 serial : 8;   // ListFishEntry::m_Serial
        u64 direction : 4;
        u64 isPending : 1; // the change of the owner is not confirmed yet
        u64 _unk47 : 1;
    };
#pragma pack(pop)

    // an entry of the list of the fish (a heap for its actor; libgarden swaps the two last fields)
    struct ListFishEntry
    {
        DECOMP_NOINLINE ListFishEntry() : actor(NULL), next(NULL) {} // 0x00255A84
        DECOMP_NOINLINE ~ListFishEntry() = default; // 0x00255AA4

        AcFsFdShadow* actor;            // 0x00
        ListFishEntry* next;            // 0x04
        ssys::ma::HeapAllocator alloc;  // 0x08
        s32 serial;                     // 0x10 of the fish (the actor and its net state)
        u8 index;                       // 0x14 of the entry (of the net state)
    };

    // a sea creature (its shadow in the sea while diving)
    struct WaterItem
    {
        enum State : u8
        {
            STATE_NONE = 0,
            STATE_APPEAR = 1,
            STATE_ACTIVE = 2,
            STATE_VANISH = 3,
        };

        DECOMP_NOINLINE WaterItem(); // 0x00255CC4
        DECOMP_NOINLINE ~WaterItem() = default; // 0x00317F9C

        ssys::ma::HeapAllocator alloc;       // 0x00 "mWaterItem.mAlloc"
        g3d::SkeletalModel model;            // 0x08 cg_sdw_sea
        g3d::MaterialAnim anim;              // 0x14
        nn::math::VEC3 pos;                  // 0x34
        nn::math::VEC3 velocity;             // 0x40
        s32 timer;                           // 0x4C frames left (-1: the player has not come near yet)
        f32 speed;                           // 0x50
        SeadParticleHandle attentionEffect;  // 0x54 the bubbles (PARTICLE_CG_ITM_SEAATTENTION_*)
        SeadParticleHandle swimEffect;       // 0x6C PARTICLE_CG_PLY_SWIMLIMIT
        u8 fishId;                           // 0x84 item::FishID
        u8 moveFrames;                       // 0x85 frames of the current movement
        u8 state;                            // 0x86 State
        u8 unitX;                            // 0x87
        u8 unitZ;                            // 0x88
        u8 moveType;                         // 0x89 FishParam::moveType
        u8 alpha;                            // 0x8A
        AudioObj1 audio;                     // 0x8C
        u8 isVisible;                        // 0xEC
    };

    // the packet of a change of the owner of a fish (netgame::PACKET_FISH_OWNERSHIP)
    struct OwnershipPacket
    {
        enum Type : u8
        {
            TYPE_REQUEST = 1,         // to all: the player wants the fish
            TYPE_REQUEST_CONFIRM = 2, // to the player
            TYPE_RELEASE = 3,         // to all: the fish goes back to the stage
            TYPE_RELEASE_HOST = 4,    // to the host
            // (the host, when all players have the release: netgame::packet::RequestFishReleaseFinish)
            TYPE_FINISH_RELEASE = 5,  // to all: the stage control gives the fish back to the stage
            TYPE_RELEASE_FINISHED = 6, // to the host: done by the stage control
            TYPE_NOT_STAGE_CONTROL = 7, // to the host: in a stage of the fish, but not the stage control
            TYPE_NOT_IN_STAGE = 8,    // to the host: not in a stage with fish
        };

        DECOMP_NOINLINE OwnershipPacket();

        u8 index;      // 0x0 of the fish
        u8 type : 4;   // 0x1 Type
        u8 player : 2; // netgame::PlayerNo
        u8 _unk1_6 : 2;
    };

    enum JellyfishState : u8
    {
        JELLYFISH_STATE_NONE = 0,
        JELLYFISH_STATE_APPEAR = 1,
        JELLYFISH_STATE_SWIM = 2,
        JELLYFISH_STATE_VANISH = 3,
    };

    enum InitState : u8
    {
        INIT_STATE_HEAPS = 0,
        INIT_STATE_LOAD = 1,
        INIT_STATE_SPAWN = 2,
        INIT_STATE_DONE = 3,
    };

    typedef Bank<11776u, 1u, false, BankVramConfig<0u, 0u, 0u, 0u, false> > NormalShadowBank;
    typedef Bank<15872u, 1u, false, BankVramConfig<0u, 0u, 0u, 0u, false> > FilletShadowBank;
    typedef Bank<18944u, 1u, false, BankVramConfig<0u, 0u, 0u, 0u, false> > JellyfishBank;

    BsFishFieldMgr(); // 0x00255F34
    virtual ~BsFishFieldMgr(); // slot 0x00 (deleting: slot 0x04)
    oml::framework::Result Initialize() override; // 0x00255458 slot 0x0C
    oml::framework::Result Finalize() override; // 0x00255AB8 slot 0x18
    oml::framework::Result Calc() override; // 0x00255A5C slot 0x24
    oml::framework::Result Draw() override; // 0x002553DC slot 0x30

    // the net state of fish index as netgame shares it
    void GetSharedNetState(NetFishState* state, u32 index); // 0x00251EB0
    g3d::ResourceLoader* GetShadowResource(u32 index); // 0x00251ED8
    // (constants of the fish actors, meanings unknown)
    static f32 Func251EE8(); // 0x00251EE8
    static f32 Func252E1C(); // 0x00252E1C
    static f32 Func255A50(); // 0x00255A50
    static f32 Func255A78(); // 0x00255A78
    static s32 Func255F18(); // 0x00255F18
    // the position and the item of an active water item; false: it is not active
    bool GetActiveWaterItem(u32 index, nn::math::VEC3* position, SvFgName* item); // 0x00251EF4
    // the four points 32 around the position are in deep water
    DECOMP_NOINLINE bool IsDiveArea(const nn::math::VEC3* position); // 0x00251F58
    // the fish is the player's (or the stage's on the stage control) in a network game
    DECOMP_NOINLINE bool IsMyFish(u32 index) const; // 0x002521E0 | libgarden
    // the water item ends (caught when its timer runs: the catch effect and sound); checkJellyfish: a jellyfish near the
    // player vanishes
    DECOMP_NOINLINE void EndWaterItem(u32 index, bool checkJellyfish); // 0x00252260
    // the two shadow files and the jellyfish file loaded and set up; false: not yet
    DECOMP_NOINLINE bool LoadResources(); // 0x0025238C
    DECOMP_NOINLINE void TakeOwnershipOfNetState(u32 index); // 0x002524D0 | libgarden
    // a pending release confirmed: the stage owns the fish
    DECOMP_NOINLINE void FinishRelease(u32 index, u8 value); // 0x00252560
    bool IsJellyfishNear(const nn::math::VEC3* position, f32 radius); // 0x002525F0
    // the entry of the fish back into the free list
    void RemoveFish(AcFsFdShadow* fish); // 0x0025263C
    // the net states of the fish the player does not own from netgame
    DECOMP_NOINLINE void SyncNetStates(); // 0x002526B8
    // the fish for player (the host confirms it to the others)
    DECOMP_NOINLINE void RequestOwnership(netgame::PlayerNo player, u32 index); // 0x002527E8
    // the fish back to the stage
    DECOMP_NOINLINE void ReleaseNetState(u32 index); // 0x002528F4
    // the fish may spawn (in the dream town: only fish the player has caught or that are among the three listed)
    DECOMP_NOINLINE bool CanSpawn(u8 id); // 0x00252A08
    // a fish of the spawn table at a place for it (always true)
    DECOMP_NOINLINE bool SpawnFish(); // 0x00252C58
    void HideJellyfish(); // 0x00252E0C
    // the fish is not the player's (isStageFish: owned by the stage while the player is not the stage control)
    bool IsOthersFish(u32 index, bool* isStageFish); // 0x00252E28
    DECOMP_NOINLINE void SpawnJellyfish(); // 0x00252EB8
    // func on all fish (true: on one of them)
    bool ForEachFish(bool (*func)(AcFsFdShadow* fish, void* arg), void* arg); // 0x00253420
    DECOMP_NOINLINE void UpdateDive(); // 0x00253460
    DECOMP_NOINLINE void UpdateJellyfish(); // 0x00253650
    DECOMP_NOINLINE void UpdateWaterItems(); // 0x00253840
    DECOMP_NOINLINE void MoveWaterItem(u32 index); // 0x00253BA0
    DECOMP_NOINLINE void UpdateFish(); // 0x00253FC0
    static u8 GetWaterItemNum(); // 0x00254180
    // the unit (blockX, blockZ, unitX, unitZ) is in deep water
    static bool IsDiveUnit(const s32* units, u8 id, u8 category); // 0x0025419C
    DECOMP_NOINLINE void UpdateWaterItemSound(u32 index); // 0x002541F8
    DECOMP_NOINLINE void ResetJellyfishTimer(); // 0x002543CC
    bool IsAnyFishAtFloat(); // 0x002544C0
    DECOMP_NOINLINE bool CreateFish(item::FishID id, const nn::math::VEC3& position, const math::Angle16Vec3& rotation); // 0x0025450C | libgarden
    DECOMP_NOINLINE void SetupJellyfish(); // 0x00254808
    DECOMP_NOINLINE void CreateFishFromNetStates(); // 0x00254994
    // the sea creature id as water item index at a unit in deep water
    DECOMP_NOINLINE void StartWaterItem(u8 id, u32 index); // 0x00254C04
    bool GetWaterItemUnit(s32* unitX, s32* unitZ, u32 index); // 0x00254F70
    // the fish (isFish, else the sea creature) appears at one of three hours of the date (needsRain: only in rain or snow)
    static bool CanAppear(u8 id, bool isFish, bool isRiver, bool needsRain, const nn::fnd::DateTimeParameters* date); // 0x00254FAC
    // one of the seven most frequent fish of the rest of the day (not except)
    static SvFgName PickFishOfToday(const SvFgName& except); // 0x00255094
    // the fish spawns in one of the hours until 6:00
    DECOMP_NOINLINE static bool IsFishOfToday(u8 id); // 0x00255D38
    static bool IsFishOfToday(const SvFgName& item); // 0x00255ED8
    AcFsFdShadow* GetFish(u32 index); // 0x00255F08
    NetFishState* GetNetState(u32 index); // 0x00255F24 | libgarden
    // the net state of index shared with netgame (only the first MAX_ENTRY)
    void ShareNetState(s32 index); // 0x00719214

    // a shadow file of the fish and its size
    struct ShadowFile
    {
        const char* path;
        u32 size;
    };

    static BsFishFieldMgr* s_pInstance;
    // Fish/sdw_fish.bcres, Fish/sdw_fishH.bcres
    static const ShadowFile s_ShadowFiles[2];

    u8 m_Unknown13;                              // 0x0013 (0 in the constructor)
    ssys::ma::HeapAllocator m_Alloc;             // 0x0014 "BsFishFieldMgr" (libgarden name)
    ListFishEntry* m_pNewest;                    // 0x001C the fish (libgarden)
    ListFishEntry* m_pFree;                      // 0x0020 (libgarden)
    ListFishEntry m_ListFish[MAX_ENTRY];         // 0x0024 (libgarden)
    NetFishState m_NetStates[MAX_ENTRY];         // 0x00E4
    u8 m_IsStageFish[MAX_ENTRY];                 // 0x0114 owned by the stage while the player is not the stage control
    s32 m_SpawnInterval;                         // 0x011C
    s32 m_SpawnTimer;                            // 0x0120
    u8 m_Serial;                                 // 0x0124 the last serial
    g3d::ResourceLoader m_ShadowResources[2];    // 0x0128 Fish/sdw_fish.bcres, Fish/sdw_fishH.bcres
    NormalShadowBank m_NormalShadowBank;         // 0x0338 "SdwNormalResource"
    FilletShadowBank m_FilletShadowBank;         // 0x034C "SdwFilletResource"
    s32 m_RiverFishNum;                          // 0x0360
    s32 m_SeaFishNum;                            // 0x0364
    s32 m_RiverFishLimit;                        // 0x0368
    s32 m_SeaFishLimit;                          // 0x036C
    u8 m_InitState;                              // 0x0370 InitState
    u8 m_InitIndex;                              // 0x0371
    WaterItem m_WaterItems[WATER_ITEM_MAX];      // 0x0374
    s32 m_DiveSpawnTimer;                        // 0x1184
    u16 m_Unknown1188;                           // 0x1188
    u8 m_WaterItemNum;                           // 0x118A
    ssys::ma::HeapAllocator m_JellyfishAlloc;    // 0x118C "mJellyfish.mAlloc"
    g3d::SkeletalModel m_JellyfishModel;         // 0x1194
    g3d::SkeletalAnim m_JellyfishAnim;           // 0x11A0 "swim"
    nn::math::VEC3 m_JellyfishPos;               // 0x11B8
    nn::math::VEC3 m_JellyfishVelocity;          // 0x11C4
    u8 m_Unknown11D0;                            // 0x11D0
    u8 m_JellyfishState;                         // 0x11D1 JellyfishState
    u8 m_JellyfishAlpha;                         // 0x11D2
    s32 m_JellyfishTimer;                        // 0x11D4 frames until the next jellyfish
    g3d::ResourceLoader m_JellyfishResource;     // 0x11D8 Fish/fsh_kurage.bcres
    JellyfishBank m_JellyfishBank;               // 0x12E0 "JellyfishResource"
    u8 m_Unknown12F4;                            // 0x12F4
    u8 m_Unknown12F5;                            // 0x12F5 cleared while the own player is not swimming
    u8 m_RiverListSeason;                        // 0x12F6 Func61640C of m_RiverList (CanSpawn in the dream town)
    u8 m_SeaListSeason;                          // 0x12F7
    u8 m_DiveListSeason;                         // 0x12F8
    u8 m_RiverList[3];                           // 0x12F9 Func6171B4
    u8 m_SeaList[3];                             // 0x12FC
    u8 m_DiveList[3];                            // 0x12FF
};
ASSERT_SIZE(BsFishFieldMgr::NetFishState, 0x6);
ASSERT_SIZE(BsFishFieldMgr::OwnershipPacket, 0x2);
ASSERT_SIZE(BsFishFieldMgr::ListFishEntry, 0x18);
ASSERT_SIZE(BsFishFieldMgr::WaterItem, 0xF0);
ASSERT_OFFSET(BsFishFieldMgr, m_Unknown13, 0x13);
ASSERT_OFFSET(BsFishFieldMgr, m_NetStates, 0xE4);
ASSERT_OFFSET(BsFishFieldMgr, m_ShadowResources, 0x128);
ASSERT_OFFSET(BsFishFieldMgr, m_NormalShadowBank, 0x338);
ASSERT_OFFSET(BsFishFieldMgr, m_WaterItems, 0x374);
ASSERT_OFFSET(BsFishFieldMgr, m_JellyfishAlloc, 0x118C);
ASSERT_OFFSET(BsFishFieldMgr, m_JellyfishResource, 0x11D8);
ASSERT_OFFSET(BsFishFieldMgr, m_JellyfishBank, 0x12E0);
ASSERT_OFFSET(BsFishFieldMgr, m_DiveList, 0x12FF);
ASSERT_SIZE(BsFishFieldMgr, 0x1304);
