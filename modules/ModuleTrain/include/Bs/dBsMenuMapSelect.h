#pragma once

#include "decomp.h"
#include "Bs/dBsMenuMapBase.h"
#include "Other/dBase.h"
#include "Other/dComButton2Lyt.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The map of a town in the train at the start of the game, with two buttons to take it or to see another one (BsMenuMap
// creates it). Class name from the RTTI, all other names are ours.
// vtable +0xF3E0 in ModuleTrain.cro, offset_to_top 0, 16 entries
// vtable +0xF428 in ModuleTrain.cro, offset_to_top -20, 3 entries
class BsMenuMapSelect : public ::Base, public ::state::Mode<BsMenuMapSelect>
{
public:
    BsMenuMapSelect(); // (inline in its factory 0x007EF978, see Other/dProcessTables.cpp)
    virtual ~BsMenuMapSelect(); // ModuleTrain.cro +0x009308 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleTrain.cro +0x008D94 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleTrain.cro +0x00918C slot 0x18
    virtual oml::framework::Result Calc(); // ModuleTrain.cro +0x0090C0 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleTrain.cro +0x008D5C slot 0x30

    ::Layout m_MapLayout;                       // 0x0038 map_00 (BsMenuMapBase)
    ssys::ma::lyt::ArcResAccReader m_Reader;    // 0x0184 Layout/Menu/map_village.arc
    BsMenuMapBase m_Map;                        // 0x03CC
    ComButton2Lyt m_Buttons;                    // 0xB7B8
    u8 m_IsShown;                               // 0xC698 (BsMenuMap::SetShown)
    u8 m_Unknown0xC699;                         // 0xC699
    u8 m_IsReady;                               // 0xC69A the map takes input (BsMenuMap)
    u8 m_Unknown0xC69B;                         // 0xC69B
    u32 m_Unknown0xC69C;                        // 0xC69C
    u32 m_Unknown0xC6A0;                        // 0xC6A0
    u32 m_Unknown0xC6A4;                        // 0xC6A4
};
ASSERT_OFFSET(BsMenuMapSelect, m_Map, 0x3CC);
ASSERT_OFFSET(BsMenuMapSelect, m_Buttons, 0xB7B8);
ASSERT_OFFSET(BsMenuMapSelect, m_IsReady, 0xC69A);
ASSERT_SIZE(BsMenuMapSelect, 0xC6A8);
