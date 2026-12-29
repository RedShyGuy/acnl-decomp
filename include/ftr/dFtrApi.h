#pragma once

#include "decomp.h"
#include "math/dAngle16.h"
#include "nn/math/math_Vector3.h"
#include "ssys/ma/dFileData.h"
#include "stage/stage_Api.h"
#include "Item/item_Api.h"
#include "Sv/dSvFgName.h"
#include "Ac/dAcFtrExtern.h"

class Actor;
class AcFtr;
class AcPlayer;
class Field;
namespace oml {
namespace framework {
class Process;
}
} // namespace oml
class SvFgName;

// The furniture of a stage seen from the game: the furniture actors (AcFtr) of the stage in a table, the units they
// take on the floor and on top of other furniture, the furniture the player touches, the requests to sit down / lie
// down and the music of the stereos (block 0x004E1338..0x004EA6DC, one source file; no reference names: the namespace
// after the classes ftr::ResLoader / ftr::RemakeTexLoader of the same block, all other names are ours).
namespace ftr {

// the answer to lying down / getting up / sitting down / standing up (the byte at the start of State; names are ours
// after what the player does)
enum SeatPermission
{
    SEAT_PERMISSION_WAIT = 0,    // the player waits
    SEAT_PERMISSION_ALLOWED = 1, // the player lies down / gets up / sits down / stands up
    SEAT_PERMISSION_DENIED = 2,  // the player gives up (sitting down: rests, StartIdleOrRetrieveTool) or stays (in bed / seated)
};

// the state of the furniture (0x009539E4)
struct State
{
    SeatPermission seatPermission; // 0x0
    bool isFtrDisabled;            // 0x1 the furniture can be neither touched, moved nor searched (ModuleIndoor)
    bool isArrangeDisabled;        // 0x2 the furniture of a private room cannot be arranged (the menu)
    bool isSitDisabled;            // 0x3 the player cannot sit down on field objects
};
ASSERT_SIZE(State, 0x4);

// the shape of an item: the units it covers (by its rotation 0..3, offsets x, z from its own unit)
struct Shape
{
    const s32 (*units[4])[2]; // 0x00
    u8 num;                   // 0x10
};
// the shapes 0..4 (one unit, two units, 2x2, ...; ParamItemEntry byte 23)
const u32 SHAPE_NUM = 5;

// the units an item covers on the field: its shape and its rotation
struct FtrUnits
{
    // rotation 4: the rotation of the item
    FtrUnits(const SvFgName* item, u32 rotation); // 0x004E9C3C
    // the number of units / the offset (x, z) of a unit from the unit of the item / the center of the item at x, z
    u32 GetNum() const; // 0x0074643C
    const s32* GetOffset(u32 index) const; // 0x0074645C
    void GetCenter(nn::math::VEC3* out, s32 x, s32 z) const; // 0x00746310

    u8 shape;    // 0x0
    u8 rotation; // 0x1
};

// the furniture actors of the stage (0x009C8A14; stage::GetMaxFurniture of them are used)
struct FtrActors
{
    static const u32 NUM = 48;

    // the actor is added at a free place / removed (its index, -1: no place)
    s32 Add(AcFtr* ftr); // 0x004E9AEC
    bool Remove(AcFtr* ftr); // 0x004E9BA4
    // the actor at index (NULL: none)
    AcFtr* Get(s32 index); // 0x004E9C14
    // (inline) no actor
    void Clear()
    {
        for (u32 i = 0; i < NUM; i++) {
            actors[i] = NULL;
        }
    }
    inline AcFtr* At(s32 index)
    {
        u32 num = stage::GetMaxFurniture(stage::GetCurrent());
        if (num <= NUM && static_cast<u32>(index) < num) {
            return actors[index];
        }
        return NULL;
    }
    // the number of free places
    u32 GetFreeNum(); // 0x00746234
    // the index of the actor (-1: none; the copy is called from outside this block, the file of the block and Touch::Find
    // embed GetIndexInline)
    s32 GetIndex(const AcFtr* ftr); // 0x00746284
    inline s32 GetIndexInline(const AcFtr* ftr);

    AcFtr* actors[NUM]; // 0x00
};
ASSERT_SIZE(FtrActors, 0xC0);

// the furniture actors of the stage (NULL: none)
FtrActors* GetFtrActors(); // 0x004EA6D0
// (unreferenced) the furniture actor of the index in slot (0..3) of indices
AcFtr* GetFtrActorOf(const s32* indices, u32 slot); // 0x004E9BF4

// a reference to a furniture actor by its index in FtrActors (unreferenced; names are ours)
struct FtrRef
{
    // the index of ftr (-1: NULL)
    void Set(const AcFtr* ftr); // 0x004E99F8
    // the furniture actor (NULL: none; the index becomes -1 then)
    AcFtr* Get(); // 0x004E9A0C

    s32 index; // 0x0
};
ASSERT_SIZE(FtrRef, 0x4);

// the units of the stage: the index of the furniture actor that takes it (-1: none) on the floor ([z][x]) and on top of
// other furniture (0x009C8AD4)
struct UnitMap
{
    static const s32 FLOOR_SIZE_X = 80;
    static const s32 FLOOR_SIZE_Z = 64;
    static const s32 TOP_SIZE = 16;

    // the indices of the unit x, z of the stage on layer (false: outside)
    static bool ToIndices(s32* row, s32* column, s32 x, s32 z, u8 layer); // 0x004E9C94
    // the index of the actor at the unit (-1: none)
    s32 GetIndex(s32 x, s32 z, u8 layer); // 0x007464A0
    // the furniture actor at the unit (NULL: none)
    AcFtr* GetActor(s32 x, s32 z, u8 layer); // 0x004EA0B0
    // the furniture actor at the unit of position (NULL: none)
    AcFtr* GetActorAt(const nn::math::VEC3* position, u8 layer); // 0x004EA078
    // ftr takes / leaves the unit x, z on layer (false: no field, a layer that stage::GetLightingType of the stage
    // does not allow (2 or more, or below layer), a unit outside the field or the map, or an actor not in FtrActors)
    bool Take(AcFtr* ftr, s32 x, s32 z, u8 layer); // 0x004E9DC0
    bool Leave(AcFtr* ftr, s32 x, s32 z, u8 layer); // 0x004E9F1C
    // (inline) GetActor (RemoveDesignObjectsOf has it inlined)
    inline AcFtr* FindActor(s32 x, s32 z, u8 layer);
    // (inline) no actor on any unit
    void Clear()
    {
        for (u32 z = 0; z < FLOOR_SIZE_Z; z++) {
            for (u32 x = 0; x < FLOOR_SIZE_X; x++) {
                floor[z][x] = -1;
                if (x < TOP_SIZE && z < TOP_SIZE) {
                    top[z][x] = -1;
                }
            }
        }
    }

