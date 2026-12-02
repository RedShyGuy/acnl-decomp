#pragma once

#include "decomp.h"
#include "Other/dInOutAnimation.h"
#include "Other/dInOutWindowInButton.h"
#include "script/dRenderGarden.h"

namespace nw {
namespace lyt {
class Group;
class Pane;
} // namespace lyt
} // namespace nw

// The list of the initiatives of LifeSupportWindow: four buttons with the title (STR_LifeSupport_Title) and the time
// limit (STR_LifeSupport_Limit) of the initiatives of the player and a stamp for the completed ones. Class name from the
// RTTI, all other names are ours.
// RTTI 11ContentList @ 0x008CB2B4
// vtable 0x008ECAF4 (vptr 0x008ECAFC), offset_to_top 0, 17 entries
class ContentList : public ::InOutWindowInButton<4>
{
public:
    static const s32 ITEM_NUM = 4;

    // an initiative of the list
    struct Item
    {
        Item() : m_Title(64), m_Limit(32) {} // 0x001C7F64
        ~Item() {} // 0x005E3C4C (folded)

        script::RenderGarden m_Title;          // 0x000 T_header_NN
        script::RenderGarden m_Limit;          // 0x0C4 T_limit_NN
    };

    // (inline in LifeSupportWindow)
    ContentList() : m_pCursor(NULL), m_Unknown0xCE0(0)
    {
        for (u32 i = 0; i < ITEM_NUM; i++) {
            m_ButtonPanes[i] = NULL;
            m_StampGroups[i] = NULL;
            m_IsNewStamp[i] = false;
        }
    }
    // 0x001C8670 (deleting dtor)
    ~ContentList() override; // 0x001C86EC slot 0x00
    bool Finalize() override; // 0x001C85F4 slot 0x18
    void Setup(const InitArg& arg) override; // 0x001C7F84 slot 0x28
    DECOMP_EMIT_COPY DECOMP_NOINLINE const char* GetButtonGroupName() override { return "G_btn"; } // 0x0070E6B4 slot 0x34
    DECOMP_EMIT_COPY DECOMP_NOINLINE const char* GetButtonPaneName() override { return "B_btn"; } // 0x0070E6A4 slot 0x38
    DECOMP_EMIT_COPY DECOMP_NOINLINE s32 GetButtonNum() override { return ITEM_NUM; } // 0x0070E69C slot 0x3C
    void SetupButtons() override; // 0x001C81B8 slot 0x40

    // the initiatives of the current player
    void SetupItems(); // 0x001C821C

    Item m_Items[ITEM_NUM];                    // 0x0614
    ssys::ma::lyt::Animation m_StampAnim;      // 0x0C34 <name>_stamp
    nw::lyt::Pane* m_ButtonPanes[ITEM_NUM];    // 0x0C5C N_btn_NN
    nw::lyt::Pane* m_pCursor;                  // 0x0C6C N_slct_00
    nw::lyt::Group* m_StampGroups[ITEM_NUM];   // 0x0C70 G_stamp_NN
    InOutAnimation m_InOut;                    // 0x0C80
    bool m_IsNewStamp[ITEM_NUM];               // 0x0CDC completed, but the stamp was not shown yet
    u32 m_Unknown0xCE0;                        // 0x0CE0
};
ASSERT_OFFSET(ContentList, m_Items, 0x614);
ASSERT_OFFSET(ContentList, m_StampAnim, 0xC34);
ASSERT_OFFSET(ContentList, m_ButtonPanes, 0xC5C);
ASSERT_OFFSET(ContentList, m_pCursor, 0xC6C);
ASSERT_OFFSET(ContentList, m_InOut, 0xC80);
ASSERT_OFFSET(ContentList, m_IsNewStamp, 0xCDC);
ASSERT_SIZE(ContentList, 0xCE4);
