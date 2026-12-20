#pragma once

#include "decomp.h"
#include "Bank/dBank.h"
#include "g3d/dResourceLoader.h"
#include "Item/item_InsectId.h"
#include "math/dAngle16.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBase.h"
#include "sead/seadCheckedArray.h"
#include "ssys/ma/dHeapAllocator.h"

namespace nn {
namespace fnd {
struct DateTimeParameters;
} // namespace fnd
} // namespace nn

class Actor;
class AcInsectFieldBase;
class SvFgName;

// The insects of the field (class, CreateInsect, s_pInstance, NetInsectState, ListInsectEntry, InsectResource, m_Alloc,
// m_pNewest, m_pFree, m_pRes1/2, m_Resources/2, m_DefaultPosition, m_ListInsects/2, m_NetInsectStates and GetNetState
// after libgarden, the other names are ours).
// - At most 12 insects (a heap each) spawn every m_SpawnInterval frames from the spawn table of the date (and the
//   weather); their models are kept in 12 resources, reused by the least recently requested one.
// - Two permanent entries with their own resources: the bees of a shaken tree (CreateBees) and the ants.
// - Ants: a thrown candy, lollipop, spoiled fruit or spoiled turnip (fgobj::ObjectThrow) starts a search for food near
//   the player (s_AntState); flies come to the spoiled turnips and to trash, and to a Rafflesia (m_DefaultPosition).
// - In a network game each insect has a net state (6 bytes, shared as netgame state 'H'..'S'); the stage control spawns
//   the insects, the others create them from the states.
// - In the dream town only insects the player has caught (or three of the season) spawn.
// RTTI 16BsInsectFieldMgr @ 0x008CC1C8
// vtable 0x008F23B0 (vptr 0x008F23B8), offset_to_top 0, 16 entries
class BsInsectFieldMgr : public ::Base
{
public:
    // the most insects (libgarden)
    static const u32 MAX_ENTRY = 12;
    // the permanent entries (the bees and the ants)
    static const u32 PERMANENT_ENTRY_NUM = 2;

    // the owner of a net state that is the stage (else a netgame::PlayerNo)
    static const u32 OWNER_STAGE = 4;

    // the ants (s_AntState)
    enum AntState : u8
    {
        ANT_STATE_NONE = 0,    // no food thrown
        ANT_STATE_SEARCH = 1,  // food near the player is searched for
        ANT_STATE_FOUND = 2,   // food at s_AntUnit
        ANT_STATE_CREATED = 3, // the ants are there
    };

    // the weather check of CanAppear
    enum AppearMode
    {
        APPEAR_MODE_ANY = 0,     // in any weather
        APPEAR_MODE_DRY = 1,     // not in rain or snow
        APPEAR_MODE_SNOW = 2,    // only in snow
    };

    enum InitState : u8
    {
        INIT_STATE_HEAPS = 0,
        INIT_STATE_SPAWN = 1,
        INIT_STATE_DONE = 2,
    };

    // the state of an insect in a network game (libgarden: the fields id, state, posX, posZ and owner)
#pragma pack(push, 1)
    struct NetInsectState
    {
        // (the six bytes cleared; unlike NetFishState without Reset)
        DECOMP_EMIT_COPY NetInsectState() // 0x00206FB4
        {
            u8* bytes = reinterpret_cast<u8*>(this);
            bytes[0] = 0;
            bytes[1] = 0;
            bytes[2] = 0;
            bytes[3] = 0;
            bytes[4] = 0;
            bytes[5] = 0;
        }
        // no insect, owned by the stage
        DECOMP_EMIT_COPY DECOMP_NOINLINE void Reset() // 0x00206F84
        {
            id = item::INSECT_ID_INVALID;
            owner = OWNER_STAGE;
        }

        u64 id : 7;       // item::InsectID (INSECT_ID_INVALID: none)
        u64 state : 4;    // AcInsectFieldBase::GetNetStateValue of the insect
        u64 posX : 10;    // the position / 4
        u64 posZ : 10;
        u64 owner : 3;    // netgame::PlayerNo or OWNER_STAGE
        u64 serial : 8;   // ListInsectEntry::serial
        u64 _unk42 : 2;
        u64 isShown : 1;  // a player shows the insect (BsShowMgr; cleared by CreateInsect)
        u64 _unk45 : 3;
    };
#pragma pack(pop)