    s8 floor[FLOOR_SIZE_Z][FLOOR_SIZE_X]; // 0x0000
    s8 top[TOP_SIZE][TOP_SIZE];           // 0x1400
};
ASSERT_SIZE(UnitMap, 0x1500);

// the furniture the player touches (pushes against), one per layer (0x009C9FD4)
class Touch
{
public:
    // the side of the furniture the player touches (the side of the seat the player sits down from in
    // AcFtrChair::UpdateSitDown: SIDE_FRONT -> ActionFtrChairSitdown::SIDE_FRONT, SIDE_LEFT -> SIDE_LEFT, SIDE_RIGHT ->
    // SIDE_RIGHT)
    enum Side
    {
        SIDE_FRONT = 0,
        SIDE_LEFT = 1,
        SIDE_BACK = 2, // (the quarter between SIDE_LEFT and SIDE_RIGHT, see AcFtr::OnTouch; a seat of IsChair22 takes
                       // it like SIDE_FRONT)
        SIDE_RIGHT = 3,
        SIDE_NONE = 4,
    };
    struct Entry
    {
        Entry() {} // 0x004E1CEC

        s32 index;                     // 0x00 (-1: none; the index of the furniture actor in FtrActors)
        u8 side;                       // 0x04 Side
        u8 _5[3];
        nn::math::VEC3_ playerPosition; // 0x08 (where the player touches it)
        nn::math::VEC3_ position;       // 0x14 (the position of the player)
        nn::math::VEC3_ target;         // 0x20 (AcFtrChair: the place to sit down at)
        nn::math::VEC3_ edge;           // 0x2C (AcFtrBed: the place the player lies down at)
        s16 angle;                      // 0x38
        u8 _3A[2];
        f32 radius;                     // 0x3C
    };

    Touch()
    {
        Clear();
    }
    // the entries become empty
    void Clear(); // 0x004E1CF0
    // the entry of the furniture actor touched on layer (NULL: none, or the furniture cannot be touched now)
    const Entry* Get(u32 layer); // 0x004E1DF0
    // the furniture actor touched on layer (NULL: none)
    AcFtr* GetActor(u32 layer); // 0x004E193C
    // the touch of the furniture actor index by the player (false: no actor)
    bool Set(s32 index, u32 side, const nn::math::VEC3* playerPosition, const nn::math::VEC3* position,
             const nn::math::VEC3* target, const nn::math::VEC3* edge, s16 angle, f32 radius); // 0x004E1BF8
    // the entry of the furniture actor ftr (NULL: none)
    Entry* Find(const AcFtr* ftr); // 0x00746100
    // (inline copies) the furniture actor of the entry is there / the furniture actor of the entry (NULL: none)
    static bool HasActor(const Entry* entry); // 0x007461B8
    static AcFtr* GetActorOf(const Entry* entry); // 0x007461FC
    // the furniture actor of layer 0 is pulled / pushed / rotated to the left / to the right by the player
    bool StartPull(); // 0x004E197C
    bool StartPush(); // 0x004E19BC
    bool StartRotateLeft(); // 0x004E19FC
    bool StartRotateRight(); // 0x004E1A28
    // the furniture actor of layer 0 can be placed turned around / where it stands (in front of the player)
    bool CanPlaceTurned(); // 0x004E1D60
    bool CanPlace(); // 0x004E1D7C
    // the furniture actor of layer 0 can be rotated to the left / to the right
    bool CanRotateLeft(); // 0x004E1D94
    bool CanRotateRight(); // 0x004E1DC0
    // the first furniture actor (layer 1, then 0) that can be switched is switched and returned (NULL: none)
    AcFtr* Switch(); // 0x004E1A58
    // the furniture actor of an entry (layer 1, then 0) is of AcFtr::FTR_KIND_INSTRUMENT
    bool IsInstrument(); // 0x004E1B74

private:
    // the furniture actor of layer 0 can be placed in front of the player turned by angle
    bool CanPlaceAt(const math::Angle16* angle); // 0x004E1FA0

public:
    Entry entries[2]; // 0x00
};
ASSERT_SIZE(Touch, 0x80);

// a counter down to zero (a template: its constructor is at 0x007C8A08; name is ours)
template <typename T>
struct DownCounter
{
    DownCounter() : value(0) {} // 0x007C8A08 [<unsigned short>]

    T value; // 0x0
};

// what is waited for in a game with others: a stage and an id (the furniture) until the time (in frames, after the ping
// of the others) has passed (0x009CA054; ReserveOrgelMusicState sets them; names are ours)
struct NetWaits
{
    static const u32 NUM = 4;

    NetWaits();
    // the times go down; at zero the entry becomes free
    void Update(); // 0x004E2CC4

    DownCounter<u16> times[NUM]; // 0x00
    u8 stages[NUM];              // 0x08 (stage::NAME_NONE: free)
    u16 ids[NUM];                // 0x0C
};
ASSERT_SIZE(NetWaits, 0x14);

// a request to lie down / sit down at a place: the host keeps one per player (index 0: the host itself; the others come
// with netgame::PACKET_SEAT_REQUEST) so that two players do not take the same place (names are ours)
struct SeatRequest
{
    // (an empty constructor that armlink shares; the static initializer builds the array with __aeabi_vec_ctor)
    SeatRequest() {} // 0x001AF810

    bool isActive;                // 0x0
    u8 stage;                     // 0x1 stage::Name
    u8 _2[2];
    nn::math::VEC3_ position;     // 0x4
};
ASSERT_SIZE(SeatRequest, 0x10);

// the requests of the players (0x009C89D4)
struct SeatRequests
{
    static const u32 NUM = 4;

    // no other active request of the stage than the one of self is nearer to position than 3/4 unit (in x, z; false
    // also for a self outside the players: 4 in a game with others, else 1)
    bool IsFarFromOthers(u32 self, u8 stage, const nn::math::VEC3* position); // 0x006B1FA4

