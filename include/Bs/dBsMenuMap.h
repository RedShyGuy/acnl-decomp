#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "state/dMode.h"

class BsMenuMapIsland;
class BsMenuMapLobby;
class BsMenuMapModelHome;
class BsMenuMapSelect;
class BsMenuMapShoppingStreet;
class BsMenuMapVillage;

// The map of the menu (BsMenuMgr creates it): by the stage it creates the map process of the town (BsMenuMapVillage)
// or one of the maps in the CRO modules (tour, island, the train ride at the start, Main Street, the Happy Home
// Showcase) and passes the calls of the menu on to it. Class name from the RTTI, all other names are ours.
// RTTI 9BsMenuMap @ 0x008CD6E8
// vtable 0x008FA374 (vptr 0x008FA37C), offset_to_top 0, 16 entries
// vtable 0x008FA3BC (vptr 0x008FA3C4), offset_to_top -20, 3 entries
class BsMenuMap : public ::Base, public ::state::Mode<BsMenuMap>
{
public:
    // m_Mode: the map process that was created
    enum MapKind
    {
        MODE_VILLAGE = 0,          // BsMenuMapVillage (the town, the Town Hall, the amiibo camera)
        MODE_ISLAND = 1,           // BsMenuMapIsland (stage::KIND_TOUR)
        MODE_SELECT = 2,           // BsMenuMapSelect (the train ride at the start of the game)
        MODE_LOBBY = 3,            // BsMenuMapLobby (stage::KIND_ISLAND)
        MODE_MODEL_HOME = 4,       // BsMenuMapModelHome (stage::KIND_EXHIBITION)
        MODE_SHOPPING_STREET = 5,  // BsMenuMapShoppingStreet (stage::KIND_DOWNTOWN)
        MODE_NUM = 6,
    };

    // (inlined in Create<BsMenuMap> 0x007F3A4C)
    BsMenuMap()
        : m_Unknown0x38(0), m_Unknown0x39(1), m_Unknown0x3A(0), m_Unknown0x3B(0), m_Unknown0x3C(0), m_Unknown0x3D(0),
          m_IsSelectPending(false), m_PendingIsDecided(0), m_Mode(MODE_VILLAGE),
          m_PendingGroup(0)
    {
        s_pInstance = this;
    }
    ~BsMenuMap(); // 0x006D27E8 slot 0x00
    // 0x006D27B4 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize(); // 0x006D2144 slot 0x0C
    oml::framework::Result Finalize(); // 0x006D264C slot 0x18
    oml::framework::Result Calc(); // 0x006D240C slot 0x24
    oml::framework::Result Draw(); // 0x006D213C slot 0x30

    // the map goes out (BsMenuMgr: the player is indoors)
    void Close(); // 0x006D2370
    // the map is on the screen or not
    void SetShown(s8 isShown); // 0x006D2590
    // the next icon of a group is selected with the cursor (BsMenuMapBase::SelectByCursor); a map that is not ready
    // yet does it later (false only without a map process)
    bool SelectByCursor(s32 group, bool isDecided); // 0x006D1FAC
    // the map comes in for a menu event of a flow (IFlowRecept) and whether it is in (only the train ride waits)
    bool IsInDone(); // 0x006D2718
    void StartIn(); // 0x006D2744

    // the map process has finished its Initialize (set by the map processes)
    static u8 s_IsLoaded; // 0x00950C30
    // the map processes (only the one of m_Mode exists)
    static BsMenuMapVillage* s_pVillage; // 0x00950C34
    static BsMenuMapIsland* s_pIsland; // 0x00950C38
    static BsMenuMapSelect* s_pSelect; // 0x00950C3C
    static BsMenuMapLobby* s_pLobby; // 0x00950C40
    static BsMenuMapModelHome* s_pModelHome; // 0x00950C44
    static BsMenuMapShoppingStreet* s_pShoppingStreet; // 0x00950C48
    static BsMenuMap* s_pInstance; // 0x00950C4C

    u8 m_Unknown0x38;       // 0x38
    u8 m_Unknown0x39;       // 0x39 (1 after the constructor)
    u8 m_Unknown0x3A;       // 0x3A
    u8 m_Unknown0x3B;       // 0x3B
    u8 m_Unknown0x3C;       // 0x3C
    u8 m_Unknown0x3D;       // 0x3D
    bool m_IsSelectPending; // 0x3E SelectByCursor waits for the map
    s8 m_PendingIsDecided;  // 0x3F
    u8 m_Mode;              // 0x40 MapKind (read by BsMenuMapBase::Load)
    s32 m_PendingGroup;     // 0x44
};
ASSERT_OFFSET(BsMenuMap, m_IsSelectPending, 0x3E);
ASSERT_OFFSET(BsMenuMap, m_Mode, 0x40);
ASSERT_SIZE(BsMenuMap, 0x48);
