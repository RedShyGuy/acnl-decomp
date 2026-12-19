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

// the number of the places of a category of the items of Leif's shop at its level (the tables 0x00890468.. of five
// bytes; copies in the shared area): furniture of item::GROUP_UNKNOWN_28 / GROUP_AXE_AND_WATERING_CAN / seedlings /
// bushes / flower bags / fertilizer
u8 GetLeifItemNum890468(const SvLeifShop* shop); // 0x0071D1EC
u8 GetLeifItemNum89046D(const SvLeifShop* shop); // 0x0071D2C4
u8 GetLeifItemNum890472(const SvLeifShop* shop); // 0x0071D200
u8 GetLeifItemNum89047C(const SvLeifShop* shop); // 0x0071CFE8
u8 GetLeifItemNum890481(const SvLeifShop* shop); // 0x0071CFFC
u8 GetLeifItemNum890486(const SvLeifShop* shop); // 0x0071D064

// (a copy in the shared area, of an inline function of the shop of Kicks) the unlock status is 2 and unk_0x4 is not
// above 0 (the condition for Shampoodle, Func10B444)
bool Func71178C(const SvKicksShop* kicks); // 0x0071178C
bool IsKicksShopOpen(); // 0x007117B0
bool IsLeifShopOpen(const SvLeifShop* shop); // 0x00711B1C
s32 Func71D078(const SvLeifShop* shop); // 0x0071D078
s32 CountLeifShopItems(const SvLeifShop* shop); // 0x0071D214

// (game code of the museum, not decompiled yet; copies in the shared area) the number of the donated pictures (kind
// 84, 25 items) and sculptures (kind 88, 8 items) / everything is donated (art and fish complete, all 72 insects and all
// 67 fossils)
u32 CountDonatedArt(const SvMuseum* museum); // 0x0076E3C0
bool IsMuseumComplete(const SvMuseum* museum); // 0x0076D768

// (name after the address; in dDayHelpers2.cpp) the seconds from a time to now (the second argument is the wrap flag of
// time::GetDifferenceInSeconds, 1 at the only caller)
s64 Func75A580(const SvTime* time, u32 a); // 0x0075A580
// (Thumb, in another part) a villager (index into npcs) offers an item for Re-Tail; false: none
bool Func111114(SvNpc* npcs, s32* villager, SvFgName* item); // 0x00111114

// the letters of the Happy Home Academy to the players (the first letter when SvPlayerFlags::unk_0x12_4 is set and
// unk_0x12_5 not (only on a day change; it also sets SvTownFlags::hhsStandUnlocked), the second when unk_0x13_1 is set
// and the day changes during play); the shop is not used
void SendHappyHomeAcademyLetters(SvNooksHomesShop* shop, s32 days); // 0x0010B72C (Thumb)

// the painting of Redd that a player bought (the word 0 of the letter Mail_SP_Tsunekichi; Func10A83C sets it)
extern SvFgName g_ReddLetterItem;
// the callback of that letter: the word 0 is the name of g_ReddLetterItem
void SetReddLetterItemWord(script::Phrase* phrase); // 0x0024E63C
