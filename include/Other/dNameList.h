#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"
#include "script/dRenderGarden.h"

namespace nw {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw

// A row of the name list of the map (BsMenuMapList): the name text, its pane and the entry it shows. Class name from
// the RTTI, the member names are ours.
// RTTI 8NameList @ 0x008CD514
// vtable 0x008F9CB4 (vptr 0x008F9CBC), offset_to_top 0, 2 entries
class NameList
{
public:
    NameList(); // 0x006ABD78 (name after the RTTI)
    // 0x006ABDBC slot 0x04 (deleting dtor)
    virtual ~NameList(); // 0x006ABDDC slot 0x00

    script::RenderGarden m_Text;        // 0x04 T_msg
    nw::lyt::Pane* m_pPane;             // 0xC8 N_icon (the row)
    nn::math::VEC3 m_BasePosition;      // 0xCC
    u32 m_Unknown0xD8;                  // 0xD8
    f32 m_BaseY;                        // 0xDC
    u8 m_Id;                            // 0xE0 the entry (255: none)
    u8 m_Kind;                          // 0xE1
};
ASSERT_OFFSET(NameList, m_pPane, 0xC8);
ASSERT_OFFSET(NameList, m_Id, 0xE0);
ASSERT_SIZE(NameList, 0xE4);
