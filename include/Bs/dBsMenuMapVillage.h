#pragma once

#include "decomp.h"
#include "Bs/dBsMenuMapBase.h"
#include "Bs/dBsMenuMapList.h"
#include "Item/dItemSelectNameWindow.h"
#include "Other/dBase.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The map of the town in the menu (BsMenuMap creates it in the town, the Town Hall and the amiibo camera): the map
// (map_00 of Layout/Menu/map_village.arc) with the houses, the buildings and the marker, the list next to it
// (BsMenuMapList) and the name of the chosen icon in a small window. Icons are chosen by touch, by the list or with
// the cursor keys (BsMenuMap::SelectByCursor). Class name from the RTTI, the state names from the table, all other
// names are ours.
// RTTI 16BsMenuMapVillage @ 0x008CC254
// vtable 0x008F2740 (vptr 0x008F2748), offset_to_top 0, 16 entries
// vtable 0x008F2788 (vptr 0x008F2790), offset_to_top -20, 3 entries
class BsMenuMapVillage : public ::Base, public ::state::Mode<BsMenuMapVillage>
{
public:
    // (inlined in Create<BsMenuMapVillage> 0x007F024C)
    BsMenuMapVillage()
        : m_IsShown(0), m_Unknown0x56C(0), m_Unknown0x570(0), m_SelectedRow(0), m_Step(0),
          m_SelectedHouse(-1), m_IsListOpen(0), m_IsCloseRequested(0), m_IsIn(0), m_IsRowChosen(0), m_Unknown0x584(0),
          m_IsReady(false), m_IsCursorDecided(0), m_IsAnimating(0), m_IsPlayerHouse(0)
    {
        m_Step = 0;
    }
    // 0x002B400C (deleting dtor)
    // 0x007757E8 (thunk)
    // 0x007757D4 (deleting thunk)
    ~BsMenuMapVillage() // 0x002B401C slot 0x00
    {
        // (only the members are destroyed)
    }
    // 0x002B400C slot 0x04 (deleting dtor)
    oml::framework::Result Initialize(); // 0x002B38BC slot 0x0C
    oml::framework::Result Finalize(); // 0x002B3D68 slot 0x18
    oml::framework::Result Calc(); // 0x002B3C68 slot 0x24
    oml::framework::Result Draw(); // 0x002B3878 slot 0x30

    // (called by BsMenuMap) the map goes out / comes in again, an icon is chosen with the cursor
    void Close(); // 0x002B3B9C
    void StartIn(); // 0x002B3F74
    bool SelectByCursor(s32 group, bool isDecided); // 0x002B3728

private:
    // the acres of the town on the map
    void SetupAcres(); // 0x002B3E24
    // the list gets the visible houses, buildings and the marker
    void BuildList(); // 0x002B2EF0
    // the rows of the list show the entries of the current page
    void UpdateRows(); // 0x002B246C
    // an icon touched on the map or a row of the list is chosen
    void ProcessSelection(); // 0x002B3218
    void ClearSelection(); // 0x002B3F9C

    // the states (names from the table)
    void State_In(); // 0x002B2770 In
    void Trans_In(); // 0x002B2824 In
    void State_Out(); // 0x002B2AE4 Out
    void Trans_Out(); // 0x002B2C28 Out
    void State_Proc(); // 0x002B25BC Proc
    void Trans_Proc(); // 0x002B270C Proc
    void State_ListIn(); // 0x002B29FC ListIn
    void Trans_ListIn(); // 0x002B2B7C ListIn
    void State_ListOut(); // 0x002B2D38 ListOut
    void Trans_ListOut(); // 0x002B2E54 ListOut
    void State_ListProc(); // 0x002B3050 ListProc
    void Trans_ListProc(); // 0x002B31A0 ListProc

    static const Info s_StateInfos[6]; // 0x0084C380
    static const u32 s_AcrePanes[5][5]; // 0x0084C31C

public:
    ::Layout m_MapLayout;                   // 0x0038 map_00 (BsMenuMapBase)
    ::Layout m_ListLayout;                  // 0x0184 list_00 (BsMenuMapList)
    ssys::ma::lyt::ArcResAccReader m_Reader; // 0x02D0 Layout/Menu/map_village.arc
    ssys::ma::lyt::Animation m_ListInAnim;  // 0x0518 map_00_in_list (the map makes room for the list)
    ssys::ma::lyt::Animation m_ListOutAnim; // 0x0540 map_00_out_list
    u8 m_IsShown;                           // 0x0568 (BsMenuMap::SetShown)
    u32 m_Unknown0x56C;                     // 0x056C (only cleared)
    u32 m_Unknown0x570;                     // 0x0570 (only cleared)
    s32 m_SelectedRow;                      // 0x0574 the row of the list with the cursor (-1: none)
    s32 m_Step;                             // 0x0578 of Initialize and Finalize
    s32 m_SelectedHouse;                    // 0x057C the chosen house (a player or a villager; -1: none)
    u8 m_IsListOpen;                        // 0x0580
    u8 m_IsCloseRequested;                  // 0x0581 the map goes out when the list is closed
    u8 m_IsIn;                              // 0x0582 the in animation has finished (until the out animation finishes)
    u8 m_IsRowChosen;                       // 0x0583 a row of the list was chosen (touching the icons is ignored)
    u8 m_Unknown0x584;                      // 0x0584
    bool m_IsReady;                         // 0x0585 the map takes input (BsMenuMap)
    u8 m_IsCursorDecided;                   // 0x0586 SelectByCursor
    u8 m_IsAnimating;                       // 0x0587 the icons follow the animated map
    u8 m_IsPlayerHouse;                     // 0x0588 m_SelectedHouse is a player house
    ItemSelectNameWindow m_NameWindow;      // 0x058C
    BsMenuMapBase m_Map;                    // 0x0A7C
    BsMenuMapList m_List;                   // 0xBE68
};
ASSERT_OFFSET(BsMenuMapVillage, m_MapLayout, 0x38);
ASSERT_OFFSET(BsMenuMapVillage, m_Reader, 0x2D0);
ASSERT_OFFSET(BsMenuMapVillage, m_IsShown, 0x568);
ASSERT_OFFSET(BsMenuMapVillage, m_IsReady, 0x585);
ASSERT_OFFSET(BsMenuMapVillage, m_NameWindow, 0x58C);
ASSERT_OFFSET(BsMenuMapVillage, m_Map, 0xA7C);
ASSERT_OFFSET(BsMenuMapVillage, m_List, 0xBE68);
ASSERT_SIZE(BsMenuMapVillage, 0xE7AC);
