#include "Bs/dBsMenuBbsEditer.h"
#include "Player/dPlayerApi.h"

#include "Bs/dBsMenuBbsMgr.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsSkb.h"
#include "font/dMgr.h"
#include "lyt/dTextAreaBoard.h"
#include "Other/dProcMgr.h"
#include "script/dRenderGarden.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DUiLabel.h"
#include "script/dWordCPtr.h"
#include "script/dWordFix.h"
#include "script/dWordPtrSv.h"
#include "Sound/dSoundLabel.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"
#include "sys/dSwkbd.h"
#include "time/time_Api.h"

#include <new>

extern const ProcName PROC_BS_SKB;
// (name is ours) two values of the keyboard that BsMenuMgr keeps
extern u32 g_Unknown98D508[3];

namespace {
// the layer of the layouts
const u8 LAYOUT_LAYER = 156;
// the command cache of the layout
const u32 CMD_CACHE_SIZE = 0x4000;
// the accept mode and the longest text of the keyboard of the board
const s32 ACCEPT_MODE = 2;
const u16 MESSAGE_LENGTH_MAX = 192;
const u32 MESSAGE_WORD_SIZE = 201;
// the mayor permit points of a message
const u32 PERMIT_POINTS = 3;

// (inline) the messages of the bulletin board
DECOMP_ALWAYS_INLINE SvBulletinBoard* GetBoard()
{
    return &GetGardenData()->townData.bulletinBoard;
}
} // namespace

// 0x009506D4
BsMenuBbsEditer* BsMenuBbsEditer::s_pInstance;
// 0x009506D8
const char* BsMenuBbsEditer::s_TextBoxNames[TEXT_BOX_NUM] = {
    "T_Hnbn_00", "T_Hnbn_01", "T_Hnbn_02", "T_Hnbn_03",   "T_Hnbn_04",
    "T_Hnbn_05", "T_Footer_00", "T_date_00", "T_page_L_00", "T_page_R_00",
};
// 0x00848658
const u32 BsMenuBbsEditer::s_TextLengths[TEXT_BOX_NUM] = {53, 53, 53, 53, 53, 53, 74, 11, 3, 3};

// 0x00848680
const BsMenuBbsEditer::Info BsMenuBbsEditer::s_StateInfos[3] = {
    {"作成中", &BsMenuBbsEditer::Trans_Edit, &BsMenuBbsEditer::State_Edit},
    {"キーボード Out", &BsMenuBbsEditer::Trans_KeyboardOut, &BsMenuBbsEditer::State_KeyboardOut},
    {"終了", &BsMenuBbsEditer::Trans_End, &BsMenuBbsEditer::State_End},
};

// 0x007EF6C0
template oml::framework::Process* oml::framework::Process::Create<BsMenuBbsEditer>();

// 0x00285C04 作成中
void BsMenuBbsEditer::State_Edit()
{
    if (m_pSkb == NULL) {
        m_pSkb = static_cast<BsSkb*>(ProcMgr::Create(PROC_BS_SKB, this, 0, PROC_TYPE_BASE));
        if (m_pSkb != NULL) {
            m_pSkb->m_IsResultUsed = true;
        }
        return;
    }
    if (BsSkb::s_pInstance != NULL && m_TextCheck != BsSkb::TEXT_CHECK_NONE) {
        ChangeInline(&BsMenuBbsEditer::State_KeyboardOut);
    }
}

// 0x00285D8C 作成中
void BsMenuBbsEditer::Trans_Edit()
{
    SetupMessage();
    sys::KeyboardParam& param = sys::g_KeyboardParam;
    param._unknown0x004 = 1;
    param._unknown0x115[5] = 0;
    param._unknown0x115[7] = 1;
    param.acceptMode = ACCEPT_MODE;
    param.flags = 0;
    param.maxLength = MESSAGE_LENGTH_MAX;
    param.isNewlineAllowed = true;
    param.isFullWidthMask = false;
    sys::g_KeyboardKind = sys::KEYBOARD_KIND_BOARD;
    g_Unknown98D508[0] = SYS_2D_UI_BUTTON_QUIT;
    g_Unknown98D508[1] = SYS_2D_UI_BUTTON_CHECK;
    sys::g_pTextBuffer = const_cast<wchar_t*>(BsMenuBbsMgr::s_pInstance->m_Text.getCString());
    sys::g_IsBufferOwned = false;
    sys::g_pInitialText = const_cast<wchar_t*>(BsMenuBbsMgr::s_pInstance->m_Text.getCString());
    m_pSkb = static_cast<BsSkb*>(ProcMgr::Create(PROC_BS_SKB, this, 0, PROC_TYPE_BASE));
    if (m_pSkb != NULL) {
        m_pSkb->m_IsResultUsed = true;
    }
    m_TextCheck = BsSkb::TEXT_CHECK_NONE;
}

// 0x00285E90 終了
void BsMenuBbsEditer::State_End()
{
    // empty (in the original too)
}

// 0x00285E94 終了
void BsMenuBbsEditer::Trans_End()
{
    m_IsDone = true;
}

