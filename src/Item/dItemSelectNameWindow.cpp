#include "Item/dItemSelectNameWindow.h"

#include <math.h>

#include "Other/dPaneVisible.h"
#include "Other/dSantaBagWindow.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvMail.h"
#include "font/dMgr.h"
#include "nw/lyt/lyt_Pane.h"
#include "nw/lyt/lyt_TextBox.h"
#include "script/dWordCPtr.h"
#include "script/dWordFix.h"
#include "sead/seadFixedSafeString.h"
#include "ssys/ma/lyt/dLayoutMgr.h"

namespace {
// the layer of the layout
const u8 NAME_WINDOW_LAYER = 159;
// the size of the command cache of the layout
const u32 NAME_WINDOW_CMD_CACHE_SIZE = 0x2000;
// the space around the text in the window, the part of it the frame pane gets
const f32 NAME_WINDOW_MARGIN = 30.0f;
const f32 NAME_FRAME_SCALE = 0.94f;
// the half size of the lower screen (the window stays on it); the space beside the window
const f32 SCREEN_HALF_WIDTH = 160.0f;
const f32 SCREEN_HALF_HEIGHT = 120.0f;
const f32 NAME_WINDOW_SIDE_SPACE = 5.0f;
// the word of a present ("present" in Japanese, also in the other languages)
const char16 PRESENT_NAME[] = L"プレゼント";
} // namespace

// 0x0087A4B0
const ItemSelectNameWindow::Info ItemSelectNameWindow::s_StateInfos[3] = {
    {"待機", &ItemSelectNameWindow::Trans_Wait, &ItemSelectNameWindow::State_Wait},
    {"Select In", &ItemSelectNameWindow::Trans_SelectIn, &ItemSelectNameWindow::State_SelectIn},
    {"Select Out", &ItemSelectNameWindow::Trans_SelectOut, &ItemSelectNameWindow::State_SelectOut},
};

// 0x0031E814 (name is ours)
void ItemSelectNameWindow::UpdateSize()
{
    const f32 height = m_pText->m_Size.height;
    const f32 width = m_Render.MeasureWidth();
    m_pText->m_Size.width = width;
    m_pText->m_Size.height = height;
    const f32 windowWidth = width + NAME_WINDOW_MARGIN;
    const f32 x = m_pWindowPane->m_Translate.x;
    const f32 windowHeight = m_pWindowPane->m_Size.height;
    nw::lyt::Pane* text = m_Layout.FindPane("T_itm_nm_00");
    text->SetTranslate(nn::math::VEC3(std::ceil(x - width * 0.5f), text->m_Translate.y, text->m_Translate.z));
    m_pWindowPane->m_Size.width = windowWidth;
    m_pWindowPane->m_Size.height = windowHeight;
    const f32 frameHeight = m_Layout.FindPane("N_itm_nm_00")->m_Size.height;
    nw::lyt::Pane* frame = m_Layout.FindPane("N_itm_nm_00");
    frame->m_Size.width = windowWidth * NAME_FRAME_SCALE;
    frame->m_Size.height = frameHeight;
}

// 0x0031E900 (name is ours)
void ItemSelectNameWindow::UpdatePosition()
{
    const f32 x = m_pPane->m_GlbMtx.m[0][3] + m_Offset.x;
    const f32 y = m_pPane->m_GlbMtx.m[1][3] + m_Offset.y;
    const f32 paneHeight = m_pPane->m_Size.height;
    nw::lyt::Pane* frame = m_Layout.FindPane("N_itm_nm_00");
    const f32 width = frame->m_Size.width + NAME_WINDOW_SIDE_SPACE;
    f32 dy = (paneHeight + frame->m_Size.height) * 0.5f;
    f32 dx = 0.0f;
    if (y + dy > SCREEN_HALF_HEIGHT) {
        dy = -dy;
    }
    const f32 right = x + width * 0.5f;
    if (right > SCREEN_HALF_WIDTH) {
        dx -= right - SCREEN_HALF_WIDTH;
    }
    const f32 left = x - width * 0.5f;
    if (left < -SCREEN_HALF_WIDTH) {
        dx += -SCREEN_HALF_WIDTH - left;
    }
    frame->SetTranslate(nn::math::VEC3(x + dx, y + dy, 0.0f));
}

// 0x0031EA10 待機
void ItemSelectNameWindow::State_Wait()
{
    // empty (in the original too)
}

// 0x0031EA14 待機
void ItemSelectNameWindow::Trans_Wait()
{
    // empty (in the original too)
}

// 0x0031EA18 (name is ours)
void ItemSelectNameWindow::Open(const SvFgName* item, nw::lyt::Pane* pane)
{
    if (m_IsShown) {
        return;
    }
    m_pPane = pane;
    if (item->Func769190()) {
        script::WordCPtr word(PRESENT_NAME, 6);
        m_Render.SetText(&word);
    } else {
        script::WordFix<33> name = item->GetName(NULL);
        m_Render.SetText(&name);
    }
    m_Render.CommitText();
    m_Offset.x = 0.0f;
    m_Offset.y = 0.0f;
    m_Offset.z = 0.0f;
    Change(&ItemSelectNameWindow::State_SelectIn);
}

// 0x0031EAFC (name is ours)
void ItemSelectNameWindow::Open(const script::IWord* word, nw::lyt::Pane* pane, const nn::math::VEC3* offset)
{
    if (m_IsShown) {
        return;
    }
    m_pPane = pane;
    m_Offset = *offset;
    m_Render.SetText(word);
    m_Render.CommitText();
    Change(&ItemSelectNameWindow::State_SelectIn);
}

