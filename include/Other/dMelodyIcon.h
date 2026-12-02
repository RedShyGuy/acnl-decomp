#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "script/dRenderGarden.h"
#include "script/dWordFix.h"
#include "Sound/dSoundLabel.h"
#include "ssys/ma/lyt/dAnimation.h"

namespace nw {
namespace lyt {
class Bounding;
class Pane;
} // namespace lyt
} // namespace nw

// A note of the town tune editor BsMenuMelody (no RTTI; the class and all names are ours): the icon mld_icn.bclyt on the pane
// N_pos_NN of the editor, which moves up with the note. The note is the position in the editor (POSITION_*: 0 a rest,
// 1 a held note, 2..14 the pitches, 15 a random pitch; BsMenuMelody::s_PositionToNote gives the note of the town tune).
struct MelodyIcon
{
    enum Position : u8
    {
        POSITION_REST = 0,
        POSITION_HOLD = 1,
        POSITION_FIRST_PITCH = 2,
        POSITION_RANDOM = 15,
        POSITION_NUM = 16,
    };

    MelodyIcon(); // 0x001AD63C
    ~MelodyIcon(); // 0x001AD724

    // the position: the kind and color animations, the name, with isMoved the height of the icon; with isSound the note is
    // played (not for a rest or a held note)
    void SetPosition(u8 position, bool isSound, bool isMoved); // 0x001AD4C4

    // the sound of the notes when they are set (set by BsMenuMelody::Initialize)
    static SeID s_NoteSound; // 0x00950D0C

    const script::WordFix<4>* m_pNames;             // 0x000 the names of the positions (BsMenuMelody::m_PositionNames)
    ::Layout m_Layout;                              // 0x004 mld_icn
    nw::lyt::Pane* m_pPositionPane;                 // 0x150 N_pos_NN of the editor
    nw::lyt::Bounding* m_pButton;                   // 0x154 B_flog_00
    script::RenderGarden m_Name;                    // 0x158 T_flog_00
    ssys::ma::lyt::Animation m_KindAnim;            // 0x21C the transforms of the editor (mld_icn_kind)
    ssys::ma::lyt::Animation m_ColorAnim;           // 0x244 mld_icn_color
    ssys::ma::lyt::Animation m_TouchAnim;           // 0x26C mld_icn_touch
    ssys::ma::lyt::Animation m_SelectAnim;          // 0x294 mld_icn_select
    ssys::ma::lyt::Animation m_TouchOkAnim;         // 0x2BC mld_icn_touch_ok
    ssys::ma::lyt::Animation m_SingAnims[4];        // 0x2E4 mld_icn_sing_00..03
    ssys::ma::lyt::Animation* m_pSingAnims[POSITION_NUM]; // 0x384 the animation of a position while the tune plays
    s32 m_MoveWait;                                 // 0x3C4 the frames since the last move while dragged
    s32 m_MoveDelay;                                // 0x3C8 the frames before the next move (only cleared)
    f32 m_BottomY;                                  // 0x3CC the height of the rest
    f32 m_TopY;                                     // 0x3D0 the height of the highest position (+45)
    f32 m_DragOffset;                               // 0x3D4 from the touch to the height of the position
    u8 m_Position;                                  // 0x3D8 Position
};
ASSERT_OFFSET(MelodyIcon, m_pPositionPane, 0x150);
ASSERT_OFFSET(MelodyIcon, m_Name, 0x158);
ASSERT_OFFSET(MelodyIcon, m_KindAnim, 0x21C);
ASSERT_OFFSET(MelodyIcon, m_TouchOkAnim, 0x2BC);
ASSERT_OFFSET(MelodyIcon, m_pSingAnims, 0x384);
ASSERT_OFFSET(MelodyIcon, m_MoveWait, 0x3C4);
ASSERT_OFFSET(MelodyIcon, m_Position, 0x3D8);
ASSERT_SIZE(MelodyIcon, 0x3DC);
