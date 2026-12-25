#include "stage/stage_Api.h"
#include "Player/dPlayerApi.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsPlayerMgr.h"
#include "Bs/dBsScene.h"
#include "Other/dProcMgr.h"
#include "Other/dTourData.h"
#include "Sc/dScStage.h"
#include "netgame/netgame_Api.h"
#include "stage/dTransitionMgr.h"
#include "stage/stage_Extern.h"
#include "stage/stage_Data.h"
#include "stage/stage_Tables.h"

#include <string.h>
#include "Other/dActor.h"

namespace stage {
// 0x00958340
u8 s_IsMiniGameStarted = 0;
// 0x00958341
Name s_Previous = NAME_NONE;
// 0x00958342
Name s_Current = NAME_NONE;
// 0x00958343
Name s_Next = NAME_NONE;
// 0x00958344
s8 s_OffsetX = 0;
// 0x00958345
s8 s_OffsetZ = 0;
// 0x00958346
u8 s_LastStructure = 0xFC;
// 0x00958348
ScStage* s_pScene = NULL;
// 0x0095834C
oml::framework::Process* s_pParent = NULL;
// 0x00958350
const char* s_pShopNameA = "";
// 0x00958354
const char* s_pShopNameB = "";

// 0x00958364
const Info* s_Infos[NAME_MAX] = {
    &detail::s_VillageInfo,
    &detail::s_DowntownInfo,
    &detail::s_StationInfo,
    &detail::s_PlayerHouse0_1FInfo,
    &detail::s_PlayerHouse0_2FInfo,
    &detail::s_PlayerHouse0_BFInfo,
    &detail::s_PlayerHouse0_RightInfo,
    &detail::s_PlayerHouse0_LeftInfo,
    &detail::s_PlayerHouse0_BackInfo,
    &detail::s_PlayerHouse0_1FInfo,
    &detail::s_PlayerHouse0_2FInfo,
    &detail::s_PlayerHouse0_BFInfo,
    &detail::s_PlayerHouse0_RightInfo,
    &detail::s_PlayerHouse0_LeftInfo,
    &detail::s_PlayerHouse0_BackInfo,
    &detail::s_PlayerHouse0_1FInfo,
    &detail::s_PlayerHouse0_2FInfo,
    &detail::s_PlayerHouse0_BFInfo,
    &detail::s_PlayerHouse0_RightInfo,
    &detail::s_PlayerHouse0_LeftInfo,
    &detail::s_PlayerHouse0_BackInfo,
    &detail::s_PlayerHouse0_1FInfo,
    &detail::s_PlayerHouse0_2FInfo,
    &detail::s_PlayerHouse0_BFInfo,
    &detail::s_PlayerHouse0_RightInfo,
    &detail::s_PlayerHouse0_LeftInfo,
    &detail::s_PlayerHouse0_BackInfo,
    &detail::s_NpcHouse0Info,
    &detail::s_NpcHouse0Info,
    &detail::s_NpcHouse0Info,
    &detail::s_NpcHouse0Info,
    &detail::s_NpcHouse0Info,
    &detail::s_NpcHouse0Info,
    &detail::s_NpcHouse0Info,
    &detail::s_NpcHouse0Info,
    &detail::s_NpcHouse0Info,
    &detail::s_NpcHouse0Info,
    &detail::s_CampNpcInfo,
    &detail::s_OfficeInfo,
    &detail::s_StationEntryDemoInfo,
    &detail::s_StationRetireDemoInfo,
    &detail::s_StationComeHomeDemoInfo,
    &detail::s_StationPrologueDemoInfo,
    &detail::s_RecycleShopInfo,
    &detail::s_InsectAwardTentInfo,
    &detail::s_InsectAwardTentDemoInfo,
    &detail::s_FishAwardTentInfo,
    &detail::s_FishAwardTentDemoInfo,
    &detail::s_PoliceBoxAInfo,
    &detail::s_PoliceBoxBInfo,
    &detail::s_CafeInfo,
    &detail::s_CafeArbeitInfo,
    &detail::s_ResetMonitoringCenterInfo,
    &detail::s_GalleryInfo,
    &detail::s_FortuneTentInfo,
    &detail::s_FortuneInfo,
    &detail::s_ShopInfo,
    &detail::s_ConvenienceStoreInfo,
    &detail::s_SupermarketInfo,
    &detail::s_HomeCenterInfo,
    &detail::s_DepartmentStore_1FInfo,
    &detail::s_DepartmentStore_2FInfo,
    &detail::s_DepartmentStore_3FInfo,
    &detail::s_TailorInfo,
    &detail::s_AccessoryShopInfo,
    &detail::s_RealEstateAgencyInfo,
    &detail::s_ShoeShopInfo,
    &detail::s_FloristsInfo,
    &detail::s_Florists_HomeImprovementCenterInfo,
    &detail::s_CLUB444Info,
    &detail::s_CLUB444_DJKKInfo,
    &detail::s_CLUB444_LiveInfo,
    &detail::s_BeautySalonInfo,
    &detail::s_Museum_EntranceInfo,
    &detail::s_Museum_Fish0Info,
    &detail::s_Museum_Fish1Info,
    &detail::s_Museum_Fish2Info,
    &detail::s_Museum_Insect0Info,
    &detail::s_Museum_Insect1Info,
    &detail::s_Museum_Insect2Info,
    &detail::s_Museum_Fossil0Info,
    &detail::s_Museum_Fossil1Info,
    &detail::s_Museum_Fossil2Info,
    &detail::s_Museum_Picture0Info,
    &detail::s_Museum_Picture1Info,
    &detail::s_Museum_ShopInfo,
    &detail::s_Museum_Showroom1Info,
    &detail::s_Museum_Showroom2Info,
    &detail::s_Museum_Showroom3Info,
    &detail::s_Museum_Showroom4Info,
    &detail::s_PostOfficeInfo,
    &detail::s_DreamInfo,
    &detail::s_PhotoBoxInfo,
    &detail::s_TrainInfo,
    &detail::s_TitleInfo,
    &detail::s_VillagePrologueInfo,
    &detail::s_SaveInfo,
    &detail::s_SaveInfo,
    &detail::s_FormatInfo,
    &detail::s_PlayerSelectInfo,
    &detail::s_DreamReturnInfo,
    &detail::s_SeaDepartureInfo,
    &detail::s_SeaReturnInfo,
    &detail::s_TourDeskInfo,
    &detail::s_LobbyIslandInfo,
    &detail::s_Island_HideAndSeekInfo,
    &detail::s_Island_HideAndSeekResultInfo,
    &detail::s_Island_FlowerPickingInfo,
    &detail::s_Island_FlowerPickingResultInfo,
    &detail::s_Island_FishingInfo,
    &detail::s_Island_FishingResultInfo,
    &detail::s_Island_InsectCatchingInfo,
    &detail::s_Island_InsectCatchingResultInfo,
    &detail::s_Island_BalloonInfo,
    &detail::s_Island_BalloonResultInfo,
    &detail::s_Island_TreasureHuntInfo,
    &detail::s_Island_TreasureHuntResultInfo,
    &detail::s_Island_PikoHanInfo,
    &detail::s_Island_PikoHanResultInfo,
    &detail::s_Island_MazeInfo,
    &detail::s_Island_MazeResultInfo,
    &detail::s_Island_MiningInfo,
    &detail::s_Island_MiningResultInfo,
    &detail::s_Island_FossilDigInfo,
    &detail::s_Island_FossilDigResultInfo,
    &detail::s_Island_DivingInfo,
    &detail::s_Island_DivingResultInfo,
    &detail::s_Island_BorrowingRaceInfo,
    &detail::s_Island_BorrowingRaceResultInfo,
    &detail::s_Island_Hut0Info,
    &detail::s_Island_Hut1Info,
    &detail::s_Island_Hut2Info,
    &detail::s_Island_Hut3Info,
    &detail::s_Island_Hut4Info,
    &detail::s_Island_Hut5Info,
    &detail::s_Island_Hut6Info,
    &detail::s_Island_Hut7Info,
    &detail::s_Island_Hut8Info,
    &detail::s_Island_Hut9Info,
    &detail::s_RandomMatchingEntryInfo,
    &detail::s_RandomMatchingRetireInfo,
    &detail::s_PrepareTourInfo,
    &detail::s_Exhibition_EntranceInfo,
    &detail::s_Exhibition_NorthInfo,
    &detail::s_Exhibition_EastInfo,
    &detail::s_Exhibition_WestInfo,
    &detail::s_ModelHouse_1FInfo,
    &detail::s_ModelHouse_2FInfo,
    &detail::s_ModelHouse_BFInfo,
    &detail::s_ModelHouse_RightInfo,
    &detail::s_ModelHouse_LeftInfo,
    &detail::s_ModelHouse_BackInfo,
    &detail::s_IncludeSaveInfo,
    &detail::s_GardenManualImportInfo,
    &detail::s_TakumiImportInfo,
    &detail::s_GardenPlusUpdateInfo,
    &detail::s_UpdateSelectInfo,
    &detail::s_MiniGame0Info,
    &detail::s_MiniGame1Info,
    &detail::s_AutoCampLInfo,
    &detail::s_AutoCampRInfo,
    &detail::s_CampingCarAInfo,
    &detail::s_CampingCarBInfo,
    &detail::s_ChipTutorialInfo,
    &detail::s_AmiiboCameraInfo,
};
// 0x009585F8
const char* s_Names[NAME_MAX] = {
    "Village",
    "Downtown",
    "Station",
    "PlayerHouse0_1F",
    "PlayerHouse0_2F",
    "PlayerHouse0_BF",
    "PlayerHouse0_Right",
    "PlayerHouse0_Left",
    "PlayerHouse0_Back",
    "PlayerHouse1_1F",
    "PlayerHouse1_2F",
    "PlayerHouse1_BF",
    "PlayerHouse1_Right",
    "PlayerHouse1_Left",
    "PlayerHouse1_Back",
    "PlayerHouse2_1F",
    "PlayerHouse2_2F",
    "PlayerHouse2_BF",
    "PlayerHouse2_Right",
    "PlayerHouse2_Left",
    "PlayerHouse2_Back",
    "PlayerHouse3_1F",
    "PlayerHouse3_2F",
    "PlayerHouse3_BF",
    "PlayerHouse3_Right",
    "PlayerHouse3_Left",
    "PlayerHouse3_Back",
    "NpcHouse0",
    "NpcHouse1",
    "NpcHouse2",
    "NpcHouse3",
    "NpcHouse4",
    "NpcHouse5",
    "NpcHouse6",
    "NpcHouse7",
    "NpcHouse8",
    "NpcHouse9",
    "CampNpc",
    "Office",
    "StationEntryDemo",
    "StationRetireDemo",
    "StationComeHomeDemo",
    "StationPrologueDemo",
    "RecycleShop",
    "InsectAwardTent",
    "InsectAwardTentDemo",
    "FishAwardTent",
    "FishAwardTentDemo",
    "PoliceBoxA",
    "PoliceBoxB",
    "Cafe",
    "CafeArbeit",
    "ResetMonitoringCenter",
    "Gallery",
    "FortuneTent",
    "Fortune",
    "Shop",
    "ConvenienceStore",
    "Supermarket",
    "HomeCenter",
    "DepartmentStore_1F",
    "DepartmentStore_2F",
    "DepartmentStore_3F",
    "Tailor",
    "AccessoryShop",
    "RealEstateAgency",
    "ShoeShop",
    "Florists",
    "Florists_HomeImprovementCenter",
    "CLUB444",
    "CLUB444_DJKK",
    "CLUB444_Live",
    "BeautySalon",
    "Museum_Entrance",
    "Museum_Fish0",
    "Museum_Fish1",
    "Museum_Fish2",
    "Museum_Insect0",
    "Museum_Insect1",
    "Museum_Insect2",
    "Museum_Fossil0",
    "Museum_Fossil1",
    "Museum_Fossil2",
    "Museum_Picture0",
    "Museum_Picture1",
    "Museum_Shop",
    "Museum_Showroom1",
    "Museum_Showroom2",
    "Museum_Showroom3",
    "Museum_Showroom4",
    "PostOffice",
    "Dream",
    "PhotoBox",
    "Train",
    "Title",
    "VillagePrologue",
    "Save",
    "Load",
    "Format",
    "PlayerSelect",
    "DreamReturn",
    "SeaDeparture",
    "SeaReturn",
    "TourDesk",
    "LobbyIsland",
    "Island_HideAndSeek",
    "Island_HideAndSeekResult",
    "Island_FlowerPicking",
    "Island_FlowerPickingResult",
    "Island_Fishing",
    "Island_FishingResult",
    "Island_InsectCatching",
    "Island_InsectCatchingResult",
    "Island_Balloon",
    "Island_BalloonResult",
    "Island_TreasureHunt",
    "Island_TreasureHuntResult",
    "Island_PikoHan",
    "Island_PikoHanResult",
    "Island_Maze",
    "Island_MazeResult",
    "Island_Mining",
    "Island_MiningResult",
    "Island_FossilDig",
    "Island_FossilDigResult",
    "Island_Diving",
    "Island_DivingResult",
    "Island_BorrowingRace",
    "Island_BorrowingRaceResult",
    "Island_Hut0",
    "Island_Hut1",
    "Island_Hut2",
    "Island_Hut3",
    "Island_Hut4",
    "Island_Hut5",
    "Island_Hut6",
    "Island_Hut7",
    "Island_Hut8",
    "Island_Hut9",
    "RandomMatchingEntry",
    "RandomMatchingRetire",
    "PrepareTour",
    "Exhibition_Entrance",
    "Exhibition_North",
    "Exhibition_East",
    "Exhibition_West",
    "ModelHouse_1F",
    "ModelHouse_2F",
    "ModelHouse_BF",
    "ModelHouse_Right",
    "ModelHouse_Left",
    "ModelHouse_Back",
    "IncludeSave",
    "GardenManualImport",
    "TakumiImport",
    "GardenPlusUpdate",
    "UpdateSelect",
    "MiniGame0",
    "MiniGame1",
    "AutoCampL",
    "AutoCampR",
    "CampingCarA",
    "CampingCarB",
    "ChipTutorial",
    "AmiiboCamera",
};
// 0x00AC2948
TransitionMgr s_TransitionMgr;
// the start in the own house without a return point
// 0x00AC29C0
nn::math::VEC3 s_HouseStartPosition(255.0f, 0.0f, 440.0f);
// 0x0095835C
math::Angle16Vec3 s_ZeroRotation;

// the static initializer of the globals above
// 0x007849B0 (static initializer)

namespace {
// a fifth of a field unit, as a whole number (read nowhere)
// 0x00958358
f32 s_UnitFifth = static_cast<u16>(FdInfo::UNIT_WORLD_SIZE_XF * 0.2f);

// the processes of a stage (command 0)
// 0x005B4950
bool CreateProcesses(const Command* command)
{
    if (command == NULL) {
        return false;
    }
    const ProcessEntry* entries = static_cast<const ProcessEntry*>(command->data);
    for (s32 i = 0; i < command->count; i++) {
        const ProcessEntry& entry = entries[i];
        ProcMgr::Create(static_cast<ProcName>(entry.name), s_pParent, entry.arg, PROC_TYPE_BASE);
    }
    return true;
}

// the actors of a stage (command 1)
// 0x005B7588
bool CreateActors(const Command* command)
{
    if (command == NULL) {
        return false;
    }
    const ActorEntry* entries = static_cast<const ActorEntry*>(command->data);
    for (s32 i = 0; i < command->count; i++) {
        const ActorEntry& entry = entries[i];
        nn::math::VEC3_ position = entry.position;
        math::Angle16Vec3 rotation = entry.rotation;
        if (Actor::Create(static_cast<ProcName>(entry.name), s_pParent, entry.arg, &position, &rotation) == NULL) {
            return false;
        }
    }
    return true;
}

// the special NPCs of a stage (command 3)
// 0x005B7564
bool CreateSpecialNpcs(const Command* command)
{
    if (command != NULL && BsNpcMgr::s_pInstance != NULL) {
        return BsNpcMgr::s_pInstance->CreateSpecialNpcs(command);
    }
    return false;
}

// moves the position to the side (along the X axis turned by the rotation)
inline void AddArrivalOffset(nn::math::VEC3_* position, const math::Angle16Vec3& rotation, f32 side)
{
    nn::math::VEC3_ offset;
    offset.x = side;
    offset.y = 0.0f;
    offset.z = 0.0f;
    RotateY(&offset, rotation.y);
    position->x += offset.x;
    position->y += offset.y;
    position->z += offset.z;
}

// places the player (command 2): at the start of the transition, or else at the start of the stage definition; in a
// multiplayer game the players stand side by side
// 0x005B7634
bool PlacePlayer(const Command* command)
{
    if (command == NULL) {
        return false;
    }
    const PlayerStart* start = static_cast<const PlayerStart*>(command->data);
    if (start == NULL) {
        return false;
    }
    nn::math::VEC3_ position = start->position;
    math::Angle16Vec3 rotation = start->rotation;
    u32 action = start->action;
    if (!s_TransitionMgr.m_IsWithoutPosition) {
        position = s_TransitionMgr.m_Position;
        math::Angle16Vec3 transitionRotation = s_TransitionMgr.m_Rotation;
        rotation = transitionRotation;
        action = s_TransitionMgr.m_Action;
    }
    Name current = s_Current;
    Name previous = s_Previous;
    if (netgame::IsMultiplePlayer()) {
        if (action == PLAYER_ACTION_EXIT_CONNECTION_WALK_SLOW || action == PLAYER_ACTION_EXIT_CONNECTION_WALK ||
            action == PLAYER_ACTION_EXIT_CONNECTION_RUN || action == PLAYER_ACTION_EXIT_CONNECTION_STAIR_UP ||
            action == PLAYER_ACTION_EXIT_CONNECTION_STAIR_DOWN) {
            u32 player = netgame::GetMyPlayerNo() & 3;
            if (current == NAME_TOUR_DESK) {
                if (previous == NAME_LOBBY_ISLAND) {
                    // 0x0088AC18
                    const f32 offsets[] = {-16.0f, 16.0f, -48.0f, 48.0f};
                    AddArrivalOffset(&position, rotation, offsets[player]);
                }
            } else if (current == NAME_DOWNTOWN || IsKind(KIND_TRAIN_STATION_ENVIRONMENT, current)) {
                // 0x0088AC28
                const f32 offsets[] = {-16.0f, 16.0f, -48.0f, 48.0f};
                AddArrivalOffset(&position, rotation, offsets[player]);
            } else if (IsKind(KIND_OUTDOOR, current)) {
                // 0x0088AC38
                const f32 offsets[] = {10.0f, -10.0f, 30.0f, -30.0f};
                AddArrivalOffset(&position, rotation, offsets[player]);
            } else if (IsKind(KIND_PLAYER_HOUSE, current) && (action == PLAYER_ACTION_EXIT_CONNECTION_STAIR_UP ||
                                                               action == PLAYER_ACTION_EXIT_CONNECTION_STAIR_DOWN)) {
                // 0x0088AC48
                const f32 offsets[] = {0.0f, -0.5f, 0.5f, 1.0f};
                AddArrivalOffset(&position, rotation, offsets[player]);
            } else if (IsKind(KIND_RV_CAR_ENVIRONMENT, current)) {
                // 0x0088AC58
                const f32 offsets[] = {0.0f, -0.5f, 0.5f, 1.0f};
                AddArrivalOffset(&position, rotation, offsets[player]);
            } else {
                // 0x0088AC68
                const f32 offsets[] = {8.0f, -8.0f, 17.0f, -17.0f};
                AddArrivalOffset(&position, rotation, offsets[player]);
            }
        }
    }
    if (!PlayerSetStart(netgame::PLAYER_NO_MY_NO, &position, &rotation, action, 0)) {
        return false;
    }
    if (current == NAME_VILLAGE && previous == NAME_DOWNTOWN && action == PLAYER_ACTION_EXIT_CONNECTION_RUN) {
        PlayerSetArrivalType(PLAYER_ARRIVAL_DOWNTOWN);
    }
    return true;
}

// the command functions of the stages
// 0x0095888C
CommandFunc s_BuildFunctions[] = {CreateProcesses, CreateActors, NULL, CreateSpecialNpcs};
// 0x0095889C
CommandFunc s_MiniGame0Functions[] = {CreateProcesses, CreateActors, NULL, CreateSpecialNpcs};
// 0x009588AC
CommandFunc s_MiniGame1Functions[] = {CreateProcesses, CreateActors, NULL, CreateSpecialNpcs};
// only the player of a stage definition
// 0x0088AC78
const CommandFunc s_PlayerFunctions[] = {NULL, NULL, PlacePlayer, NULL};

// whether the stage is one of the rooms of the house of the village player
inline bool IsHouseRoomOf(u8 player, Name name)
{
    for (s32 i = 0; i < 6; i += 2) {
        if (detail::s_HouseRooms[player][i] == name || detail::s_HouseRooms[player][i + 1] == name) {
            return true;
        }
    }
    return false;
}
} // namespace

// 0x005B49AC (name is ours)
ScStage* GetScene()
{
    return s_pScene;
}

// 0x005B49BC (name is ours)
void ClearCurrent()
{
    s_Previous = s_Current;
    s_Current = NAME_NONE;
    s_Next = NAME_NONE;
}

// 0x005B49DC (name is ours)
bool RunCommands(const Info* info, const CommandFunc* functions, bool* pRan)
{
    if (pRan != NULL) {
        *pRan = false;
    }
    if (info == NULL) {
        return false;
    }
    bool result = true;
    for (s32 i = 0; i < info->commandCount; i++) {
        const Command* command = &info->commands[i];
        if (command != NULL && functions[command->id] != NULL) {
            result = functions[command->id](command);
            if (!result) {
                return false;
            }
            if (pRan != NULL) {
                *pRan = true;
            }
        } else if (!result) {
            return false;
        }
    }
    return result;
}

// 0x005B4A70 (name is ours)
s32 GetLightKind(Name name)
{
    if (name >= NAME_MAX) {
        return -1;
    }
    u8 kind = detail::s_LightKinds[name];
    if (kind != 21) {
        return kind;
    }
    if (s_Current == name) {
        SvPlayerHouse* house = GetHouseOfStage(name);
        if (house != NULL && house->GetRoomSize(SV_ROOM_RIGHT) >= 2 && house->GetRoomSize(SV_ROOM_LEFT) >= 2 &&
            house->GetRoomSize(SV_ROOM_BACK) >= 2) {
            return 3;
        }
    }
    return 2;
}

// 0x005B4B00 (name is ours)
bool IsOwnShowroom(Name name)
{
    if (IsKind(KIND_MUSEUM_SHOWROOM, name)) {
        u8 index = name - NAME_MUSEUM_SHOWROOM_1;
        s8 owner = GetGardenData()->townData.museum.GetExhibit(index)->playerIndex;
        if (owner >= 0 && static_cast<u8>(owner) == SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO)) {
            return true;
        }
    }
    return false;
}

