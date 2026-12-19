#pragma once

#include "decomp.h"
#include "nn/fnd/fnd_DateTime.h"
#include "Other/dRandomPlacer.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvFgName.h"

// Parts of the day change of the town (Thumb, 0x00114954..0x0011B008, and their ARM helpers; all names are ours): the fruit
// trees of a new town, a block column of a RandomPlacer, the shell blocks, the worn grass and the rooms of the player
// houses at the day change (UpdateGrassAndHouseRoomsDay in Sv/dSvDayChange.h) and helpers of the villagers (SvNpc).

struct FgDataItem;
struct FieldGrass;
struct SvAcreGrass;
struct SvFgBlock;
struct SvMail;
struct SvNpc;
struct SvPersonalId;
struct SvPlayerHouse;
struct SvPlayerHouseList;
struct SvTownDayInfo;
struct SvTownMap;
namespace script {
class MailChecker;
}

// --- the fruit trees of a new town (PlaceNewTownFruitTrees in Sv/dSvDayChange.h) ---

// the argument of Func105FC8 (the trees of the town)
struct NewTownTreeArg {
    /* 0x0 */ SvFgName tree;     // the fruit tree of the town
    /* 0x4 */ u8 count;          // the trees replaced so far
    /* 0x5 */ u8 specialIndex;   // GetRandom(8): at this count Func105FC8 does something else (0x003031EC)
};
// the argument of Func106286 (the trees of the island)
struct NewIslandTreeArg {
    /* 0x0 */ SvFgName tree; // a tropical fruit tree (s_IslandFruitTrees)
    /* 0x4 */ bool flag;     // GetRandom(100) < 50
};
// the tropical fruit trees of the island (one is picked at random)
extern const u16 s_IslandFruitTrees[4];

// (Thumb, in another part) the item functions (FieldItemFunc) of PlaceNewTownFruitTrees: a grown tree of the town / of the island
// becomes the fruit tree of the argument
void Func105FC8(SvFgName* item, void* arg, SvFgBlock* block, s32 x, s32 z, s32 blockX, s32 blockZ); // 0x00105FC8 (Thumb, in another part)
void Func106286(SvFgName* item, void* arg, SvFgBlock* block, s32 x, s32 z, s32 blockX, s32 blockZ); // 0x00106286 (Thumb, in another part)

// --- RandomPlacer helpers of UpdateFieldDay ---

// like RandomPlacer::DoRandom for the bits of one block column (0..4) only: counts them, then calls the function for at
// most maxCount random ones (the index of the turn in usual->currentIndex); should become a member of RandomPlacer
void DoRandomInBlockColumn(RandomPlacer* placer, RandomPlacer::Func func, RandomPlacerUsual* usual, u32 maxCount,
                           u32 column); // 0x00114E90 (Thumb)
// a random block of RandomPlacerUsual::isShellBlock (false if there is none)
bool PickRandomShellBlock(RandomPlacerUsual* usual, s32* blockX, s32* blockZ); // 0x00116C24 (Thumb)

// --- the grass and the player houses at the day change (UpdateGrassAndHouseRoomsDay) ---

// the median of the worn grass counters of today (SvAcreGrass) of the 20 acres of the town (a counting sort in two
// arrays of the work heap; 0 without the work heap)
u32 GetMedianGrassWear(); // 0x004DCF30
// it rained yesterday (the snow of the day) in a season part with snow cover: it snowed
bool HasSnowedYesterday(const nn::fnd::DateTimeParameters* date); // 0x0016924C
// the pixels of the grass of the town; should become a member of FieldGrass
u8* GetFieldGrassData(FieldGrass* grass); // 0x00614384
// (ARM) the day change of the four player houses (Func10A1A0 for each)
void UpdatePlayerHousesDay(SvPlayerHouseList* houses, s32 days); // 0x002EC39C
// (Thumb, in another part) the day change of a player house
// (Thumb, src/Sv/dSvDayChangeBThumb.cpp) the day change of a player house: Func10BA08 and the six rooms (Func10B9AC);
// a finished upgrade unlocks the secret storage (unk_0x7_6 without unk_0x7_7); with the loan repaid (and not
// bit 7 of unk_0x11_4) a built room 1 with one of the rooms 2..5 or a size above 2 sets unk_0x30_5; then the cockroaches
// (none in the own house when the town flag unk_0xE_0 is set)
void Func10A1A0(SvPlayerHouse* house, u32 player, s32 days); // 0x0010A1A0 (Thumb)
struct SvRoom;
struct SvCockroachData;
// (Thumb, in another part, not written; names after the address) the day change of the exterior of a house / of a room
void Func10BA08(SvPlayerHouse* house, u32 player, s32 days); // 0x0010BA08 (Thumb)
void Func10B9AC(SvRoom* room, u32 player, u32 index, s32 days); // 0x0010B9AC (Thumb)
// (ARM, in another part, not written; through the veneer 0x00305450) SvRoom::flags.roomSize
u8 Func7210A0(const SvRoom* room); // 0x007210A0
struct SvPlayerFlags;
// (ARM, not written; names after the fields) setters of SvPlayerFlags (isSet != 0)
void SetPlayerFlagsUnlockedSecretStorage(SvPlayerFlags* flags, u32 isSet); // 0x001E1E20
void SetPlayerFlagsHouseUpgradeFinished(SvPlayerFlags* flags, u32 isSet); // 0x00305204
void SetPlayerFlagsUnk_0x30_5(SvPlayerFlags* flags, u32 isSet); // 0x001E20F8
// (ARM, not written) the day change of the cockroaches of a house
void Func1DEE3C(SvCockroachData* data, u32 player, s32 days, SvPlayerHouse* house); // 0x001DEE3C
// (ARM, not written; 0x31.. area) a room of a player house was built (the field of the room is set up from the
// main room)
void Func318104(u32 room, u32 player); // 0x00318104

