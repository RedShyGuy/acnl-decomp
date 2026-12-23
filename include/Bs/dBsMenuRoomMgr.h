#pragma once

#include "decomp.h"
#include "Bs/dBsMenuCamper.h"
#include "Other/dBase.h"
#include "Other/dMenuBase.h"
#include "state/dMode.h"

class BsMenuModelHomeBoard;
class BsMenuRoomLightSwitch;

// The menu part inside of rooms (BsMenuMgr creates it instead of the map): by BsMenuMgr::s_RoomMgrKind it creates the
// light switch of a room, the board of the model house or the menu of the RV and closes it again. Class name from
// the RTTI, the state names from the table, all other names are ours.
// RTTI 13BsMenuRoomMgr @ 0x008CB944
// vtable 0x008EEFE8 (vptr 0x008EEFF0), offset_to_top 0, 16 entries
// vtable 0x008EF030 (vptr 0x008EF038), offset_to_top -20, 3 entries
class BsMenuRoomMgr : public ::Base, public ::state::Mode<BsMenuRoomMgr>
{
public:
    // BsMenuMgr::s_RoomMgrKind
    enum Kind
    {
        KIND_NONE = 0,
        KIND_ROOM = 1,          // BsMenuRoomLightSwitch
        KIND_MODEL_HOME = 2,    // BsMenuModelHomeBoard
        KIND_CAMPER = 3,        // BsMenuCamper (the RV)
    };

    // (inlined in Create<BsMenuRoomMgr> 0x007EE094)
    BsMenuRoomMgr()
        : m_pLightSwitch(NULL), m_pModelHomeBoard(NULL), m_pCamper(NULL), m_IsDone(0), m_IsCloseRequested(0)
    {
    }
    ~BsMenuRoomMgr(); // 0x00225B94 slot 0x00
    // 0x00225B84 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize(); // 0x0022562C slot 0x0C
    oml::framework::Result Finalize(); // 0x00225838 slot 0x18
    oml::framework::Result Calc(); // 0x00225798 slot 0x24
    oml::framework::Result Draw(); // 0x00225624 slot 0x30

    // the menu goes out (BsMenuMgr: the player left the room)
    void Close(); // 0x002258A8
    // the light switch is on the screen or not
    void SetShown(s8 isShown); // 0x00225828

private:
    // the states (names from the table)
    void State_Wait(); // 0x002253A8 待ち
    void Trans_Wait(); // 0x00225620 待ち
    void State_End(); // 0x002253A0 終了
    void Trans_End(); // 0x002253A4 終了

    static const Info s_StateInfos[2]; // 0x00853F38

public:
    static BsMenuRoomMgr* s_pInstance; // 0x00951038

    BsMenuRoomLightSwitch* m_pLightSwitch;      // 0x38
    BsMenuModelHomeBoard* m_pModelHomeBoard;    // 0x3C
    BsMenuCamper* m_pCamper;                    // 0x40
    u8 m_IsDone;                                // 0x44 the menu is closed (the process stops)
    u8 m_IsCloseRequested;                      // 0x45
};
ASSERT_OFFSET(BsMenuRoomMgr, m_pLightSwitch, 0x38);
ASSERT_SIZE(BsMenuRoomMgr, 0x48);
