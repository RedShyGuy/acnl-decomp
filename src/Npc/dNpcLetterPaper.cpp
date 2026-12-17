#include "Npc/dNpcLetterPaper.h"
#include "Bs/dBsNpcMgrExtern.h"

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
