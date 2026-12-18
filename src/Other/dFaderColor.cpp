#include "ssys/co/dFaderBase.h"
#include "Other/dFaderColor.h"

#include "Other/dFade.h"
#include "Sound/dSoundMgr.h"

// 0x001AA9F8
FaderColor::FaderColor(u8 screen, const u8* color, u32 isLow, s32 status) : ssys::co::FaderBase(screen, status)
{
    m_Color[0] = color[0];
    m_Color[1] = color[1];
    m_Color[2] = color[2];
    m_Color[3] = color[3];
    m_IsLow = isLow;
}

// 0x00567008 slot 0x00
// 0x001AAA48 (deleting dtor)
FaderColor::~FaderColor()
{
    // empty (in the original too: falls into the destructor of FaderBase)
}

// 0x001AA9C8 slot 0x08
void FaderColor::SetStatus(s32 status)
{
    ssys::co::FaderBase::SetStatus(status);
    if (status == STATUS_COVERED) {
        m_Color[0] = 255;
    } else if (status == STATUS_CLEAR) {
        m_Color[0] = 0;
    }
}

// 0x001AA840 slot 0x10
bool FaderColor::FadeIn()
{
    bool isStarted = ssys::co::FaderBase::FadeIn();
    if (isStarted) {
        Fade* fade;
        if (m_Screen == 0) {
            fade = Fade::s_pInstances[0];
        } else if (m_Screen == 1) {
            fade = Fade::s_pInstances[1];
        } else {
            return isStarted;
        }
        // the fade layout fades out to show the screen
        if (m_Color[3] == 0) {
            fade->StartOut(Fade::KIND_BLACK, 0);
        } else if (m_IsLow == 0) {
            fade->StartOut(Fade::KIND_WHITE, 0);
        } else {
            SoundMgr::SSetInterfaceFlag5();
            fade->StartOut(Fade::KIND_WHITE, 1);
        }
    }
    return isStarted;
}

// 0x001AA908 slot 0x14
bool FaderColor::FadeOut()
{
    bool isStarted = ssys::co::FaderBase::FadeOut();
    if (isStarted) {
        Fade* fade;
        if (m_Screen == 0) {
            fade = Fade::s_pInstances[0];
        } else if (m_Screen == 1) {
            fade = Fade::s_pInstances[1];
        } else {
            return isStarted;
        }
        // the fade layout fades in to cover the screen
        if (m_Color[3] == 0) {
            fade->StartIn(Fade::KIND_BLACK, 0);
        } else if (m_IsLow == 0) {
            fade->StartIn(Fade::KIND_WHITE, 0);
        } else {
            fade->StartIn(Fade::KIND_WHITE, 1);
        }
    }
    return isStarted;
}

// 0x001AA734 slot 0x18
bool FaderColor::Calc()
{
    bool result = false;
    bool isDone = false;
    if (m_Screen == 0) {
        isDone = !Fade::s_pInstances[0]->IsFading();
    } else if (m_Screen == 1) {
        isDone = !Fade::s_pInstances[1]->IsFading();
    }

    switch (m_Status) {
    case STATUS_FADE_IN:
        if (isDone) {
            // one more frame with the alpha cleared
            if (m_Color[0] != 0) {
                m_Color[0] = 0;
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
            if (m_Color[0] != 255) {
                m_Color[0] = 255;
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

// 0x001AA83C slot 0x1C
void FaderColor::Draw()
{
    // empty (in the original too: the Fade layout draws)
}
