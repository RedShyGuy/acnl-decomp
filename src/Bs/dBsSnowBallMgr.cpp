#include "Bs/dBsSnowBallMgr.h"
#include "Bs/dBsSnowBallMgrExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "event/event_Extern.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "Item/item_Api.h"
#include "netgame/netgame_Api.h"
#include "Other/dActor.h"
#include "Other/dBkUnitSearchCandCb.h"
#include "Other/dFdBkSearchCand.h"
#include "Other/dHeapInit.h"
#include "Other/dProcMgr.h"
#include "script/dScriptExtern.h"
#include "sead/seadExpHeap.h"
#include "Sound/sound_Extern.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "weather/weather_Api.h"
#include "field/dStrcMap.h"

// 0x009516A4
BsSnowBallMgr* BsSnowBallMgr::s_pInstance;
// 0x009516A8
f32 BsSnowBallMgr::s_Unknown9516A8 = static_cast<f32>(static_cast<u16>(FdInfo::UNIT_WORLD_SIZE_XF * 0.2f));
// 0x00998C48
sead::CheckedArray<BsSnowBallMgr::Place, BsSnowBallMgr::SNOW_BALL_NUM> BsSnowBallMgr::s_Places;
// 0x009516AC
f32 BsSnowBallMgr::s_Unknown9516AC = FdInfo::UNIT_WORLD_SIZE_XF * 5.0f;
// (the globals above are set by the static initializer of the file)
// 0x0079881C (static initializer)

// 0x00998C30
Actor* g_SnowBalls[BsSnowBallMgr::INDEX_NUM];

namespace {

// the size of the heap
const u32 HEAP_SIZE = 0x1CD00;
// the units of a block
const u32 BLOCK_UNIT_NUM = 16 * 16;
const u32 BLOCK_UNIT_WIDTH = 16;
// the days of the date the snow season is tested at go back (the snow lies a few days longer)
const s32 SEASON_DAYS_BACK = -4;
// the age (Func75A338) from which a snowman melts
const u32 SNOWMAN_MELT_AGE = 4;
// the letter of the snowboy gift (the bit of SvSnowmanMailFlags::snowboyGift)
const u32 SNOWMAN_LETTER_SNOWBOY_GIFT = 4;
// the units around the place of a snowball that move it (x 57..59, z 16..17) and the units it moves by in z
const f32 MOVE_AREA_MIN_X = 57.0f;
const f32 MOVE_AREA_MAX_X = 60.0f;
const f32 MOVE_AREA_MIN_Z = 16.0f;
const f32 MOVE_AREA_MAX_Z = 18.0f;
const f32 MOVE_UNITS_Z = 2.0f;
// the value of a new place
const f32 PLACE_UNKNOWN_0C = 0.5f;

// the snowman of an index (other indices: the first one)
DECOMP_ALWAYS_INLINE SvSnowman* GetSnowman(SvTownData& town, s32 index)
{
    return &town.snowmen[index >= BsSnowBallMgr::SNOWMAN_NUM ? 0 : index];
}

// a snowman is cleared (not built)
DECOMP_ALWAYS_INLINE void ClearSnowman(SvSnowman* snowman)
{
    time::SvTimeClear(&snowman->dayOfDeath);
    snowman->bingoNumberOfTheDay = 0;
    snowman->unk_0x9 = 0;
    snowman->topSnowBallSize = 0;
    snowman->bottomSnowBallSize = 0;
}

// the index of the snowman whose item it is (-1: none)
DECOMP_ALWAYS_INLINE s32 GetSnowmanIndex(const SvFgName* item)
{
    if (item->IsName(SvFgName::NAME_SNOWMAN_SLOT_0)) {
        return 0;
    }
    if (item->IsName(SvFgName::NAME_SNOWMAN_SLOT_1)) {
        return 1;
    }
    if (item->IsName(SvFgName::NAME_SNOWMAN_SLOT_2)) {
        return 2;
    }
    if (item->IsName(SvFgName::NAME_SNOWMAN_SLOT_3)) {
        return 3;
    }
    return -1;
}

// the actor at an index is set (other indices: nothing)
DECOMP_ALWAYS_INLINE void SetSnowBall(u32 index, Actor* snowBall)
{
    if (index < BsSnowBallMgr::INDEX_NUM) {
        g_SnowBalls[index] = snowBall;
    }
}

// the flags of an actor
DECOMP_ALWAYS_INLINE SnowBallFields* GetFields(Actor* snowBall)
{
    return reinterpret_cast<SnowBallFields*>(snowBall);
}

} // namespace