// 0x005B4B70 (name is ours)
void ApplyNext()
{
    s_Previous = s_Current;
    s_Current = s_Next;
    s_Next = NAME_NONE;
}

// 0x005B4B94 (name is ours)
bool GetAreaCenter(nn::math::VEC3_* pCenter)
{
    ScStage* scene = s_pScene;
    if (scene != NULL && scene->m_HasArea) {
        *pCenter = scene->m_AreaCenter;
        return true;
    }
    return false;
}

// 0x005B4BE4 | libgarden [tier A]
const char* GetName(Name name)
{
    if (name > NAME_CURRENT) {
        name = NAME_VILLAGE;
    } else if (name == NAME_CURRENT) {
        name = s_Current;
    }
    return s_Names[name];
}

// 0x005B4C08 | libgarden [tier A]
Name GetNext()
{
    return s_Next;
}

// 0x005B4C30 (name is ours)
bool BuildMiniGame0(oml::framework::Process* parent)
{
    s_pParent = parent;
    s_pScene = NULL;
    ResetStageList();
    const Info* info = GetInfoOf(s_Current);
    SetupField();
    RunCommands(info, s_MiniGame0Functions, NULL);
    return true;
}

// 0x005B4C80 (name is ours)
bool BuildMiniGame1(oml::framework::Process* parent)
{
    s_pParent = parent;
    s_pScene = NULL;
    ResetStageList();
    const Info* info = GetInfoOf(s_Current);
    SetupField();
    RunCommands(info, s_MiniGame1Functions, NULL);
    return true;
}

