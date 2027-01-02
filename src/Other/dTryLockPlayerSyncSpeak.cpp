#include "Other/dTryLockPlayerSyncSpeak.h"
#include "Player/dPlayerApi.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Bs/dBsSvMgr.h"
#include "demo/demo_Extern.h"
#include "stage/stage_Api.h"

namespace {
// the object is in state
inline bool IsInState(Unknown976400* object, u32 state)
{
    return object != NULL && object->GetState() == state;
}
} // namespace

// 0x00333084 slot 0x00
bool TryLockPlayerSyncSpeak::Check(u32 /* player */, u32 stage)
{
    bool isBusy;
    if (!IsInState(g_pUnknown976400, 2) && !IsInState(g_pUnknown976404, 2) && !IsInState(g_pUnknown976400, 3) &&
        !IsInState(g_pUnknown976404, 3)) {
        isBusy = false;
    } else {
        isBusy = true;
    }
    AcPlayer* actor = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (stage::GetCurrent() == stage && !isBusy && actor != NULL && Func566AD0()) {
        return true;
    }
    return false;
}
