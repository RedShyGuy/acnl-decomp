#include "Bs/dBsMenuBingoCard.h"

#include "Bs/dBsMenuMgr.h"
#include "font/dMgr.h"
#include "nn/math/math_ARMv6.h"
#include "nw/lyt/lyt_Pane.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvProcExtern.h"

namespace {
// the command cache size of the layouts
const u32 CMD_CACHE_SIZE = 0x2000;
// the layer of the layouts (the upper screen: UPPER_LAYER)
const u8 LAYER = 149;
const u8 UPPER_LAYER = 131;
// the layouts of the lower screen on the upper one
const f32 UPPER_SCALE_X = 0.8f;
// the lines with four punched fields after which no reach sound plays any more
const s32 REACH_SOUND_MAX = 3;
// the bytes of the bingo state of the game (Func2FC0D0)
const s32 DRAWN_INDEX = 17;
const s32 IS_NUMBER_DRAWN = 18;

// whether the line of LINE_LENGTH fields from start (step apart) is punched
inline bool IsLinePunched(BingoMassBase* const* masses, s32 start, s32 step)
{
    for (s32 i = 0; i < BsMenuBingoCard::LINE_LENGTH; i++) {
        if (masses[start + i * step]->m_Number != 0) {
            return false;
        }
    }
    return true;
}

// the fields of the line start their loop animation
inline void StartLineLoop(BingoMassBase* const* masses, s32 start, s32 step)
{
    for (s32 i = 0; i < BsMenuBingoCard::LINE_LENGTH; i++) {
        BingoMassBase* mass = masses[start + i * step];
        if (mass->m_LoopAnim.IsUnbound()) {
            mass->m_Layout.BindAnimation(&mass->m_LoopAnim, mass->m_Layout.FindGroup("G_roop_00"), false);
            mass->m_LoopAnim.SetFrame(0.0f);
        }
    }
}

// the punched fields of the line
inline s32 CountPunched(BingoMassBase* const* masses, s32 start, s32 step)
{
    s32 num = 0;
    for (s32 i = 0; i < BsMenuBingoCard::LINE_LENGTH; i++) {
        if (masses[start + i * step]->m_Number == 0) {
            num++;
        }
    }
    return num;
}

// the button of a field; the field of the drawn number is punched
inline void UpdateMass(BingoMassBase* mass)
{
    mass->m_Layout.m_IsAnimationChanged = false;
    mass->m_Control.Update();
    if (mass->m_Control.IsSelectOkDone()) {
        mass->m_Control.UnselectCurrent();
        mass->m_Control.Reset();
        if (mass->m_Index == BsMenuBingoCard::s_DrawnIndex) {
            BsMenuMgr::s_IsBingoNumberPunched = true;
            mass->Punch();
        }
    }
    if (mass->m_Layout.m_IsAnimationChanged) {
        mass->m_Layout.Animate();
    }
}
} // namespace

// 0x0095071C
u32 BsMenuBingoCard::s_DrawnIndex;
// 0x00950720
BsMenuBingoCard* BsMenuBingoCard::s_pInstance;

// 0x00849228
const BsMenuBingoCard::Info BsMenuBingoCard::s_StateInfos[7] = {
    {"In", &BsMenuBingoCard::Trans_In, &BsMenuBingoCard::State_In},
    {"WaitDecideNumber", &BsMenuBingoCard::Trans_WaitDecideNumber, &BsMenuBingoCard::State_WaitDecideNumber},
    {"PushHole", &BsMenuBingoCard::Trans_PushHole, &BsMenuBingoCard::State_PushHole},
    {"PushHoleCenter", &BsMenuBingoCard::Trans_PushHoleCenter, &BsMenuBingoCard::State_PushHoleCenter},
    {"Out", &BsMenuBingoCard::Trans_Out, &BsMenuBingoCard::State_Out},
    {"Bingo", &BsMenuBingoCard::Trans_Bingo, &BsMenuBingoCard::State_Bingo},
    {"Idle", &BsMenuBingoCard::Trans_Idle, &BsMenuBingoCard::State_Idle},
};

// 0x007EF7C0
template oml::framework::Process* oml::framework::Process::Create<BsMenuBingoCard>();

