#include "Sound/dSoundMgr.h"
#include "Sound/dSoundMicMgr.h"

// The static interface of the sound layer: the microphone.

// 0x0058D5F8
void SoundMgr::SStopMicAsr()
{
    SoundMicMgr::s_pInstance->StopAsr();
}

// 0x0058D608
s8 SoundMgr::SIsMicUser1Detected()
{
    return SoundMicMgr::s_pInstance->m_User1.m_IsDetected;
}

// 0x0058D620
bool SoundMgr::SStartMicSampling(u32 client)
{
    return SoundMicMgr::s_pInstance->StartSampling(client);
}

// 0x0058D634
s32 SoundMgr::SGetMicAsrResult()
{
    return SoundMicMgr::s_pInstance->m_Asr.GetResult();
}

// 0x0058D648
void SoundMgr::SStopMicSampling(u32 client)
{
    SoundMicMgr::s_pInstance->StopSampling(client);
}

// 0x0058D65C
void SoundMgr::SLoadMicAsr()
{
    SoundMicMgr::s_pInstance->LoadAsr();
}

// 0x0058D66C
void SoundMgr::SSetMicAsrParam(const void* data, s32 size)
{
    SoundMicMgr::s_pInstance->SetAsrParam(data, size);
}

// 0x0058D684
bool SoundMgr::SIsMicAsrLoaded()
{
    return SoundMicMgr::s_pInstance->m_Asr.m_State >= 2;
}

// 0x0058D6A4
u8 SoundMgr::SGetMicAsrProgress()
{
    return SoundMicMgr::s_pInstance->m_Asr.m_Progress;
}

// 0x0058D6BC
void SoundMgr::SStopMicUser1()
{
    SoundMicMgr::s_pInstance->StopUser1();
}

// 0x0058D6CC
bool SoundMgr::SStartMicUser1()
{
    return SoundMicMgr::s_pInstance->StartUser1();
}

// 0x0058D6DC
bool SoundMgr::SStartMicAsr()
{
    return SoundMicMgr::s_pInstance->StartAsr();
}

// 0x0058D6EC
void SoundMgr::SResetMicAsr()
{
    SoundMicMgr::s_pInstance->ResetAsr();
}
