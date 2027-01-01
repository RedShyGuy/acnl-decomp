#include "Sound/dSoundMgr.h"
#include "Other/dHeapInit.h"
#include "Sound/dSoundDJPlayer.h"
#include "sead/seadExpHeap.h"

// The static interface of the sound layer: the DJ music of the club (a file of its own: its global has a block of its own).

// 0x0094F44A
bool SoundMgr::s_IsDJCreated = false;

// 0x00584790
u8 SoundMgr::SGetDJPart()
{
    return SoundDJPlayer::s_pInstance->m_Part;
}

// 0x005847A4
s32 SoundMgr::SGetDJSong()
{
    return SoundDJPlayer::s_pInstance->GetSong();
}

// 0x005847B4
void SoundMgr::SSetDJForceFirstSong(bool isForced)
{
    SoundDJPlayer::s_pInstance->SetForceFirstSong(isForced);
}

// 0x005847C8
s32 SoundMgr::SGetDJNextSong()
{
    return SoundDJPlayer::s_pInstance->GetNextSong();
}

// 0x005847D8
void SoundMgr::SSetDJForceSecondSong(bool isForced)
{
    SoundDJPlayer::s_pInstance->SetForceSecondSong(isForced);
}

// 0x005847EC
void SoundMgr::SCreateDJPlayer()
{
    SoundDJPlayer::createInstance(HeapInit::s_pStageHeap);
    SoundDJPlayer::s_pInstance->Initialize();
    s_IsDJCreated = true;
}

// 0x00584824
void SoundMgr::SDestroyDJPlayer()
{
    SoundDJPlayer::s_pInstance->Finalize();
    SoundDJPlayer::destroyInstance();
    s_IsDJCreated = false;
}

// 0x00584850
u8 SoundMgr::SGetDJPlayType()
{
    return SoundDJPlayer::s_pInstance->m_PlayType;
}

// 0x00584864
u8 SoundMgr::SGetDJBeatsPerBar()
{
    return SoundDJPlayer::s_pInstance->GetBeatsPerBar();
}

// 0x00584874
f32 SoundMgr::SGetDJBarPhase()
{
    return SoundDJPlayer::s_pInstance->m_BarPhase;
}

// 0x00584888
const SoundSongQueueData* SoundMgr::SGetDJQueueData()
{
    return SoundDJPlayer::s_pInstance->GetQueueData();
}

// 0x00584898
u8 SoundMgr::SGetDJBeatsPerBar(u32 song)
{
    return SoundDJPlayer::s_pInstance->GetBeatsPerBar(song);
}

// 0x005848AC
f32 SoundMgr::SGetDJBeatPhase()
{
    return SoundDJPlayer::s_pInstance->m_BeatPhase;
}

// 0x005848C0
s32 SoundMgr::SGetDJPartRemainingFrames()
{
    return SoundDJPlayer::s_pInstance->m_PartRemainingFrames;
}

// 0x005848D4
f32 SoundMgr::SGetDJPartBeats()
{
    return SoundDJPlayer::s_pInstance->GetPartBeats();
}

// 0x005848E4
f32 SoundMgr::SGetDJPartRemaining()
{
    return SoundDJPlayer::s_pInstance->m_PartRemaining;
}

// 0x005848F8
s32 SoundMgr::SGetDJPartElapsedFrames()
{
    return SoundDJPlayer::s_pInstance->m_PartElapsedFrames;
}

// 0x0058490C
f32 SoundMgr::SGetDJPartElapsed()
{
    return SoundDJPlayer::s_pInstance->m_PartElapsed;
}

// 0x00584920
s16 SoundMgr::SUpdateDJ()
{
    return SoundDJPlayer::s_pInstance->Update();
}

// 0x00584930
void SoundMgr::SStopDJ()
{
    SoundDJPlayer::s_pInstance->Stop();
}

// 0x00584940
void SoundMgr::SPlayDJ(const SoundSongQueueData* data, u32 milliSeconds)
{
    SoundDJPlayer::s_pInstance->Play(data, milliSeconds);
}