// 0x002868C8 (name is ours)
void BsMenuBingoCard::UpdateMasses()
{
    if (m_ActiveMass == NO_MASS) {
        for (s32 i = 0; i < MASS_NUM; i++) {
            UpdateMass(m_Masses[i]);
            if (m_Masses[i]->m_Control.IsSelectingOk()) {
                m_ActiveMass = i;
                return;
            }
        }
        return;
    }
    UpdateMass(m_Masses[m_ActiveMass]);
    ButtonActionControlTouchOkAnmSwitch& control = m_Masses[m_ActiveMass]->m_Control;
    if (!control.IsSelectOkDone() && !control.IsSelectOkOngoing()) {
        m_ActiveMass = NO_MASS;
    }
}

// 0x00286A6C (name is ours)
void BsMenuBingoCard::UpdateMassPositions()
{
    for (s32 i = 0; i < MASS_NUM; i++) {
        nn::math::VEC3 pos(0.0f, 0.0f, 0.0f);
        const nn::math::MTX34 mtx = m_pPositionPanes[i]->m_GlbMtx;
        nn::math::ARMv6::VEC3TransformAsm(&pos, &mtx, &pos);
        BingoMassBase* mass = m_Masses[i];
        mass->m_Layout.FindPane("N_all_00")->SetTranslate(pos);
        mass->m_Layout.ssys::ma::lyt::Layout::Animate();
    }
}

// 0x00286B14 (name is ours)
s32 BsMenuBingoCard::CountReaches()
{
    s32 num = 0;
    for (s32 x = 0; x < LINE_LENGTH; x++) {
        if (CountPunched(m_Masses, x, LINE_LENGTH) == LINE_LENGTH - 1) {
            num++;
        }
    }
    for (s32 y = 0; y < LINE_LENGTH; y++) {
        if (CountPunched(m_Masses, y * LINE_LENGTH, 1) == LINE_LENGTH - 1) {
            num++;
        }
    }
    if (CountPunched(m_Masses, 0, LINE_LENGTH + 1) == LINE_LENGTH - 1) {
        num++;
    }
    if (CountPunched(m_Masses, LINE_LENGTH - 1, LINE_LENGTH - 1) == LINE_LENGTH - 1) {
        num++;
    }
    return num;
}

// 0x00286C24 (name is ours)
void BsMenuBingoCard::RequestClose()
{
    Change(&BsMenuBingoCard::State_Out);
}

// 0x00286C40 (name from the table)
void BsMenuBingoCard::State_Idle()
{
    // empty (in the original too)
}

// 0x00286C44 (name from the table)
void BsMenuBingoCard::Trans_Idle()
{
    // empty (in the original too)
}

// 0x00286C48 (name is ours)
s32 BsMenuBingoCard::CountBingos()
{
    s32 num = 0;
    for (s32 x = 0; x < LINE_LENGTH; x++) {
        if (IsLinePunched(m_Masses, x, LINE_LENGTH)) {
            StartLineLoop(m_Masses, x, LINE_LENGTH);
            num++;
        }
    }
    for (s32 y = 0; y < LINE_LENGTH; y++) {
        if (IsLinePunched(m_Masses, y * LINE_LENGTH, 1)) {
            StartLineLoop(m_Masses, y * LINE_LENGTH, 1);
            num++;
        }
    }
    if (IsLinePunched(m_Masses, 0, LINE_LENGTH + 1)) {
        StartLineLoop(m_Masses, 0, LINE_LENGTH + 1);
        num++;
    }
    if (IsLinePunched(m_Masses, LINE_LENGTH - 1, LINE_LENGTH - 1)) {
        StartLineLoop(m_Masses, LINE_LENGTH - 1, LINE_LENGTH - 1);
        num++;
    }
    return num;
}

// 0x002872E4 (name from the table)
void BsMenuBingoCard::State_Bingo()
{
    for (s32 i = 0; i < MASS_NUM; i++) {
        BingoMassBase* mass = m_Masses[i];
        mass->m_LoopAnim.IncreaseFrame();
        mass->m_Layout.ssys::ma::lyt::Layout::Animate();
    }
    m_BaseLoopAnim.IncreaseFrame();
    m_BaseLayout.ssys::ma::lyt::Layout::Animate();
    m_ScreenLoopAnim.IncreaseFrame();
    m_ScreenLayout.ssys::ma::lyt::Layout::Animate();
}

