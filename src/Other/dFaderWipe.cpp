#include "ssys/co/dFaderBase.h"
#include "Other/dFaderWipe.h"

#include "Other/dWipe.h"
#include "Sound/dSoundMgr.h"

// 0x006E5598
FaderWipe::FaderWipe(u8 screen, s32 status) : ssys::co::FaderBase(screen, status)
{
    // (only the base is constructed)
}

// 0x006E55C0 slot 0x00
// 0x006E55B0 (deleting dtor)
FaderWipe::~FaderWipe()
{
    // (only the base is destroyed)
}

// 0x006E5568 slot 0x08
void FaderWipe::SetStatus(s32 status)
{
    ssys::co::FaderBase::SetStatus(status);
    if (status == STATUS_COVERED) {
        m_Alpha = 255;
    } else if (status == STATUS_CLEAR) {
        m_Alpha = 0;
    }
}

// 0x006E5498 slot 0x10
bool FaderWipe::FadeIn()
{
    bool isStarted = ssys::co::FaderBase::FadeIn();
    if (isStarted) {
        // the circle opens
        if (m_Screen == 0) {
            Wipe::s_pInstances[0]->StartOut(0);
        } else if (m_Screen == 1) {
            Wipe::s_pInstances[1]->StartOut(0);
        }
    }
    return isStarted;
}

// 0x006E5500 slot 0x14
bool FaderWipe::FadeOut()
{
    bool isStarted = ssys::co::FaderBase::FadeOut();
    if (isStarted) {
        // the circle closes
        if (m_Screen == 0) {
            Wipe::s_pInstances[0]->StartIn(0);
        } else if (m_Screen == 1) {
            Wipe::s_pInstances[1]->StartIn(0);
        }
    }
    return isStarted;
}

// 0x006E538C slot 0x18
bool FaderWipe::Calc()
{
    bool result = false;
    bool isDone = false;
    if (m_Screen == 0) {
        isDone = !Wipe::s_pInstances[0]->IsWiping();
    } else if (m_Screen == 1) {
        isDone = !Wipe::s_pInstances[1]->IsWiping();
    }

    switch (m_Status) {
    case STATUS_FADE_IN:
        if (isDone) {
            if (m_Alpha != 0) {
                m_Alpha = 0;
            } else {
                m_Status = STATUS_CLEAR;
                m_Flags |= FLAG_FADE_IN_DONE;
                result = (m_Flags & FLAG_FADE_IN_DONE) != 0;
                SoundMgr::SEndStageEnterEntry(m_Screen);
            }
        }
        break;
    case STATUS_FADE_OUT:
        if (isDone) {
            if (m_Alpha != 255) {
                m_Alpha = 255;
            } else {
                m_Status = STATUS_COVERED;
                m_Flags |= FLAG_FADE_OUT_DONE;
                result = (m_Flags & FLAG_FADE_OUT_DONE) != 0;
                SoundMgr::SEndStageExitEntry(m_Screen);
            }
        }
        break;
    }
    return result;
}

// 0x006E5494 slot 0x1C
void FaderWipe::Draw()
{
    // empty (in the original too: the Wipe layout draws)
}
