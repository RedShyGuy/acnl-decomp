// The Bug-Off of the town (SvInsectConvention) and its record in the shared data: the original dSvInsectConvention.cpp.
// All names but the class names are ours.

#include "Sv/dSvTown.h"

#include <string.h>

#include "Ac/dAcNpc.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsNpcMgr_NpcForeachFunction.h"
#include "Other/dMailLoadAdapt.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvNpcSickness.h"
#include "Insect/dInsect.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvProcExtern.h"
#include "Sv/dSvShared.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "event/event_Api.h"
#include "event/event_Extern.h"
#include "netgame/dGameFunctions.h"
#include "script/dPhrase.h"
#include "script/dScriptExtern.h"
#include "script/dWordFix.h"
#include "script/dWordNumDigit.h"
#include "sead/seadDelegate1.h"
#include "stage/stage_Extern.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Item/item_Api.h"
#include "Other/dAddressBook.h"
#include "Other/dCatalogList.h"
#include "Other/dDayHelpers2.h"
#include "Other/dHelpers31.h"
#include "Other/dHelpers30.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvNpcRef.h"
#include "Sv/dSvPlayer.h"
#include "netgame/dNetGameMgr.h"
#include "Ac/dAcFtr.h"

namespace {
// (inline) two towns / villager references are the same
inline bool IsSameTown(const SvTownId& a, const SvTownId& b)
{
    return a.tid == b.tid && a.region == b.region && std::memcmp(a.dataTownName, b.dataTownName, 18) == 0;
}

inline bool IsSameNpc(const SvNpcRef& a, const SvNpcRef& b)
{
    return a.villagerId == b.villagerId && IsSameTown(a.townData1, b.townData1) && IsSameTown(a.townData2, b.townData2);
}

// (inline) the points of a caught insect: its size times the factor times a random factor
inline u16 GetPoints(u8 size, f32 factor, f32 random)
{
    return static_cast<u32>(static_cast<f32>(size) * factor * random);
}
} // namespace

// 0x002EA430 (name is ours)
void SvInsectConvention::UpdateDaily()
{
    bool isReset = false;
    if (flags & 1) {
        const nn::fnd::DateTimeParameters now = *time::GetCurrentDate();
        const nn::fnd::DateTimeParameters start = time::SvTimeToParameters(&startTime);
        const nn::fnd::DateTimeParameters end = time::SvTimeToParameters(&endTime);
        nn::fnd::DateTimeParameters day = start;
        time::Func30A5AC(&day, 0, 21, 0, 0);
        if (Func2FB6DC(day, now) && time::SvTimeIsValid(&GetGardenPlus()->data.townData.unk_0x1AE6E)) {
            const nn::fnd::DateTimeParameters last = time::SvTimeToParameters(&GetGardenPlus()->data.townData.unk_0x1AE6E);
            if (!Func2FB6DC(last, now)) {
                return;
            }
            if (Func2FB6DC(now, start) && Func2FB6DC(now, end)) {
                return;
            }
            isReset = true;
        }
    }
    Clear(isReset);
    Start();
    AdvanceTime(true, false, true);
    GivePrizes(0);
    if ((flags & 1) && !(flags & 0x80)) {
        PostResultNotice();
    }
}

// 0x002EA5B0 (name is ours)
void SvInsectConvention::RemovePlace(u32 place)
{
    switch (place) {
    case 0:
        netgame::AssignPersonalId(&placePlayers[0], &placePlayers[1]);
        Func6148BC(&placeVillagers[0], &placeVillagers[1]);
        placePoints[0] = placePoints[1];
        placeInsects[0] = placeInsects[1];
        // fall through
    case 1:
        netgame::AssignPersonalId(&placePlayers[1], &placePlayers[2]);
        Func6148BC(&placeVillagers[1], &placeVillagers[2]);
        placePoints[1] = placePoints[2];
        placeInsects[1] = placeInsects[2];
        // fall through
    case 2:
        ClearPersonalId(&placePlayers[2]);
        placeVillagers[2].Func30836C();
        placePoints[2] = 0;
        placeInsects[2] = SvFgName(SvFgName::s_Empty);
        break;
    }
}