// 0x005B4CD0 (name is ours)
u8 GetLightingType(Name name)
{
    const Info* info = GetInfoOf(name == NAME_CURRENT ? s_Current : name);
    if (info->field != NULL) {
        return info->field->lightingType;
    }
    if (IsKind(KIND_VILLAGE, name)) {
        return 0;
    }
    return 2;
}

// 0x005B4D30 (name is ours)
bool GetArea(nn::math::VEC3_* pMin, nn::math::VEC3_* pMax, bool isWidened)
{
    ScStage* scene = s_pScene;
    if (scene == NULL || !scene->m_HasArea) {
        return false;
    }
    if (isWidened) {
        pMin->x = scene->m_AreaMin.x - FdInfo::UNIT_WORLD_SIZE_XF;
        pMin->z = scene->m_AreaMin.z - FdInfo::UNIT_WORLD_SIZE_ZF;
        pMax->x = scene->m_AreaMax.x + FdInfo::UNIT_WORLD_SIZE_XF;
        pMax->z = scene->m_AreaMax.z + FdInfo::UNIT_WORLD_SIZE_ZF;
    } else {
        *pMin = scene->m_AreaMin;
        *pMax = scene->m_AreaMax;
    }
    return true;
}

// 0x005B4DE4 (name is ours)
u32 GetMaxFurniture(Name name)
{
    if (name >= NAME_MAX) {
        return 0;
    }
    u32 capacity = detail::s_FurnitureCapacities[name];
    if (capacity > 48) {
        capacity = 48;
    }
    return capacity;
}

