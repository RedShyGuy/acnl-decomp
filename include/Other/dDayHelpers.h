#pragma once

// Helpers that the day change of the town calls, spread over the binary (src/Other/dDayHelpers.cpp; names are ours unless
// noted). Functions that are only declared here are game code of other files that is not decompiled yet.

#include "decomp.h"
#include "Sv/dSvFgName.h"

namespace nn {
namespace fnd {
struct DateTimeParameters;
} // namespace fnd
} // namespace nn
namespace netgame {
class NpcInfo;
} // namespace netgame
namespace ssys {
namespace ma {
class FileData;
} // namespace ma
} // namespace ssys
struct SvPlayer;
struct SvPlayerInventory;

namespace item {
// the parameter files of the items, loaded by the loader 0x00535F00.. (not decompiled yet): romfs Item/Param/Item.bin
// (ParamItemEntry), Kind.bin (KindParamEntry) and Outfit.bin (OutfitParam)
extern ssys::ma::FileData g_ItemParamFile;
extern ssys::ma::FileData g_KindParamFile;
extern ssys::ma::FileData g_OutfitParamFile;
// the number of entries of Item.bin (the usual items from USUAL_BEGIN on)
const u32 PARAM_ITEM_NUM = 0x172B;
// the number of kinds (item::Kind)
const u32 KIND_NUM = 155;
} // namespace item



// (game code of the player at the day change, not decompiled yet; meaning unknown) called for each player with a valid
// personal id (index: its number 0..3), after Func6BD5A8 (Sv/dSvPlayer.h)
void Func1187E4(SvPlayer* player, s32 days, const nn::fnd::DateTimeParameters* today, u32 index); // 0x001187E4 (Thumb)

namespace item {
struct ParamItemEntry;
} // namespace item
// (a copy in the shared area, in src/Other/dDayHelpers2.cpp) the item has a furniture actor (ParamItemEntry::ftr 1..85) of the type 2
// or 3 of ParamItemEntry::type (bits 4..7; Func7493C4: it can carry items on top)
bool Func749354(const item::ParamItemEntry* entry); // 0x00749354
struct SvNpcRef;

struct SvNpc;
#include "sead/seadCheckedArray.h"
// (names are ours) how well two villagers get along: the value of their races (128 a good pair, 64 the same race or a
// fair pair, 0 a bad pair, 32 otherwise; 0 for an invalid race) and the sum of the values of their personalities,
// the elements of their star signs and their races (0 if one of them is not set)
u32 GetRaceCompatibility(u32 race, u32 other); // 0x0051FF20

struct SvPlayerMannequins;
struct SvMannequin;
// (name is ours; only ModuleFtr calls it) the mannequin of the index of the host in a game with others, else of the
// current player (like AcFtrMannequin::GetMannequin; falls into SvPlayerMannequins::Get)
SvMannequin* GetHostMannequin(u32 index); // 0x002A7720
// (names are ours; the flags of the mannequins are SvPlayerMannequins::letterFlags: bit i = mannequin i of the
// table 0x0095D024)
// a letter "Mail_SP_Museum" with the mannequin is sent to the first player for each flag (the flag is cleared when it
// was sent)
void SendMannequinLetters(SvPlayerMannequins* mannequins); // 0x002A783C (name is ours)

// (game globals cleared by Func1ADB80; meanings unknown, names after the addresses) four villagers (0x00177FF0 uses
// them too), two s32 per entry and a byte
extern sead::CheckedArray<SvNpc, 4> g_UnknownA197D8;
extern sead::CheckedArray<s32, 4> g_UnknownA22C38;
extern sead::CheckedArray<s32, 4> g_UnknownA22C48;
extern u8 g_Unknown9545F1;
// (name after the address) FLAG_HAS_ROOM of the last SaveBlock::BuildFromKeptVillager (read by Func1ADB70)
extern s8 g_Unknown9545F0;

struct SvFgNameSet;
