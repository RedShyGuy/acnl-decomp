#include "field/dFieldSave.h"
#include "bg/bg_Extern.h"
#include "Camera/camera_Extern.h"
#include "field/dField.h"
#include "field/dFieldTypes.h"
#include "ftr/ftr_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvMuseum.h"
#include "Sv/dSvProcExtern.h"

namespace {
// the items of the room field go into the room
DECOMP_ALWAYS_INLINE void SaveRoom(SvRoom* room, const BgInfo* bg)
{
    for (u32 z = 0; z < 10; z++) {
        for (u32 x = 0; x < 10; x++) {
            room->SetItem(*bg->GetFg(x + 3, z + 4, 0), x, z, 0);
        }
    }
    for (u32 z = 0; z < 8; z++) {
        for (u32 x = 0; x < 8; x++) {
            room->SetItem(*bg->GetFg(x + 4, z + 5, 1), x, z, 1);
        }
    }
}
} // namespace

// 0x00180548 (name is ours)
void SaveHouseRoomFields()
{
    for (s32 i = FIELD_NAME_PLAYER_HOUSE_0_1F; i < FIELD_NAME_MUSEUM_SHOWROOM_1; i++) {
        const FieldName field = static_cast<FieldName>(i);
        const BgInfo* bg = Field::s_pFields[field]->GetBg(0, 0);
        if (bg != NULL) {
            const s32 house = Func6FB278(field);
            const u8 room = Func6FBC1C(field);
            SaveRoom(static_cast<SvRoom*>(Func3180E4(Func3180C8(&GetGardenData()->townData.playerHouses, house), room)), bg);
        }
    }
}

// 0x0017D488 (name is ours)
void SaveMuseumRoomFields()
{
    for (s32 i = FIELD_NAME_MUSEUM_SHOWROOM_1; i < FIELD_NAME_LOBBY_ISLAND; i++) {
        const FieldName field = static_cast<FieldName>(i);
        const BgInfo* bg = Field::s_pFields[field]->GetBg(0, 0);
        if (bg != NULL) {
            const u32 index = ftr::GetMuseumShowroomIndex(field);
            SaveRoom(&GetGardenData()->townData.museum.GetExhibit(index)->museumRoom, bg);
        }
    }
}

// 0x0017D478 (name is ours)
void SaveRoomFields()
{
    SaveHouseRoomFields();
    SaveMuseumRoomFields();
}
