#include "netgame/dStateFunctions.h"

#include <string.h>

#include "Bs/dBsBalloonChat.h"
#include "Bs/dBsCockroachMgr.h"
#include "Bs/dBsFishFieldMgr.h"
#include "Bs/dBsInsectFieldMgr.h"
#include "Bs/dBsTimeBelWindow.h"
#include "netgame/dGameGlobals.h"
#include "nn/nstd/nstd_String.h"
#include "Npc/dNpcNetPacketMgr.h"
#include "Player/dPlayerState.h"
#include "script/dWordPtrSv.h"
#include "time/time_Extern.h"

// The init and update functions of the netgame states (PacketQueue::s_StateInitFunctions / s_StateUpdateFunctions; one
// function per state, netgame::StateId). An init function gets the state, an update function the state and the new
// value (NULL: leave or clear). All names are ours.

namespace {

// (inline) the value is copied (a NULL value leaves the state)
template <typename T>
inline void CopyState(void* state, const void* value)
{
    if (value != NULL) {
        *static_cast<T*>(state) = *static_cast<const T*>(value);
    }
}

// (inline) the data of the action are cleared
inline void InitPlayerActionState(void* state)
{
    if (state != NULL) {
        std::memset(state, 0, sizeof(PlayerState::ActionData));
    }
}

} // namespace

