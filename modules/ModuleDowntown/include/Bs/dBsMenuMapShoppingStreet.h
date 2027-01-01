#pragma once

#include "decomp.h"
#include "Bs/dBsMenuMapBase.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "Item/dItemSelectNameWindow.h"
#include "Other/dBase.h"
#include "Other/dLayout.h"
#include "script/dWordFix.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The map of Main Street in the menu (BsMenuMap creates it): the shops are buttons of the layout, the name of the chosen
// one shows in a small window. Class name from the RTTI, all other names are ours.
// vtable +0x13008 in ModuleDowntown.cro, offset_to_top 0, 16 entries
// vtable +0x13050 in ModuleDowntown.cro, offset_to_top -20, 3 entries
class BsMenuMapShoppingStreet : public ::Base, public ::state::Mode<BsMenuMapShoppingStreet>
{
public:
    static const s32 SHOP_NUM = 16;

    BsMenuMapShoppingStreet(); // (inline in its factory 0x007F2698, see Other/dProcessTables.cpp)
    virtual ~BsMenuMapShoppingStreet(); // ModuleDowntown.cro +0x0089C0 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleDowntown.cro +0x00EEA8 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleDowntown.cro +0x00FA7C slot 0x18
    virtual oml::framework::Result Calc(); // ModuleDowntown.cro +0x00F434 slot 0x24
    virtual oml::framework::Result Draw(); // ModuleDowntown.cro +0x00EE70 slot 0x30
    u32 GetTypeMask(); // ModuleDowntown.cro +0x010A1C slot 0x3C

    ::Layout m_MapLayout;                       // 0x0038 map_downtown_00 (BsMenuMapBase)
    ssys::ma::lyt::ArcResAccReader m_Reader;    // 0x0184 Layout/Menu/map_downtown.arc
    ssys::ma::lyt::Animation m_LoopAnims[SHOP_NUM]; // 0x03CC map_downtown_00_loop (the chosen shop)
    // (single members: the original constructs and destroys each one by itself)
    ssys::ma::lyt::Animation m_NgAnim0;         // 0x064C map_downtown_00_ng
    ssys::ma::lyt::Animation m_NgAnim1;         // 0x0674 map_downtown_00_ng
    ssys::ma::lyt::Animation m_NgAnim2;         // 0x069C map_downtown_00_ng
    ssys::ma::lyt::Animation m_NgAnim3;         // 0x06C4 map_downtown_00_ng
    ssys::ma::lyt::Animation m_MuseumAnim;      // 0x06EC map_downtown_00_pos_Museum
    BsMenuMapBase m_Map;                        // 0x0714
    ItemSelectNameWindow m_NameWindow;          // 0xBB00
    ButtonActionControl m_Control;              // 0xBFF0
    ButtonActionNode m_Nodes[SHOP_NUM];         // 0xC0D4
    script::WordFix<21> m_Word;                 // 0xCED4
    u8 m_IsShown;                               // 0xCF18 (BsMenuMap::SetShown)
    u8 m_Unknown0xCF19;                         // 0xCF19
    u8 m_IsReady;                               // 0xCF1A the map takes input (BsMenuMap)
    u8 m_Unknown0xCF1B;                         // 0xCF1B
    u32 m_Unknown0xCF1C[4];                     // 0xCF1C
    u8 m_Unknown0xCF2C;                         // 0xCF2C
    u8 m_Unknown0xCF2D;                         // 0xCF2D
    u32 m_Unknown0xCF30;                        // 0xCF30
    u32 m_Unknown0xCF34;                        // 0xCF34
};
ASSERT_OFFSET(BsMenuMapShoppingStreet, m_Map, 0x714);
ASSERT_OFFSET(BsMenuMapShoppingStreet, m_NameWindow, 0xBB00);
ASSERT_OFFSET(BsMenuMapShoppingStreet, m_Control, 0xBFF0);
ASSERT_OFFSET(BsMenuMapShoppingStreet, m_Word, 0xCED4);
ASSERT_OFFSET(BsMenuMapShoppingStreet, m_IsReady, 0xCF1A);
ASSERT_SIZE(BsMenuMapShoppingStreet, 0xCF38);