// 0x00225C64
bool BsSnowBallMgr::EndInitialize()
{
    m_Loader.InitializeCgfx(&m_Allocator, NULL, true);
    s_pInstance = this;
    CreateSnowBalls();
    CreateSnowmen();
    return true;
}

// 0x00225C9C
oml::framework::Result BsSnowBallMgr::UpdateInitialize()
{
    if (m_Loader.LoadAsync(sead::SafeStringBase<char>("Other/snowball.bcres"), m_Allocator.m_pHeap,
                           g3d::ResourceLoader::CGFX_ALIGNMENT) == true) {
        return oml::framework::RESULT_SUCCESS;
    }
    return oml::framework::RESULT_RETRY;
}

// 0x00225CF8
bool BsSnowBallMgr::StartInitialize()
{
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    event::AddDays(&date, SEASON_DAYS_BACK);
    const u8 part = time::GetSeasonPart(date);
    if (!weather::IsSnowCoverSeason() && !weather::IsSnowCoverSeasonPart(part)) {
        s_pInstance = this;
        return false;
    }
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return false;
    }
    if (m_Allocator.m_pHeap == NULL) {
        m_Allocator.CreateExpHeap(HEAP_SIZE, HeapInit::s_pVillageSeasonHeap, sead::SafeStringBase<char>("BsSnowBallMgr"),
                                  sead::Heap::HEAP_DIRECTION_FORWARD, false);
    }
    return true;
}

// 0x00225DE8
void BsSnowBallMgr::OnBuild(s32 x0, s32 z0, s32 x1, s32 z1, u8 /* flag */)
{
    for (s32 x = x0; x <= x1; x++) {
        for (s32 z = z0; z <= z1; z++) {
            for (u32 i = 0; i < INDEX_NUM; i++) {
                // (the first actor from index i on that stands on the unit; what it is told depends on i, not on its
                // own index)
                for (u32 j = i; j < INDEX_NUM; j++) {
                    if (g_SnowBalls[j] == NULL) {
                        continue;
                    }
                    s32 unitX;
                    s32 unitZ;
                    FdInfo::ToUnit(unitX, unitZ, static_cast<const nn::math::VEC3&>(g_SnowBalls[j]->m_Position));
                    if (unitX != x || unitZ != z) {
                        continue;
                    }
                    Actor* snowBall = g_SnowBalls[j];
                    if (snowBall != NULL) {
                        if (i >= INDEX_SNOWMAN_0) {
                            Func14FE98(snowBall);
                        } else {
                            Func14FEA0(snowBall, false, true);
                        }
                    }
                    break;
                }
            }
        }
    }
}

// 0x00225EE4
bool BsSnowBallMgr::EndFinalize()
{
    m_Loader.Unload();
    m_Allocator.DestroyHeap();
    return true;
}

// 0x00225F04 (name is ours; a nop that falls into Func225F08)
void BsSnowBallMgr::Func225F08Entry(u32 index)
{
    Func225F08(index);
}

// 0x00225F08
void BsSnowBallMgr::Func225F08(u32 index)
{
    if (s_pInstance != NULL && g_SnowBalls[index] != NULL) {
        Func14FEA0(g_SnowBalls[index], true, false);
    }
}

// 0x00225F40
bool BsSnowBallMgr::CreateSnowmen()
{
    if (stage::GetCurrent() != stage::NAME_VILLAGE) {
        return false;
    }
    SvTownData& town = GetGardenPlus()->data.townData;
    u32 num = 0;
    for (s32 i = 0; i < SNOWMAN_NUM; i++) {
        if (GetSnowman(town, i)->topSnowBallSize & SNOWMAN_FLAG_BUILT) {
            num++;
        } else if (g_SnowBalls[INDEX_SNOWMAN_0 + i] != NULL) {
            g_SnowBalls[INDEX_SNOWMAN_0 + i] = NULL;
        }
    }
    if (num == 0) {
        return false;
    }
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field == NULL) {
        return false;
    }
    const u32 width = field->GetBlockWidth();
    const u32 height = field->GetBlockHeight();
    u32 found = 0;
    for (u32 blockX = 1; blockX < width - 1; blockX++) {
        for (u32 blockZ = 1; blockZ < height - 1; blockZ++) {
            const SvFgName* item = static_cast<const BgInfo*>(field->GetBg(blockX, blockZ))->GetFg(0, 0, 0);
            for (u32 unit = 0; unit < BLOCK_UNIT_NUM; unit++, item++) {
                if (item == NULL) {
                    continue;
                }
                const s32 index = GetSnowmanIndex(item);
                if (index < 0) {
                    continue;
                }
                found++;
                if (found > num) {
                    return false;
                }
                nn::math::VEC3 position;
                FdInfo::ToCenterWorldWithUnitHeight(&position, blockX, blockZ, unit % BLOCK_UNIT_WIDTH,
                                                    unit / BLOCK_UNIT_WIDTH);
                Actor::Create(PROC_AC_SNOW_BALL, s_pInstance, INDEX_SNOWMAN_0 + index, &position, NULL);
            }
        }
    }
    return true;
}

