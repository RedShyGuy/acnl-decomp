#include "Other/dTownMailSend.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsSvMgr.h"
#include "netgame/dPacketId.h"
#include "netgame/netgame_Api.h"
#include "nn/fnd/fnd_DateTime.h"
#include "nn/nstd/nstd_String.h"
#include "Player/dPlayerApi.h"
#include "Player/dPlayerWork.h"
#include "script/dMailChecker.h"
#include "script/dScriptExtern.h"
#include "script/dWordCPtrSv.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvShared.h"
#include "time/time_Api.h"

namespace {
// the letters of the mailbox
const u32 LETTER_NUM = 10;
// a letter with so many characters counts for the badge
const u32 BADGE_MIN_CHARACTERS = 10;
// the letter to the future self arrives at this hour of its date
const s32 FUTURE_LETTER_HOUR = 6;

// the receiver of a letter (names are ours)
enum Receiver
{
    RECEIVER_PLAYER = 0,     // a player of the town
    RECEIVER_NPC = 1,        // a villager of the town
    RECEIVER_OTHER_TOWN = 2, // someone of another town
    RECEIVER_UNKNOWN = 3,    // a player or villager that is not in the town
};

// the number of letters in the mask
DECOMP_ALWAYS_INLINE u32 CountLetters()
{
    u32 count = 0;
    for (u32 i = 0; i < LETTER_NUM; i++) {
        if (g_TownMailSendState.letterMask & (1 << i)) {
            count++;
        }
    }
    return count;
}

DECOMP_ALWAYS_INLINE Receiver GetReceiver(const SvMail* letter)
{
    if (letter->IsReceiverInOtherTown()) {
        return RECEIVER_OTHER_TOWN;
    }
    if (const SvPersonalId* id = letter->GetReceiverPlayer()) {
        if (GetGardenPlus()->data.players.Find(&id->playerData) != NULL) {
            return RECEIVER_PLAYER;
        }
        return RECEIVER_UNKNOWN;
    }
    if (const SvNpcRef* npc = letter->GetReceiverNpc()) {
        if (GetGardenPlus()->data.npcData.villagers.Func118CB4(npc) != -1) {
            return RECEIVER_NPC;
        }
    }
    return RECEIVER_UNKNOWN;
}

// the index of the receiving player in the town (0 without a receiving player)
DECOMP_ALWAYS_INLINE u32 GetReceiverPlayerIndex(const SvMail* letter)
{
    const SvPersonalId* id = letter->GetReceiverPlayer();
    if (id == NULL) {
        return 0;
    }
    SvPlayerData* players = &GetGardenPlus()->data.players;
    return players->GetIndex(players->Find(&id->playerData));
}

// (DeliverLetter; ARMCC inlines it into DeliverPoolLetter)
DECOMP_ALWAYS_INLINE bool DeliverLetterInline(const SvMail* letter)
{
    if (letter->IsReceiverInOtherTown()) {
        return false;
    }
    if (const SvPersonalId* id = letter->GetReceiverPlayer()) {
        if (GetGardenPlus()->data.players.Find(&id->playerData) == NULL) {
            return false;
        }
        const u32 index = GetReceiverPlayerIndex(letter);
        SvMailbox* mailbox = GetMailbox(GetSharedData(), index);
        const s32 slot = mailbox->FindFreeLetter();
        if (slot < 0) {
            return false;
        }
        mailbox->SetLetter(slot, letter, false);
        return true;
    }
    if (const SvNpcRef* npc = letter->GetReceiverNpc()) {
        // (the result is not used: the code after it was removed)
        GetGardenPlus()->data.npcData.villagers.Func118CB4(npc);
    }
    return false;
}

DECOMP_ALWAYS_INLINE bool IsLetterPoolFullInline()
{
    return GetGardenPlus()->sharedData.storageBox.letterPool.FindFreeLetter() == -1;
}

// a sent letter at the Post Office (see OnTownMailSent)
DECOMP_ALWAYS_INLINE void CountLetterAtPostOffice(const SvMail* letter)
{
    if (stage::GetCurrent() == stage::NAME_POST_OFFICE) {
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL) {
            if (PlayerIsOwnSaveValid() && !letter->attachedItem.IsEmpty()) {
                player->initiative.AddProgress(SvInitiative::PayItForward, 1);
            }
            GetCensus()->AddLettersSent(1);
        }
    }
}

// the badge, then the letter of the slot leaves the player and the mask
DECOMP_ALWAYS_INLINE void FinishSentLetter(u32 i)
{
    {
        script::WordCounter counter(GetMailBody(GetMailboxLetter(g_PlayerWork.own.pPlayer->letters, i)));
        counter.Reset();
        counter.Count();
        if (counter.m_Count >= BADGE_MIN_CHARACTERS) {
            AddBadgeValue(SV_BADGE_VALUE_LETTERS, 1);
        }
    }
    Func2C0608(SvGetCurrentPlayer()->letters, i);
    g_TownMailSendState.letterMask &= ~(1 << i);
}

