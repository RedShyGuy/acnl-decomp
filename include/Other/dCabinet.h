#pragma once

#include "decomp.h"
#include "Change/dChangeListBase.h"
#include "Item/dItemDragIconGroup.h"
#include "Item/dItemDragIconNode.h"

class SvFgName;
namespace ssys {
namespace ma {
namespace lyt {
class ArcResAccReader;
} // namespace lyt
} // namespace ma
} // namespace ssys

// The base of the item storages shown as a list of pages of ten item icons (the dressers, ChangeStockItem, and the
// secret storage, ChangeStockWarehouse; the menu BsMenuChest uses them through this interface). Class name from the
// RTTI, all other names are ours.
// RTTI 7Cabinet @ 0x008CD39C
// vtable 0x008F907C (vptr 0x008F9084), offset_to_top 0, 17 entries
// vtable 0x008F90C8 (vptr 0x008F90D0), offset_to_top -2624, 3 entries
class Cabinet : public ::ChangeListBase
{
public:
    static const s32 ICON_NUM = 10;

    // (inline in the derived constructors)
    Cabinet() : m_IsSetUp(false), m_FirstIconIndex(0) {}
    // 0x0060CCC0 (deleting dtor)
    // 0x0077634C (thunk)
    // 0x007762FC (deleting thunk)
    ~Cabinet() {} // 0x0060CD10 slot 0x00

    // the items of the current page
    void UpdateList() = 0; // slot 0x20
    // the list and the icons (once; the icons get the node indices from firstIndex + 6)
    virtual bool Setup(s32 firstIndex, ssys::ma::lyt::ArcResAccReader* reader) = 0; // slot 0x24
    // the slot of a node index (-1: not an icon)
    virtual s32 GetSlot(s32 index) = 0; // slot 0x28
    // the node index is one of the icons
    virtual bool IsIconIndex(s32 index) = 0; // slot 0x2C
    // the icon of a node index is drawn again
    virtual void UpdateIcon(s32 index) = 0; // slot 0x30
    // the item of a node index
    virtual const SvFgName* GetItem(s32 index) = 0; // slot 0x34
    // the item is put into the slot of a node index
    virtual void SetItem(s32 index, const SvFgName* item) = 0; // slot 0x38
    // the parent pane of the icon of a node index
    virtual nw::lyt::Pane* GetParentPane(s32 index) = 0; // slot 0x3C
    // the node index of the first empty slot of the current page (-1: none)
    virtual s32 GetEmptyIndex() = 0; // slot 0x40

    // (inline) the icon of a slot (the first one for -1)
    ItemDragIconNode& GetIcon(s32 slot)
    {
        if (slot < 0) {
            slot = 0;
        }
        return m_Icons[slot];
    }

    ItemDragIconNode m_Icons[ICON_NUM];            // 0x1888
    ItemDragIconGroup m_IconGroup;                 // 0x3AC0
    bool m_IsSetUp;                                // 0x3CA0
    s32 m_FirstIconIndex;                          // 0x3CA4 the index of the first icon in the control
};
ASSERT_OFFSET(Cabinet, m_Icons, 0x1888);
ASSERT_OFFSET(Cabinet, m_IconGroup, 0x3AC0);
ASSERT_OFFSET(Cabinet, m_IsSetUp, 0x3CA0);
ASSERT_OFFSET(Cabinet, m_FirstIconIndex, 0x3CA4);
ASSERT_SIZE(Cabinet, 0x3CA8);
