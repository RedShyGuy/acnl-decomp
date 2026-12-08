#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "script/dWordCPtr.h"

class BsSkb;

// Lets the player type a name during a talk: opens the software keyboard (BsSkb) for a kind of name and puts the name where
// it belongs. Class name after the RTTI, the rest is ours.
// RTTI 12BsNameWindow @ 0x008CB5AC
// vtable 0x008EE280 (vptr 0x008EE288), offset_to_top 0, 16 entries
class BsNameWindow : public ::Base
{
public:
    // the argument of the process (the keyboards of sys::KeyboardKind)
    enum Kind : u8
    {
        KIND_YOUR_NAME = 0,
        KIND_TOWN_NAME = 1,
        KIND_NICKNAME = 2,
        KIND_CATCHPHRASE = 3,
        KIND_GREETING = 4,
        KIND_EXHIBIT_NAME = 5,
        KIND_SONG_REQUEST = 6,
        KIND_PLAYER_NAME = 7,
        KIND_TOWN_NAME_2 = 8,
        KIND_BIRTHDAY = 9,
        KIND_DREAM_ADDRESS = 10,
        KIND_NUM = 11,
    };
    // the keyboard of a kind
    struct KindInfo
    {
        u8 keyboardKind;     // 0x0 sys::KeyboardKind
        u32 shortLength;     // 0x4 the characters of the name in Japan and Korea
        u32 length;          // 0x8 in the others
        s32 keyboardButtons; // 0xC KeyboardParam::_unknown0x004 (1: quit and confirm)
    };

    typedef void (BsNameWindow::*StateFunc)();

    BsNameWindow(); // 0x001FEC4C
    virtual ~BsNameWindow(); // 0x001FECB0 slot 0x00
    // 0x001FEC80 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x001FE4E8 slot 0x0C
    oml::framework::Result Finalize() override; // 0x001FE574 slot 0x18
    oml::framework::Result Calc() override; // 0x001FE544 slot 0x24
    oml::framework::Result Draw() override; // 0x001FE4E0 slot 0x30

    // the typed name
    static script::WordCPtr GetName(); // 0x001FE374
    static void ClearName(); // 0x001FE438
    // the name the keyboard of kind starts with
    static void SetName(u32 kind, const script::IWord* name); // 0x001FE478
    // the window for a name of kind (false: not possible) / its end
    static bool Create(u32 kind); // 0x001FE400
    static void End(); // 0x001FE458
    // ends the window (BsMenuMgr::CloseMenus); true: there is none
    static bool Close(); // 0x001FE500

    // the keyboard is created
    void OpenKeyboard(); // 0x001FE594
    void UpdateStart(); // 0x001FE57C
    // until the keyboard has finished: the name is used
    void UpdateInput(); // 0x001FE894
    // until the keyboard is gone
    void UpdateEnd(); // 0x001FE86C

    // the window (NULL: none)
    static BsNameWindow* s_pInstance;

    StateFunc m_UpdateFunc; // 0x14
    bool m_IsDone;          // 0x1C
    BsSkb* m_pKeyboard;     // 0x20
};
ASSERT_OFFSET(BsNameWindow, m_IsDone, 0x1C);
ASSERT_SIZE(BsNameWindow, 0x24);