// 0x00226164
oml::framework::Result BsSnowBallMgr::UpdateFinalize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x0022616C
bool BsSnowBallMgr::StartFinalize()
{
    for (u32 i = 0; i < INDEX_NUM; i++) {
        if (g_SnowBalls[i] != NULL) {
            g_SnowBalls[i] = NULL;
        }
    }
    s_pInstance = NULL;
    return true;
}

// 0x002261AC
void BsSnowBallMgr::UpdateSnowmen(s32 mode)
{
    bool isCleared[SNOWMAN_NUM] = {false, false, false, false};
    for (s32 i = 0; i < SNOWMAN_NUM; i++) {
        SvSnowman* snowman = GetSnowman(GetGardenData()->townData, i);
        if (snowman->topSnowBallSize & SNOWMAN_FLAG_BUILT) {
            if (Func75A338(&snowman->dayOfDeath) >= SNOWMAN_MELT_AGE || mode < 0) {
                ClearSnowman(snowman);
                isCleared[i] = true;
            }
            if (mode != 0) {
                snowman->topSnowBallSize &= ~(SNOWMAN_FLAG_UNKNOWN_2 | SNOWMAN_FLAG_UNKNOWN_3);
                snowman->bottomSnowBallSize = 0;
            }
        } else if (mode != 0) {
            ClearSnowman(snowman);
        }
    }
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field == NULL) {
        return;
    }
    const u32 width = field->GetBlockWidth();
    const u32 height = field->GetBlockHeight();
    for (u32 blockX = 1; blockX < width - 1; blockX++) {
        for (u32 blockZ = 1; blockZ < height - 1; blockZ++) {
            const SvFgName* item = static_cast<const BgInfo*>(field->GetBg(blockX, blockZ))->GetFg(0, 0, 0);
            for (u32 unit = 0; unit < BLOCK_UNIT_NUM; unit++, item++) {
                if (item == NULL) {
                    continue;
                }
                const s32 index = GetSnowmanIndex(item);
                if (index < 0 || !isCleared[index]) {
                    continue;
                }
                s32 x = -1;
                s32 z = -1;
                FdInfo::ToUnit(x, z, blockX, blockZ, unit % BLOCK_UNIT_WIDTH, unit / BLOCK_UNIT_WIDTH);
                Func6FC05C(x, z, field);
                // (the index of the snowman, not INDEX_SNOWMAN_0 + index as everywhere else)
                SetSnowBall(index, NULL);
            }
        }
    }
}

// 0x00226434
void BsSnowBallMgr::OnPreview(s32 x0, s32 z0, s32 x1, s32 z1, u8 /* flag */)
{
    for (s32 x = x0; x <= x1; x++) {
        for (s32 z = z0; z <= z1; z++) {
            for (u32 i = 0; i < INDEX_NUM; i++) {
                // (the first actor from index i on that stands on the unit, as in OnBuild)
                for (u32 j = i; j < INDEX_NUM; j++) {
                    if (g_SnowBalls[j] == NULL) {
                        continue;
                    }
                    s32 unitX;
                    s32 unitZ;
                    FdInfo::ToUnit(unitX, unitZ, static_cast<const nn::math::VEC3&>(g_SnowBalls[j]->m_Position));
                    if (unitX != x || unitZ != z) {
                        continue;
                    }
                    Actor* snowBall = g_SnowBalls[j];
                    if (snowBall != NULL) {
                        GetFields(snowBall)->flags5AF |= 0x10;
                    }
                    break;
                }
            }
        }
    }
}

