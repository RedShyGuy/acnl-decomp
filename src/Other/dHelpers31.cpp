#include "Other/dHelpers31.h"
#include "Bs/dBsFtrMgrExtern.h"

#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsSvDemo.h"
#include "Item/item_Api.h"
#include "Npc/dNpcFeeling.h"
#include "Other/dMailLoadAdapt.h"
#include "Sv/dSvMail.h"
#include "sead/seadIDelegate1.h"
#include "script/dPhrase.h"
#include "script/dMailPhrase.h"
#include "Sound/sound_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPersonalId.h"
#include "event/event_Extern.h"
#include "Other/dHelpers2F.h"
#include "sead/seadCheckedArray.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvPlayerActivity.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "event/dEventBase.h"
#include "event/event_Api.h"
#include "netgame/dGameFunctions.h"
#include "netgame/netgame_Api.h"
#include "netgame/dPacketId.h"
#include "field/field_Extern.h"
#include "ftr/dRemakeTexLoader.h"
#include "Bank/bank_Extern.h"
#include "Sv/dSvMyDesign.h"
#include "script/dNumberFormat.h"
#include "script/dWordNumDigit.h"
#include "Other/dAddressBook.h"
#include "Sv/dSvTown.h"
#include "field/dFieldGrowth.h"
#include <string.h>
#include "Sv/dSvInsectConventionExtern.h"
#include "Bs/dBsGrowUpExtern.h"
#include "script/dScriptExtern.h"
#include "Npc/dNpcLetterPaper.h"
#include "Ac/dAcNpcNml_TalkRcpt.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Npc/dNpcVillager.h"
#include "Other/dHelpers30.h"
#include "Sv/dSvNpcDay.h"
#include "Sv/dSvNpcMove.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "time/time_Api.h"
#include "Sv/dSvNpcMove.h"
#include "Npc/dNpcVillager.h"
#include "math/dRandom.h"
#include "stage/stage_Extern.h"
#include "Npc/dNpcId.h"
#include "time/time_Extern.h"
#include "Other/dHelpers30.h"

// 0x00A83B90
UnknownA83B90 g_UnknownA83B90;

// 0x0030B458 (name is ours)
void Func30B458(u32 value)
{
    Func51EE80(&g_UnknownA83B90, value);
}

// 0x0030BA74 (name is ours)
u8 Func30BA74()
{
    if (netgame::GetNetgameType() != netgame::TYPE_DREAM) {
        for (event::EventBase* event = event::s_pActiveEvents; event != NULL; event = event->m_pNext) {
            if ((event->m_Info.kind & 3) == 1) {
                return event->m_Info.id;
            }
        }
    }
    return event::EVENT_ID_NONE;
}

// 0x0030F88C (name is ours)
s32 CountBits33(const u8* bits, u32 value)
{
    s32 count = 0;
    for (u32 i = 0; i < 33; i++) {
        u32 bit = i < 33 ? (bits[i >> 3] >> (i & 7)) & 1 : 0;
        if (bit == value) {
            count++;
        }
    }
    return count;
}

// 0x0030FCCC (name is ours)
s32 Func30FCCC()
{
    for (s32 i = 0; i < 10; i++) {
        const NpcNmlRecord* record = i < 10 ? &g_NpcNmlRecords[i] : NULL;
        if (record != NULL && (record->unk_0x44 & 0x20)) {
            return i;
        }
    }
    return -1;
}

// 0x00312604 (name is ours)
char16 (&GetNpcCatchphrase(SvNpc* npc))[11]
{
    return npc->catchphrase;
}

// 0x0030DC88 (name is ours)
void Func30DC88()
{
    Func51F95C(&g_UnknownA83B90);
}

// 0x0030EBD0 (name is ours)
bool IsBit33(const u8* bits, u32 bit)
{
    if (bit >= 33) {
        return false;
    }
    return (bits[bit >> 3] >> (bit & 7)) & 1;
}

// 0x0030ECC4 (name is ours)
void SetBit33(u8* bits, u32 bit)
{
    if (bit < 33) {
        bits[bit >> 3] |= 1 << (bit & 7);
    }
}