// 0x005B4E10 (name is ours)
g3d::ResourceLoader* GetUnitCursorResource()
{
    if (s_pScene == NULL) {
        return NULL;
    }
    return &s_pScene->m_UnitCursorResource;
}

// 0x005B4E28 (name is ours)
u8 GetStructure(Name name)
{
    if (name < NAME_MAX) {
        return detail::s_Structures[name];
    }
    return 0xFC;
}

// 0x005B4E40 (name is ours)
bool IsCampingCar(Name name)
{
    return name == NAME_CAMPING_CAR_A || name == NAME_CAMPING_CAR_B;
}

// 0x005B4E54 (name is ours)
bool IsIslandGameResult(Name name)
{
    for (u32 i = 0; i < 12; i += 2) {
        if (detail::s_IslandGameResults[i] == name || detail::s_IslandGameResults[i + 1] == name) {
            return true;
        }
    }
    return false;
}

// 0x005B4E98 (name is ours)
bool IsNooklingStore(Name name)
{
    return name == NAME_CONVENIENCE_STORE || name == NAME_SUPERMARKET || name == NAME_HOME_CENTER ||
           name == NAME_DEPARTMENT_STORE_1F;
}

// 0x005B4EBC (name is ours)
u8 GetPrivateRoomState()
{
    if (!IsInPrivateRoom()) {
        return 1;
    }
    if (IsOwnShowroom(s_Current) && netgame::IsMultiplePlayer()) {
        return 3;
    }
    if (IsAloneInRoom()) {
        return 0;
    }
    return 2;
}