// 0x00226508
void BsSnowBallMgr::RemoveSnowmen(s32 x0, s32 z0, s32 x1, s32 z1)
{
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field == NULL) {
        return;
    }
    for (s32 x = x0; x <= x1; x++) {
        for (s32 z = z0; z <= z1; z++) {
            const SvFgName* item = field->GetFg(x, z, 0);
            if (item == NULL) {
                continue;
            }
            const StrcUnitMap* map = GetStrcUnitMap(STRC_UNIT_MAP_TOWN);
            if (map == NULL || !map->Has(x, z)) {
                continue;
            }
            const s32 index = GetSnowmanIndex(item);
            if (index < 0) {
                continue;
            }
            SvSnowman* snowman = GetSnowman(GetGardenData()->townData, index);
            if (snowman->topSnowBallSize & SNOWMAN_FLAG_BUILT) {
                Func6FC05C(x, z, field);
                ClearSnowman(snowman);
            }
        }
    }
}

// 0x00226680
bool BsSnowBallMgr::IsSnowmanItemAt(s32 x, s32 z)
{
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field == NULL) {
        return false;
    }
    const SvFgName* item = field->GetFg(x, z, 0);
    if (item == NULL) {
        return false;
    }
    return GetSnowmanIndex(item) >= 0;
}

// 0x00226724
bool BsSnowBallMgr::CreateSnowBalls()
{
    // (only in the town of the own game after the first day, in the snow season)
    bool isAllowed = false;
    if (stage::GetCurrent() == stage::NAME_VILLAGE) {
        SvPlayer* player = SvGetCurrentPlayer();
        isAllowed = player != NULL && player->playerFlags.finishedFirstDay && !netgame::IsMultiPlayer() &&
                    weather::IsSnowCoverSeason();
    }
    if (!isAllowed) {
        s_Places[0].isValid = false;
        s_Places[1].isValid = false;
        g_SnowBalls[INDEX_SNOW_BALL_0] = NULL;
        g_SnowBalls[INDEX_SNOW_BALL_1] = NULL;
        return false;
    }
    // (no snowballs while a snowman fails the test with the current date)
    const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
    for (s32 i = 0; i < SNOWMAN_NUM; i++) {
        SvSnowman* snowman = GetSnowman(GetGardenPlus()->data.townData, i);
        if (((snowman->topSnowBallSize & SNOWMAN_FLAG_BUILT) && !Func303844(&snowman->dayOfDeath, date)) ||
            (snowman->topSnowBallSize & SNOWMAN_FLAG_UNKNOWN_3)) {
            s_Places[0].isValid = false;
            s_Places[1].isValid = false;
            return false;
        }
    }
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field == NULL) {
        return false;
    }
    FdBkSearchCand blocks(field->GetBlockWidth(), field->GetBlockHeight());
    blocks.Reset();
    blocks.RemoveEdges();
    // the kept places: their blocks are not used again, places on units of some attributes are forgotten
    for (u32 i = 0; i < SNOW_BALL_NUM; i++) {
        if (!s_Places[i].isValid) {
            continue;
        }
        nn::math::VEC3 position = s_Places[i].position;
        s32 blockX;
        s32 blockZ;
        Func307340(&blockX, &blockZ, &position);
        blocks.Remove(blockZ * blocks.m_Width + blockX);
        s32 x;
        s32 z;
        FdInfo::ToUnit(x, z, position);
        if (FdInfo::IsAttribute02_03_04_A2_A5_F8(x, z, FIELD_NAME_CURRENT)) {
            s_Places[i].isValid = false;
        }
    }
    // the new places: a unit of a random block (a second round over all blocks without the new places)
    bool isFirstRound = true;
    for (u32 i = 0; i < SNOW_BALL_NUM; i++) {
        if (s_Places[i].isValid) {
            continue;
        }
        while (true) {
            const s32 blockIndex = blocks.Pick();
            if (blockIndex < 0) {
                if (!isFirstRound) {
                    break;
                }
                isFirstRound = false;
                blocks.Reset();
                blocks.RemoveEdges();
                for (u32 j = 0; j < i; j++) {
                    nn::math::VEC3 position = s_Places[j].position;
                    s32 blockX;
                    s32 blockZ;
                    Func307340(&blockX, &blockZ, &position);
                    blocks.Remove(blockZ * blocks.m_Width + blockX);
                }
                continue;
            }
            const s32 blockZ = blockIndex / blocks.m_Width;
            const s32 blockX = blockIndex % blocks.m_Width;
            blocks.Remove(blockZ * blocks.m_Width + blockX);
            SnowBallPlaceArg arg;
            arg.checksNextUnits = 1;
            arg.isFirstRound = isFirstRound;
            BkUnitSearchCandCb units(blockX, blockZ, reinterpret_cast<u32>(&arg), &IsSnowBallPlace);
            units.Clear();
            units.AddCandidates();
            const s32 unitIndex = units.Pick();
            if (unitIndex < 0) {
                continue;
            }
            nn::math::VEC3 position;
            FdInfo::ToCenterWorldWithUnitHeight(&position, blockX, blockZ, unitIndex % units.m_Width,
                                                unitIndex / units.m_Width);
            s_Places[i].isValid = true;
            s_Places[i].unknown0C = PLACE_UNKNOWN_0C;
            s_Places[i].position = position;
            break;
        }
    }
    const f32 minX = FdInfo::UNIT_WORLD_SIZE_XF * MOVE_AREA_MIN_X;
    const f32 maxX = FdInfo::UNIT_WORLD_SIZE_XF * MOVE_AREA_MAX_X;
    const f32 minZ = FdInfo::UNIT_WORLD_SIZE_ZF * MOVE_AREA_MIN_Z;
    const f32 maxZ = FdInfo::UNIT_WORLD_SIZE_ZF * MOVE_AREA_MAX_Z;
    for (u32 i = 0; i < SNOW_BALL_NUM; i++) {
        if (!s_Places[i].isValid) {
            continue;
        }
        nn::math::VEC3 position = s_Places[i].position;
        if (position.x >= minX && position.x < maxX && position.z >= minZ && position.z < maxZ) {
            position.z += FdInfo::UNIT_WORLD_SIZE_ZF * MOVE_UNITS_Z;
        }
        Actor::Create(PROC_AC_SNOW_BALL, s_pInstance, i, &position, NULL);
    }
    return true;
}