DECOMP_ALWAYS_INLINE void AddLettersToPoolInline()
{
    for (u32 i = 0; i < LETTER_NUM; i++) {
        if ((g_TownMailSendState.letterMask & (1 << i)) == 0) {
            continue;
        }
        SvMail* letter = GetMailboxLetter(g_PlayerWork.own.pPlayer->letters, i);
        if (IsLetterPoolFullInline()) {
            continue;
        }
        AddLetterToPool(letter);
        CountLetterAtPostOffice(letter);
        g_TownMailSendState.flags |= TownMailSendState::FLAG_SENT;
        FinishSentLetter(i);
    }
}

// the letters of the pool are delivered, the delivered ones leave it
DECOMP_ALWAYS_INLINE void DeliverLetterPoolInline()
{
    SvLetterPool* pool = &GetSharedData()->storageBox.letterPool;
    const s32 num = pool->Compact();
    for (s32 i = 0; i < num; i++) {
        if (DeliverPoolLetter(pool->GetLetter(i))) {
            pool->ClearLetter(i);
        }
    }
    pool->Compact();
}

// a guest sends the first letter of the mask to the host (STATE_DONE: none left)
DECOMP_ALWAYS_INLINE void SendFirstLetter()
{
    for (u32 i = 0; i < LETTER_NUM; i++) {
        if (g_TownMailSendState.letterMask & (1 << i)) {
            SvMail* letter = GetMailboxLetter(g_PlayerWork.own.pPlayer->letters, i);
            g_TownMailSendState.state = TownMailSendState::STATE_WAIT;
            netgame::EnqueuePacket(netgame::PACKET_TOWN_MAIL, netgame::PLAYER_NO_HOST, letter, sizeof(SvMail));
            return;
        }
    }
    g_TownMailSendState.state = TownMailSendState::STATE_DONE;
}
} // namespace

// (the static initializer builds the two)
// 0x00792CDC (static initializer)

// 0x00954FC4
SvTime g_TownMailTime;
// 0x00954FB4
TownMailSendState g_TownMailSendState;
// 0x00AB06A4
nn::fnd::DateTimeParameters g_FutureLetterDate;

// 0x0016FFEC (name is ours)
void OnTownMailSent()
{
    for (u32 i = 0; i < LETTER_NUM; i++) {
        if ((g_TownMailSendState.letterMask & (1 << i)) == 0) {
            continue;
        }
        SvMail* letter = GetMailboxLetter(g_PlayerWork.own.pPlayer->letters, i);
        CountLetterAtPostOffice(letter);
        g_TownMailSendState.flags |= TownMailSendState::FLAG_SENT;
        FinishSentLetter(i);
    }
}

// (ARMCC's out-of-line copy of the loop of SendTownMail, called for the host)
// 0x00165278 (name is ours)
DECOMP_NOINLINE void AddLettersToPool()
{
    AddLettersToPoolInline();
}

// 0x001BB29C (name is ours)
bool DeliverLetter(const SvMail* letter)
{
    return DeliverLetterInline(letter);
}

// 0x001BB394 (name is ours)
void PostLetterToFutureSelf()
{
    SvMailbox* mailbox = GetCurrentMailbox(GetSharedData());
    SvMail* letters = SvGetCurrentPlayer()->letters;
    mailbox->SetFutureDate(g_FutureLetterDate);
    if (mailbox->futureLetter.letterForFutureSelf.Func759120()) {
        mailbox->SetFutureLetter(GetMailboxLetter(letters, g_TownMailSendState.chosenLetter));
        Func2C0608(letters, g_TownMailSendState.chosenLetter);
    } else {
        // the two letters change places
        SvMail letter;
        letter = *GetMailboxLetter(letters, g_TownMailSendState.chosenLetter);
        SetMailboxLetter(letters, g_TownMailSendState.chosenLetter, &mailbox->futureLetter.letterForFutureSelf);
        mailbox->SetFutureLetter(&letter);
    }
}

// 0x001BB4E8 (name is ours)
bool IsMailboxFull(u32 player)
{
    return (g_TownMailSendState.flags & (TownMailSendState::FLAG_MAILBOX_FULL << player)) != 0;
}

// 0x001BB504 (name is ours)
bool HasFutureLetter()
{
    return !GetCurrentMailbox(&GetGardenPlus()->sharedData)->futureLetter.letterForFutureSelf.Func759120();
}