// a date of the villager manager of the game (0x00A83B90 +0x7E8)
// 0x00A84378
nn::fnd::DateTimeParameters g_UnknownA84378;

// 0x0031055C (name is ours)
void Func31055C()
{
    g_UnknownA84378 = *time::GetCurrentDate();
}

// 0x003121E8 (name is ours)
void Func3121E8(ItemBytes* out, u8 a, const SvFgName* item, u8 b)
{
    out->id = item->GetFgNameId();
    out->a = a;
    out->b = b;
}

namespace {
// the value of each structure below STRUCTURE_EMPTY_SPACE (Func314A90; it lies behind s_Func3149CCValues of dAddressBook)
// 0x0088D62E
const s8 s_Func314A90Values[STRUCTURE_EMPTY_SPACE] = {
    1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 5, 5, 0,
    -35, -35, -35, -35, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    0, 1, 1, 1, -5, 0, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2,
    2, 2, 2, 2, 1, 0, 3, 1, 1, 1, 1, 2, 1, 1, 2, 1,
    1, 1, 1, 0, 1, 1, 1, 0, 0, 1, 2, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 0, 1, 2, 1, 1, 2,
    1, 1, 1, 1, 1, 1, 0, 0, 0, 1, -1, -1,
};
} // namespace

// 0x00314A90 (name is ours)
s8 Func314A90(u8 structure)
{
    if (structure < STRUCTURE_EMPTY_SPACE) {
        return s_Func314A90Values[structure];
    }
    return 0;
}

// ---- (dSvNpcDay) helpers of the daily update of the villagers ----

#include "script/dScriptExtern.h"
#include "Npc/dNpcLetterPaper.h"
#include "Ac/dAcNpcNml_TalkRcpt.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Npc/dNpcVillager.h"
#include "Other/dHelpers30.h"
#include "Sv/dSvNpcDay.h"
#include "Sv/dSvNpcMove.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Sv/dSvFgBlock.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvProcExtern.h"
#include "Npc/dNpcNetPacketMgr.h"
#include "Sv/dSvNpcSickness.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvNpcRequests.h"
#include "field/dStrcMap.h"
#include "Other/dTicketList.h"
#include "netgame/dSaveBlock.h"
#include "script/dStrCommonLabel.h"
#include "script/dStrMgr.h"
#include "script/dWordPtrSv.h"

// ---- (dSvNpcMove) helpers of the move-in chain ----

// the functions that give a random villager of a set a state of the day (Func3104EC calls them in a random order)
// (pointers to members of SvNpc, called on the villager array; in .data)
// 0x0095D264
void (SvNpc::*g_NpcDayStateFuncs[NPC_DAY_STATE_FUNC_NUM])(BitSet32* villagers) = {
    &SvNpc::Func10DA40, &SvNpc::Func10DA74, &SvNpc::Func10D574, &SvNpc::Func10ED9C,
    &SvNpc::Func10E59C, &SvNpc::Func10DEE4, &SvNpc::Func10DAF4,
};

// ---- the turnip prices of the week (SvTownShops::turnipPrices, SvTurnipPrices in Sv/dSvTown.h) ----

// the Thumb part of the file
#pragma thumb

// ---- (dSvNpcDay) helpers of the daily update of the villagers ----

// 0x00314B00 (name is ours; no caller in code.bin)
// the filter is true for one of the items of the town map (the 4 x 5 acre blocks of 16 x 16 items)
bool AnyTownFgItem(bool (*filter)(SvFgName* item))
{
    SvTownMap* map = &GetGardenData()->townData.townMap;
    for (s32 z = 0; z < 4; z++) {
        for (s32 x = 0; x < 5; x++) {
            SvFgBlock* block = map->Func2FAECC(x, z);
            if (block == NULL) {
                continue;
            }
            SvFgName* item = block->GetFg(0, 0);
            for (s32 i = 0; i < 16; i++) {
                for (s32 j = 0; j < 16; j++) {
                    if (filter(item)) {
                        return true;
                    }
                    item++;
                }
            }
        }
    }
    return false;
}

#pragma arm
