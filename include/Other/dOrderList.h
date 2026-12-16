#pragma once

#include "decomp.h"
#include "List/dInstSelect.h"
#include "script/dWordFix.h"
#include "Sv/dSvFgNameExtern.h"

struct SvPlayer;

// The items of a model house that can be ordered (names are ours): BsFtrMgr::EndInitialize collects them from the
// field of the model house (walls and carpets as their item kinds), OrderList shows them. The global belongs to the
// file of BsFtrMgr (dBsFtrMgr.cpp).
struct OrderItemList
{
    static const s32 ITEM_MAX = 128;

    void Add(const SvFgName& item)
    {
        items[num] = item;
        num++;
    }

    SvFgName items[ITEM_MAX];  // 0x000
    u32 num;                   // 0x200
};
ASSERT_SIZE(OrderItemList, 0x204);
extern OrderItemList g_OrderItems;
// the list is emptied (in the file of BsFtrMgr; EndInitialize inlines it; name is ours)
void ClearOrderItems(); // 0x00694048
// (game code) a player by the current stage (a player of SvGardenData +0x20, chosen by the stage of a house; NULL
// elsewhere): the design argument of item::GetName for the names of OrderList, the owner of the mannequins
// (AcFtrMannequin::GetMannequin)
SvPlayer* Func6FB8CC(); // 0x006FB8CC
// (game code) a value of the parameters of an item (OrderList::vf_0x28 tests it for 178)
u8 Func769264(const SvFgName* name); // 0x00769264

// The list of the items of g_OrderItems: wallpapers, carpets and the other items, each group sorted by the sort
// table; the selected one is shown by the FtrPreview. Only the class name is from the RTTI; all other
// names are ours.
// RTTI 9OrderList @ 0x008CD7D8
// vtable 0x008FA754 (vptr 0x008FA75C), offset_to_top 0, 26 entries
class OrderList : public ::InstSelect<8>
{
public:
    static const s32 ITEM_MAX = OrderItemList::ITEM_MAX;

    // (inline, in CatalogBase::Create<OrderList>)
    OrderList() { m_TextLength = 21; }
    virtual ~OrderList(); // 0x006EF658 slot 0x00
    // 0x006EF5FC slot 0x04 (deleting dtor)
    void Finalize() override; // 0x006EF3E4 slot 0x0C
    // (the index of the selected item, not its ID)
    s32 GetSelectedId() const override { return m_Selected; } // 0x00770C6C slot 0x20
    bool vf_0x28() override; // 0x00770C20 slot 0x28
    u32 vf_0x2C() override; // 0x00770C8C slot 0x2C
    bool SetupItems() override; // 0x006EF410 slot 0x34
    void UpdateWait() override; // 0x006EF590 slot 0x60
    script::IWord* GetItemWord(s32 index) override { return &m_Names[index]; } // 0x00770C74 slot 0x64

    script::WordFix<33> m_Names[ITEM_MAX];  // 0x12CC
    SvFgName m_Items[ITEM_MAX];             // 0x40CC
};
ASSERT_OFFSET(OrderList, m_Items, 0x40CC);
ASSERT_SIZE(OrderList, 0x42CC);
