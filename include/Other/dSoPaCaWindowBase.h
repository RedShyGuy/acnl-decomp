#pragma once

#include "decomp.h"

// The interface of the windows Passport, CensusWindow and LifeSupportWindow that the menus open, run and draw (the
// slots of the derived classes are reached through this-adjusting thunks). Class name from the RTTI, all other names are
// ours.
// RTTI 16SoPaCaWindowBase @ 0x008CC3C8
// vtable 0x008F2DE8 (vptr 0x008F2DF0), offset_to_top 0, 10 entries
class SoPaCaWindowBase
{
public:
    SoPaCaWindowBase() : m_IsLocked(false), m_IsDecided(false) {} // 0x002BCEF4
    // 0x002BCF10 (deleting dtor)
    virtual ~SoPaCaWindowBase(); // 0x002BCF14 slot 0x00

    // the window comes in
    virtual void StartIn() = 0; // slot 0x08
    // whether the window has come in (the derived classes have copies)
    virtual bool IsInDone() const = 0; // slot 0x0C
    // the window goes out
    virtual void StartOut() = 0; // slot 0x10
    // whether the window has gone out
    virtual bool IsOutDone() const = 0; // slot 0x14
    // the layouts and the states (true: done)
    virtual bool Setup() = 0; // slot 0x18
    virtual void Update() = 0; // slot 0x1C
    virtual void Draw() = 0; // slot 0x20
    virtual bool Finalize() = 0; // slot 0x24

    bool m_IsLocked;                // 0x4 the buttons take no input
    bool m_IsDecided;               // 0x5 a button of the window is being decided (the menu waits)
};
ASSERT_SIZE(SoPaCaWindowBase, 0x8);

// (defined in dPassport.cpp; names after the addresses) the sound state the windows restore when they go out (5: none),
// the current window of BsMenuPassport (BsMenuPassport::Window) and whether the windows are being switched by the tabs
// (then they come in and go out with their short InOutAnimation)
extern u8 g_SavedMoneyKind;
extern s32 g_Unknown951014;
extern u8 g_Unknown954378;
