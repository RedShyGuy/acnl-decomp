#include "Other/dHelpers31.h"
#include "field/field_Extern.h"
#include "Sv/dSvFgBlock.h"
#include "Sv/dSvNpcDay.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Sv/dSvFgName.h"
#include "time/time_Extern.h"
#include "Sv/dSvNpcMove.h"
#include "Sv/dSvProcExtern.h"
#include "Npc/dNpcNetPacketMgr.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvNpcSickness.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Bs/dBsSvDemo.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Npc/dNpcFeeling.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvNpcRequests.h"
#include "field/dStrcMap.h"
#include "Npc/dNpcVillager.h"
#include "Other/dHelpers2F.h"
#include "Other/dHelpers30.h"
#include "Other/dTicketList.h"
#include "event/event_Extern.h"
#include "netgame/dSaveBlock.h"
#include "script/dStrCommonLabel.h"
#include "script/dStrMgr.h"
#include "script/dWordPtrSv.h"
#include "time/time_Api.h"
#include <string.h>

// Thumb game helpers of the area 0x30B000..0x316000 (names are ours unless noted).

#include "Bs/dBsGrowUpExtern.h"

// ---- (dSvNpcMove) helpers of the move-in chain ----

#include "time/time_Extern.h"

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
