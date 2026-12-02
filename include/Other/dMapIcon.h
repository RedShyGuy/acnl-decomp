#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"
#include "Other/dIconBase.h"

// An icon of the town map (BsMenuMapBase): one of three layouts (map_icon_00, map_icon_exb_00, map_icon_01) whose
// animation map_icon_*_kind picks the picture of the icon type; the position animation, a blinking loop for the
// selected icon and a size. Class name from the RTTI, all other names are ours (the meaning of the types comes from
// the map code, see BsMenuMapBase).
// RTTI 7MapIcon @ 0x008CD3C0
// vtable 0x008F9160 (vptr 0x008F9168), offset_to_top 0, 7 entries
class MapIcon : public ::IconBase
{
public:
    // the layouts
    enum LayoutKind : u8
    {
        LAYOUT_ICON_00 = 0,     // map_icon_00
        LAYOUT_EXB = 1,         // map_icon_exb_00 (with the size animation)
        LAYOUT_ICON_01 = 2,     // map_icon_01 (no touch animations)
        LAYOUT_KIND_NUM = 3,
    };
    // the icon types (the first of each layout; the others count up from it)
    static const u32 TYPE_NUM = 38;

    MapIcon(); // 0x0060F098 (name after the RTTI)
    // 0x0060F160 slot 0x04 (deleting dtor)
    virtual ~MapIcon(); // 0x0060F1DC slot 0x00
    void Animate() override; // 0x0060EC68 slot 0x0C
    void Draw() override; // 0x0060EF54 slot 0x10
    void Update() override; // 0x0060EF94 slot 0x14
    // the layout of the kind is built with its animations
    virtual void Setup(ssys::ma::lyt::ArcResAccReader* reader, u8 kind, u8 isUpperScreen); // 0x0060EC8C slot 0x18

    // the position of the icon (the translation of N_All)
    void GetPosition(nn::math::VEC3* pos) const; // 0x0060E8E4
    void SetPosition(const nn::math::VEC3& pos); // 0x0060E8F8
    // the picture of the icon type (and its bounding pane and group)
    void SetType(u8 type); // 0x0060E908
    void SetSize(f32 frame); // 0x0060EAE4
    // the selected icon blinks
    void StartLoop(); // 0x0060EB6C
    void StopLoop(); // 0x0060EBA4
    // the icons of the types 13 and 14 look to the other side when the ocean is on the left
    void UpdateFlip(u8 type); // 0x0060EBF8

    static u8 s_FirstTypes[LAYOUT_KIND_NUM]; // 0x00954400
    static const char* s_LayoutNames[LAYOUT_KIND_NUM]; // 0x00954430
    static const char* s_BoundingNames[TYPE_NUM]; // 0x0095443C
    static const char* s_GroupNames[TYPE_NUM]; // 0x009544D4

    u8 m_Frame;                                 // 0x268 the frame of the kind animation (type - first type)
    u8 m_IsVillager;                            // 0x269 (BsMenuMapBase: the house of a villager)
    u8 m_Kind;                                  // 0x26A LayoutKind
    u8 m_IsLoop;                                // 0x26B
    u8 m_IsUpperScreen;                         // 0x26C drawn on the upper screen (no touch)
    ssys::ma::lyt::Animation m_LoopAnim;        // 0x270 *_loop
    ssys::ma::lyt::Animation m_KindAnim;        // 0x298 *_kind
    ssys::ma::lyt::Animation m_SizeAnim;        // 0x2C0 *_size (LAYOUT_EXB)
    ssys::ma::lyt::Animation m_PositionAnim;    // 0x2E8 *_pos
    nw::lyt::Pane* m_pIconPane;                 // 0x310 N_All
};
ASSERT_OFFSET(MapIcon, m_LoopAnim, 0x270);
ASSERT_OFFSET(MapIcon, m_pIconPane, 0x310);
ASSERT_SIZE(MapIcon, 0x314);