    SeatRequest entries[NUM]; // 0x00
};
ASSERT_SIZE(SeatRequests, 0x40);

// netgame::PACKET_SEAT_REQUEST: a guest asks the host for the place (the units of the world position, truncated)
struct SeatRequestPacket
{
    u32 x : 12;    // 0x0
    u32 z : 12;    // 0x0
    u32 stage : 8; // 0x3 stage::Name
};
ASSERT_SIZE(SeatRequestPacket, 0x4);

// netgame::PACKET_SONG_STOP: the song (item::GetIndex) that the stereos of the rooms of a player stop (StopSong)
struct SongStopPacket
{
    u8 song;   // 0x0
    u8 stage;  // 0x1 stage::Name (the stage of the sender)
    u8 saveNo; // 0x2 PlayerSaveNumber
};
ASSERT_SIZE(SongStopPacket, 0x3);

// netgame::PACKET_FTR_PLACE: the item of a furniture actor placed on a field (PlaceFtrItem; the receiver is not
// decompiled yet)
struct FtrPlacePacket
{
    u32 item;      // 0x0 the item (SvFgName::GetWord)
    u16 x : 4;     // 0x4 (the low four bits of the unit)
    u16 z : 4;     // 0x4
    u16 layer : 1; // 0x5
    u16 isOn : 1;  // 0x5
    u8 _6[2];
};
ASSERT_SIZE(FtrPlacePacket, 0x8);

// netgame::PACKET_ITEM_ON_FTR: an item placed on top of furniture (layer 1; PlaceItemOnFtr; 5 bytes)
struct __attribute__((packed)) ItemOnFtrPacket
{
    u32 item;  // 0x0 the item (SvFgName::GetWord)
    u8 x : 4;  // 0x4 (the low four bits of the unit)
    u8 z : 4;  // 0x4
};
ASSERT_SIZE(ItemOnFtrPacket, 0x5);

// netgame::PACKET_FTR_REMOVE: the item of a furniture actor removed from a field (RemoveFtrItem; 6 bytes, the item at
// the unaligned offset 2)
struct __attribute__((packed)) FtrRemovePacket
{
    u16 x : 4;          // 0x0 (the low four bits of the unit)
    u16 z : 4;          // 0x0
    u16 layer : 1;      // 0x1
    u16 isOn : 1;       // 0x1
    u16 alsoLayer1 : 1; // 0x1
    u16 : 5;
    u32 item;           // 0x2 the item (SvFgName::GetWord)
};
ASSERT_SIZE(FtrRemovePacket, 0x6);

// netgame::PACKET_FTR_MUSIC_STATE: the music state of the furniture actor at a unit (AcFtr::SetMusicState; a guest
// sends it to the host with isToHost, the host sends it on to all; sender 0x004E8AC4)
struct FtrMusicStatePacket
{
    u64 startTime __attribute__((packed, aligned(4))); // 0x0
    u8 x : 4;        // 0x8 (the low four bits of the unit)
    u8 z : 4;        // 0x8
    u8 stage;        // 0x9 stage::Name
    u8 state : 4;    // 0xA the music state (AcFtrAudio::MusicState)
    u8 layer : 1;    // 0xA
    u8 isOn : 1;     // 0xA (AcFtr::IsMusicOnState of the state)
    u8 isToHost : 1; // 0xA
    u8 : 1;
    u8 _B;
    u16 id;          // 0xC (the id of NetWaits)
    u8 _E[2];
};
ASSERT_SIZE(FtrMusicStatePacket, 0x10);

// netgame::PACKET_ROOM_MUSIC_START: the room music of a stage starts at a time (sender 0x004E955C; a guest sends it to
// the host with isToHost, the host sends it on to all)
struct RoomMusicStartPacket
{
    u64 startTime __attribute__((packed, aligned(4))); // 0x00
    u32 song;          // 0x08 (the index of the song; SONG_NUM or more: none)
    u32 nextSong;      // 0x0C
    u32 stage : 8;     // 0x10 stage::Name
    u32 x : 4;         // 0x11 (the low four bits of the unit of the stereo)
    u32 z : 4;         // 0x11
    u32 layer : 1;     // 0x12
    u32 state : 4;     // 0x12 the music state (AcFtrAudio::MusicState)
    u32 isToHost : 1;  // 0x12
    u32 : 10;
    u8 _14[4];
};
ASSERT_SIZE(RoomMusicStartPacket, 0x18);

// netgame::PACKET_ROOM_MUSIC_TIME: the start time of the room music of a stage (sender 0x004E83DC)
struct RoomMusicTimePacket
{
    u64 startTime __attribute__((packed, aligned(4))); // 0x0
    u8 stage;                                          // 0x8 stage::Name
    u8 _9[7];
};
ASSERT_SIZE(RoomMusicTimePacket, 0x10);

// netgame::PACKET_ROOM_MUSIC: the songs of a room with a stereo (StartStereoMusic, ReceiveRoomMusic)
struct RoomMusicPacket
{
    u8 stage;    // 0x0 stage::Name
    u8 song;     // 0x1
    u8 nextSong; // 0x2
};
ASSERT_SIZE(RoomMusicPacket, 0x3);

// netgame::PACKET_ROOM_PLAYLIST: the playlist or the next playlist of the room music of a stage (sender 0x004E9188)
struct RoomPlaylistPacket
{
    s8 songs[8];     // 0x0 (netgame::RoomMusic::PLAYLIST_NUM)
    u8 stage;        // 0x8 stage::Name
    bool isPlaylist; // 0x9 (false: the next playlist)
};
ASSERT_SIZE(RoomPlaylistPacket, 0xA);

// netgame::PACKET_ORGEL_SPOT: the music box of a stage (SetOrgelSpot)
struct OrgelSpotPacket
{
    OrgelData data;  // 0x0
    u16 x : 4;       // 0xC
    u16 z : 4;       // 0xC
    u16 stage : 8;   // 0xD stage::Name
    u8 _E[2];
};
ASSERT_SIZE(OrgelSpotPacket, 0x10);

// netgame::PACKET_FTR_SWITCH_ON: a gyroid (isHaniwa) or a theremin at a unit is switched on (sender 0x004E9900)
struct FtrSwitchOnPacket
{
    u8 stage;        // 0x0 stage::Name
    u8 x : 4;        // 0x1 (the low four bits of the unit)
    u8 z : 4;        // 0x1
    u8 layer : 1;    // 0x2
    u8 isHaniwa : 1; // 0x2 (false: a theremin)
};
ASSERT_SIZE(FtrSwitchOnPacket, 0x3);

// the height of a wall item at a unit (GetWallItemHeightAt)
enum WallItemHeight
{
    WALL_ITEM_HEIGHT_HIGH = 0, // AcFtr::FTR_TYPE_UNKNOWN_4 (80 above the floor)
    WALL_ITEM_HEIGHT_LOW = 1,  // AcFtr::FTR_TYPE_UNKNOWN_5 (48 above the floor)
    WALL_ITEM_HEIGHT_NONE = 2, // no such wall item (or not indoors)
};

extern State g_State;
extern SeatRequests g_SeatRequests;
extern FtrActors g_FtrActors;
extern UnitMap g_UnitMap;
extern Touch g_Touch;
extern NetWaits g_NetWaits;
extern ssys::ma::FileData g_RemakeParamFile;
extern const Shape* g_Shapes[SHAPE_NUM];
// the offset of a unit outside the shape
extern const s32 g_NoUnit[2];

inline AcFtr* UnitMap::FindActor(s32 x, s32 z, u8 layer)
{
    const s32 index = GetIndex(x, z, layer);
    stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()); // (the result is not used)
    if (index == -1) {
        return NULL;
    }
    return g_FtrActors.At(index);
}

inline u32 FtrUnits::GetNum() const
{
    return shape < SHAPE_NUM ? g_Shapes[shape]->num : 0;
}

inline const s32* FtrUnits::GetOffset(u32 index) const
{
    if (index >= GetNum()) {
        return g_NoUnit;
    }
    return g_Shapes[shape]->units[rotation & 3][index];
}