// 0x002EA68C (name is ours)
void SvInsectConvention::UpdateResults(u32 value)
{
    AdvanceTime(1, 0, 0);
    GivePrizes(value);
    if ((flags & 1) && !(flags & 0x80)) {
        PostResultNotice();
    }
}

// 0x002EA6D8 (name is ours)
bool SvInsectConvention::EnterVillager(const SvNpcRef* npc, const SvFgName* item, u16 points)
{
    if (!npc->Func302050()) {
        return false;
    }
    if (points >= 1024) {
        return false;
    }
    if (placePoints[0] == points || placePoints[1] == points || placePoints[2] == points) {
        return false;
    }
    if (points > placePoints[0]) {
        netgame::AssignPersonalId(&placePlayers[2], &placePlayers[1]);
        netgame::AssignPersonalId(&placePlayers[1], &placePlayers[0]);
        ClearPersonalId(&placePlayers[0]);
        Func6148BC(&placeVillagers[2], &placeVillagers[1]);
        Func6148BC(&placeVillagers[1], &placeVillagers[0]);
        Func6148BC(&placeVillagers[0], npc);
        placePoints[2] = placePoints[1];
        placePoints[1] = placePoints[0];
        placePoints[0] = points;
        placeInsects[2] = placeInsects[1];
        placeInsects[1] = placeInsects[0];
        placeInsects[0] = *item;
    } else if (placePoints[1] < points) {
        netgame::AssignPersonalId(&placePlayers[2], &placePlayers[1]);
        ClearPersonalId(&placePlayers[1]);
        Func6148BC(&placeVillagers[2], &placeVillagers[1]);
        Func6148BC(&placeVillagers[1], npc);
        placePoints[2] = placePoints[1];
        placePoints[1] = points;
        placeInsects[2] = placeInsects[1];
        placeInsects[1] = *item;
    } else if (placePoints[2] < points) {
        ClearPersonalId(&placePlayers[2]);
        Func6148BC(&placeVillagers[2], npc);
        placePoints[2] = points;
        placeInsects[2] = *item;
    }
    return true;
}

// 0x002EA860 (name is ours)
SvNpcRef* SvInsectConvention::GetPlaceVillager(s32 place)
{
    return place < 3 ? &placeVillagers[place] : &placeVillagers[0];
}

// 0x002EA874 (name is ours)
SvFgName* SvInsectConvention::GetPlaceInsect(s32 place)
{
    return place < 3 ? &placeInsects[place] : &placeInsects[0];
}

// 0x002EA888 (name is ours)
void SvInsectConvention::EnterPlayer(const SvPersonalId* player, const SvFgName* item, u16 points)
{
    if (!player->IsValid() || points >= 1024) {
        return;
    }
    if (placePoints[0] < points) {
        netgame::AssignPersonalId(&placePlayers[2], &placePlayers[1]);
        netgame::AssignPersonalId(&placePlayers[1], &placePlayers[0]);
        netgame::AssignPersonalId(&placePlayers[0], player);
        Func6148BC(&placeVillagers[2], &placeVillagers[1]);
        Func6148BC(&placeVillagers[1], &placeVillagers[0]);
        placeVillagers[0].Func30836C();
        const u16 old1 = placePoints[1];
        const u16 old0 = placePoints[0];
        placePoints[0] = points;
        placePoints[2] = old1;
        placePoints[1] = old0;
        placeInsects[2] = placeInsects[1];
        placeInsects[1] = placeInsects[0];
        placeInsects[0] = *item;
    } else if (placePoints[1] < points) {
        netgame::AssignPersonalId(&placePlayers[2], &placePlayers[1]);
        netgame::AssignPersonalId(&placePlayers[1], player);
        Func6148BC(&placeVillagers[2], &placeVillagers[1]);
        placeVillagers[1].Func30836C();
        const u16 old1 = placePoints[1];
        placePoints[1] = points;
        placePoints[2] = old1;
        placeInsects[2] = placeInsects[1];
        placeInsects[1] = *item;
    } else if (placePoints[2] < points) {
        netgame::AssignPersonalId(&placePlayers[2], player);
        placeVillagers[2].Func30836C();
        placePoints[2] = points;
        placeInsects[2] = *item;
    }
}