// 0x001BB528 (name is ours)
bool AddLetterToPool(const SvMail* letter)
{
    SvLetterPool* pool = &GetSharedData()->storageBox.letterPool;
    const s32 slot = pool->FindFreeLetter();
    if (slot == -1) {
        return false;
    }
    pool->SetLetter(slot, letter);
    return true;
}

// (a nop that falls into OnTownMail)
// 0x001BB568 (name is ours)
void OnTownMailEntry(u32 sender, const void* data, u32 size, u32 target, u32 stage)
{
    OnTownMail(sender, data, size, target, stage);
}

// 0x001BB56C (name is ours)
void OnTownMail(u32 sender, const void* data, u32, u32, u32)
{
    SvMail letter;
    u8 result;
    nnnstdMemCpy(&letter, data, sizeof(SvMail));
    result = TownMailSendState::STATE_POOL_FULL;
    if (AddLetterToPool(&letter)) {
        if (IsLetterPoolFullInline()) {
            result = TownMailSendState::STATE_ADDED_POOL_FULL;
        } else {
            result = TownMailSendState::STATE_ADDED;
        }
    }
    netgame::EnqueuePacket(netgame::PACKET_TOWN_MAIL_RESULT, static_cast<netgame::PlayerNo>(sender), &result,
                           sizeof(result));
}

// 0x001BB620 (name is ours)
bool IsLetterPoolFull()
{
    if (netgame::IsMultiplePlayer() && !netgame::IsHost()) {
        return false;
    }
    return IsLetterPoolFullInline();
}

// 0x001BB668 (name is ours)
bool HasDeliverableLetters()
{
    return (g_TownMailSendState.flags & TownMailSendState::FLAG_DELIVERABLE) >> 6;
}

// 0x001BB680 (name is ours)
void DeliverLetters()
{
    if (stage::IsKind(stage::KIND_SCREEN, stage::GetCurrent()) || netgame::IsMultiplePlayer() ||
        stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent())) {
        return;
    }
    if (SvMailbox* mailbox = GetCurrentMailbox(GetSharedData())) {
        mailbox->DeliverFutureLetter();
    }
    DeliverLetterPool(*time::GetCurrentDate());
}

// 0x001BB780 (name is ours)
void SetChosenLetter(u32 slot)
{
    g_TownMailSendState.chosenLetter = slot;
}

// 0x001BB790 (name is ours)
bool HasUndeliverableLetter()
{
    return (g_TownMailSendState.flags & TownMailSendState::FLAG_UNDELIVERABLE) >> 4;
}

// 0x001BB7A8 (name is ours)
bool UpdateTownMailSend()
{
    const u32 state = g_TownMailSendState.state;
    if (state == TownMailSendState::STATE_DONE) {
        return true;
    }
    if (state == TownMailSendState::STATE_WAIT) {
        return false;
    }
    if (state == TownMailSendState::STATE_ADDED) {
        OnTownMailSent();
        SendFirstLetter();
    } else if (state == TownMailSendState::STATE_ADDED_POOL_FULL) {
        OnTownMailSent();
        g_TownMailSendState.state = TownMailSendState::STATE_DONE;
        if (CountLetters() != 0) {
            g_TownMailSendState.flags |= TownMailSendState::FLAG_NOT_ALL_SENT;
        }
    } else if (state == TownMailSendState::STATE_POOL_FULL) {
        g_TownMailSendState.state = TownMailSendState::STATE_DONE;
        g_TownMailSendState.flags |= TownMailSendState::FLAG_NOT_ALL_SENT;
    }
    return false;
}

// 0x001BB8A4 (name is ours)
void OnTownMailResult(u32, const void* data, u32, u32, u32)
{
    g_TownMailSendState.state = *static_cast<const u8*>(data);
}

// 0x001BB8C0 (name is ours)
void SetFutureLetterDate(const nn::fnd::DateTimeParameters* date)
{
    g_FutureLetterDate = *date;
    time::SetHour(&g_FutureLetterDate, FUTURE_LETTER_HOUR);
    time::SetMinute(&g_FutureLetterDate, 0);
    time::SetSecond(&g_FutureLetterDate, 0);
    time::SetMilliSecond(&g_FutureLetterDate, 0);
}

// 0x001BB904 (name is ours)
const nn::fnd::DateTimeParameters* GetFutureLetterDate()
{
    return &g_FutureLetterDate;
}

// 0x001BB910 (name is ours)
void DeliverLetterPool(nn::fnd::DateTimeParameters date)
{
    SvSharedData* shared = GetSharedData();
    g_TownMailTime = shared->storageBox.letterPool.lastCheckTime;
    if (shared->storageBox.letterPool.IsDeliveryDue(date)) {
        DeliverLetterPoolInline();
    }
}