// 0x005B4F10 (name is ours)
void RequestTransition(Name name, u8 typeA, u8 faderA, u8 typeB, u8 faderB)
{
    s_Next = name;
    if (typeA == BsScene::FADE_TYPE_KEEP) {
        typeA = BsScene::s_ChangeRequest.typeA;
    }
    if (typeB == BsScene::FADE_TYPE_KEEP) {
        typeB = BsScene::s_ChangeRequest.typeB;
    }
    BsScene::RequestChange(PROC_SC_STAGE, typeA, faderA, typeB, faderB, 0);
    s_TransitionMgr.m_Return.Clear();
}

// 0x005B4F84 (name is ours)
s32 GetIndexOfKind(u32 kind, Name name)
{
    if (!IsKind(kind, name)) {
        return -1;
    }
    s32 count = 0;
    for (s32 i = 0; i < NAME_MAX; i++) {
        Name other = static_cast<Name>(i);
        if (other == name) {
            return count;
        }
        if (IsKind(kind, other)) {
            count++;
        }
    }
    return -1;
}

// 0x005B4FF0 (name is ours)
u32 GetSoundGroup(Name name)
{
    if (name < NAME_MAX) {
        return detail::s_SoundGroups[name];
    }
    return 0;
}

// 0x005B5008 (name is ours)
bool IsOnIsland()
{
    Name current = s_Current;
    if (IsKind(KIND_ISLAND, current)) {
        return true;
    }
    if (IsKind(KIND_TOUR, current) && TourData::s_pInstance != NULL && TourData::s_pInstance->m_State == 2) {
        return true;
    }
    return false;
}