// 0x002EA9FC (name is ours)
SvPersonalId* SvInsectConvention::GetPlacePlayer(s32 place)
{
    return place < 3 ? &placePlayers[place] : &placePlayers[0];
}

// 0x002EAA1C (name is ours)
bool SvInsectConvention::VillagerCatch(const SvNpcRef* npc)
{
    if (npc == NULL) {
        return false;
    }
    if (!npc->Func302050()) {
        return false;
    }
    const u32 random = GetRandom(100);
    u32 kind = 0;
    f32 factor = GetRandomF(0.5f) + 0.7f;
    if (random >= 50) {
        kind = 1;
        factor = GetRandomF(0.5f) + 0.7f;
    }
    SvFgName item;
    u8 size;
    f32 sizeFactor;
    ChooseContestInsect(&item, &size, &sizeFactor, kind, time::GetCurrentDate());
    if (size > 30) {
        return false;
    }
    const u16 points = GetPoints(size, sizeFactor, factor);
    if (placePoints[0] == points || placePoints[1] == points || placePoints[2] == points) {
        return false;
    }
    bool isEntered = true;
    for (s32 i = 0; i < 3; i++) {
        if (IsSameNpc(*npc, placeVillagers[i])) {
            if (placePoints[i] >= points) {
                isEntered = false;
            } else {
                RemovePlace(i);
            }
        }
    }
    if (isEntered) {
        isEntered = EnterVillager(npc, &item, points);
    }
    return isEntered;
}

// 0x002EACF4 (name is ours)
void SvInsectConvention::VillagerCatchAtTime(const SvNpcRef* npc, const nn::fnd::DateTimeParameters* date, bool isLimited)
{
    if (npc == NULL) {
        return;
    }
    if (!npc->Func302050()) {
        return;
    }
    const u32 random = GetRandom(1000);
    u32 kind = 0;
    f32 factor = 0.7f;
    if (placePoints[0] < 80) {
        if (random < 10) {
            kind = 3;
        } else if (random - 10 < 10) {
            if (random & 1) {
                kind = 2;
                factor = GetRandomF(0.45f) + factor;
            } else {
                kind = 3;
                factor = GetRandomF(0.4f) + factor;
            }
        } else if (random - 20 < 80) {
            if (random & 1) {
                kind = 1;
                factor = GetRandomF(0.5f) + factor;
            } else {
                kind = 2;
                factor = GetRandomF(0.45f) + factor;
            }
        } else if (random - 100 < 200) {
            if (!(random & 1)) {
                kind = 1;
            }
            factor = GetRandomF(0.5f) + factor;
        } else {
            return;
        }
    } else {
        if (random < 10) {
            kind = (random & 1) ? 5 : 4;
            factor = GetRandomF(0.4f) + factor;
        } else if (random - 10 < 10) {
            kind = 3;
            factor = GetRandomF(0.4f) + factor;
        } else if (random - 20 < 80) {
            if (random & 1) {
                kind = 1;
                factor = GetRandomF(0.5f) + factor;
            } else {
                kind = 2;
                factor = GetRandomF(0.45f) + factor;
            }
        } else if (random - 100 < 200) {
            if (!(random & 1)) {
                kind = 1;
            }
            factor = GetRandomF(0.5f) + factor;
        } else {
            return;
        }
    }
    SvFgName item;
    u8 size;
    f32 sizeFactor;
    ChooseContestInsect(&item, &size, &sizeFactor, kind, date);
    const u16 points = GetPoints(size, sizeFactor, factor);
    if (isLimited) {
        u32 limit = 60;
        if (date->hour < 12) {
            limit = 30;
        } else if (date->hour < 16) {
            limit = 40;
        }
        if (points > limit) {
            return;
        }
    }
    if (placePoints[0] == points || placePoints[1] == points || placePoints[2] == points) {
        return;
    }
    bool isEntered = true;
    for (s32 i = 0; i < 3; i++) {
        if (IsSameNpc(*npc, placeVillagers[i])) {
            if (placePoints[i] >= points) {
                isEntered = false;
            } else {
                RemovePlace(i);
            }
        }
    }
    if (isEntered && EnterVillager(npc, &item, points)) {
        flags |= 8;
    }
}