// --- the villagers ---

// (Func319650 and Func3196E0 are declared in Other/dDayHelpers.h)

// the offsets (x, z) by the orientation 0..3 of the slot items on an item that holds them (Func1199C4, Func11AC64): with
// the place kind 1 the first / second item on it (A, B), with the place kind 2 likewise (the default case uses 1B and 2A)
extern const s8 s_RoomSlotOffsets1A[4][2];
extern const s8 s_RoomSlotOffsets1B[4][2];
extern const s8 s_RoomSlotOffsets2A[4][2];
extern const s8 s_RoomSlotOffsets2B[4][2];

// (Thumb, not written) the number of the ten villagers whose reference is set (Func302050)
s32 Func118C8C(const SvNpc* npcs); // 0x00118C8C (Thumb)
// an event (event::IsEventDay2) is today or tomorrow (no callers in code.bin)
bool IsEventTodayOrTomorrow(); // 0x0011941C (Thumb)
// the item is one of the ten furniture items (Func30B5A8) of the villager or of its four slots (Func31082C; then the
// result of Func11AC64 for the slot); no callers in code.bin
bool HasNpcItem(SvNpc* npc, const SvFgName* item); // 0x00119950 (Thumb)
// the index 0..15 of the item in the list Func310880 of the villager, -1 if not there or empty (no callers in code.bin)
s32 FindNpcItemIndex(SvNpc* npc, const SvFgName* item); // 0x0011A1EE (Thumb)
// the villager has something left to give (furniture 14/15 unless the villager entry forbids it, else one of the ten
// furniture items that is not bound to a slot, an insect/fish, worth 10000 or more or Func3132A8); no callers in code.bin
bool HasNpcGivableItem(SvNpc* npc); // 0x0011A230 (Thumb)
// Func2FB6DC(date, the time unk_0x8BE of the villager; date NULL: the current date); no callers in code.bin
bool IsAfterNpcTime(SvNpc* npc, const nn::fnd::DateTimeParameters* date); // 0x0011A41C (Thumb)
// within 14 days of the date date2 of the villager (now and the current date), with unk_0x2508, the mail checker of the
// letter scores more than a random number below 100
bool Func11A458(SvNpc* npc, script::MailChecker* checker, u32 unused, const nn::fnd::DateTimeParameters* now); // 0x0011A458 (Thumb)
// the furniture item index (Func30B5A8) is empty and of furniture type 0 / 11 / 8 (as in the original: an empty item has
// no furniture type, so these are always false); no callers in code.bin
bool IsNpcItemType0(SvNpc* npc, s32 index); // 0x0011A504 (Thumb)
bool IsNpcItemType11(SvNpc* npc, s32 index); // 0x0011A56A (Thumb)
bool IsNpcItemType8(SvNpc* npc, s32 index); // 0x0011A59E (Thumb)
// the first empty slot 0..3 (Func31082C) of the villager, -1 if all are used (called by the requests 0x5B..)
s32 FindNpcFreeSlot(SvNpc* npc); // 0x0011A538 (Thumb)
// the shirt of the villager is a top or a one piece outfit; no callers in code.bin
bool IsNpcShirtClothes(SvNpc* npc); // 0x0011A5D2 (Thumb)
