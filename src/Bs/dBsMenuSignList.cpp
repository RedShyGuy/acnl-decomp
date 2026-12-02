#include "Bs/dBsMenuSignList.h"

#include "Bs/dBsMenuMgr.h"
#include "font/dMgr.h"
#include "nw/lyt/lyt_Pane.h"
#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "Other/dRegion.h"
#include "sead/seadFixedSafeString.h"
#include "script/dPhrase.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordFix.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvPlayer.h"

// (game code that is not decompiled yet; names after the addresses) the petition of a villager in the data of the player:
// it is running; its kind (the personality, 0..7); the number of the signatures; a signature (false: none)
bool Func309DC8(void* data); // 0x00309DC8
u32 Func75817C(const u8* petition); // 0x0075817C
s32 Func758020(const u8* petition); // 0x00758020
bool Func7581BC(const u8* petition, void* out, u16* npcId, s32 index); // 0x007581BC
// the number of the signatures of the petition for the live venue
s32 Func7178D0(const u8* petition); // 0x007178D0

namespace {
// the command cache size of the layout
const u32 CMD_CACHE_SIZE = 0x5000;
// the layer of the list
const u8 LAYER = 133;
// the petition of a villager in the data of the player (inside of what the save research calls the initiative)
const u32 PLAYER_PETITION = 0x8D08;
// its stage (3 and more: done), the town of the petition and the message index of the title
const u32 PETITION_STAGE = 9;
const u32 PETITION_TOWN = 12;
const u32 PETITION_TITLE = 180;
const u8 PETITION_STAGE_NUM = 3;
const u32 PETITION_KIND_NUM = 8;
// the personality whose title has the town of the petition in it, with the title message
const u32 PERSONALITY_TOWN_TITLE = 7;
// the petition for the live venue in the town data, with its signatures (npc ids)
const u32 TOWN_LIVE_VENUE_PETITION = 0x6AD02;
const u32 LIVE_VENUE_SIGNATURES = 4;

// (inline) the petition of a villager of the current player
DECOMP_ALWAYS_INLINE u8* GetPetition()
{
    return reinterpret_cast<u8*>(g_UnkAAFF18.pPlayer) + PLAYER_PETITION;
}
} // namespace

// 0x00951060
BsMenuSignList* BsMenuSignList::s_pInstance;

// 0x00882170
const char* const BsMenuSignList::s_PersonalityCodes[8] = {"BO", "HA", "KO", "ZK", "FU", "GE", "OT", "AN"};

// 0x00854624
const BsMenuSignList::Info BsMenuSignList::s_StateInfos[4] = {
    {"In", &BsMenuSignList::Trans_In, &BsMenuSignList::State_In},
    {"Neutral", &BsMenuSignList::Trans_Neutral, &BsMenuSignList::State_Neutral},
    {"Out", &BsMenuSignList::Trans_Out, &BsMenuSignList::State_Out},
    {"Idle", &BsMenuSignList::Trans_Idle, &BsMenuSignList::State_Idle},
};

// 0x0025FB28 (name is ours)
void BsMenuSignList::RequestClose()
{
    ChangeInline(&BsMenuSignList::State_Out);
}

// 0x0025FC40 (name from the table)
void BsMenuSignList::State_Idle()
{
    // empty (in the original too)
}

// 0x0025FC44 (name from the table)
void BsMenuSignList::Trans_Idle()
{
    // empty (in the original too)
}

// 0x0025FC48 (name is ours)
void BsMenuSignList::SetPensVisible(s32 num)
{
    for (s32 i = 0; i < NAME_NUM; i++) {
        if (i < num) {
            g_FormatBuffer.format("%s_%02d", "P_pen", i);
            SetFlagVisible(m_Layout.FindPane(g_FormatBuffer.getCString()), true);
        } else {
            g_FormatBuffer.format("%s_%02d", "P_pen", i);
            SetFlagVisible(m_Layout.FindPane(g_FormatBuffer.getCString()), false);
        }
    }
}

// 0x0025FCFC (name is ours)
void BsMenuSignList::SetVillagerTitle(u32 kind, u32 index)
{
    sead::FixedSafeString<32> file;
    file.format("STR_Q12_Signature_%s", s_PersonalityCodes[kind]);
    script::WordFix<75> word;
    script::UiMgr::s_pInstance->Begin(NULL);
    if (kind == PERSONALITY_TOWN_TITLE && index == 0) {
        SvTownId town;
        AssignTownId(&town, reinterpret_cast<const SvTownId*>(GetPetition() + PETITION_TOWN));
        script::WordFix<9> name;
        MakeTownName(&name, &town);
        script::UiMgr::s_pInstance->GetPhrase()->SetWord2BC(name, 0);
    }
    script::UiMgr::s_pInstance->ReadWord(&word, file.getCString(), index, 0);
    script::UiMgr::s_pInstance->End();
    m_Title.SetText(&word);
    m_Title.CommitText();
}

// 0x0025FF2C (name is ours)
void BsMenuSignList::SetupVillagerPetition()
{
    u8* petition = GetPetition();
    if (!Func309DC8(petition)) {
        return;
    }
    if (petition[PETITION_STAGE] >= PETITION_STAGE_NUM) {
        return;
    }
    const u32 kind = Func75817C(petition);
    if (kind >= PETITION_KIND_NUM) {
        return;
    }
    const s32 num = Func758020(petition);
    s32 row = 0;
    for (s32 i = 0; i < num; i++) {
        u8 signature[24];
        u16 npcId;
        if (!Func7581BC(petition, signature, &npcId, i)) {
            continue;
        }
        script::WordFix<9> name;
        Func56E35C(&name, &npcId);
        m_Names[row].SetText(&name);
        m_Names[row].CommitText();
        row++;
    }
    SetPensVisible(row);
    SetVillagerTitle(kind, petition[PETITION_TITLE]);
}

