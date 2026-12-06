#pragma once

#include "decomp.h"
#include "nn/fnd/fnd_DateTime.h"
#include "Other/dBase.h"

// The thunder of the heavy rain: for each minute of the weather WEATHER_HEAVY_RAIN some seconds are chosen (one
// every s_IntervalMin..s_IntervalMax seconds, from random numbers of the minute and the town); in these seconds the
// light flashes and the thunder sounds. Not on the stages of the kinds 1 << 11 and 1 << 21. Member and function names
// are ours.
// RTTI 12BsThunderMgr @ 0x008CB5B8
// vtable 0x008EE2C8 (vptr 0x008EE2D0), offset_to_top 0, 16 entries
class BsThunderMgr : public ::Base
{
public:
    static const s32 SECONDS_PER_MINUTE = 60;

    BsThunderMgr(); // 0x001FEF84
    virtual ~BsThunderMgr(); // 0x001FEFB8 slot 0x00
    // 0x001FEFA8 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x001FEDF4 slot 0x0C
    oml::framework::Result Finalize() override; // 0x001FEF5C slot 0x18
    oml::framework::Result Calc() override; // 0x001FEE70 slot 0x24
    oml::framework::Result Draw() override; // 0x001FEDF0 slot 0x30

    // the seconds of thunder of the current minute
    void ChooseThunderSeconds(); // 0x001FECD4

    static BsThunderMgr* s_pInstance;
    // the seconds from one thunder to the next
    static s32 s_IntervalMin;
    static s32 s_IntervalMax;

    bool m_IsThunderSecond[SECONDS_PER_MINUTE]; // 0x13 (in the tail padding of the base)
    nn::fnd::DateTimeParameters m_Date;         // 0x50 the minute of m_IsThunderSecond
    u32 m_Unknown5C;                            // 0x5C
    bool m_IsThunderRequested;                  // 0x60 a thunder in the current second (never set here)
};
ASSERT_SIZE(BsThunderMgr, 0x64);
