#include "Npc/dNpcNetShareInfo.h"
#include "ssys/ma/dVec3.h"
#include "Player/dPlayerApi.h"
#include "Bs/dBsTelop.h"
#include "Audio/bgm/dBgmMgr.h"
#include "Bs/dBsDemoCancelMgr.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsTelopExtern.h"
#include "Bs/dBsTelopTable.h"
#include "Bs/dBsTourMgr.h"
#include "font/dMgr.h"
#include "g3d/g3d_System.h"
#include "nw/lyt/lyt_Pane.h"
#include "nw/lyt/lyt_TextBox.h"
#include "Other/dFormatBuffer.h"
#include "script/dScriptExtern.h"
#include "script/dStrMgr.h"
#include "script/dUiMgr.h"
#include "sead/hostio/seadNode.h"
#include "sead/seadSafeStringBase.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/dAllocator.h"
#include "ssys/ma/dLoadSplit.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "ssys/ma/lyt/lyt_Api.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "time/time_Api.h"

namespace {

const u32 CMD_CACHE_SIZE = 0x3000;
const u8 LAYER = 139;
// the steps of Initialize
const s32 INIT_STEP_BUILD = 0;
const s32 INIT_STEP_SETUP = 1;
// the seconds a telop may still start after its request
const s32 REQUEST_SECONDS = 6;
// the text moves by this in a frame; it starts and ends this far outside (half of the upper screen)
const f32 SCROLL_SPEED = 2.7f;
const f32 SCREEN_HALF_WIDTH = 200.0f;

// the state of all telops (it outlives the process: a telop goes on in the next stage)
struct TelopState
{
    u8 next;              // 0x0 BsTelop::TelopName: requested
    u8 current;           // 0x1 shown
    bool isChangeRequested; // 0x2 the text scrolled through and another one waits
    bool isShown;         // 0x3
};

// (RTTI N36_GLOBAL__N__12_dBsTelop_cpp_6a81c5069TelopNodeE; a host I/O node)
// vtable 0x00857A18 (vptr 0x00857A20), offset_to_top 0, 1 entries
class TelopNode : public sead::hostio::Node
{
public:
    TelopNode() : m_pTelop(NULL), m_Unknown8(0), m_UnknownC(0) {}

    BsTelop* m_pTelop; // 0x4
    u32 m_Unknown8;    // 0x8
    u32 m_UnknownC;    // 0xC
};

} // namespace

// 0x00951700
TelopState s_TelopState = {BsTelop::TELOP_NONE, BsTelop::TELOP_NONE, false, false};
// (until then s_TelopState.next may start)
// 0x00998DE8
nn::fnd::DateTimeParameters s_TelopEndDate;
// the name in the text (a player or a tour)
// 0x00998DF4
script::WordFix<64> s_TelopWord;
// Layout/Telop/telop.arc
// 0x00998E8C
ssys::ma::LoadSplit s_TelopFile;
// 0x00998F78
TelopNode s_TelopNode;

namespace {

// a telop may replace the requested and the shown one (a lower group is more important)
inline bool CanReplace(u32 telop)
{
    if (s_TelopState.next != BsTelop::TELOP_NONE && BsTelop::GetGroup(telop) > BsTelop::GetGroup(s_TelopState.next)) {
        return false;
    }
    return BsTelop::GetGroup(telop) <= BsTelop::GetGroup(s_TelopState.current);
}

inline void SetEndDate()
{
    s_TelopEndDate = *time::GetCurrentDate();
    time::AddSeconds(&s_TelopEndDate, REQUEST_SECONDS);
}

} // namespace

// 0x0060BA30 (name is ours)
void BsTelop::Scroll()
{
    ssys::ma::Vec3 translate = m_pTextPane->m_Translate;
    if (ssys::ma::Chase(&translate.x, -m_StartX, SCROLL_SPEED)) {
        // the text left the screen: the next one or once more
        if (s_TelopState.next != s_TelopState.current) {
            s_TelopState.isChangeRequested = true;
        } else {
            translate.x = m_StartX;
            m_pTextPane->SetTranslate(translate);
        }
    } else {
        m_pTextPane->SetTranslate(translate);
    }
    m_Layout.Animate();
}

