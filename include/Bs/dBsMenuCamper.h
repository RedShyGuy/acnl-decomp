#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "Other/dComButton1Lyt.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "script/dRenderGarden.h"
#include "script/dRenderRubySet.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The menu of the RV (a class of ModuleIndoor; Layout/car_ticket/car_ticket.arc). code.bin creates it (its factory
// Process::Create<BsMenuCamper> 0x007ED668 inlines the constructor) and only reads and changes its state: the address of
// its state Out reaches code.bin as a data import of static.crs (the PMF in the table at 0x00853F28). Class name from
// the process table, the other names are ours.
// vtable +0x657D4 in ModuleIndoor.cro, offset_to_top 0, 25 entries
// vtable +0x65840 in ModuleIndoor.cro, offset_to_top -40, 3 entries
class BsMenuCamper : public ::MenuBase, public ::state::Mode<BsMenuCamper>
{
public:
    BsMenuCamper(); // (inline in its factory 0x007ED668, see Other/dProcessTables.cpp)
    virtual ~BsMenuCamper(); // ModuleIndoor.cro +0x035124 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleIndoor.cro +0x00E1F0 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleIndoor.cro +0x00E8B8 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleIndoor.cro +0x00E648 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleIndoor.cro +0x00E1C0 slot 0x30

    void State_Out(); // (ModuleIndoor +0x00DE28)

    ::Layout m_Layout;                          // 0x004C ctc_info_00
    ssys::ma::lyt::ArcResAccReader m_Reader;    // 0x0198 Layout/car_ticket/car_ticket.arc
    ssys::ma::lyt::Animation m_InAnim;          // 0x03E0 ctc_info_00_in
    ssys::ma::lyt::Animation m_OutAnim;         // 0x0408 ctc_info_00_out
    ssys::ma::lyt::Animation m_NgAnim;          // 0x0430 ctc_info_00_ng (the button looks disabled)
    ssys::ma::lyt::Animation m_KindAnim;        // 0x0458 ctc_info_00_kind
    u32 m_Unknown0x480;                         // 0x0480
    u32 m_Unknown0x484;                         // 0x0484
    ButtonActionControl m_Control;              // 0x0488
    ButtonActionNode m_Node;                    // 0x056C B_btn_00
    ComButton1Lyt m_Button;                     // 0x064C
    script::RenderGardenFit m_Text0;            // 0x1014
    script::RenderRubySet m_Text1;              // 0x10E0
    script::RenderGardenFit m_Text2;            // 0x11E0
    u8 m_Unknown0x12AC;                         // 0x12AC
    u8 m_IsCloseRequested;                      // 0x12AD (set by BsMenuRoomMgr::Close)
    bool m_IsMenuBlocked;                       // 0x12AE BsMenuMgr::CanOpenMenuThink was false
    u8 m_Unknown0x12AF;                         // 0x12AF
    u8 m_Unknown0x12B0;                         // 0x12B0
    u8 m_Unknown0x12B1;                         // 0x12B1
    u32 m_Unknown0x12B4;                        // 0x12B4
};
ASSERT_OFFSET(BsMenuCamper, m_Control, 0x488);
ASSERT_OFFSET(BsMenuCamper, m_Button, 0x64C);
ASSERT_OFFSET(BsMenuCamper, m_Text0, 0x1014);
ASSERT_OFFSET(BsMenuCamper, m_Text1, 0x10E0);
ASSERT_OFFSET(BsMenuCamper, m_IsCloseRequested, 0x12AD);
ASSERT_SIZE(BsMenuCamper, 0x12B8);
