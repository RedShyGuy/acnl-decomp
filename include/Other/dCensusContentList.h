#pragma once

#include "decomp.h"
#include "List/dCommonScrollBar.h"
#include "List/dContentNode.h"
#include "nw/lyt/lyt_Types.h"
#include "Other/dInOutAnimation.h"
#include "Other/dInOutWindow.h"
#include "script/dRenderGarden.h"

namespace nw {
namespace lyt {
class Group;
class Pane;
} // namespace lyt
} // namespace nw

// the layouts of the census window and the remembered scroll of its list (names are ours)
struct CensusSetting
{
    const char* bgName;     // 0x0 pcensus_00 (CensusBG)
    const char* listName;   // 0x4 pcensus_cntnt_00 (CensusContentList)
    s32 scroll;             // 0x8 the scroll of the list when the window was closed
};
// 0x00954360
extern CensusSetting g_CensusSetting;

// The list of the census values (CensusWindow): the shown values of SvCensus (IsCensusValueShown), 7 rows with the title
// (STR_Kokusei_Title) and the value of the current player, scrolled with a CommonScrollBar. Class name from the RTTI, all
// other names are ours.
// RTTI 17CensusContentList @ 0x008CC4E4
// vtable 0x008F36E0 (vptr 0x008F36E8), offset_to_top 0, 13 entries
class CensusContentList : public ::InOutWindow
{
public:
    static const s32 ROW_NUM = 7;

    // a row of the list
    struct Row
    {
        Row(); // 0x002CB494
        ~Row(); // 0x002CB4CC

        script::RenderGarden m_Title;          // 0x000 T_list_NN
        script::RenderGarden m_Value;          // 0x0C4 T_count_NN
        nw::lyt::Size m_ValueFontSize;         // 0x188
        nw::lyt::Size m_TitleFontSize;         // 0x190
    };

    // (inline in CensusWindow)
    CensusContentList()
        : m_pListAll(NULL), m_pHeader(NULL), m_HeaderText(64), m_ScrollBar(this), m_ListTop(0.0f), m_ListOffset(0.0f),
          m_ValueNum(0)
    {
    }
    // 0x002CC094 (deleting dtor)
    ~CensusContentList() override; // 0x002CC0A4 slot 0x00
    bool Finalize() override; // 0x002CC014 slot 0x18
    void Setup(const InitArg& arg) override; // 0x002CB4E4 slot 0x28

    // ScrollBarDescription::onScroll (a nop entry that falls into UpdateRows)
    static void OnScroll(void* container); // 0x002CBF44
    // the rows of the scroll
    void UpdateRows(); // 0x002CBF48
    // the layout is cut to the frame pane (CensusWindow)
    void SetScissor(const nw::lyt::Pane* frame); // 0x002CB438
    // the header moves with the scroll (only at the top)
    void UpdateHeader(); // 0x002CBEB0

private:
    // the text of the header
    void SetHeaderText(); // 0x002CB71C
    // the rows in the scroll bar and the number of the shown values
    void SetupScroll(); // 0x002CB804
    // the value of a shown index into a row
    void SetRow(s32 index, s32 row); // 0x002CB9E8

public:
    Row m_Rows[ROW_NUM];                       // 0x01B0
    ssys::ma::lyt::Animation m_KindAnim;       // 0x0CD8 <name>_kind
    nw::lyt::Pane* m_pListAll;                 // 0x0D00 N_listall_00
    nw::lyt::Pane* m_pHeader;                  // 0x0D04 N_header_00
    nw::lyt::Group* m_RowGroups[ROW_NUM];      // 0x0D08 G_list_NN
    script::RenderGarden m_HeaderText;         // 0x0D24 T_header_00
    CommonScrollBar m_ScrollBar;               // 0x0DE8
    ContentNode m_Nodes[ROW_NUM];              // 0x1580 N_list_NN
    f32 m_ListTop;                             // 0x1644 the y of the header at scroll 0
    f32 m_ListOffset;                          // 0x1648 the y of N_listall_00 for scroll 0 (CensusWindow)
    s32 m_ValueNum;                            // 0x164C the shown values
    InOutAnimation m_InOut;                    // 0x1650
};
ASSERT_OFFSET(CensusContentList, m_Rows, 0x1B0);
ASSERT_OFFSET(CensusContentList, m_KindAnim, 0xCD8);
ASSERT_OFFSET(CensusContentList, m_HeaderText, 0xD24);
ASSERT_OFFSET(CensusContentList, m_ScrollBar, 0xDE8);
ASSERT_OFFSET(CensusContentList, m_Nodes, 0x1580);
ASSERT_OFFSET(CensusContentList, m_ListTop, 0x1644);
ASSERT_OFFSET(CensusContentList, m_InOut, 0x1650);
ASSERT_SIZE(CensusContentList, 0x16AC);