// 0x001BB9C8 (name is ours)
const SvTime* GetTownMailTime()
{
    return &g_TownMailTime;
}

// 0x001BB9E0 (name is ours)
void SendTownMail(u32 mask)
{
    g_TownMailSendState.letterMask = mask;
    g_TownMailSendState.flags = 0;
    g_TownMailSendState.state = TownMailSendState::STATE_DONE;
    // the refused letters leave the mask
    for (u32 i = 0; i < LETTER_NUM; i++) {
        const u32 bit = 1 << i;
        if ((g_TownMailSendState.letterMask & bit) == 0) {
            continue;
        }
        const Receiver receiver = GetReceiver(GetMailboxLetter(g_PlayerWork.own.pPlayer->letters, i));
        if (receiver == RECEIVER_OTHER_TOWN || receiver == RECEIVER_UNKNOWN) {
            g_TownMailSendState.letterMask &= ~bit;
            if (g_TownMailSendState.flags & TownMailSendState::FLAG_UNDELIVERABLE) {
                g_TownMailSendState.flags |= TownMailSendState::FLAG_SEVERAL_UNDELIVERABLE;
            } else {
                g_TownMailSendState.flags |= TownMailSendState::FLAG_UNDELIVERABLE;
            }
        }
    }
    if (CountLetters() != 0) {
        g_TownMailSendState.flags |= TownMailSendState::FLAG_DELIVERABLE;
    }
    if (netgame::IsMultiplePlayer()) {
        if (netgame::IsHost()) {
            if (CountLetters() == 0) {
                return;
            }
            AddLettersToPool();
            if (CountLetters() != 0) {
                g_TownMailSendState.flags |= TownMailSendState::FLAG_NOT_ALL_SENT;
            }
        } else {
            if (CountLetters() == 0) {
                return;
            }
            SendFirstLetter();
        }
        return;
    }
    // while the pool is full after adding, its letters are delivered to make room
    for (;;) {
        if (CountLetters() == 0) {
            return;
        }
        AddLettersToPoolInline();
        if (!IsLetterPoolFullInline()) {
            break;
        }
        g_TownMailTime = GetSharedData()->storageBox.letterPool.lastCheckTime;
        DeliverLetterPoolInline();
        if (IsLetterPoolFullInline()) {
            break;
        }
    }
    if (CountLetters() == 0) {
        return;
    }
    // the pool is full: the letters that can be delivered at once are
    for (u32 i = 0; i < LETTER_NUM; i++) {
        const u32 bit = 1 << i;
        if ((g_TownMailSendState.letterMask & bit) == 0) {
            continue;
        }
        SvMail* letter = GetMailboxLetter(g_PlayerWork.own.pPlayer->letters, i);
        const Receiver receiver = GetReceiver(letter);
        if (DeliverPoolLetter(letter)) {
            g_TownMailSendState.flags |= TownMailSendState::FLAG_SENT;
            CountLetterAtPostOffice(letter);
            FinishSentLetter(i);
        } else if (receiver == RECEIVER_PLAYER) {
            g_TownMailSendState.flags |= TownMailSendState::FLAG_MAILBOX_FULL << GetReceiverPlayerIndex(letter);
        }
    }
    if (CountLetters() != 0) {
        g_TownMailSendState.flags |= TownMailSendState::FLAG_NOT_ALL_SENT;
    }
}

// 0x001BC18C (name is ours)
bool IsTownMailSent()
{
    return (g_TownMailSendState.flags & TownMailSendState::FLAG_SENT) >> 7;
}

// 0x001BC1A4 (name is ours)
bool HasMailboxRoom(u32 player)
{
    return GetMailbox(&GetGardenPlus()->sharedData, player)->FindFreeLetter() != -1;
}

// 0x001BC1D4 (name is ours)
bool HasSeveralUndeliverableLetters()
{
    return (g_TownMailSendState.flags & TownMailSendState::FLAG_SEVERAL_UNDELIVERABLE) >> 5;
}

// 0x001BC1EC (name is ours)
DECOMP_NOINLINE bool DeliverPoolLetter(const SvMail* letter)
{
    switch (GetReceiver(letter)) {
    case RECEIVER_PLAYER:
        return DeliverLetterInline(letter);
    case RECEIVER_NPC:
        if (const SvNpcRef* npc = letter->GetReceiverNpc()) {
            SvNpc* villager = FindNpc(GetGardenData()->GetNpcData()->villagers.npcs, npc);
            if (villager != NULL) {
                ReceiveLetter(villager, letter);
            }
        }
        return true;
    default:
        // (a letter to someone of another town or to someone unknown leaves the pool too)
        return true;
    }
}