namespace {
// (the fields of an NPC actor that the Bug-Off reads; AcNpc has no layout yet)
inline u8 GetActorByte9A8(const AcNpc* npc)
{
    return reinterpret_cast<const u8*>(npc)[0x9A8];
}

inline const void* GetActorObject868(const AcNpc* npc)
{
    return reinterpret_cast<const u8*>(npc) + 0x868;
}

inline s32 GetActorNpcIndex(const AcNpc* npc)
{
    s32 index;
    std::memcpy(&index, reinterpret_cast<const u8*>(npc) + 0x1030, sizeof(index));
    return index;
}

// marks the NPCs of the list of BsNpcMgr in order (the actor is free and its object passes Func753588)
// RTTI N47_GLOBAL__N__23_dSvInsectConvention_cpp_5e7668e423KameyamaForeachFunctionE
// vtable 0x0088F724 (vptr 0x0088F72C)
class KameyamaForeachFunction : public BsNpcMgr::NpcForeachFunction
{
public:
    KameyamaForeachFunction() : m_Num(0)
    {
        for (u32 i = 0; i < 10; i++) {
            m_IsMarked[i] = false;
        }
    }

    void Invoke(AcNpc* npc); // 0x0052A294 slot 0x00

    bool m_IsMarked[10]; // 0x04
    s32 m_Num;           // 0x10 the number of NPCs handed in
};

// the result notice of the Bug-Off: the message and the three places with their points (the words of the delegate)
class InsectBbsNotice
{
public:
    InsectBbsNotice()
    {
        for (u32 i = 0; i < 3; i++) {
            ClearPersonalId(&m_Players[i]);
            m_Npcs[i].Func30836C();
            m_Points[i] = -1;
        }
    }

    // the name of the player or villager of each place is the word 2B4/place, the points the number word 4/6/place
    void SetWords(script::Phrase* phrase); // 0x0052A08C

    SvBulletinBoardMessage m_Message; // 0x000
    SvPersonalId m_Players[3];        // 0x1AC
    SvNpcRef m_Npcs[3];               // 0x236
    u32 unk_0x2C8;
    s32 m_Points[3];                  // 0x2CC
};

// the delegate of the words of the result notice (set while the notice is written)
// 0x00AD6374
sead::Delegate1<InsectBbsNotice, script::Phrase*> s_NoticeDelegate;
// the method of the delegate / none
// 0x0088F6F8
void (InsectBbsNotice::*const s_NoticeMethod)(script::Phrase*) = &InsectBbsNotice::SetWords;
// 0x0088F700
void (InsectBbsNotice::*const s_NoNoticeMethod)(script::Phrase*) = NULL;

// (inline) the next Bug-Off from a date: the next Saturday on the day of the event
inline nn::fnd::DateTimeParameters GetNextDay(const nn::fnd::DateTimeParameters* from)
{
    nn::fnd::DateTimeParameters date = *from;
    time::Func308EF0(&date);
    if (event::IsEventOnDate(event::EVENT_ID_BUG_OFF, date, true)) {
        event::AddDays(&date, 7);
    }
    while (date.dayOfWeek != 6) {
        event::AddDays(&date, 1);
    }
    while (!event::IsEventOnDate(event::EVENT_ID_BUG_OFF, date, true)) {
        event::AddDays(&date, 7);
    }
    return date;
}
} // namespace

// (the class is only used through the delegate; name is ours)
// 0x002EB494
nn::fnd::DateTimeParameters SvInsectConventionGetNextDay(const nn::fnd::DateTimeParameters* from)
{
    return GetNextDay(from);
}

