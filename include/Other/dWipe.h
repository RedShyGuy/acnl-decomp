#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The circle wipe of a screen (Layout/Wipe/wipe_circle.arc), like Fade with the pane N_wipe_00 and without the low
// states. One for each screen (s_pInstances), built by SystemTask. Class name from the RTTI, the state names from the
// table, all other names are ours.
// RTTI 4Wipe @ 0x008CD258
// vtable 0x008F859C (vptr 0x008F85A4), offset_to_top 0, 3 entries
class Wipe : public ::state::Mode<Wipe>
{
public:
    // (no constructor: Create builds them with a value-initializing new, which clears the object first)
    // 0x0052C41C (deleting dtor)
    virtual ~Wipe(); // 0x0052C45C slot 0x00

    // builds the wipes of the two screens (in the layout allocator)
    static void Create(); // 0x0052BEC4
    // loads the layout; the machine starts waiting
    bool Setup(bool isBottomScreen); // 0x0052C098
    // calls the state and draws the layout
    void Calc(); // 0x0052BE08
    // sets the in animation back to its start and hides the pane
    void Hide(); // 0x0052BFF4
    // only while waiting; kind 1 sets the frame of wipe_circle_kind to 1 (else 0)
    void StartIn(u32 kind); // 0x0052C254
    void StartOut(u32 kind); // 0x0052C338
    // whether it wipes in or out
    bool IsWiping() const; // 0x0052C1B8

private:
    // the states (names from the table)
    void State_Wait(); // 0x0052BB8C 待機
    void Trans_Wait(); // 0x0052BB90 待機
    void State_In(); // 0x0052BB94 Wipe IN
    void Trans_In(); // 0x0052BC08 Wipe IN
    void State_Out(); // 0x0052BCBC Wipe OUT
    void Trans_Out(); // 0x0052BD54 Wipe OUT

    static const Info s_StateInfos[3]; // 0x00896BC8

public:
    static Wipe* s_pInstances[2];

    ::Layout m_Layout;                       // 0x024 wipe_circle.bclyt
    ssys::ma::lyt::ArcResAccReader m_ResAcc; // 0x170 Layout/Wipe/wipe_circle.arc
    ssys::ma::lyt::Animation m_InAnim;       // 0x3B8 wipe_circle_In_Wipe
    ssys::ma::lyt::Animation m_OutAnim;      // 0x3E0 wipe_circle_Out_Wipe
    ssys::ma::lyt::Animation m_KindAnim;     // 0x408 wipe_circle_kind
    u32 m_IsBottomScreen;                    // 0x430 (a word)
};
ASSERT_OFFSET(Wipe, m_ResAcc, 0x170);
ASSERT_OFFSET(Wipe, m_KindAnim, 0x408);
ASSERT_OFFSET(Wipe, m_IsBottomScreen, 0x430);
ASSERT_SIZE(Wipe, 0x434);
