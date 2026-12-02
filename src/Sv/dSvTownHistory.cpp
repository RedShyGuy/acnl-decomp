#include "Sv/dSvTown.h"

#include "stage/stage_Extern.h"

// 0x0089098C
const SvTownHistory::StructureKind SvTownHistory::s_StructureKinds[STRUCTURE_KIND_NUM] = {
    {STRUCTURE_POLICE_STATION_MODERN, KIND_POLICE_STATION},
    {STRUCTURE_POLICE_STATION_CLASSIC, KIND_POLICE_STATION},
    {STRUCTURE_CAFE, KIND_ROOST},
    {STRUCTURE_RESET_CENTER, KIND_RESET_CENTER},
    {STRUCTURE_FORTUNE_SHOP, KIND_FORTUNE_TELLER},
    {STRUCTURE_DREAM_SUITE, KIND_DREAM_SUITE},
    {STRUCTURE_CLUB_LOL, KIND_CLUB_LOL},
    {STRUCTURE_MUSEUM, KIND_MUSEUM_2F},
    {STRUCTURE_NOOKLING_STORES, KIND_TT_MART},
    {STRUCTURE_GARDENING_STORE, KIND_GARDEN_SHOP},
    {STRUCTURE_KICKS, KIND_KICKS},
    {STRUCTURE_SHAMPOODLE, KIND_SHAMPOODLE},
    {STRUCTURE_CAMPSITE, KIND_CAMPSITE},
    {STRUCTURE_ILLUMINATED_TREE, KIND_ILLUMINATED_TREE},
    {STRUCTURE_WINDMILL, KIND_WINDMILL},
    {STRUCTURE_LIGHTHOUSE, KIND_LIGHTHOUSE},
    {STRUCTURE_TOWER, KIND_TOWER},
    {STRUCTURE_FLOWER_CLOCK, KIND_FLOWER_CLOCK},
};

// 0x0070CDF8 (name is ours)
const SvTownHistory::Entry* SvTownHistory::GetEntry(s32 index) const
{
    if (index < count) {
        return &entries[index];
    }
    return NULL;
}

// 0x0070CDA8 (name is ours)
u8 SvTownHistory::GetStructureOfKind(s8 kind) const
{
    for (u32 i = 0; i < STRUCTURE_KIND_NUM; i++) {
        if (s_StructureKinds[i].kind == kind) {
            return s_StructureKinds[i].structure;
        }
    }
    return STRUCTURE_EMPTY_SPACE;
}