// 0x0060BAEC
void BsTelop::State_In()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim);
        Change(&BsTelop::State_Show);
        return;
    }
    m_InAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x0060BB3C
void BsTelop::Enter_In()
{
    s_TelopState.isShown = true;
    s_TelopState.isChangeRequested = false;
    m_pPane->m_Alpha = 255;
    m_Layout.BindAnimation(&m_InAnim);
    m_InAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x0060BB90 (name is ours)
void BsTelop::EndTelop()
{
    s_TelopEndDate = *time::GetCurrentDate();
    s_TelopState.next = TELOP_NONE;
    s_TelopState.current = TELOP_NONE;
}

// 0x0060BBC8 | libgarden [tier A]
void BsTelop::ShowTourTelop(TelopName telop, TourName tour)
{
    if (IsBlocked(telop) || GetGroup(telop) != GROUP_TOUR || tour == -1 || !CanReplace(telop)) {
        return;
    }
    s_TelopState.next = telop;
    if (telop == TELOP_TOUR_DEPARTED) {
        switch (PlayerGetBusyKind(false)) {
        case PLAYER_BUSY_WINDOW:
            s_TelopState.next = TELOP_CLOSE_WINDOW;
            break;
        case PLAYER_BUSY_TALK:
            s_TelopState.next = TELOP_END_CONVERSATION;
            break;
        }
    }
    script::StrMgr::s_pInstance->GetString(&s_TelopWord, "STR_Tour_name", Func6C5E18(tour));
    if (telop == TELOP_TOUR_DEPARTED &&
        (s_TelopState.next == TELOP_CLOSE_WINDOW || s_TelopState.next == TELOP_END_CONVERSATION) &&
        BsDemoCancelMgr::s_pInstance != NULL) {
        BsDemoCancelMgr::s_pInstance->Activate();
    }
    SetEndDate();
}

// 0x0060BD08 (name is ours)
bool BsTelop::IsBlocked(u32 telop)
{
    if (stage::GetCurrent() == stage::NAME_TITLE || stage::IsKind(stage::KIND_INCLUDE_SAVE, stage::GetCurrent()) ||
        stage::GetCurrent() == stage::NAME_PHOTO_BOX || BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_QR_ENCODER) ||
        BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_QR_READER)) {
        return true;
    }
    // (during a demo only the messages of the photos)
    if (audio::bgm::IsSubActive() || NpcNetShareInfo::GetInstance()->IsOwnPlayerUnk34Set() || stage::GetCurrent() == stage::NAME_STATION_ENTRY_DEMO ||
        stage::GetCurrent() == stage::NAME_STATION_COME_HOME_DEMO || stage::GetCurrent() == stage::NAME_STATION_RETIRE_DEMO) {
        return GetGroup(telop) != GROUP_PHOTO;
    }
    return false;
}

// 0x0060BDC4 (name is ours)
u32 BsTelop::GetGroup(u32 telop)
{
    if (telop <= TELOP_GET_OFF_BOAT) {
        return GROUP_NETWORK;
    }
    if (telop >= TELOP_SD_NOT_INSERTED && telop <= TELOP_SD_ERROR) {
        return GROUP_PHOTO;
    }
    if (telop >= TELOP_TOUR_DEPARTING && telop <= TELOP_TOUR_CANCELED) {
        return GROUP_TOUR;
    }
    if (telop >= TELOP_TOWN_DEPARTING_SOON && telop <= TELOP_TOWN_CANCELED) {
        return GROUP_TOWN;
    }
    if (telop == TELOP_NEW_FRIEND) {
        return GROUP_FRIEND;
    }
    if (telop >= TELOP_GAME_30_SECONDS && telop <= TELOP_GAME_OVER) {
        return GROUP_GAME;
    }
    if (telop >= TELOP_HIDE_AND_SEEK_START && telop <= TELOP_HIDE_AND_SEEK_TIME_UP) {
        return GROUP_HIDE_AND_SEEK;
    }
    if (telop >= TELOP_WEEDING_START && telop <= TELOP_WEEDING_STOP) {
        return GROUP_WEEDING;
    }
    if (telop >= TELOP_TIMER_START && telop <= TELOP_TIMER_TIME_UP) {
        return GROUP_TIMER;
    }
    return GROUP_OTHER;
}