// 0x00226C84
bool BsSnowBallMgr::IsSnowBallAt(s32 x, s32 z)
{
    if (s_pInstance == NULL) {
        return false;
    }
    for (u32 i = 0; i < INDEX_NUM; i++) {
        if (g_SnowBalls[i] == NULL) {
            continue;
        }
        s32 unitX;
        s32 unitZ;
        FdInfo::ToUnit(unitX, unitZ, static_cast<const nn::math::VEC3&>(g_SnowBalls[i]->m_Position));
        if (unitX == x && unitZ == z) {
            return true;
        }
    }
    return false;
}

// 0x00226D0C
void BsSnowBallMgr::OnPreviewEnd()
{
    for (s32 i = 0; i < INDEX_NUM; i++) {
        if (g_SnowBalls[i] != NULL) {
            GetFields(g_SnowBalls[i])->flags5AF &= ~0x10;
        }
    }
}

// 0x00226D48
bool BsSnowBallMgr::HasSnowman()
{
    SvTownData& town = GetGardenPlus()->data.townData;
    for (s32 i = 0; i < SNOWMAN_NUM; i++) {
        if (GetSnowman(town, i)->topSnowBallSize & SNOWMAN_FLAG_BUILT) {
            return true;
        }
    }
    return false;
}

// 0x00226DA0
void BsSnowBallMgr::ClearSnowBallPlaces()
{
    for (u32 i = 0; i < SNOW_BALL_NUM; i++) {
        s_Places[i].isValid = false;
        SetSnowBall(i, NULL);
    }
}

// 0x00226DE4
void BsSnowBallMgr::RemoveSnowmanItems()
{
    Field* field = stage::GetField(FIELD_NAME_TOWN);
    if (field == NULL) {
        return;
    }
    const u32 width = field->GetBlockWidth();
    const u32 height = field->GetBlockHeight();
    for (u32 blockX = 1; blockX < width - 1; blockX++) {
        for (u32 blockZ = 1; blockZ < height - 1; blockZ++) {
            const SvFgName* item = static_cast<const BgInfo*>(field->GetBg(blockX, blockZ))->GetFg(0, 0, 0);
            for (u32 unit = 0; unit < BLOCK_UNIT_NUM; unit++, item++) {
                if (item == NULL || GetSnowmanIndex(item) < 0) {
                    continue;
                }
                s32 x = -1;
                s32 z = -1;
                FdInfo::ToUnit(x, z, blockX, blockZ, unit % BLOCK_UNIT_WIDTH, unit / BLOCK_UNIT_WIDTH);
                Func6FC05C(x, z, field);
            }
        }
    }
}