// 0x005B507C (name is ours)
bool IsInOwnHouse()
{
    Name current = s_Current;
    if (IsOwnShowroom(current)) {
        return true;
    }
    PlayerSaveNumber player = SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO);
    if (SvIsValidPlayerSaveNo(player) && IsHouseRoomOf(player, current)) {
        u32 owner = GetHouseOwner(current);
        if (owner < 4) {
            u8 size = GetGardenPlus()->data.townData.playerHouses.Get(owner)->exterior1.houseSize;
            if (size != 0 && size != 8) {
                return true;
            }
        }
    }
    return false;
}

// 0x005B5160 (name is ours)
bool IsPolice(Name name)
{
    return IsKind(KIND_POLICE, name);
}

// 0x005B518C (name is ours)
bool IsTent(Name name)
{
    // the first floors of the player houses and of the model house
    // 0x005B5204
    const u8 firstFloors[] = {NAME_PLAYER_HOUSE_0_1F, NAME_PLAYER_HOUSE_1_1F, NAME_PLAYER_HOUSE_2_1F,
                              NAME_PLAYER_HOUSE_3_1F, NAME_MODEL_HOUSE_1F};
    for (u32 i = 0; i < 5; i++) {
        if (firstFloors[i] == name) {
            SvPlayerHouse* house = GetHouseOfStage(name);
            if (house != NULL) {
                return house->exterior1.houseSize == 0;
            }
        }
    }
    return false;
}

