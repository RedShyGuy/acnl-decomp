#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "script/dRenderGarden.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "state/dMode.h"
#include "Sv/dSvFgName.h"

namespace ssys {
namespace ma {
namespace lyt {
class ArcResAccReader;
} // namespace lyt
} // namespace ma
} // namespace ssys

// (game code; names after the addresses) the season and the time (insects, sea creatures) or the location (fish) of an
// item of the encyclopedia as indices into SYS_Referencebook (from 1), and its record size
void Func701C48(s32* season, s32* time, const SvFgName* item); // 0x00701C48
u32 Func701D38(const SvFgName* item); // 0x00701D38
void Func616908(s32* season, s32* location, const SvFgName* item); // 0x00616908
u32 Func616A08(const SvFgName* item); // 0x00616A08
void Func616AD4(s32* season, s32* time, const SvFgName* item); // 0x00616AD4
u32 Func617144(const SvFgName* item); // 0x00617144
// (meaning open) called every frame with the shown item of the encyclopedia
void Func6D9C44(const SvFgName* item); // 0x006D9C44

// The explanation in the encyclopedia (BsMenuBook; m_book_T.bclyt): the name, the season, the time or the location and
// the record size of an insect, a fish or a sea creature, coming in with the background of the menu and fading when the
// item changes. Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 18ExplainBookContent @ 0x008CC844
// vtable 0x008F471C (vptr 0x008F4724), offset_to_top 0, 3 entries
class ExplainBookContent : public ::state::Mode<ExplainBookContent>
{
public:
    ExplainBookContent(); // 0x002E2F40 (name after the RTTI)
    // 0x002E301C (deleting dtor)
    virtual ~ExplainBookContent(); // 0x002E30A4 slot 0x00

    // the layout, the animations, the text boxes and the labels; the state machine starts idle
    void Setup(ssys::ma::lyt::ArcResAccReader* reader); // 0x002E2BF4
    // the texts of m_Item
    void UpdateTexts(); // 0x002E2370

    // the states (names from the table)
    void State_Idle(); // 0x002E1EA0 Idle
    void Trans_Idle(); // 0x002E1EA4 Idle
    void State_In(); // 0x002E28EC In
    void Trans_In(); // 0x002E2978 In
    void State_Neutral(); // 0x002E2728 Neutral
    void Trans_Neutral(); // 0x002E27B0 Neutral
    void State_Out(); // 0x002E2AD8 Out
    void Trans_Out(); // 0x002E2B78 Out
    void State_FadeIn(); // 0x002E25F0 FadeIn
    void Trans_FadeIn(); // 0x002E2664 FadeIn
    void State_FadeOut(); // 0x002E26B4 FadeOut
    void Trans_FadeOut(); // 0x002E2764 FadeOut

    static const Info s_StateInfos[6]; // 0x008494B0

private:
    // the texts of the values (index into SYS_Referencebook from 1, sizes in mm / inches)
    void SetTimeText(s32 index); // 0x002E1EA8
    void SetSeasonText(s32 index); // 0x002E1FCC
    void SetSizeInchText(u32 size); // 0x002E2170
    void SetSizeMmText(u32 size); // 0x002E2270
    void SetNameText(); // 0x002E27B4

public:
    ::Layout m_Layout;                          // 0x024 m_book_T
    ssys::ma::lyt::Animation m_InAnim;          // 0x170 m_book_T_in
    ssys::ma::lyt::Animation m_OutAnim;         // 0x198 m_book_T_out
    ssys::ma::lyt::Animation m_FadeInAnim;      // 0x1C0 m_book_T_fade_in
    ssys::ma::lyt::Animation m_FadeOutAnim;     // 0x1E8 m_book_T_fade_out
    ssys::ma::lyt::Animation m_KindAnim;        // 0x210 m_book_T_kind (the frame of the kind)
    script::RenderGarden m_SeasonLabel;         // 0x238 T_season_00
    script::RenderGarden m_TimeLabel;           // 0x2FC T_hbtnt_00 ("Time" / "Location")
    script::RenderGarden m_SizeLabel;           // 0x3C0 T_size_00
    script::RenderGarden m_NameText;            // 0x484 T_itm_00
    script::RenderGarden m_SeasonText;          // 0x548 T_season_01
    script::RenderGarden m_TimeText;            // 0x60C T_hbtnt_01
    script::RenderGarden m_SizeText;            // 0x6D0 T_size_01
    SvFgName m_Item;                            // 0x794 the shown item
    bool m_IsShown;                             // 0x798
};
ASSERT_OFFSET(ExplainBookContent, m_Layout, 0x24);
ASSERT_OFFSET(ExplainBookContent, m_KindAnim, 0x210);
ASSERT_OFFSET(ExplainBookContent, m_SeasonLabel, 0x238);
ASSERT_OFFSET(ExplainBookContent, m_SizeText, 0x6D0);
ASSERT_OFFSET(ExplainBookContent, m_Item, 0x794);
ASSERT_OFFSET(ExplainBookContent, m_IsShown, 0x798);
ASSERT_SIZE(ExplainBookContent, 0x79C);
