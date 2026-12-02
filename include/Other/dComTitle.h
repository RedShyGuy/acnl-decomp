#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "script/dRenderGarden.h"
#include "script/dRenderRubySet.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The title window of the menus (Layout/common/cmn_title_win.arc): a title text from SYS_2D_UI, a character icon and,
// depending on the kind, a number (turnips, bells), a PIN or a three-line address. Class name from the RTTI, the state
// names from the table, all other names are ours.
// RTTI 8ComTitle @ 0x008CD4E4
// vtable 0x008F9BF4 (vptr 0x008F9BFC), offset_to_top 0, 3 entries
class ComTitle : public ::state::Mode<ComTitle>
{
public:
    // the kinds of Set (the additional contents of the title)
    enum Kind
    {
        KIND_TURNIPS = 50,  // N_kabu (turnip prices with the unit SYS_2D_UI_UNIT_TURNIPS)
        KIND_BELLS = 51,    // N_bel (bells with the unit SYS_2D_UI_UNIT_BELLS)
        KIND_BELLS_2 = 52,
        KIND_PIN = 53,      // N_pin4
        KIND_ADDRESS = 54,  // N_address (three lines of four digits)
    };

    // (inline in the owners)
    ComTitle()
        : m_Title(48, 6), m_Number(2), m_Main(10), m_Line1(10), m_Line2(10), m_Unit(16), m_IsTurnips(false),
          m_IsBells(false), m_IsAddress(false), m_Value(0), m_Decimals(0)
    {
    }
    virtual ~ComTitle(); // 0x006A4C6C slot 0x00
    // 0x006A4BF4 (deleting dtor)

    // the title text (a Sys2DUiLabel)
    void SetText(s32 label); // 0x006A377C
    // the number of the kind (only when it changed)
    void SetNumber(s64 value, s32 decimals); // 0x006A3868
    // the kind, the frame of the character icon and the title text
    void Set(s32 kind, s32 iconFrame, s32 label); // 0x006A3D9C
    void Draw(); // 0x006A4460
    // the layout of the archive (true)
    bool Setup(); // 0x006A4480
    bool Finalize(); // 0x006A46AC
    void Update(); // 0x006A4704
    bool ReadArchive(); // 0x006A478C
    // the window comes in / goes out (while it is waiting)
    void StartIn(); // 0x006A47D8
    void StartOut(); // 0x006A4BA0
    // the window is coming in or going out (copy in the common area)
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsBusy() const // 0x0076718C (name is ours)
    {
        return GetState() == &ComTitle::State_Out || GetState() == &ComTitle::State_In;
    }
    // all contents hidden, the title text boxes of the region
    void ResetPanes(); // 0x006A482C

    // the states (names from the table)
    void State_Wait(); // 0x006A3860 待機
    void Trans_Wait(); // 0x006A3864 待機
    void State_In(); // 0x006A3C90 Title IN
    void Trans_In(); // 0x006A3D1C Title IN
    void State_Out(); // 0x006A4388 Title OUT
    void Trans_Out(); // 0x006A440C Title OUT

    static const Info s_StateInfos[3]; // 0x00858B58

    script::RenderRubySet m_Title;               // 0x024
    script::RenderGarden m_Number;               // 0x124 T_zero (KIND_TURNIPS)
    script::RenderGarden m_Main;                 // 0x1E8 the number, the PIN or the first address line
    script::RenderGarden m_Line1;                // 0x2AC T_address_01
    script::RenderGarden m_Line2;                // 0x370 T_address_02
    script::RenderGarden m_Unit;                 // 0x434 the unit (T_kabu/S_kabu, T_bel/S_bel)
    script::RenderGarden* m_pLines[3];           // 0x4F8 the address lines
    ::Layout m_Layout;                           // 0x504
    ssys::ma::lyt::ArcResAccReader m_Reader;     // 0x650
    ssys::ma::lyt::Animation m_InAnim;           // 0x898 cmn_title_win_In_msg_win
    ssys::ma::lyt::Animation m_OutAnim;          // 0x8C0 cmn_title_win_Out_msg_win
    ssys::ma::lyt::Animation m_IconAnim;         // 0x8E8 cmn_title_win_Pattern_chara_icon
    ssys::ma::lyt::Animation m_MsgPosAnim;       // 0x910 cmn_title_win_msg_pos
    bool m_IsTurnips;                            // 0x938
    bool m_IsBells;                              // 0x939
    bool m_IsAddress;                            // 0x93A
    s64 m_Value;                                 // 0x940 the number shown
    s8 m_Decimals;                               // 0x948
};
ASSERT_OFFSET(ComTitle, m_Title, 0x24);
ASSERT_OFFSET(ComTitle, m_pLines, 0x4F8);
ASSERT_OFFSET(ComTitle, m_Layout, 0x504);
ASSERT_OFFSET(ComTitle, m_Reader, 0x650);
ASSERT_OFFSET(ComTitle, m_InAnim, 0x898);
ASSERT_OFFSET(ComTitle, m_IsTurnips, 0x938);
ASSERT_OFFSET(ComTitle, m_Value, 0x940);
ASSERT_SIZE(ComTitle, 0x950);