// 0x0060BE50
void BsTelop::State_Out()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim);
        s_TelopState.isShown = false;
        if (s_TelopState.next == TELOP_NONE) {
            m_Render.Clear();
        }
        s_TelopState.current = TELOP_NONE;
        Change(&BsTelop::State_Wait);
        return;
    }
    m_OutAnim.IncreaseFrame();
    Scroll();
}

// 0x0060BECC
void BsTelop::Enter_Out()
{
    m_Layout.BindAnimation(&m_OutAnim);
    m_OutAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x0060BEFC (name is ours)
void BsTelop::SetupText(bool isSilent)
{
    if (!isSilent) {
        s_TelopState.current = s_TelopState.next;
        if (s_TelopState.current == TELOP_NEW_FRIEND) {
            SoundMgr::PlaySound(SE_SYS_TELOP_FRIEND_REGIST, 0.0f);
        } else if (s_TelopState.current == TELOP_TOWN_DEPARTING_SOON || s_TelopState.current == TELOP_TOWN_CANCELED) {
            SoundMgr::PlaySound(SE_SYS_TELOP_NET, 0.0f);
        } else if (GetGroup(s_TelopState.current) == GROUP_PHOTO) {
            SoundMgr::PlaySound(SE_SYS_TELOP_ERROR, 0.0f);
        } else if (GetGroup(s_TelopState.current) == GROUP_NETWORK || GetGroup(s_TelopState.current) == GROUP_TOUR) {
            SoundMgr::PlaySound(SE_SYS_TELOP_NET, 0.0f);
        }
    }
    script::UiMgr::s_pInstance->Begin(NULL);
    if (s_TelopState.current == TELOP_PLAYER_ARRIVED || s_TelopState.current == TELOP_NEW_FRIEND) {
        script::UiMgr::s_pInstance->GetPhrase()->SetWord2B4(s_TelopWord, 0);
    } else if (GetGroup(s_TelopState.current) == GROUP_TOUR) {
        script::UiMgr::s_pInstance->GetPhrase()->SetTag5_32(s_TelopWord, 12);
    } else if (GetGroup(s_TelopState.current) == GROUP_TOWN) {
        const SvTownId* town = &GetGardenPlus()->data.townData.townData1;
        script::WordFix<9> name;
        MakeTownName(&name, town);
        script::UiMgr::s_pInstance->GetPhrase()->SetWord2BC(name, 0);
    }
    script::UiMgr::s_pInstance->ReadWord(&m_Text, "SYS_2D_UI", s_TelopLabels[s_TelopState.current], 0);
    script::UiMgr::s_pInstance->End(NULL);
    s_TelopState.next = TELOP_NONE;
    m_Render.SetText(&m_Text);
    m_Render.CommitText();

    // the text boxes as wide as the text; it starts outside of the screen
    const f32 width = m_Render.MeasureWidth() + 0.5f;
    m_pTextBox->m_Size = nw::lyt::Size(width, m_pTextBox->m_Size.height);
    if (m_pTextBox2 != NULL) {
        m_pTextBox2->m_Size = nw::lyt::Size(width, m_pTextBox2->m_Size.height);
    }
    m_StartX = SCREEN_HALF_WIDTH + width * 0.5f;
    ssys::ma::Vec3 translate = m_pTextPane->m_Translate;
    translate.x = m_StartX;
    m_pTextPane->SetTranslate(translate);
}

// 0x0060C238
void BsTelop::State_Wait()
{
    if (s_TelopState.next != TELOP_NONE && !IsBlocked(s_TelopState.next)) {
        script::RenderGarden& render = m_Render;
        render.SetTextBoxes(m_pTextBox, NULL);
        SetupText(false);
        Change(&BsTelop::State_In);
    }
}

// 0x0060C1C8
void BsTelop::State_Show()
{
    Scroll();
    if (s_TelopState.next != TELOP_NONE) {
        if (s_TelopState.next != s_TelopState.current) {
            Change(&BsTelop::State_Out);
            return;
        }
        s_TelopState.next = TELOP_NONE;
    }
    if (s_TelopState.isChangeRequested || IsBlocked(s_TelopState.current)) {
        Change(&BsTelop::State_Out);
    }
}

// 0x0060C298
void BsTelop::Enter_Show()
{
    // empty (in the original too)
}

// 0x0060C29C
void BsTelop::Enter_Wait()
{
    // empty (in the original too)
}

// 0x0060C2A0 (name is ours)
void BsTelop::ShowNameTelop(TelopName telop, const script::IWord* name)
{
    if (IsBlocked(telop) || GetGroup(telop) != GROUP_FRIEND || !CanReplace(telop)) {
        return;
    }
    s_TelopState.next = telop;
    static_cast<script::IWord&>(s_TelopWord).Copy(*name);
    SetEndDate();
}

// 0x0060C35C slot 0x30
oml::framework::Result BsTelop::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, false);
    return oml::framework::RESULT_SUCCESS;
}

