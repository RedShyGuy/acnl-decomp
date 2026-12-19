#include "Npc/dNpcLetterPaper.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Other/dHelpers31.h"
#include "Sv/dSvPlayer.h"
#include "event/dEventBase.h"
#include "Sv/dSvTown.h"
#include "Sv/dSvNpcDay.h"
#include "Sv/dSvNpcMove.h"
#include "time/time_Api.h"

namespace {
// the number of personalities with their own letter papers
const u32 PERSONALITY_NUM = 8;
} // namespace

// 0x0017EEEC (name is ours)
SvFgName GetLetterPaperOfPersonality(u32 personality)
{
    const SvFgName standard(static_cast<SvFgName::ID>(SvFgName::NAME_BUTTERFLY_PAPER));
    if (personality >= PERSONALITY_NUM) {
        return standard;
    }
    const u32 index = Func2FF638(s_LetterPaperCounts[personality]);
    return SvFgName(static_cast<SvFgName::ID>(s_LetterPaperTables[personality][index]));
}

namespace {
// a random paper of a table of papers for the personality
DECOMP_ALWAYS_INLINE u16 PickLetterPaper(const u32* counts, const u16* const* tables, u32 personality)
{
    return tables[personality][Func2FF638(counts[personality])];
}
} // namespace

// (a letter paper for a personality: with 70 % one of the papers of the personality, else one of the season of the
// month; NAME_BUTTERFLY_PAPER for another personality)
// 0x0030DE0C (name is ours)
SvFgName Func30DE0C(u32 personality)
{
    SvFgName paper(static_cast<SvFgName::ID>(SvFgName::NAME_BUTTERFLY_PAPER));
    if (personality >= 8) {
        return paper;
    }
    if (Func2FF638(100) < 70) {
        paper = SvFgName(static_cast<SvFgName::ID>(PickLetterPaper(s_LetterPaperCounts, s_LetterPaperTables, personality)));
        return paper;
    }
    switch (time::GetCurrentDate()->month) {
    case 3:
    case 4:
    case 5:
        paper = SvFgName(static_cast<SvFgName::ID>(
            PickLetterPaper(s_LetterPaperSpringCounts, s_LetterPaperSpringTables, personality)));
        break;
    case 6:
    case 7:
    case 8:
        paper = SvFgName(static_cast<SvFgName::ID>(
            PickLetterPaper(s_LetterPaperSummerCounts, s_LetterPaperSummerTables, personality)));
        break;
    case 9:
    case 10:
    case 11:
        paper = SvFgName(static_cast<SvFgName::ID>(
            PickLetterPaper(s_LetterPaperAutumnCounts, s_LetterPaperAutumnTables, personality)));
        break;
    case 1:
    case 2:
    case 12:
        paper = SvFgName(static_cast<SvFgName::ID>(
            PickLetterPaper(s_LetterPaperWinterCounts, s_LetterPaperWinterTables, personality)));
        break;
    }
    return paper;
}
