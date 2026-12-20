#pragma once

// Player houses: exterior and rooms.
//
// Offsets in /* */ are relative to the struct and verified by the ASSERT_SIZE checks.

#include "decomp.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvFgName.h"
#include "Item/item_Api.h"

struct SvPlayer;

// If furniture is "active", meaning if the lamp is turned on, if the tv is turned on, etc.
// By default every spot in the room is active
// Its a u16 : 1 bitflag
struct SvRoomActiveFlags {
    SvRoomActiveFlags(); // 0x005835F0
    // every spot is active (all bits set; name is ours)
    void SetAllActive(); // 0x005835CC

    /* 0x0000 */ u16 activeStates[0x10]; // default active
};
ASSERT_SIZE(SvRoomActiveFlags, 0x20);

// the active flags of both item layers of a room (the room constructor inlines its constructor; the out-of-line copy
// builds the global array 0xAD61F4 of the game; names are ours)
struct SvRoomActiveLayers {
    SvRoomActiveLayers(); // 0x00583648
    // every spot of both layers is active
    void SetAllActive(); // 0x0058358C

    /* 0x0000 */ SvRoomActiveFlags layers[2]; // [0] roomItems, [1] roomItemsPlacedOnOtherRoomItems
};
ASSERT_SIZE(SvRoomActiveLayers, 0x40);

// 0x5D904 and 0x5D90D
struct SvHouseExterior {
    /* 0x0000 */ u8 houseSize;
    /* 0x0001 */ u8 houseStyle;
    /* 0x0002 */ u8 houseDoorShape;
    /* 0x0003 */ u8 houseBrick;
    /* 0x0004 */ u8 houseRoof;
    /* 0x0005 */ u8 houseDoor;
    /* 0x0006 */ u8 houseFence;
    /* 0x0007 */ u8 housePavement;
    /* 0x0008 */ u8 houseMailBox;

    // the exterior of a new house (only the house models of hobj call it; SvPlayerHouse sets the same values itself)
    void SetDefault(); // 0x0032D1D8 (name is ours)
};
ASSERT_SIZE(SvHouseExterior, 0x9);

struct SvRoomState {
    // the lamps switched on in the room by kind (env: 0..9 the furniture lamps, 10 the fluorescent and 11 the
    // incandescent room light; counted up/down by 0x002D52D0/0x002D52E4, read by 0x00720F90; the research names
    // brightLight/regularLight/lowLight/lightSwitchState were bytes of these counts)
    /* 0x0000 */ s16 lampCounts[12];
    /* 0x0018 */ u16 lightFurnitureCount; // the furniture with a light set up in the room (SvRoom::CountLightFurniture)
    // the color of the lamps (the sum of count * LampColor.bin entry of all kinds, limited to one; 0x002D51C0)
    /* 0x001A */ u8 lampColorR;
    /* 0x001B */ u8 lampColorG;
    /* 0x001C */ u8 lampColorB;
    /* 0x001D */ u8 lampColorA;
    /* 0x001E */ u8 roomSize;
    /* 0x001F */ u8 isRoomUpgrading; // (read as a byte and tested for not 0: SvRoom::IsUpgrading)
    /* 0x0020 */ u8 unk_0x20;
    /* 0x0021 */ u8 unk_0x21;
};
ASSERT_SIZE(SvRoomState, 0x22);

struct SvRoom {
    // the item of a unit of a room (layer 0: 10 x 10, layer 1: 8 x 8)
    const SvFgName* Func721010(s32 x, s32 z, u32 layer) const; // 0x00721010
    // (a copy in the collection area; name is ours) the size is neither 1 (not built) nor 5; only such rooms count for
    // SvPlayerHouse::CalcPaidAmount
    DECOMP_NOINLINE bool IsCountedSize() const; // 0x00721074
    // (a copy in the collection area; name is ours) isRoomUpgrading is set
    DECOMP_NOINLINE bool IsUpgrading() const; // 0x00721000

    /* 0x0000 */ SvRoomState flags;
    /* 0x0022 */ SvRoomActiveLayers activeStates;
    /* 0x0062 */ SvFgName roomItems[0x64];
    /* 0x01F2 */ SvFgName roomItemsPlacedOnOtherRoomItems[0x40];
    /* 0x02F2 */ SvFgName wallpaper;
    /* 0x02F6 */ SvFgName flooring;
    /* 0x02FA */ SvFgName playingSong;
    /* 0x02FE */ SvFgName nextSong; // the song after playingSong (AcFtrAudio)