// 0x00287348 (name from the table)
void BsMenuBingoCard::Trans_Bingo()
{
    m_BaseLayout.BindAnimation(&m_BaseLoopAnim, m_BaseLayout.FindGroup("G_roop_00"), false);
    m_BaseLoopAnim.SetFrame(0.0f);
    m_ScreenLayout.BindAnimation(&m_ScreenLoopAnim, m_ScreenLayout.FindGroup("G_roop_00"), false);
    m_ScreenLoopAnim.SetFrame(0.0f);
    SoundMgr::PlaySound(SE_SYS_BINGO_CLEAR, 0.0f);
}

// 0x002873F0 (name from the table)
void BsMenuBingoCard::State_PushHole()
{
    UpdateMasses();
    if (!BsMenuMgr::s_IsBingoNumberPunched) {
        return;
    }
    const s32 bingos = CountBingos();
    if (bingos != 0) {
        Change(&BsMenuBingoCard::State_Bingo);
        GetCensus()->AddTotalBingoWins(bingos);
        return;
    }
    if (static_cast<u32>(m_ReachNum) < REACH_SOUND_MAX && m_ReachNum != CountReaches()) {
        SoundMgr::PlaySound(SE_SYS_BINGO_REACH, 0.0f);
    }
    Change(&BsMenuBingoCard::State_Out);
}

// 0x00287494 (name from the table)
void BsMenuBingoCard::State_In()
{
    if (m_BaseInAnim.IsDone() && m_ScreenInAnim.IsDone()) {
        m_BaseLayout.UnbindAnimation(&m_BaseInAnim, m_BaseLayout.FindGroup("G_inout_00"), false);
        m_ScreenLayout.UnbindAnimation(&m_ScreenInAnim, m_ScreenLayout.FindGroup("G_inout_00"), false);
        Change(&BsMenuBingoCard::State_WaitDecideNumber);
        return;
    }
    m_BaseInAnim.IncreaseFrame();
    m_BaseLayout.ssys::ma::lyt::Layout::Animate();
    m_ScreenInAnim.IncreaseFrame();
    m_ScreenLayout.ssys::ma::lyt::Layout::Animate();
    UpdateMassPositions();
}