inline u32 FtrActors::GetFreeNum()
{
    u32 max = stage::GetMaxFurniture(stage::GetCurrent());
    u32 used = 0;
    AcFtr** end = actors + stage::GetMaxFurniture(stage::GetCurrent());
    for (AcFtr** actor = actors; actor < end; actor++) {
        if (*actor != NULL) {
            used++;
        }
    }
    return max - used;
}

inline s32 FtrActors::GetIndexInline(const AcFtr* ftr)
{
    u32 num = stage::GetMaxFurniture(stage::GetCurrent());
    for (u32 i = 0; i < num; i++) {
        if (actors[i] == ftr) {
            return i;
        }
    }
    return -1;
}

inline s32 FtrActors::GetIndex(const AcFtr* ftr)
{
    return GetIndexInline(ftr);
}

inline s32 UnitMap::GetIndex(s32 x, s32 z, u8 layer)
{
    u8 layerNum = stage::GetLightingType(stage::GetCurrent());
    if (layerNum >= 2 || layerNum < layer) {
        return -1;
    }
    s32 row = 0;
    s32 column = 0;
    if (!ToIndices(&row, &column, x, z, layer)) {
        return -1;
    }
    if (layer == 1) {
        return top[row][column];
    }
    return floor[row][column];
}

inline bool Touch::HasActor(const Entry* entry)
{
    return entry->index >= 0 && g_FtrActors.At(entry->index) != NULL;
}

inline AcFtr* Touch::GetActorOf(const Entry* entry)
{
    if (entry->index < 0) {
        return NULL;
    }
    return g_FtrActors.At(entry->index);
}

inline Touch::Entry* Touch::Find(const AcFtr* ftr)
{
    s32 index = g_FtrActors.GetIndexInline(ftr);
    if (index == -1) {
        return NULL;
    }
    if (entries[0].index == index) {
        return &entries[0];
    }
    if (entries[1].index == index) {
        return &entries[1];
    }
    return NULL;
}

// the remake parameters of an item (34 bytes each, file Ftr/Remake/Param/Remake.bin; names are ours)
struct RemakeParam
{
    // a value of the fabric index (high nibble of a byte; the low nibble is unknown)
    struct Fabric
    {
        u8 unknown : 4; // 0x0
        u8 value : 4;   // 0x0 (15: none)
    };

    // the value of the fabric index (ftr::FABRIC_KIND_UNKNOWN_1: GetFabricIndex 1..7) of the item; 0 for none (15 or an
    // index of 8 or more; RemakeTexLoader::LoadFabric loads the fabric texture only if it is not 0)
    u32 GetFabricValue(u32 index) const; // 0x00745FA0

    u8 _0[0x19];       // 0x00
    Fabric fabric0;    // 0x19
    Fabric fabric1;    // 0x1A
    Fabric fabric2;    // 0x1B
    Fabric fabric3;    // 0x1C
    Fabric fabric4;    // 0x1D
    Fabric fabric5;    // 0x1E
    Fabric fabric6;    // 0x1F
    Fabric fabric7;    // 0x20
    u8 _21;            // 0x21
};
ASSERT_OFFSET(RemakeParam, fabric0, 0x19);
ASSERT_SIZE(RemakeParam, 0x22);
const u32 REMAKE_PARAM_NUM = 608;

// the unit map of the stage
UnitMap* GetUnitMap(); // 0x004E1338
// a furniture actor takes the unit x, z on layer
bool HasActorAt(s32 x, s32 z, u8 layer); // 0x004E1344
// the item at the unit x, z of the field on layer; with isMarker the furniture whose shape covers the unit (a unit
// with the item NAME_MULTISPACE_FURNITURE); the empty item without one
const SvFgName* GetFgAt(s32 x, s32 z, u8 layer, Field* field, bool isMarker); // 0x004E1374
// the player can sit down on field objects (not on stage::KIND_OUTDOOR_OTHER, not State::isSitDisabled and not with bit
// 5 of 0x00AAEAD4)
bool CanSitOnFg(); // 0x004E1518
// (ModuleIndoor) the furniture can be neither touched nor moved / arranged
void DisableFtr(); // 0x004E1570
void DisableArrange(); // 0x004E1588
// the remake parameters of the item (NULL: none)
const RemakeParam* GetRemakeParam(const SvFgName* item); // 0x004E159C
// the furniture of the stage can be moved (State::isFtrDisabled and the stage: the houses, the own showroom, the train
// station, the Museum shop, the fossil dig and the Scavenger huts of the tours, the camping car)
bool CanMoveFtr(); // 0x004E15F0
// the furniture of the private room can be arranged (State::isArrangeDisabled and stage::IsInPrivateRoom)
bool CanArrange(); // 0x004E1708
// the height of the box of the furniture (2 units)
f32 GetFtrBoxHeight(); // 0x004E1734
// the halfword 0x009539E8 (PlayerResetStageWork clears it; meaning unknown)
u16* GetUnknown9539E8(); // 0x004E1750
// the light of the furniture actors of the stage that pass filter (NULL: all) is switched (AcFtr::SetLightOn)
void SetAllFtrLightsOn(bool isOn, bool (*filter)(AcFtr*), bool keepPrevious); // 0x004E175C
// the number of furniture actors of the stage that pass filter (NULL: all) whose light is isOn
u32 CountFtr(bool (*filter)(AcFtr*), bool isOn); // 0x004E17FC
// everything of the stage becomes empty (the flags, the touch, the units and the actors)
void Reset(); // 0x004E188C
// (ModuleIndoor) the furniture actor index is sold (Re-Tail; the sound ignores the master volume with isIgnoreMaster)
bool SellFtr(s32 index, u32 sign, bool isIgnoreMaster); // 0x004E205C
// (ModuleIndoor) the furniture can be touched and moved / arranged again
void EnableFtr(); // 0x004E20D8
void EnableArrange(); // 0x004E20F0
// the answer to sitting down / lying down (three entries; the argument is not used)
SeatPermission GetSeatPermission(const void* unused); // 0x004E2104
SeatPermission GetSeatPermission2(const void* unused); // 0x004E2118
SeatPermission GetSeatPermission3(const void* unused); // 0x004E2B58
// a stereo of the stage plays
bool IsAnyAudioOn(); // 0x004E212C
// the remake parameters are loaded (Ftr/Remake/Param/Remake.bin)
void LoadRemakeParam(); // 0x004E214C
// (ModuleIndoor) a stereo of the stage that is off (and busy, or any with isAll) starts its music: song, or with isRandom
// up to 8 random songs of the owner of the room (at least 3 songs: the first plays, the second is the next; in a game
// with others the room music is sent, PACKET_ROOM_MUSIC); false: the music state could not be set
bool StartStereoMusic(const SvFgName* song, bool isRandom, bool isAll); // 0x004E21A8
// the place at distance in front of base (turned by angle; isCentered: the center of its unit) where the player stands
// up / steps to (the furniture there, the height of the floor, actors (with NPCs: checkNpcs), the attribute)
enum StandPlace
{
    STAND_PLACE_FREE = 0,
    STAND_PLACE_BLOCKED = 1,  // furniture, another height or the attribute of the field
    STAND_PLACE_OCCUPIED = 2, // an actor stands there (AcFtr::IsFreeOfActors)
};
StandPlace CheckStandPlace(const nn::math::VEC3* base, math::Angle16 angle, bool isCentered, bool checkNpcs,
                           f32 distance); // 0x004E2868