// 0x005B520C (name is ours)
bool IsInPrivateRoom()
{
    Name current = s_Current;
    if (IsKind(KIND_SCREEN, current) || !IsKind(KIND_INDOOR, current)) {
        return false;
    }
    PlayerSaveNumber player = SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO);
    if (SvIsValidPlayerSaveNo(player) && IsHouseRoomOf(player, current)) {
        return true;
    }
    if (IsOwnShowroom(current)) {
        return true;
    }
    if (current == NAME_CHIP_TUTORIAL) {
        return true;
    }
    if (IsHutOfFossilTour(current)) {
        return true;
    }
    if (IsHutOfBorrowingRace(current)) {
        return true;
    }
    return false;
}

// 0x005B533C (name is ours)
bool IsAloneInPrivateRoom()
{
    if (IsInPrivateRoom() && !(IsOwnShowroom(s_Current) && netgame::IsMultiplePlayer()) && IsAloneInRoom()) {
        return true;
    }
    return false;
}

// 0x005B538C (name is ours)
u8 GetLastStructure()
{
    return s_LastStructure;
}

// 0x005B539C (name is ours)
bool IsOutdoorField()
{
    Name current = s_Current;
    if (IsKind(KIND_SCREEN, current) || !IsKind(KIND_OUTDOOR, current)) {
        return false;
    }
    if (IsKind(KIND_VILLAGE, current) || IsKind(KIND_ISLAND, current) || IsKind(KIND_TOUR, current)) {
        return true;
    }
    return false;
}

// 0x005B5414 (name is ours)
void SetLastStructure(u8 structure)
{
    s_LastStructure = structure;
}

// 0x005B5424 (name is ours)
u32 GetEnvironmentSound(Name name)
{
    if (name < NAME_MAX) {
        return detail::s_EnvironmentSounds[name];
    }
    return 0xFFFFFFFF;
}

// 0x005B543C (name is ours)
bool IsHutOfBorrowingRace(Name name)
{
    if (IsTourStage() && TourData::s_pInstance != NULL && IsKind(KIND_ISLAND_HUT, name) &&
        GetTourType(TourData::s_pInstance->m_Tour) == isfactory::TOUR_TYPE_BORROWING_RACE) {
        return true;
    }
    return false;
}

// 0x005B549C (name is ours)
bool IsEvenIslandHut(Name name)
{
    if (IsKind(KIND_ISLAND_HUT, name)) {
        return name & 1;
    }
    return false;
}

// 0x005B54C8 (name is ours)
bool IsOddIslandHut(Name name)
{
    if (IsKind(KIND_ISLAND_HUT, name) && (name - NAME_ISLAND_HUT_0) % 2 == 1) {
        return true;
    }
    return false;
}

// 0x005B5500 (name is ours)
s8 GetOffsetX()
{
    return s_OffsetX;
}

// 0x005B5510 (name is ours)
void ClearOffset()
{
    s_OffsetX = 0;
    s_OffsetZ = 0;
}

// 0x005B5528 (name is ours)
bool IsInOwnRoom()
{
    Name current = s_Current;
    if (IsKind(KIND_SCREEN, current) || !IsKind(KIND_INDOOR, current)) {
        return false;
    }
    PlayerSaveNumber player = SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO);
    if (SvIsValidPlayerSaveNo(player) && IsHouseRoomOf(player, current)) {
        return true;
    }
    if (IsOwnShowroom(current)) {
        return true;
    }
    return false;
}

