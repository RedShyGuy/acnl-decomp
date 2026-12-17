#include "Other/dTownMailSend.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsSvMgr.h"
#include "Player/dPlayerApi.h"
#include "Player/dPlayerWork.h"
#include "script/dMailChecker.h"
#include "script/dScriptExtern.h"
#include "script/dWordCPtrSv.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvPlayer.h"

namespace {
// the letters of the mailbox
const u32 LETTER_NUM = 10;
// a letter with so many characters counts for the badge
const u32 BADGE_MIN_CHARACTERS = 10;
} // namespace

// (the static initializer builds the two)
// 0x00792CDC (static initializer)

// 0x00954FC4
SvTime g_TownMailTime;
// 0x00954FB4
TownMailSendState g_TownMailSendState;

// 0x0016FFEC (name is ours)
void OnTownMailSent()
{
    for (u32 i = 0; i < LETTER_NUM; i++) {
        if ((g_TownMailSendState.letterMask & (1 << i)) == 0) {
            continue;
        }
        SvMail* letter = Func71E994(g_PlayerWork.own.pPlayer->letters, i);
        if (stage::GetCurrent() == stage::NAME_POST_OFFICE) {
            SvPlayer* player = SvGetCurrentPlayer();
            if (player != NULL) {
                if (PlayerIsOwnSaveValid() && !letter->attachedItem.IsEmpty()) {
                    player->initiative.AddProgress(SvInitiative::PayItForward, 1);
                }
                GetCensus()->AddLettersSent(1);
            }
        }
        g_TownMailSendState.flags |= TownMailSendState::FLAG_SENT;
        {
            script::WordCounter counter(GetMailBody(Func71E994(g_PlayerWork.own.pPlayer->letters, i)));
            counter.Reset();
            counter.Count();
            if (counter.m_Count >= BADGE_MIN_CHARACTERS) {
                AddBadgeValue(SV_BADGE_VALUE_LETTERS, 1);
            }
        }
        Func2C0608(SvGetCurrentPlayer()->letters, i);
        g_TownMailSendState.letterMask &= ~(1 << i);
    }
}