    // an entry of the list of the insects (a heap for its actor)
    struct ListInsectEntry
    {
        DECOMP_NOINLINE ListInsectEntry() : actor(NULL), next(NULL), serial(0), index(-1) {} // 0x002AAB4C
        DECOMP_NOINLINE ~ListInsectEntry() = default; // 0x002AAB78

        AcInsectFieldBase* actor;       // 0x00
        ListInsectEntry* next;          // 0x04
        ssys::ma::HeapAllocator alloc;  // 0x08 "ListInsect.mAlloc" / "ListInsect.mAlloc[Parmanent]"
        u8 serial;                      // 0x10 of the insect (the actor and its net state)
        s32 index;                      // 0x14 of the entry (of the net state)
    };

    typedef Bank<35840u, 1u, false, BankVramConfig<0u, 0u, 0u, 0u, false> > ResourceBank;
    typedef Bank<35840u, 1u, false, BankVramConfig<8704u, 6u, 1536u, 6u, false> > ResourceVramBank;

    // the model file of an insect (in a list of the least recently requested ones)
    struct InsectResource
    {
        // (0x002AB130 is the entry for the arrays: it passes INSECT_ID_INVALID)
        DECOMP_NOINLINE InsectResource(u8 id = item::INSECT_ID_INVALID) // 0x002AB134
            : id(id), isLoaded(true), refCount(0), next(NULL), prev(NULL)
        {
        }
        DECOMP_NOINLINE ~InsectResource() = default; // 0x002AB1BC

        u8 id;                       // 0x000 item::InsectID
        ResourceBank bank;           // 0x004 "InsectResource" / "InsectResourceParmanent"
        ResourceVramBank vramBank;   // 0x018 (m_IsVram)
        g3d::ResourceLoader loader;  // 0x02C
        u8 isLoaded;                 // 0x134 the file was set up (cleared when the resource is reused)
        s32 refCount;                // 0x138 the insects that use it
        InsectResource* next;        // 0x13C (towards the least recently requested)
        InsectResource* prev;        // 0x140
    };

    // the parameters of an insect (80 bytes, the table of the insect actors)
    struct InsectParam
    {
        u32 unk00;            // 0x00
        u32 fieldParamIndex;  // 0x04 the entry of BsShowMgr::GetInsectFieldParam that the field actor uses
        const char* name;     // 0x08 (romanized Japanese, "Monsirocho")
        const char* nameJp;   // 0x0C (Japanese)
        const char* path;   // 0x10 the model file ("Insect/ins_<name>.bcres")
        const char* path2;  // 0x14 a second model file ("Insect/m_ins_<name>.bcres"; AcObjectShow::Calc)
        const char* path3;  // 0x18 a third model file (only the Dung Beetle: its ball "Insect/m_ins_ball.bcres")
        u32 unk1C;          // 0x1C
        u32 unk20;          // 0x20
        u32 unk24;          // 0x24 (only the Dung Beetle)
        f32 shadowSize;     // 0x28 (AcObjectBase::m_ShadowSize)
        f32 viewRadius;     // 0x2C of the view sphere of a new insect (AcObjectBase::FindInsectUnit, IsUnitInView)
        s32 fearRadius;     // 0x30 the radius of InsectFear (AcInsectCommon::m_Radius)
        s32 calmLevel;      // 0x34 InsectFear::m_CalmLevel
        s32 scaredLevel;    // 0x38 InsectFear::m_ScaredLevel
        u16 size;           // 0x3C the mean size of the insect (SvFgName unique value; MakeRandomInsectSize)
        f32 sizeDeviation;  // 0x40 the deviation of the sizes (MakeRandomInsectSize, GetInsectSizeScale)
        u32 contestPoints;  // 0x44 the points of the insect in the Bug-Off (0..100; the ranks of ChooseContestInsect)
        u8 unk48;           // 0x48
        u8 unk49;           // 0x49
        u8 bookSeason;      // 0x4A the season text of the encyclopedia (GetInsectBookTexts)
        u8 bookTime;        // 0x4B the time text of the encyclopedia (GetInsectBookTexts)
        u8 isContestInsect; // 0x4C the Bug-Off can choose it (ChooseContestInsect)
        u8 isPermanent;     // 0x4D in a permanent entry (the bees, the ants)
    };

