#include "Bs/dBsGrowUp.h"
#include "Other/dTownMailSend.h"
#include "Player/dPlayerApi.h"
#include "Bs/dBsGrowUpExtern.h"
#include "Audio/bgm/dBgmMgr.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsSvMgr.h"
#include "demo/demo_Api.h"
#include "demo/demo_Extern.h"
#include "fgobj/fgobj_Extern.h"
#include "field/dField.h"
#include "netgame/netgame_Api.h"
#include "Other/dActor.h"
#include "script/dMgr.h"
#include "script/dTalkSystem.h"
#include "Sound/sound_Extern.h"
#include "script/dScriptExtern.h"
#include "stage/dTransitionMgr.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "weather/weather_Api.h"

// (the variables of the file; the update and enter functions of the states are in dBsGrowUpTable.cpp)
// 0x00950364
s8 BsGrowUp::s_LastMinute = -1;
// 0x00950368
BsGrowUp* BsGrowUp::s_pInstance;
// 0x0095036C
BsGrowUp* BsGrowUp::s_pReady;

namespace {

// the hours of the morning announcement (5:00 to 10:59)
const s32 MORNING_FIRST_HOUR = 5;
const u32 MORNING_HOURS = 6;
// the voice of the announcer
const u8 ANNOUNCER_VOICE = 11;
// the last year of the calendar
const s32 LAST_YEAR = 2050;
// the field is updated in the minutes x3 (Func3055A4: % 10)
const s32 FIELD_UPDATE_MINUTE = 3;
// the field of the stage where nothing is updated, the town
const FieldName FIELD_NAME_NO_UPDATE = static_cast<FieldName>(30);
// the kinds of the background (Func6060F8) where the field is not updated
const u8 BG_KIND_NO_UPDATE_1 = 11;
const u8 BG_KIND_NO_UPDATE_2 = 12;
const u8 BG_KIND_NO_UPDATE_3 = 13;
const u8 BG_KIND_NO_UPDATE_4 = 16;
// the bit set in the town data while it rains or snows (Func2FF88C)
const u8 RAIN_BIT = 2;

// the stages the change of the day happens on
DECOMP_ALWAYS_INLINE bool IsGrowUpStage()
{
    return stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) ||
           stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent()) ||
           stage::IsKind(stage::KIND_DOWNTOWN, stage::GetCurrent());
}

} // namespace

// 0x00117344
void BsGrowUp::UpdateTalk()
{
    script::TalkSystem* talk = script::Mgr::s_pInstance->GetTalk();
    if (talk->IsFinished()) {
        talk->ReleaseRecept();
        SetState(STATE_SAVE);
    }
}

// 0x00117370
void BsGrowUp::EnterSave()
{
    BsSvMgr::SetSaveContinueGrowup();
    stage::Transition(stage::NAME_SAVE, 0, 0, 1, 1);
}

// 0x00117388
void BsGrowUp::UpdateDemo()
{
    if (!Func566B88() && !Func566BC0()) {
        SetState(STATE_TALK);
    }
}

// 0x001173A8
void BsGrowUp::EnterTalk()
{
    script::TalkSystem* talk = script::Mgr::s_pInstance->GetTalk();
    talk->SetRecept(&m_Recept);
    talk->Next(true);
}

// 0x001173CC
void BsGrowUp::UpdateWait()
{
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM || netgame::IsMultiPlayer()) {
        return;
    }
    if (stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent()) || !IsGrowUpStage() ||
        stage::IsKind(stage::KIND_SCREEN, stage::GetCurrent())) {
        return;
    }
    SvPlayer* player = Func3091F0(Func3091E4());
    if (player == NULL || !player->playerFlags.finishedFirstDay || player->playerFlags.unk_0x2B_7 ||
        g_Byte0x951155) {
        return;
    }
    if (m_IsLastDay && time::GetCurrentDate()->year == LAST_YEAR) {
        return;
    }
    if (Func316C28(&m_NextDay) >= 0) {
        demo::MakeOrder9();
        return;
    }
    // (the saved time moved: once more against it)
    SvTime saved = GetGardenPlus()->data.townData.savedTime;
    if (!time::SvTimeIsValid(&saved) || m_IsLastDay) {
        return;
    }
    if (Func316C28(&saved) < 0) {
        demo::MakeOrder9();
    }
}

// 0x001174C8
void BsGrowUp::EnterWait()
{
    m_NextDay = GetGardenPlus()->data.townData.savedTime;
    if (!time::SvTimeIsValid(&m_NextDay)) {
        m_NextDay = Func31285C(time::GetCurrentDate());
        time::SvTimeNormalize(&m_NextDay);
    }
    const nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&m_NextDay);
    time::SvTimeAddDays(&m_NextDay, 1);
    m_IsLastDay = Func75A5D8(&m_NextDay, &date) >= 0;
}

