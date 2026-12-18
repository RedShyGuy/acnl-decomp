#include "Bs/dBsMenuLetterMgr.h"

#include "Bs/dBsMenuBg.h"
#include "Bs/dBsMenuLetterEditer.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "Bs/dBsSkb.h"
#include "fgobj/fgobj_Extern.h"
#include "Other/dAddressSelectWindow.h"
#include "Other/dProcMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvPlayer.h"

extern const ProcName PROC_BS_MENU_LETTER;
extern const ProcName PROC_BS_MENU_LETTER_EDITER;

namespace {
// the entries of the address window: 0 the future, 1..4 the players, 5.. the villagers
const s32 ADDRESS_PLAYER_FIRST = 1;
const s32 ADDRESS_NPC_FIRST = 5;
} // namespace

// 0x00950BD0
BsMenuLetterMgr* BsMenuLetterMgr::s_pInstance;

// 0x0084BC60
const BsMenuLetterMgr::Info BsMenuLetterMgr::s_StateInfos[6] = {
    {"待ち", &BsMenuLetterMgr::Trans_Wait, &BsMenuLetterMgr::State_Wait},
    {"手紙作成の初期化", &BsMenuLetterMgr::Trans_InitEdit, &BsMenuLetterMgr::State_InitEdit},
    {"手紙作成", &BsMenuLetterMgr::Trans_Edit, &BsMenuLetterMgr::State_Edit},
    {"手紙の初期化", &BsMenuLetterMgr::Trans_InitLetter, &BsMenuLetterMgr::State_InitLetter},
    {"手紙", &BsMenuLetterMgr::Trans_Letter, &BsMenuLetterMgr::State_Letter},
    {"終了", &BsMenuLetterMgr::Trans_End, &BsMenuLetterMgr::State_End},
};

// 0x00288304 終了
void BsMenuLetterMgr::State_End()
{
    // empty (in the original too)
}

// 0x00288308 終了
void BsMenuLetterMgr::Trans_End()
{
    // empty (in the original too)
}

// 0x0028830C 待ち
void BsMenuLetterMgr::State_Wait()
{
    // empty (in the original too)
}

// 0x00288310 待ち
void BsMenuLetterMgr::Trans_Wait()
{
    // empty (in the original too)
}

// 0x00288314 手紙
void BsMenuLetterMgr::State_Letter()
{
    if (m_IsLetterClosed == true) {
        BsMenuTab::s_Flags &= ~(BsMenuTab::MENU_IN_DONE | BsMenuTab::DO_NOT_UPDATE_BUTTONS);
        StopSelf();
        Change(&BsMenuLetterMgr::State_End);
    }
}

// 0x0028835C 手紙
void BsMenuLetterMgr::Trans_Letter()
{
    // empty (in the original too)
}

// 0x00288360 手紙作成
void BsMenuLetterMgr::State_Edit()
{
    const s8 state = m_IsEditDone;
    if (state == 0) {
        // the editor ends itself
        if (!m_pEditer->m_IsDone) {
            return;
        }
        m_pEditer->StopSelf();
        m_pEditer = NULL;
        m_IsEditDone = true;
    } else if (state != 1) {
        return;
    }
    BsMenuTab::s_Flags &= ~BsMenuTab::MENU_IN_DONE;
    BsMenuMgr::s_Unknown950D27 = BsMenuMgr::s_Unknown950D28;
    BsMenuMgr::s_Unknown950D28 = 0;
    BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_ITEM);
    StopSelf();
    Change(&BsMenuLetterMgr::State_End);
}

// 0x00288410 手紙の初期化
void BsMenuLetterMgr::State_InitLetter()
{
    m_pLetter = ProcMgr::Create(PROC_BS_MENU_LETTER, this, 0, PROC_TYPE_BASE);
    if (m_pLetter != NULL) {
        Change(&BsMenuLetterMgr::State_Letter);
    }
}

// 0x00288458 手紙作成
void BsMenuLetterMgr::Trans_Edit()
{
    m_IsEditDone = false;
    m_IsEditing = true;
    m_IsLetterClosed = false;
}