// (inline) a villager is picked from the set: first one that may take part, then one of state 1 (else the others are
// removed), then a free villager of the town (-1: none)
inline s32 PickVillager(SvInsectConvention* convention, BitSet32* villagers, bool isFirst, bool check)
{
    BitSet32 set;
    set = *villagers;
    s32 index;
    if (isFirst) {
        for (s32 i = 0; i < 10; i++) {
            if (!convention->CanVillagerTakePart(i, false, false, check)) {
                set.Remove(i);
            }
        }
    }
    if (set.count != 0) {
        index = set.PickRandom();
    } else {
        set = *villagers;
        for (s32 i = 0; i < 10; i++) {
            if (convention->CanVillagerTakePart(i, true, false, false)) {
                set.Add(i);
            } else {
                set.Remove(i);
            }
        }
        if (set.count != 0) {
            index = set.PickRandom();
        } else {
            index = -1;
            for (s32 i = 0; i < 10; i++) {
                SvNpc* npc = static_cast<SvNpc*>(event::Func300928(GetGardenPlus()->data.npcData.villagers.npcs, i));
                if (npc != NULL && FindBirthdayVillager(i) < 0 && Func312888(npc) && !npc->Func11A1E0() &&
                    IsSickVillager(GetGardenPlus()->data.npcData.villagers.npcs, npc)) {
                    index = i;
                    break;
                }
            }
            if (index < 0) {
                return -2;
            }
        }
    }
    *villagers = set;
    return index;
}

// 0x002EB0CC (name is ours)
void SvInsectConvention::AdvanceTime(bool a, bool b, bool c)
{
    if (!(flags & 1) || (flags & 2)) {
        return;
    }
    const nn::fnd::DateTimeParameters now = *time::GetCurrentDate();
    if (!time::SvTimeIsValid(&progressTime)) {
        return;
    }
    nn::fnd::DateTimeParameters step = time::SvTimeToParameters(&progressTime);
    if (!Func2FB6DC(now, step)) {
        return;
    }
    flags &= ~0xC;
    if (!a) {
        nn::fnd::DateTimeParameters first = step;
        Func312848(&first, 0, 0, 30, 0);
        if (now.hour < 18 && !Func2FB6DC(now, first)) {
            return;
        }
        a = true;
    }
    Func312848(&step, 0, 0, 3, 0);
    if (!time::SvTimeIsValid(&endTime)) {
        return;
    }
    const nn::fnd::DateTimeParameters end = time::SvTimeToParameters(&endTime);
    flags |= 4;
    BitSet32 villagers;
    villagers.Init(10, true);
    bool isNext = false;
    while (Func2FB6DC(now, step) && !Func2FB6DC(step, end)) {
        if (a) {
            s32 index = PickVillager(this, &villagers, !isNext, b);
            if (index == -2) {
                index = -1;
            }
            SvGardenPlus* plus = GetGardenPlus();
            SvNpc* npc = static_cast<SvNpc*>(event::Func300928(plus->data.npcData.villagers.npcs, index));
            if (npc != NULL) {
                VillagerCatchAtTime(&npc->npc, &step, c);
            }
            isNext = true;
        }
        Func312848(&step, 0, 0, 3, 0);
    }
    time::SvTimeSetNow(&progressTime);
}

// 0x002EB558 (name is ours)
void SvInsectConvention::Clear(bool isReset)
{
    flags &= 0x70;
    Func10F514(GetGardenData()->GetNpcData()->villagers.npcs);
    time::SvTimeClear(&progressTime);
    time::SvTimeClear(&startTime);
    time::SvTimeClear(&endTime);
    ClearPersonalId(&placePlayers[0]);
    ClearPersonalId(&placePlayers[1]);
    ClearPersonalId(&placePlayers[2]);
    placeVillagers[0].Func30836C();
    placeVillagers[1].Func30836C();
    placeVillagers[2].Func30836C();
    placePoints[0] = 0;
    placePoints[1] = 0;
    placePoints[2] = 0;
    placeInsects[0] = SvFgName::s_Empty;
    placeInsects[1] = SvFgName::s_Empty;
    placeInsects[2] = SvFgName::s_Empty;
    SvPlayerData* players = &GetGardenData()->players;
    for (u32 i = 0; i < 4; i++) {
        SvPlayer* player = players->Get(static_cast<u8>(i));
        if (player != NULL) {
            player->specialMail.unk_0x42 = 0;
            if (isReset) {
                reinterpret_cast<u8&>(player->specialMail.natLetter) &= ~7;
            }
            reinterpret_cast<u8&>(player->specialMail.natLetter) &= ~8;
        }
    }
}