// the furniture actor of item is created at the unit x, z on layer if it is free (isDisplay: CreateFtrArg::
// PLACE_TYPE_DISPLAY, isUnknown4: CreateFtrArg::PLACE_TYPE_UNKNOWN; otherwise the unit becomes active in the room)
bool PlaceFtr(const SvFgName* item, s32 x, s32 z, u32 rotation, u32 layer, bool isDisplay, bool isUnknown4); // 0x004E2A94
// State::isFtrDisabled / State::isArrangeDisabled
bool IsFtrDisabled(); // 0x004E2B6C
bool IsArrangeDisabled(); // 0x004E2B7C
// isFtrDisabled, isArrangeDisabled and isSitDisabled of State become false (BsFtrMgr at the end, ScStage outdoors)
void ClearFlags(); // 0x004E9C78
// an item at one of the four neighbour units of x, z of the field (for the marker of a furniture the furniture that
// covers the unit) passes Func303C2C (a flag of its ParamItemEntry, meaning unknown; the place tests of furniture)
bool IsNextToFg303C2C(s32 x, s32 z); // 0x004E2B8C
// (ModuleIndoor) the furniture actor at the unit is on (AcFtr::IsOn; false: none)
bool IsFtrOnAt(s32 x, s32 z, u8 layer); // 0x004E2C90
// the first stereo of the stage that is on is switched off (AcFtrAudio::MUSIC_STATE_OFF now; true without one)
bool StopStereoMusic(); // 0x004E39DC
// (ModuleIndoor, Wisp = AcNpcSpYutarou) the Magic Lamp (AcFtr::FTR_KIND_YUTARO_LAMP) at position (on top of furniture,
// else on the floor) starts StartMagicLampRise (Wisp appears, AcNpcSpYutarou 0x40016E68) / StartMagicLampShake (in Wisp's
// talk after PARTICLE_CGP_NPC_GST_EXITLAMP)
void StartMagicLampRiseAt(const nn::math::VEC3* position); // 0x004E3AA8
void StartMagicLampShakeAt(const nn::math::VEC3* position); // 0x004E3FA4
// (ModuleDowntown, ModuleOutdoor) the furniture actor of the item id at the unit x, z (layer 0, CreateFtrArg::
// PLACE_TYPE_DISPLAY_2) as a child of parent, if id is furniture (item::KIND_CLEAR_FTR) and a place is free (NULL: none)
Actor* CreateDisplayFtr(oml::framework::Process* parent, SvFgName::ID id, u8 x, u8 z, u8 rotation); // 0x004E3B50
// more entries of GetSeatPermission (the argument is not used)
SeatPermission GetSeatPermission4(const void* unused); // 0x004E3C78
SeatPermission GetSeatPermission5(const void* unused); // 0x004E3DF0
// the request of the own player ends (the player stands up): the answer waits again, the host clears its request, a
// guest sends netgame::PACKET_SEAT_RELEASE (two copies; the argument is not used)
void ReleaseSeat(const void* unused); // 0x004E3C8C
void ReleaseSeat2(const void* unused); // 0x004E4714
// copies of RequestSeat with an argument that is not used
void RequestSeat2(const void* unused, const nn::math::VEC3* position); // 0x004E3CE4
void RequestSeat3(const void* unused, const nn::math::VEC3* position); // 0x004E3F98
void RequestSeat4(const void* unused, const nn::math::VEC3* position); // 0x004E5140
// a copy of RequestSeat3 in the collection area (without the removed call)
void RequestSeat5(const void* unused, const nn::math::VEC3* position); // 0x007666CC
// (ModuleFtr) the start time time in a game with others: plus the largest latency of the players (twice for a guest);
// 0 without others
u64 GetNetSyncTime(u32 time); // 0x004E3CF0
// an item can be put on top of the furniture at the unit x, z (indoors; furniture of AcFtr::FTR_TYPE_UNKNOWN_1 with an
// empty unit on layer 1)
bool CanPutOnFtrAt(s32 x, s32 z); // 0x004E3D48
// (ModuleIndoor) in an own house room: the furniture actor of the first unit of the field (both layers) with item is
// idle (AcFtr::IsIdle; false: none)
bool IsFtrOfItemIdle(const SvFgName* item); // 0x004E3E04
// in NAME_GALLERY the furniture actor at the unit gets AcFtr::FLAG_REDD_SIGN (false: none)
bool SetReddSignAt(s32 x, s32 z); // 0x004E404C
// the room parameter 0 of the furniture actor at the unit (only with AcFtr::IsRoomParamFlag2 and not 0; 0xFF: none)
u8 GetRoomParam0At(s32 x, s32 z); // 0x004E40A4
// item can be placed with rotation at the unit x, z in an NPC house: a place for a furniture actor is free, and on each
// unit of its shape the top layer of the field holds an item that is neither usual nor wrapped, neither the own player
// nor one of the first three NPCs stands there, and the neighbour rules of Func303BD4 / Func303C2C hold
bool CanPlaceInNpcHouse(const SvFgName* item, s32 x, s32 z, u32 rotation); // 0x004E4104
// the bed at position: AcFtrBed::CheckGetOut at one unit to +x (right) / -x (left), turned by angle (with the NPCs except
// outdoors); AcFtrBed::GET_OUT_NONE without a bed. Right/left after the player animations: the result of +x starts
// FTR_BED_TURN/STANDUP with side 1 = BED_TURN_L_R_2 / BED_WAKEUP_R_1, -x side 0 = BED_TURN_R_L_2 / BED_WAKEUP_L_1
s32 CheckBedGetOutRight(void* checker, const nn::math::VEC3* position, const math::Angle16* angle); // 0x004E4614
s32 CheckBedGetOutLeft(void* checker, const nn::math::VEC3* position, const math::Angle16* angle); // 0x004E4A94
// the request of the own player for the place at position (lying down / sitting down): offline and on the host it is
// answered at once (SEAT_PERMISSION_DENIED if another request of the stage is near), a guest asks the host
// (netgame::PACKET_SEAT_REQUEST) and waits
void RequestSeat(const nn::math::VEC3* position); // 0x004E4770
// a nop that falls into RequestSeat
void RequestSeatEntry(const nn::math::VEC3* position); // 0x004E476C
// (ModuleIndoor) the height of the wall item at the unit x, z (indoors)
WallItemHeight GetWallItemHeightAt(s32 x, s32 z); // 0x004E486C
// the unit of the item at x, z on layer: the unit itself, or for a marker (SvFgName::s_MultispaceFurniture) the unit of
// the neighbouring furniture whose shape covers it (-1, -1: none; nothing without outX/outZ/field or for a layer of 2
// or more)
void GetFtrOriginUnit(s32* outX, s32* outZ, s32 x, s32 z, u8 layer, Field* field); // 0x004E48D4
// the furniture of the room of stage equals the room of the stage before it (the units of the room bounds: the same
// furniture with the same rotation, and no other usual or wrapped items; the huts of the Fossil Finder's Tour)
bool IsFtrSameAsPreviousStage(stage::Name stage); // 0x004E4B98
// (ModuleIndoor) the stereos stop song (KIND_MUSIC) where it plays alone: the stereo of the current room of the own
// player (house room or own museum room), the other rooms of the player (0x00179C98); the host sends
// netgame::PACKET_SONG_STOP
void StopSong(const SvFgName* song); // 0x004E4D20
// (indoors) the height at the unit x, z with the furniture there: the floor plus two units, or with isSurface (only
// for AcFtr::FTR_TYPE_UNKNOWN_1) its surface height (room parameter 3); not for items that stand where the player is
// (room parameter 4 bit 2); 0 without a field / furniture
f32 GetFtrHeightAt(s32 x, s32 z, bool isSurface); // 0x004E4EF8
// the player can stand at the unit x, z of the room (no attribute of 0x0095E740, then by the furniture there)
bool IsUnitStandable(s32 x, s32 z); // 0x004E5084
// the design objects (item::KIND_MY_DESIGN_OBJECT) of the designs 0..9 whose bit is set in bits are removed from the
// rooms of the house of the player saveNo and from the museum rooms of the player (only for saveNo 0..3)
void RemoveDesignObjects(u32 saveNo, const u8* bits); // 0x004E514C
// (ModuleIndoor) in an NPC house: a random seat (the chairs AcFtr::FTR_KIND_CHAIR_14..17, 19, 20 of the field) whose
// unit in front of it is free (for a two-unit seat: in front of each unit; the chosen unit is random), its unit and
// its rotation (out: 0, 0, 3 without one; false: none)
bool FindNpcHouseSeat(s32* outX, s32* outZ, u8* outRotation); // 0x004E5404
// the tests of the place the player stands up to from the seat at position (the player looks at angle): to the left
// (angle + 0x4000), to the front, to the right (angle + 0xC000); the result is an AcPlayer::StandupCheck (TURN: the
// seat turns the player, SIDE_CLOSED: the seat has no way out to this side, NO_SEAT: no furniture at position)
s32 CheckStandupLeft(const nn::math::VEC3* position, math::Angle16 angle); // 0x004E5910
// (a copy with an argument that is not used; it falls into CheckStandupFront)
s32 CheckStandupFrontEntry(const void* unused, const nn::math::VEC3* position, math::Angle16 angle); // 0x004E5B2C
s32 CheckStandupFront(const nn::math::VEC3* position, math::Angle16 angle); // 0x004E5B38
s32 CheckStandupRight(const nn::math::VEC3* position, math::Angle16 angle); // 0x004E5BF8
// in Re-Tail (NAME_RECYCLE_SHOP) the furniture actor of item (Func769774) is created at the empty unit x, z
// (CreateFtrArg::PLACE_TYPE_DISPLAY); its sound ignores the master volume with isIgnoreMaster (false: not Re-Tail, no
// such item or the unit is not empty)
bool CreateRetailFtr(const SvFgName* item, s32 x, s32 z, bool isIgnoreMaster); // 0x004E5EA0
// the furniture of the stage is for sale (the hang-up price tags and the sold-out signs of AcFtr): the camping car
// (stage::KIND_AUTO_CAMP), Re-Tail, the Museum shop and the Island shack
bool IsFtrSaleStage(stage::Name stage); // 0x004E5F70
// (indoors and in the camping car) the item of a furniture actor is placed on the field of stage at the unit x, z on
// layer (the marker SvFgName::s_MultispaceFurniture on the other units of its shape) and the units are switched in the
// room by isOn (Func319770); with isSend (in a game with others) netgame::PACKET_FTR_PLACE is sent
void PlaceFtrItem(stage::Name stage, s32 x, s32 z, u8 layer, bool isOn, const SvFgName* item, bool isSend); // 0x004E5FAC
// (called from 0x0024ED44) in Re-Tail the furniture actor of item is created at the unit x, z
// (CreateFtrArg::PLACE_TYPE_DISPLAY) if the item is not Func76A650; the unit to test is x, z (one unit further for
// Func76D5CC) and must be empty or hold the sold-out sign, which is removed; before BsFtrMgr is initialized the item is
// only placed on the field (false); the sound ignores the master volume with isIgnoreMaster
bool PlaceRetailFtr(const SvFgName* item, s32 x, s32 z, bool isIgnoreMaster); // 0x004E61FC
// the design objects of the design index of the player saveNo (0..3) are removed from the rooms of its house and from
// its museum rooms: in the room of the stage the furniture actors are sold (AcFtr::STATE_SOLD; when not idle after
// their talk, AcFtr::FLAG_SOLD_AFTER_TALK; the sound ignores the master volume with isIgnoreMaster), elsewhere the items
// are removed from the field
void RemoveDesignObjectsOf(u32 saveNo, u32 index, bool isIgnoreMaster); // 0x004E638C
// in the village the item of the furniture actor at position (layer 0; the empty item elsewhere or without one)
SvFgName GetVillageFtrItemAt(const nn::math::VEC3* position); // 0x004E6888
// the handlers of the packets (data: the packet; stage: the stage of the sender; sender: its netgame::PlayerNo)
void ReceiveRoomMusicStart(const RoomMusicStartPacket* packet); // 0x004E6914
void ReceiveOrgelSpot(const OrgelSpotPacket* packet); // 0x004E6AE4
void ReceiveSongStop(const SongStopPacket* packet); // 0x004E6B2C
void ReceiveFtrSwitchOn(const FtrSwitchOnPacket* packet); // 0x004E6CD4
void ReceiveRoomPlaylist(const RoomPlaylistPacket* packet, u32 sender); // 0x004E6D14
void ReceiveSeatRequest(const SeatRequestPacket* packet, u32 sender); // 0x004E6DFC
void ReceiveFtrMusicState(const FtrMusicStatePacket* packet); // 0x004E6ED8
void ReceiveRoomMusic(const RoomMusicPacket* packet); // 0x004E70C4
void ReceiveRoomMusicTime(const RoomMusicTimePacket* packet); // 0x004E71D0
void ReceiveFtrPlace(stage::Name stage, const FtrPlacePacket* packet); // 0x004E7224
void ReceiveFtrRemove(stage::Name stage, const FtrRemovePacket* packet); // 0x004E7288
void ReceiveItemOnFtr(stage::Name stage, const ItemOnFtrPacket* packet); // 0x004E72F8
// (ModuleShop) at the Able Sisters (NAME_TAILOR) the furniture actor of the design object item is created at the empty
// unit x, z with the sound and the effect of its appearance (false: another stage or item, the unit is not empty)
bool CreateTailorDesignFtr(const SvFgName* item, s32 x, s32 z); // 0x004E73C8
// (ModuleShop) the furniture actor at the unit x, z (layer 0) stops (AcFtr::STATE_STOP; false: none)
bool StopFtrAt(s32 x, s32 z); // 0x004E74D4
// the stage is a hut Island_Hut1, 3, ... (stage::IsOddIslandHut) / Island_Hut0, 2, ... (stage::IsEvenIslandHut) of the
// Fossil Finder's Tour (isfactory::TOUR_TYPE_FOSSIL_DIG)
bool IsOddHutOfFossilTour(stage::Name stage); // 0x004E750C
bool IsEvenHutOfFossilTour(stage::Name stage); // 0x004E79CC
// the music box of stage gets data at the unit x, z; with isSend netgame::PACKET_ORGEL_SPOT is sent to all (the second
// argument is not used; false: no music box of the stage)
bool SetOrgelSpot(stage::Name stage, bool unused, OrgelData data, s32 x, s32 z, bool isSend); // 0x004E7560
// (indoors) the item of a furniture actor is removed from the field of stage at the unit x, z on layer (with alsoLayer1
// on layer 0 also the units of layer 1) and the units are switched in the room by isOn (Func319770); with isSend (in a
// game with others) netgame::PACKET_FTR_REMOVE is sent
void RemoveFtrItem(stage::Name stage, s32 x, s32 z, u8 layer, bool isOn, const SvFgName* item, bool alsoLayer1,
                   bool isSend); // 0x004E75FC