    // an entry of a spawn table of the insects: the cumulative rate of s_SpawnRateTotal (the last entry has the total)
    struct SpawnEntry
    {
        u8 id;      // 0x0 item::InsectID
        u16 rate;   // 0x2
    };

    BsInsectFieldMgr(); // 0x002ADD48
    virtual ~BsInsectFieldMgr(); // slot 0x00 (deleting: slot 0x04)
    oml::framework::Result Initialize() override; // 0x002ACE68 slot 0x0C
    oml::framework::Result Finalize() override; // 0x002AD290 slot 0x18
    oml::framework::Result Calc() override; // 0x002AD144 slot 0x24
    oml::framework::Result Draw() override; // 0x002ACE60 slot 0x30

    // the ants at the food at position (false: no place for them)
    DECOMP_NOINLINE bool CreateAnts(const nn::math::VEC3* position); // 0x002AAB8C
    // a fly at position (false: four flies already or one at the unit; true even when it did not spawn)
    DECOMP_NOINLINE bool CreateFly(const nn::math::VEC3* position); // 0x002AAC8C
    // the resource of the insect is (re)used for its model file and loaded; false: not loaded yet
    DECOMP_NOINLINE bool RequestResource(u8 id, const char* path); // 0x002AAD4C
    // the loader of the model of the insect (it is used once more)
    void GetResource(g3d::ResourceLoader** loader, u8 id); // 0x002AAEF8
    // the bees of a shaken tree at position (false: they are already there or have no place)
    static bool CreateBees(const nn::math::VEC3* position); // 0x002AAF80
    // a random check with the chance of the flea in the spawn table of today (the villagers' fleas)
    static bool RollFlea(); // 0x002AB0A8
    // the permanent entry of the bees or the ants
    ListInsectEntry* GetPermanentEntry(u8 id); // 0x002AB114
    DECOMP_NOINLINE void UpdateAnts(); // 0x002AB2B4
    // the item is food for ants / for flies (not buried)
    // (the tests of AcObjectBase::FindFoodUnits; the units and the id are not read)
    static bool IsAntFood(const SvFgName* item, const s32* units, u8 id); // 0x002AB52C
    static bool IsFlyFood(const SvFgName* item, const s32* units, u8 id); // 0x002AB56C
    // the insect may spawn (in the dream town: only insects the player has caught or that are among the three listed)
    DECOMP_NOINLINE bool CanSpawn(u8 id); // 0x002AB5A0
    // the ants start to search for food (a thrown food item; fgobj::ObjectThrow)
    DECOMP_EMIT_COPY static void RequestAnts() // 0x002AB738
    {
        if (s_AntState == ANT_STATE_NONE) {
            s_AntState = ANT_STATE_SEARCH;
        }
    }
    // the Rafflesia is searched for again (thrown trash; fgobj::ObjectThrow)
    DECOMP_EMIT_COPY static void RequestRafflesiaSearch() // 0x002AB754
    {
        s_IsRafflesiaSearchRequested = true;
    }
    // the entry of the insect back into the free list
    void RemoveInsect(AcInsectFieldBase* insect); // 0x002AB768
    // a serial that no insect has
    DECOMP_NOINLINE u8 MakeSerial(); // 0x002AB80C
    // the model file of the resource loaded and set up; false: not yet
    DECOMP_NOINLINE bool LoadResource(InsectResource* resource, const char* path); // 0x002AB894
    DECOMP_NOINLINE void UpdateSpawn(); // 0x002AB988
    // an insect (INSECT_ID_INVALID: one of the spawn table) at a place for it (position: near it); false only for an
    // invalid id
    DECOMP_NOINLINE bool SpawnInsect(u8 id, const nn::math::VEC3* position); // 0x002ABA2C
    // the insect may spawn in the current weather
    DECOMP_NOINLINE bool IsAllowedInWeather(u8 id); // 0x002ABE38
    // the snowball is free for a dung beetle again
    void ReleaseSnowball(u32 index); // 0x002AC010
    static const char* GetBeeGroupPath(); // 0x002AC02C
    // a snowball without a dung beetle at its unit (taken; false: none)
    bool FindSnowballForDungBeetle(nn::math::VEC3* position); // 0x002AC038
    // func on all insects (true: on one of them)
    bool ForEachInsect(bool (*func)(AcInsectFieldBase* insect, void* arg), void* arg); // 0x002AC134
    // the position of the Rafflesia (searched again on request)
    DECOMP_NOINLINE void UpdateRafflesia(); // 0x002AC174
    // the insect of the net state created
    DECOMP_NOINLINE void CreateInsectFromNetState(u32 index); // 0x002AC210
    // an insect of the spawn table of today (at Festivale: sometimes a feather)
    DECOMP_NOINLINE u8 PickInsect(); // 0x002AC3C8
    ListInsectEntry* FindEntryBySerial(u8 serial); // 0x002AC52C
    // (constants of the insect actors, meanings unknown)
    static f32 Func2AC59C(); // 0x002AC59C
    static s32 Func2ACB9C(); // 0x002ACB9C
    // the insects go away at events (and the mosquitos, tarantulas and scorpions while 0x951153 / 0x951155 are set)
    DECOMP_NOINLINE void UpdateEventStops(); // 0x002AC5A8
    // the net states of the stage control from netgame
    DECOMP_NOINLINE void SyncNetStates(); // 0x002AC738
    // the timer of the actor runs (true: it ran out)
    bool UpdateActorTimer(Actor* actor); // 0x002AC868
    // the snowball of the last dung beetle (-1: none; it is cleared)
    s8 TakeDungBeetleSnowball(); // 0x002AC908
    DECOMP_NOINLINE void CreateInsect(item::InsectID id, const nn::math::VEC3& position,
                                      const math::Angle16Vec3& rotation); // 0x002AC924 | libgarden
    // (the test of the initiative Beekeeper: Func114D08; townSlot is not used)
    static bool Func2ACB48(const nn::fnd::DateTimeParameters* date, u8 townSlot); // 0x002ACB48
    // the permanent entry of the actor is free (the ants search for food again)
    void ClearPermanentEntry(Actor* actor); // 0x002ACB50
    DECOMP_NOINLINE void UpdateFlee(); // 0x002ACBA8
    void UnregisterTimedActor(Actor* actor); // 0x002ACC84
    void ResetActorTimers(); // 0x002ACCB0
    // the actor gets a timer (false: both are used)
    bool RegisterTimedActor(Actor* actor); // 0x002ACCC4
    // (the tests of the initiatives MoleCricket/TigerBeetle/OrchidMantis: the mole cricket / tiger beetle can appear, the
    // orchid mantis without rain and Func114C98; townSlot is not used)
    static bool CanMoleCricketAppear(const nn::fnd::DateTimeParameters* date, u8 townSlot); // 0x002ACD28
    static bool CanTigerBeetleAppear(const nn::fnd::DateTimeParameters* date, u8 townSlot); // 0x002ACE14
    static bool CanOrchidMantisAppear(const nn::fnd::DateTimeParameters* date, u8 townSlot); // 0x002ACE28
    // the insect appears at one of six hours of the date (mode: AppearMode)
    static bool CanAppear(u8 id, u32 mode, const nn::fnd::DateTimeParameters* date); // 0x002ACD38
    static bool IsRainy(); // 0x002AD104
    static bool IsSnowy(); // 0x002AD124
    // the insect spawns in one of the hours until 6:00
    DECOMP_NOINLINE static bool IsInsectOfToday(u8 id); // 0x002AD66C
    static bool IsInsectOfToday(const SvFgName& item); // 0x002AD7C8
    // the heaps of the entries and resources
    DECOMP_NOINLINE void CreateHeaps(); // 0x002AD7F8
    // (inline in libgarden)
    NetInsectState* GetNetState(u32 index) { return index < MAX_ENTRY ? &m_NetInsectStates[index] : NULL; }
    // (name is ours; inline in this class, called by BsShowMgr) the net state of the entry is shared with netgame (only
    // the first MAX_ENTRY)
    void ShareNetState(s32 index); // 0x0071D85C

