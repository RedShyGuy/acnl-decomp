#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "Other/dExplainPlateBase.h"

// A plate with a button (the explanation of the item can be chosen; the middle row of BsMenuExplainPlate). Class name
// from the RTTI, all other names are ours.
// RTTI 12ExplainPlate @ 0x008CB794
// vtable 0x008EE684 (vptr 0x008EE68C), offset_to_top 0, 5 entries
class ExplainPlate : public ::ExplainPlateBase
{
public:
    ExplainPlate(); // 0x00200F50
    // 0x00200FA4 (deleting dtor)
    ~ExplainPlate() override; // 0x00200FE8 slot 0x00
    // the button while the plate is shown
    void Update() override; // 0x00200F04 slot 0x08
    // B_fish_00 / B_insct_00 with the animations plt_btn_*
    void SetupButton(ssys::ma::lyt::ArcResAccReader* reader, bool isFish) override; // 0x00200D78 slot 0x0C
    // T_Fitm_00 / T_Iitm_00
    void SetupName(bool isFish) override; // 0x00200D1C slot 0x10

    ButtonActionNode m_Button;          // 0x21C
    ButtonActionControl m_Control;      // 0x2FC
};
ASSERT_OFFSET(ExplainPlate, m_Button, 0x21C);
ASSERT_OFFSET(ExplainPlate, m_Control, 0x2FC);
ASSERT_SIZE(ExplainPlate, 0x3E0);