// a copy of CanArrange
bool CanArrange2(); // 0x004E7890
// (indoors) item is placed on top of the furniture (layer 1) of the field of stage at the unit x, z; with isSend (in a
// game with others) netgame::PACKET_ITEM_ON_FTR is sent
void PlaceItemOnFtr(stage::Name stage, const SvFgName* item, s32 x, s32 z, bool isSend); // 0x004E78BC
// (each frame of the player in bed, indoors) the bed of AcFtr::FTR_KIND_BED_36 at the position of player (layer 0):
// its sound ignores the master volume while player is controlled, its animation goes on and its next sound is on
void UpdateSleepBed(const AcPlayer* player); // 0x004E7A20
void UpdateSleepBedAt(const nn::math::VEC3* position, bool isIgnoreMaster); // 0x004E7A34
// in the Club LOL night disco (NAME_CLUB444_DJKK) the lights of the gyroids (AcFtr::IsFtrHaniwa) are switched (see
// SetAllFtrLightsOn)
void SetClubHaniwaLightsOn(bool isOn, bool keepPrevious); // 0x004E7AAC
// the furniture of the stage is set up when its field is (stage::SetupField; not for stage::KIND_POLICE): the actors,
// the units and the touch become empty; outdoors the invisible seats of the campsite are placed (NAME_AUTO_CAMP_L/R),
// otherwise PlaceStageFtr, the furniture actors of the items of Func30B658 of both layers (PlaceFtrItem) and in an NPC house
// the items of Func303BD4 next to an item of Func303C2C (IsNextToFg303C2C; for a two-unit item at either unit) are
// removed from the field
void SetupStageFtr(); // 0x004E7B60
// (each frame of the player sitting, indoors) the chair of AcFtr::IsChair17Or18 at the position of player (layer 0):
// its sound ignores the master volume while player is controlled, its animation goes on and its next sound is on
void UpdateSitChair(const AcPlayer* player); // 0x004E81AC
void UpdateSitChairAt(const nn::math::VEC3* position, bool isIgnoreMaster); // 0x004E81C0
// the furniture actor at the unit x, z on layer is sold (SellFtr with the argument 0, the sound does not ignore the
// master volume; AcNpcNml::TalkRcpt::EventQ05Give)
bool SellFtrAt(s32 x, s32 z, u8 layer); // 0x004E8238
// one of the four neighbour units of x, z (layer 0) holds a wall item that is not AcFtr::IsRoomParamFlag2 (the place
// tests of AcFtr)
bool IsNextToWallItem(s32 x, s32 z); // 0x004E82DC
// the request of the player is cleared (the host; the second argument is not used)
void ClearSeatRequest(u32 player, bool unused); // 0x004E83C0
// the handlers of netgame::PACKET_SEAT_RELEASE (ClearSeatRequest of the sender) and netgame::PACKET_SEAT_DENIED
// (SetSeatAnswer(false)); the handler of netgame::PACKET_SEAT_ALLOWED is 0x00187978
void ReceiveSeatRelease(netgame::PlayerNo sender, const void* data, u32 size, u32 target, u8 stage); // 0x004E83B8
void ReceiveSeatDenied(netgame::PlayerNo sender, const void* data, u32 size, u32 target, u8 stage); // 0x004E92FC
// the answer of the host to the request of the own player
void SetSeatAnswer(bool isAllowed); // 0x004E9304
// (a house room or a museum showroom) the start time of the room music of stage: offline and on the host it is set
// (false: no room music offline), in a game with others netgame::PACKET_ROOM_MUSIC_TIME is sent (to the host from a
// guest, to all from the host)
bool SetRoomMusicTime(stage::Name stage, u64 startTime); // 0x004E83DC
// (a house room or a museum showroom) the songs of the room of stage (the song is chosen in the playlist if it is there;
// both below AcFtrAudio::SONG_NUM): offline they are set, in a game with others they are set by the host or the player
// in control of the stage and netgame::PACKET_ROOM_MUSIC is sent
bool UpdateRoomSongs(stage::Name stage, s32 song, s32 nextSong); // 0x004E8CC0
// (a house room or a museum showroom) the playlist or the next playlist (isPlaylist false) of the room music of stage
// becomes songs (8 indices); like UpdateRoomSongs with netgame::PACKET_ROOM_PLAYLIST
bool SetRoomPlaylist(const s32* songs, stage::Name stage, bool isPlaylist); // 0x004E9188
// (ModuleFtr) the music state of the furniture actor (AcFtr::SetMusicState): at once for one of AcFtr::m_HeightMode
// other than HEIGHT_MODE_NONE / HEIGHT_MODE_UNKNOWN_2, otherwise (indoors) by its unit with SetFtrMusicStateAt
bool SetFtrMusicState(AcFtr* ftr, u32 state, u64 startTime, bool isSend); // 0x004E84C0
// (ModuleFtr) the same with another state and time in the packet (no test of m_HeightMode)
bool SetFtrMusicStateEx(AcFtr* ftr, u32 state, u32 sendState, u64 startTime, u64 sendTime,
                        bool isSend); // 0x004E9320
