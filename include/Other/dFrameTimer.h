#pragma once

#include "decomp.h"
#include "math/dChase.h"

// A countdown in frames (no RTTI; all names are ours). The player has one per thing it waits for: each is changed through
// its own address in the binary.
struct FrameTimer
{
    FrameTimer() : m_Count(0) {}
    explicit FrameTimer(u16 frames) : m_Count(frames) {}

    u16 Get() const { return m_Count; }
    bool IsDone() const { return m_Count == 0; }
    void Set(const u16& frames)
    {
        u16& count = m_Count;
        count = frames;
    }
    // goes down to 0
    void CountDown(u16 step = 1) { math::ChaseDown<u16>(m_Count, step, 0); }

    u16 m_Count; // 0x0
};
ASSERT_SIZE(FrameTimer, 0x2);
