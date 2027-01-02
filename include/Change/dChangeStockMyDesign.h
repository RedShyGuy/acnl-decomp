#pragma once

#include "decomp.h"
#include "Change/dChangeListBase.h"
#include "Other/dDragIconGroup.h"
#include "Other/dMyDesignDragIconNode.h"
#include "ssys/ma/dHeapAllocator.h"
#include "state/dMode.h"

struct SvMyDesign;

// The designs stored at the Able Sisters as a list (cng_base with the sub layout cng_dsgn): three holders of six pages of
// four designs (svholder::MyDesign), shown as design icons. Class name from the RTTI, all other names are ours.
// RTTI 19ChangeStockMyDesign @ 0x008CC9D0
// vtable 0x008F4F9C (vptr 0x008F4FA4), offset_to_top 0, 9 entries
// vtable 0x008F4FC8 (vptr 0x008F4FD0), offset_to_top -2624, 3 entries
// vtable 0x008F4FDC (vptr 0x008F4FE4), offset_to_top -6280, 3 entries
class ChangeStockMyDesign : public ::ChangeListBase, public ::state::Mode<ChangeStockMyDesign>
{
public:
    static const u32 ICON_NUM = 4;

    ChangeStockMyDesign(); // 0x002F93C0 (name after the RTTI)
    // 0x002F94B8 (deleting dtor)
    // 0x002F94B8 (deleting dtor)
    // 0x007787D4 (thunk 6280)
    // 0x00776250 (thunk 2624)
    // 0x0077623C (deleting thunk 2624)
    // 0x007787BC (deleting thunk 6280)
    ~ChangeStockMyDesign() // 0x002F94E0 slot 0x00
    {
        // (only the members are destroyed)
    }
    // the icon textures and their heap (a nop at the end falls into ChangeListBase::Finalize)
    void Finalize(); // 0x00267D40 slot 0x0C
    // the icons of the current page
    void UpdateList(); // 0x002F8B44 slot 0x20

    // the list and the icons (once; the icons get the node indices from firstIndex + 6, the textures their own heap)
    bool Setup(s32 firstIndex, ssys::ma::lyt::ArcResAccReader* reader); // 0x002F866C
    // the design at a node index is removed from the storage
    void ClearDesign(s32 index); // 0x002F81BC
    // the parent pane of the icon of a node index
    nw::lyt::Pane* GetParentPane(s32 index); // 0x002F89F4
    // the icon of a node index of the control
    void UpdateIcon(s32 index); // 0x002F8270
    // the design at a node index is replaced by design
    void SetDesign(s32 index, const SvMyDesign* design); // 0x002F91BC
    // (inline copies) the node index is one of the icons / a design is stored there / the design stored there
    bool IsIconIndex(s32 index) const; // 0x007244E4
    bool HasDesign(s32 index); // 0x00724510
    SvMyDesign* GetDesign(s32 index); // 0x0072457C
    // (inline) the slot of a node index (-1: not an icon)
    s32 GetSlot(s32 index) const
    {
        if (m_FirstIconIndex <= index && index < m_FirstIconIndex + ICON_NUM) {
            return index - m_FirstIconIndex;
        }
        return -1;
    }

    ssys::ma::HeapAllocator m_Allocator;           // 0x18AC the icon textures
    MyDesignDragIconNode m_Icons[ICON_NUM];        // 0x18B4
    DragIconGroup m_IconGroup;                     // 0x22F4
    s32 m_FirstIconIndex;                          // 0x2434 the index of the first icon in the control
    bool m_IsSetUp;                                // 0x2438
};
ASSERT_OFFSET(ChangeStockMyDesign, m_Allocator, 0x18AC);
ASSERT_OFFSET(ChangeStockMyDesign, m_Icons, 0x18B4);
ASSERT_OFFSET(ChangeStockMyDesign, m_IconGroup, 0x22F4);
ASSERT_OFFSET(ChangeStockMyDesign, m_FirstIconIndex, 0x2434);
ASSERT_SIZE(ChangeStockMyDesign, 0x243C);