// 0x00117538
oml::framework::Result BsGrowUp::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x0011753C
void BsGrowUp::Recept::OnMessage(script::TalkLabel* message)
{
    if (message->HasFile()) {
        return;
    }
    message->SetFile("SYS_Player");
    if (static_cast<u32>(time::GetCurrentDate()->hour - MORNING_FIRST_HOUR) < MORNING_HOURS) {
        message->SetLabel("051"); // "Hello, everyone! It's time to rise and shine!"
    } else {
        message->SetLabel("052"); // "Hello, everyone! Let's see what this day holds for us!"
    }
}

// 0x00117594
// 0x00117588 (deleting dtor)
BsGrowUp::Recept::~Recept()
{
    // (only the base is destroyed)
}

// 0x0011759C
oml::framework::Result BsGrowUp::Initialize()
{
    if (demo::ConsumeFlag1()) {
        SetState(STATE_DEMO);
    } else {
        SetState(STATE_WAIT);
    }
    s_pInstance = this;
    m_IsFieldUpdate = false;
    DeliverLetters();
    s_pReady = this;
    return oml::framework::RESULT_SUCCESS;
}

// 0x001175D4
oml::framework::Result BsGrowUp::Calc()
{
    (this->*s_UpdateFuncs[m_State])();
    UpdateField();
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM ||
        (netgame::IsMultiplePlayer() && netgame::IsHost())) {
        return oml::framework::RESULT_SUCCESS;
    }
    if (demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false) || !stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_SCREEN, stage::GetCurrent())) {
        return oml::framework::RESULT_SUCCESS;
    }
    // (in rain and snow)
    const weather::Weather weather = weather::GetCurrentWeather();
    if (weather == weather::WEATHER_RAIN || weather == weather::WEATHER_HEAVY_RAIN || weather == weather::WEATHER_SNOW ||
        weather == weather::WEATHER_HEAVY_SNOW) {
        Func2FF88C(reinterpret_cast<u8*>(&GetGardenData()->townData.savedTime), RAIN_BIT);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00117674
oml::framework::Result BsGrowUp::Finalize()
{
    s_pReady = NULL;
    demo::ClearFlag0();
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x0011768C
void BsGrowUp::TransitionAfterGrowUp()
{
    audio::bgm::SetGrowUp();
    stage::GetTransitionMgr()->SetReturnParam();
    if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
        TransitionToTownHall();
    } else if (stage::IsKind(stage::KIND_DOWNTOWN, stage::GetCurrent())) {
        TransitionToPostOffice();
    }
}

// 0x001176DA
void BsGrowUp::UpdateNone()
{
    // empty (in the original too)
}

// 0x001176DC
void BsGrowUp::UpdateField()
{
    if (netgame::IsMultiplePlayer() && !netgame::IsHost()) {
        return;
    }
    if (!m_IsFieldUpdate) {
        const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
        if (s_LastMinute != date->minute) {
            s_LastMinute = date->minute;
            if (Func3055A4(date->minute) == FIELD_UPDATE_MINUTE) {
                m_IsFieldUpdate = true;
            }
        }
        if (!m_IsFieldUpdate) {
            return;
        }
    }
    if (demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false) || stage::IsKind(stage::KIND_INCLUDE_SAVE, stage::GetCurrent())) {
        return;
    }
    const FieldName field = GetFieldName(stage::GetCurrent());
    if (field == FIELD_NAME_NO_UPDATE) {
        m_IsFieldUpdate = false;
        return;
    }
    if (field == FIELD_NAME_TOWN) {
        // (not while the player stands on a block of some kinds)
        AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
        if (player == NULL) {
            m_IsFieldUpdate = false;
            return;
        }
        s32 blockX;
        s32 blockZ;
        Func307340(&blockX, &blockZ, reinterpret_cast<const nn::math::VEC3*>(&reinterpret_cast<Actor*>(player)->m_Position));
        Field* town = stage::GetField(FIELD_NAME_TOWN);
        if (town == NULL) {
            m_IsFieldUpdate = false;
            return;
        }
        BgInfo* bg = town->GetBg(blockX, blockZ);
        if (bg == NULL) {
            m_IsFieldUpdate = false;
            return;
        }
        const u8 kind = Func6060F8(bg->GetName());
        if (kind == BG_KIND_NO_UPDATE_1 || kind == BG_KIND_NO_UPDATE_2 || kind == BG_KIND_NO_UPDATE_3 ||
            kind == BG_KIND_NO_UPDATE_4) {
            m_IsFieldUpdate = false;
            return;
        }
    }
    m_IsFieldUpdate = false;
    Func114E28();
}

// 0x001177B8
BsGrowUp::BsGrowUp() : m_State(STATE_WAIT), m_IsFieldUpdate(false), m_IsLastDay(false)
{
}

// 0x00117808
// 0x001177EC (deleting dtor)
BsGrowUp::~BsGrowUp()
{
    // (only the members are destroyed)
}

// 0x0011B526
void BsGrowUp::Recept::GetVoices(sead::CheckedArray<u8, 4>* voices)
{
    (*voices)[0] = ANNOUNCER_VOICE;
}

// 0x00316BF0 (name is ours; a Thumb copy in the shared area)
void BsGrowUp::SetState(u8 state)
{
    const StateFunc enter = s_EnterFuncs[state];
    if (enter != NULL) {
        (this->*enter)();
    }
    m_State = state;
}
