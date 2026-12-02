#pragma once

#include "decomp.h"

class SvFgName;

// (game code, not decompiled yet; names are ours) the bundling and dividing of items in the item menus (the money bags,
// the turnips, the fruit and the mountain fruit, the papers): two items can be bundled when both are of the kind and
// the result fits; the bundle goes into b, what does not fit stays in a (else a is emptied)
bool CanBundleMoneyBags(const SvFgName* a, const SvFgName* b); // 0x004DE860
void BundleMoneyBags(SvFgName* a, SvFgName* b); // 0x004DE3EC
bool CanBundleTurnips(const SvFgName* a, const SvFgName* b); // 0x004DE914
void BundleTurnips(SvFgName* a, SvFgName* b); // 0x004DE500
bool CanBundleFruit(const SvFgName* a, const SvFgName* b); // 0x004DE974
void BundleFruit(SvFgName* a, SvFgName* b); // 0x004DE584
bool CanBundlePapers(const SvFgName* a, const SvFgName* b); // 0x004DEAD8
void BundlePapers(SvFgName* a, SvFgName* b); // 0x004DE7B4
// a stack can be divided: turnips (but not SvFgName::NAME_10_TURNIPS) and mountain fruit
bool IsDivisible(const SvFgName* item); // 0x004DE818
// the item is turnips (item::KIND_KABU)
bool IsTurnips(const SvFgName* item); // 0x004DEBA8
// the item is mountain fruit (item::KIND_MT_FRUIT, KIND_GOOD_MT_FRUIT)
bool IsMtFruit(const SvFgName* item); // 0x004DEC5C
// the id of one piece of the fruit (SvFgName::NAME_EMPTY for other items)
u16 GetSingleFruitId(const SvFgName* item); // 0x004DEB48
