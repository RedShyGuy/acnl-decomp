#pragma once

// The genes of the flowers (game code 0x001BA044..0x001BA34C; names are ours). The genes of a flower field object are the
// low byte of its SvFgName flags: four genes of two bits each (bits 0-1, 2-3, 4-5, 6-7). A gene has the dosage 0
// (0b00), 1 (heterozygous, 0b01 or 0b10) or 2 (0b11). The colour of a flower kind comes from the dosages of its first
// two (carnations), three or four (roses) genes, read as a number in base 3 (the genotype index).

#include "decomp.h"

namespace flower {

// the number of crosses of one gene (dosage 0..2 of both parents)
static const u32 GENE_CROSS_NUM = 9;

// the children of one gene: the four outcomes of a cross (each child gene is one of them at random)
extern const u8 s_CrossNone[4];
extern const u8 s_CrossHalf[4];
extern const u8 s_CrossAll[4];
extern const u8 s_CrossHetHet[4];
extern const u8 s_CrossHetHom[4];
extern const u8 s_CrossHomHom[4];
extern const u8* s_Crosses[GENE_CROSS_NUM];

// the flower names of each genotype index (3^n entries)
extern const u16 s_TulipsOfGenotype[27];
extern const u16 s_PansiesOfGenotype[27];
extern const u16 s_CosmosOfGenotype[27];
extern const u16 s_RosesOfGenotype[81];
extern const u16 s_CarnationsOfGenotype[9];
extern const u16 s_LiliesOfGenotype[27];
extern const u16 s_VioletsOfGenotype[27];

// the genes of each flower name of a kind (index = name - first name of the kind)
extern const u16 s_TulipGenes[7];
extern const u16 s_PansyGenes[6];
extern const u16 s_CosmosGenes[6];
extern const u16 s_RoseGenes[8];
extern const u16 s_CarnationGenes[3];
extern const u16 s_LilyGenes[6];
extern const u16 s_VioletGenes[4];

} // namespace flower

// the flower name of a kind (SvFgName::FgKind) with the given genes (NAME_RED_TULIPS_009F for other kinds)
u16 GetFlowerOfGenes(u8 fgKind, u8 genes); // 0x001BA0A0
// the genes of a flower name of a kind (0 for other names)
u16 GetLilyGenes(u16 name); // 0x001BA1F0
u16 GetRoseGenes(u16 name); // 0x001BA210
u16 GetPansyGenes(u16 name); // 0x001BA230
u16 GetTulipGenes(u16 name); // 0x001BA250
u16 GetCosmosGenes(u16 name); // 0x001BA270
u16 GetVioletGenes(u16 name); // 0x001BA290
u16 GetCarnationGenes(u16 name); // 0x001BA2B0
// the genes of a child of two flowers: each gene from a random outcome of the cross of the parents' genes
u16 BreedFlowerGenes(u8 genesA, u8 genesB); // 0x001BA2D0
