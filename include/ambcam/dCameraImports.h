#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dArcResAccReader.h"

namespace nw {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw

namespace ambcam {
// Functions of ModuleAmiiboCamera that code.bin calls through import thunks (static.crs: anonymous
// imports of the module). They control the camera thread of the module around a library applet; the
// names are ours.

// stops the camera (polled until true)
bool StopCamera(); // 0x0014FD48 (ModuleAmiiboCamera.cro +0x00AD0C)
// ends and deletes the camera thread
void DestroyCameraThread(); // 0x0014FD50 (ModuleAmiiboCamera.cro +0x00AD74)
// starts the camera again (polled until true)
bool RestartCamera(); // 0x001501C0 (ModuleAmiiboCamera.cro +0x00AE44)

// Two objects of ModuleAmiiboCamera that the reaction menu (BsMenuReaction) reaches through data imports of static.crs
// (the literal words are patched with their addresses when the module is loaded; until then they hold the stub
// 0x007B2C88). Their classes are not known; the functions are the import thunks (names after the thunks, the
// comments name the code in the module).
class Unknown1ED34
{
public:
    // (meaning open) whether the reactions of the menu are shown as chosen (BsMenuReaction::UpdateEnabled)
    bool Func14FF88(); // 0x0014FF88 (ModuleAmiiboCamera.cro +0x011740)
    s32 Func14FF98(); // 0x0014FF98 (ModuleAmiiboCamera.cro +0x002EC8)
    u8 Func14FFA0(); // 0x0014FFA0 (ModuleAmiiboCamera.cro +0x011760)
    // the reaction id that the menu chose
    void Func14FFB8(u8 reaction); // 0x0014FFB8 (ModuleAmiiboCamera.cro +0x002D9C)
    // whether a reaction is set, and its id
    bool Func14FFC0(); // 0x0014FFC0 (ModuleAmiiboCamera.cro +0x011700)
    u8 Func14FFC8(); // 0x0014FFC8 (ModuleAmiiboCamera.cro +0x011720)
};

class Unknown1ED3C
{
public:
    u8 m_Unknown0x00[0xC8];                        // 0x00 (layout unknown)
    // the archive of the layouts (LytReactionButton builds its layout with it)
    ssys::ma::lyt::ArcResAccReader m_Reader;       // 0xC8
};

// (ModuleAmiiboCamera.cro +0x01ED34 / +0x01ED3C; data imports, no address in code.bin)
extern Unknown1ED34* g_pUnknown1ED34;
extern Unknown1ED3C* g_pUnknown1ED3C;
} // namespace ambcam

// The buttons of the reaction menu on the amiibo Camera stage (a class of ModuleAmiiboCamera, name from the RTTI of the
// module; state::Mode<LytReactionButton> at 0, size 0x484). code.bin creates it in BsMenuReaction and calls its code
// through the import thunks; only the members that code.bin uses are laid out (names are ours).
class LytReactionButton
{
public:
    explicit LytReactionButton(ssys::ma::lyt::ArcResAccReader* reader); // 0x0014FFE0 (ModuleAmiiboCamera.cro +0x00D064)
    virtual ~LytReactionButton();

    // whether it comes in or goes out
    bool IsBusy(); // 0x0014FF78 (ModuleAmiiboCamera.cro +0x011A80)
    void StartIn(); // 0x0014FF80 (ModuleAmiiboCamera.cro +0x00C904)
    void StartOut(); // 0x0014FF90 (ModuleAmiiboCamera.cro +0x00C958)
    void Func14FFA8(u8 value); // 0x0014FFA8 (ModuleAmiiboCamera.cro +0x00C610)
    void Func14FFB0(bool value); // 0x0014FFB0 (ModuleAmiiboCamera.cro +0x00C898)
    void Func14FFD0(); // 0x0014FFD0 (ModuleAmiiboCamera.cro +0x00CF00)
    void Draw(); // 0x0014FFD8 (ModuleAmiiboCamera.cro +0x00C9E0)
    // the layout, the animations and the buttons
    void Initialize(); // 0x0014FFE8 (ModuleAmiiboCamera.cro +0x00C9FC)
    // the pane of the button of the menu
    nw::lyt::Pane* GetButtonPane(); // 0x0014FFF0 (ModuleAmiiboCamera.cro +0x00C878)
    void Update(); // 0x0014FFF8 (ModuleAmiiboCamera.cro +0x00CE44)
    void Finalize(); // 0x00150000 (ModuleAmiiboCamera.cro +0x00CE10)

    u8 m_Unknown0x04[0x20];                         // 0x004 (state::Mode)
    ssys::ma::lyt::ArcResAccReader* m_pReader;      // 0x024
    ::Layout m_Layout;                              // 0x028
    u8 m_Unknown0x174[0x50];                        // 0x174 (two animations)
    ButtonActionControl m_Control;                  // 0x1C4
    u8 m_Unknown0x2A8[0x1C0];                       // 0x2A8 (two buttons)
    s32 m_Unknown0x468;                             // 0x468 (-1 / 0 / 1; BsMenuReaction resets it to -1)
    u8 m_Unknown0x46C[8];                           // 0x46C
    bool m_IsDisabled;                              // 0x474 the buttons take no input
    u8 m_Unknown0x475[0xF];                         // 0x475
};
ASSERT_OFFSET(LytReactionButton, m_pReader, 0x24);
ASSERT_OFFSET(LytReactionButton, m_Layout, 0x28);
ASSERT_OFFSET(LytReactionButton, m_Control, 0x1C4);
ASSERT_OFFSET(LytReactionButton, m_Unknown0x468, 0x468);
ASSERT_OFFSET(LytReactionButton, m_IsDisabled, 0x474);
ASSERT_SIZE(LytReactionButton, 0x484);
