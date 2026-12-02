#pragma once

#include "decomp.h"
#include "Other/dMenuBase.h"
#include "Other/dRollTextDate.h"
#include "Other/dRollTextHistory.h"
#include "Other/dRollTextLicence.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

namespace script {
class IWord;
} // namespace script
struct SvDate;

// The credits of the town (BsMenuMgr::MENU_CREDIT, Layout/credit/credit.arc; texts of SYS_Tree): headings
// (RollTextDate) and lines (RollTextHistory) roll up from the bottom. First the data of the town (State_RollLandData:
// the town, the mayor, the residents, the title of the history, the mayor took office), then the history of the town
// (SvTownHistory, one entry per line with its date as heading) and the visitors, then the copyright (RollTextLicence).
// When the copyright has gone or BsMenuMgr::s_IsCreditsEnd is set, the menu stops. A new line comes when m_Distance
// (lowered by RollText::s_Speed per frame) is used up. Class name from the RTTI, the state names from the table, all
// other names are ours.
// RTTI 24BsMenuWhatTreeIsThisTree @ 0x008CCFB0
// vtable 0x008F77D0 (vptr 0x008F77D8), offset_to_top 0, 25 entries
// vtable 0x008F783C (vptr 0x008F7844), offset_to_top -40, 3 entries
class BsMenuWhatTreeIsThisTree : public ::MenuBase, public ::state::Mode<BsMenuWhatTreeIsThisTree>
{
public:
    static const u32 HEADING_NUM = 5;
    static const u32 LINE_NUM = 12;
    static const s32 PLAYER_NUM = 4;
    static const s32 VILLAGER_NUM = 10;

    // the steps of State_RollLandData
    enum Step
    {
        STEP_TOWN = 0,
        STEP_MAYOR = 1,
        STEP_RESIDENTS = 2,
        STEP_HISTORY_TITLE = 3,
        STEP_MAYOR_TOOK_OFFICE = 4,
    };

    // the distances (in the height of the layouts) before the next line
    struct Spacing
    {
        f32 heading; // from a heading to its line (the line starts lower by it)
        f32 line;    // between the lines of a list
        f32 group;   // after a group
    };

    BsMenuWhatTreeIsThisTree(); // 0x0033D89C (name after the RTTI)
    ~BsMenuWhatTreeIsThisTree() override; // 0x0033DAA0
    oml::framework::Result Initialize() override; // 0x0033D220 slot 0x0C
    oml::framework::Result Finalize() override; // 0x0033D6CC slot 0x18
    oml::framework::Result Calc() override; // 0x0033D5A8 slot 0x24
    oml::framework::Result Draw() override; // 0x0033D1B8 slot 0x30

private:
    // (inline) the first idle heading / line (-1: none; a copy of the line search lies in the area 0x0072xxxx)
    s32 FindIdleHeading() const
    {
        for (u32 i = 0; i < HEADING_NUM; i++) {
            if (m_Headings[i].IsIdle()) {
                return i;
            }
        }
        return -1;
    }
    DECOMP_NOINLINE DECOMP_NOIPA DECOMP_EMIT_COPY s32 FindIdleLine() const // 0x0072668C
    {
        for (u32 i = 0; i < LINE_NUM; i++) {
            if (m_Lines[i].IsIdle()) {
                return i;
            }
        }
        return -1;
    }
    // (inline) an idle heading / line starts to roll at the height
    void StartHeading(const script::IWord* word);
    void StartLine(const script::IWord* word, f32 y);

    // the steps of State_RollLandData
    void RollTown(); // 0x0033B7C4
    void RollMayor(); // 0x0033BA94
    void RollResidents(); // 0x0033AF00
    void RollHistoryTitle(); // 0x0033B8FC
    void RollMayorTookOffice(); // 0x0033BDB0
    // a line below a heading
    void AddLine(const script::IWord* word); // 0x0033BD34
    // (inline) a line with a text of SYS_Tree
    void AddLabelLine(u32 label);
    // a heading with the date
    void AddDate(const SvDate* date); // 0x0033D73C
    // the visitors of the town (the end of the history)
    void RollVisitors(); // 0x0033CF38

    // the states (names from the table)
    void State_RollLandData(); // 0x0033CC00
    void Trans_RollLandData(); // 0x0033CE04
    void State_RollHistory(); // 0x0033C114
    void Trans_RollHistory(); // 0x0033CBEC
    void State_RollWait(); // 0x0033BF40
    void Trans_RollWait(); // 0x0033C110
    void State_StartLicence(); // 0x0033CD90
    void Trans_StartLicence(); // 0x0033CE18
    void State_Idle(); // 0x0033BA8C
    void Trans_Idle(); // 0x0033BA90

    static const Info s_StateInfos[5]; // 0x00854C88

public:
    static Spacing s_Spacing; // 0x0095109C

    ssys::ma::lyt::ArcResAccReader m_Reader;    // 0x004C Layout/credit/credit.arc
    RollTextDate m_Headings[HEADING_NUM];       // 0x0294
    RollTextHistory m_Lines[LINE_NUM];          // 0x1234
    RollTextLicence m_Licence;                  // 0x37B4
    f32 m_Distance;                             // 0x3B54 the height before the next line
    s64 m_StartTick;                            // 0x3B58 (only set)
    u32 m_FrameCount;                           // 0x3B60 (only counted)
    s32 m_Step;                                 // 0x3B64 Step / the entry of the history
    s32 m_SubStep;                              // 0x3B68 the lines of the step
    s32 m_PlayerIndex;                          // 0x3B6C the next resident (player)
    s32 m_VillagerIndex;                        // 0x3B70 the next resident (villager)
};
ASSERT_OFFSET(BsMenuWhatTreeIsThisTree, m_Reader, 0x4C);
ASSERT_OFFSET(BsMenuWhatTreeIsThisTree, m_Headings, 0x294);
ASSERT_OFFSET(BsMenuWhatTreeIsThisTree, m_Lines, 0x1234);
ASSERT_OFFSET(BsMenuWhatTreeIsThisTree, m_Licence, 0x37B4);
ASSERT_OFFSET(BsMenuWhatTreeIsThisTree, m_Distance, 0x3B54);
ASSERT_OFFSET(BsMenuWhatTreeIsThisTree, m_StartTick, 0x3B58);
ASSERT_OFFSET(BsMenuWhatTreeIsThisTree, m_VillagerIndex, 0x3B70);
ASSERT_SIZE(BsMenuWhatTreeIsThisTree, 0x3B78);
