#include "bg/bg_Extern.h"
#include "field/dField.h"
#include "ftr/dFtrApi.h"
#include "netgame/netgame_Api.h"
#include "ftr/ftr_Extern.h"
#include "field/dFieldTypes.h"
#include "Item/item_Api.h"
#include "netgame/dGameGlobals.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvMuseum.h"

// The room music of the saved rooms (the stereos of the player houses and of the museum exhibition rooms; names are
// ours).

namespace {

// the frames a reserved music state waits beyond the ping
const u32 NET_WAIT_EXTRA_FRAMES = 19;

// the rooms of the house of a player
const u32 PLAYER_HOUSE_ROOM_NUM = stage::NAME_PLAYER_HOUSE_1_1F - stage::NAME_PLAYER_HOUSE_0_1F;

// the song of the room is cleared: the room has a next song, or it plays song (the copy of the playing song is made
// only when the room has no next song, as in the original)
DECOMP_ALWAYS_INLINE bool IsSameSong(SvFgName playing, const SvFgName* song)
{
    return Func2FE704(&playing, song);
}

DECOMP_ALWAYS_INLINE void ClearSongOfRoom(SvRoom* room, const SvFgName* song)
{
    if (room->HasNextSong() || IsSameSong(room->playingSong, song)) {
        room->SetSongs(SvFgName::s_Empty, SvFgName::s_Empty);
    }
}

} // namespace

// 0x00174CAC (name is ours)
bool ftr::SetRoomMusicSongs(u8 stage, u64 time, const SvFgName* song, const SvFgName* next)
{
    netgame::RoomMusic* music = ftr::GetRoomMusicBody(static_cast<stage::Name>(stage));
    if (music == NULL) {
        return false;
    }
    music->startTime = time;
    if (song->GetKind() == item::KIND_MUSIC) {
        music->song = item::GetIndex(*song);
    } else {
        music->song = -1;
    }
    music->nextSong = item::GetIndex(*next);
    SvRoom* room = Func6FA758(stage);
    if (room == NULL) {
        return false;
    }
    if (song->IsEmpty() && next->GetKind() == item::KIND_MUSIC) {
        return false;
    }
    if (!song->IsEmpty() && song->GetKind() != item::KIND_MUSIC) {
        return false;
    }
    if (!next->IsEmpty() && next->GetKind() != item::KIND_MUSIC) {
        return false;
    }
    room->SetSongs(*song, *next);
    return true;
}

// 0x00179C98 (name is ours)
void ftr::ClearSongOfRooms(u32 saveNo, stage::Name stage, const SvFgName* song)
{
    const u8 first = static_cast<u8>(stage::NAME_PLAYER_HOUSE_0_1F + saveNo * PLAYER_HOUSE_ROOM_NUM);
    const u8 end = static_cast<u8>(first + PLAYER_HOUSE_ROOM_NUM);
    for (u8 i = first; i < end; i++) {
        if (stage == i) {
            continue;
        }
        SvRoom* room = Func6FA758(i);
        if (room != NULL) {
            ClearSongOfRoom(room, song);
        }
    }
    for (u32 i = stage::NAME_MUSEUM_SHOWROOM_1; i <= stage::NAME_MUSEUM_SHOWROOM_4; i++) {
        const u32 index = ftr::GetMuseumShowroomIndex(GetFieldName(static_cast<stage::Name>(i)));
        SvMuseumExhibit* exhibit = GetGardenData()->townData.museum.GetExhibit(index);
        if (exhibit->playerIndex == static_cast<s32>(saveNo)) {
            ClearSongOfRoom(&exhibit->museumRoom, song);
        }
    }
}

// 0x00165CA0 (name is ours)
bool ftr::ReserveOrgelMusicState(stage::Name stage, s32 x, s32 z, u16 id, u32 /* state */)
{
    if (!netgame::IsMultiPlayer() || !netgame::IsHost()) {
        return true;
    }
    const FieldName name = GetFieldName(stage);
    const SvFgName* item = NULL;
    if (name != FIELD_NAME_CURRENT || stage::GetCurrent() == stage) {
        Field* field = stage::GetField(name);
        if (field == NULL) {
            return true;
        }
        item = field->GetFg(x, z, 0);
    }
    if (item == NULL || item->GetKind() != item::KIND_ORGEL) {
        return true;
    }
    NetWaits& waits = g_NetWaits;
    for (u32 i = 0; i < NetWaits::NUM; i++) {
        if (waits.stages[i] == stage) {
            if (waits.ids[i] != id) {
                return false;
            }
            break;
        }
    }
    const u16 frames = static_cast<u16>(static_cast<f32>(GetNetSyncTime(0)) * 30.0f * 0.001f + 0.99f);
    for (u32 i = 0; i < NetWaits::NUM; i++) {
        if (waits.stages[i] == stage) {
            return true;
        }
    }
    for (u32 i = 0; i < NetWaits::NUM; i++) {
        if (waits.stages[i] >= stage::NAME_NONE) {
            waits.stages[i] = stage;
            waits.times[i].value = frames + NET_WAIT_EXTRA_FRAMES;
            waits.ids[i] = id;
            break;
        }
    }
    return true;
}
