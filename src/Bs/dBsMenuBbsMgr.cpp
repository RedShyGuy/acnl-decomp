#include "Bs/dBsMenuBbsMgr.h"

#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuBbsEditer.h"
#include "Bs/dBsMenuMgr.h"
#include "lyt/dTextAreaBoard.h"
#include "netgame/dNetGameMgr.h"
#include "netgame/dPacketId.h"
#include "netgame/netgame_Api.h"
#include "Other/dProcMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvTown.h"

extern const ProcName PROC_BS_MENU_BBS_EDITER;
extern const ProcName PROC_BS_MENU_BULLETIN_BOARD;

namespace {
// the size of a message of the bulletin board
const size_t MESSAGE_SIZE = 428;

// (inline) the messages of the bulletin board
DECOMP_ALWAYS_INLINE SvTownDataUnk1AE94* GetBoard()
{
    return &GetGardenData()->townData.unk_0x1AE94;
}
} // namespace

// 0x00950700
BsMenuBbsMgr* BsMenuBbsMgr::s_pInstance;

// 0x008486D8
const BsMenuBbsMgr::Info BsMenuBbsMgr::s_StateInfos[2] = {
    {"掲示板の表示", &BsMenuBbsMgr::Trans_Board, &BsMenuBbsMgr::State_Board},
    {"掲示板の作成", &BsMenuBbsMgr::Trans_Edit, &BsMenuBbsMgr::State_Edit},
};

// 0x007ED598
template oml::framework::Process* oml::framework::Process::Create<BsMenuBbsMgr>();

// 0x001FAD00 (name is ours)
void BsMenuBbsMgr::SendPacket(bool isMessage, u32 index)
{
    if (!netgame::IsMultiPlayer()) {
        return;
    }
    if (isMessage) {
        const SvBulletinBoardMessage* message = GetBoard()->GetMessage(index);
        const netgame::PlayerNo target =
            netgame::NetGameMgr::s_pInstance->GetMyPlayerNo() == 0 ? netgame::PLAYER_NO_TARGET_ALL : netgame::PLAYER_NO_0;
        netgame::EnqueuePacket(netgame::PACKET_BOARD_MESSAGE, target, message, MESSAGE_SIZE);
    } else {
        // (the size of a message for the guests, as in the original)
        const bool isHost = netgame::NetGameMgr::s_pInstance->GetMyPlayerNo() == 0;
        netgame::EnqueuePacket(netgame::PACKET_BOARD_REMOVE,
                               isHost ? netgame::PLAYER_NO_TARGET_ALL : netgame::PLAYER_NO_0, &index,
                               isHost ? sizeof(index) : MESSAGE_SIZE);
    }
}

// 0x001FAD90 掲示板の表示
void BsMenuBbsMgr::State_Board()
{
    if (!BsMenuMgr::s_IsBoardClosed) {
        return;
    }
    m_pBoard = NULL;
    if (!BsMenuMgr::s_IsBoardWriteChosen) {
        StopSelf();
        return;
    }
    // a new message is written
    m_Text.clear();
    m_pEditer = static_cast<BsMenuBbsEditer*>(ProcMgr::Create(PROC_BS_MENU_BBS_EDITER, this, 0, PROC_TYPE_BASE));
    BsMenuMgr::s_Result = BsMenuMgr::RESULT_NONE;
    if (m_pEditer != NULL) {
        ChangeInline(&BsMenuBbsMgr::State_Edit);
    }
}

// 0x001FAF34 掲示板の作成
void BsMenuBbsMgr::State_Edit()
{
    const s8 state = m_State;
    if (state == 0) {
        if (!m_pEditer->m_IsDone) {
            return;
        }
        m_pEditer->StopSelf();
        m_pEditer = NULL;
        m_State = 1;
    } else if (state != 1) {
        return;
    }
    if (m_pBoard != NULL) {
        return;
    }
    // the board opens again with the newest message
    m_pBoard = ProcMgr::Create(PROC_BS_MENU_BULLETIN_BOARD, this, 0, PROC_TYPE_BASE);
    if (m_pBoard == NULL) {
        return;
    }
    BsMenuMgr::s_IsBoardClosed = 0;
    const s32 last = lyt::Func118B88(GetBoard()->bBoardMessages) - 1;
    if (last >= 0) {
        BsMenuMgr::s_pInstance->m_BoardMessage = reinterpret_cast<u32>(GetBoard()->GetMessage(last));
    } else {
        BsMenuMgr::OpenBbsMgr(0);
    }
    m_State = 0;
    ChangeInline(&BsMenuBbsMgr::State_Board);
}

// 0x001FB11C 掲示板の表示
void BsMenuBbsMgr::Trans_Board()
{
    BsMenuMgr::s_IsBoardWriteChosen = 0;
}

// 0x001FB130 掲示板の作成
void BsMenuBbsMgr::Trans_Edit()
{
    m_State = 0;
}

// 0x001FB13C slot 0x30
oml::framework::Result BsMenuBbsMgr::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x001FB144 slot 0x0C
oml::framework::Result BsMenuBbsMgr::Initialize()
{
    s_pInstance = this;
    if (m_pBoard == NULL) {
        m_pBoard = ProcMgr::Create(PROC_BS_MENU_BULLETIN_BOARD, this, 0, PROC_TYPE_BASE);
    }
    BsMenuMgr::Get()->m_pBsHandCursor->Disable();
    Start("BsMenuBbsMgr", s_StateInfos, 2);
    return oml::framework::RESULT_SUCCESS;
}

// 0x001FB228 slot 0x24
oml::framework::Result BsMenuBbsMgr::Calc()
{
    Call();
    return oml::framework::RESULT_SUCCESS;
}

// 0x001FB2B8 slot 0x18
oml::framework::Result BsMenuBbsMgr::Finalize()
{
    if (m_pBoard != NULL) {
        m_pBoard->StopSelf();
    }
    if (m_pEditer != NULL) {
        m_pEditer->StopSelf();
    }
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x001FB2F0 (name is ours)
void BsMenuBbsMgr::ClearText()
{
    m_Text.clear();
}

// 0x001FB32C slot 0x00
// 0x001FB308 (deleting dtor)
// 0x00777118 (thunk)
// 0x007770F4 (deleting thunk)
BsMenuBbsMgr::~BsMenuBbsMgr()
{
    // (only the members are destroyed)
}
