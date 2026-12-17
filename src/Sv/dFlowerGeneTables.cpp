// The tables of the flower genes (own file, otherwise GCC folds them into the functions of dFlowerGenes.cpp).

#include "Sv/dFlowerGenes.h"
#include "Sv/dSvFgName.h"

namespace flower {

// 0x0086614A
const u8 s_CrossNone[4] = {0, 0, 0, 0}; // both parents without the gene: all children without it
// 0x0086614E
const u8 s_CrossHalf[4] = {0, 0, 1, 1}; // one parent heterozygous, the other without the gene: half heterozygous
// 0x00866152
const u8 s_CrossAll[4] = {1, 1, 1, 1}; // one parent homozygous, the other without the gene: all heterozygous
// 0x00866156
const u8 s_CrossHetHet[4] = {0, 1, 1, 3}; // both parents heterozygous: 1/4 without, 1/2 heterozygous, 1/4 homozygous
// 0x0086615A
const u8 s_CrossHetHom[4] = {1, 1, 3, 3}; // one parent heterozygous, the other homozygous: half heterozygous, half homozygous
// 0x0086615E
const u8 s_CrossHomHom[4] = {3, 3, 3, 3}; // both parents homozygous: all homozygous

// 0x00866162
const u16 s_CarnationGenes[3] = {
    0x0D, 0x05, 0x00,
};
// 0x00866168
const u16 s_VioletGenes[4] = {
    0x0C, 0x1F, 0x01, 0x10,
};
// 0x00866170
const u16 s_TulipsOfGenotype[27] = {
    SvFgName::NAME_WHITE_TULIPS_00A0, // 0
    SvFgName::NAME_WHITE_TULIPS_00A0, // 1
    SvFgName::NAME_WHITE_TULIPS_00A0, // 2
    SvFgName::NAME_YELLOW_TULIPS_00A1, // 3
    SvFgName::NAME_YELLOW_TULIPS_00A1, // 4
    SvFgName::NAME_WHITE_TULIPS_00A0, // 5
    SvFgName::NAME_YELLOW_TULIPS_00A1, // 6
    SvFgName::NAME_YELLOW_TULIPS_00A1, // 7
    SvFgName::NAME_YELLOW_TULIPS_00A1, // 8
    SvFgName::NAME_RED_TULIPS_009F, // 9
    SvFgName::NAME_PINK_TULIPS_00A2, // 10
    SvFgName::NAME_WHITE_TULIPS_00A0, // 11
    SvFgName::NAME_ORANGE_TULIPS_00A5, // 12
    SvFgName::NAME_YELLOW_TULIPS_00A1, // 13
    SvFgName::NAME_YELLOW_TULIPS_00A1, // 14
    SvFgName::NAME_ORANGE_TULIPS_00A5, // 15
    SvFgName::NAME_YELLOW_TULIPS_00A1, // 16
    SvFgName::NAME_YELLOW_TULIPS_00A1, // 17
    SvFgName::NAME_BLACK_TULIPS_00A4, // 18
    SvFgName::NAME_RED_TULIPS_009F, // 19
    SvFgName::NAME_RED_TULIPS_009F, // 20
    SvFgName::NAME_BLACK_TULIPS_00A4, // 21
    SvFgName::NAME_RED_TULIPS_009F, // 22
    SvFgName::NAME_RED_TULIPS_009F, // 23
    SvFgName::NAME_PURPLE_TULIPS_00A3, // 24
    SvFgName::NAME_PURPLE_TULIPS_00A3, // 25
    SvFgName::NAME_PURPLE_TULIPS_00A3, // 26
};
// 0x008661A6
const u16 s_PansiesOfGenotype[27] = {
    SvFgName::NAME_WHITE_PANSIES_00A6, // 0
    SvFgName::NAME_WHITE_PANSIES_00A6, // 1
    SvFgName::NAME_BLUE_PANSIES_00AB, // 2
    SvFgName::NAME_YELLOW_PANSIES_00A7, // 3
    SvFgName::NAME_YELLOW_PANSIES_00A7, // 4
    SvFgName::NAME_BLUE_PANSIES_00AB, // 5
    SvFgName::NAME_YELLOW_PANSIES_00A7, // 6
    SvFgName::NAME_YELLOW_PANSIES_00A7, // 7
    SvFgName::NAME_YELLOW_PANSIES_00A7, // 8
    SvFgName::NAME_RED_PANSIES_00A8, // 9
    SvFgName::NAME_RED_PANSIES_00A8, // 10
    SvFgName::NAME_BLUE_PANSIES_00AB, // 11
    SvFgName::NAME_ORANGE_PANSIES_00AA, // 12
    SvFgName::NAME_ORANGE_PANSIES_00AA, // 13
    SvFgName::NAME_ORANGE_PANSIES_00AA, // 14
    SvFgName::NAME_YELLOW_PANSIES_00A7, // 15
    SvFgName::NAME_YELLOW_PANSIES_00A7, // 16
    SvFgName::NAME_YELLOW_PANSIES_00A7, // 17
    SvFgName::NAME_RED_PANSIES_00A8, // 18
    SvFgName::NAME_RED_PANSIES_00A8, // 19
    SvFgName::NAME_PURPLE_PANSIES_00A9, // 20
    SvFgName::NAME_RED_PANSIES_00A8, // 21
    SvFgName::NAME_RED_PANSIES_00A8, // 22
    SvFgName::NAME_PURPLE_PANSIES_00A9, // 23
    SvFgName::NAME_ORANGE_PANSIES_00AA, // 24
    SvFgName::NAME_ORANGE_PANSIES_00AA, // 25
    SvFgName::NAME_PURPLE_PANSIES_00A9, // 26
};
// 0x008661DC
const u16 s_CosmosOfGenotype[27] = {
    SvFgName::NAME_WHITE_COSMOS_00AC, // 0
    SvFgName::NAME_WHITE_COSMOS_00AC, // 1
    SvFgName::NAME_WHITE_COSMOS_00AC, // 2
    SvFgName::NAME_YELLOW_COSMOS_00AE, // 3
    SvFgName::NAME_YELLOW_COSMOS_00AE, // 4
    SvFgName::NAME_WHITE_COSMOS_00AC, // 5
    SvFgName::NAME_YELLOW_COSMOS_00AE, // 6
    SvFgName::NAME_YELLOW_COSMOS_00AE, // 7
    SvFgName::NAME_YELLOW_COSMOS_00AE, // 8
    SvFgName::NAME_PINK_COSMOS_00AF, // 9
    SvFgName::NAME_PINK_COSMOS_00AF, // 10
    SvFgName::NAME_PINK_COSMOS_00AF, // 11
    SvFgName::NAME_ORANGE_COSMOS_00B0, // 12
    SvFgName::NAME_ORANGE_COSMOS_00B0, // 13
    SvFgName::NAME_PINK_COSMOS_00AF, // 14
    SvFgName::NAME_ORANGE_COSMOS_00B0, // 15
    SvFgName::NAME_ORANGE_COSMOS_00B0, // 16
    SvFgName::NAME_ORANGE_COSMOS_00B0, // 17
    SvFgName::NAME_RED_COSMOS_00AD, // 18
    SvFgName::NAME_RED_COSMOS_00AD, // 19
    SvFgName::NAME_RED_COSMOS_00AD, // 20
    SvFgName::NAME_ORANGE_COSMOS_00B0, // 21
    SvFgName::NAME_ORANGE_COSMOS_00B0, // 22
    SvFgName::NAME_RED_COSMOS_00AD, // 23
    SvFgName::NAME_BLACK_COSMOS_00B1, // 24
    SvFgName::NAME_BLACK_COSMOS_00B1, // 25
    SvFgName::NAME_RED_COSMOS_00AD, // 26
};
// 0x00866212
const u16 s_RosesOfGenotype[81] = {
    SvFgName::NAME_WHITE_ROSES_00B3, // 0
    SvFgName::NAME_WHITE_ROSES_00B3, // 1
    SvFgName::NAME_WHITE_ROSES_00B3, // 2
    SvFgName::NAME_WHITE_ROSES_00B3, // 3
    SvFgName::NAME_WHITE_ROSES_00B3, // 4
    SvFgName::NAME_WHITE_ROSES_00B3, // 5
    SvFgName::NAME_PURPLE_ROSES_00B7, // 6
    SvFgName::NAME_PURPLE_ROSES_00B7, // 7
    SvFgName::NAME_PURPLE_ROSES_00B7, // 8
    SvFgName::NAME_YELLOW_ROSES_00B4, // 9
    SvFgName::NAME_YELLOW_ROSES_00B4, // 10
    SvFgName::NAME_YELLOW_ROSES_00B4, // 11
    SvFgName::NAME_WHITE_ROSES_00B3, // 12
    SvFgName::NAME_WHITE_ROSES_00B3, // 13
    SvFgName::NAME_WHITE_ROSES_00B3, // 14
    SvFgName::NAME_PURPLE_ROSES_00B7, // 15
    SvFgName::NAME_PURPLE_ROSES_00B7, // 16
    SvFgName::NAME_PURPLE_ROSES_00B7, // 17
    SvFgName::NAME_YELLOW_ROSES_00B4, // 18
    SvFgName::NAME_YELLOW_ROSES_00B4, // 19
    SvFgName::NAME_YELLOW_ROSES_00B4, // 20
    SvFgName::NAME_YELLOW_ROSES_00B4, // 21
    SvFgName::NAME_YELLOW_ROSES_00B4, // 22
    SvFgName::NAME_YELLOW_ROSES_00B4, // 23
    SvFgName::NAME_WHITE_ROSES_00B3, // 24
    SvFgName::NAME_WHITE_ROSES_00B3, // 25
    SvFgName::NAME_WHITE_ROSES_00B3, // 26
    SvFgName::NAME_RED_ROSES_00B2, // 27
    SvFgName::NAME_PINK_ROSES_00B5, // 28
    SvFgName::NAME_WHITE_ROSES_00B3, // 29
    SvFgName::NAME_RED_ROSES_00B2, // 30
    SvFgName::NAME_PINK_ROSES_00B5, // 31
    SvFgName::NAME_WHITE_ROSES_00B3, // 32
    SvFgName::NAME_RED_ROSES_00B2, // 33
    SvFgName::NAME_PINK_ROSES_00B5, // 34
    SvFgName::NAME_PURPLE_ROSES_00B7, // 35
    SvFgName::NAME_ORANGE_ROSES_00B6, // 36
    SvFgName::NAME_YELLOW_ROSES_00B4, // 37
    SvFgName::NAME_YELLOW_ROSES_00B4, // 38
    SvFgName::NAME_RED_ROSES_00B2, // 39
    SvFgName::NAME_PINK_ROSES_00B5, // 40
    SvFgName::NAME_WHITE_ROSES_00B3, // 41
    SvFgName::NAME_RED_ROSES_00B2, // 42
    SvFgName::NAME_PINK_ROSES_00B5, // 43
    SvFgName::NAME_PURPLE_ROSES_00B7, // 44
    SvFgName::NAME_ORANGE_ROSES_00B6, // 45
    SvFgName::NAME_YELLOW_ROSES_00B4, // 46
    SvFgName::NAME_YELLOW_ROSES_00B4, // 47
    SvFgName::NAME_ORANGE_ROSES_00B6, // 48
    SvFgName::NAME_YELLOW_ROSES_00B4, // 49
    SvFgName::NAME_YELLOW_ROSES_00B4, // 50
    SvFgName::NAME_RED_ROSES_00B2, // 51
    SvFgName::NAME_PINK_ROSES_00B5, // 52
    SvFgName::NAME_WHITE_ROSES_00B3, // 53
    SvFgName::NAME_BLACK_ROSES_00B8, // 54
    SvFgName::NAME_RED_ROSES_00B2, // 55
    SvFgName::NAME_PINK_ROSES_00B5, // 56
    SvFgName::NAME_BLACK_ROSES_00B8, // 57
    SvFgName::NAME_RED_ROSES_00B2, // 58
    SvFgName::NAME_PINK_ROSES_00B5, // 59
    SvFgName::NAME_BLACK_ROSES_00B8, // 60
    SvFgName::NAME_RED_ROSES_00B2, // 61
    SvFgName::NAME_PINK_ROSES_00B5, // 62
    SvFgName::NAME_ORANGE_ROSES_00B6, // 63
    SvFgName::NAME_ORANGE_ROSES_00B6, // 64
    SvFgName::NAME_YELLOW_ROSES_00B4, // 65
    SvFgName::NAME_RED_ROSES_00B2, // 66
    SvFgName::NAME_RED_ROSES_00B2, // 67
    SvFgName::NAME_WHITE_ROSES_00B3, // 68
    SvFgName::NAME_BLACK_ROSES_00B8, // 69
    SvFgName::NAME_RED_ROSES_00B2, // 70
    SvFgName::NAME_PURPLE_ROSES_00B7, // 71
    SvFgName::NAME_ORANGE_ROSES_00B6, // 72
    SvFgName::NAME_ORANGE_ROSES_00B6, // 73
    SvFgName::NAME_YELLOW_ROSES_00B4, // 74
    SvFgName::NAME_ORANGE_ROSES_00B6, // 75
    SvFgName::NAME_ORANGE_ROSES_00B6, // 76
    SvFgName::NAME_YELLOW_ROSES_00B4, // 77
    SvFgName::NAME_BLUE_ROSES_00B9, // 78
    SvFgName::NAME_RED_ROSES_00B2, // 79
    SvFgName::NAME_WHITE_ROSES_00B3, // 80
};
// 0x008662B4
const u16 s_CarnationsOfGenotype[9] = {
    SvFgName::NAME_WHITE_CARNATIONS_00BD, // 0
    SvFgName::NAME_WHITE_CARNATIONS_00BD, // 1
    SvFgName::NAME_WHITE_CARNATIONS_00BD, // 2
    SvFgName::NAME_PINK_CARNATIONS_00BC, // 3
    SvFgName::NAME_PINK_CARNATIONS_00BC, // 4
    SvFgName::NAME_PINK_CARNATIONS_00BC, // 5
    SvFgName::NAME_RED_CARNATIONS_00BB, // 6
    SvFgName::NAME_RED_CARNATIONS_00BB, // 7
    SvFgName::NAME_RED_CARNATIONS_00BB, // 8
};
// 0x008662C6
const u16 s_LiliesOfGenotype[27] = {
    SvFgName::NAME_WHITE_LILIES_00BE, // 0
    SvFgName::NAME_WHITE_LILIES_00BE, // 1
    SvFgName::NAME_WHITE_LILIES_00BE, // 2
    SvFgName::NAME_YELLOW_LILIES_00BF, // 3
    SvFgName::NAME_WHITE_LILIES_00BE, // 4
    SvFgName::NAME_WHITE_LILIES_00BE, // 5
    SvFgName::NAME_YELLOW_LILIES_00BF, // 6
    SvFgName::NAME_YELLOW_LILIES_00BF, // 7
    SvFgName::NAME_WHITE_LILIES_00BE, // 8
    SvFgName::NAME_RED_LILIES_00C0, // 9
    SvFgName::NAME_PINK_LILIES_00C2, // 10
    SvFgName::NAME_WHITE_LILIES_00BE, // 11
    SvFgName::NAME_ORANGE_LILIES_00C1, // 12
    SvFgName::NAME_YELLOW_LILIES_00BF, // 13
    SvFgName::NAME_YELLOW_LILIES_00BF, // 14
    SvFgName::NAME_ORANGE_LILIES_00C1, // 15
    SvFgName::NAME_YELLOW_LILIES_00BF, // 16
    SvFgName::NAME_YELLOW_LILIES_00BF, // 17
    SvFgName::NAME_BLACK_LILIES_00C3, // 18
    SvFgName::NAME_RED_LILIES_00C0, // 19
    SvFgName::NAME_PINK_LILIES_00C2, // 20
    SvFgName::NAME_BLACK_LILIES_00C3, // 21
    SvFgName::NAME_RED_LILIES_00C0, // 22
    SvFgName::NAME_PINK_LILIES_00C2, // 23
    SvFgName::NAME_ORANGE_LILIES_00C1, // 24
    SvFgName::NAME_ORANGE_LILIES_00C1, // 25
    SvFgName::NAME_WHITE_LILIES_00BE, // 26
};
// 0x008662FC
const u16 s_VioletsOfGenotype[27] = {
    SvFgName::NAME_WHITE_VIOLETS_00C6, // 0
    SvFgName::NAME_WHITE_VIOLETS_00C6, // 1
    SvFgName::NAME_WHITE_VIOLETS_00C6, // 2
    SvFgName::NAME_PURPLE_VIOLETS_00C4, // 3
    SvFgName::NAME_BLUE_VIOLETS_00C5, // 4
    SvFgName::NAME_WHITE_VIOLETS_00C6, // 5
    SvFgName::NAME_PURPLE_VIOLETS_00C4, // 6
    SvFgName::NAME_PURPLE_VIOLETS_00C4, // 7
    SvFgName::NAME_BLUE_VIOLETS_00C5, // 8
    SvFgName::NAME_YELLOW_VIOLETS_00C7, // 9
    SvFgName::NAME_WHITE_VIOLETS_00C6, // 10
    SvFgName::NAME_WHITE_VIOLETS_00C6, // 11
    SvFgName::NAME_PURPLE_VIOLETS_00C4, // 12
    SvFgName::NAME_BLUE_VIOLETS_00C5, // 13
    SvFgName::NAME_BLUE_VIOLETS_00C5, // 14
    SvFgName::NAME_PURPLE_VIOLETS_00C4, // 15
    SvFgName::NAME_PURPLE_VIOLETS_00C4, // 16
    SvFgName::NAME_BLUE_VIOLETS_00C5, // 17
    SvFgName::NAME_YELLOW_VIOLETS_00C7, // 18
    SvFgName::NAME_YELLOW_VIOLETS_00C7, // 19
    SvFgName::NAME_WHITE_VIOLETS_00C6, // 20
    SvFgName::NAME_PURPLE_VIOLETS_00C4, // 21
    SvFgName::NAME_BLUE_VIOLETS_00C5, // 22
    SvFgName::NAME_BLUE_VIOLETS_00C5, // 23
    SvFgName::NAME_PURPLE_VIOLETS_00C4, // 24
    SvFgName::NAME_PURPLE_VIOLETS_00C4, // 25
    SvFgName::NAME_BLUE_VIOLETS_00C5, // 26
};
// 0x00866332
const u16 s_TulipGenes[7] = {
    0x31, 0x01, 0x0C, 0x11, 0x3F, 0x30, 0x1C,
};
// 0x00866340
const u16 s_PansyGenes[6] = {
    0x01, 0x0C, 0x30, 0x3F, 0x3D, 0x03,
};
// 0x0086634C
const u16 s_CosmosGenes[6] = {
    0x01, 0x30, 0x0D, 0x10, 0x15, 0x3C,
};
// 0x00866358
const u16 s_RoseGenes[8] = {
    0xC1, 0x04, 0x30, 0xCF, 0xF0, 0x0C, 0xCC, 0xFC,
};
// 0x00866368
const u16 s_LilyGenes[6] = {
    0x03, 0x0C, 0x31, 0x14, 0x11, 0x34,
};

// the crosses of one gene: index = dosage of parent A + 3 * dosage of parent B
// 0x009538C8
const u8* s_Crosses[GENE_CROSS_NUM] = {
    s_CrossNone,
    s_CrossHalf,
    s_CrossAll,
    s_CrossHalf,
    s_CrossHetHet,
    s_CrossHetHom,
    s_CrossAll,
    s_CrossHetHom,
    s_CrossHomHom,
};

} // namespace flower