// 0x00288470 手紙の初期化
void BsMenuLetterMgr::Trans_InitLetter()
{
    m_IsLetterClosed = false;
}

// 0x0028847C 手紙作成の初期化
void BsMenuLetterMgr::State_InitEdit()
{
    m_pEditer = static_cast<BsMenuLetterEditer*>(ProcMgr::Create(PROC_BS_MENU_LETTER_EDITER, this, 0, PROC_TYPE_BASE));
    if (m_pEditer != NULL) {
        BsMenuBg::s_pInstance->ChangeBg(BsMenuTab::TAB_BACK);
        Change(&BsMenuLetterMgr::State_Edit);
    }
}

// 0x002884D8 手紙作成の初期化
void BsMenuLetterMgr::Trans_InitEdit()
{
    if (BsMenuMgr::s_IsPocketSlotSet) {
        // a new letter on the paper of the pocket slot to the receiver of the address window
        m_Mail.Clear();
        m_Mail.InitPlayerLetter(BsMenuMgr::GetPocketSlotItem());
        const s32 entry = AddressSelectWindow::s_SelectedEntry;
        if (entry >= ADDRESS_NPC_FIRST) {
            m_Mail.SetReceiverNpc(entry - ADDRESS_NPC_FIRST);
        } else if (entry >= ADDRESS_PLAYER_FIRST) {
            m_Mail.SetReceiverPlayer(entry - ADDRESS_PLAYER_FIRST, false);
        } else {
            m_Mail.SetReceiverFuture();
        }
    } else {
        m_Mail = *BsMenuMgr::s_pInstance->m_pMail;
    }
    BsMenuMgr::s_pInstance->m_pMail = &m_Mail;
}

// 0x0028862C slot 0x30
oml::framework::Result BsMenuLetterMgr::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x00288634 slot 0x0C
oml::framework::Result BsMenuLetterMgr::Initialize()
{
    s_pInstance = this;
    Start("BsMenuLetterMgr", s_StateInfos, 6);
    m_pLetter = NULL;
    m_pEditer = NULL;
    m_Unknown0x398 = false;
    m_IsEditDone = false;
    m_IsLetterClosed = false;
    m_IsEditing = false;
    m_TextCheck = BsSkb::TEXT_CHECK_NONE;
    if (BsMenuMgr::s_Unknown950D1C) {
        Change(&BsMenuLetterMgr::State_InitLetter);
    } else {
        Change(&BsMenuLetterMgr::State_InitEdit);
    }
    BsMenuTab::s_Flags &= ~BsMenuTab::MENU_IN_DONE;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00288738 slot 0x24
oml::framework::Result BsMenuLetterMgr::Calc()
{
    Call();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002887C8 (name is ours)
void BsMenuLetterMgr::StoreLetter()
{
    SvPlayer* player = SvGetCurrentPlayer();
    SvMail* letters = player->letters;
    if (BsMenuMgr::s_IsPocketSlotSet) {
        SetMailboxLetter(letters, Func71E954(letters), &m_Mail);
        BsMenuMgr::UsePocketSlotPaper();
    } else {
        SetMailboxLetter(letters, BsMenuMgr::GetPocketSlot(), &m_Mail);
    }
    player->letterTexts.SetFromLetter(&m_Mail);
}

// 0x00288838 slot 0x18
oml::framework::Result BsMenuLetterMgr::Finalize()
{
    if (m_pLetter != NULL) {
        m_pLetter->StopSelf();
    }
    if (m_pEditer != NULL) {
        m_pEditer->StopSelf();
    }
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00288870 (name is ours)
void BsMenuLetterMgr::ClearText()
{
    m_Text.clear();
}

// 0x00288888
bool BsMenuLetterMgr::IsOpen()
{
    return s_pInstance != NULL;
}

// 0x002888D4 slot 0x00
// 0x002888A0 (deleting dtor)
// 0x00777634 (thunk)
// 0x00777600 (deleting thunk)
BsMenuLetterMgr::~BsMenuLetterMgr()
{
    // (only the members are destroyed)
}

// 0x007EF7E4
template oml::framework::Process* oml::framework::Process::Create<BsMenuLetterMgr>();
