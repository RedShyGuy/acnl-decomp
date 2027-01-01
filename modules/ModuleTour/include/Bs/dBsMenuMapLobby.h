#pragma once

#include "decomp.h"
#include "Bs/dBsMenuMapBase.h"
#include "Other/dBase.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The map of Tortimer's island (the lobby of the tours) in the menu, created by BsMenuMap. Class name from the RTTI,
// all other names are ours.
// vtable +0x106B4 in ModuleTour.cro, offset_to_top 0, 16 entries
// vtable +0x106FC in ModuleTour.cro, offset_to_top -20, 3 entries
class BsMenuMapLobby : public ::Base, public ::state::Mode<BsMenuMapLobby>
{
public:
    BsMenuMapLobby(); // (inline in its factory 0x007EEA64, see Other/dProcessTables.cpp)
    virtual ~BsMenuMapLobby(); // ModuleTour.cro +0x004648 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleTour.cro +0x0041D0 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleTour.cro +0x0045B4 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleTour.cro +0x0044E8 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleTour.cro +0x0041A4 slot 0x30

    ::Layout m_MapLayout;                       // 0x0038 map_lobby (BsMenuMapBase)
    ssys::ma::lyt::ArcResAccReader m_Reader;    // 0x0184 Layout/Menu/map_lobby.arc
    BsMenuMapBase m_Map;                        // 0x03CC
    u8 m_IsShown;                               // 0xB7B8 (BsMenuMap::SetShown)
    u8 m_Unknown0xB7B9;                         // 0xB7B9
    u8 m_IsReady;                               // 0xB7BA the map takes input (BsMenuMap)
    u8 m_Unknown0xB7BB;                         // 0xB7BB
    s32 m_Step;                                 // 0xB7BC of Initialize
};
ASSERT_OFFSET(BsMenuMapLobby, m_Map, 0x3CC);
ASSERT_OFFSET(BsMenuMapLobby, m_IsShown, 0xB7B8);
ASSERT_OFFSET(BsMenuMapLobby, m_IsReady, 0xB7BA);
ASSERT_SIZE(BsMenuMapLobby, 0xB7C0);
