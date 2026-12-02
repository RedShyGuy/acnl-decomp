#pragma once

#include "decomp.h"
#include "Other/dLayout.h"
#include "nn/math/math_Vector3.h"
#include "script/dRenderGarden.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

class SvFgName;
namespace nw {
namespace lyt {
class Pane;
class TextBox;
} // namespace lyt
} // namespace nw
namespace script {
class IWord;
} // namespace script

// The name of an item in a small window at an icon of the menus (itm_slct_win.bclyt, the group G_name): the window
// fits its text, sits above or below the pane it belongs to and stays on the screen. Class name from the RTTI, the
// state names from the table, all other names are ours.
// RTTI 20ItemSelectNameWindow @ 0x008CCB88
// vtable 0x008F5848 (vptr 0x008F5850), offset_to_top 0, 3 entries
class ItemSelectNameWindow : public ::state::Mode<ItemSelectNameWindow>
{
public:
    ItemSelectNameWindow(); // 0x0031F2A8
    // 0x0031F33C (deleting dtor)
    virtual ~ItemSelectNameWindow(); // 0x0031F37C slot 0x00

    // the name of item shows at pane (a present only says so)
    void Open(const SvFgName* item, nw::lyt::Pane* pane); // 0x0031EA18
    // the word shows at pane with an offset
    void Open(const script::IWord* word, nw::lyt::Pane* pane, const nn::math::VEC3* offset); // 0x0031EAFC
    // the window goes out
    void Close(); // 0x0031EB5C
    // the word and the place are changed (a shown window is moved at once, otherwise it comes in)
    void SetName(const script::IWord* word, nw::lyt::Pane* pane, const nn::math::VEC3* offset); // 0x0031EB80
    // the window is hidden at once
    void Hide(); // 0x0031EDFC
    void Draw(); // 0x0031EEA8
    // the layout is built from reader (NULL: from the own archive, see ReadArchive); true: done
    bool Setup(ssys::ma::lyt::ArcResAccReader* reader); // 0x0031EEC4
    bool Finalize(); // 0x0031F10C
    void Update(); // 0x0031F1DC
    // the own archive itm_slct_win.arc is read
    bool ReadArchive(); // 0x0031F264
    // (inline, copy in the shared area) whether the window waits
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsWaiting() const { return GetState() == &ItemSelectNameWindow::State_Wait; } // 0x00724BD0

private:
    // the window fits the text
    void UpdateSize(); // 0x0031E814
    // the window is put at the pane (above it, below it near the top of the screen; kept on the screen)
    void UpdatePosition(); // 0x0031E900

    // the states (names from the table)
    void State_Wait(); // 0x0031EA10 待機
    void Trans_Wait(); // 0x0031EA14 待機
    void State_SelectIn(); // 0x0031EBFC Select In
    void Trans_SelectIn(); // 0x0031EC74 Select In
    void State_SelectOut(); // 0x0031ED04 Select Out
    void Trans_SelectOut(); // 0x0031ED9C Select Out

    static const Info s_StateInfos[3]; // 0x0087A4B0

public:
    ssys::ma::lyt::ArcResAccReader m_Reader;     // 0x024 itm_slct_win.arc (ReadArchive)
    ssys::ma::lyt::ArcResAccReader* m_pReader;   // 0x26C
    ::Layout m_Layout;                           // 0x270 itm_slct_win
    nw::lyt::Pane* m_pWindowPane;                // 0x3BC W_itm_nm_00
    u32 m_Unknown0x3C0;                          // 0x3C0 (only cleared)
    nw::lyt::Pane* m_pPane;                      // 0x3C4 the pane the window belongs to
    nw::lyt::TextBox* m_pText;                   // 0x3C8 T_itm_nm_00
    ssys::ma::lyt::Animation m_InAnim;           // 0x3CC itm_slct_win_in_itm_nm
    ssys::ma::lyt::Animation m_OutAnim;          // 0x3F4 itm_slct_win_out_itm_nm
    script::RenderGarden m_Render;               // 0x41C
    nn::math::VEC3 m_Offset;                     // 0x4E0 from the pane
    bool m_IsShown;                              // 0x4EC
    bool m_IsArchiveRead;                        // 0x4ED
};
ASSERT_OFFSET(ItemSelectNameWindow, m_pReader, 0x26C);
ASSERT_OFFSET(ItemSelectNameWindow, m_pWindowPane, 0x3BC);
ASSERT_OFFSET(ItemSelectNameWindow, m_Render, 0x41C);
ASSERT_OFFSET(ItemSelectNameWindow, m_Offset, 0x4E0);
ASSERT_OFFSET(ItemSelectNameWindow, m_IsArchiveRead, 0x4ED);
ASSERT_SIZE(ItemSelectNameWindow, 0x4F0);
