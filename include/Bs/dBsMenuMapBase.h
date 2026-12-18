#pragma once

#include "decomp.h"
#include "nn/math/math_Vector2.h"
#include "Other/dMapIcon.h"
#include "script/dWordFix.h"
#include "ssys/ma/lyt/dAnimation.h"

class Layout;
namespace nw {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw
namespace script {
class IWord;
} // namespace script
namespace ssys {
namespace ma {
namespace lyt {
class ArcResAccReader;
class Layout;
} // namespace lyt
} // namespace ma
} // namespace ssys

// The map of the town in the menus (map, public works, signs): the map layout of the owner with its in/out animations
// and the icons on it: the houses of the players and the villagers, the buildings, the public works projects (with
// construction signs), the players of an island tour, a list of further houses, the player and one more marker. The
// icons are placed by unit (16 per acre) and selected by touch or with the cursor (they blink). Class name from the
// RTTI, all other names are ours.
// RTTI 13BsMenuMapBase @ 0x008CB934
// vtable 0x008EEFC8 (vptr 0x008EEFD0), offset_to_top 0, 2 entries
class BsMenuMapBase
{
public:
    // the layout of the map (names are ours)
    struct Description
    {
        ssys::ma::lyt::ArcResAccReader* arcReader;  // 0x0
        ::Layout* layout;                           // 0x4
        const char* name;                           // 0x8
    };
    // the icon groups (m_SelectKind; 0: none)
    enum SelectKind : u8
    {
        SELECT_NONE = 0,
        SELECT_HOUSE = 1,
        SELECT_BUILDING = 2,
        SELECT_PROJECT = 3,
        SELECT_HOUSE_LIST = 4,
        SELECT_MARKER = 5,
    };
    static const s32 HOUSE_NUM = 14;
    static const s32 BUILDING_NUM = 10;
    static const s32 PROJECT_NUM = 8;
    static const s32 TOUR_PLAYER_NUM = 8;
    static const s32 HOUSE_LIST_NUM = 16;
    static const s32 SORT_NUM = 25;
    // m_InOutAnims
    static const u32 ANIM_IN = 0;
    static const u32 ANIM_OUT = 1;

    BsMenuMapBase(); // 0x00223694
    virtual ~BsMenuMapBase(); // 0x00223848 slot 0x00
    // 0x00223838 slot 0x04 (deleting dtor)

    // the layout, the fonts, the in/out animations; then Load
    void Setup(const Description* description, bool isUpperScreen); // 0x00222C88
    // the icons are set up in steps (one per call; true when done)
    bool Load(); // 0x00220C7C
    // the scale of the units from the size of the map pane (and its offset by the stage kind)
    void SetupScale(const char* paneName); // 0x002206CC
    // the texture of an acre (the small one with "_s")
    void SetAcreTexture(const char* paneName, u16 acre, bool isSmall); // 0x0022323C
    void Finalize(); // 0x00223478
    void Update(); // 0x00222E90
    void Draw(); // 0x00222B3C

    // the in/out animations
    void SetInOutFrame(u32 index, f32 frame); // 0x00223580
    void ResetInOutAnim(u32 index); // 0x002235EC
    void UnbindInOutAnim(u32 index); // 0x002203C0
    // the icons follow the map pane
    void UpdateIconPositions(); // 0x00220410

    // the icons: an icon at a unit, the field objects of a list, the structures
    void PlaceIcon(s32 unitX, s32 unitZ, MapIcon* icon, bool isTouchable); // 0x002202A0
    void PlaceFieldObjects(u32 bookId, bool isTouchable); // 0x00221250 (bookId: AddressBookId)
    MapIcon* GetStructureIcon(u8 structure); // 0x002224F4
    void AddBuildingIcon(s32 unitX, s32 unitZ, u8 type, bool isTouchable); // 0x00221C88
    void UpdateTourPlayerIcons(); // 0x00220B40
    void SetupHouseListIcons(u32 listType, u32 section, bool isPlayerIconShown); // 0x002223A4
    void UpdatePlayerIcon(); // 0x002213D4
    void UpdateMarkerIcon(); // 0x0022172C
    void HideHouseListIcons(); // 0x00221940
    void HideIcons(); // 0x002233B0
    void ClearBoundings(); // 0x00222AB8

    // the selection
    void ClearSelection(); // 0x0022119C
    void SelectHouseIcon(s32 index); // 0x00221618
    void SelectBuildingIcon(s32 index); // 0x002211E4
    void SelectHouseListIcon(s32 index); // 0x00221C1C
    void SelectMarkerIcon(); // 0x00221AA0
    // the next icon of a group with the cursor (true when one is selected)
    bool SelectByCursor(s32 group, bool isDecided); // 0x00221EC0
    // (inline) the icon blinks as the selected one
    DECOMP_ALWAYS_INLINE void SelectIcon(MapIcon* icon, u8 kind, s32 index)
    {
        if (m_pSelected != icon && m_pSelected != NULL && m_pSelected->m_IsLoop == 1) {
            m_pSelected->StopLoop();
        }
        m_pSelected = icon;
        m_SelectKind = kind;
        m_SelectedIndex = index;
        if (icon->m_IsLoop == 0) {
            icon->StartLoop();
        }
    }
    // (inline) the next free building / project icon with a type
    DECOMP_ALWAYS_INLINE MapIcon* NextBuildingIcon(u8 type)
    {
        MapIcon* icon = &m_BuildingIcons[m_BuildingNum];
        icon->SetType(type);
        m_BuildingNum++;
        return icon;
    }
    DECOMP_ALWAYS_INLINE MapIcon* NextProjectIcon(u8 type)
    {
        MapIcon* icon = &m_ProjectIcons[m_ProjectNum];
        icon->SetType(type);
        m_ProjectNum++;
        return icon;
    }
    // the icons in the order of their height (drawn from back to front)
    void AddToSortList(MapIcon* icon); // 0x00221978
    DECOMP_NOINLINE void RebuildSortList(); // 0x00221D4C

