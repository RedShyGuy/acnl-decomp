#pragma once

#include "decomp.h"
#include "Letter/dLetterDragWindowBase.h"
#include "state/dMode.h"

// The letters of the mailbox menu (ltr_win: the letters 0..9, all accept drops). Class name from the RTTI, the state names
// from the table, all other names are ours.
// RTTI 20LetterDragPostWindow @ 0x008CCBB4
// vtable 0x008F5894 (vptr 0x008F589C), offset_to_top 0, 8 entries
// vtable 0x008F58BC (vptr 0x008F58C4), offset_to_top -8508, 3 entries
class LetterDragPostWindow : public ::LetterDragWindowBase, public ::state::Mode<LetterDragPostWindow>
{
public:
    LetterDragPostWindow(); // 0x00320100
    void Update(); // 0x00320024 slot 0x08
    void Draw(); // 0x0031FDDC slot 0x0C
    void Finalize(); // 0x00320020 slot 0x10
    // the kinds of Setup: the in/out animations of ltr_win
    enum Kind
    {
        KIND_DEFAULT = 0, // in / out
        KIND_SENT = 1,    // in_sent / out_sent
        KIND_TITLE = 2,   // in_title / out_title
    };
    // the archive is read and the layout built (one part per call, Kind); true: done
    virtual bool Setup(ssys::ma::lyt::ArcResAccReader* reader, u32 kind); // 0x0031FE00 slot 0x14
    // 0x003201A8 (deleting dtor)
    // 0x003201A8 (deleting dtor)
    // 0x00778C94 (thunk)
    // 0x00778C7C (deleting thunk)
    virtual ~LetterDragPostWindow() // 0x003201B8 slot 0x18
    {
        // (only the members are destroyed)
    }

    // the icon of the slot is shown and usable (or hidden)
    void SetLetterVisible(u32 slot, bool visible); // 0x0031FC88
    // the window comes in / goes out
    void RequestIn(); // 0x00320000
    void RequestOut(); // 0x003200E0

    // the states (names from the table; State_Wait is read by BsMenuMailbox)
    void State_In(); // 0x0031FCD4 入場
    void Trans_In(); // 0x0031FD28 入場
    void State_Out(); // 0x0031FD54 退場
    void Trans_Out(); // 0x0031FDA8 退場
    void State_Wait(); // 0x0031FDD4 待機処理
    void Trans_Wait(); // 0x0031FDD8 待機処理

    static const Info s_StateInfos[3]; // 0x0087A604

public:
    ssys::ma::lyt::Animation m_InAnim;    // 0x2160
    ssys::ma::lyt::Animation m_OutAnim;   // 0x2188
    ssys::ma::lyt::Animation m_Anim2;     // 0x21B0 (only built and destroyed)
};
ASSERT_OFFSET(LetterDragPostWindow, m_InAnim, 0x2160);
ASSERT_SIZE(LetterDragPostWindow, 0x21D8);
