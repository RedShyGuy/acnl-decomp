#include "net/dCecHomeText.h"
#include "script/dUiMgr.h"
#include "script/dWordCPtrSv.h"
#include "script/dWordFix.h"
#include "Sv/dSvPlayer.h"

namespace {
// the length of a word of the text
const u32 HOME_TEXT_LENGTH = 128;
// the characters of a name of a player or a town
const u32 NAME_LENGTH = 9;
} // namespace

// 0x0016DF2C (name is ours)
void ReadHomeText(const SvPlayer* player, u32 index, script::IWord* out)
{
    script::WordFix<HOME_TEXT_LENGTH> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    {
        script::WordCPtrSv name(player->playerInfo.playerData.playerName, NAME_LENGTH);
        script::UiMgr::s_pInstance->GetPhrase()->SetWord2B4(name, 0);
    }
    {
        script::WordCPtrSv town(player->playerInfo.townData.dataTownName, NAME_LENGTH);
        script::UiMgr::s_pInstance->GetPhrase()->SetWord2BC(town, 0);
    }
    script::UiMgr::s_pInstance->ReadWord(&text, "HOME", index, 0);
    script::UiMgr::s_pInstance->End(NULL);
    out->Copy(text);
}
