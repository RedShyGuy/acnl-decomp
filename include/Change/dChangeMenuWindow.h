#pragma once

#include "decomp.h"
#include "Other/dInOutWindowInButton.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"

// The tabs of BsMenuPassport (Layout/passWin/m_pset.arc, pset_base_00): three buttons that switch between the windows
// (0 LifeSupportWindow, 1 CensusWindow, 2 Passport, see BsMenuPassport); without the census menu
// (SvPlayerFlags::canUseCensusMenu) the census tab is hidden by the kind animation and the other two use the panes 03/04.
// Class name from the RTTI, all other names are ours.
// RTTI 16ChangeMenuWindow @ 0x008CC2D8
// vtable 0x008F292C (vptr 0x008F2934), offset_to_top 0, 17 entries
class ChangeMenuWindow : public ::InOutWindowInButton<3>
{
public:
    static const s32 TAB_NUM = 3;

    // (inline in BsMenuPassport)
    ChangeMenuWindow() : m_CanUseCensus(true), m_IsShown(true) {}
    // 0x002B7984 (deleting dtor)
    ~ChangeMenuWindow() override; // 0x002B79E0 slot 0x00
    bool ReadArchive() override; // 0x002B7948 slot 0x1C
    ssys::ma::lyt::ArcResAccReader* GetReader() override; // 0x002B793C slot 0x20
    void SetupExtra(const InitArg& arg) override; // 0x002B75F4 slot 0x2C
    DECOMP_EMIT_COPY DECOMP_NOINLINE const char* GetButtonGroupName() override { return "G_tab"; } // 0x0071DC50 slot 0x34
    DECOMP_EMIT_COPY DECOMP_NOINLINE const char* GetButtonPaneName() override { return "B_tab"; } // 0x0071DC40 slot 0x38
    DECOMP_EMIT_COPY DECOMP_NOINLINE s32 GetButtonNum() override { return TAB_NUM; } // 0x0071DC38 slot 0x3C
    void SetupButtons() override; // 0x002B78EC slot 0x40

    ssys::ma::lyt::ArcResAccReader m_Reader;   // 0x534 m_pset.arc
    ssys::ma::lyt::Animation m_KindAnim;       // 0x77C <name>_kind (frame 1: without the census tab)
    f32 m_SoundPans[TAB_NUM];                  // 0x7A4 the pan of the sounds of the tabs
    bool m_CanUseCensus;                       // 0x7B0 the census tab is shown
    bool m_IsShown;                            // 0x7B1 the tabs are shown (BsMenuPassport)
};
ASSERT_OFFSET(ChangeMenuWindow, m_Reader, 0x534);
ASSERT_OFFSET(ChangeMenuWindow, m_KindAnim, 0x77C);
ASSERT_OFFSET(ChangeMenuWindow, m_SoundPans, 0x7A4);
ASSERT_OFFSET(ChangeMenuWindow, m_CanUseCensus, 0x7B0);
ASSERT_SIZE(ChangeMenuWindow, 0x7B4);
