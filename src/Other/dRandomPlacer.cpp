#include "Other/dRandomPlacer.h"

#include "Bs/dBsGrowUp.h"
#include "fgobj/fgobj_Extern.h"
#include "field/dAcreInfo.h"
#include "field/dField.h"
#include "field/field_Extern.h"
#include "stage/stage_Api.h"
#include "netgame/netgame_Api.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvTown.h"

// The ARM part of the growth helpers (names are ours unless noted).

// 0x00953BAC
u8 BsGrowUp::s_Unknown953BAC;
// 0x00953BAD
FieldName BsGrowUp::s_CurrentField;
// 0x00953BB0
s32 BsGrowUp::s_ShellBlockNum;
// 0x00953BB4
sead::Heap* BsGrowUp::s_pHeap;
// 0x00A15898
RandomPlacer g_ShellPlacer;

// 0x005CFE8C (name is ours)
AcreInfo::AcreInfo(s32 blockX, s32 blockZ, FieldName field)
{
    bg = NULL;
    acre = BG_NAME_NONE;
    kind = KIND_NONE;
    kind2 = KIND2_NONE;
    Field* f = stage::GetField(field);
    if (f == NULL) {
        return;
    }
    bg = f->GetBg(blockX, blockZ);
    if (bg == NULL) {
        return;
    }
    acre = bg->GetName();
    if (acre < BG_NAME_NUM) {
        kind = Func6060E8(acre);
        kind2 = Func6060F8(acre);
    }
}

// 0x002FF210 (name is ours)
SvFgBlock* SvTownDataUnk1CA92::GetItemBlock(s32 x, s32 z)
{
    if (x < 2 && z < 2) {
        return &islandItems[z * 2 + x];
    }
    return NULL;
}

// 0x002FF8AC (name is ours)
bool IsShellBlock(s32 blockX, s32 blockZ, FieldName field)
{
    // the kinds 2 of the beach acres (the fourth byte only fills the word)
    const u8 kinds2[4] = {11, 12, 13, 0xFF};
    const AcreInfo info(blockX, blockZ, field);
    bool result = false;
    if (kinds2[0] == info.kind2) {
        result = true;
    }
    if (kinds2[1] == info.kind2) {
        result = true;
    }
    if (kinds2[2] == info.kind2) {
        result = true;
    }
    if (info.kind == 40 || info.kind == 36) {
        result = true;
    }
    return result;
}

// 0x002FC1A4 (name is ours)
u8 GetTownStateOrDefault()
{
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return 10;
    }
    return g_PlayerWork.own.pPlayer != NULL ? g_Unk954F88 : 11;
}

namespace {
// 0x008668E0
const u32 s_ShellTable7[10] = {0, 0, 3, 8, 13, 16, 31, 56, 96, 100};
// 0x00866908
const u32 s_ShellTableDefault[10] = {2, 5, 10, 20, 30, 35, 45, 65, 95, 100};
// 0x00866930
const u32 s_ShellTable6[10] = {5, 15, 25, 35, 45, 55, 65, 75, 90, 100};
} // namespace

// 0x00953C08
const u32* const g_ShellTables[3] = {s_ShellTable7, s_ShellTableDefault, s_ShellTable6};

// 0x002FCF34 (name is ours)
bool IsBreedingFlowerFgKind(u8 fgKind)
{
    return fgKind == SvFgName::FG_KIND_TULIP || fgKind == SvFgName::FG_KIND_PANSY || fgKind == SvFgName::FG_KIND_COSMOS ||
           fgKind == SvFgName::FG_KIND_ROSE || fgKind == SvFgName::FG_KIND_LILY || fgKind == SvFgName::FG_KIND_VIOLET ||
           fgKind == SvFgName::FG_KIND_CARNATION;
}