// (indoors) the music state of the furniture actor at the unit is set; with isSend netgame::PACKET_FTR_MUSIC_STATE is
// sent to all with sendState and sendTime (in a game with others, not for AcFtr::IsPreviewPlace; false: no actor)
bool SetFtrMusicStateAt(s32 x, s32 z, u8 layer, u32 state, u32 sendState, u64 startTime, u64 sendTime,
                        bool isSend); // 0x004E93E4
// (ModuleFtr) a music state of the furniture actor that the host decides: like SetFtrMusicState, but by its unit with
// RequestFtrMusicStateAt
bool RequestFtrMusicState(AcFtr* ftr, u32 state, u64 startTime, u16 id, bool keepUnlocked,
                          bool isSend); // 0x004E89CC
// (indoors) the host (and offline) sets the music state of the furniture actor at the unit if Func165CA0 lets it (the
// id of NetWaits; SetFtrMusicStateAt), a guest sends it to the host (with isSend; netgame::PACKET_FTR_MUSIC_STATE
// isToHost) and locks the actor (AcFtr::m_IsLocked) unless keepUnlocked
bool RequestFtrMusicStateAt(s32 x, s32 z, u8 layer, u32 state, u64 startTime, u16 id, bool keepUnlocked,
                            bool isSend); // 0x004E8AC4
