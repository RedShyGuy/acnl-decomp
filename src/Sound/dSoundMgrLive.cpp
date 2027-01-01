#include "Sound/dSoundMgr.h"
#include "Audio/bgm/dBgmRequestMgr.h"
#include "Other/dHeapInit.h"
#include "Sound/dSoundLivePlayer.h"
#include "sead/seadExpHeap.h"

// The static interface of the sound layer: the live shows (a file of its own: its global has a block of its own).

// 0x0094F452
bool SoundMgr::s_IsLiveCreated = false;

// 0x0094F453
bool SoundMgr::s_IsLiveRequested = false;

namespace {
const u8 LIVE_REQUEST_KIND = 8;
const u8 LIVE_EVENT_INDEX = 18;

// (name is ours)
inline void RequestLive()
{
    SoundMgr::s_IsLiveRequested = true;
    audio::bgm::RequestMgr::EventParam param(20, 0, -1, 0);
    audio::bgm::GetRequestMgr()->RequestEvent(LIVE_REQUEST_KIND, 0, LIVE_EVENT_INDEX, param, 0);
}
} // namespace

// 0x0058DA40
s16 SoundMgr::SGetLiveBeatsPerBar()
{
    return SoundLivePlayer::s_pInstance->GetBeatsPerBar();
}

// 0x0058DA50
s16 SoundMgr::SGetLiveVariable2()
{
    return SoundLivePlayer::s_pInstance->m_Variable2;
}

// 0x0058DA68
bool SoundMgr::SIsLivePlaying()
{
    return SoundLivePlayer::s_pInstance->m_IsPlaying;
}

// 0x0058DA7C
bool SoundMgr::SPlayLiveExtra(u32 index, u32 milliSeconds)
{
    bool isStarted = SoundLivePlayer::s_pInstance->PlayExtra(index, milliSeconds);
    if (isStarted) {
        RequestLive();
    }
    return isStarted;
}

// 0x0058DAF8
void SoundMgr::SCreateLive()
{
    SoundLivePlayer::createInstance(HeapInit::s_pStageHeap);
    SoundLivePlayer::s_pInstance->AllocateBuffers();
    s_IsLiveCreated = true;
}

// 0x0058DB24
void SoundMgr::SDestroyLive()
{
    if (s_IsLiveRequested) {
        s_IsLiveRequested = false;
        audio::bgm::GetRequestMgr()->CancelEvent(LIVE_REQUEST_KIND, LIVE_EVENT_INDEX);
    }
    SoundLivePlayer::s_pInstance->FreeBuffers();
    SoundLivePlayer::destroyInstance();
    s_IsLiveCreated = false;
}

// 0x0058DB78
f32 SoundMgr::SGetLiveBeatPhase()
{
    return SoundLivePlayer::s_pInstance->m_BeatPhase;
}

// 0x0058DB90
u32 SoundMgr::SGetLiveEndMs()
{
    return SoundLivePlayer::s_pInstance->m_EndMs;
}

// 0x0058DBA4
f32 SoundMgr::SGetLiveMeasurePhase()
{
    return SoundLivePlayer::s_pInstance->m_MeasurePhase;
}

// 0x0058DBBC
f32 SoundMgr::SGetLiveBarPhase()
{
    return SoundLivePlayer::s_pInstance->m_BarPhase;
}

// 0x0058DBD4
void SoundMgr::SUpdateLive()
{
    SoundLivePlayer::s_pInstance->Update();
    if (s_IsLiveRequested && !SoundLivePlayer::s_pInstance->m_IsPlaying) {
        s_IsLiveRequested = false;
        audio::bgm::GetRequestMgr()->CancelEvent(LIVE_REQUEST_KIND, LIVE_EVENT_INDEX);
    }
}

// 0x0058DC2C
s16 SoundMgr::SGetLiveNoteKind()
{
    return SoundLivePlayer::s_pInstance->m_NoteKind;
}

// 0x0058DC44
s16 SoundMgr::SGetLiveVariable0()
{
    return SoundLivePlayer::s_pInstance->m_Variable0;
}

// 0x0058DC5C
s16 SoundMgr::SGetLiveMark()
{
    return SoundLivePlayer::s_pInstance->m_Mark;
}

// 0x0058DC74
s16 SoundMgr::SGetLiveVariable1()
{
    return SoundLivePlayer::s_pInstance->m_Variable1;
}

// 0x0058DC8C
bool SoundMgr::SPlayLive(u32 song, u32 milliSeconds)
{
    bool isStarted = SoundLivePlayer::s_pInstance->Play(song, milliSeconds);
    if (isStarted) {
        RequestLive();
    }
    return isStarted;
}