// 0x00287570 (name from the table)
void BsMenuBingoCard::Trans_PushHole()
{
    for (s32 i = 0; i < MASS_NUM; i++) {
        m_Masses[i]->m_Control.m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_ReachNum = CountReaches();
}

// 0x002875B8 (name from the table)
void BsMenuBingoCard::Trans_In()
{
    m_BaseLayout.BindAnimation(&m_BaseInAnim, m_BaseLayout.FindGroup("G_inout_00"), false);
    m_BaseInAnim.SetFrame(0.0f);
    m_ScreenLayout.BindAnimation(&m_ScreenInAnim, m_ScreenLayout.FindGroup("G_inout_00"), false);
    m_ScreenInAnim.SetFrame(0.0f);
    // the panes of the fields by rows (the center has its own pane)
    const char* const panes[MASS_NUM] = {
        "N_pos_00", "N_pos_05", "N_pos_10", "N_pos_14", "N_pos_19", "N_pos_01", "N_pos_06",
        "N_pos_11", "N_pos_15", "N_pos_20", "N_pos_02", "N_pos_07", "N_posC_00", "N_pos_16",
        "N_pos_21", "N_pos_03", "N_pos_08", "N_pos_12", "N_pos_17", "N_pos_22", "N_pos_04",
        "N_pos_09", "N_pos_13", "N_pos_18", "N_pos_23",
    };
    SvPlayer* player = SvGetCurrentPlayer();
    for (s32 i = 0; i < MASS_NUM; i++) {
        m_pPositionPanes[i] = m_BaseLayout.FindPane(panes[i]);
        m_Masses[i]->SetNumber(player->specialMail.Func24CA98(i));
        m_Masses[i]->m_Index = i;
    }
    for (s32 i = 0; i < MASS_NUM; i++) {
        m_Masses[i]->m_Control.SetFlags(ButtonActionControl::DISABLED, true);
    }
    BsMenuMgr::s_IsBingoNumberPunched = false;
    SoundMgr::PlaySound(SE_SYS_BINGO_CARD_OPEN, 0.0f);
}

// 0x0028772C (name from the table)
void BsMenuBingoCard::State_Out()
{
    if (m_BaseOutAnim.IsDone() && m_ScreenOutAnim.IsDone()) {
        m_BaseLayout.UnbindAnimation(&m_BaseOutAnim, m_BaseLayout.FindGroup("G_inout_00"), false);
        m_ScreenLayout.UnbindAnimation(&m_ScreenOutAnim, m_ScreenLayout.FindGroup("G_inout_00"), false);
        StopSelf();
        return;
    }
    m_BaseOutAnim.IncreaseFrame();
    m_BaseLayout.ssys::ma::lyt::Layout::Animate();
    m_ScreenOutAnim.IncreaseFrame();
    m_ScreenLayout.ssys::ma::lyt::Layout::Animate();
    UpdateMassPositions();
}

// 0x00287804 (name from the table)
void BsMenuBingoCard::Trans_Out()
{
    m_BaseLayout.BindAnimation(&m_BaseOutAnim, m_BaseLayout.FindGroup("G_inout_00"), false);
    m_BaseOutAnim.SetFrame(0.0f);
    m_ScreenLayout.BindAnimation(&m_ScreenOutAnim, m_ScreenLayout.FindGroup("G_inout_00"), false);
    m_ScreenOutAnim.SetFrame(0.0f);
    for (s32 i = 0; i < MASS_NUM; i++) {
        m_Masses[i]->m_Control.SetFlags(ButtonActionControl::DISABLED, true);
    }
    SoundMgr::PlaySound(SE_SYS_BINGO_CARD_CLOSE, 0.0f);
}

// 0x002878E8 (name from the table)
void BsMenuBingoCard::State_PushHoleCenter()
{
    UpdateMasses();
    if (m_Masses[CENTER]->m_Number == 0) {
        Change(&BsMenuBingoCard::State_WaitDecideNumber);
    }
}

// 0x0028791C (name from the table)
void BsMenuBingoCard::Trans_PushHoleCenter()
{
    for (s32 i = 0; i < MASS_NUM; i++) {
        m_Masses[i]->m_Control.m_Flags &= ~ButtonActionControl::DISABLED;
    }
}

// 0x00287948 (name from the table)
void BsMenuBingoCard::State_WaitDecideNumber()
{
    if (!Func2FC0D0()[IS_NUMBER_DRAWN]) {
        return;
    }
    u32 index = Func2FC0D0()[DRAWN_INDEX];
    s_DrawnIndex = index;
    if (index == CENTER) {
        // the center first: all numbers are wrong
        for (s32 i = 0; i < MASS_NUM - 1; i++) {
            m_Normals[i].m_Node.m_IsOkAlt = true;
            m_Normals[i].m_Node.m_SeOk = SE_SYS_BINGO_CARD_NUM_INVALID;
            m_Normals[i].m_Node.m_OkSoundEnabled = true;
        }
        Change(&BsMenuBingoCard::State_PushHoleCenter);
        return;
    }
    // only the field of the drawn number is right (m_Normals skips the center)
    if (index > CENTER) {
        index--;
    }
    for (u32 i = 0; i < MASS_NUM - 1; i++) {
        m_Normals[i].m_Node.m_IsOkAlt = i != index;
        if (i == index) {
            m_Normals[i].m_Node.m_SeOk = SE_SYS_BINGO_CARD_NUM_OPEN;
        } else {
            m_Normals[i].m_Node.m_SeOk = SE_SYS_BINGO_CARD_NUM_INVALID;
        }
        m_Normals[i].m_Node.m_OkSoundEnabled = true;
    }
    Change(&BsMenuBingoCard::State_PushHole);
}

// 0x00287A2C (name from the table)
void BsMenuBingoCard::Trans_WaitDecideNumber()
{
    // empty (in the original too)
}

// 0x00287A30 (name after the RTTI)
oml::framework::Result BsMenuBingoCard::Draw()
{
    if (m_Kind == BsMenuMgr::MENU_BINGO_CARD_1) {
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_ScreenLayout, false);
        for (s32 i = 0; i < MASS_NUM; i++) {
            ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Masses[i]->m_Layout, false);
        }
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_BaseLayout, false);
    } else {
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_ScreenLayout, true);
        for (s32 i = 0; i < MASS_NUM; i++) {
            ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Masses[i]->m_Layout, true);
        }
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_BaseLayout, true);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00287AF4 (name after the RTTI)
oml::framework::Result BsMenuBingoCard::Initialize()
{
    if (!m_Reader.ReadArc("Layout/event/event.arc")) {
        return oml::framework::RESULT_RETRY;
    }
    font::Mgr* fonts = font::Mgr::s_pInstance;
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                   fonts->GetFont(font::GARDEN_MSG_16));
    m_BaseLayout.m_pArcReader = &m_Reader;
    m_BaseLayout.Build("event_bng_base.bclyt", NULL, CMD_CACHE_SIZE);
    m_BaseInAnim.Initialize("event_bng_base_in.bclan", &m_Reader);
    m_BaseOutAnim.Initialize("event_bng_base_out.bclan", &m_Reader);
    m_BaseLoopAnim.Initialize("event_bng_base_roop.bclan", &m_Reader);
    m_BaseLayout.m_Layer = LAYER;
    m_ScreenLayout.m_pArcReader = &m_Reader;
    m_ScreenLayout.Build("event_bng_scrn.bclyt", NULL, CMD_CACHE_SIZE);
    m_ScreenInAnim.Initialize("event_bng_scrn_in.bclan", &m_Reader);
    m_ScreenOutAnim.Initialize("event_bng_scrn_out.bclan", &m_Reader);
    m_ScreenLoopAnim.Initialize("event_bng_scrn_roop.bclan", &m_Reader);
    m_ScreenLayout.m_Layer = LAYER;
    for (s32 i = 0; i < MASS_NUM - 1; i++) {
        m_Normals[i].Setup(&m_Reader);
    }
    m_Center.Setup(&m_Reader);
    BingoMassNormal* normal = m_Normals;
    for (s32 i = 0; i < MASS_NUM; i++) {
        if (i == CENTER) {
            m_Masses[i] = &m_Center;
        } else {
            m_Masses[i] = normal++;
        }
    }
    if (m_Kind == BsMenuMgr::MENU_BINGO_CARD_1) {
        m_BaseLayout.m_Layer = UPPER_LAYER;
        m_ScreenLayout.m_Layer = UPPER_LAYER;
        m_BaseLayout.m_DrawInfo.m_LocationAdjustScale = nn::math::VEC2(UPPER_SCALE_X, 1.0f);
        m_BaseLayout.m_DrawInfo.m_Flag.isLocationAdjust = true;
        m_BaseLayout.ssys::ma::lyt::Layout::Animate();
        for (s32 i = 0; i < MASS_NUM; i++) {
            m_Masses[i]->m_Layout.m_Layer = UPPER_LAYER;
            m_Masses[i]->m_Layout.m_DrawInfo.m_LocationAdjustScale = nn::math::VEC2(UPPER_SCALE_X, 1.0f);
            m_Masses[i]->m_Layout.m_DrawInfo.m_Flag.isLocationAdjust = true;
            m_Masses[i]->m_Layout.ssys::ma::lyt::Layout::Animate();
        }
    }
    Start("BsMenuBingoCard", s_StateInfos, 7);
    s_pInstance = this;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00287F20 (name after the RTTI)
