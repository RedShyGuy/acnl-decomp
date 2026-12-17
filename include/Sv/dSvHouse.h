#pragma once

// Player houses: exterior and rooms.
//
// Offsets in /* */ are relative to the struct and verified by the ASSERT_SIZE checks.

#include "decomp.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvFgName.h"
#include "Item/item_Api.h"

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
    /* 0x0000 */ u8 brightLight; // or white light?
    /* 0x0001 */ u8 unk_0x1;
    /* 0x0002 */ u8 regularLight; // or yellow light?
    /* 0x0003 */ u8 unk_0x3;
    /* 0x0004 */ u8 unk_0x4; // lighting related
    /* 0x0005 */ u8 unk_0x5;
    /* 0x0006 */ u8 unk_0x6;
    /* 0x0007 */ u8 unk_0x7;
    /* 0x0008 */ u8 unk_0x8;
    /* 0x0009 */ u8 unk_0x9;
    /* 0x000A */ u8 unk_0xA;
    /* 0x000B */ u8 unk_0xB;
    /* 0x000C */ u8 unk_0xC;
    /* 0x000D */ u8 unk_0xD;
    /* 0x000E */ u8 lowLight; // dim light?
    /* 0x000F */ u8 unk_0xF;
    /* 0x0010 */ u8 unk_0x10; // lighting related
    /* 0x0011 */ u8 unk_0x11;
    /* 0x0012 */ u8 unk_0x12;
    /* 0x0013 */ u8 unk_0x13;
    /* 0x0014 */ u8 unk_0x14;
    /* 0x0015 */ u8 unk_0x15;
    /* 0x0016 */ u8 lightSwitchState; // 0 = Light OFF; 1 = Light ON
    /* 0x0017 */ u8 unk_0x17;
    /* 0x0018 */ u8 unk_0x18; // How often you went into the middle room???
    /* 0x0019 */ u8 unk_0x19;
    /* 0x001A */ u8 unk_0x1A; // lighting related
    /* 0x001B */ u8 unk_0x1B; // lighting related
    /* 0x001C */ u8 unk_0x1C; // lighting related
    /* 0x001D */ u8 unk_0x1D;
    /* 0x001E */ u8 roomSize;
    /* 0x001F */ bool isRoomUpgrading;
    /* 0x0020 */ u8 unk_0x20;
    /* 0x0021 */ u8 unk_0x21;
};
ASSERT_SIZE(SvRoomState, 0x22);

struct SvRoom {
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
    // (the lamps: netgame PACKET_UNKNOWN_70) a counter of index (< 10, the u16 at index * 2 of flags) is counted up / down to
    // 0, then 0x002D51C0
    void Func2D52D0(u32 index); // 0x002D52D0
    void Func2D52E4(u32 index); // 0x002D52E4
    // the songs of the stereo (not a song: empty)
    void SetSongs(const SvFgName& playing, const SvFgName& next); // 0x002D5684
    // the item at the unit x, z of a layer (0: roomItems 10 x 10, 1: roomItemsPlacedOnOtherRoomItems 8 x 8; nothing
    // outside of them; name is ours)
    void SetItem(const SvFgName& item, u32 x, u32 z, u32 layer); // 0x002D5624
    // (inline copies; names are ours; the original calls them for each use)
    DECOMP_NOINLINE DECOMP_NOIPA const SvFgName* GetWallpaper() const { return &wallpaper; } // 0x00720FD4
    DECOMP_NOINLINE DECOMP_NOIPA const SvFgName* GetFlooring() const { return &flooring; } // 0x007210A8
    DECOMP_NOINLINE DECOMP_NOIPA bool HasNextSong() const { return nextSong.GetKind() == item::KIND_MUSIC; } // 0x00720FE0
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
    // no cockroaches; unk_0x2 becomes 30
    void Clear(); // 0x001DEDF0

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

    /* 0x0000 */ u32 pad_0x0;
    /* 0x0004 */ SvHouseExterior exterior1;
    /* 0x000D */ SvHouseExterior exterior2; // maybe if you are upgrading? / 0x5D90D
    /* 0x0016 */ u16 pad_0x16;
    // the size of a room (SvRoomState::roomSize)
    u8 GetRoomSize(u32 room) const; // 0x0072108C (name is ours)
    // (name is ours)
    SvCockroachData* GetCockroachData(); // 0x0024DFF4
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
    SvPlayerHouse* Get(u32 index); // 0x0030F770 (name is ours)

    /* 0x0000 */ SvPlayerHouse houses[4];
};
ASSERT_SIZE(SvPlayerHouseList, 0x48A0);

