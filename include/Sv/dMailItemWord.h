#pragma once

#include "decomp.h"
#include "Sv/dSvFgName.h"

namespace script {
class Phrase;
} // namespace script

// The item word of a letter (names are ours): the game code at 0x00631260 sets g_MailWordItem and passes
// SetMailWordItem to SvMail::LoadPlayer as the callback that fills the phrase of the letter.

// the item whose name is the word 0
extern SvFgName g_MailWordItem;
// the word 0 (Phrase::SetWord2C0) is the name of g_MailWordItem
void SetMailWordItem(script::Phrase* phrase); // 0x0016CA10

// the word 0 is the name of the exotic table (SvFgName::NAME_EXOTIC_TABLE; a letter callback of the code that uses the
// literal pools at 0x0027EBE0 and 0x003335E4)
void SetExoticTableWord(script::Phrase* phrase); // 0x0017A3CC

// the word 0 of Phrase::SetWord2BC is the town name of the first player of the town (SvPlayer::townData2)
void SetFirstPlayerTownWord(script::Phrase* phrase); // 0x00188F10
