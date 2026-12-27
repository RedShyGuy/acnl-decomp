#pragma once

#include "decomp.h"
#include "Button/dButtonActionAllGroupBindNode.h"
#include "Button/dButtonActionControlTouchOkAnmSwitch.h"
#include "Other/dLayout.h"
#include "script/dRenderGarden.h"
#include "ssys/ma/lyt/dAnimation.h"

namespace ssys {
namespace ma {
namespace lyt {
class ArcResAccReader;
} // namespace lyt
} // namespace ma
} // namespace ssys

// A field of the bingo card (BsMenuBingoCard): an own layout with its number, a button that punches the field when its
// number was drawn, and the loop animation of a line. Class name from the RTTI, all other names are ours.
// RTTI 13BingoMassBase @ 0x008CB8AC
// vtable 0x008EEC94 (vptr 0x008EEC9C), offset_to_top 0, 6 entries
class BingoMassBase
{
public:
    // the layer of the layouts
    static const u8 LAYER = 149;

    // (inline in the constructors of the derived classes and of BsMenuBingoCard)
    BingoMassBase() : m_Number(0), m_Index(0), m_Text(3) {}
    virtual ~BingoMassBase() {} // 0x00213DBC slot 0x00
    // 0x00213D50 slot 0x04 (deleting dtor)
    // the layout and its animations, then SetupButton
    virtual void Setup(ssys::ma::lyt::ArcResAccReader* reader) = 0; // slot 0x08
    // the number of the field (0: the field is punched)
    virtual void SetNumber(u32 number); // 0x00213CD4 slot 0x0C
    virtual void SetupButton(ssys::ma::lyt::ArcResAccReader* reader); // 0x00213B9C slot 0x10
    // the field is punched: the ok animations at their end, the button inactive
    virtual void Punch(); // 0x00213A7C slot 0x14

    ::Layout m_Layout;                               // 0x004 event_bng_flsh
    ssys::ma::lyt::Animation m_LoopAnim;             // 0x150 _roop (a line of punched fields)
    ssys::ma::lyt::Animation m_TouchOkAnim;          // 0x178 _touch_ok
    ssys::ma::lyt::Animation m_SelectOkAnim;         // 0x1A0 _select_ok
    ButtonActionAllGroupBindNode m_Node;             // 0x1C8 B_flsh_00
    ButtonActionControlTouchOkAnmSwitch m_Control;   // 0x2FC
    u32 m_Number;                                    // 0x430 (0: punched)
    u32 m_Index;                                     // 0x434 on the card (0..24)
    script::RenderGarden m_Text;                     // 0x438 T_nmbr_00
};
ASSERT_OFFSET(BingoMassBase, m_Node, 0x1C8);
ASSERT_OFFSET(BingoMassBase, m_Control, 0x2FC);
ASSERT_OFFSET(BingoMassBase, m_Number, 0x430);
ASSERT_OFFSET(BingoMassBase, m_Text, 0x438);
ASSERT_SIZE(BingoMassBase, 0x4FC);
