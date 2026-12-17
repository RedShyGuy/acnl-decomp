// The Halloween masks of the monster words (own file: GCC folds the values into IsMonsterMask otherwise; name is
// ours).
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Sv/dSvFgName.h"

// the Halloween masks of the monster words (by MonsterWord)
// 0x008810C0
extern const u16 s_MonsterMasks[MONSTER_WORD_NUM] = {
    SvFgName::NAME_GHOST_MASK,   SvFgName::NAME_MONSTER_MASK, SvFgName::NAME_BUG_MASK,
    SvFgName::NAME_WEREWOLF_HOOD, SvFgName::NAME_MUMMY_MASK,  SvFgName::NAME_SKELETON_HOOD,
};
