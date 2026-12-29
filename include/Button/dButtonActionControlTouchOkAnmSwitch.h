#pragma once

#include "decomp.h"
#include "Button/dButtonActionAllGroupBindNode.h"
#include "Button/dButtonActionControl.h"

// A control of ButtonActionAllGroupBindNodes: it gives them a second pair of ok animations too, which they play instead
// of the normal ones while their m_IsOkAlt is set (only the game code uses it; class name from the RTTI, the other names
// are ours).
// RTTI 35ButtonActionControlTouchOkAnmSwitch @ 0x008CD148
// vtable 0x008F82CC (vptr 0x008F82D4), offset_to_top 0, 15 entries
class ButtonActionControlTouchOkAnmSwitch : public ::ButtonActionControl
{
public:
    // Description with the names of the second ok animations
    struct Description
    {
        ssys::ma::lyt::ResAccInterface* resAcc;  // 0x00
        ssys::ma::lyt::Layout* layout;           // 0x04
        nw::lyt::Bounding* bounding;             // 0x08
        const char* touch;                       // 0x0C the names of the animations (NULL: none)
        const char* select;                      // 0x10
        const char* touchOk;                     // 0x14
        const char* selectOk;                    // 0x18
        const char* touchOkAlt;                  // 0x1C
        const char* selectOkAlt;                 // 0x20
        s32 cursorTimer;                         // 0x24
        Predicate checkInput;                    // 0x28
    };
    ASSERT_SIZE(Description, 0x2C);

    ButtonActionControlTouchOkAnmSwitch(); // 0x004DC1D8 (name after the RTTI)
    ~ButtonActionControlTouchOkAnmSwitch() {} // 0x004DC22C slot 0x00
    // 0x004DC200 slot 0x04 (deleting dtor)
    // 0x004DC200 slot 0x04 (deleting dtor)

    void Initialize(const Description& desc); // 0x004DC044
    // the node gets the animations of the control (if updateAnimations) and is appended
    void AddNode(ButtonActionAllGroupBindNode* node, bool updateAnimations); // 0x004DC110

    ssys::ma::lyt::Animation m_TouchOkAlt;   // 0x0E4
    ssys::ma::lyt::Animation m_SelectOkAlt;  // 0x10C
};
ASSERT_SIZE(ButtonActionControlTouchOkAnmSwitch, 0x134);
