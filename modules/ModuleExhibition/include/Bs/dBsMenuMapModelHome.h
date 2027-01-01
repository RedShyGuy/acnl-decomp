#pragma once

#include "decomp.h"
#include "Bs/dBsMenuMapBase.h"
#include "Bs/dBsMenuMapList.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "Item/dItemSelectNameWindow.h"
#include "Other/dBase.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The map of the Happy Home Showcase in the menu (BsMenuMap creates it): first the three blocks of the exhibition, then
// the map of a block with the list of its model homes. Class name from the RTTI, all other names are ours.
// vtable +0x8648 in ModuleExhibition.cro, offset_to_top 0, 16 entries
// vtable +0x8690 in ModuleExhibition.cro, offset_to_top -20, 3 entries
class BsMenuMapModelHome : public ::Base, public ::state::Mode<BsMenuMapModelHome>
{
public:
    static const s32 BLOCK_NUM = 3;

    BsMenuMapModelHome(); // (inline in its factory 0x007F11CC, see Other/dProcessTables.cpp)
    virtual ~BsMenuMapModelHome(); // ModuleExhibition.cro +0x003FE4 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleExhibition.cro +0x0036BC slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleExhibition.cro +0x004A98 slot 0x18
    virtual oml::framework::Result Calc(); // ModuleExhibition.cro +0x004938 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleExhibition.cro +0x00365C slot 0x30
    u32 GetTypeMask(); // ModuleExhibition.cro +0x006F58 slot 0x3C

    ::Layout m_BlockLayout;                     // 0x0038 map_exbEnt_00 (the blocks)
    ::Layout m_MapLayout;                       // 0x0184 map_exb_00 (BsMenuMapBase)
    ::Layout m_ListLayout;                      // 0x02D0 (BsMenuMapList)
    ssys::ma::lyt::ArcResAccReader m_Reader;    // 0x041C Layout/Menu/map_exb.arc
    ssys::ma::lyt::Animation m_BlockLayoutInAnim;       // 0x0664 map_exbEnt_00_in
    ssys::ma::lyt::Animation m_BlockLayoutOutAnim;      // 0x068C map_exbEnt_00_out
    ssys::ma::lyt::Animation m_BlockInAnims[BLOCK_NUM];  // 0x06B4 map_exb_00_in_block_%02d
    ssys::ma::lyt::Animation m_BlockOutAnims[BLOCK_NUM]; // 0x072C map_exb_00_out_block_%02d
    ssys::ma::lyt::Animation m_ButtonInAnim;    // 0x07A4 map_exb_00_in_btn
    ssys::ma::lyt::Animation m_ButtonOutAnim;   // 0x07CC map_exb_00_out_btn
    ssys::ma::lyt::Animation m_InfoLoopAnim;    // 0x07F4 map_exbEnt_00_loop_info_00
    ssys::ma::lyt::Animation m_ListInAnim;      // 0x081C map_exb_00_in_list (the map makes room for the list)
    ssys::ma::lyt::Animation m_ListOutAnim;     // 0x0844 map_exb_00_out_list
    ButtonActionControl m_BlockControl;         // 0x086C
    ButtonActionNode m_BlockNodes[BLOCK_NUM];   // 0x0950 B_btn_%02d of map_exbEnt_00
    ButtonActionControl m_MiniMapControl;       // 0x0BF0
    ButtonActionNode m_MiniMapNode;             // 0x0CD4 B_mp_mini of map_exb_00 (back to the blocks)
    BsMenuMapBase m_Map;                        // 0x0DB4
    BsMenuMapList m_List;                       // 0xC1A0
    ItemSelectNameWindow m_NameWindow;          // 0xEAE4
    u8 m_IsShown;                               // 0xEFD4 (BsMenuMap::SetShown)
    u8 m_Unknown0xEFD5;                         // 0xEFD5
    u8 m_Unknown0xEFD6;                         // 0xEFD6
    u8 m_Unknown0xEFD7;                         // 0xEFD7
    u8 m_Unknown0xEFD8;                         // 0xEFD8
    u8 m_Unknown0xEFD9;                         // 0xEFD9
    u8 m_IsReady;                               // 0xEFDA the map takes input (BsMenuMap)
    u8 m_Unknown0xEFDB;                         // 0xEFDB
    u8 m_Unknown0xEFDC;                         // 0xEFDC
    u8 m_Unknown0xEFDD;                         // 0xEFDD
    u8 m_Unknown0xEFDE;                         // 0xEFDE
    u32 m_Unknown0xEFE0;                        // 0xEFE0
    u32 m_Unknown0xEFE4;                        // 0xEFE4
    u32 m_Unknown0xEFE8;                        // 0xEFE8
};
ASSERT_OFFSET(BsMenuMapModelHome, m_Reader, 0x41C);
ASSERT_OFFSET(BsMenuMapModelHome, m_BlockControl, 0x86C);
ASSERT_OFFSET(BsMenuMapModelHome, m_Map, 0xDB4);
ASSERT_OFFSET(BsMenuMapModelHome, m_List, 0xC1A0);
ASSERT_OFFSET(BsMenuMapModelHome, m_NameWindow, 0xEAE4);
ASSERT_OFFSET(BsMenuMapModelHome, m_IsReady, 0xEFDA);
ASSERT_SIZE(BsMenuMapModelHome, 0xEFEC);
