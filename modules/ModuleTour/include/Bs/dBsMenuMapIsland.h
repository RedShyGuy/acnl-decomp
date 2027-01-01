#pragma once

#include "decomp.h"
#include "Bs/dBsMenuMapBase.h"
#include "Item/dItemSelectNameWindow.h"
#include "Other/dBase.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "ssys/ma/lyt/dLayout.h"
#include "state/dMode.h"

// The icon of the wind on the map of the island (Layout/Wind/wind.arc): the kind of the wind and its animation. The
// functions are in code.bin (the constructor lies behind them), only ModuleTour uses them. There is no RTTI, all names
// are ours.
class WindIcon
{
public:
    WindIcon(); // 0x00203AC8

    ssys::ma::lyt::ArcResAccReader m_Reader;    // 0x000 Layout/Wind/wind.arc
    ssys::ma::lyt::Layout m_Layout;             // 0x248 wind
    ssys::ma::lyt::Animation m_KindAnim;        // 0x394 wind_kind
    ssys::ma::lyt::Animation m_ActAnim;         // 0x3BC wind_act
    ssys::ma::lyt::Animation m_LoopAnim;        // 0x3E4 wind_loop
    ssys::ma::lyt::Animation m_BlinkAnim;       // 0x40C wind_bln
    nw::lyt::Pane* m_pParent;                   // 0x434 the pane the icon is a child of
    u32 m_Kind;                                 // 0x438 the frame of m_KindAnim
};
ASSERT_OFFSET(WindIcon, m_Layout, 0x248);
ASSERT_OFFSET(WindIcon, m_pParent, 0x434);
ASSERT_SIZE(WindIcon, 0x43C);

// The map of the island of a tour in the menu (BsMenuMap creates it): like BsMenuMapVillage without the list. Class name from the RTTI, all other names are ours.
// vtable +0x10778 in ModuleTour.cro, offset_to_top 0, 16 entries
// vtable +0x107C0 in ModuleTour.cro, offset_to_top -20, 3 entries
class BsMenuMapIsland : public ::Base, public ::state::Mode<BsMenuMapIsland>
{
public:
    BsMenuMapIsland(); // (inline in its factory 0x007EF8D8, see Other/dProcessTables.cpp)
    virtual ~BsMenuMapIsland(); // ModuleTour.cro +0x005250 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleTour.cro +0x004B88 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleTour.cro +0x005120 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleTour.cro +0x005028 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleTour.cro +0x004B4C slot 0x30
    u32 GetTypeMask(); // ModuleTour.cro +0x00D1DC slot 0x3C

    ::Layout m_MapLayout;                       // 0x0038 map_island (BsMenuMapBase)
    ssys::ma::lyt::ArcResAccReader m_Reader;    // 0x0184 Layout/Menu/map_island.arc
    BsMenuMapBase m_Map;                        // 0x03CC
    WindIcon m_Wind;                            // 0xB7B8
    u8 m_IsShown;                               // 0xBBF4 (BsMenuMap::SetShown)
    u8 m_Unknown0xBBF5;                         // 0xBBF5
    u8 m_Unknown0xBBF6;                         // 0xBBF6 set by Initialize (1: m_NameWindow is loaded too)
    u8 m_IsReady;                               // 0xBBF7 the map takes input (BsMenuMap)
    u8 m_Unknown0xBBF8;                         // 0xBBF8
    ItemSelectNameWindow m_NameWindow;          // 0xBBFC
    s32 m_Step;                                 // 0xC0EC of Initialize
};
ASSERT_OFFSET(BsMenuMapIsland, m_Map, 0x3CC);
ASSERT_OFFSET(BsMenuMapIsland, m_IsShown, 0xBBF4);
ASSERT_OFFSET(BsMenuMapIsland, m_IsReady, 0xBBF7);
ASSERT_OFFSET(BsMenuMapIsland, m_NameWindow, 0xBBFC);
ASSERT_SIZE(BsMenuMapIsland, 0xC0F0);
