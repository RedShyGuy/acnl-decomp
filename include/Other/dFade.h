#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The fade of a screen (Layout/Wipe/fade.arc): the pane N_fade_00 covers the screen while it fades in or out, kind
// (the frame of fade_kind) chooses its look, the "low" states play fade_in_L/fade_out_L instead. One for each screen
// (s_pInstances), built by SystemTask. Class name from the RTTI, the state names from the table, all other names
// are ours.
// RTTI 4Fade @ 0x008CD24C
// vtable 0x008F8588 (vptr 0x008F8590), offset_to_top 0, 3 entries
class Fade : public ::state::Mode<Fade>
{
public:
    // the frame of fade_kind (FaderColor picks it by its color: black {0, 0, 0, 0} or white {0, 255, 255, 255})
    enum Kind : u32
    {
        KIND_BLACK = 0,
        KIND_WHITE = 1,
    };

    // (no constructor: Create builds them with a value-initializing new, which clears the object first)
    // 0x0052B0C4 (deleting dtor)
    virtual ~Fade(); // 0x0052B114 slot 0x00

    // builds the fades of the two screens (in the layout allocator)
    static void Create(); // 0x0052AA64
    // loads the layout; the machine starts waiting
    bool Setup(bool isBottomScreen); // 0x0052AC58
    // calls the state and draws the layout
    void Calc(); // 0x0052A9A8
    // sets the in animation back to its start and hides the pane (the wipe calls it when it starts, and the other
    // way round)
    void Hide(); // 0x0052ABB4
    // only while waiting: the pane covers the screen and goes away (in) or comes (out); kind 1 sets the frame of
    // fade_kind to 1 (else 0), isLow 1 plays the low animation
    void StartIn(u32 kind, u32 isLow); // 0x0052AE10
    void StartOut(u32 kind, u32 isLow); // 0x0052AFB8
    // whether it fades in or out (the low states do not count)
    bool IsFading() const; // 0x0052AF1C

private:
    // the states (names from the table)
    void State_Wait(); // 0x0052A4A8 待機
    void Trans_Wait(); // 0x0052A4AC 待機
    void State_In(); // 0x0052A4B0 Fade IN
    void Trans_In(); // 0x0052A524 Fade IN
    void State_Out(); // 0x0052A5D8 Fade OUT
    void Trans_Out(); // 0x0052A670 Fade OUT
    void State_InLow(); // 0x0052A724 Fade IN Low
    void Trans_InLow(); // 0x0052A7A0 Fade IN Low
    void State_OutLow(); // 0x0052A85C Fade OUT Low
    void Trans_OutLow(); // 0x0052A8F4 Fade OUT Low

    static const Info s_StateInfos[5]; // 0x0085FDDC

public:
    static Fade* s_pInstances[2];

    ::Layout m_Layout;                      // 0x024 fade.bclyt
    ssys::ma::lyt::ArcResAccReader m_ResAcc; // 0x170 Layout/Wipe/fade.arc
    ssys::ma::lyt::Animation m_InAnim;      // 0x3B8 fade_In_Fade
    ssys::ma::lyt::Animation m_OutAnim;     // 0x3E0 fade_Out_Fade
    ssys::ma::lyt::Animation m_InLowAnim;   // 0x408 fade_in_L
    ssys::ma::lyt::Animation m_OutLowAnim;  // 0x430 fade_out_L
    ssys::ma::lyt::Animation m_KindAnim;    // 0x458 fade_kind
    u32 m_IsBottomScreen;                   // 0x480 (a word)
};
ASSERT_OFFSET(Fade, m_Layout, 0x24);
ASSERT_OFFSET(Fade, m_ResAcc, 0x170);
ASSERT_OFFSET(Fade, m_InAnim, 0x3B8);
ASSERT_OFFSET(Fade, m_KindAnim, 0x458);
ASSERT_OFFSET(Fade, m_IsBottomScreen, 0x480);
ASSERT_SIZE(Fade, 0x484);