// 0x002EB680 (name is ours)
void SvInsectConvention::Start()
{
    if (!event::IsActive(event::EVENT_ID_BUG_OFF)) {
        return;
    }
    flags |= 1;
    nn::fnd::DateTimeParameters start;
    event::GetStartDate(event::EVENT_ID_BUG_OFF, &start);
    nn::fnd::DateTimeParameters end;
    event::GetEndDate(event::EVENT_ID_BUG_OFF, &end);
    Func312848(&start, 0, 3, 0, 0);
    Func312848(&end, 0, -4, 0, 0);
    time::SvTimeSet(&progressTime, start);
    time::SvTimeSet(&startTime, start);
    time::SvTimeSet(&endTime, end);
    if ((flags >> 4) == 0) {
        const u32 random = GetRandom(2) + 1;
        flags = (flags & 0x8F) | ((random << 4) & 0x70);
    }
    BitSet32 villagers;
    villagers.Init(10, true);
    bool isNext = false;
    while (!placeVillagers[2].Func302050()) {
        const s32 index = PickVillager(this, &villagers, !isNext, false);
        if (index < 0) {
            return;
        }
        villagers.Remove(index);
        SvGardenPlus* plus = GetGardenPlus();
        SvNpc* npc = static_cast<SvNpc*>(event::Func300928(plus->data.npcData.villagers.npcs, index));
        if (npc != NULL && !VillagerCatch(&npc->npc)) {
            villagers.Add(index);
        }
        isNext = true;
    }
}

// 0x002EB97C (name is ours)
bool SvInsectConvention::CanVillagerTakePart(s32 index, bool a, bool b, bool c)
{
    (void)b;
    if (static_cast<u32>(index) >= 10) {
        return false;
    }
    SvNpc* npc = static_cast<SvNpc*>(event::Func300928(GetGardenPlus()->data.npcData.villagers.npcs, index));
    if (npc == NULL) {
        return false;
    }
    if (a) {
        if (npc->unk_0x250E != 1 || FindBirthdayVillager(index) >= 0 || npc->unk_0x250F == 3) {
            return false;
        }
    } else if (npc->unk_0x250F == 3 || npc->unk_0x250E != 0) {
        return false;
    }
    if (IsSickVillager(GetGardenPlus()->data.npcData.villagers.npcs, npc) || npc->Func11A1E0() || !Func312888(npc)) {
        return false;
    }
    if (!c) {
        return true;
    }
    KameyamaForeachFunction func;
    BsNpcMgr* mgr = BsNpcMgr::s_pInstance;
    if (mgr == NULL) {
        return false;
    }
    for (AcNpc** actor = mgr->m_Npcs.first; actor != mgr->m_Npcs.last; actor++) {
        if (*actor != NULL) {
            func.Invoke(*actor);
        }
    }
    for (s32 i = 0; i < func.m_Num; i++) {
        if (i < 10 && func.m_IsMarked[i]) {
            if (static_cast<u32>(i) >= mgr->GetNpcNum()) {
                return true;
            }
            AcNpc* actor = mgr->m_Npcs.first[i];
            if (actor == NULL || GetActorNpcIndex(actor) == index) {
                return true;
            }
        }
    }
    return false;
}

