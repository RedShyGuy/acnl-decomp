#include "Player/dPlayerSimpleMessage.h"
#include "Player/dPlayerApi.h"

#include "Audio/bgm/dBgmMgr.h"
#include "Bs/dBsDemoCancelMgr.h"
#include "demo/demo_Api.h"
#include "Audio/bgm/dBgmTrackMixer.h"
#include "Player/player_Extern.h"
#include "script/dChoiceStandard.h"
#include "script/dITalkRecept.h"
#include "script/dMgr.h"
#include "script/dStrMgr.h"
#include "script/dTalkSystem.h"
#include "script/dWordFix.h"
#include "script/dWordNumDigit.h"
#include "script/dWordRes.h"
#include "Sound/sound_Extern.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvPlayer.h"

#include <string.h>

namespace {
// the jump mode of the talk for the next number
const u8 JUMP_MODE = 3;
// the frames of the timer of the talk
const s32 TALK_TIMER = 180;
// the open sound of the talk for the messages of SYS_Error
const u8 ERROR_OPEN_SOUND = 2;
} // namespace

// 0x002FC1DC (name is ours)
PlayerSimpleMessage::PlayerSimpleMessage()
    : m_PageIndex(0), m_Fanfare(FANFARE_NONE)
{
    for (s32 i = 0; i < PAGE_NUM; i++) {
        m_PageNumbers[i] = -1;
    }
    Reset();
}

// 0x002FCD28 slot 0x00 | slot vf_0x00 of script::ITalkRecept
// 0x002FCD04 (deleting dtor)
PlayerSimpleMessage::~PlayerSimpleMessage()
{
    // (only the members are destroyed)
}

// 0x002FABC0 (name is ours)
void PlayerSimpleMessage::Reset()
{
    m_File.clear();
    m_IsActive = false;
    m_IsMixRequested = false;
    m_IsMixAdded = false;
    m_Unknown79_3 = false;
    m_IsEndCallRequested = false;
    m_IsTimerRequested = false;
    m_IsTimerSet = false;
    m_Unknown79_7 = false;
    m_BeginNumber = -1;
    m_LastNumber = -1;
    m_Number = -1;
    for (s32 i = PAGE_NUM - 1; i >= 0; i--)
    {
        m_PageNumbers[i] = -1;
    }
    m_PageIndex = 0;
    for (s32 i = 0; i < CHOICE_NUM; i++)
    {
        m_ChoiceNumbers[i] = -1;
    }
    m_Choice = -1;
    m_Item = SvFgName::s_Empty;
    m_Value = 0;
}

// 0x002FB438 (name is ours)
void PlayerSimpleMessage::Update()
{
    if (m_IsActive)
    {
        script::TalkSystem* talk = script::Mgr::s_pInstance->m_pTalk;
        if (m_IsTimerRequested && talk != NULL)
        {
            m_IsTimerRequested = false;
            if (!m_IsTimerSet)
            {
                m_IsTimerSet = true;
                talk->SetTimer(TALK_TIMER, true);
            }
        }
        if (talk->IsFinished())
        {
            talk->ReleaseRecept();
            m_IsActive = false;
            m_IsEndCallRequested = false;
            m_BeginNumber = -1;
            m_LastNumber = -1;
            m_Number = -1;
            for (s32 i = PAGE_NUM - 1; i >= 0; i--)
            {
                m_PageNumbers[i] = -1;
            }
            m_PageIndex = 0;
            m_Item = SvFgName::s_Empty;
            m_Value = 0;
            ReleaseMix();
        }
    }

    if (!m_IsActive && m_Number >= 0)
    {
        if (m_Fanfare != FANFARE_NONE)
        {
            switch (m_Fanfare)
            {
            case FANFARE_GET_1:
            case FANFARE_GET_2:
                audio::bgm::GetFieldMusic()->StartFanfareGet(0);
                break;
            case FANFARE_COMPLETE:
                audio::bgm::GetFieldMusic()->SetCompleteDelay(0);
                break;
            case FANFARE_SHOBON:
                audio::bgm::GetFieldMusic()->SetShobonLoopDelay(s_ShobonLoopDelay);
                break;
            }
            m_Fanfare = FANFARE_NONE;
        }
        Func5C22B4(false);
        script::TalkSystem* talk = script::Mgr::s_pInstance->m_pTalk;
        const char* error = "SYS_Error";
        if (std::strncmp(m_File.getCString(), error, std::strlen(error)) == 0)
        {
            talk->SetOpenSound(ERROR_OPEN_SOUND);
        }
        talk->SetRecept(this);
        m_pOwner->Next(true);
        m_IsActive = true;
        m_Unknown79_3 = true;
        m_IsTimerRequested = false;
        m_IsTimerSet = false;
        m_BeginNumber = m_Number;
        m_LastNumber = m_Number;
        if (m_IsMixRequested)
        {
            if (!m_IsMixAdded)
            {
                audio::bgm::GetTrackMixer()->AddMix(audio::bgm::TrackMixer::MIX_UNKNOWN_36);
                m_IsMixAdded = true;
            }
            m_IsMixRequested = false;
        }
    }
}

// 0x002FC154 (name is ours)
void PlayerSimpleMessage::ReleaseMix()
{
    if (m_IsMixAdded)
    {
        audio::bgm::GetTrackMixer()->RemoveMix(audio::bgm::TrackMixer::MIX_UNKNOWN_36);
        m_IsMixAdded = false;
        m_IsMixRequested = false;
    }
}

// 0x002FADE4 slot 0x08
void PlayerSimpleMessage::GetNumber(script::WordNumDigit* number, s32 digits, u32 index)
{
    if (index == 0)
    {
        number->Func5E3D70(m_Value, digits);
    }
}

