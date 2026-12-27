#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "script/dRenderGarden.h"

class SvFgName;
namespace nw {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw
namespace ssys {
namespace ma {
namespace lyt {
class ArcResAccReader;
} // namespace lyt
} // namespace ma
} // namespace ssys

// A plate of the explanation plates of the insects and fish (BsMenuExplainPlate; Layout/plate/plt_btn.bclyt): the icon
// and the name of an item. Class name from the RTTI, all other names are ours.
// RTTI 16ExplainPlateBase @ 0x008CC318
// vtable 0x008F29CC (vptr 0x008F29D4), offset_to_top 0, 5 entries
class ExplainPlateBase
{
public:
    ExplainPlateBase(); // 0x002B84BC
    // 0x002B84F4 (deleting dtor)
    virtual ~ExplainPlateBase() {} // 0x002B851C slot 0x00
    // the input of the plate (empty here)
    virtual void Update(); // 0x002B84B8 slot 0x08
    // the button of the plate (empty here; isFish: the fish panes, else the insect panes)
    virtual void SetupButton(ssys::ma::lyt::ArcResAccReader* reader, bool isFish); // 0x002B84B4 slot 0x0C
    // the text box of the name (empty here)
    virtual void SetupName(bool isFish); // 0x002B84B0 slot 0x10

    // the icon of the item (P_Ficn_00 / P_Iicn_00, the texture "<icon>.bclim" of the reader)
    void SetIcon(ssys::ma::lyt::ArcResAccReader* reader, const SvFgName* item, bool isFish); // 0x002B8318

    ::Layout m_Layout;                  // 0x004
    nw::lyt::Pane* m_pRootPane;         // 0x150 N_all_00 (its visibility shows the plate)
    script::RenderGarden m_Name;        // 0x154 (21 characters)
    s32 m_Index;                        // 0x218 the index of the item in the list
};
ASSERT_OFFSET(ExplainPlateBase, m_Layout, 0x4);
ASSERT_OFFSET(ExplainPlateBase, m_pRootPane, 0x150);
ASSERT_OFFSET(ExplainPlateBase, m_Name, 0x154);
ASSERT_OFFSET(ExplainPlateBase, m_Index, 0x218);
ASSERT_SIZE(ExplainPlateBase, 0x21C);