// the states with their names (debug); the machine starts waiting
// 0x00857958
const BsTelop::StateInfo BsTelop::s_StateInfos[4] = {
    {"待機処理", &BsTelop::Enter_Wait, &BsTelop::State_Wait},
    {"入場処理", &BsTelop::Enter_In, &BsTelop::State_In},
    {"退場処理", &BsTelop::Enter_Out, &BsTelop::State_Out},
    {"表示処理", &BsTelop::Enter_Show, &BsTelop::State_Show},
};

// 0x0060C37C slot 0x0C
oml::framework::Result BsTelop::Initialize()
{
    m_Reader.SetData(s_TelopFile.m_pData, ".");
    switch (m_InitStep) {
    case INIT_STEP_BUILD: {
        const font::Mgr* fonts = font::Mgr::s_pInstance;
        m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                       fonts->GetFont(font::GARDEN_MSG_16));
        m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_RUBY)->getCString(),
                                                       fonts->GetFont(font::GARDEN_RUBY));
        m_Layout.SetArcResAccReader(&m_Reader);
        m_Layout.Build("telop.bclyt", NULL, CMD_CACHE_SIZE);
        m_InitStep++;
        return oml::framework::RESULT_RETRY;
    }
    case INIT_STEP_SETUP:
        break;
    default:
        return oml::framework::RESULT_RETRY;
    }
    m_InAnim.Initialize("telop_in.bclan", &m_Reader);
    m_OutAnim.Initialize("telop_out.bclan", &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "telop", "pos");
    m_PosAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    m_pPane = m_Layout.FindPane("N_telop");
    m_pTextPane = m_Layout.FindPane("N_txt_00");
    m_pTextBox = m_Layout.FindTextBox("T_msg_00_W");
    m_pTextBox2 = NULL;
    m_Layout.SetGroupVisible("G_txt_01", true);
    m_Layout.SetGroupVisible("G_txt_00", false);
    m_Layout.BindAnimation(&m_OutAnim);
    m_OutAnim.SetLastFrame();
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_OutAnim);
    m_Layout.SetLayer(LAYER);
    Start("BsTelop", s_StateInfos, 4);
    if (stage::IsKind(stage::KIND_TOUR, stage::GetCurrent()) && BsTourMgr::GetState() != BsTourMgr::STATE_PLAY) {
        s_TelopState.next = TELOP_NONE;
        s_TelopState.current = TELOP_NONE;
    }
    // the telop of the stage before goes on
    if (s_TelopState.current != TELOP_NONE && Func2FB6DC(s_TelopEndDate, *time::GetCurrentDate())) {
        m_Render.SetTextBoxes(m_pTextBox, NULL);
        SetupText(true);
        s_TelopState.isShown = true;
        s_TelopState.isChangeRequested = false;
        m_pPane->m_Alpha = 255;
        m_Layout.BindAnimation(&m_InAnim);
        m_InAnim.SetLastFrame();
        m_Layout.Animate();
        m_Layout.UnbindAnimation(&m_InAnim);
        Change(&BsTelop::State_Show);
    } else {
        s_TelopState.current = TELOP_NONE;
    }
    s_TelopNode.m_pTelop = this;
    return oml::framework::RESULT_SUCCESS;
}

