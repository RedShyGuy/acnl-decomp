#include "Bs/dBsTourMgr.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Audio/bgm/dBgmMgr.h"
#include "Bs/dBsStrcMgr.h"
#include "Bs/dBsTourMgrExtern.h"
#include "isfactory/isfactory_Api.h"
#include "netgame/dGameFunctions.h"
#include "netgame/dNetGameMgr.h"
#include "netgame/netgame_Api.h"
#include "Other/dTourData.h"
#include "Other/dTourResult.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "Sound/sound_Extern.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "time/time_Api.h"

// 0x00951800
u8 BsTourMgr::s_State = STATE_NONE;
// 0x00951801
bool BsTourMgr::s_IsTimeWarned = false;
// 0x00951804
BsTourMgr* BsTourMgr::s_pInstance = NULL;

namespace {

// the seconds of the tour in which the music speeds up
const s32 TIME_WARNING_SECONDS = 30;

// the hide-and-seek tour (ModuleTour)
DECOMP_ALWAYS_INLINE bool IsHideAndSeek(const TourData* data)
{
    return GetTourType(data->m_Tour) == isfactory::TOUR_TYPE_HIDE_AND_SEEK;
}

// the timer of the tour runs
DECOMP_ALWAYS_INLINE bool IsTourTimerRunning()
{
    return BsTimeBelWindow::s_State.mode == BsTimeBelWindow::MODE_TOUR && !BsTimeBelWindow::s_State.isEnded;
}

} // namespace

// 0x006E13E0
u8 BsTourMgr::GetState()
{
    return s_State;
}

// 0x006E13F0
void BsTourMgr::Reset()
{
    netgame::Func114828();
    SetState(STATE_NONE);
}

// 0x006E1404
void BsTourMgr::SetState(State state)
{
    s_State = state;
    TourData* data = TourData::s_pInstance;
    switch (state) {
    case STATE_START:
        time::SetIslandOffset(Func76F744(&data->m_Seed));
        if (IsHideAndSeek(TourData::s_pInstance)) {
            Func150440(&g_ModuleTourHideAndSeekState);
        }
        env::RequestUpdate();
        BsStrcMgr::ClearUnknown998C70Head();
        s_IsTimeWarned = false;
        break;
    case STATE_UNKNOWN_3:
        BsTimeBelWindow::StartTour(data->m_Unknown1E);
        break;
    case STATE_PLAY:
        if (IsHideAndSeek(data)) {
            g_ModuleTourHideAndSeekState.state = 1;
        }
        break;
    case STATE_FINISH:
        audio::bgm::GetFieldMusic()->StopIslandGame();
        SoundMgr::PlaySound(SE_SYS_TOUR_GAME_FINISH, 0.0f);
        if (IsHideAndSeek(TourData::s_pInstance)) {
            g_ModuleTourHideAndSeekState.state = 2;
        }
        break;
    default:
        break;
    }
}

// 0x006E1510
u8 BsTourMgr::GetPlayerNum()
{
    u8 num = 1;
    if (netgame::IsMultiplePlayer()) {
        num = netgame::GetPlayerCount();
    }
    return num;
}

// 0x006E1534
oml::framework::Result BsTourMgr::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x006E153C
oml::framework::Result BsTourMgr::Initialize()
{
    s_pInstance = this;
    return oml::framework::RESULT_SUCCESS;
}

// 0x006E1550
void BsTourMgr::SetStateUnknown1()
{
    SetState(STATE_UNKNOWN_1);
}

// 0x006E1558
oml::framework::Result BsTourMgr::Calc()
{
    switch (s_State) {
    case STATE_UNKNOWN_3:
        if (IsTourTimerRunning()) {
            SetState(STATE_PLAY);
        }
        break;
    case STATE_PLAY:
        if (TourResult::s_pInstance->m_FinishTime > 0) {
            BsTimeBelWindow::FinishTour();
            SetState(STATE_FINISH);
        } else if (!IsTourTimerRunning()) {
            SetState(STATE_FINISH);
        } else if (!s_IsTimeWarned && BsTimeBelWindow::GetTourSeconds() <= TIME_WARNING_SECONDS) {
            s_IsTimeWarned = true;
            audio::bgm::GetFieldMusic()->SpeedUpIslandGame();
        }
        break;
    case STATE_FINISH:
        if (!IsTourTimerRunning() && netgame::IsHost() && netgame::RequestLock4()) {
            SetState(STATE_UNKNOWN_6);
        }
        break;
    default:
        break;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x006E1664
oml::framework::Result BsTourMgr::Finalize()
{
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x006E167C
bool IsTourStage()
{
    return stage::IsKind(stage::KIND_TOUR, stage::GetCurrent()) ||
           stage::IsKind(stage::KIND_ISLAND_HUT, stage::GetCurrent());
}

// 0x006E16B8
BsTourMgr::BsTourMgr()
{
    // empty (in the original too)
}

// 0x006E16E0
// 0x006E16D0 (deleting dtor)
BsTourMgr::~BsTourMgr()
{
    // empty (in the original too)
}