// 0x00226F54
oml::framework::Result BsSnowBallMgr::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x00226F5C
oml::framework::Result BsSnowBallMgr::Calc()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x00226F64
void BsSnowBallMgr::RequestSnowmanLetter(u32 letter, s32 snowman)
{
    SvPlayer* player = SvGetCurrentPlayer();
    reinterpret_cast<u8&>(player->specialMail.snowmanLetter) |= 1 << letter;
    GetSnowman(GetGardenData()->townData, snowman)->topSnowBallSize |= SNOWMAN_FLAG_LETTER;
    if (letter == SNOWMAN_LETTER_SNOWBOY_GIFT) {
        // a random item of the snowman series
        SvFgNameSet set;
        SetupFgNameSet(&set, item::GROUP_SNOWMAN_SERIES);
        if (!set.RemoveUnlocked(NULL)) {
            set.Clear();
            SetupFgNameSet(&set, item::GROUP_SNOWMAN_SERIES);
        }
        const SvFgName gift = Func1AD37C(GetRandom(Func302FC0(&set)), &set);
        player->specialMail.snowmanGift.id = GetFgNameId(&gift);
    }
}

// 0x0022705C
BsSnowBallMgr::BsSnowBallMgr()
{
    // (only the members are constructed)
}

// 0x002270B8
// 0x0022708C (deleting dtor)
BsSnowBallMgr::~BsSnowBallMgr()
{
    // (only the members are destroyed)
}

namespace {

// the next unit in z (into the next block after the last unit)
DECOMP_ALWAYS_INLINE void NextUnitZ(s32& blockZ, s32& unitZ)
{
    unitZ++;
    if (unitZ >= static_cast<s32>(UNIT_BASE_NUM)) {
        unitZ = 0;
        blockZ++;
    }
}

// a grown tree, palm or cedar stands on the unit
DECOMP_ALWAYS_INLINE bool HasGrownTree(const SvFgName* item)
{
    return item->GetFgKind() == SvFgName::FG_KIND_TREE || item->GetFgKind() == SvFgName::FG_KIND_PALM_TREE ||
           item->GetFgKind() == SvFgName::FG_KIND_CEDAR_TREE;
}

} // namespace

// 0x001745CC (name is ours)
bool IsSnowBallPlace(s32 blockX, s32 blockZ, s32 unitX, s32 unitZ, u32 arg)
{
    const SnowBallPlaceArg* place = reinterpret_cast<const SnowBallPlaceArg*>(arg);
    const f32 height = FdInfo::GetUnitHeight(blockX, blockZ, unitX, unitZ, FIELD_NAME_CURRENT);
    if (Func6FA0C4() > height) {
        return false;
    }
    if (FdInfo::IsAttribute02_03_04_A2_A5_F8(blockX, blockZ, unitX, unitZ, FIELD_NAME_CURRENT)) {
        return false;
    }
    if (FdInfo::Get95EA3D(blockX, blockZ, unitX, unitZ, GetFieldName(stage::GetCurrent())) != 2) {
        return false;
    }
    Field* field = FdInfo::GetCurrentField();
    if (field != NULL) {
        const SvFgName* item = field->GetFg(blockX, blockZ, unitX, unitZ, 0);
        if (item != NULL) {
            if (!place->isFirstRound && item->Func2FE8D8()) {
                return false;
            }
            if (!item->IsEmpty()) {
                return false;
            }
        }
    }
    if (!place->checksNextUnits) {
        return true;
    }
    s32 z = blockZ;
    for (s32 i = 0; i < 2; i++) {
        NextUnitZ(z, unitZ);
        if (FdInfo::IsAttribute02_03_04_A2_A5_F8(blockX, z, unitX, unitZ, FIELD_NAME_CURRENT)) {
            return false;
        }
        if (field != NULL) {
            const SvFgName* item = field->GetFg(blockX, z, unitX, unitZ, 0);
            if (item != NULL && HasGrownTree(item)) {
                return false;
            }
        }
    }
    return true;
}

// 0x0018E4D0 (name is ours)
bool RollSnowBalls(nn::math::VEC3* position, math::Angle16* angleY, f32* speed, math::Angle16 inputAngle,
                  f32 inputMagnitude)
{
    if (BsSnowBallMgr::s_pInstance == NULL) {
        return false;
    }
    for (u32 i = 0; i < BsSnowBallMgr::SNOW_BALL_NUM; i++) {
        if (i >= BsSnowBallMgr::INDEX_NUM || g_SnowBalls[i] == NULL) {
            continue;
        }
        if (RollSnowBallByPlayer(g_SnowBalls[i], position, angleY, speed, inputAngle, inputMagnitude)) {
            return true;
        }
    }
    return false;
}