// 0x0060C734 slot 0x24
oml::framework::Result BsTelop::Calc()
{
    Call();
    if (Mode::IsState(&BsTelop::State_Wait)) {
        return oml::framework::RESULT_SUCCESS;
    }
    // (the place while the 3D scene is rendered)
    if (g3d::IsRendering() == true) {
        if (!m_IsScenePosition) {
            m_Layout.BindAnimation(&m_PosAnim);
            m_PosAnim.SetLastFrame();
            m_Layout.Animate();
            m_Layout.UnbindAnimation(&m_PosAnim);
            m_IsScenePosition = true;
        }
    } else if (m_IsScenePosition) {
        m_Layout.BindAnimation(&m_PosAnim);
        m_PosAnim.SetFrame(0.0f);
        m_Layout.Animate();
        m_Layout.UnbindAnimation(&m_PosAnim);
        m_IsScenePosition = false;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0060C8A8 (name is ours)
bool BsTelop::LoadArchive()
{
    return s_TelopFile.Read(sead::SafeStringBase<char>("Layout/Telop/telop.arc"), ssys::ma::lyt::GetDeviceAllocator()->m_pHeap, 128);
}

// 0x0060C900 | libgarden [tier A]
void BsTelop::ShowTelop(TelopName telop)
{
    if (IsBlocked(telop) || GetGroup(telop) == GROUP_TOUR || !CanReplace(telop)) {
        return;
    }
    s_TelopState.next = telop;
    if (GetGroup(telop) == GROUP_NETWORK && telop <= TELOP_ISLAND_SOMEONE_LEAVING) {
        // what the player has to do first
        switch (PlayerGetBusyKind(telop == TELOP_SOMEONE_HERE)) {
        case PLAYER_BUSY_WINDOW:
            s_TelopState.next = TELOP_CLOSE_WINDOW;
            break;
        case PLAYER_BUSY_TALK:
            s_TelopState.next = TELOP_END_CONVERSATION;
            break;
        case PLAYER_BUSY_BOAT:
            s_TelopState.next = TELOP_GET_OFF_BOAT;
            break;
        }
        if (telop == TELOP_ISLAND_SOMEONE_LEAVING &&
            (s_TelopState.next == TELOP_CLOSE_WINDOW || s_TelopState.next == TELOP_END_CONVERSATION) &&
            BsDemoCancelMgr::s_pInstance != NULL) {
            BsDemoCancelMgr::s_pInstance->Activate();
        }
    }
    SetEndDate();
}

// 0x0060CA24 slot 0x18
oml::framework::Result BsTelop::Finalize()
{
    if ((stage::IsKind(stage::KIND_TOUR, stage::GetCurrent()) && BsTourMgr::GetState() != BsTourMgr::STATE_PLAY) ||
        stage::IsKind(stage::KIND_SCREEN, stage::GetNext()) || s_TelopState.current == TELOP_STORE_NOT_STAFFED) {
        s_TelopState.next = TELOP_NONE;
        s_TelopState.current = TELOP_NONE;
    }
    m_Layout.UnbindAllAnimation();
    m_Render.Clear();
    m_Reader.Clear();
    s_TelopNode.m_pTelop = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x0060CAC8
BsTelop::BsTelop()
    : m_pPane(NULL), m_pTextPane(NULL), m_pTextBox(NULL), m_pTextBox2(NULL), m_Unknown454(0), m_Render(TEXT_LENGTH),
      m_InitStep(INIT_STEP_BUILD), m_StartX(0.0f), m_Unknown62C(false), m_Unknown630(0.0f), m_IsScenePosition(false)
{
}

// 0x0060CC50 slot 0x00
// 0x0060CBDC (deleting dtor)
// 0x00775B84 (thunk)
// 0x00775B14 (deleting thunk)
BsTelop::~BsTelop()
{
    // (only the members are destroyed)
}
