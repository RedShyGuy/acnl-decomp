#include "Sv/dSvShared.h"

#include "Bs/dBsGrowUpExtern.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"

// The mailbox of a player: ten letters and the letter to the future self (all names are ours).

namespace {
// (inline in the original) the index of the first free place (-1: none)
DECOMP_ALWAYS_INLINE s32 FindFreeLetterInline(SvMailbox* mailbox)
{
    for (u32 i = 0; i < SvMailbox::LETTER_NUM; i++) {
        if (mailbox->GetLetter(i)->Func759120()) {
            return i;
        }
    }
    return -1;
}
} // namespace

// 0x00771950 (name is ours)
s32 SvMailbox::FindFreeLetter()
{
    return FindFreeLetterInline(this);
}

// 0x006F5A98 (name is ours)
void SvMailbox::DeliverFutureLetter()
{
    if (futureLetter.letterForFutureSelf.Func759120()) {
        return;
    }
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    if (Func75A5D8(&futureLetter.receiveDate, &date) == -1) {
        return;
    }
    const s32 index = FindFreeLetterInline(this);
    if (index == -1) {
        return;
    }
    SvMail* letter = GetLetter(index);
    *letter = futureLetter.letterForFutureSelf;
    letter->FinishWriting();
    futureLetter.letterForFutureSelf.Clear();
    time::SvTimeClear(&futureLetter.receiveDate);
}

// 0x006F5BE0 (name is ours)
void SvMailbox::SetFutureLetter(const SvMail* mail)
{
    futureLetter.letterForFutureSelf = *mail;
}

// 0x006F5C80 (name is ours)
void SvMailbox::SetFutureDate(const nn::fnd::DateTimeParameters& date)
{
    time::SvTimeSet(&futureLetter.receiveDate, date);
}

// 0x006F5C88 (name is ours)
void SvMailbox::SetLetter(u32 index, const SvMail* mail, bool isUnfinished)
{
    SvMail* letter = GetLetter(index);
    *letter = *mail;
    if (!isUnfinished) {
        letter->FinishWriting();
    }
}

// 0x006F5D48 (name is ours)
SvMail* SvMailbox::GetLetter(u32 index)
{
    return &letters[index];
}

// 0x006F5D54 (name is ours)
void SvMailbox::Clear()
{
    for (u32 i = 0; i < LETTER_NUM; i++) {
        GetLetter(i)->Clear();
    }
    futureLetter.letterForFutureSelf.Clear();
    time::SvTimeClear(&futureLetter.receiveDate);
}

// 0x006F5D8C (name is ours)
SvMailbox::SvMailbox()
{
    // (only the members are built)
}