// 0x002EBB9C (name is ours)
void SvInsectConvention::GivePrizes(s32 value)
{
    const nn::fnd::DateTimeParameters today = time::GetGameDate();
    if (time::SvTimeIsValid(&startTime)) {
        const nn::fnd::DateTimeParameters start = time::SvTimeToParameters(&startTime);
        if (!event::Func314104(start, today)) {
            for (u32 i = 0; i < 3; i++) {
                if (placePlayers[i].IsValid()) {
                    SvPlayerData* players = &GetGardenPlus()->data.players;
                    SvPlayer* found = players->Find(&placePlayers[i].playerData);
                    SvPlayer* player = SvGetPlayer(static_cast<PlayerSaveNumber>(players->GetIndex(found)));
                    if (!(flags & 2) && player != NULL) {
                        reinterpret_cast<u8&>(player->specialMail.natLetter) |= 1 << i;
                    }
                }
            }
        }
    }
    if (value <= 0) {
        return;
    }
    SvPlayerData* players = &GetGardenData()->players;
    for (u32 p = 0; p < 4; p++) {
        SvPlayer* player = players->Get(static_cast<u8>(p));
        if (player == NULL) {
            continue;
        }
        for (u32 i = 0; i < 3; i++) {
            const u8 bit = 1 << i;
            if (!(reinterpret_cast<const u8&>(player->specialMail.natLetter) & bit)) {
                continue;
            }
            SvMail mail;
            SvFgName paper(item::KIND_PAPER, 16);
            SvFgName::Name prize = SvFgName::NAME_EMPTY;
            if (i == 0) {
                prize = SvFgName::NAME_GOLD_BUG_TROPHY;
            } else if (i == 1) {
                prize = SvFgName::NAME_SILVER_BUG_TROPHY;
            } else if (i == 2) {
                prize = SvFgName::NAME_BRONZE_BUG_TROPHY;
            }
            if (mail.Func306374("Mail_SP_Kameyama", i + 1, &player->playerInfo, &paper, 17, NULL)) {
                mail.Func769154(SvFgName(static_cast<SvFgName::ID>(prize)), 0);
                if (mail.Func2FF418(1, 1, NULL)) {
                    reinterpret_cast<u8&>(player->specialMail.natLetter) &= ~bit;
                }
            }
        }
    }
}

// 0x002EBDFC (name is ours)
void SvInsectConvention::PostResultNotice()
{
    if (!time::SvTimeIsValid(&endTime)) {
        return;
    }
    const nn::fnd::DateTimeParameters now = *time::GetCurrentDate();
    nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&endTime);
    time::Func30A5AC(&date, 0, 3, 0, 0);
    if (Func2FB6DC(date, now)) {
        return;
    }
    flags |= 0x80;
    SvBulletinBoard* board = &GetGardenData()->townData.bulletinBoard;
    InsectBbsNotice notice;
    for (u32 i = 0; i < 3; i++) {
        if (placePlayers[i].IsValid()) {
            netgame::AssignPersonalId(&notice.m_Players[i], &placePlayers[i]);
        } else if (placeVillagers[i].Func302050()) {
            Func6148BC(&notice.m_Npcs[i], &placeVillagers[i]);
        }
        notice.m_Points[i] = placePoints[i];
    }
    s_NoticeDelegate.mObject = &notice;
    s_NoticeDelegate.mMethod = s_NoticeMethod;
    if (notice.m_Message.Func3020CC("BBS_Event", 63, &date, NULL, NULL, &s_NoticeDelegate)) {
        board->Func302120(&notice.m_Message);
    }
    s_NoticeDelegate.mObject = NULL;
    s_NoticeDelegate.mMethod = s_NoNoticeMethod;
}

// 0x002EA2BC (name is ours)
SvStorageDataUnk153FCC90::SvStorageDataUnk153FCC90()
{
    unk_0x0 = 0;
    unk_0x2 = 0;
    unk_0x4 = 0;
    unk_0x5 = 0;
}

// 0x002EA2D4 (name is ours)
void SvStorageDataUnk153FCInsect::Func2EA2D4(u32 index)
{
    SvStorageDataUnk153FCC90* entry = &unk_0xC90[index];
    entry->unk_0x0 = 0;
    entry->unk_0x2 = 0;
    entry->unk_0x4 = 0;
}

// 0x002EA2F4 (name is ours)
void SvStorageDataUnk153FCInsect::Func2EA2F4()
{
    for (u32 i = 0; i < 50; i++) {
        unk_0x8[i].Clear();
    }
    for (u32 i = 0; i < 4; i++) {
        unk_0xC90[i].unk_0x0 = 0;
        unk_0xC90[i].unk_0x2 = 0;
        unk_0xC90[i].unk_0x4 = 0;
    }
    for (u32 i = 0; i < 50; i++) {
        unk_0x968[i].Clear();
    }
    unk_0xC88 = 0;
    unk_0xC8C = 0;
}

// 0x002EA398 (name is ours)
SvStorageDataUnk153FCInsect::SvStorageDataUnk153FCInsect() : unk_0x0(0), unk_0x4(0)
{
    unk_0xC88 = 0;
    unk_0xC8C = 0;
    for (u32 i = 0; i < 50; i++) {
        unk_0x968[i].Clear();
    }
}

