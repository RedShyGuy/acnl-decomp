#include "Other/dHelpers2F.h"

#include <string.h>

#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsSvDemo.h"
#include "Item/item_Api.h"
#include "Npc/dNpcFeeling.h"
#include "Other/dMailLoadAdapt.h"
#include "Other/dTownMailSend.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvDayChange.h"
#include "Sv/dSvFgBlock.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvProcExtern.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Sv/dSvTown.h"
#include "Sv/dSvTownFlags.h"
#include "Sv/dSvTownTune.h"
#include "event/event_Extern.h"
#include "fgobj/fgobj_Extern.h"
#include "field/dFdInfo.h"
#include "field/dFieldAttribute.h"
#include "field/field_Extern.h"
#include "math/dRandom.h"
#include "netgame/netgame_Api.h"
#include "nn/fnd/fnd_DateTime.h"
#include "nn/fnd/fnd_TimeSpan.h"
#include "script/dScriptExtern.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"

// 0x00A85270
UnknownA85270 g_UnknownA85270;
// 0x00A83C58
NpcNmlRecord g_NpcNmlRecords[10];
// 0x00A84348
sead::CheckedArray<u16, 11> g_UnknownA84348;
// 0x00A84388
s32 g_UnknownA84388;
// 0x00A8439F
u8 g_UnknownA8439F;
// (a random value 0..12 of the villager manager, Func51DE78)
// 0x00A8438C
s32 g_UnknownA8438C;

// 0x002FAE94 (name is ours)
void Func2FAE94(u32* word, u32 value)
{
    *word = value;
}

// 0x002FBA30 (name is ours)
bool IsDayChangeWhilePlaying()
{
    return g_IsDayChangeWhilePlaying;
}

// 0x002FC0D0 (name is ours)
UnknownA85270* Func2FC0D0()
{
    return &g_UnknownA85270;
}

// 0x002FC0DC (name is ours)
void Func2FC0DC(UnknownA85270* object)
{
    object->isSaharahWaiting = 0;
    object->isSaharahRedecorating = 0;
    object->isSaharahInHouse = 0;
    for (u32 i = 0; i < sizeof(object->unk_0x4); i++) {
        object->unk_0x4[i] = 0;
    }
    object->unk_0xA = 0;
    for (u32 i = 0; i < sizeof(object->unk_0xC); i++) {
        object->unk_0xC[i] = 0;
    }
    object->bingoDrawnIndex = 0xFF;
    object->isBingoNumberDrawn = 0;
    object->unk_0x13 = 0;
    object->isLyleVipAsked = 0;
    object->isMaikoFollowing = 0;
    ClearPersonalId(&object->unk_0x16);
    object->unk_0x44 = 0xFF;
    object->unk_0x48 = -1;
    object->unk_0x4C = -1;
}

// 0x002FE4A0 (name is ours)
NpcNmlRecord* Func2FE4A0(s32 index)
{
    if (static_cast<u32>(index) < 10) {
        return &g_NpcNmlRecords[index];
    }
    return NULL;
}

// 0x002FE510 (name is ours)
u32 Func2FE510(const void* npc)
{
    const u32 personality = static_cast<const SvNpcRef*>(npc)->villagerPersonality;
    if (personality >= 8) {
        return 0;
    }
    return personality;
}

// 0x002FE520 (name is ours)
void Func2FE520(s32 index)
{
    g_UnknownA84388 = index;
}
