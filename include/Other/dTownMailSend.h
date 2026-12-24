#pragma once

#include "decomp.h"
#include "Sv/dSvCommon.h"

struct SvMail;

// Sending letters at a mailbox or the Post Office (BsMenuSendMailLand) and letters to the future self (BsMenuSendMailMe).
// The letters go into the letter pool of the town (SvStorageData::letterPool, 80 letters) and are delivered from there
// to the mailboxes of the players and to the villagers of the town at the delivery times (SvLetterPool::IsDeliveryDue); a
// letter to a player of another town, to an unknown player or to an unknown villager is refused. A guest of a network
// game sends its letters to the host one by one (netgame::PACKET_TOWN_MAIL, answer PACKET_TOWN_MAIL_RESULT). Names are
// ours.

struct TownMailSendState
{
    // the bits of flags
    enum Flag {
        // (bits 0..3: 1 << the index of a player of the town whose mailbox was full when the pool was full)
        FLAG_MAILBOX_FULL = 1 << 0,
        FLAG_UNDELIVERABLE = 1 << 4,         // a letter was refused (another town, an unknown player or villager)
        FLAG_SEVERAL_UNDELIVERABLE = 1 << 5, // more than one letter was refused
        FLAG_DELIVERABLE = 1 << 6,           // letters were left to send after the refused ones
        FLAG_SENT = 1 << 7,                  // a letter was sent
        FLAG_NOT_ALL_SENT = 1 << 8,          // the pool was full: letters stay with the player
    };
    // the values of state (1..3 are also the answers of the host, PACKET_TOWN_MAIL_RESULT)
    enum State {
        STATE_WAIT = 0,            // a guest waits for the answer of the host
        STATE_ADDED = 1,           // the host added the letter to the pool (the next one is sent)
        STATE_ADDED_POOL_FULL = 2, // the host added the letter, the pool is full now
        STATE_POOL_FULL = 3,       // the pool of the host was full, the letter was not added
        STATE_DONE = 4,
    };

    // (the static initializer clears only the mask)
    TownMailSendState() : letterMask(0) {}

    u16 letterMask;    // 0x0 the letters to send (one bit per SvPlayer::letters)
    u8 _2[2];
    u32 flags;         // 0x4 Flag
    u32 state;         // 0x8 State
    u32 chosenLetter;  // 0xC the letter slot of the player chosen in BsMenuMailSelect / BsMenuSendMailMe
};
ASSERT_SIZE(TownMailSendState, 0x10);

// the time of the last check of the letter pool (a copy of SvLetterPool::lastCheckTime before DeliverLetterPool and before
// the pool is emptied while sending)
extern SvTime g_TownMailTime;
extern TownMailSendState g_TownMailSendState;
// the date the letter to the future self arrives (BsMenuSetupTime, kind FUTURE_DATE)
extern nn::fnd::DateTimeParameters g_FutureLetterDate;

// the letter goes into the mailbox of its receiver when it is a player of the town with a free place in the mailbox
// (true); otherwise nothing happens (false)
bool DeliverLetter(const SvMail* letter); // 0x001BB29C
// the chosen letter becomes the letter to the future self of the current player with the chosen date; a letter that was
// there before takes the place of the chosen one in the letters of the player
void PostLetterToFutureSelf(); // 0x001BB394
// the mailbox of the player of an index of the town was full (FLAG_MAILBOX_FULL)
bool IsMailboxFull(u32 player); // 0x001BB4E8
// the current player has a letter to the future self
bool HasFutureLetter(); // 0x001BB504
// the letter is copied into a free place of the letter pool (false: the pool is full)
bool AddLetterToPool(const SvMail* letter); // 0x001BB528
// PACKET_TOWN_MAIL (the host): a letter of a guest for the pool; the answer is a State
void OnTownMailEntry(netgame::PlayerNo sender, const void* data, u32 size, u32 target, u8 stage); // 0x001BB568
void OnTownMail(netgame::PlayerNo sender, const void* data, u32 size, u32 target, u8 stage); // 0x001BB56C
// the letter pool is full (always false for a guest)
bool IsLetterPoolFull(); // 0x001BB620
// FLAG_DELIVERABLE
bool HasDeliverableLetters(); // 0x001BB668
// (BsGrowUp, outside the screen and island stages and not in a network game) the letter to the future self and the letters
// of the pool are delivered when it is time
void DeliverLetters(); // 0x001BB680
// the letter slot chosen for the menus
void SetChosenLetter(u32 slot); // 0x001BB780
// FLAG_UNDELIVERABLE
bool HasUndeliverableLetter(); // 0x001BB790
// one step of the sending of a guest (true: done)
bool UpdateTownMailSend(); // 0x001BB7A8
// PACKET_TOWN_MAIL_RESULT (a guest): the answer of the host becomes the state
void OnTownMailResult(netgame::PlayerNo sender, const void* data, u32 size, u32 target, u8 stage); // 0x001BB8A4
// the date the letter to the future self arrives (the time becomes 6:00)
void SetFutureLetterDate(const nn::fnd::DateTimeParameters* date); // 0x001BB8C0
const nn::fnd::DateTimeParameters* GetFutureLetterDate(); // 0x001BB904
// the letters of the pool are delivered when the delivery time has come
void DeliverLetterPool(nn::fnd::DateTimeParameters date); // 0x001BB910
const SvTime* GetTownMailTime(); // 0x001BB9C8
// the letters of the bits of mask are sent (refused ones are dropped from the mask, see the flags)
void SendTownMail(u32 mask); // 0x001BB9E0
// FLAG_SENT
bool IsTownMailSent(); // 0x001BC18C
// the mailbox of the player of an index of the town has a free place
bool HasMailboxRoom(u32 player); // 0x001BC1A4
// FLAG_SEVERAL_UNDELIVERABLE
bool HasSeveralUndeliverableLetters(); // 0x001BC1D4
// a letter of the pool is delivered: to a villager of the town (it gets the letter), to a player of the town
// (DeliverLetter); true: the letter leaves the pool (also when it can not be delivered to anyone, false only when the
// mailbox of the player is full)
bool DeliverPoolLetter(const SvMail* letter); // 0x001BC1EC
// the letters of the mask go into the pool while it has room, each one is sent (OnTownMailSent)
void AddLettersToPool(); // 0x00165278

// the letters of letterMask were sent: at the Post Office (with a player of the console) a letter with an attached item
// counts for the initiative PayItForward when the own save is valid, and every one for the census; each letter whose
// body has 10 or more characters counts for the badge value SV_BADGE_VALUE_LETTERS; the letters are cleared from the
// mailbox of the current player and from the mask
void OnTownMailSent(); // 0x0016FFEC