namespace {
// 0x0052A08C (name is ours)
void InsectBbsNotice::SetWords(script::Phrase* phrase)
{
    for (u32 i = 0; i < 3; i++) {
        u32 index = 0;
        if (i == 0) {
            index = 0;
        } else if (i == 1) {
            index = 1;
        } else if (i == 2) {
            index = 2;
        }
        if (m_Players[i].IsValid()) {
            script::WordFix<9> name;
            MakePlayerName(&name, m_Players[i].playerData.playerName, m_Players[i].playerData.gender & 1);
            phrase->SetWord2B4(name, index);
        } else if (m_Npcs[i].Func302050()) {
            script::WordFix<9> name;
            Func56E310(&name, &m_Npcs[i]);
            phrase->SetWord2B4(name, index);
        }
        script::WordNumDigit number;
        number.Func312CD4(m_Points[i], 10, 10, 4);
        phrase->SetTag4_6(number, index);
    }
}

// 0x0052A294 slot 0x00 (name is ours)
void KameyamaForeachFunction::Invoke(AcNpc* npc)
{
    if (npc != NULL && GetActorByte9A8(npc) == 0 && Func753588(GetActorObject868(npc))) {
        m_IsMarked[m_Num] = true;
    } else {
        m_IsMarked[m_Num] = false;
    }
    m_Num++;
}
} // namespace

// the instances of the delegate of InsectBbsNotice
// 0x0081471C slot 0x00
template void sead::Delegate1<InsectBbsNotice, script::Phrase*>::invoke(script::Phrase*);
// 0x0082A218 slot 0x04
template sead::IDelegate1<script::Phrase*>* sead::Delegate1<InsectBbsNotice, script::Phrase*>::clone(sead::Heap*) const;

namespace {
// (inline) a character is a digit or a latin letter
inline bool IsAlphanumericChar(s8 c)
{
    return static_cast<u32>(c - '0') <= 9 || static_cast<u32>(c - 'a') <= 25 || static_cast<u32>(c - 'A') <= 25;
}
} // namespace

// 0x002A7578 (name is ours)
void SvStorageDataUnk153FCCA8::Set(const char* text, const SvStorageDataUnk153FCCB8* data, u8 value)
{
    if (IsAlphanumeric16(text)) {
        code.CopyAlphanumeric16(text);
        unk_0x10 = *data;
        unk_0x27 = 1;
        unk_0x26 = value;
    }
}

// 0x002A75E8 (name is ours)
void SvStorageDataUnk153FCCA8::Clear()
{
    code.Clear();
    unk_0x10.Clear();
    unk_0x26 = 0;
    unk_0x27 = 0;
    unk_0x28 = 0;
}

// 0x002A7610 (name is ours)
// (the original calls Clear of code directly: ARMCC has inlined its constructor)
SvStorageDataUnk153FCCA8::SvStorageDataUnk153FCCA8()
{
    unk_0x26 = 0;
    unk_0x27 = 0;
    unk_0x28 = 0;
}

// 0x00615F88 (name is ours)
void SvStorageDataUnk153FC968::CopyAlphanumeric16(const char* src)
{
    u8* dst = unk_0x0;
    for (u32 i = 0; i < 16; i++) {
        const s8 c = src[i];
        if (!IsAlphanumericChar(c)) {
            for (; i < 16; i++) {
                dst[i] = 0;
            }
            return;
        }
        dst[i] = c;
    }
}

// 0x00615FE0
void SvStorageDataUnk153FC968::Clear()
{
    std::memset(unk_0x0, 0, sizeof(unk_0x0));
}

// 0x00615FF8 (name is ours)
SvStorageDataUnk153FC968::SvStorageDataUnk153FC968()
{
    Clear();
}

// 0x0061600C (name is ours)
void SvStorageDataUnk153FCCB8::Clear()
{
    for (u32 i = 0; i < 5; i++) {
        unk_0x0[i] = 0;
    }
    unk_0x14 = 0;
}

// 0x0075EC5C (name is ours)
bool IsAlphanumeric16(const char* text)
{
    for (u32 i = 0; i < 16; i++) {
        if (!IsAlphanumericChar(text[i])) {
            return false;
        }
    }
    return true;
}
