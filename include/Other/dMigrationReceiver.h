#pragma once

#include "decomp.h"

// The receiving side of a move to this town (the class name is from the RTTI of ScanBuf, all other names are ours; the
// members are not decompiled yet).
class MigrationReceiver
{
public:
    class ScanBuf;

    MigrationReceiver();  // 0x002CFD00
    ~MigrationReceiver(); // 0x002CFE48
    void Update(); // 0x002CF9C0 the work of a frame (the functions of m_State)
    void Cancel(); // 0x002CF980 the receiving is stopped (state 15)

    u64 m_Unknown0[0x2E0 / 8]; // 0x000
    u8 m_Unknown2E0[4];        // 0x2E0
    u8 m_State;                // 0x2E4 (0: idle)
    s32 m_Unknown2E8;          // 0x2E8
    u8 m_Unknown2EC;           // 0x2EC
    u8 m_Unknown2ED;           // 0x2ED
};
ASSERT_OFFSET(MigrationReceiver, m_State, 0x2E4);
ASSERT_SIZE(MigrationReceiver, 0x2F0);