namespace netgame {

// 0x00186A78 (name is ours)
// the state of a player: no stage yet
void InitPlayerState(void* state)
{
    if (state != NULL) {
        // (the bit flags constructed, the rest zero)
        PlayerNetState value = PlayerNetState();
        value.stage = PlayerNetState::STAGE_NOT_SET;
        *static_cast<PlayerNetState*>(state) = value;
    }
}

// 0x0018201C (name is ours)
// the record of NpcNetPacketMgr (without owner), else a cleared one
void InitNpcRecordStateFromMgr(void* state, u32 index)
{
    NpcNetPacketMgr::Record* record = static_cast<NpcNetPacketMgr::Record*>(state);
    NpcNetPacketMgr* mgr = NpcNetPacketMgr::s_pInstance;
    if (mgr != NULL) {
        NpcNetPacketMgr::Record& current = mgr->m_Records[index < NpcNetPacketMgr::RECORD_NUM ? index : 0];
        current.Reset();
        *record = current;
    } else {
        NpcNetPacketMgr::Record value;
        value.Clear();
        *record = value;
    }
}

// 0x00178690 (name is ours)
// no insect (the owner stays 0)
void InitInsectState(void* state)
{
    BsInsectFieldMgr::NetInsectState value;
    value.id = item::INSECT_ID_INVALID;
    *static_cast<BsInsectFieldMgr::NetInsectState*>(state) = value;
}

// 0x00174810 (name is ours)
// no fish, owned by the stage
void InitFishState(void* state)
{
    BsFishFieldMgr::NetFishState value;
    value.Reset();
    *static_cast<BsFishFieldMgr::NetFishState*>(state) = value;
}

// 0x0012EC60 (name is ours)
void UpdateTimeBelWindowState(void* state, const void* value)
{
    // (falls into nnnstdMemCpy)
    nnnstdMemCpy(state, value, sizeof(BsTimeBelWindow::Packet));
}

// 0x0017480C (name is ours)
void InitFishState0(void* state)
{
    // (falls into InitFishState)
    InitFishState(state);
}

// 0x0017868C (name is ours)
void InitInsectState0(void* state)
{
    // (falls into InitInsectState)
    InitInsectState(state);
}

// 0x0017C748 (name is ours)
void InitCockroachState0(void* state)
{
    // (falls into InitCockroachState)
    InitCockroachState(state);
}

// The stored balloon of a player: it ends s_ChatFrames frames from now; the players without their bit in
// g_PlayerFlags get a bit; the text is copied (NULL: none). A NULL value clears the time. (The four functions have the
// same body in the original; a shared helper would be too large for ARMCC to inline.)
// 0x00180D0C (name is ours)
void UpdateChatState0(void* state, const void* value)
{
    BsBalloonChat::StoredChatState* stored = static_cast<BsBalloonChat::StoredChatState*>(state);
    const BsBalloonChat::ChatState* chat = static_cast<const BsBalloonChat::ChatState*>(value);
    if (chat == NULL) {
        time::SvTimeClear(&stored->time);
        return;
    }
    time::SvTimeSetNow(&stored->time);
    time::SvTimeAdd(&stored->time, 0, 0, 0, BsBalloonChat::s_ChatFrames / 30);
    stored->value = chat->value;
    stored->kind = chat->kind;
    stored->playerFlags = 0;
    for (u32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        if ((netgame::g_PlayerFlags & (1 << i)) == 0) {
            stored->playerFlags |= 1 << i;
        }
    }
    script::WordPtrSv text(stored->text, sizeof(stored->text) / sizeof(stored->text[0]));
    if (chat->text != NULL) {
        static_cast<script::IWord&>(text).Copy(*chat->text);
    } else {
        static_cast<script::IWord&>(text).Clear();
    }
}

// 0x00180DFC (name is ours)
void UpdateChatState1(void* state, const void* value)
{
    BsBalloonChat::StoredChatState* stored = static_cast<BsBalloonChat::StoredChatState*>(state);
    const BsBalloonChat::ChatState* chat = static_cast<const BsBalloonChat::ChatState*>(value);
    if (chat == NULL) {
        time::SvTimeClear(&stored->time);
        return;
    }
    time::SvTimeSetNow(&stored->time);
    time::SvTimeAdd(&stored->time, 0, 0, 0, BsBalloonChat::s_ChatFrames / 30);
    stored->value = chat->value;
    stored->kind = chat->kind;
    stored->playerFlags = 0;
    for (u32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        if ((netgame::g_PlayerFlags & (1 << i)) == 0) {
            stored->playerFlags |= 1 << i;
        }
    }
    script::WordPtrSv text(stored->text, sizeof(stored->text) / sizeof(stored->text[0]));
    if (chat->text != NULL) {
        static_cast<script::IWord&>(text).Copy(*chat->text);
    } else {
        static_cast<script::IWord&>(text).Clear();
    }
}

// 0x00180EEC (name is ours)
void UpdateChatState2(void* state, const void* value)
{
    BsBalloonChat::StoredChatState* stored = static_cast<BsBalloonChat::StoredChatState*>(state);
    const BsBalloonChat::ChatState* chat = static_cast<const BsBalloonChat::ChatState*>(value);
    if (chat == NULL) {
        time::SvTimeClear(&stored->time);
        return;
    }
    time::SvTimeSetNow(&stored->time);
    time::SvTimeAdd(&stored->time, 0, 0, 0, BsBalloonChat::s_ChatFrames / 30);
    stored->value = chat->value;
    stored->kind = chat->kind;
    stored->playerFlags = 0;
    for (u32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        if ((netgame::g_PlayerFlags & (1 << i)) == 0) {
            stored->playerFlags |= 1 << i;
        }
    }
    script::WordPtrSv text(stored->text, sizeof(stored->text) / sizeof(stored->text[0]));
    if (chat->text != NULL) {
        static_cast<script::IWord&>(text).Copy(*chat->text);
    } else {
        static_cast<script::IWord&>(text).Clear();
    }
}

// 0x00180FDC (name is ours)
void UpdateChatState3(void* state, const void* value)
{
    BsBalloonChat::StoredChatState* stored = static_cast<BsBalloonChat::StoredChatState*>(state);
    const BsBalloonChat::ChatState* chat = static_cast<const BsBalloonChat::ChatState*>(value);
    if (chat == NULL) {
        time::SvTimeClear(&stored->time);
        return;
    }
    time::SvTimeSetNow(&stored->time);
    time::SvTimeAdd(&stored->time, 0, 0, 0, BsBalloonChat::s_ChatFrames / 30);
    stored->value = chat->value;
    stored->kind = chat->kind;
    stored->playerFlags = 0;
    for (u32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        if ((netgame::g_PlayerFlags & (1 << i)) == 0) {
            stored->playerFlags |= 1 << i;
        }
    }
    script::WordPtrSv text(stored->text, sizeof(stored->text) / sizeof(stored->text[0]));
    if (chat->text != NULL) {
        static_cast<script::IWord&>(text).Copy(*chat->text);
    } else {
        static_cast<script::IWord&>(text).Clear();
    }
}

// 0x001810CC (name is ours)
void UpdateStateUnknown145(void* state, const void* value)
{
    CopyState<u8>(state, value);
}

// 0x001810DC (name is ours)
void UpdateStateUnknown146(void* state, const void* value)
{
    CopyState<u8>(state, value);
}

// 0x001810EC (name is ours)
void UpdateStateUnknown147(void* state, const void* value)
{
    CopyState<u8>(state, value);
}

// 0x001810FC (name is ours)
void UpdateStateUnknown148(void* state, const void* value)
{
    CopyState<u8>(state, value);
}

// 0x0018110C (name is ours)
void UpdateStateUnknown0(void*, const void*)
{
    // empty (in the original too)
}

// 0x001811D8 (name is ours)
void UpdateNpcRecordState25(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181204 (name is ours)
void UpdateNpcRecordState26(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181230 (name is ours)
void UpdateNpcRecordState27(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x0018125C (name is ours)
void UpdateNpcRecordState28(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181288 (name is ours)
void UpdateNpcRecordState29(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x001812B4 (name is ours)
void UpdateNpcRecordState30(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x001812E0 (name is ours)
void UpdateNpcRecordState31(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x0018130C (name is ours)
void UpdateNpcRecordState32(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181338 (name is ours)
void UpdateNpcRecordState33(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181364 (name is ours)
void UpdateNpcRecordState34(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x0018149C (name is ours)
void InitChatState1(void* state)
{
    time::SvTimeClear(static_cast<SvTime*>(state));
}

// 0x001814A0 (name is ours)
void InitChatState2(void* state)
{
    time::SvTimeClear(static_cast<SvTime*>(state));
}

// 0x001814A4 (name is ours)
void InitChatState3(void* state)
{
    time::SvTimeClear(static_cast<SvTime*>(state));
}

// 0x001814A8 (name is ours)
void InitStateUnknown0(void*)
{
    // empty (in the original too)
}

// 0x001814AC (name is ours)
void InitTimeBelWindowState(void* state)
{
    BsTimeBelWindow::Packet* packet = static_cast<BsTimeBelWindow::Packet*>(state);
    std::memset(static_cast<void*>(packet), 0, sizeof(*packet));
    time::SvTimeClear(reinterpret_cast<SvTime*>(packet->m_Time));
}

// 0x001814CC (name is ours)
void UpdateNpcRecordState21(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x001814F8 (name is ours)
void UpdateNpcRecordState0(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181524 (name is ours)
void UpdateNpcRecordState1(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181550 (name is ours)
void UpdateNpcRecordState2(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x0018157C (name is ours)
void UpdateNpcRecordState3(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x001815A8 (name is ours)
void UpdateNpcRecordState4(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x001815D4 (name is ours)
void UpdateNpcRecordState5(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181600 (name is ours)
void UpdateNpcRecordState6(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x0018162C (name is ours)
void UpdateNpcRecordState7(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181658 (name is ours)
void UpdateNpcRecordState8(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181684 (name is ours)
void UpdateNpcRecordState9(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x001816B0 (name is ours)
void UpdateNpcRecordState35(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x001816DC (name is ours)
void UpdateNpcRecordState36(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181708 (name is ours)
void UpdateNpcRecordState37(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181734 (name is ours)
void UpdateNpcRecordState38(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181760 (name is ours)
void UpdateNpcRecordState39(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x0018178C (name is ours)
void UpdateNpcRecordState40(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x001817B8 (name is ours)
void UpdateNpcRecordState41(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x001817E4 (name is ours)
void UpdateNpcRecordState42(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181810 (name is ours)
void UpdateNpcRecordState43(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x0018183C (name is ours)
void UpdateNpcRecordState44(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181868 (name is ours)
void UpdateNpcRecordState45(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181894 (name is ours)
void UpdateNpcRecordState46(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x001818C0 (name is ours)
void UpdateNpcRecordState47(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x001818EC (name is ours)
void UpdateNpcRecordState48(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181918 (name is ours)
void UpdateNpcRecordState49(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181944 (name is ours)
void UpdateNpcRecordState50(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181970 (name is ours)
void UpdateNpcRecordState51(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x0018199C (name is ours)
void UpdateNpcRecordState52(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x001819C8 (name is ours)
void UpdateNpcRecordState53(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x001819F4 (name is ours)
void UpdateNpcRecordState54(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181A20 (name is ours)
void UpdateNpcRecordState55(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181A4C (name is ours)
void UpdateNpcRecordState56(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181A78 (name is ours)
void UpdateNpcRecordState57(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181AA4 (name is ours)
void UpdateNpcRecordState58(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00181AD0 (name is ours)
void UpdateNpcRecordState59(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00182014 (name is ours)
void InitNpcRecordState25(void* state)
{
    // (falls into InitNpcRecordStateFromMgr)
    InitNpcRecordStateFromMgr(state, 25);
}

// The records without NpcNetPacketMgr: a cleared record (stage: none, no owner). (Each function has the body in the
// original; a shared helper would not be inlined at that many call sites.)
// 0x001820C8 (name is ours)
void InitNpcRecordState26(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x0018212C (name is ours)
void InitNpcRecordState27(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182190 (name is ours)
void InitNpcRecordState28(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x001821F4 (name is ours)
void InitNpcRecordState29(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182258 (name is ours)
void InitNpcRecordState30(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x001822BC (name is ours)
void InitNpcRecordState31(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182320 (name is ours)
void InitNpcRecordState32(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182384 (name is ours)
void InitNpcRecordState33(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x001823E8 (name is ours)
void InitNpcRecordState34(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x0018255C (name is ours)
void InitNpcRecordState21(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x001825C0 (name is ours)
void InitNpcRecordState0(void* state)
{
    InitNpcRecordStateFromMgr(state, 0);
}

// 0x001825C8 (name is ours)
void InitNpcRecordState1(void* state)
{
    InitNpcRecordStateFromMgr(state, 1);
}

// 0x001825D0 (name is ours)
void InitNpcRecordState2(void* state)
{
    InitNpcRecordStateFromMgr(state, 2);
}

// 0x001825D8 (name is ours)
void InitNpcRecordState3(void* state)
{
    InitNpcRecordStateFromMgr(state, 3);
}

// 0x001825E0 (name is ours)
void InitNpcRecordState4(void* state)
{
    InitNpcRecordStateFromMgr(state, 4);
}

// 0x001825E8 (name is ours)
void InitNpcRecordState5(void* state)
{
    InitNpcRecordStateFromMgr(state, 5);
}

// 0x001825F0 (name is ours)
void InitNpcRecordState6(void* state)
{
    InitNpcRecordStateFromMgr(state, 6);
}

// 0x001825F8 (name is ours)
void InitNpcRecordState7(void* state)
{
    InitNpcRecordStateFromMgr(state, 7);
}

// 0x00182600 (name is ours)
void InitNpcRecordState8(void* state)
{
    InitNpcRecordStateFromMgr(state, 8);
}

// 0x00182608 (name is ours)
void InitNpcRecordState9(void* state)
{
    InitNpcRecordStateFromMgr(state, 9);
}

// 0x00182610 (name is ours)
void InitNpcRecordState35(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182674 (name is ours)
void InitNpcRecordState36(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x001826D8 (name is ours)
void InitNpcRecordState37(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x0018273C (name is ours)
void InitNpcRecordState38(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x001827A0 (name is ours)
void InitNpcRecordState39(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182804 (name is ours)
void InitNpcRecordState40(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182868 (name is ours)
void InitNpcRecordState41(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x001828CC (name is ours)
void InitNpcRecordState42(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182930 (name is ours)
void InitNpcRecordState43(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182994 (name is ours)
void InitNpcRecordState44(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x001829F8 (name is ours)
void InitNpcRecordState45(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182A5C (name is ours)
void InitNpcRecordState46(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182AC0 (name is ours)
void InitNpcRecordState47(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182B24 (name is ours)
void InitNpcRecordState48(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182B88 (name is ours)
void InitNpcRecordState49(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182BEC (name is ours)
void InitNpcRecordState50(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182C50 (name is ours)
void InitNpcRecordState51(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182CB4 (name is ours)
void InitNpcRecordState52(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182D18 (name is ours)
void InitNpcRecordState53(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182D7C (name is ours)
void InitNpcRecordState54(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182DE0 (name is ours)
void InitNpcRecordState55(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182E44 (name is ours)
void InitNpcRecordState56(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182EA8 (name is ours)
void InitNpcRecordState57(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182F0C (name is ours)
void InitNpcRecordState58(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182F70 (name is ours)
void InitNpcRecordState59(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00182FD4 (name is ours)
void UpdateInsectState0(void* state, const void* value)
{
    CopyState<BsInsectFieldMgr::NetInsectState>(state, value);
}

// 0x00182FE4 (name is ours)
void UpdateInsectState1(void* state, const void* value)
{
    CopyState<BsInsectFieldMgr::NetInsectState>(state, value);
}

// 0x00182FF4 (name is ours)
void UpdateInsectState2(void* state, const void* value)
{
    CopyState<BsInsectFieldMgr::NetInsectState>(state, value);
}

// 0x00183004 (name is ours)
void UpdateInsectState3(void* state, const void* value)
{
    CopyState<BsInsectFieldMgr::NetInsectState>(state, value);
}

// 0x00183014 (name is ours)
void UpdateInsectState4(void* state, const void* value)
{
    CopyState<BsInsectFieldMgr::NetInsectState>(state, value);
}

// 0x00183024 (name is ours)
void UpdateInsectState5(void* state, const void* value)
{
    CopyState<BsInsectFieldMgr::NetInsectState>(state, value);
}

// 0x00183034 (name is ours)
void UpdateInsectState6(void* state, const void* value)
{
    CopyState<BsInsectFieldMgr::NetInsectState>(state, value);
}

// 0x00183044 (name is ours)
void UpdateInsectState7(void* state, const void* value)
{
    CopyState<BsInsectFieldMgr::NetInsectState>(state, value);
}

// 0x00183054 (name is ours)
void UpdateInsectState8(void* state, const void* value)
{
    CopyState<BsInsectFieldMgr::NetInsectState>(state, value);
}

// 0x00183064 (name is ours)
void UpdateInsectState9(void* state, const void* value)
{
    CopyState<BsInsectFieldMgr::NetInsectState>(state, value);
}

// 0x00183074 (name is ours)
void UpdateNpcRecordState14(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00183BE4 (name is ours)
void UpdateCockroachState0(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x00183BF4 (name is ours)
void UpdateCockroachState1(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x00183C04 (name is ours)
void UpdateCockroachState2(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x00183C14 (name is ours)
void UpdateCockroachState3(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x00183C24 (name is ours)
void UpdateCockroachState4(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x00183C34 (name is ours)
void UpdateCockroachState5(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x00183C44 (name is ours)
void UpdateCockroachState6(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x00183C54 (name is ours)
void UpdateCockroachState7(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x00183C64 (name is ours)
void UpdateCockroachState8(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x00183C74 (name is ours)
void UpdateCockroachState9(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x00183C84 (name is ours)
void UpdateFishState0(void* state, const void* value)
{
    CopyState<BsFishFieldMgr::NetFishState>(state, value);
}

// 0x00183C94 (name is ours)
void UpdateFishState1(void* state, const void* value)
{
    CopyState<BsFishFieldMgr::NetFishState>(state, value);
}

// 0x00183CA4 (name is ours)
void UpdateFishState2(void* state, const void* value)
{
    CopyState<BsFishFieldMgr::NetFishState>(state, value);
}

// 0x00183CB4 (name is ours)
void UpdateFishState3(void* state, const void* value)
{
    CopyState<BsFishFieldMgr::NetFishState>(state, value);
}

// 0x00183CC4 (name is ours)
void UpdateFishState4(void* state, const void* value)
{
    CopyState<BsFishFieldMgr::NetFishState>(state, value);
}

// 0x00183CD4 (name is ours)
void UpdateFishState5(void* state, const void* value)
{
    CopyState<BsFishFieldMgr::NetFishState>(state, value);
}

// 0x00183CE4 (name is ours)
void UpdateFishState6(void* state, const void* value)
{
    CopyState<BsFishFieldMgr::NetFishState>(state, value);
}

// 0x00183CF4 (name is ours)
void UpdateFishState7(void* state, const void* value)
{
    CopyState<BsFishFieldMgr::NetFishState>(state, value);
}

// 0x00183D04 (name is ours)
void UpdateInsectState10(void* state, const void* value)
{
    CopyState<BsInsectFieldMgr::NetInsectState>(state, value);
}

// 0x00183D14 (name is ours)
void UpdateInsectState11(void* state, const void* value)
{
    CopyState<BsInsectFieldMgr::NetInsectState>(state, value);
}

// 0x00183D24 (name is ours)
void UpdateNpcRecordState16(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00183D50 (name is ours)
void UpdateNpcRecordState17(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00183D7C (name is ours)
void UpdateNpcRecordState15(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00183F84 (name is ours)
void InitInsectState1(void* state)
{
    InitInsectState(state);
}

// 0x00183F88 (name is ours)
void InitInsectState2(void* state)
{
    InitInsectState(state);
}

// 0x00183F8C (name is ours)
void InitInsectState3(void* state)
{
    InitInsectState(state);
}

// 0x00183F90 (name is ours)
void InitInsectState4(void* state)
{
    InitInsectState(state);
}

// 0x00183F94 (name is ours)
void InitInsectState5(void* state)
{
    InitInsectState(state);
}

// 0x00183F98 (name is ours)
void InitInsectState6(void* state)
{
    InitInsectState(state);
}

// 0x00183F9C (name is ours)
void InitInsectState7(void* state)
{
    InitInsectState(state);
}

// 0x00183FA0 (name is ours)
void InitInsectState8(void* state)
{
    InitInsectState(state);
}

// 0x00183FA4 (name is ours)
void InitInsectState9(void* state)
{
    InitInsectState(state);
}

// 0x00183FA8 (name is ours)
void InitNpcRecordState14(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x0018400C (name is ours)
void UpdateCockroachState10(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018401C (name is ours)
void UpdateCockroachState11(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018402C (name is ours)
void UpdateCockroachState12(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018403C (name is ours)
void UpdateCockroachState13(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018404C (name is ours)
void UpdateCockroachState14(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018405C (name is ours)
void UpdateCockroachState15(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018406C (name is ours)
void UpdateCockroachState16(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018407C (name is ours)
void UpdateCockroachState17(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018408C (name is ours)
void UpdateCockroachState18(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018409C (name is ours)
void UpdateCockroachState19(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x001840AC (name is ours)
void UpdateCockroachState20(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x001840BC (name is ours)
void UpdateCockroachState21(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x001840CC (name is ours)
void UpdateCockroachState22(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x001840DC (name is ours)
void UpdateCockroachState23(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x001840EC (name is ours)
void UpdateCockroachState24(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x001840FC (name is ours)
void UpdateCockroachState25(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018410C (name is ours)
void UpdateCockroachState26(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018411C (name is ours)
void UpdateCockroachState27(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018412C (name is ours)
void UpdateCockroachState28(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018413C (name is ours)
void UpdateCockroachState29(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018414C (name is ours)
void UpdateCockroachState30(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018415C (name is ours)
void UpdateCockroachState31(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018416C (name is ours)
void UpdateCockroachState32(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018417C (name is ours)
void UpdateCockroachState33(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018418C (name is ours)
void UpdateCockroachState34(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018419C (name is ours)
void UpdateCockroachState35(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x001841AC (name is ours)
void UpdateCockroachState36(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x001841BC (name is ours)
void UpdateCockroachState37(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x001841CC (name is ours)
void UpdateCockroachState38(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x001841DC (name is ours)
void UpdateCockroachState39(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x001841EC (name is ours)
void UpdateCockroachState40(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x001841FC (name is ours)
void UpdateCockroachState41(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018420C (name is ours)
void UpdateCockroachState42(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018421C (name is ours)
void UpdateCockroachState43(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018422C (name is ours)
void UpdateCockroachState44(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018423C (name is ours)
void UpdateCockroachState45(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018424C (name is ours)
void UpdateCockroachState46(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018425C (name is ours)
void UpdateCockroachState47(void* state, const void* value)
{
    CopyState<BsCockroachMgr::NetState>(state, value);
}

// 0x0018426C (name is ours)
void UpdateDonationBoxState(void* state, const void* value)
{
    CopyState<u8>(state, value);
}

// 0x0018427C (name is ours)
void UpdateNpcRecordState18(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00184378 (name is ours)
void InitCockroachState1(void* state)
{
    InitCockroachState(state);
}

// 0x0018437C (name is ours)
void InitCockroachState2(void* state)
{
    InitCockroachState(state);
}

// 0x00184380 (name is ours)
void InitCockroachState3(void* state)
{
    InitCockroachState(state);
}

// 0x00184384 (name is ours)
void InitCockroachState4(void* state)
{
    InitCockroachState(state);
}

// 0x00184388 (name is ours)
void InitCockroachState5(void* state)
{
    InitCockroachState(state);
}

// 0x0018438C (name is ours)
void InitCockroachState6(void* state)
{
    InitCockroachState(state);
}

// 0x00184390 (name is ours)
void InitCockroachState7(void* state)
{
    InitCockroachState(state);
}

// 0x00184394 (name is ours)
void InitCockroachState8(void* state)
{
    InitCockroachState(state);
}

// 0x00184398 (name is ours)
void InitCockroachState9(void* state)
{
    InitCockroachState(state);
}

// 0x0018439C (name is ours)
void InitFishState1(void* state)
{
    InitFishState(state);
}

// 0x001843A0 (name is ours)
void InitFishState2(void* state)
{
    InitFishState(state);
}

// 0x001843A4 (name is ours)
void InitFishState3(void* state)
{
    InitFishState(state);
}

// 0x001843A8 (name is ours)
void InitFishState4(void* state)
{
    InitFishState(state);
}

// 0x001843AC (name is ours)
void InitFishState5(void* state)
{
    InitFishState(state);
}

// 0x001843B0 (name is ours)
void InitFishState6(void* state)
{
    InitFishState(state);
}

// 0x001843B4 (name is ours)
void InitFishState7(void* state)
{
    InitFishState(state);
}

// 0x001843B8 (name is ours)
void InitInsectState10(void* state)
{
    InitInsectState(state);
}

// 0x001843BC (name is ours)
void InitInsectState11(void* state)
{
    InitInsectState(state);
}

// 0x001843C0 (name is ours)
void InitNpcRecordState16(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00184424 (name is ours)
void InitNpcRecordState17(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00184488 (name is ours)
void InitNpcRecordState15(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x001844EC (name is ours)
void UpdateNpcRecordState19(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00184518 (name is ours)
void UpdateNpcRecordState20(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x0018487C (name is ours)
void InitCockroachState10(void* state)
{
    InitCockroachState(state);
}

// 0x00184880 (name is ours)
void InitCockroachState11(void* state)
{
    InitCockroachState(state);
}

// 0x00184884 (name is ours)
void InitCockroachState12(void* state)
{
    InitCockroachState(state);
}

// 0x00184888 (name is ours)
void InitCockroachState13(void* state)
{
    InitCockroachState(state);
}

// 0x0018488C (name is ours)
void InitCockroachState14(void* state)
{
    InitCockroachState(state);
}

// 0x00184890 (name is ours)
void InitCockroachState15(void* state)
{
    InitCockroachState(state);
}

// 0x00184894 (name is ours)
void InitCockroachState16(void* state)
{
    InitCockroachState(state);
}

// 0x00184898 (name is ours)
void InitCockroachState17(void* state)
{
    InitCockroachState(state);
}

// 0x0018489C (name is ours)
void InitCockroachState18(void* state)
{
    InitCockroachState(state);
}

// 0x001848A0 (name is ours)
void InitCockroachState19(void* state)
{
    InitCockroachState(state);
}

// 0x001848A4 (name is ours)
void InitCockroachState20(void* state)
{
    InitCockroachState(state);
}

// 0x001848A8 (name is ours)
void InitCockroachState21(void* state)
{
    InitCockroachState(state);
}

// 0x001848AC (name is ours)
void InitCockroachState22(void* state)
{
    InitCockroachState(state);
}

// 0x001848B0 (name is ours)
void InitCockroachState23(void* state)
{
    InitCockroachState(state);
}

// 0x001848B4 (name is ours)
void InitCockroachState24(void* state)
{
    InitCockroachState(state);
}

// 0x001848B8 (name is ours)
void InitCockroachState25(void* state)
{
    InitCockroachState(state);
}

// 0x001848BC (name is ours)
void InitCockroachState26(void* state)
{
    InitCockroachState(state);
}

// 0x001848C0 (name is ours)
void InitCockroachState27(void* state)
{
    InitCockroachState(state);
}

// 0x001848C4 (name is ours)
void InitCockroachState28(void* state)
{
    InitCockroachState(state);
}

// 0x001848C8 (name is ours)
void InitCockroachState29(void* state)
{
    InitCockroachState(state);
}

// 0x001848CC (name is ours)
void InitCockroachState30(void* state)
{
    InitCockroachState(state);
}

// 0x001848D0 (name is ours)
void InitCockroachState31(void* state)
{
    InitCockroachState(state);
}

// 0x001848D4 (name is ours)
void InitCockroachState32(void* state)
{
    InitCockroachState(state);
}

// 0x001848D8 (name is ours)
void InitCockroachState33(void* state)
{
    InitCockroachState(state);
}

// 0x001848DC (name is ours)
void InitCockroachState34(void* state)
{
    InitCockroachState(state);
}

// 0x001848E0 (name is ours)
void InitCockroachState35(void* state)
{
    InitCockroachState(state);
}

// 0x001848E4 (name is ours)
void InitCockroachState36(void* state)
{
    InitCockroachState(state);
}

// 0x001848E8 (name is ours)
void InitCockroachState37(void* state)
{
    InitCockroachState(state);
}

// 0x001848EC (name is ours)
void InitCockroachState38(void* state)
{
    InitCockroachState(state);
}

// 0x001848F0 (name is ours)
void InitCockroachState39(void* state)
{
    InitCockroachState(state);
}

// 0x001848F4 (name is ours)
void InitCockroachState40(void* state)
{
    InitCockroachState(state);
}

// 0x001848F8 (name is ours)
void InitCockroachState41(void* state)
{
    InitCockroachState(state);
}

// 0x001848FC (name is ours)
void InitCockroachState42(void* state)
{
    InitCockroachState(state);
}

// 0x00184900 (name is ours)
void InitCockroachState43(void* state)
{
    InitCockroachState(state);
}

// 0x00184904 (name is ours)
void InitCockroachState44(void* state)
{
    InitCockroachState(state);
}

// 0x00184908 (name is ours)
void InitCockroachState45(void* state)
{
    InitCockroachState(state);
}

// 0x0018490C (name is ours)
void InitCockroachState46(void* state)
{
    InitCockroachState(state);
}

// 0x00184910 (name is ours)
void InitCockroachState47(void* state)
{
    InitCockroachState(state);
}

// 0x00184914 (name is ours)
void InitNpcRecordState18(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00184978 (name is ours)
void UpdateNpcRecordState60(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00184BCC (name is ours)
void InitNpcRecordState19(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00184C30 (name is ours)
void InitNpcRecordState20(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00184C94 (name is ours)
void UpdateNpcRecordState22(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00184CC0 (name is ours)
void UpdateNpcRecordState23(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00184CEC (name is ours)
void UpdateNpcRecordState24(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00184D18 (name is ours)
void UpdateNpcRecordState10(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00184D44 (name is ours)
void UpdateNpcRecordState11(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00184D70 (name is ours)
void UpdateNpcRecordState12(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00184D9C (name is ours)
void UpdateNpcRecordState13(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x00185068 (name is ours)
void InitNpcRecordState60(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x001850CC (name is ours)
void UpdateNpcRecordState61(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x001852B8 (name is ours)
void InitNpcRecordState22(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x0018531C (name is ours)
void InitNpcRecordState23(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00185380 (name is ours)
void InitNpcRecordState24(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x001853E4 (name is ours)
void InitNpcRecordState10(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00185448 (name is ours)
void InitNpcRecordState11(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x001854AC (name is ours)
void InitNpcRecordState12(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00185510 (name is ours)
void InitNpcRecordState13(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00185C24 (name is ours)
void InitNpcRecordState61(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x00185C88 (name is ours)
void UpdateNpcRecordState62(void* state, const void* value)
{
    CopyState<NpcNetPacketMgr::Record>(state, value);
}

// 0x001861C4 (name is ours)
void InitNpcRecordState62(void* state)
{
    NpcNetPacketMgr::Record value;
    value.Clear();
    *static_cast<NpcNetPacketMgr::Record*>(state) = value;
}

// 0x0018655C (name is ours)
void UpdatePlayerState0(void* state, const void* value)
{
    if (value != NULL) {
        std::memcpy(state, value, sizeof(PlayerNetState));
    }
}

// 0x00186570 (name is ours)
void UpdatePlayerState1(void* state, const void* value)
{
    if (value != NULL) {
        std::memcpy(state, value, sizeof(PlayerNetState));
    }
}

// 0x00186584 (name is ours)
void UpdatePlayerState2(void* state, const void* value)
{
    if (value != NULL) {
        std::memcpy(state, value, sizeof(PlayerNetState));
    }
}

// 0x00186598 (name is ours)
void UpdatePlayerState3(void* state, const void* value)
{
    if (value != NULL) {
        std::memcpy(state, value, sizeof(PlayerNetState));
    }
}

// 0x001865AC (name is ours)
void UpdatePlayerActionState0(void* state, const void* value)
{
    if (value != NULL) {
        std::memcpy(state, value, sizeof(PlayerState::ActionData));
    }
}

// 0x001865C0 (name is ours)
void UpdatePlayerActionState1(void* state, const void* value)
{
    if (value != NULL) {
        std::memcpy(state, value, sizeof(PlayerState::ActionData));
    }
}

// 0x001865D4 (name is ours)
void UpdatePlayerActionState2(void* state, const void* value)
{
    if (value != NULL) {
        std::memcpy(state, value, sizeof(PlayerState::ActionData));
    }
}

// 0x001865E8 (name is ours)
void UpdatePlayerActionState3(void* state, const void* value)
{
    if (value != NULL) {
        std::memcpy(state, value, sizeof(PlayerState::ActionData));
    }
}

// 0x00186A74 (name is ours)
void InitPlayerState0(void* state)
{
    // (falls into InitPlayerState)
    InitPlayerState(state);
}

// 0x00186CD0 (name is ours)
void InitPlayerState1(void* state)
{
    InitPlayerState(state);
}

// 0x00186CD4 (name is ours)
void InitPlayerState2(void* state)
{
    InitPlayerState(state);
}

// 0x00186CD8 (name is ours)
void InitPlayerState3(void* state)
{
    InitPlayerState(state);
}

// 0x00186CDC (name is ours)
void InitPlayerActionState0(void* state)
{
    InitPlayerActionState(state);
}

// 0x00186D04 (name is ours)
void InitPlayerActionState1(void* state)
{
    InitPlayerActionState(state);
}

// 0x00186D2C (name is ours)
void InitPlayerActionState2(void* state)
{
    InitPlayerActionState(state);
}

// 0x00186D54 (name is ours)
void InitPlayerActionState3(void* state)
{
    InitPlayerActionState(state);
}

// 0x00303EE8 (name is ours)
void InitChatState0(void* state)
{
    // (falls into time::SvTimeClear)
    time::SvTimeClear(static_cast<SvTime*>(state));
}

} // namespace netgame
