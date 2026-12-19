// The campground of the town (SvCampground, Sv/dSvTown.h; names are ours). The Thumb part (built with -mthumb -mfloat-
// abi=softfp, see CMakeLists.txt).
asm(".eabi_attribute Tag_ABI_VFP_args, 3");

#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Item/item_Api.h"
#include "Npc/dNpcId.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvBbsNotice.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "decomp.h"
#include "event/event_Extern.h"
#include "sead/seadFixedSafeString.h"
#include "stage/stage_Api.h"
#include "time/time_Extern.h"
#include <cstddef>

extern const s32 g_CampgroundWeights[3][8];

namespace {
// (inline) an index 0..7 picked with the weights (7 when the random value lies beyond them)
DECOMP_ALWAYS_INLINE void PickWeighted(u8* out, const s32* weights)
{
    s32 sum = 0;
    for (s32 i = 0; i < 8; i++) {
        sum += weights[i];
    }
    const s32 value = GetRandom(sum);
    s32 limit = 0;
    *out = 7;
    for (u8 i = 0; i < 8; i++) {
        limit += weights[i];
        if (value < limit) {
            *out = i;
            break;
        }
    }
}
} // namespace

// 0x00106994 (name is ours)
void SvCampground::UpdateCampgroundDay()
{
    SvDate* date = &this->date;
    if (date->IsValid() && date->IsSvDateToday(1)) {
        return;
    }
    event::GetTodaySvDate(date, true);
    for (s32 i = 0; i < 2; i++) {
        shopItems[i] = SvFgName::s_Empty;
        isShopItemSold[i] = 0;
    }
    {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_DUMMY_FTR, item::GROUP_CAMPGROUND, false);
        Func30031C(shopItems, 2, &set);
    }

    stage::SetOffset(0, 1);
    campingCars[1] = campingCars[0] = 0xFFFF;
    nn::fnd::DateTimeParameters today;
    time::Func3004A8(&today);
    const char* name = Func75EB24(&GetGardenPlus()->data.townData.unk_0x1AE50, today);
    for (u32 id = NPC_ID_OTHER_FIRST; id < NPC_ID_NOT_FOUND; id++) {
        u32 npcId;
        Func1B6328(&npcId, id);
        sead::FixedSafeString<7> model(sead::SafeStringBase<char>(Func70CBE8(&npcId)));
        model.trim(3);
        if (model.isEqual(sead::SafeStringBase<char>(name))) {
            campingCars[0] = id;
            break;
        }
    }
    Func4DE31C(1);

    PickWeighted(&unk_0x14[0], g_CampgroundWeights[0]);
    PickWeighted(&unk_0x14[1], g_CampgroundWeights[1]);
    PickWeighted(&unk_0x14[2], g_CampgroundWeights[2]);
}

// 0x00106BAC (Thumb) (name is ours)
void SvCampground::Func106BAC()
{
    std::memset(this, 0, sizeof(*this));
    for (s32 i = 0; i < 2; i++) {
        shopItems[i] = SvFgName::s_Empty;
        isShopItemSold[i] = 0;
    }
    unk_0x14[0] = 0;
    unk_0x14[1] = 0;
    date = SvDate();
}