// 0x002FBCB4 (name is ours)
bool PlayerSimpleMessage::Request(bool addMix, const char* file, s32 pageNumber0, s32 pageNumber1, s32 pageNumber2,
                                  s32 pageNumber3, s32 pageNumber4, u32 pageIndex, SvFgName item, s32 value,
                                  s32 choiceNumber0, s32 choiceNumber1, s32 choiceNumber2, s32 choiceNumber3)
{
    const s32 pageNumbers[PAGE_NUM] = {pageNumber0, pageNumber1, pageNumber2, pageNumber3, pageNumber4};
    if (m_IsActive || m_Number >= 0 || pageIndex >= PAGE_NUM || pageNumbers[pageIndex % PAGE_NUM] < 0) {
        return false;
    }
    m_IsMixRequested = addMix;
    m_File.format("%s", file);
    m_BeginNumber = -1;
    m_Number = pageIndex < PAGE_NUM ? pageNumbers[pageIndex % PAGE_NUM] : -1;
    m_Choice = -1;
    for (s32 i = 0; i < PAGE_NUM; i++) {
        m_PageNumbers[i] = pageNumbers[i];
    }
    m_PageIndex = pageIndex;
    m_ChoiceNumbers[0] = choiceNumber0;
    m_ChoiceNumbers[1] = choiceNumber1;
    m_ChoiceNumbers[2] = choiceNumber2;
    m_ChoiceNumbers[3] = choiceNumber3;
    m_IsActive = false;
    m_Item = item;
    m_Value = value;
    if (demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false)) {
        BsDemoCancelMgr* mgr = BsDemoCancelMgr::s_pInstance;
        if (mgr != NULL) {
            mgr->m_State = BsDemoCancelMgr::STATE_WAIT;
        }
    }
    return true;
}

// 0x002FBE34 slot 0x1C
void PlayerSimpleMessage::GetTag4_19(s32* value, u32)
{
    if (m_Item.IsUsual())
    {
        *value = Func76981C(m_Item);
    }
}

// 0x002FBF6C slot 0x20
void PlayerSimpleMessage::GetTag4_20(s32* value, u32)
{
    if (m_Item.IsUsual())
    {
        *value = Func76981C(m_Item);
    }
}

// 0x002FB2A0 slot 0x48
void PlayerSimpleMessage::GetTag5_32(script::IWord* word, u32 index)
{
    if (index != 19)
    {
        return;
    }
    // the name of the badge of the message number (two lists, picked like the voice of the player)
    const char* name = PlayerIsMale() ? "STR_BadgeM" : "STR_BadgeF";
    script::WordRes res;
    script::StrMgr::s_pInstance->Find(&res, name, m_Number - 1);
    word->Copy(res);
}

// 0x002FC04C slot 0x5C
void PlayerSimpleMessage::GetWord2C0(script::IWord* word, u32 index)
{
    if (index != 0)
    {
        return;
    }
    if (m_Item.IsUsual() || m_Item.Func769190())
    {
        script::WordFix<33> name = m_Item.GetName(NULL);
        word->Copy(name);
    }
}

// 0x002FBFB0 slot 0x98
void PlayerSimpleMessage::OnMessage(script::TalkLabel* message)
{
    if (message->HasLabel())
    {
        return;
    }
    message->SetFile(m_File.getCString());
    s32 number = m_Number;
    if (number >= 0)
    {
        message->SetNumber(number);
        m_BeginNumber = number;
        m_LastNumber = number;
        m_PageIndex++;
    }
}

// 0x002FADD8 slot 0xA0
void PlayerSimpleMessage::OnBegin(u8)
{
    m_BeginNumber = m_LastNumber;
}

// 0x002FAE00 slot 0xA4
void PlayerSimpleMessage::OnPageEnd(u8)
{
    script::TalkSystem* talk = script::Mgr::s_pInstance->m_pTalk;
    if (talk == NULL || !talk->IsJumpEnd() || m_PageIndex >= PAGE_NUM)
    {
        return;
    }
    s32 number = m_PageNumbers[m_PageIndex % PAGE_NUM];
    if (number >= 1)
    {
        talk->Jump(number, NULL, NULL, JUMP_MODE);
        m_LastNumber = number;
        m_PageIndex++;
    }
}

// 0x002FBE60 slot 0xA8
void PlayerSimpleMessage::OnChoice(const script::ChoiceItem*, s32 cursor)
{
    s32 numbers[CHOICE_NUM] = {m_ChoiceNumbers[0], m_ChoiceNumbers[1], m_ChoiceNumbers[2], m_ChoiceNumbers[3]};
    if (cursor >= 0 && cursor < CHOICE_NUM)
    {
        s32 number = numbers[cursor];
        if (number >= 1)
        {
            script::TalkSystem* talk = script::Mgr::s_pInstance->m_pTalk;
            if (talk != NULL)
            {
                talk->Jump(number, NULL, NULL, JUMP_MODE);
                m_LastNumber = number;
            }
        }
        m_Choice = cursor;
    }
    for (s32 i = 0; i < CHOICE_NUM; i++)
    {
        m_ChoiceNumbers[i] = -1;
    }
}

// 0x002FBF00 slot 0xAC
void PlayerSimpleMessage::OnEnd()
{
    if (!m_IsEndCallRequested)
    {
        return;
    }
    script::TalkSystem* talk = script::Mgr::s_pInstance->m_pTalk;
    if (talk != NULL && talk->IsJumpEnd())
    {
        m_IsEndCallRequested = false;
        Func150150();
    }
}
