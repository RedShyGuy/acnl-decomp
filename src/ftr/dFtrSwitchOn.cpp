#include "Ac/dAcFtr.h"
#include "ftr/dFtrApi.h"
#include "ftr/ftr_Extern.h"
#include "script/dScriptExtern.h"
#include "Sound/dSoundMgr.h"
#include "stage/stage_Api.h"

// Switching the gyroids and the theremins of a room (names are ours): the furniture actor at the unit is switched off
// when it is on; otherwise, when as many of its kind are on as may play at once, a random one of them is switched off
// first, then it is switched on (the music state 1).

namespace {

// the theremins that may be on at once
DECOMP_ALWAYS_INLINE u32 GetMaxThereminOn()
{
    return 3;
}

DECOMP_ALWAYS_INLINE void SwitchFtr(stage::Name stage, s32 x, s32 z, u8 layer, bool isSend, bool (*filter)(AcFtr*),
                                    u32 (*getMaxOn)())
{
    if (stage != stage::GetCurrent() || !stage::IsKind(stage::KIND_INDOOR, stage)) {
        return;
    }
    AcFtr* ftr = ftr::g_UnitMap.GetActor(x, z, layer);
    if (ftr == NULL) {
        return;
    }
    if (ftr->IsOn()) {
        ftr::SetFtrMusicStateAt(x, z, layer, 0, 0, static_cast<u64>(-1), static_cast<u64>(-1), isSend);
        return;
    }
    if (ftr::CountFtr(filter, true) >= getMaxOn()) {
        const bool keepPrevious = false;
        const u32 onNum = ftr::CountFtr(filter, true);
        if (onNum != 0) {
            const u32 pick = GetRandom(onNum);
            u32 n = 0;
            const u32 num = stage::GetMaxFurniture(stage::GetCurrent());
            for (u32 i = 0; i < num; i++) {
                AcFtr* other = ftr::g_FtrActors.At(i);
                if (other == NULL) {
                    continue;
                }
                if (filter != NULL && !filter(other)) {
                    continue;
                }
                if (!other->IsOn()) {
                    continue;
                }
                if (n != pick) {
                    n++;
                    continue;
                }
                other->SetLightOn(false, keepPrevious);
                ftr::SetFtrMusicState(other, 0, static_cast<u64>(-1), isSend);
                break;
            }
        }
    }
    ftr::SetFtrMusicStateAt(x, z, layer, 1, 1, static_cast<u64>(-1), static_cast<u64>(-1), isSend);
}

// the gyroids that may play at once
DECOMP_ALWAYS_INLINE u32 GetMaxHaniwaOn()
{
    return SoundMgr::SGetHaniwaPlayableCount();
}

} // namespace

// 0x0017D864 (name is ours)
void ftr::SwitchFtrHaniwa(stage::Name stage, s32 x, s32 z, u8 layer, bool isSend)
{
    SwitchFtr(stage, x, z, layer, isSend, &AcFtr::IsFtrHaniwa, &GetMaxHaniwaOn);
}

// 0x00180200 (name is ours)
void ftr::SwitchFtrTheremin(stage::Name stage, s32 x, s32 z, u8 layer, bool isSend)
{
    SwitchFtr(stage, x, z, layer, isSend, &AcFtr::IsFtrTheremin, &GetMaxThereminOn);
}