// 0x005B55F0 (name is ours)
s8 GetOffsetZ()
{
    return s_OffsetZ;
}

// 0x005B5600 (name is ours)
bool Build(ScStage* scene)
{
    s_pScene = scene;
    s_pParent = scene;
    ResetStageList();
    const Info* info = GetInfoOf(s_Current);
    SetupField();
    if (IsKind(KIND_KOTOBUKI, s_Current)) {
        RunCommands(&detail::s_KotobukiInfo, s_BuildFunctions, NULL);
    }
    const Info* playerInfo = GetInfoOf(s_Current);
    if (IsKind(KIND_INDOOR, s_Current)) {
        ProcMgr::Create(PROC_BS_INDOOR_DOOR_SE, s_pParent, 0, PROC_TYPE_BASE);
    }
    oml::framework::Process* playerMgr = ProcMgr::Create(PROC_BS_PLAYER_MGR, s_pParent, 0, PROC_TYPE_BASE);
    if (playerMgr != NULL) {
        bool isPlaced = false;
        if (RunCommands(playerInfo, s_PlayerFunctions, &isPlaced) && isPlaced) {
            static_cast<BsPlayerMgr*>(playerMgr)->PlaceOtherPlayers();
        }
    }
    RunCommands(&detail::s_CommonInfo, s_BuildFunctions, NULL);
    if (IsKind(KIND_INDOOR, s_Current)) {
        RunCommands(&detail::s_IndoorInfo, s_BuildFunctions, NULL);
    }
    RunCommands(info, s_BuildFunctions, NULL);
    return true;
}

// 0x005B5760 (name is ours)
void Destroy()
{
    DestroyField();
    s_pScene = NULL;
}

// 0x005B577C (name is ours)
bool HasWorldCurve(Name name)
{
    if (name < NAME_MAX && (KIND_WORLD_CURVE & ~detail::s_Kinds[name]) == 0) {
        return true;
    }
    return false;
}

// 0x005B57A8 (name is ours)
const Info* GetInfo(Name name)
{
    if (name == NAME_CURRENT) {
        name = s_Current;
    }
    return GetInfoOf(name);
}

// 0x005B74E0 (name is ours)
u32 GetFurnitureCapacity(Name name)
{
    if (name < NAME_MAX) {
        return detail::s_FurnitureCapacities[name];
    }
    return 0;
}

// 0x005B74F8 (name is ours)
bool IsOwnHouseRoom(Name name)
{
    PlayerSaveNumber player = SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO);
    if (SvIsValidPlayerSaveNo(player) && IsHouseRoomOf(player, name)) {
        return true;
    }
    return false;
}

// 0x0071C63C (name is ours)
bool stage::NpcInfo::IsSame(const NpcInfo& other) const
{
    if (kind != other.kind) {
        return false;
    }
    switch (kind) {
    case KIND_ID:
        return villager.id == other.villager.id;
    case KIND_MODEL:
        return sead::SafeStringBase<char>(model).isEqual(sead::SafeStringBase<char>(other.model));
    case KIND_VALUE: {
        const SvPlayer* player = reinterpret_cast<const SvPlayer*>(value);
        const SvPlayer* otherPlayer = reinterpret_cast<const SvPlayer*>(other.value);
        if (player == NULL || otherPlayer == NULL) {
            return false;
        }
        if (player == otherPlayer) {
            return true;
        }
        return IsSamePlayer(&player->playerInfo.playerData, &otherPlayer->playerInfo.playerData);
    }
    }
    return false;
}

// 0x002F7384 | libgarden [tier A]
Name GetCurrent()
{
    return s_Current;
}

// 0x002F7414 | libgarden [tier A]
bool IsKind(u32 kind, Name name)
{
    if (name != NAME_NONE && (kind & ~detail::s_Kinds[name]) == 0) {
        return true;
    }
    return false;
}

// 0x002FE95C | libgarden [tier A]
Field* GetField(FieldName name)
{
    return Field::s_pFields[name];
}

// 0x0031336C
s32 GetNpcHouseIndex(Name name)
{
    if (!IsKind(KIND_NPC_HOUSE, name)) {
        return -1;
    }
    s32 count = 0;
    for (Name i = NAME_VILLAGE; i < NAME_MAX; i = static_cast<Name>(i + 1)) {
        if (i == name) {
            return count;
        }
        if (IsKind(KIND_NPC_HOUSE, i)) {
            count++;
        }
    }
    return -1;
}

// 0x0030426C
Name GetPrevious()
{
    return s_Previous;
}

// 0x0030048C
void SetOffset(s8 x, s8 z)
{
    if (x != 0) {
        s_OffsetX = x;
    }
    if (z != 0) {
        s_OffsetZ = z;
    }
}
} // namespace stage
