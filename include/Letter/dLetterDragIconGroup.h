#pragma once

#include "decomp.h"
#include "Other/dDragIconGroup.h"

class LetterDragIconNode;

// The letter icons of a letter window (class name from the RTTI, all other names are ours): the animations of the icons
// are the ltr_icon ones, the group adds ltr_icon_ng (the disabled icon).
// RTTI 19LetterDragIconGroup @ 0x008CCA14
// vtable 0x008F50B0 (vptr 0x008F50B8), offset_to_top 0, 2 entries
// vtable 0x008F50C0 (vptr 0x008F50C8), offset_to_top -12, 2 entries
class LetterDragIconGroup : public ::DragIconGroup
{
public:
    // the first words of DragIconGroup::SetupArg (the animations of the icons are fixed)
    struct SetupArg
    {
        const ssys::ma::lyt::ResAccInterface* markerResAcc;  // 0x00
        ssys::ma::lyt::Layout* layout;                       // 0x04
        nw::lyt::Pane* marker;                               // 0x08
        nw::lyt::Group* markerGroup;                         // 0x0C
        const char* markerAnim;                              // 0x10
        const ssys::ma::lyt::ResAccInterface* resAcc;        // 0x14
    };

    LetterDragIconGroup(); // 0x002F9AC0
    // 0x002F9AE0 (deleting dtor)
    // 0x00774234 (thunk)
    // 0x007741DC (deleting thunk)
    ~LetterDragIconGroup() {} // 0x002F9B38 slot 0x00

    void Setup(const SetupArg& arg); // 0x002F9828
    // the icon gets the animations of the group and rests on pane
    void AddNode(LetterDragIconNode* node, nw::lyt::Pane* pane); // 0x002F9918
};
ASSERT_SIZE(LetterDragIconGroup, 0x140);
