#include "Sv/dFlowerGenes.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvFgNameExtern.h"
#include "Other/dHelpers2F.h"
#include "Item/item_Api.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvTownFlags.h"
#include "field/dFieldGrowth.h"
#include "Ac/dAcNpcNml_TalkRcpt.h"

namespace {

// the dosage (0..2) of the gene in the low two bits
inline u32 GetDosage(u32 genes)
{
    return (genes & 1) + ((genes & 2) >> 1);
}

// 0x001BA044 (name is ours)
// the genotype index of the genes: the dosages of the four genes as a number in base 3 (gene 0 lowest)
u32 GetGenotypeIndex(u32 genes)
{
    return GetDosage(genes >> 6) * 27 + GetDosage(genes >> 4) * 9 + GetDosage(genes >> 2) * 3 + GetDosage(genes);
}

} // namespace

// 0x001BA0A0 (name is ours)
u16 GetFlowerOfGenes(u8 fgKind, u8 genes)
{
    u32 index;
    switch (fgKind) {
    case SvFgName::FG_KIND_TULIP:
        index = GetGenotypeIndex(genes);
        if (index < 27) {
            return flower::s_TulipsOfGenotype[index];
        }
        break;
    case SvFgName::FG_KIND_PANSY:
        index = GetGenotypeIndex(genes);
        return index < 27 ? flower::s_PansiesOfGenotype[index] : static_cast<u16>(SvFgName::NAME_WHITE_PANSIES_00A6);
    case SvFgName::FG_KIND_COSMOS:
        index = GetGenotypeIndex(genes);
        return index < 27 ? flower::s_CosmosOfGenotype[index] : static_cast<u16>(SvFgName::NAME_WHITE_COSMOS_00AC);
    case SvFgName::FG_KIND_ROSE:
        index = GetGenotypeIndex(genes);
        return index < 81 ? flower::s_RosesOfGenotype[index] : static_cast<u16>(SvFgName::NAME_RED_ROSES_00B2);
    case SvFgName::FG_KIND_CARNATION:
        index = GetGenotypeIndex(genes);
        return index < 9 ? flower::s_CarnationsOfGenotype[index] : static_cast<u16>(SvFgName::NAME_RED_CARNATIONS_00BB);
    case SvFgName::FG_KIND_LILY:
        index = GetGenotypeIndex(genes);
        return index < 27 ? flower::s_LiliesOfGenotype[index] : static_cast<u16>(SvFgName::NAME_WHITE_LILIES_00BE);
    case SvFgName::FG_KIND_VIOLET:
        index = GetGenotypeIndex(genes);
        return index < 27 ? flower::s_VioletsOfGenotype[index] : static_cast<u16>(SvFgName::NAME_PURPLE_VIOLETS_00C4);
    default:
        break;
    }
    return SvFgName::NAME_RED_TULIPS_009F;
}

// 0x001BA1F0 (name is ours)
u16 GetLilyGenes(u16 name)
{
    const u32 index = name - SvFgName::NAME_WHITE_LILIES_00BE;
    if (index >= 6) {
        return 0;
    }
    return flower::s_LilyGenes[index];
}

// 0x001BA210 (name is ours)
u16 GetRoseGenes(u16 name)
{
    const u32 index = name - SvFgName::NAME_RED_ROSES_00B2;
    if (index >= 8) {
        return 0;
    }
    return flower::s_RoseGenes[index];
}

// 0x001BA230 (name is ours)
u16 GetPansyGenes(u16 name)
{
    const u32 index = name - SvFgName::NAME_WHITE_PANSIES_00A6;
    if (index >= 6) {
        return 0;
    }
    return flower::s_PansyGenes[index];
}

// 0x001BA250 (name is ours)
u16 GetTulipGenes(u16 name)
{
    const u32 index = name - SvFgName::NAME_RED_TULIPS_009F;
    if (index >= 7) {
        return 0;
    }
    return flower::s_TulipGenes[index];
}

// 0x001BA270 (name is ours)
u16 GetCosmosGenes(u16 name)
{
    const u32 index = name - SvFgName::NAME_WHITE_COSMOS_00AC;
    if (index >= 6) {
        return 0;
    }
    return flower::s_CosmosGenes[index];
}

// 0x001BA290 (name is ours)
u16 GetVioletGenes(u16 name)
{
    const u32 index = name - SvFgName::NAME_PURPLE_VIOLETS_00C4;
    if (index >= 4) {
        return 0;
    }
    return flower::s_VioletGenes[index];
}

// 0x001BA2B0 (name is ours)
u16 GetCarnationGenes(u16 name)
{
    const u32 index = name - SvFgName::NAME_RED_CARNATIONS_00BB;
    if (index >= 3) {
        return 0;
    }
    return flower::s_CarnationGenes[index];
}

// 0x001BA2D0 (name is ours)
u16 BreedFlowerGenes(u8 genesA, u8 genesB)
{
    u16 genes = 0;
    u16 shift = 0;
    u32 i = 0;
    while (i < 4) {
        const u32 shiftedA = genesA >> shift;
        const u32 cross = GetDosage(shiftedA) + GetDosage(genesB >> shift) * 3;
        genes |= flower::s_Crosses[cross][Func2FC2EC(4)] << shift;
        shift += 2;
        i++;
    }
    return genes;
}

// 0x002FA3D8 (name is ours)
void InitFurnitureFlowerGenes(SvFgName* shirt)
{
    // (the items from the fifth one: SvNpc::furniture[0..13])
    for (u32 i = 5; i < 5 + 14; i++) {
        SvFgName item = shirt[i];
        item.InitFlowerGenes();
        shirt[i] = item;
    }
}

// 0x00314AF4 (name is ours)
const u16* GetBaseColorFlowers()
{
    return SvFgName::s_BaseColorFlowers;
}