// 0x00260098 (name is ours)
void BsMenuSignList::SetupLiveVenuePetition()
{
    const u8* petition = reinterpret_cast<const u8*>(GetGardenData()) + TOWN_LIVE_VENUE_PETITION;
    const s32 num = Func7178D0(petition);
    for (s32 i = 0; i < num; i++) {
        u16 npcId = reinterpret_cast<const u16*>(petition + LIVE_VENUE_SIGNATURES)[i];
        script::WordFix<9> name;
        Func56E35C(&name, &npcId);
        m_Names[i].SetText(&name);
        m_Names[i].CommitText();
    }
    SetPensVisible(num);
    script::WordFix<75> word;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::WordFix<9> town;
    MakeTownName(&town, &g_UnkAAFF18.pPlayer->playerInfo.townData);
    script::UiMgr::s_pInstance->GetPhrase()->SetWord2BC(town, 0);
    script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_SIGN_LIVE_VENUE, 0);
    script::UiMgr::s_pInstance->End();
    m_Title.SetText(&word);
    m_Title.CommitText();
}

// 0x0026031C (name from the table)
void BsMenuSignList::State_Neutral()
{
    // empty (in the original too)
}

// 0x00260320 (name from the table)
void BsMenuSignList::Trans_Neutral()
{
    // empty (in the original too)
}

// 0x00260324 (name from the table)
void BsMenuSignList::State_In()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout_00"), false);
        ChangeInline(&BsMenuSignList::State_Neutral);
        return;
    }
    m_InAnim.IncreaseFrame();
    m_Layout.ssys::ma::lyt::Layout::Animate();
}

// 0x00260498 (name from the table)
void BsMenuSignList::Trans_In()
{
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout_00"), false);
    m_InAnim.ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
    SetPensVisible(0);
    if (m_Kind == BsMenuMgr::MENU_SIGN_LIST_VILLAGER) {
        SetupVillagerPetition();
    } else {
        SetupLiveVenuePetition();
    }
    SoundMgr::PlaySound(SE_SYS_SIGNATURE_OPEN, 0.0f);
}

// 0x00260534 (name from the table)
void BsMenuSignList::State_Out()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout_00"), false);
        StopSelf();
        ChangeInline(&BsMenuSignList::State_Idle);
        return;
    }
    m_OutAnim.IncreaseFrame();
    m_Layout.ssys::ma::lyt::Layout::Animate();
}

// 0x002606B8 (name from the table)
void BsMenuSignList::Trans_Out()
{
    m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout_00"), false);
    m_OutAnim.ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
    SoundMgr::PlaySound(SE_SYS_SIGNATURE_CLOSE, 0.0f);
}

// 0x00260728 (name after the RTTI)
oml::framework::Result BsMenuSignList::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, false);
    return oml::framework::RESULT_SUCCESS;
}

// 0x00260748 (name after the RTTI)
oml::framework::Result BsMenuSignList::Initialize()
{
    if (!m_Reader.ReadArc("Layout/event/event.arc")) {
        return oml::framework::RESULT_RETRY;
    }
    font::Mgr* fonts = font::Mgr::s_pInstance;
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                   fonts->GetFont(font::GARDEN_MSG_16));
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_RUBY)->getCString(),
                                                   fonts->GetFont(font::GARDEN_RUBY));
    m_Layout.m_pArcReader = &m_Reader;
    m_Layout.Build("event_sign.bclyt", NULL, CMD_CACHE_SIZE);
    m_Layout.m_Layer = LAYER;
    m_InAnim.Initialize("event_list_in.bclan", &m_Reader);
    m_OutAnim.Initialize("event_list_out.bclan", &m_Reader);
    for (s32 i = 0; i < NAME_NUM; i++) {
        g_FormatBuffer.format("%s_%02d", "T_sgn", i);
        m_Names[i].SetTextBoxes(m_Layout.FindTextBox(g_FormatBuffer.getCString()), NULL);
    }
    nw::lyt::TextBox* ruby = NULL;
    nw::lyt::TextBox* title = m_Layout.FindTextBox("T_title_00");
    if (GetRegionIndex() == REGION_INDEX_JAPAN) {
        ruby = m_Layout.FindTextBox("RT_title_00");
    }
    m_Title.SetTextBoxes(title, ruby, NULL, NULL);
    Start("BsMenuSignList", s_StateInfos, 4);
    s_pInstance = this;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002609F4 (name after the RTTI)
oml::framework::Result BsMenuSignList::Calc()
{
    Call();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00260A84 (name after the RTTI)
oml::framework::Result BsMenuSignList::Finalize()
{
    m_Reader.Clear();
    m_Layout.UnbindAllAnimation();
    m_Title.Clear();
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00260AC0 (name is ours)
bool BsMenuSignList::IsOpen()
{
    return s_pInstance != NULL;
}

// 0x00260AD8 (name after the RTTI)
BsMenuSignList::BsMenuSignList() : m_Title(75, 7)
{
}

// 0x00260BEC (name after the RTTI)
// 0x00260B78 (deleting dtor)
// 0x00777428 (thunk)
// 0x007773B4 (deleting thunk)
BsMenuSignList::~BsMenuSignList()
{
    // (only the members are destroyed)
}
