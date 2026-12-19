#include "Sv/dSvNpcDay.h"

#include "Sv/dSvFgName.h"

// The constant data of the day change of the villagers (names are ours; own file, else GCC folds them).

// 0x0088FC64
extern const SvFgName g_Unknown88FC64 = SvFgName();
// 0x0088FC68
extern const u8 g_Unknown88FC68[6] = {200, 150, 100, 60, 30, 0};

// the letter papers of the four seasons for each personality (Func30DE0C; between the papers of the personalities in
// dNpcLetterPaperTables.cpp) and their numbers and tables (the tables in .data in the original)
// 0x00881226
extern const u16 s_LetterPapersSpring0[] = {
    SvFgName::NAME_BUTTERFLY_PAPER, SvFgName::NAME_PETAL_PAPER, SvFgName::NAME_FOUR_LEAF_PAPER,
};
// 0x0088122C
extern const u16 s_LetterPapersSummer0[] = {
    SvFgName::NAME_CLOUDY_PAPER, SvFgName::NAME_FOUR_LEAF_PAPER, SvFgName::NAME_FIREWORKS_PAPER, SvFgName::NAME_GOLDFISH_PAPER,
};
// 0x00881234
extern const u16 s_LetterPapersAutumn0[] = {
    SvFgName::NAME_MAPLE_LEAF_PAPER, SvFgName::NAME_MUSHROOM_PAPER,
};
// 0x00881238
extern const u16 s_LetterPapersWinter0[] = {
    SvFgName::NAME_SNOWY_PAPER, SvFgName::NAME_SPARKLY_PAPER,
};
// 0x00881278
extern const u16 s_LetterPapersSpring1[] = {
    SvFgName::NAME_BUTTERFLY_PAPER, SvFgName::NAME_PETAL_PAPER, SvFgName::NAME_FOUR_LEAF_PAPER,
};
// 0x0088127E
extern const u16 s_LetterPapersSummer1[] = {
    SvFgName::NAME_CLOUDY_PAPER, SvFgName::NAME_FOUR_LEAF_PAPER, SvFgName::NAME_FIREWORKS_PAPER, SvFgName::NAME_GOLDFISH_PAPER,
};
// 0x00881286
extern const u16 s_LetterPapersAutumn1[] = {
    SvFgName::NAME_MAPLE_LEAF_PAPER, SvFgName::NAME_MUSHROOM_PAPER,
};
// 0x0088128A
extern const u16 s_LetterPapersWinter1[] = {
    SvFgName::NAME_SNOWY_PAPER, SvFgName::NAME_SPARKLY_PAPER,
};
// 0x008812C6
extern const u16 s_LetterPapersSpring2[] = {
    SvFgName::NAME_BUTTERFLY_PAPER, SvFgName::NAME_PETAL_PAPER, SvFgName::NAME_FOUR_LEAF_PAPER,
};
// 0x008812CC
extern const u16 s_LetterPapersSummer2[] = {
    SvFgName::NAME_CLOUDY_PAPER, SvFgName::NAME_FOUR_LEAF_PAPER, SvFgName::NAME_FIREWORKS_PAPER, SvFgName::NAME_GOLDFISH_PAPER,
};
// 0x008812D4
extern const u16 s_LetterPapersAutumn2[] = {
    SvFgName::NAME_MAPLE_LEAF_PAPER, SvFgName::NAME_MUSHROOM_PAPER,
};
// 0x008812D8
extern const u16 s_LetterPapersWinter2[] = {
    SvFgName::NAME_SNOWY_PAPER, SvFgName::NAME_SPARKLY_PAPER,
};
// 0x00881320
extern const u16 s_LetterPapersSpring3[] = {
    SvFgName::NAME_BUTTERFLY_PAPER, SvFgName::NAME_PETAL_PAPER, SvFgName::NAME_FOUR_LEAF_PAPER, SvFgName::NAME_FLORAL_PAPER,
};
// 0x00881328
extern const u16 s_LetterPapersSummer3[] = {
    SvFgName::NAME_CLOUDY_PAPER, SvFgName::NAME_FOUR_LEAF_PAPER, SvFgName::NAME_FIREWORKS_PAPER, SvFgName::NAME_GOLDFISH_PAPER,
};
// 0x00881330
extern const u16 s_LetterPapersAutumn3[] = {
    SvFgName::NAME_MAPLE_LEAF_PAPER, SvFgName::NAME_MUSHROOM_PAPER,
};
// 0x00881334
extern const u16 s_LetterPapersWinter3[] = {
    SvFgName::NAME_SNOWY_PAPER, SvFgName::NAME_SPARKLY_PAPER,
};
// 0x0088137A
extern const u16 s_LetterPapersSpring4[] = {
    SvFgName::NAME_BUTTERFLY_PAPER, SvFgName::NAME_PETAL_PAPER, SvFgName::NAME_FOUR_LEAF_PAPER,
};
// 0x00881380
extern const u16 s_LetterPapersSummer4[] = {
    SvFgName::NAME_CLOUDY_PAPER, SvFgName::NAME_FOUR_LEAF_PAPER, SvFgName::NAME_FIREWORKS_PAPER, SvFgName::NAME_GOLDFISH_PAPER,
};
// 0x00881388
extern const u16 s_LetterPapersAutumn4[] = {
    SvFgName::NAME_MAPLE_LEAF_PAPER, SvFgName::NAME_MUSHROOM_PAPER,
};
// 0x0088138C
extern const u16 s_LetterPapersWinter4[] = {
    SvFgName::NAME_SNOWY_PAPER, SvFgName::NAME_SPARKLY_PAPER,
};
// 0x008813D2
extern const u16 s_LetterPapersSpring5[] = {
    SvFgName::NAME_BUTTERFLY_PAPER, SvFgName::NAME_PETAL_PAPER, SvFgName::NAME_FOUR_LEAF_PAPER,
};
// 0x008813D8
extern const u16 s_LetterPapersSummer5[] = {
    SvFgName::NAME_CLOUDY_PAPER, SvFgName::NAME_FOUR_LEAF_PAPER, SvFgName::NAME_FIREWORKS_PAPER, SvFgName::NAME_GOLDFISH_PAPER,
};
// 0x008813E0
extern const u16 s_LetterPapersAutumn5[] = {
    SvFgName::NAME_MAPLE_LEAF_PAPER, SvFgName::NAME_MUSHROOM_PAPER, SvFgName::NAME_CRATER_PAPER,
};
// 0x008813E6
extern const u16 s_LetterPapersWinter5[] = {
    SvFgName::NAME_SNOWY_PAPER, SvFgName::NAME_SPARKLY_PAPER,
};
// 0x0088142E
extern const u16 s_LetterPapersSpring6[] = {
    SvFgName::NAME_BUTTERFLY_PAPER, SvFgName::NAME_PETAL_PAPER, SvFgName::NAME_FOUR_LEAF_PAPER,
};
// 0x00881434
extern const u16 s_LetterPapersSummer6[] = {
    SvFgName::NAME_CLOUDY_PAPER, SvFgName::NAME_FOUR_LEAF_PAPER, SvFgName::NAME_FIREWORKS_PAPER, SvFgName::NAME_GOLDFISH_PAPER,
};
// 0x0088143C
extern const u16 s_LetterPapersAutumn6[] = {
    SvFgName::NAME_MAPLE_LEAF_PAPER, SvFgName::NAME_MUSHROOM_PAPER,
};
// 0x00881440
extern const u16 s_LetterPapersWinter6[] = {
    SvFgName::NAME_SNOWY_PAPER, SvFgName::NAME_SPARKLY_PAPER,
};
// 0x00881484
extern const u16 s_LetterPapersSpring7[] = {
    SvFgName::NAME_BUTTERFLY_PAPER, SvFgName::NAME_PETAL_PAPER, SvFgName::NAME_FOUR_LEAF_PAPER,
};
// 0x0088148A
extern const u16 s_LetterPapersSummer7[] = {
    SvFgName::NAME_CLOUDY_PAPER, SvFgName::NAME_VINE_PAPER, SvFgName::NAME_FOUR_LEAF_PAPER, SvFgName::NAME_FIREWORKS_PAPER, SvFgName::NAME_GOLDFISH_PAPER,
};
// 0x00881494
extern const u16 s_LetterPapersAutumn7[] = {
    SvFgName::NAME_MAPLE_LEAF_PAPER, SvFgName::NAME_MUSHROOM_PAPER,
};
// 0x00881498
extern const u16 s_LetterPapersWinter7[] = {
    SvFgName::NAME_SNOWY_PAPER, SvFgName::NAME_SPARKLY_PAPER,
};
// 0x008814BC
extern const u32 s_LetterPaperSpringCounts[] = {
    sizeof(s_LetterPapersSpring0) / sizeof(u16), sizeof(s_LetterPapersSpring1) / sizeof(u16), sizeof(s_LetterPapersSpring2) / sizeof(u16), sizeof(s_LetterPapersSpring3) / sizeof(u16), sizeof(s_LetterPapersSpring4) / sizeof(u16), sizeof(s_LetterPapersSpring5) / sizeof(u16), sizeof(s_LetterPapersSpring6) / sizeof(u16), sizeof(s_LetterPapersSpring7) / sizeof(u16),
};
// 0x008814DC
extern const u32 s_LetterPaperSummerCounts[] = {
    sizeof(s_LetterPapersSummer0) / sizeof(u16), sizeof(s_LetterPapersSummer1) / sizeof(u16), sizeof(s_LetterPapersSummer2) / sizeof(u16), sizeof(s_LetterPapersSummer3) / sizeof(u16), sizeof(s_LetterPapersSummer4) / sizeof(u16), sizeof(s_LetterPapersSummer5) / sizeof(u16), sizeof(s_LetterPapersSummer6) / sizeof(u16), sizeof(s_LetterPapersSummer7) / sizeof(u16),
};
// 0x008814FC
extern const u32 s_LetterPaperAutumnCounts[] = {
    sizeof(s_LetterPapersAutumn0) / sizeof(u16), sizeof(s_LetterPapersAutumn1) / sizeof(u16), sizeof(s_LetterPapersAutumn2) / sizeof(u16), sizeof(s_LetterPapersAutumn3) / sizeof(u16), sizeof(s_LetterPapersAutumn4) / sizeof(u16), sizeof(s_LetterPapersAutumn5) / sizeof(u16), sizeof(s_LetterPapersAutumn6) / sizeof(u16), sizeof(s_LetterPapersAutumn7) / sizeof(u16),
};
// 0x0088151C
extern const u32 s_LetterPaperWinterCounts[] = {
    sizeof(s_LetterPapersWinter0) / sizeof(u16), sizeof(s_LetterPapersWinter1) / sizeof(u16), sizeof(s_LetterPapersWinter2) / sizeof(u16), sizeof(s_LetterPapersWinter3) / sizeof(u16), sizeof(s_LetterPapersWinter4) / sizeof(u16), sizeof(s_LetterPapersWinter5) / sizeof(u16), sizeof(s_LetterPapersWinter6) / sizeof(u16), sizeof(s_LetterPapersWinter7) / sizeof(u16),
};
// 0x00954758
const u16* s_LetterPaperSpringTables[] = {
    s_LetterPapersSpring0, s_LetterPapersSpring1, s_LetterPapersSpring2, s_LetterPapersSpring3, s_LetterPapersSpring4, s_LetterPapersSpring5, s_LetterPapersSpring6, s_LetterPapersSpring7,
};
// 0x00954778
const u16* s_LetterPaperSummerTables[] = {
    s_LetterPapersSummer0, s_LetterPapersSummer1, s_LetterPapersSummer2, s_LetterPapersSummer3, s_LetterPapersSummer4, s_LetterPapersSummer5, s_LetterPapersSummer6, s_LetterPapersSummer7,
};
// 0x00954798
const u16* s_LetterPaperAutumnTables[] = {
    s_LetterPapersAutumn0, s_LetterPapersAutumn1, s_LetterPapersAutumn2, s_LetterPapersAutumn3, s_LetterPapersAutumn4, s_LetterPapersAutumn5, s_LetterPapersAutumn6, s_LetterPapersAutumn7,
};
// 0x009547B8
const u16* s_LetterPaperWinterTables[] = {
    s_LetterPapersWinter0, s_LetterPapersWinter1, s_LetterPapersWinter2, s_LetterPapersWinter3, s_LetterPapersWinter4, s_LetterPapersWinter5, s_LetterPapersWinter6, s_LetterPapersWinter7,
};

// the kinds of PickVillagerGift for the presents of the letters NPC_LETTER_Q08 by the label (Func30D044)
// 0x008903E4
extern const u8 s_Q08PresentKinds[12] = {14, 14, 9, 14, 11, 0, 12, 0, 0, 14, 10, 14};