// 0x0031EB5C (name is ours)
void ItemSelectNameWindow::Close()
{
    if (m_IsShown == true) {
        Change(&ItemSelectNameWindow::State_SelectOut);
    }
}

// 0x0031EB80 (name is ours)
void ItemSelectNameWindow::SetName(const script::IWord* word, nw::lyt::Pane* pane, const nn::math::VEC3* offset)
{
    m_pPane = pane;
    m_Offset = *offset;
    m_Render.SetText(word);
    m_Render.CommitText();
    if (m_IsShown) {
        UpdateSize();
        UpdatePosition();
        m_Layout.Animate();
        return;
    }
    Change(&ItemSelectNameWindow::State_SelectIn);
}

// 0x0031EBFC Select In
void ItemSelectNameWindow::State_SelectIn()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_name"), false);
        m_Layout.Animate();
        Change(&ItemSelectNameWindow::State_Wait);
        return;
    }
    m_InAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x0031EC74 Select In
void ItemSelectNameWindow::Trans_SelectIn()
{
    SetFlagVisible(m_Layout.FindPane("N_all"), true);
    UpdateSize();
    UpdatePosition();
    m_Layout.UnbindAllAnimation();
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_name"), false);
    m_InAnim.SetFrame(0.0f);
    m_Layout.Animate();
    m_IsShown = true;
}

// 0x0031ED04 Select Out
void ItemSelectNameWindow::State_SelectOut()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("G_name"), false);
        SetFlagVisible(m_Layout.FindPane("N_all"), false);
        m_Layout.Animate();
        Change(&ItemSelectNameWindow::State_Wait);
        return;
    }
    m_OutAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x0031ED9C Select Out
void ItemSelectNameWindow::Trans_SelectOut()
{
    m_Layout.UnbindAllAnimation();
    m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("G_name"), false);
    m_OutAnim.SetFrame(0.0f);
    m_Layout.Animate();
    m_IsShown = false;
}

// 0x0031EDFC (name is ours)
void ItemSelectNameWindow::Hide()
{
    if (m_IsShown == true) {
        SetFlagVisible(m_Layout.FindPane("N_all"), false);
        m_Layout.Animate();
        m_IsShown = false;
    }
}

// 0x0031EE44 (name is ours)
void SantaBagWindow::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
    for (s32 i = 0; i < ITEM_NUM; i++) {
        if (m_Icons[i].m_IsEmpty != true) {
            ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Icons[i].m_Layout, true);
        }
    }
    m_NameWindow.Draw();
}

// 0x0031EEA8 (name is ours)
void ItemSelectNameWindow::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
}

// 0x0031EEC4 (name is ours)
bool ItemSelectNameWindow::Setup(ssys::ma::lyt::ArcResAccReader* reader)
{
    m_pReader = reader;
    if (reader == NULL) {
        m_pReader = &m_Reader;
    }
    m_pReader->GetResourceAccessorVRAM()->RegistFont(
        font::Mgr::s_pInstance->GetFontName(font::GARDEN_MSG_16)->getCString(),
        font::Mgr::s_pInstance->GetFont(font::GARDEN_MSG_16));
    m_Layout.SetArcResAccReader(m_pReader);
    m_Layout.Build("itm_slct_win.bclyt", NULL, NAME_WINDOW_CMD_CACHE_SIZE);
    m_Layout.SetLayer(NAME_WINDOW_LAYER);
    m_InAnim.Initialize("itm_slct_win_in_itm_nm.bclan", m_pReader);
    m_OutAnim.Initialize("itm_slct_win_out_itm_nm.bclan", m_pReader);
    SetFlagVisible(m_Layout.FindPane("N_all"), false);
    SetFlagVisible(m_Layout.FindPane("N_slct_win"), false);
    m_pText = m_Layout.FindTextBox("T_itm_nm_00");
    m_Render.SetTextBoxes(m_pText, NULL);
    m_pWindowPane = m_Layout.FindPane("W_itm_nm_00");
    const nw::lyt::Size size(m_pWindowPane->m_Size.width, m_pWindowPane->m_Size.height + 0.5f);
    m_pWindowPane->m_Size = size;
    m_Layout.Animate();
    m_IsShown = false;
    Start("ItemSelectNameWindow", s_StateInfos, 3);
    return true;
}

// 0x0031F10C (name is ours)
bool ItemSelectNameWindow::Finalize()
{
    if (m_IsArchiveRead == true) {
        m_Reader.Clear();
    }
    m_Layout.UnbindAllAnimation();
    m_Render.Clear();
    return true;
}

// 0x0031F140 (name is ours)
void SantaBagWindow::Update()
{
    Call();
    m_Layout.Animate();
    m_NameWindow.Update();
}

// 0x0031F1DC (name is ours)
void ItemSelectNameWindow::Update()
{
    Call();
}

// 0x0031F264 (name is ours)
bool ItemSelectNameWindow::ReadArchive()
{
    const bool result = m_Reader.ReadArc("Layout/ItemWin/itm_slct_win.arc");
    if (result) {
        m_IsArchiveRead = true;
    }
    return result;
}

// 0x0031F2A8 (name after the RTTI)
ItemSelectNameWindow::ItemSelectNameWindow()
    : m_pReader(NULL), m_pWindowPane(NULL), m_Unknown0x3C0(0), m_pPane(NULL), m_pText(NULL), m_Render(21),
      m_IsShown(false), m_IsArchiveRead(false)
{
}

// 0x0031F37C
// 0x0031F33C (deleting dtor)
ItemSelectNameWindow::~ItemSelectNameWindow()
{
    // (only the members are destroyed)
}

// 0x00724BD0
bool ItemSelectNameWindow::IsWaiting() const
{
    return GetState() == &ItemSelectNameWindow::State_Wait;
}
