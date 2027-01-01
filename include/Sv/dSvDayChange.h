#pragma once

#include "decomp.h"
#include "math/dRandom.h"
#include "nn/fnd/fnd_DateTime.h"
#include "Sv/dSvCommon.h"

// The day change of the town (game code, mostly Thumb at 0x00103A18..0x0011AC64; all names are ours). UpdateDayChange
// runs when a save is loaded and at midnight during play: it compares the current date with the date of the last run
// (townData.savedTime) and lets the villagers, the shops, the events and the bulletin board catch up on the days in
// between.

// 1 while the day change runs during play (UpdateDayChange(true))
extern s8 g_IsDayChangeWhilePlaying;
// the number of the messages posted on the bulletin board since the day change started (-1: not counted; the day change
// sorts these messages by their date at the end)
extern s32 g_BulletinBoardPostCount;
// (the original's static initializer calls Random::Init; the inline constructor of this wrapper makes ARMCC emit
// that call, while the layout and methods stay those of math::Random)
struct DayRandomProxy
{
public:
    explicit DayRandomProxy(u32 seed) { Init(seed); }
    void Init(u32 seed) { reinterpret_cast<math::Random*>(this)->Init(seed); }
    f32 GetF32() { return reinterpret_cast<math::Random*>(this)->GetF32(); }

    u32 m_State;
};
// the random numbers of the day (seeded from the date and the town by SeedDayRandom)
extern DayRandomProxy g_DayRandom;

// the day change (isWhilePlaying: at midnight during play, otherwise after loading)
void UpdateDayChange(bool isWhilePlaying); // 0x00114D18 (Thumb)
// the random numbers of the day start from a seed (Thumb) / from the date, the town and a salt, then skip a few numbers
void SeedDayRandomRaw(u32 seed); // 0x00114E18 (Thumb)
void SeedDayRandom(const nn::fnd::DateTimeParameters* date, u32 salt); // 0x002FD6C8
// g_IsDayChangeWhilePlaying is set / cleared
void BeginDayChangeWhilePlaying(); // 0x0062DAD0
// (name is ours) the personality of the villager is 0..3 (also true without an entry; the meaning of 0..3 is not checked)
bool IsVillagerPersonalityLow(u32 villagerId); // 0x0062DAE4
void EndDayChangeWhilePlaying(); // 0x0062DABC
// the posted messages of the bulletin board are counted from now / no longer / the counted ones are sorted by their date
void BeginBulletinBoardPostCount(); // 0x00107534 (Thumb)
void EndBulletinBoardPostCount(); // 0x00107678 (Thumb)
void SortPostedBulletinBoardMessages(); // 0x001083F8 (Thumb)

// the three parts of the day change (isWhilePlaying, the days since the last run, today, the date of the last run; isFirst:
// there was no last run, the last date is today) (open: what each part does in detail is still being worked out)
void Func103E34(bool isWhilePlaying, s32 days, const nn::fnd::DateTimeParameters* today,
                const nn::fnd::DateTimeParameters* last, bool isFirst); // 0x00103E34 (Thumb)
// the field items: rain of yesterday, the items of a new day, shells, Bunny Day, the growth (field/dFieldGrowth.h)
void UpdateFieldDay(bool isWhilePlaying, s32 days, const nn::fnd::DateTimeParameters* today,
                    const nn::fnd::DateTimeParameters* last, bool isFirst); // 0x001063FC (Thumb)
// (the part before the growth objects of UpdateFieldDay; days > 0)
void GrowTownField(s32 days, const nn::fnd::DateTimeParameters* today, const nn::fnd::DateTimeParameters* last,
                bool isFirst); // 0x00104B54 (Thumb)
void Func103A18(bool isWhilePlaying, s32 days, const nn::fnd::DateTimeParameters* today,
                const nn::fnd::DateTimeParameters* last); // 0x00103A18 (Thumb)

// (game code called by the day change, still being written; names are ours)
struct SvDesignStand;
struct SvNpc;
struct SvPlayerData;
struct SvTownDataUnk1C7A8;
struct SvTownShops;
struct SvFgBlock;
struct SvFgName;
void UpdateGrassAndHouseRoomsDay(s32 days, const nn::fnd::DateTimeParameters* today, const nn::fnd::DateTimeParameters* last,
                u32 zero); // 0x001182C8 (Thumb)
void Func2A7220(u8* weedingFlags, s32 days, bool isWhilePlaying); // 0x002A7220
void Func27AAB0(SvPlayerData* players, s32 days, const nn::fnd::DateTimeParameters* today); // 0x0027AAB0
void PostEventNotices(s32 days, const nn::fnd::DateTimeParameters* today); // 0x00107688 (Thumb)
void Func6144D4(SvTime* time, s32 days); // 0x006144D4
void Func5D4578(const nn::fnd::DateTimeParameters* today, s32 days); // 0x005D4578
void Func2D4CBC(u16* flags, s32 days); // 0x002D4CBC
void Func27A698(SvDesignStand* stands, s32 days); // 0x0027A698
// the item functions of Func103A18 (Thumb)
bool Func105DE8(SvFgName* item, void* arg, SvFgBlock* block, s32 x, s32 z); // 0x00105DE8
void Func105BCC(SvFgName* item, void* arg, SvFgBlock* block, s32 x, s32 z, s32 blockX, s32 blockZ); // 0x00105BCC
struct SvMuseum;
struct SvNpc;
struct SvPlayerData;
struct SvTownShops;
struct TownEvaluation;
void PostTownNotices(s32 days, const nn::fnd::DateTimeParameters* today); // 0x00107F80 (Thumb)
void PostClubLolOpenedNotice(s32 days, const nn::fnd::DateTimeParameters* today); // 0x00107FA8 (Thumb)
void Func24C7A4(s32 days); // 0x0024C7A4
void Func27B07C(SvPlayerData* players, s32 days, const nn::fnd::DateTimeParameters* today); // 0x0027B07C
void Func2A77F8(); // 0x002A77F8
void Func2FAF88(TownEvaluation* result); // 0x002FAF88 (Thumb; Other/dHelpers2F.h)
void Func5833B4(); // 0x005833B4
void Func5D43A4(); // 0x005D43A4
void Func6BD164(SvMuseum* museum, s32 days); // 0x006BD164
extern u8 g_Unknown94EDD3;
// the evaluation of the town of the last day change (Other/dHelpers2F.h)
extern TownEvaluation g_TownEvaluation;
// (Thumb; called at the end of SvTownDayInfo::SetupNewTown) the trees of the town fruit grow in the town, those of a
// random island fruit on the island
void PlaceNewTownFruitTrees(); // 0x00114954