    // the texts (in m_Text)
    const script::IWord* GetMapNameText(u32 index); // 0x00220830
    const script::IWord* GetHouseOwnerText(s32 index); // 0x002208F4
    const script::IWord* GetBuildingText(u32 index); // 0x00220A7C
    const script::IWord* GetTitleText(); // 0x00221680
    const script::IWord* GetHouseListText(u32 section, u32 index); // 0x002218C4
    const script::IWord* GetTourText(u32 index); // 0x00221B18

    static const u8 s_CursorTypes[8]; // 0x00950C58
    static const char* s_InOutGroups[2]; // 0x00950C60
    static const char* s_InOutAnimNames[4]; // 0x00950C68
    static const u8 s_MapNameLabels[15]; // 0x00950C78
    static const u8 s_TourLabels[10]; // 0x00950C87
    static const u8 s_BuildingLabels[16]; // 0x00950C91

    MapIcon m_HouseIcons[HOUSE_NUM];              // 0x0004 0..3 the players, 4..13 the villagers
    MapIcon m_BuildingIcons[BUILDING_NUM];        // 0x2B1C
    MapIcon m_ProjectIcons[PROJECT_NUM];          // 0x49E4 (map_icon_01)
    MapIcon m_TourPlayerIcons[TOUR_PLAYER_NUM];   // 0x6284 (map_icon_01; the Balloon-Hunt Tour)
    MapIcon m_HouseListIcons[HOUSE_LIST_NUM];     // 0x7B24 (map_icon_exb_00)
    MapIcon m_MarkerIcon;                         // 0xAC64
    MapIcon m_PlayerIcon;                         // 0xAF78
    MapIcon* m_pSelected;                         // 0xB28C
    MapIcon* m_SortList[SORT_NUM];                // 0xB290
    ssys::ma::lyt::Layout* m_pLayout;             // 0xB2F4
    ssys::ma::lyt::ArcResAccReader* m_pArcReader; // 0xB2F8
    ssys::ma::lyt::Animation m_InOutAnims[2];     // 0xB2FC
    nw::lyt::Pane* m_pMapPane;                    // 0xB34C N_map
    script::WordFix<21> m_Text;                   // 0xB350
    nn::math::VEC2 m_WindowCenter;                // 0xB394 N_mp_win_00
    nn::math::VEC2 m_WindowHalfSize;              // 0xB39C
    u8 m_IsUpperScreen;                           // 0xB3A4
    u8 m_IsPlayerIconShown;                       // 0xB3A5
    u8 m_IsUpdateEnabled;                         // 0xB3A6
    u8 m_IsIrregular;                             // 0xB3A7 the animations in_irre_00/out_irre_00
    u8 m_SelectKind;                              // 0xB3A8 SelectKind
    s32 m_ProjectNum;                             // 0xB3AC
    s32 m_BuildingNum;                            // 0xB3B0
    s32 m_Unknown0xB3B4;                          // 0xB3B4
    s32 m_CursorIndex;                            // 0xB3B8
    s32 m_LoadStep;                               // 0xB3BC
    s32 m_SelectedIndex;                          // 0xB3C0
    s32 m_SortNum;                                // 0xB3C4
    s32 m_Unknown0xB3C8;                          // 0xB3C8
    s32 m_Unknown0xB3CC;                          // 0xB3CC
    f32 m_UnitScale;                              // 0xB3D0 one unit in the layout
    nn::math::VEC2 m_AcreNum;                     // 0xB3D4 the acres of the map
    nn::math::VEC2 m_AcreSize;                    // 0xB3DC the size of an acre pane
    nn::math::VEC2 m_MapOffset;                   // 0xB3E4
};
ASSERT_OFFSET(BsMenuMapBase, m_BuildingIcons, 0x2B1C);
ASSERT_OFFSET(BsMenuMapBase, m_ProjectIcons, 0x49E4);
ASSERT_OFFSET(BsMenuMapBase, m_TourPlayerIcons, 0x6284);
ASSERT_OFFSET(BsMenuMapBase, m_HouseListIcons, 0x7B24);
ASSERT_OFFSET(BsMenuMapBase, m_MarkerIcon, 0xAC64);
ASSERT_OFFSET(BsMenuMapBase, m_pSelected, 0xB28C);
ASSERT_OFFSET(BsMenuMapBase, m_pLayout, 0xB2F4);
ASSERT_OFFSET(BsMenuMapBase, m_pMapPane, 0xB34C);
ASSERT_OFFSET(BsMenuMapBase, m_Text, 0xB350);
ASSERT_OFFSET(BsMenuMapBase, m_IsUpperScreen, 0xB3A4);
ASSERT_OFFSET(BsMenuMapBase, m_LoadStep, 0xB3BC);
ASSERT_OFFSET(BsMenuMapBase, m_UnitScale, 0xB3D0);
ASSERT_SIZE(BsMenuMapBase, 0xB3EC);
