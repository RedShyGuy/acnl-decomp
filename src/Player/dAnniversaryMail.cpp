#include "event/event_Extern.h"
#include "Player/player_Extern.h"
#include "script/dPhrase.h"
#include "script/dScriptExtern.h"
#include "script/dWordFix.h"
#include "script/dWordNumDigit.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"

// The tag callbacks of the anniversary letter Mail_SP_Secretary (PlayerSendAnniversaryMail; names are ours). The age of
// the town is the year of SvTownData::unk_0x1E444 minus the year in which the mayor was registered (number tag 0);
// the letter to the other players also has the date of the registration (month and day tag 0) and the name of the
// mayor (word tag 0). Without a mayor the age is 0 and the date 1/1.

namespace {

const u32 NUMBER_DIGITS = 4;

} // namespace

// 0x00185130 (name is ours)
void SetAnniversaryMailTagsMayor(script::Phrase* phrase)
{
    const SvPlayer* mayor = SvGetPlayer(static_cast<PlayerSaveNumber>(event::Func302218(&GetGardenData()->players)));
    if (mayor == NULL) {
        script::WordNumDigit years;
        years.Func312CD4(0, 10, 10, NUMBER_DIGITS);
        phrase->SetTag4_6(years, 0);
        return;
    }
    const s32 age = GetGardenData()->townData.unk_0x1E444.year - mayor->yearRegistered;
    script::WordNumDigit years;
    years.Func312CD4(age, 10, 10, NUMBER_DIGITS);
    phrase->SetTag4_6(years, 0);
}

// 0x00183138 (name is ours)
void SetAnniversaryMailTags(script::Phrase* phrase)
{
    const u32 mayorIndex = event::Func302218(&GetGardenData()->players);
    const SvPlayer* mayor = SvGetPlayer(static_cast<PlayerSaveNumber>(mayorIndex));
    if (mayor == NULL) {
        script::WordNumDigit years;
        years.Func312CD4(0, 10, 10, NUMBER_DIGITS);
        phrase->SetTag4_6(years, 0);
        phrase->SetMonth(1, 0);
        phrase->SetDay(1, 0);
        return;
    }
    const s32 age = GetGardenData()->townData.unk_0x1E444.year - mayor->yearRegistered;
    script::WordNumDigit years;
    years.Func312CD4(age, 10, 10, NUMBER_DIGITS);
    phrase->SetTag4_6(years, 0);
    phrase->SetMonth(mayor->monthRegistered, 0);
    phrase->SetDay(mayor->dayRegistered, 0);
    script::WordFix<9> name;
    Func56DDD4(&name, static_cast<PlayerSaveNumber>(mayorIndex));
    phrase->SetWord2B4(name, 0);
}