// (unreferenced) the items at the edges of a room of the house of player are moved for kind 3 or 4 (rooms 0, 1, 2, 5:
// a row towards -z, a column towards +x and one towards -x; room 3: the row and the +x column; room 4: the row and the
// -x column)
void MoveRoomEdgeItems(u32 kind, u32 room, u32 player); // 0x004E85B0
// (BsMenuItem, BsMenuMyDesign) a top or dress for the wall (item::KIND_TOPS_WALL, item::KIND_ONE_PIECE_WALL, the custom
// designs NAME_CUSTOM_DESIGN_*_WALL) is placed: the initiatives FashionForward and FashionForward2 of the current player
// count one (false: another item)
bool AddWallClothesInitiative(const SvFgName* item); // 0x004E893C
// (SvApplyBeforeGrowup, SvApplyGameStart) the design items of the pockets of the current player (SvFgName::Func3132A8)
// that show a design of a player (slot below 10) are made again from NAME_CUSTOM_SHIRT and the design
void RefreshPocketDesigns(); // 0x004E8EF0
// (ModuleFtr) the music state of a remade music box (AcFtr::IsRemakeOrgel) is requested (RequestFtrMusicState with an
// id of the own player and the frame); for AcFtrAudio::MUSIC_STATE_PLAY / MUSIC_STATE_NEXT the other music boxes of the
// stage are switched first (the ones that are on to MUSIC_STATE_OFF, the others to MUSIC_STATE_ON)
void SetOrgelMusicState(AcFtr* ftr, u32 state, u64 startTime); // 0x004E902C
// (a house room, an NPC house, a museum showroom or a camping car; an NPC house only without nextSong) the room music
// of the stage starts at startTime with song and nextSong and the stereo ftr gets the music state (RequestFtrMusicState
// of the own player, sent): offline with SetRoomMusicSongs; the host with isSend sends
// netgame::PACKET_ROOM_MUSIC_START to all and sets the songs; otherwise with isSend for a placed ftr it goes to the
// host (isToHost) and only the music state is set (false: another stage or nothing done)
bool StartRoomMusic(AcFtr* ftr, u32 state, u64 startTime, const SvFgName* song, const SvFgName* nextSong,
                    bool isSend); // 0x004E955C
// (unreferenced) the gyroid (isHaniwa) or the theremin at the unit of position on layer of stage is switched on
// (SwitchFtrHaniwa / SwitchFtrTheremin); in a game with others a player who does not control the stage sends
// netgame::PACKET_FTR_SWITCH_ON to the owner of the stage instead (only with unknown other than 0)
void SwitchOnFtrAt(stage::Name stage, const nn::math::VEC3* position, u8 layer, bool isHaniwa,
                   u32 unknown); // 0x004E9900
// (NPCs) the item at the unit x, z (layer 0) blocks the way: not IsItemRoomParamFlag2; a wall item (Func303BD4) only
// with isWallItemBlocking
bool IsUnitBlocked(s32 x, s32 z, bool isWallItemBlocking); // 0x004E9A60

// the sold-out sign that replaces a bought item (PutSoldOutSign, SellFtr; AcFtr::SetStateSold takes it; names after
// the items)
enum SoldOutSign
{
    SOLD_OUT_SIGN_GENERAL = 1,         // NAME_GENERAL_SOLD_OUT_SIGN (also every value without a sign of its own)
    SOLD_OUT_SIGN_NOOKLINGS_WALL = 2, // NAME_NOOKLINGS_SOLD_OUT_SIGN_WALL (a wall item of the Nooklings)
    SOLD_OUT_SIGN_GRACIE = 3,          // NAME_GRACIE_SOLD_OUT_SIGN
    SOLD_OUT_SIGN_GRACIE_WALL = 4,     // NAME_GRACIE_SOLD_OUT_SIGN_WALL
    SOLD_OUT_SIGN_RETAIL = 5,          // NAME_RETAIL_SOLD_OUT_SIGN (one unit further for Func76D5CC)
};
// (shops) the item bought at the unit x, z (layer 0) is replaced by sign: a furniture actor there that has
// initialized is sold (SellFtr), otherwise the units of the item become empty and its first unit gets the sign
// (false: no field / item or not all placed)
bool PutSoldOutSign(s32 x, s32 z, u32 sign, bool isIgnoreMaster); // 0x004EA100
// (ScStage on the title) everything of the furniture is reset: the seat answer and requests, the actors, the units,
// the flags, BsFtrMgr::s_pInstance, the appearance, the order and talk items, the work pool, the requested music and
// netgame::Func582F4C
void ResetFtrSystem(); // 0x004EA450
// the height at a unit (of position): the top of the furniture actor on the floor there (its position for one of
// AcFtr::IsRoomParamFlag2), else the height of the unit (FdInfo::GetUnitHeight)
f32 GetTopHeightAt(const nn::math::VEC3* position); // 0x004EA5FC
f32 GetTopHeightAt(s32 x, s32 z); // 0x004EA670

// (inline) GetRemakeParam (the loaders of RemakeTexLoader have it inlined)
inline const RemakeParam* FindRemakeParam(const SvFgName* item)
{
    if (!item->Func7694C0()) {
        return NULL;
    }
    u32 index = item::GetParamItemEntry(*item)->remakeIndex;
    if (index >= REMAKE_PARAM_NUM) {
        index = 0;
    }
    const RemakeParam* params = reinterpret_cast<const RemakeParam*>(g_RemakeParamFile.m_pData);
    if (params == NULL || index >= REMAKE_PARAM_NUM) {
        return NULL;
    }
    return &params[index];
}

} // namespace ftr