// 0x00285EA8 (name is ours)
void BsMenuBbsEditer::SetupMessage()
{
    m_Message.Func118750(time::GetCurrentDate());
    script::WordPtrSv text = m_Message.GetMessage();
    const script::WordCPtr src(reinterpret_cast<const char16*>(BsMenuBbsMgr::s_pInstance->m_Text.getCString()),
                               MESSAGE_WORD_SIZE);
    static_cast<script::IWord&>(text).Copy(src);
    m_Message.Func118774();
    // the author
    script::WordFix<9> name;
    const SvPlayer* player = SvGetCurrentPlayer();
    MakePlayerName(&name, player->playerInfo.playerData.playerName, player->playerInfo.playerData.gender & 1);
    script::WordFix<9> nameCopy;
    static_cast<script::IWord&>(nameCopy).Copy(name);
    m_Message.Func118714(&nameCopy);
    if (!PlayerIsOwnSaveValid()) {
        script::WordFix<9> town;
        MakeTownName(&town, &SvGetCurrentPlayer()->playerInfo.townData);
        script::WordFix<9> townCopy;
        static_cast<script::IWord&>(townCopy).Copy(town);
        m_Message.Func1186E4(&townCopy);
    }
}

// 0x00286040 キーボード Out
void BsMenuBbsEditer::State_KeyboardOut()
{
    if (BsSkb::s_pInstance != NULL) {
        return;
    }
    m_pSkb = NULL;
    if (m_TextCheck != BsSkb::TEXT_CHECK_OK) {
        BsMenuBbsMgr::s_pInstance->ClearText();
        ChangeInline(&BsMenuBbsEditer::State_End);
        return;
    }
    // the message is posted
    GetBoard()->Func302120(&m_Message);
    const s32 index = lyt::Func118B88(GetBoard()->bBoardMessages) - 1;
    if (PlayerIsOwnSaveValid()) {
        const PlayerSaveNumber saveNo = SvGetPlayerSaveNo(static_cast<netgame::PlayerNo>(4));
        GetBoard()->GetMessage(index)->Func118788(saveNo);
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL && !player->playerFlags.receivedBulletinBoardPermitPoints && AddPermitPoints(player, PERMIT_POINTS, false)) {
            player->playerFlags.receivedBulletinBoardPermitPoints = true;
        }
    }
    BsMenuBbsMgr::s_pInstance->SendPacket(true, index);
    ChangeInline(&BsMenuBbsEditer::State_End);
}

// 0x0028637C slot 0x30
oml::framework::Result BsMenuBbsEditer::Draw()
{
    if (m_IsShown == true) {
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
        m_Buttons.Draw();
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002863B4 slot 0x0C
oml::framework::Result BsMenuBbsEditer::Initialize()
{
    if (!m_Reader.ReadArc("Layout/Board/board.arc")) {
        return oml::framework::RESULT_RETRY;
    }
    if (!m_Buttons.ReadArchive()) {
        return oml::framework::RESULT_RETRY;
    }
    m_Layout.m_pArcReader = &m_Reader;
    font::Mgr* fonts = font::Mgr::s_pInstance;
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                    fonts->GetFont(font::GARDEN_MSG_16));
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_RUBY)->getCString(),
                                                    fonts->GetFont(font::GARDEN_RUBY));
    m_Layout.Build("board_paper.bclyt", NULL, CMD_CACHE_SIZE);
    m_Layout.m_DrawInfo.m_LocationAdjustScale = nn::math::VEC2(1.25f, 1.0f);
    m_Layout.m_DrawInfo.m_Flag.isLocationAdjust = true;
    for (s32 i = 0; i < TEXT_BOX_NUM; i++) {
        m_pTexts[i] = new (std::nothrow) script::RenderGarden(s_TextLengths[i]);
        m_pTextBoxes[i] = m_Layout.FindTextBox(s_TextBoxNames[i]);
        m_pTexts[i]->SetTextBoxes(m_pTextBoxes[i], NULL);
        m_pTexts[i]->m_Main.m_IsEndAtLineFeed = true;
    }
    m_Layout.m_Layer = LAYOUT_LAYER;
    m_Buttons.Setup();
    Control2Button* buttons = &m_Buttons.m_Control;
    buttons->m_pLayout = &m_Layout;
    buttons->SetText(SYS_2D_UI_BUTTON_REWRITE, SYS_2D_UI_BUTTON_DONE, "SYS_2D_UI");
    buttons->SetDecide(false, true);
    buttons->SetButtonOkSound(SE_SYS_DECIDE_L, 1);
    m_Buttons.m_Layout.m_Layer = LAYOUT_LAYER;
    Start("BsMenuBbsEditer", s_StateInfos, 3);
    s_pInstance = this;
    return oml::framework::RESULT_SUCCESS;
}

// 0x0028665C slot 0x24
oml::framework::Result BsMenuBbsEditer::Calc()
{
    m_Buttons.Update();
    Call();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002866F8 slot 0x18
oml::framework::Result BsMenuBbsEditer::Finalize()
{
    for (s32 i = 0; i < TEXT_BOX_NUM; i++) {
        m_pTexts[i]->Clear();
        delete m_pTexts[i];
        m_pTexts[i] = NULL;
    }
    m_Buttons.Finalize();
    m_Layout.UnbindAllAnimation();
    m_Reader.Clear();
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00286824 slot 0x00
// 0x0028677C (deleting dtor)
// 0x0077753C (thunk)
// 0x00777498 (deleting thunk)
BsMenuBbsEditer::~BsMenuBbsEditer()
{
    // (only the members are destroyed)
}

// 0x0057E018 キーボード Out
void BsMenuBbsEditer::Trans_KeyboardOut()
{
    if (m_TextCheck != BsSkb::TEXT_CHECK_OK) {
        static_cast<MenuBase*>(m_pSkb)->OnClose();
    } else {
        m_pSkb->Close();
    }
}