    // (game code, not decompiled yet) the items are built / the room is cleared (roomSize 1, no items; name is ours)
    SvRoom(); // 0x002D5844
    void Clear(); // 0x002D5508
    // (game code, not decompiled yet; names are ours)
    void SetWallpaper(const SvFgName& item); // 0x002D52FC
    void SetFlooring(const SvFgName& item); // 0x002D5750
    // (the lamps, env) the count of a lamp kind is counted up / down to 0, then the lamp color is updated
    void TurnOnLamp(u32 kind); // 0x002D52D0
    void TurnOffLamp(u32 kind); // 0x002D52E4
    // the lamp color from the counts and LampColor.bin
    void UpdateLampColor(); // 0x002D51C0
    // a furniture with a light is set up in the room (env::CountLightFurniture)
    void CountLightFurniture(); // 0x002D5170
    // the songs of the stereo (not a song: empty)
    void SetSongs(const SvFgName& playing, const SvFgName& next); // 0x002D5684
    // the item at the unit x, z of a layer (0: roomItems 10 x 10, 1: roomItemsPlacedOnOtherRoomItems 8 x 8; nothing
    // outside of them; name is ours)
    void SetItem(const SvFgName& item, u32 x, u32 z, u32 layer); // 0x002D5624
    // (inline copies; names are ours; the original calls them for each use)
    DECOMP_NOINLINE DECOMP_NOIPA const SvFgName* GetWallpaper() const { return &wallpaper; } // 0x00720FD4
    DECOMP_NOINLINE DECOMP_NOIPA const SvFgName* GetFlooring() const { return &flooring; } // 0x007210A8
    DECOMP_NOINLINE DECOMP_NOIPA bool HasNextSong() const { return nextSong.GetKind() == item::KIND_MUSIC; } // 0x00720FE0
    DECOMP_NOINLINE DECOMP_NOIPA s16 GetLampCount(u32 kind) const { return flags.lampCounts[kind]; } // 0x00720F90
};
ASSERT_SIZE(SvRoom, 0x302);

// the cockroaches of the rooms of a house (BsCockroachMgr; method names are ours): two bits per room (SvRoomIndex), one per
// cockroach (at most two in a room)
struct SvCockroachData {
    // the cockroach index (0, 1) of the room is gone
    void Remove(u32 room, u32 index); // 0x001DEA64
    // the cockroaches of all rooms
    u32 GetTotalNum() const; // 0x001DEA7C
    // the cockroaches of a room (0..2)
    u32 GetNum(u32 room) const; // 0x001DED8C
    // the cockroach index (0, 1) of the room is there
    bool Has(u32 room, u32 index) const; // 0x001DEDB4
    // (name is ours) no cockroaches, unk_0x2 0
    SvCockroachData(); // 0x001DEEB8
    // no cockroaches; unk_0x2 becomes 30
    DECOMP_NOINLINE void Clear(); // 0x001DEDF0

    /* 0x0000 */ u16 cockroachAmount; // two bits per room (see above)
    /* 0x0002 */ u8 unk_0x2;
    /* 0x0003 */ u8 pad_0x3;
};
ASSERT_SIZE(SvCockroachData, 0x4);

// the rooms of a house (names are ours, in the order of the stages PlayerHouseN_1F/_2F/_BF/_Right/_Left/_Back)
enum SvRoomIndex {
    SV_ROOM_MAIN = 0,
    SV_ROOM_UPSTAIRS = 1,
    SV_ROOM_BASEMENT = 2,
    SV_ROOM_RIGHT = 3,
    SV_ROOM_LEFT = 4,
    SV_ROOM_BACK = 5,
};

struct SvPlayerHouse {
    // (game code, not decompiled yet) the exterior, the six rooms (vec_ctor) and the cockroaches are built / destroyed
    SvPlayerHouse(); // 0x0024E27C
    ~SvPlayerHouse(); // 0x00135F98
    // (game code, not decompiled yet; name is ours) a new house: the default exterior (0x0032D254) and the wallpaper and
    // carpet of the six rooms from the tables 0x0095D2F8 by the argument (SvMovePlayerPls::SetUpNew passes 0)
    void SetUpNew(u32 index); // 0x0024E17C
    // (names are ours) both exteriors get the values of SvHouseExterior::SetDefault / those and no cockroaches (the
    // index is not used)
    DECOMP_NOINLINE void SetDefaultExteriors(); // 0x0032D20C
    DECOMP_NOINLINE void Reset(u32 index); // 0x001DEDD4

    // (Thumb, in another part) the day change of a player house
    // (Thumb, src/Sv/dSvDayChangeBThumb.cpp) the day change of a player house: Func10BA08 and the six rooms (Func10B9AC);
    // a finished upgrade unlocks the secret storage (unk_0x7_6 without unk_0x7_7); with the loan repaid (and not
    // bit 7 of unk_0x11_4) a built room 1 with one of the rooms 2..5 or a size above 2 sets unk_0x30_5; then the cockroaches
    // (none in the own house when the town flag unk_0xE_0 is set)
    void Func10A1A0(u32 player, s32 days); // 0x0010A1A0 (Thumb)

