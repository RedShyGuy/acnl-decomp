#pragma once

#include "decomp.h"
#include "Other/dMenuBase.h"
#include "state/dMode.h"

// The menu of the RV (a class of ModuleIndoor). code.bin creates it (its factory Process::Create<BsMenuCamper> 0x007ED668
// inlines the constructor) and only reads and changes its state: the address of its state Out reaches code.bin as a
// data import of static.crs (the PMF in the table at 0x00853F28). Only what code.bin uses is laid out; the class name
// from the process table, the other names are ours.
// vtable +0x657D4 in ModuleIndoor.cro, offset_to_top 0, 25 entries
// vtable +0x65840 in ModuleIndoor.cro, offset_to_top -40, 3 entries
class BsMenuCamper : public ::MenuBase, public ::state::Mode<BsMenuCamper>
{
public:
    BsMenuCamper(); // (inline in its factory 0x007ED668; the class is not written yet)
    virtual ~BsMenuCamper(); // ModuleIndoor.cro +0x035124 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleIndoor.cro +0x00E1F0 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleIndoor.cro +0x00E8B8 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleIndoor.cro +0x00E648 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleIndoor.cro +0x00E1C0 slot 0x30

    void State_Out(); // (ModuleIndoor +0x00DE28)

    u8 m_Unknown0x4C[0x12AD - 0x4C];  // 0x004C
    u8 m_IsCloseRequested;            // 0x12AD (set by BsMenuRoomMgr::Close)
};
ASSERT_OFFSET(BsMenuCamper, m_IsCloseRequested, 0x12AD);