    static BsInsectFieldMgr* s_pInstance;
    static u8 s_AntState;                       // AntState
    static bool s_IsRafflesiaSearchRequested;
    static bool s_HasRafflesia;
    static u8 s_Weather;                        // weather::Weather of the last spawn
    static s32 s_AntUnit[2];                    // the unit (x, z) of the food of the ants
    static f32 s_RafflesiaX;                    // the position of the Rafflesia
    static f32 s_RafflesiaZ;
    // the frames between two insects (index: on the island)
    static s32 s_SpawnIntervals[2];
    // the total of the rates of a spawn table (1000)
    static const u32 s_SpawnRateTotal;

    u8 m_IsVram;                                                  // 0x0013 the resources use the VRAM bank (0 in the constructor)
    ssys::ma::HeapAllocator m_Alloc;                              // 0x0014 "BsInsectFieldMgr"
    ListInsectEntry* m_pNewest;                                   // 0x001C the insects
    ListInsectEntry* m_pFree;                                     // 0x0020
    InsectResource* m_pRes1;                                      // 0x0024 the most recently requested resource
    InsectResource* m_pRes2;                                      // 0x0028 the least recently requested one
    sead::CheckedArray<InsectResource, MAX_ENTRY> m_Resources;    // 0x002C
    sead::CheckedArray<InsectResource, PERMANENT_ENTRY_NUM> m_Resources2; // 0x0F5C the bees, the ants
    s32 m_Unknown11E4;                                            // 0x11E4 (0 in the constructor)
    nn::math::VEC3 m_DefaultPosition;                             // 0x11E8 the Rafflesia (flies spawn there)
    u8 m_DreamListPeriod;                                         // 0x11F4 the InsectPeriod of m_DreamList
    s32 m_SpawnInterval;                                          // 0x11F8
    s32 m_SpawnTimer;                                             // 0x11FC
    u16 m_AntTimer;                                               // 0x1200
    u8 m_Serial;                                                  // 0x1202 the last serial
    u8 m_Unknown1203;                                             // 0x1203
    u8 m_Unknown1204;                                             // 0x1204
    u8 m_FleeTimer;                                               // 0x1205
    u8 m_NeedsNetStateRefresh;                                    // 0x1206
    u8 m_IsStoppedByEvent;                                        // 0x1207
    s8 m_DungBeetleSnowball;                                      // 0x1208 (-1: none)
    u8 m_IsSnowballUsed[2];                                       // 0x1209
    s32 m_ActorTimers[2];                                         // 0x120C
    sead::CheckedArray<Actor*, 2> m_pTimedActors;                 // 0x1214
    u8 m_InitState;                                               // 0x121C InitState
    u8 m_InitIndex;                                               // 0x121D
    u8 m_IsSpawnOnInit;                                           // 0x121E the stage control spawns the first insects
    u8 m_IsCreateOnInit;                                          // 0x121F the others create them from the net states
    ListInsectEntry m_ListInsects[MAX_ENTRY];                     // 0x1220
    ListInsectEntry m_ListInsects2[PERMANENT_ENTRY_NUM];          // 0x1340 the bees, the ants
    NetInsectState m_NetInsectStates[MAX_ENTRY];                  // 0x1370
    u8 m_DreamList[3];                                            // 0x13B8 GetFrequentInsects
};
ASSERT_SIZE(BsInsectFieldMgr::NetInsectState, 0x6);
ASSERT_SIZE(BsInsectFieldMgr::ListInsectEntry, 0x18);
ASSERT_SIZE(BsInsectFieldMgr::InsectResource, 0x144);
ASSERT_SIZE(BsInsectFieldMgr::InsectParam, 0x50);
ASSERT_OFFSET(BsInsectFieldMgr, m_IsVram, 0x13);
ASSERT_OFFSET(BsInsectFieldMgr, m_Resources, 0x2C);
ASSERT_OFFSET(BsInsectFieldMgr, m_Resources2, 0xF5C);
ASSERT_OFFSET(BsInsectFieldMgr, m_DefaultPosition, 0x11E8);
ASSERT_OFFSET(BsInsectFieldMgr, m_AntTimer, 0x1200);
ASSERT_OFFSET(BsInsectFieldMgr, m_DungBeetleSnowball, 0x1208);
ASSERT_OFFSET(BsInsectFieldMgr, m_pTimedActors, 0x1214);
ASSERT_OFFSET(BsInsectFieldMgr, m_ListInsects, 0x1220);
ASSERT_OFFSET(BsInsectFieldMgr, m_NetInsectStates, 0x1370);
ASSERT_OFFSET(BsInsectFieldMgr, m_DreamList, 0x13B8);
ASSERT_SIZE(BsInsectFieldMgr, 0x13BC);