    /* 0x0000 */ u32 pad_0x0;
    /* 0x0004 */ SvHouseExterior exterior1;
    /* 0x000D */ SvHouseExterior exterior2; // maybe if you are upgrading? / 0x5D90D
    /* 0x0016 */ u16 pad_0x16;
    // the size of a room (SvRoomState::roomSize)
    u8 GetRoomSize(u32 room) const; // 0x0072108C (name is ours)
    // (names are ours) the bells of the upgrades of a room by its sizes (s_UpgradeCosts[room][size - 1] is the step to
    // the size; Nookipedia: the house upgrade loans), of the secret storage and of the tent
    static const u32 s_UpgradeCosts[6][5];
    static const u32 SECRET_STORAGE_COST = 158000;
    static const u32 TENT_COST = 10000;
    // (name is ours) the bells paid for the house: the upgrades of the rooms (IsCountedSize) and of the secret storage
    // (SvPlayerFlags::unlockedSecretStorage), without the tent while its down payment is not made and without the debt
    // still to pay; the amount goes to the PlayerScoreRecord
    u32 CalcPaidAmount(const SvPlayer* player) const; // 0x00717010
    // (names are ours) the level of the house as the talks count it: 0 the main room is not built (size 1), 1 its size
    // 0, 2 and 3 its sizes, 4 size 4 without an upstairs room, 5..9 with the upstairs room: 5 + the built rooms of
    // basement, left, right and back / a room is being upgraded (no caller in code.bin)
    u8 GetLevel() const; // 0x00717120
    bool IsAnyRoomUpgrading() const; // 0x00717268
    // (name is ours)
    DECOMP_NOINLINE SvCockroachData* GetCockroachData(); // 0x0024DFF4
    // (name is ours) the room (the first one for an index of 6 or more)
    SvRoom* GetRoom(u8 index); // 0x003180E4
    // (game code, not decompiled yet; names are ours) the items of the parts of the exterior (the door by
    // exterior2.houseDoorShape and exterior1.houseDoor, the others of exterior1)
    SvFgName GetDoorItem() const; // 0x00725E34
    SvFgName GetMailboxItem() const; // 0x00725E5C
    SvFgName GetRoofItem() const; // 0x00725E6C
    SvFgName GetWallItem() const; // 0x00725E7C
    SvFgName GetFenceItem() const; // 0x00725F74
    // (game code, not decompiled yet) the fields of the two exteriors are equal (name is ours)
    bool AreExteriorsEqual() const; // 0x007260F4
    // (game code, not decompiled yet) by the kind of the exterior item
    bool Func725CCC(const SvFgName* item) const; // 0x00725CCC
    // (game code, not decompiled yet; names are ours) the item goes into its part of exterior2
    void SetExterior2Door(const SvFgName* item); // 0x0032CFD4
    void SetExterior2Mailbox(const SvFgName* item); // 0x0032D064
    void SetExterior2Roof(const SvFgName* item); // 0x0032D0A4
    void SetExterior2Wall(const SvFgName* item); // 0x0032D0E0
    void SetExterior2Fence(const SvFgName* item); // 0x0032D11C

    /* 0x0018 */ SvRoom rooms[6]; // ROOM_*: the code indexes them
    /* 0x1224 */ SvCockroachData cockroachData;
};
ASSERT_SIZE(SvPlayerHouse, 0x1228);

// the houses of the four players (name is ours)
struct SvPlayerHouseList {
    // (game code, not decompiled yet; the constructor of the save data builds it)
    SvPlayerHouseList(); // 0x002EC3D8

    // the house of the player (the first one for an index of 4 or more)
    DECOMP_NOINLINE SvPlayerHouse* Get(u32 index); // 0x0030F770 (name is ours)
    // (names are ours) all houses are reset (SvGardenData::SetupNewTown) / set up new (SvGardenData::Clear) / the house
    // of a removed player is set up new (nothing for an index of 4 or more)
    void ResetAll(); // 0x002EC334
    void SetUpNewAll(); // 0x002EC368
    void SetUpNewOf(u32 index); // 0x002EC314

    /* 0x0000 */ SvPlayerHouse houses[4];
};
ASSERT_SIZE(SvPlayerHouseList, 0x48A0);

// (name is ours) the first house (of the town data) has no cockroaches (SvApplyNewTownWithMovePlayer)
void SvClearFirstHouseCockroaches(); // 0x001DEE04

