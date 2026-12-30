#include "Sv/dMailItemWord.h"
#include "script/dPhrase.h"
#include "script/dWordFix.h"
#include "script/dWordCPtrSv.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"

// (the original keeps it in .data with the item 0, not the empty item)
// 0x0094E754
SvFgName g_MailWordItem;

// 0x0016CA10 (name is ours)
void SetMailWordItem(script::Phrase* phrase)
{
    phrase->SetWord2C0(g_MailWordItem.GetName(NULL), 0);
}

// 0x0017A3CC (name is ours)
void SetExoticTableWord(script::Phrase* phrase)
{
    phrase->SetWord2C0(script::WordFix<33>(SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_EXOTIC_TABLE)), NULL), 0);
}

// 0x00188F10 (name is ours)
void SetFirstPlayerTownWord(script::Phrase* phrase)
{
    const SvPlayer* player = Func302030(&GetGardenPlus()->data.players, 0);
    phrase->SetWord2BC(script::WordCPtrSv(player->townData2.dataTownName, 9), 0);
}
