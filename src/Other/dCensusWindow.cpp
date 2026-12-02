#include "Other/dCensusWindow.h"

#include "font/dMgr.h"
#include "nw/lyt/lyt_Pane.h"

// 0x00954360
CensusSetting g_CensusSetting = {"pcensus_00", "pcensus_cntnt_00", 0};

// 0x0087ADE4
const CensusWindow::Info CensusWindow::s_StateInfos[4] = {
    {"Idle", &CensusWindow::Trans_Idle, &CensusWindow::State_Idle},
    {"In", &CensusWindow::Trans_In, &CensusWindow::State_In},
    {"Neutral", &CensusWindow::Trans_Neutral, &CensusWindow::State_Neutral},
    {"Out", &CensusWindow::Trans_Out, &CensusWindow::State_Out},
};

// 0x001FEFBC Idle
void CensusWindow::State_Idle()
{
    // empty (in the original too)
}

// 0x001FEFC0 Idle
void CensusWindow::Trans_Idle()
{
    // empty (in the original too)
}

// 0x001FEFC4 Neutral
void CensusWindow::State_Neutral()
{
    if (m_IsLocked) {
        return;
    }
    m_List.m_ScrollBar.Process();
    if (m_List.m_ScrollBar.m_IsDragging) {
        m_List.UpdateHeader();
    }
    m_IsDecided = m_List.m_ScrollBar.m_IsDragging != false;
    m_List.m_Layout.Animate();
    m_BG.m_Layout.Animate();
}

// 0x001FF030 Neutral
void CensusWindow::Trans_Neutral()
{
    m_List.m_ScrollBar.SetFrozen(false);
}

// 0x001FF040 In
void CensusWindow::State_In()
{
    m_List.SetScissor(m_BG.m_Layout.FindPane("N_frame_00"));
    bool isBgDone;
    bool isListDone;
    if (g_Unknown954378 != 0) {
        isBgDone = m_BG.m_InOut.Update();
        isListDone = m_List.m_InOut.Update();
    } else {
        isBgDone = m_BG.UpdateAnimation();
        isListDone = m_List.UpdateAnimation();
    }
    if (isListDone & isBgDone) {
        Change(&CensusWindow::State_Neutral);
    }
}

// 0x001FF0D4 In
void CensusWindow::Trans_In()
{
    if (g_Unknown954378 != 0) {
        m_BG.m_InOut.m_State = InOutAnimation::STATE_IN;
        m_List.m_InOut.SetState(InOutAnimation::STATE_IN);
        return;
    }
    m_BG.StartAnimation(InOutWindow::ANIM_IN);
    m_List.StartAnimation(InOutWindow::ANIM_IN);
}

// 0x001FF12C Out
void CensusWindow::State_Out()
{
    m_List.SetScissor(m_BG.m_Layout.FindPane("N_frame_00"));
    bool isBgDone;
    bool isListDone;
    if (g_Unknown954378 != 0) {
        isBgDone = m_BG.m_InOut.Update();
        isListDone = m_List.m_InOut.Update();
    } else {
        isBgDone = m_BG.UpdateAnimation();
        isListDone = m_List.UpdateAnimation();
    }
    if (isListDone & isBgDone) {
        Change(&CensusWindow::State_Idle);
    }
}

// 0x001FF1C0 Out
void CensusWindow::Trans_Out()
{
    if (g_Unknown954378 != 0) {
        m_BG.m_InOut.m_State = InOutAnimation::STATE_OUT;
        m_List.m_InOut.SetState(InOutAnimation::STATE_OUT);
        return;
    }
    m_BG.StartAnimation(InOutWindow::ANIM_OUT);
    m_List.StartAnimation(InOutWindow::ANIM_OUT);
}

// 0x001FF218 slot 0x0C
// 0x00776528 (thunk)
void CensusWindow::StartIn()
{
    Change(&CensusWindow::State_In);
}

// 0x001FF230 slot 0x14
// 0x00776544 (thunk)
void CensusWindow::StartOut()
{
    Change(&CensusWindow::State_Out);
}

// 0x001FF250 slot 0x1C
// 0x001FF248 (thunk)
bool CensusWindow::Setup()
{
    bool isRead = true;
    if (!m_Reader.ReadArc("Layout/passWin/m_pcensus.arc")) {
        isRead = false;
    } else {
        font::Mgr* fonts = font::Mgr::s_pInstance;
        m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                        fonts->GetFont(font::GARDEN_MSG_16));
    }
    if (!isRead) {
        return false;
    }
    InOutWindow::InitArg arg;
    arg.reader = &m_Reader;
    arg.name = g_CensusSetting.bgName;
    arg.cmdCacheSize = 0x1000;
    arg.isUpper = false;
    const bool isBgDone = m_BG.Initialize(arg);
    arg.reader = &m_Reader;
    arg.name = g_CensusSetting.listName;
    arg.cmdCacheSize = 0x7000;
    arg.isUpper = false;
    if (!(m_List.Initialize(arg) & isBgDone)) {
        return false;
    }
    m_List.m_ScrollBar.SetParent(m_BG.m_Layout.FindPane("N_scrl_pos_00"));
    nw::lyt::Pane* listAll = m_List.m_pListAll;
    const nn::math::VEC3 position(listAll->m_Translate.x, m_List.m_ListOffset, listAll->m_Translate.z);
    listAll->SetTranslate(position);
    Start("CensusWindow", s_StateInfos, 4);
    Change(&CensusWindow::State_Idle);
    return true;
}

// 0x001FF430 slot 0x20
// 0x00776560 (thunk)
void CensusWindow::Update()
{
    Call();
}

// 0x001CBC30 slot 0x24
// 0x0077650C (thunk)
// (its code lies in front of InOutWindow::Draw and falls into it)
void CensusWindow::Draw()
{
    m_BG.InOutWindow::Draw();
    m_List.InOutWindow::Draw();
}

// 0x001FF4B8 slot 0x28
// 0x007765E8 (thunk)
bool CensusWindow::Finalize()
{
    const bool isBgDone = m_BG.InOutWindow::Finalize();
    if (!(m_List.CensusContentList::Finalize() & isBgDone)) {
        return false;
    }
    m_Reader.Clear();
    return true;
}

// 0x001FF560 (name after the RTTI)
CensusWindow::CensusWindow()
{
    // (only the members and the base are constructed)
}

// 0x001FF6E0 slot 0x00
// 0x007766A0 (deleting thunk)
// 0x007766F4 (thunk)
// 0x001FF68C (deleting dtor)
CensusWindow::~CensusWindow()
{
    // (only the members are destroyed)
}

// 0x00712E74 (copy in the area of the inline functions; the original calls it)
// 0x00776B10 (thunk)
DECOMP_NOINLINE bool CensusWindow::IsInDone() const
{
    return GetState() != &CensusWindow::State_In;
}

// 0x00712EC8 (copy in the area of the inline functions; the original calls it)
// 0x00776B68 (thunk)
DECOMP_NOINLINE bool CensusWindow::IsOutDone() const
{
    return GetState() != &CensusWindow::State_Out;
}
