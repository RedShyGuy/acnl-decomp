#pragma once

// The daily parts of the shops of the town (SvTownShops::UpdateStock / UpdateDay and the clear functions of the shop
// parts, declared in Sv/dSvTown.h). All names are ours. The original passes the address of the shop part
// (SvAbleSistersShop, SvLabelleShop, SvLeifShop, ...).

#include "decomp.h"
#include "Other/dHelpers30.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvTown.h"

struct SvKicksShop;

// (module function, name is ours) the shop of the Able Sisters (AcNpcSpShopKinuyo) shows item in the place index at the
// unit x, z (stored in a table of the module with the state 2)
void RequestAbleSistersItem(u32 index, SvFgName item, s32 x, s32 z); // ModuleShop.cro +0x00D6A0 (import thunk 0x0014FE58)
struct SvMuseum;
struct SvNpc;
namespace script {
class Phrase;
}


bool IsKicksShopOpen(); // 0x007117B0
s32 CountLeifShopItems(const SvLeifShop* shop); // 0x0071D214

// (game code of the museum, not decompiled yet; copies in the shared area) the number of the donated pictures (kind
// 84, 25 items) and sculptures (kind 88, 8 items) / everything is donated (art and fish complete, all 72 insects and all
// 67 fossils)
u32 CountDonatedArt(const SvMuseum* museum); // 0x0076E3C0
bool IsMuseumComplete(const SvMuseum* museum); // 0x0076D768



// the painting of Redd that a player bought (the word 0 of the letter Mail_SP_Tsunekichi; Func10A83C sets it)
extern SvFgName g_ReddLetterItem;
// the callback of that letter: the word 0 is the name of g_ReddLetterItem
void SetReddLetterItemWord(script::Phrase* phrase); // 0x0024E63C
