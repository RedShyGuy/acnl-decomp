#pragma once

#include "decomp.h"
#include "sead/seadUlcdTask.h"

namespace sead {
class Heap;
} // namespace sead
namespace oml {
namespace framework {
class ProcessManager;
} // namespace framework
} // namespace oml

// The system task of the game: it builds the managers of the game (enter), calculates them each frame (calc) and draws
// the screens (drawBtm/drawTopLeft/drawTopRight). The libgarden names gardenex::detail::systemTaskCalcHook (0x001B6D74),
// systemTaskDrawBHook (0x001B71A4) and systemTaskDrawAHook (0x001B7354) are points inside calc, drawBtm and drawTopLeft
// (hooks of a mod), not functions.
// RTTI 10SystemTask @ 0x008CB1FC
// vtable 0x008EC510 (vptr 0x008EC518), offset_to_top 0, 27 entries
class SystemTask : public ::sead::UlcdTask
{
public:
    DECOMP_NOINLINE explicit SystemTask(const sead::TaskConstructArg& arg); // 0x001B74C0
    virtual ~SystemTask(); // 0x00561964 slot 0x00 | slot vf_0x00 of sead::IDisposer
    // 0x001B74E8 slot 0x04 | slot vf_0x04 of sead::IDisposer (deleting dtor)
    virtual void prepare(); // 0x001B71E4 slot 0x28 | slot vf_0x28 of sead::TaskBase
    virtual void enter(); // 0x001B6E68 slot 0x30 | slot vf_0x30 of sead::TaskBase
    virtual void exit(); // 0x001B6E64 slot 0x34 | slot vf_0x34 of sead::TaskBase
    virtual void calc(); // 0x001B6C28 slot 0x58 | virtual slot, introduced by sead::DualScreenTask
    virtual void drawBtm(); // 0x001B7134 slot 0x60 | virtual slot, introduced by sead::DualScreenTask
    virtual void drawTopLeft(); // 0x001B7268 slot 0x64 | virtual slot, introduced by sead::UlcdTask
    virtual void drawTopRight(); // 0x001B7388 slot 0x68 | virtual slot, introduced by sead::UlcdTask
};

// the state of the system task (names are ours)
struct SystemTaskState
{
    // (calc skips the managers of the game while it is set; no code of the binary sets it)
    u8 unk_0x0;
    // enter is done (the finalization of the game 0x00123268 checks it)
    bool isEntered;
    u8 _pad2[2];
    oml::framework::ProcessManager* processMgr; // 0x4 (built by enter)
    // 0x8 "SystemHeap": the current heap of the system task (and of BsFlag::Create); with lock
    sead::Heap* systemHeap;
    sead::Heap* debugRootHeap; // 0xC "SystemDebugRootHeap" (0x4C800 bytes)
};
ASSERT_SIZE(SystemTaskState, 0x10);
extern SystemTaskState g_SystemTaskState;