oml::framework::Result BsMenuBingoCard::Calc()
{
    Call();
    // the card of kind 104 goes out when the game asks for it
    if (state::Mode<BsMenuBingoCard>::GetState() != &BsMenuBingoCard::State_Out &&
        state::Mode<BsMenuBingoCard>::GetState() != &BsMenuBingoCard::State_In &&
        m_Kind == BsMenuMgr::MENU_BINGO_CARD_0 && BsMenuMgr::s_IsBingoCloseRequested) {
        Change(&BsMenuBingoCard::State_Out);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00288050 (name after the RTTI)
oml::framework::Result BsMenuBingoCard::Finalize()
{
    m_Reader.Clear();
    m_BaseLayout.UnbindAllAnimation();
    m_ScreenLayout.UnbindAllAnimation();
    for (s32 i = 0; i < MASS_NUM; i++) {
        m_Masses[i]->m_Layout.UnbindAllAnimation();
    }
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002880AC (name is ours)
bool BsMenuBingoCard::IsOpen()
{
    return s_pInstance != NULL;
}

// 0x002880C4 (name after the RTTI)
BsMenuBingoCard::BsMenuBingoCard() : m_ActiveMass(NO_MASS), m_Unknown0x8384(0), m_ReachNum(0)
{
}

// 0x00288208 (name after the RTTI)
// 0x002881F8 (deleting dtor)
// 0x007775F0 (thunk)
// 0x007775DC (deleting thunk)
BsMenuBingoCard::~BsMenuBingoCard()
{
    // (only the members are destroyed)
}
