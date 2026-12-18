#include "ssys/co/dFaderBase.h"
#include "Other/dFaderMoment.h"

#include "Other/dFade.h"
#include "Other/dWipe.h"
#include "Sound/dSoundMgr.h"

// 0x001C884C
FaderMoment::FaderMoment(u8 screen, s32 status) : ssys::co::FaderBase(screen, status)
{
    // (only the base is constructed)
}

// 0x001C8874 slot 0x00
// 0x001C8864 (deleting dtor)
FaderMoment::~FaderMoment()
{
    // (only the bases are destroyed)
}

// 0x00566FAC slot 0x08 (falls into the one of FaderBase)
void FaderMoment::SetStatus(s32 status)
{
    ssys::co::FaderBase::SetStatus(status);
}

// 0x00566F48 slot 0x10 (falls into the one of FaderBase)
bool FaderMoment::FadeIn()
{
    return ssys::co::FaderBase::FadeIn();
}

// 0x00566F7C slot 0x14 (falls into the one of FaderBase)
bool FaderMoment::FadeOut()
{
    return ssys::co::FaderBase::FadeOut();
}

// 0x001C878C slot 0x18 (name is ours)
bool FaderMoment::Calc()
{
    switch (m_Status) {
    case STATUS_FADE_IN:
        // at once: the fade and the wipe of the screen are hidden
        m_Status = STATUS_CLEAR;
        m_Flags |= FLAG_FADE_IN_DONE;
        SoundMgr::SEndStageEnterEntry(m_Screen);
        if (m_Screen != 0) {
            Fade::s_pInstances[1]->Hide();
            Wipe::s_pInstances[1]->Hide();
        } else {
            Fade::s_pInstances[0]->Hide();
            Wipe::s_pInstances[0]->Hide();
        }
        return true;
    case STATUS_FADE_OUT:
        m_Status = STATUS_COVERED;
        m_Flags |= FLAG_FADE_OUT_DONE;
        SoundMgr::SEndStageExitEntry(m_Screen);
        return true;
    }
    return false;
}

// 0x001C8848 slot 0x1C (name is ours)
void FaderMoment::Draw()
{
    // empty (in the original too)
}
