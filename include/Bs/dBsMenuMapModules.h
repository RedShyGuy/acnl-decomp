#pragma once

#include "decomp.h"
#include "Bs/dBsMenuMapBase.h"
#include "Other/dBase.h"
#include "state/dMode.h"

// The maps of the menu outside the town live in the CRO modules: BsMenuMap creates them by their process names and
// code.bin reaches their functions only through the import thunks of static.crs (the addresses are the thunks, the
// offsets those in the module). Class names from the process table and the RTTI of the modules; only the members that
// code.bin reads are laid out, all names but the classes are ours.

// the map of a tour (ModuleTour)
class BsMenuMapIsland : public ::Base, public ::state::Mode<BsMenuMapIsland>
{
public:
    void Close(); // 0x00150388 (ModuleTour +0x004F98)
    void StartIn(); // 0x001503B8 (ModuleTour +0x005188)

    u8 m_Unknown0x38[0x3CC - 0x38];     // 0x0038
    BsMenuMapBase m_Map;                // 0x03CC
    u8 m_Unknown0xB7B8[0xBBF4 - 0xB7B8]; // 0xB7B8
    bool m_IsShown;                     // 0xBBF4
    u8 m_Unknown0xBBF5[2];              // 0xBBF5
    bool m_IsReady;                     // 0xBBF7
};
ASSERT_OFFSET(BsMenuMapIsland, m_Map, 0x3CC);
ASSERT_OFFSET(BsMenuMapIsland, m_IsReady, 0xBBF7);

// the map of the island (ModuleTour)
class BsMenuMapLobby : public ::Base, public ::state::Mode<BsMenuMapLobby>
{
public:
    void Close(); // 0x00150398 (ModuleTour +0x004458)
    void StartIn(); // 0x001503C8 (ModuleTour +0x0045F0)

    u8 m_Unknown0x38[0x3CC - 0x38];     // 0x0038
    BsMenuMapBase m_Map;                // 0x03CC
    bool m_IsShown;                     // 0xB7B8
    u8 m_Unknown0xB7B9;                 // 0xB7B9
    bool m_IsReady;                     // 0xB7BA
};
ASSERT_OFFSET(BsMenuMapLobby, m_IsShown, 0xB7B8);
ASSERT_OFFSET(BsMenuMapLobby, m_IsReady, 0xB7BA);

// the map of the train ride at the start of the game (ModuleTrain)
class BsMenuMapSelect : public ::Base, public ::state::Mode<BsMenuMapSelect>
{
public:
    void Close(); // 0x00150390 (ModuleTrain +0x009030)
    bool IsInDone(); // 0x001503B0 (ModuleTrain +0x0091E4)
    void StartIn(); // 0x001503C0 (ModuleTrain +0x009234)

    u8 m_Unknown0x38[0x3CC - 0x38];     // 0x0038
    BsMenuMapBase m_Map;                // 0x03CC
    u8 m_Unknown0xB7B8[0xC698 - 0xB7B8]; // 0xB7B8
    bool m_IsShown;                     // 0xC698
    u8 m_Unknown0xC699;                 // 0xC699
    bool m_IsReady;                     // 0xC69A
};
ASSERT_OFFSET(BsMenuMapSelect, m_IsReady, 0xC69A);

// the map of Main Street (ModuleDowntown)
class BsMenuMapShoppingStreet : public ::Base, public ::state::Mode<BsMenuMapShoppingStreet>
{
public:
    void Close(); // 0x001503A8 (ModuleDowntown +0x00F3A4)
    void StartIn(); // 0x001503D8 (ModuleDowntown +0x00FAC4)

    u8 m_Unknown0x38[0x714 - 0x38];     // 0x0038
    BsMenuMapBase m_Map;                // 0x0714
    u8 m_Unknown0xBB00[0xCF18 - 0xBB00]; // 0xBB00
    bool m_IsShown;                     // 0xCF18
    u8 m_Unknown0xCF19;                 // 0xCF19
    bool m_IsReady;                     // 0xCF1A
};
ASSERT_OFFSET(BsMenuMapShoppingStreet, m_IsReady, 0xCF1A);

// the map of the Happy Home Showcase (ModuleExhibition)
class BsMenuMapModelHome : public ::Base, public ::state::Mode<BsMenuMapModelHome>
{
public:
    void Close(); // 0x001503A0 (ModuleExhibition +0x004864)
    void StartIn(); // 0x001503D0 (ModuleExhibition +0x004B84)

    u8 m_Unknown0x38[0xDB4 - 0x38];     // 0x0038
    BsMenuMapBase m_Map;                // 0x0DB4
    u8 m_Unknown0xC1A0[0xEFD4 - 0xC1A0]; // 0xC1A0
    bool m_IsShown;                     // 0xEFD4
    u8 m_Unknown0xEFD5[5];              // 0xEFD5
    bool m_IsReady;                     // 0xEFDA
};
ASSERT_OFFSET(BsMenuMapModelHome, m_IsReady, 0xEFDA);
