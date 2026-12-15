#include "Bs/dBsMenuMapBase.h"
#include "Player/dPlayerApi.h"

#include "Bs/dBsMenuMap.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "font/dMgr.h"
#include "isfactory/isfactory_Api.h"
#include "netgame/dGameFunctions.h"
#include "netgame/dNetGameMgr.h"
#include "netgame/netgame_Api.h"
#include "nw/lyt/lyt_Material.h"
#include "nw/lyt/lyt_Pane.h"
#include "nw/lyt/lyt_Picture.h"
#include "Other/dPaneVisible.h"
#include "Other/dTourData.h"
#include "script/dScriptExtern.h"
#include "script/dUiMgr.h"
#include "script/dWordCPtrSv.h"
#include "sead/seadFixedSafeString.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "ssys/ma/lyt/dLayout.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "Sound/sound_Extern.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvBgName.h"
#include "Sv/dSvGardenPlus.h"
#include "field/dFdInfo.h"
#include "script/dStrMapNameLabel.h"

#include <cstdio>

// (game code that is not decompiled yet; names after the addresses)
bool Func6CC2AC(); // 0x006CC2AC
bool Func6CCABC(u8 structure); // 0x006CCABC
bool Func314A50(void* object); // 0x00314A50
const u8* Func71E300(const u8* section, u32 index); // 0x0071E300
bool Func720970(const u8* house); // 0x00720970
bool Func7209EC(const u8* house); // 0x007209EC
bool Func720900(const u8* house); // 0x00720900
void Func6F9FF4(nn::math::VEC3* position); // 0x006F9FF4
// (ModuleTour) the position of a tour icon / its second kind
const nn::math::VEC3* Func14FE50(void* tour, u32 index, u32 player); // 0x0014FE50 (ModuleTour)
bool Func14FE90(void* tour, u32 index, u32 player); // 0x0014FE90 (ModuleTour)
// (the object of the tour of ModuleTour)
extern void* g_pUnknown94FDD8;

namespace {
// the command cache size of the map layout
const u32 CMD_CACHE_SIZE = 0x4000;
// the units of an acre
const f32 UNITS_PER_ACRE = 16.0f;
// the location adjust scale of the upper screen
const f32 UPPER_SCREEN_SCALE_X = 0.8f;
// the layers of the icons
const u8 LAYER_UPPER = 1;
const u8 LAYER_LOWER = 129;
// the first unit of the map (the acres around the town are not on it)
const s32 MAP_FIRST_UNIT = 16;
// the list of the field objects with the structures
const u32 FIELD_LIST_STRUCTURES = 0;
// the icon types (meanings after the code: the frames of map_icon_*_kind)
const u8 TYPE_MY_HOUSE = 0;
const u8 TYPE_PLAYER_HOUSE = 1;
const u8 TYPE_VILLAGER_HOUSE = 2;
const u8 TYPE_BUILDING_8 = 8;
const u8 TYPE_PLAYER = 10;
const u8 TYPE_11 = 11;
const u8 TYPE_MARKER = 13;
const u8 TYPE_PROJECT_SIGN = 36;
const u8 TYPE_37 = 37;
const u8 TYPE_TOUR_A = 28;
const u8 TYPE_TOUR_B = 32;
// the distance of the sign of a project above its icon
const f32 PROJECT_SIGN_OFFSET = 14.0f;
// the sound pan of the cursor
const f32 SCREEN_HALF_WIDTH = 160.0f;

// (inline) the icon follows the map pane
DECOMP_ALWAYS_INLINE void FollowMap(MapIcon* icon, const nn::math::VEC3& position)
{
    icon->m_pAllPane->SetTranslate(position);
}
} // namespace

// 0x00950C58
const u8 BsMenuMapBase::s_CursorTypes[8] = {7, 4, 4, 8, 37, 13, 10, 0};
// 0x00950C60
const char* BsMenuMapBase::s_InOutGroups[2] = {"G_inout", "G_inout"};
// 0x00950C68
const char* BsMenuMapBase::s_InOutAnimNames[4] = {"in", "out", "in_irre_00", "out_irre_00"};
// 0x00950C78
const u8 BsMenuMapBase::s_MapNameLabels[15] = {
    STR_MAP_NAME_RECYCLER, STR_MAP_NAME_RECYCLER, STR_MAP_NAME_RECYCLER, STR_MAP_NAME_RECYCLER, STR_MAP_NAME_TOWN_HALL,
    STR_MAP_NAME_DOCK,     STR_MAP_NAME_CAFE,     STR_MAP_NAME_STATION,  STR_MAP_NAME_PLAZA,    STR_MAP_NAME_POLICE,
    STR_MAP_NAME_RECYCLER, STR_MAP_NAME_PLAZA,    STR_MAP_NAME_CAMPSITE, STR_MAP_NAME_CAMPSITE, STR_MAP_NAME_POLICE};
// 0x00950C87
const u8 BsMenuMapBase::s_TourLabels[10] = {
    STR_MAP_NAME_SAMPLE_ROOM_1, STR_MAP_NAME_FOSSIL_DISPLAY_1, STR_MAP_NAME_SAMPLE_ROOM_2,
    STR_MAP_NAME_FOSSIL_DISPLAY_2, STR_MAP_NAME_SAMPLE_ROOM_3, STR_MAP_NAME_FOSSIL_DISPLAY_3,
    STR_MAP_NAME_SAMPLE_ROOM_4, STR_MAP_NAME_FOSSIL_DISPLAY_4, STR_MAP_NAME_HOUSE,
    STR_MAP_NAME_VACANT_HOUSE};
// 0x00950C91
const u8 BsMenuMapBase::s_BuildingLabels[16] = {
    STR_MAP_NAME_RECYCLER, STR_MAP_NAME_RECYCLER, STR_MAP_NAME_RECYCLER, STR_MAP_NAME_RECYCLER, STR_MAP_NAME_RECYCLER,
    STR_MAP_NAME_RECYCLER, STR_MAP_NAME_RECYCLER, STR_MAP_NAME_RECYCLER, STR_MAP_NAME_RECYCLER, STR_MAP_NAME_RECYCLER,
    STR_MAP_NAME_RECYCLER, STR_MAP_NAME_RECYCLER, STR_MAP_NAME_RECYCLER, STR_MAP_NAME_RECYCLER, STR_MAP_NAME_RECYCLER,
    STR_MAP_NAME_MAIN_STREET};

// 0x002202A0 (name is ours)
void BsMenuMapBase::PlaceIcon(s32 unitX, s32 unitZ, MapIcon* icon, bool isTouchable)
{
    const f32 x = static_cast<f32>(static_cast<u32>(0.5f + unitX * m_UnitScale));
    const f32 y = static_cast<f32>(static_cast<u32>(0.5f + unitZ * m_UnitScale));
    const f32 width = m_AcreSize.x * m_AcreNum.x;
    const f32 height = m_AcreSize.y * m_AcreNum.y;
    const f32 scale = m_IsUpperScreen == 1 ? UPPER_SCREEN_SCALE_X : 1.0f;
    const nn::math::VEC3 position((x - 0.5f * width + m_MapOffset.x) * scale, 0.5f * height - y + m_MapOffset.y,
                                  0.0f);
    icon->SetVisible(true);
    icon->SetPosition(position);
    if (!isTouchable) {
        icon->m_pBoundingPane = NULL;
    }
    icon->Animate();
    if (icon->m_Frame == TYPE_11 && !Func6CC2AC()) {
        icon->SetType(TYPE_BUILDING_8);
        icon->SetVisible(false);
    }
}

// 0x002203C0 (name is ours)
void BsMenuMapBase::UnbindInOutAnim(u32 index)
{
    m_pLayout->UnbindAnimation(&m_InOutAnims[index], m_pLayout->FindGroup(s_InOutGroups[index]), false);
}

// 0x00220410 (name is ours)
void BsMenuMapBase::UpdateIconPositions()
{
    const nn::math::VEC3 position = m_pMapPane->m_Translate;
    for (s32 i = 0; i < HOUSE_NUM; i++) {
        if (m_HouseIcons[i].IsVisible()) {
            FollowMap(&m_HouseIcons[i], position);
            m_HouseIcons[i].MapIcon::Animate();
        }
    }
    for (s32 i = 0; i < BUILDING_NUM; i++) {
        if (m_BuildingIcons[i].IsVisible()) {
            FollowMap(&m_BuildingIcons[i], position);
            m_BuildingIcons[i].MapIcon::Animate();
        }
    }
    for (s32 i = 0; i < PROJECT_NUM; i++) {
        if (m_ProjectIcons[i].IsVisible()) {
            FollowMap(&m_ProjectIcons[i], position);
            m_ProjectIcons[i].MapIcon::Animate();
        }
    }
    for (s32 i = 0; i < HOUSE_LIST_NUM; i++) {
        if (m_HouseListIcons[i].IsVisible()) {
            nw::lyt::Pane* pane = m_HouseListIcons[i].m_pAllPane;
            pane->SetTranslate(position);
            pane->m_Alpha = m_pMapPane->m_Alpha;
            pane->SetScale(m_pMapPane->m_Scale);
            m_HouseListIcons[i].MapIcon::Animate();
        }
    }
    for (s32 i = 0; i < TOUR_PLAYER_NUM; i++) {
        if (m_TourPlayerIcons[i].IsVisible()) {
            FollowMap(&m_TourPlayerIcons[i], position);
            m_TourPlayerIcons[i].MapIcon::Animate();
        }
    }
    if (m_MarkerIcon.IsVisible()) {
        FollowMap(&m_MarkerIcon, position);
        m_MarkerIcon.MapIcon::Animate();
    }
    nw::lyt::Pane* pane = m_PlayerIcon.m_pAllPane;
    pane->SetTranslate(position);
    if (stage::IsKind(stage::KIND_EXHIBITION, stage::GetCurrent())) {
        pane->m_Alpha = m_pMapPane->m_Alpha;
        pane->SetScale(m_pMapPane->m_Scale);
    }
    m_PlayerIcon.MapIcon::Animate();
}

// 0x002206CC (name is ours)
void BsMenuMapBase::SetupScale(const char* paneName)
{
    const nw::lyt::Size& size = m_pLayout->FindPane(paneName)->m_Size;
    m_AcreSize = nn::math::VEC2(size.width, size.height);
    m_UnitScale = m_AcreSize.x * (1.0f / UNITS_PER_ACRE);
    if (stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent())) {
        m_MapOffset.x = -m_AcreSize.x;
        m_MapOffset.y = m_AcreSize.y;
        m_AcreNum = nn::math::VEC2(2.0f, 2.0f);
        return;
    }
    if (stage::IsKind(stage::KIND_EXHIBITION, stage::GetCurrent())) {
        m_MapOffset = nn::math::VEC2(0.0f, 0.0f);
        m_AcreNum = nn::math::VEC2(4.0f, 4.0f);
        m_AcreSize.x *= 0.5f;
        m_AcreSize.y *= 0.5f;
        m_UnitScale = m_AcreSize.x * (1.0f / UNITS_PER_ACRE);
        return;
    }
    if (stage::IsKind(stage::KIND_DOWNTOWN, stage::GetCurrent())) {
        const nn::math::VEC3& translate = m_pLayout->FindPane(paneName)->m_Translate;
        m_MapOffset.x = translate.x;
        m_MapOffset.y = translate.y;
        m_AcreNum = nn::math::VEC2(4.0f, 2.0f);
        return;
    }
    m_MapOffset = nn::math::VEC2(0.0f, 0.0f);
    m_AcreNum = nn::math::VEC2(7.0f, 6.0f);
}

// 0x00220830 (name is ours)
const script::IWord* BsMenuMapBase::GetMapNameText(u32 index)
{
    script::WordFix<21> word;
    if (index < 15) {
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->ReadWord(&word, "STR_Map_name", s_MapNameLabels[index], 0);
        script::UiMgr::s_pInstance->End();
    }
    static_cast<script::IWord&>(m_Text).Copy(word);
    return &m_Text;
}

// 0x002208F4 (name is ours)
const script::IWord* BsMenuMapBase::GetHouseOwnerText(s32 index)
{
    if (m_HouseIcons[index].m_IsVillager) {
        const void* npc = Func300928(reinterpret_cast<u8*>(GetGardenPlus()->data.npcData.npcs), index - 4);
        script::WordFix<9> name;
        Func56E310(&name, npc);
        static_cast<script::IWord&>(m_Text).Copy(name);
        return &m_Text;
    }
    script::WordFix<9> name;
    Func56DDD4(&name, static_cast<PlayerSaveNumber>(index & 0xFF));
    static_cast<script::IWord&>(m_Text).Copy(name);
    return &m_Text;
}

// 0x00220A7C (name is ours)
const script::IWord* BsMenuMapBase::GetBuildingText(u32 index)
{
    script::WordFix<21> word;
    if (index < 16) {
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->ReadWord(&word, "STR_Map_name", s_BuildingLabels[index], 0);
        script::UiMgr::s_pInstance->End();
    }
    static_cast<script::IWord&>(m_Text).Copy(word);
    return &m_Text;
}

// 0x00220B40 (name is ours)
void BsMenuMapBase::UpdateTourPlayerIcons()
{
    void* tour = g_pUnknown94FDD8;
    const nn::math::VEC3 position = m_pMapPane->m_Translate;
    if (tour == NULL) {
        return;
    }
    const u32 me = netgame::GetMyPlayerNo();
    for (u32 i = 0; i < TOUR_PLAYER_NUM; i++) {
        const nn::math::VEC3* pos = Func14FE50(tour, i, me);
        if (pos == NULL) {
            m_TourPlayerIcons[i].SetVisible(false);
            continue;
        }
        s32 unitX;
        s32 unitZ;
        FdInfo::ToUnit(unitX, unitZ, *pos);
        PlaceIcon(unitX, unitZ, &m_TourPlayerIcons[i], true);
        m_TourPlayerIcons[i].SetType(Func14FE90(tour, i, me) ? static_cast<u8>(me + TYPE_TOUR_B)
                                                               : static_cast<u8>(me + TYPE_TOUR_A));
        FollowMap(&m_TourPlayerIcons[i], position);
        m_TourPlayerIcons[i].MapIcon::Animate();
    }
}

// 0x00220C7C (name is ours)
bool BsMenuMapBase::Load()
{
    const u8 layer = m_IsUpperScreen ? LAYER_UPPER : LAYER_LOWER;
    const nn::math::VEC3 position = m_pMapPane->m_Translate;
    const u8 me = netgame::GetDefaultSaveNo(4);
    u8 mode;
    if (stage::GetCurrent() == stage::NAME_OFFICE ||
        (mode = BsMenuMgr::s_pInstance->m_pBsMenuMap->m_Mode) == BsMenuMap::MODE_SELECT) {
        mode = BsMenuMap::MODE_VILLAGE;
    }
    switch (m_LoadStep) {
    case 0:
        m_pLayout->m_Layer = layer;
        if (mode == BsMenuMap::MODE_VILLAGE) {
            // the houses of the players
            for (s32 i = 0; i < 4; i++) {
                MapIcon* icon = &m_HouseIcons[i];
                icon->MapIcon::Setup(m_pArcReader, MapIcon::LAYOUT_ICON_00, m_IsUpperScreen);
                FollowMap(icon, position);
                icon->m_Layout.m_Layer = layer;
                icon->SetType(i == me ? TYPE_MY_HOUSE : TYPE_PLAYER_HOUSE);
                icon->m_IsVillager = false;
            }
        }
        break;
    case 1:
        if (mode == BsMenuMap::MODE_VILLAGE || mode == BsMenuMap::MODE_ISLAND) {
            // the houses of the villagers
            for (s32 i = 4; i < HOUSE_NUM; i++) {
                MapIcon* icon = &m_HouseIcons[i];
                icon->MapIcon::Setup(m_pArcReader, MapIcon::LAYOUT_ICON_00, m_IsUpperScreen);
                FollowMap(icon, position);
                icon->m_Layout.m_Layer = layer;
                icon->SetType(TYPE_VILLAGER_HOUSE);
                icon->m_IsVillager = true;
            }
        }
        break;
    case 2:
        if (mode == BsMenuMap::MODE_VILLAGE || mode == BsMenuMap::MODE_LOBBY) {
            for (s32 i = 0; i < BUILDING_NUM; i++) {
                MapIcon* icon = &m_BuildingIcons[i];
                icon->MapIcon::Setup(m_pArcReader, MapIcon::LAYOUT_ICON_00, m_IsUpperScreen);
                FollowMap(icon, position);
                icon->m_Layout.m_Layer = layer;
            }
        }
        m_BuildingNum = 0;
        break;
    case 3:
        if (mode == BsMenuMap::MODE_VILLAGE || mode == BsMenuMap::MODE_ISLAND) {
            for (s32 i = 0; i < PROJECT_NUM; i++) {
                MapIcon* icon = &m_ProjectIcons[i];
                icon->MapIcon::Setup(m_pArcReader, MapIcon::LAYOUT_ICON_01, m_IsUpperScreen);
                FollowMap(icon, position);
                icon->m_Layout.m_Layer = layer;
            }
        }
        m_ProjectNum = 0;
        break;
    case 4:
        if (mode == BsMenuMap::MODE_MODEL_HOME) {
            for (s32 i = 0; i < HOUSE_LIST_NUM; i++) {
                MapIcon* icon = &m_HouseListIcons[i];
                icon->MapIcon::Setup(m_pArcReader, MapIcon::LAYOUT_EXB, m_IsUpperScreen);
                FollowMap(icon, position);
                icon->m_Layout.m_Layer = layer;
                icon->SetSize(0.0f);
            }
        }
        break;
    case 5: {
        if (mode == BsMenuMap::MODE_ISLAND && GetTourType(TourData::s_pInstance->m_Tour) == isfactory::TOUR_TYPE_BALLOON) {
            for (s32 i = 0; i < TOUR_PLAYER_NUM; i++) {
                MapIcon* icon = &m_TourPlayerIcons[i];
                icon->MapIcon::Setup(m_pArcReader, MapIcon::LAYOUT_ICON_01, m_IsUpperScreen);
                FollowMap(icon, position);
                icon->m_Layout.m_Layer = layer;
            }
        }
        if (mode == BsMenuMap::MODE_VILLAGE) {
            m_MarkerIcon.MapIcon::Setup(m_pArcReader, MapIcon::LAYOUT_ICON_00, m_IsUpperScreen);
            FollowMap(&m_MarkerIcon, position);
            m_MarkerIcon.m_Layout.m_Layer = layer;
            m_MarkerIcon.SetType(TYPE_MARKER);
        }
        m_PlayerIcon.MapIcon::Setup(m_pArcReader, MapIcon::LAYOUT_ICON_00, m_IsUpperScreen);
        FollowMap(&m_PlayerIcon, position);
        m_PlayerIcon.m_Layout.m_Layer = layer;
        m_PlayerIcon.SetType(TYPE_PLAYER);
        // the window of the map (the icons stay inside it)
        const nw::lyt::Pane* window = m_pLayout->FindPane("N_mp_win_00");
        f32 x = window->m_Translate.x;
        f32 y = window->m_Translate.y;
        const u32 base = window->m_BasePosition & 0xF;
        m_WindowHalfSize.x = window->m_Size.width * 0.5f;
        m_WindowHalfSize.y = window->m_Size.height * 0.5f;
        const u8 horizontal = static_cast<u8>(base % 3);
        const u32 vertical = base / 3;
        if (horizontal == 0) {
            x += m_WindowHalfSize.x;
        } else if (horizontal != 1) {
            x -= m_WindowHalfSize.x;
        }
        if (vertical == 0) {
            y += m_WindowHalfSize.y;
        } else if (vertical != 1) {
            y -= m_WindowHalfSize.y;
        }
        m_WindowCenter.x = x;
        m_WindowCenter.y = y;
        return true;
    }
    }
    m_LoadStep++;
    return false;
}

// 0x0022119C (name is ours)
void BsMenuMapBase::ClearSelection()
{
    if (m_pSelected != NULL) {
        if (m_pSelected->m_IsLoop == 1) {
            m_pSelected->StopLoop();
        }
        m_pSelected->ResetAnims();
        m_SelectKind = SELECT_NONE;
        m_pSelected->Animate();
    }
    m_pSelected = NULL;
}

// 0x002211E4 (name is ours)
void BsMenuMapBase::SelectBuildingIcon(s32 index)
{
    SelectIcon(&m_BuildingIcons[index], SELECT_BUILDING, index);
}

// 0x00221250 (name is ours)
void BsMenuMapBase::PlaceFieldObjects(u32 listType, bool isTouchable)
{
    FieldObjectList* list = GetFieldObjectList(listType);
    void* project = Func30CEDC();
    const u32 num = list->GetNum();
    for (u32 i = 0; i < num; i++) {
        const FieldObjectEntry entry = list->Get(i);
        if (entry.unitX < MAP_FIRST_UNIT) {
            continue;
        }
        MapIcon* icon;
        if ((Func314A50(project) && Func302704(project) == entry.kind && Func718E6C(project) == entry.unitX &&
             Func718E90(project) == entry.unitZ) ||
            Func6CCABC(entry.kind)) {
            // the public works project that is being built: a sign
            if (Func6CCABC(entry.kind) || m_ProjectNum >= PROJECT_NUM) {
                continue;
            }
            icon = &m_ProjectIcons[m_ProjectNum];
            icon->SetType(TYPE_PROJECT_SIGN);
            m_ProjectNum++;
        } else {
            icon = GetStructureIcon(entry.kind);
        }
        if (icon != NULL) {
            PlaceIcon(entry.unitX, entry.unitZ, icon, isTouchable);
        }
    }
    if (listType == FIELD_LIST_STRUCTURES) {
        UpdateMarkerIcon();
    }
    RebuildSortList();
    UpdatePlayerIcon();
}

// 0x002213D4 (name is ours)
void BsMenuMapBase::UpdatePlayerIcon()
{
    if (stage::GetCurrent() >= stage::NAME_MAX) {
        return;
    }
    bool isShown = false;
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) &&
        !stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
        isShown = true;
    } else if (stage::IsKind(stage::KIND_TOUR, stage::GetCurrent()) ||
               stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent()) ||
               stage::IsKind(stage::KIND_DOWNTOWN, stage::GetCurrent())) {
        isShown = true;
    }
    if (!isShown) {
        m_PlayerIcon.SetVisible(false);
        m_PlayerIcon.MapIcon::Animate();
        return;
    }
    // 0x00950C54 (guard 0x00950C50)
    static const nn::math::VEC3* s_pPlayerPosition = PlayerGetActorPosition(4, true);
    const nn::math::VEC3* world = s_pPlayerPosition;
    if (world == NULL) {
        return;
    }
    const f32 unitsPerPixel = 512.0f / m_AcreSize.x;
    const s32 unitX = static_cast<s32>(world->x / unitsPerPixel + 0.5f);
    const s32 unitZ = static_cast<s32>(world->z / unitsPerPixel + 0.5f);
    const f32 scale = m_IsUpperScreen == 1 ? UPPER_SCREEN_SCALE_X : 1.0f;
    f32 x = (static_cast<f32>(unitX) - 0.5f * (m_AcreSize.x * m_AcreNum.x) + m_MapOffset.x) * scale;
    f32 y = 0.5f * (m_AcreSize.y * m_AcreNum.y) - static_cast<f32>(unitZ) + m_MapOffset.y;
    // the icon stays inside the window
    const f32 margin = 8.0f;
    const f32 minX = m_WindowCenter.x - m_WindowHalfSize.x + margin;
    if (!(minX > x)) {
        const f32 maxX = m_WindowCenter.x + m_WindowHalfSize.x - margin;
        x = maxX >= x ? x : maxX;
    } else {
        x = minX;
    }
    const f32 minY = m_WindowCenter.y - m_WindowHalfSize.y + margin;
    if (!(minY > y)) {
        const f32 maxY = m_WindowCenter.y + m_WindowHalfSize.y - margin;
        y = maxY >= y ? y : maxY;
    } else {
        y = minY;
    }
    m_PlayerIcon.SetPosition(nn::math::VEC3(x, y, 0.0f));
    m_PlayerIcon.SetVisible(true);
    m_PlayerIcon.MapIcon::Animate();
}

// 0x00221618 (name is ours)
void BsMenuMapBase::SelectHouseIcon(s32 index)
{
    SelectIcon(&m_HouseIcons[index], SELECT_HOUSE, index);
}

// 0x00221680 (name is ours)
const script::IWord* BsMenuMapBase::GetTitleText()
{
    script::WordFix<21> word;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&word, "STR_Map_name", STR_MAP_NAME_CAMPGROUND, 0);
    script::UiMgr::s_pInstance->End();
    static_cast<script::IWord&>(m_Text).Copy(word);
    return &m_Text;
}

// 0x0022172C (name is ours)
void BsMenuMapBase::UpdateMarkerIcon()
{
    const stage::Name current = stage::GetCurrent();
    if (current >= stage::NAME_MAX || !Func6FA888()) {
        return;
    }
    nn::math::VEC3 world;
    Func6F9FF4(&world);
    const f32 unitsPerPixel = 512.0f / m_AcreSize.x;
    const s32 unitX = static_cast<s32>(world.x / unitsPerPixel + 0.5f);
    const s32 unitZ = static_cast<s32>(world.z / unitsPerPixel + 0.5f);
    const f32 scale = m_IsUpperScreen == 1 ? UPPER_SCREEN_SCALE_X : 1.0f;
    f32 x = (static_cast<f32>(unitX) - 0.5f * (m_AcreSize.x * m_AcreNum.x) + m_MapOffset.x) * scale;
    f32 y = 0.5f * (m_AcreSize.y * m_AcreNum.y) - static_cast<f32>(unitZ) + m_MapOffset.y;
    const f32 minX = m_WindowCenter.x - m_WindowHalfSize.x + 1.0f;
    if (!(minX > x)) {
        const f32 maxX = m_WindowCenter.x + m_WindowHalfSize.x - 3.0f;
        x = maxX >= x ? x : maxX;
    } else {
        x = minX;
    }
    const f32 minY = m_WindowCenter.y - m_WindowHalfSize.y + 2.0f;
    if (!(minY > y)) {
        const f32 maxY = m_WindowCenter.y + m_WindowHalfSize.y - 2.0f;
        y = maxY >= y ? y : maxY;
    } else {
        y = minY;
    }
    m_MarkerIcon.SetPosition(nn::math::VEC3(x, y, 0.0f));
    m_MarkerIcon.SetVisible(true);
    if (current == stage::NAME_TRAIN) {
        m_MarkerIcon.UpdateFlip(m_MarkerIcon.m_Frame);
    }
    m_MarkerIcon.MapIcon::Animate();
}

// 0x002218C4 (name is ours)
const script::IWord* BsMenuMapBase::GetHouseListText(u32 section, u32 index)
{
    void* object = Func537D80();
    Func71E484(object, section);
    const u8* house = Func71E300(Func71E484(object, section), index);
    const script::WordCPtrSv name(reinterpret_cast<const char16*>(house + 0x67E0), 9);
    static_cast<script::IWord&>(m_Text).Copy(name);
    return &m_Text;
}

// 0x00221940 (name is ours)
void BsMenuMapBase::HideHouseListIcons()
{
    for (s32 i = 0; i < HOUSE_LIST_NUM; i++) {
        m_HouseListIcons[i].SetVisible(false);
    }
}

// 0x00221978 (name is ours)
void BsMenuMapBase::AddToSortList(MapIcon* icon)
{
    nn::math::VEC3 position;
    icon->GetPosition(&position);
    for (s32 i = 0; i < m_SortNum; i++) {
        nn::math::VEC3 other;
        m_SortList[i]->GetPosition(&other);
        if (position.y > other.y) {
            for (s32 j = m_SortNum - 1; j >= i; j--) {
                m_SortList[j + 1] = m_SortList[j];
            }
            m_SortList[i] = icon;
            m_SortNum++;
            return;
        }
    }
    m_SortList[m_SortNum] = icon;
    m_SortNum++;
}

// 0x00221AA0 (name is ours)
void BsMenuMapBase::SelectMarkerIcon()
{
    if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
        SelectIcon(&m_MarkerIcon, SELECT_MARKER, 0);
    }
}

// 0x00221B18 (name is ours)
const script::IWord* BsMenuMapBase::GetTourText(u32 index)
{
    const isfactory::TourType tour = GetTourType(TourData::s_pInstance->m_Tour);
    if (tour == isfactory::TOUR_TYPE_HIDE_AND_SEEK) {
        index = 8;
    } else if (tour == isfactory::TOUR_TYPE_BORROWING_RACE) {
        index = 9;
    }
    script::WordFix<21> word;
    if (index < 10) {
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->ReadWord(&word, "STR_Map_name", s_TourLabels[index], 0);
        script::UiMgr::s_pInstance->End();
    }
    static_cast<script::IWord&>(m_Text).Copy(word);
    return &m_Text;
}

// 0x00221C1C (name is ours)
void BsMenuMapBase::SelectHouseListIcon(s32 index)
{
    SelectIcon(&m_HouseListIcons[index], SELECT_HOUSE_LIST, index);
}

// 0x00221C88 (name is ours)
void BsMenuMapBase::AddBuildingIcon(s32 unitX, s32 unitZ, u8 type, bool isTouchable)
{
    MapIcon* icon = &m_BuildingIcons[m_BuildingNum];
    icon->SetType(type);
    SelectIcon(&m_BuildingIcons[m_BuildingNum], SELECT_BUILDING, m_BuildingNum);
    PlaceIcon(unitX, unitZ, icon, isTouchable);
    RebuildSortList();
}

// 0x00221D4C (name is ours)
void BsMenuMapBase::RebuildSortList()
{
    for (s32 i = 0; i < SORT_NUM; i++) {
        m_SortList[i] = NULL;
    }
    m_SortNum = 0;
    if (m_MarkerIcon.IsVisible()) {
        m_SortList[m_SortNum] = &m_MarkerIcon;
        m_SortNum++;
    }
    for (s32 i = 0; i < HOUSE_NUM; i++) {
        if (m_HouseIcons[i].IsVisible()) {
            AddToSortList(&m_HouseIcons[i]);
        }
    }
    // the shops are drawn last
    for (s32 i = 0; i < BUILDING_NUM; i++) {
        if (m_BuildingIcons[i].IsVisible() && m_BuildingIcons[i].m_Frame != TYPE_BUILDING_8) {
            AddToSortList(&m_BuildingIcons[i]);
        }
    }
    for (s32 i = 0; i < BUILDING_NUM; i++) {
        if (m_BuildingIcons[i].IsVisible() && m_BuildingIcons[i].m_Frame == TYPE_BUILDING_8) {
            AddToSortList(&m_BuildingIcons[i]);
        }
    }
}

// 0x00221EC0 (name is ours)
bool BsMenuMapBase::SelectByCursor(s32 group, bool isDecided)
{
    if (group < 0) {
        return false;
    }
    if (group < 4) {
        // the buildings of a type
        for (m_CursorIndex = 0; m_CursorIndex < BUILDING_NUM; m_CursorIndex++) {
            MapIcon* icon = &m_BuildingIcons[m_CursorIndex];
            if (icon->m_Frame != s_CursorTypes[group]) {
                continue;
            }
            if (group == 3) {
                icon->SetVisible(true);
                m_BuildingIcons[m_CursorIndex].MapIcon::Update();
                m_BuildingIcons[m_CursorIndex].MapIcon::Animate();
                break;
            }
            if (icon->IsVisible()) {
                break;
            }
        }
        if (m_CursorIndex >= BUILDING_NUM) {
            return false;
        }
    } else if (group < 5) {
        if (isDecided) {
            // a sign above the railroad crossing
            s32 i;
            for (i = 0; i < PROJECT_NUM; i++) {
                if (m_ProjectIcons[i].m_Frame == 5) {
                    break;
                }
            }
            if (i >= PROJECT_NUM) {
                return false;
            }
            m_ProjectIcons[m_ProjectNum].SetType(TYPE_37);
            m_ProjectIcons[m_ProjectNum].SetVisible(true);
            nn::math::VEC3 position = m_ProjectIcons[i].m_pIconPane->m_Translate;
            position.y += PROJECT_SIGN_OFFSET;
            m_ProjectIcons[m_ProjectNum].SetPosition(position);
            m_ProjectIcons[m_ProjectNum].m_pBoundingPane = NULL;
            m_ProjectIcons[m_ProjectNum].MapIcon::Update();
            m_ProjectIcons[m_ProjectNum].MapIcon::Animate();
            m_CursorIndex = m_ProjectNum;
            m_ProjectNum++;
        } else {
            for (m_CursorIndex = 0; m_CursorIndex < PROJECT_NUM; m_CursorIndex++) {
                MapIcon* icon = &m_ProjectIcons[m_CursorIndex];
                if (icon->m_Frame == s_CursorTypes[group] - MapIcon::s_FirstTypes[MapIcon::LAYOUT_ICON_01] &&
                    icon->IsVisible()) {
                    break;
                }
            }
            if (m_CursorIndex >= PROJECT_NUM) {
                return false;
            }
        }
    }
    MapIcon* icon;
    if (isDecided) {
        f32 x1;
        f32 x2;
        if (group < 4) {
            icon = &m_BuildingIcons[m_CursorIndex];
            if (icon->m_IsLoop == 1) {
                return false;
            }
            x1 = icon->m_pIconPane->m_Translate.x;
            x2 = icon->m_pAllPane->m_Translate.x;
            icon->StartLoop();
            m_SelectKind = SELECT_BUILDING;
            m_SelectedIndex = m_CursorIndex;
        } else if (group == 5) {
            if (m_MarkerIcon.m_IsLoop == 1) {
                return false;
            }
            x1 = m_MarkerIcon.m_pIconPane->m_Translate.x;
            x2 = m_MarkerIcon.m_pAllPane->m_Translate.x;
            m_MarkerIcon.StartLoop();
            m_SelectKind = SELECT_MARKER;
        } else if (group >= 6) {
            if (m_PlayerIcon.m_IsLoop == 1) {
                return false;
            }
            m_PlayerIcon.StartLoop();
            goto rebuild;
        } else {
            icon = &m_ProjectIcons[m_CursorIndex];
            if (icon->m_IsLoop == 1) {
                return false;
            }
            x1 = icon->m_pIconPane->m_Translate.x;
            x2 = icon->m_pAllPane->m_Translate.x;
            icon->StartLoop();
            m_SelectKind = SELECT_PROJECT;
            m_SelectedIndex = m_CursorIndex;
        }
        SoundMgr::PlaySound(SE_SYS_MAP_ICON_BLINK, (x1 + x2) / SCREEN_HALF_WIDTH);
    } else {
        if (group < 4) {
            icon = &m_BuildingIcons[m_CursorIndex];
        } else if (group == 5) {
            icon = &m_MarkerIcon;
        } else if (group >= 6) {
            icon = &m_PlayerIcon;
        } else {
            icon = &m_ProjectIcons[m_CursorIndex];
        }
        if (icon->m_IsLoop != 1) {
            return false;
        }
        icon->StopLoop();
        m_SelectKind = SELECT_NONE;
    }
rebuild:
    RebuildSortList();
    return true;
}

// 0x002223A4 (name is ours)
void BsMenuMapBase::SetupHouseListIcons(u32 listType, u32 section, bool isPlayerIconShown)
{
    FieldObjectList* list = GetFieldObjectList(listType);
    const u8* houses = Func71E484(Func537D80(), section);
    for (s32 i = 0; i < HOUSE_LIST_NUM; i++) {
        const u8* house = houses + i * 0x7DD8;
        if (!(house[0x7DD6] & 1)) {
            continue;
        }
        MapIcon* icon = &m_HouseListIcons[i];
        u8 type;
        if (Func720970(house)) {
            type = Func7209EC(house) ? 21 : 15;
        } else if (house[0x7DD7] != 4) {
            type = Func7209EC(house) ? 20 : 16;
        } else if (Func720900(house)) {
            type = 18;
        } else {
            type = Func7209EC(house) ? 19 : 17;
        }
        icon->SetType(type);
        const FieldObjectEntry entry = list->Get(i);
        PlaceIcon(entry.unitX, entry.unitZ, icon, true);
    }
    m_IsPlayerIconShown = isPlayerIconShown;
    UpdatePlayerIcon();
}

// 0x002224F4 (name is ours)
MapIcon* BsMenuMapBase::GetStructureIcon(u8 structure)
{
    MapIcon* icon = NULL;
    switch (structure) {
    // the houses of the players
    case STRUCTURE_PLAYER_1_HOUSE:
    case STRUCTURE_PLAYER_1_HOUSE + 1:
    case STRUCTURE_PLAYER_1_HOUSE + 2:
    case STRUCTURE_PLAYER_4_HOUSE:
        icon = &m_HouseIcons[structure];
        break;
    // the houses of the villagers (two id ranges)
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        icon = &m_HouseIcons[structure - 4];
        break;
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
    case 74:
    case 75:
        icon = &m_HouseIcons[structure - 62];
        break;
    case STRUCTURE_POLICE_STATION_MODERN:
    case STRUCTURE_POLICE_STATION_CLASSIC:
        icon = NextBuildingIcon(9);
        break;
    case STRUCTURE_CAFE:
        icon = NextBuildingIcon(6);
        break;
    case STRUCTURE_TOWN_HALL_CLASSIC:
    case STRUCTURE_TOWN_HALL_CLASSIC + 1:
    case STRUCTURE_TOWN_HALL_CLASSIC + 2:
    case STRUCTURE_TOWN_HALL_MODERN:
        icon = NextBuildingIcon(4);
        break;
    case STRUCTURE_STATION_CLASSIC:
    case STRUCTURE_STATION_CLASSIC + 1:
    case STRUCTURE_STATION_CLASSIC + 2:
    case STRUCTURE_STATION_MODERN:
        icon = NextBuildingIcon(7);
        break;
    case 88:
        icon = NextBuildingIcon(3);
        break;
    case STRUCTURE_TOWN_PLAZA:
        icon = NextBuildingIcon(11);
        break;
    case STRUCTURE_ISLAND_HUT:
        icon = NextBuildingIcon(5);
        break;
    case 95:
    case 198:
        icon = NextBuildingIcon(12);
        break;
    case 94:
    case 96:
    case STRUCTURE_NOOKLING_STORES:
    case STRUCTURE_GARDENING_STORE:
    case 137:
    case STRUCTURE_POST_OFFICE:
        icon = NextBuildingIcon(TYPE_BUILDING_8);
        break;
    // the bridges (four kinds each)
    case 147:
    case 151:
    case 155:
    case 159:
    case 163:
    case STRUCTURE_BRIDGE_LAST:
        icon = NextProjectIcon(22);
        break;
    case STRUCTURE_BRIDGE_FIRST:
    case 148:
    case 152:
    case 156:
    case 160:
    case 164:
        icon = NextProjectIcon(24);
        break;
    case 145:
    case 149:
    case 153:
    case 157:
    case 161:
    case 165:
        icon = NextProjectIcon(23);
        break;
    case 146:
    case 150:
    case 154:
    case 158:
    case 162:
    case 166:
        icon = NextProjectIcon(25);
        break;
    case STRUCTURE_ISLAND_STORAGE_BIN:
        icon = NextProjectIcon(26);
        break;
    case STRUCTURE_RAILROAD_CROSSING_ARMS:
        icon = NextProjectIcon(27);
        break;
    case 106:
        if (stage::IsKind(stage::KIND_TOUR, stage::GetCurrent())) {
            icon = NextProjectIcon(TYPE_PROJECT_SIGN);
        }
        break;
    }
    return icon;
}

// 0x00222AB8 (name is ours)
void BsMenuMapBase::ClearBoundings()
{
    for (s32 i = 0; i < BUILDING_NUM; i++) {
        m_BuildingIcons[i].m_pBoundingPane = NULL;
    }
    m_MarkerIcon.m_pBoundingPane = NULL;
}

// 0x00222B3C (name is ours)
void BsMenuMapBase::Draw()
{
    if (m_IsUpperScreen == 1) {
        ssys::ma::lyt::LayoutMgr::Get()->Register(m_pLayout, false);
    } else {
        ssys::ma::lyt::LayoutMgr::Get()->Register(m_pLayout, true);
    }
    for (s32 i = 0; i < PROJECT_NUM; i++) {
        if (m_ProjectIcons[i].IsVisible()) {
            m_ProjectIcons[i].MapIcon::Draw();
        }
    }
    for (s32 i = 0; i < m_SortNum; i++) {
        if (m_SortList[i]->IsVisible()) {
            m_SortList[i]->Draw();
        }
    }
    for (s32 i = 0; i < HOUSE_LIST_NUM; i++) {
        if (m_HouseListIcons[i].IsVisible()) {
            m_HouseListIcons[i].MapIcon::Draw();
        }
    }
    if (m_IsPlayerIconShown) {
        m_PlayerIcon.MapIcon::Draw();
    }
    for (s32 i = 0; i < TOUR_PLAYER_NUM; i++) {
        if (m_TourPlayerIcons[i].IsVisible()) {
            m_TourPlayerIcons[i].MapIcon::Draw();
        }
    }
}

// 0x00222C88 (name is ours)
void BsMenuMapBase::Setup(const Description* description, bool isUpperScreen)
{
    char name[64];
    m_pLayout = description->layout;
    m_pArcReader = description->arcReader;
    m_pLayout->m_pArcReader = description->arcReader;
    font::Mgr* fonts = font::Mgr::s_pInstance;
    m_pArcReader->GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                         fonts->GetFont(font::GARDEN_MSG_16));
    m_pArcReader->GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_RUBY)->getCString(),
                                                         fonts->GetFont(font::GARDEN_RUBY));
    m_IsUpperScreen = isUpperScreen;
    if (m_IsUpperScreen == 1) {
        m_pLayout->m_DrawInfo.m_LocationAdjustScale = nn::math::VEC2(UPPER_SCREEN_SCALE_X, 1.0f);
        m_pLayout->m_DrawInfo.m_Flag.isLocationAdjust = true;
    }
    std::sprintf(name, "%s.bclyt", description->name);
    m_pLayout->Build(name, NULL, CMD_CACHE_SIZE);
    m_pMapPane = m_pLayout->FindPane("N_map");
    const u32 base = m_IsIrregular ? 2 : 0;
    for (u32 i = 0; i < 2; i++) {
        std::sprintf(name, "%s_%s.bclan", description->name, s_InOutAnimNames[i + base]);
        m_InOutAnims[i].Initialize(name, m_pArcReader);
    }
    Load();
    m_Unknown0xB3C8 = -1;
    m_Unknown0xB3CC = -1;
    m_IsPlayerIconShown = stage::GetCurrent() != stage::NAME_AMIIBO_CAMERA;
    m_SelectKind = SELECT_NONE;
}

// 0x00222E90 (name is ours)
void BsMenuMapBase::Update()
{
    if (!m_IsUpdateEnabled) {
        return;
    }
    bool isTouched = false;
    bool isDecided = false;
    // only one icon reacts to the touch
    for (s32 i = 0; i < HOUSE_NUM; i++) {
        if (m_HouseIcons[i].IsVisible()) {
            SetFlagVisible(m_HouseIcons[i].m_pBoundingPane, !isTouched);
            m_HouseIcons[i].MapIcon::Update();
            if (!isTouched && m_HouseIcons[i].m_IsTouched) {
                isTouched = true;
            }
        }
    }
    if (stage::GetCurrent() != stage::NAME_AMIIBO_CAMERA) {
        for (s32 i = 0; i < BUILDING_NUM; i++) {
            if (m_BuildingIcons[i].IsVisible()) {
                SetFlagVisible(m_BuildingIcons[i].m_pBoundingPane, !isTouched);
                m_BuildingIcons[i].MapIcon::Update();
                if (!isTouched && m_BuildingIcons[i].m_IsTouched) {
                    isTouched = true;
                }
            }
        }
        if (m_MarkerIcon.IsVisible()) {
            SetFlagVisible(m_MarkerIcon.m_pBoundingPane, !isTouched);
            m_MarkerIcon.MapIcon::Update();
        }
    }
    for (s32 i = 0; i < PROJECT_NUM; i++) {
        if (m_ProjectIcons[i].IsVisible()) {
            m_ProjectIcons[i].MapIcon::Update();
        }
    }
    for (s32 i = 0; i < HOUSE_LIST_NUM; i++) {
        if (m_HouseListIcons[i].IsVisible()) {
            m_HouseListIcons[i].MapIcon::Update();
        }
    }
    for (s32 i = 0; i < TOUR_PLAYER_NUM; i++) {
        if (m_TourPlayerIcons[i].IsVisible()) {
            m_TourPlayerIcons[i].MapIcon::Update();
        }
    }
    // only one icon is decided
    for (s32 i = BUILDING_NUM - 1; i >= 0; i--) {
        if (m_BuildingIcons[i].IsVisible() && m_BuildingIcons[i].m_IsDecided == 1) {
            if (isDecided) {
                m_BuildingIcons[i].ResetAnims();
            } else {
                isDecided = true;
            }
        }
    }
    for (s32 i = HOUSE_NUM - 1; i >= 0; i--) {
        if (m_HouseIcons[i].IsVisible() && m_HouseIcons[i].m_IsDecided == 1) {
            if (isDecided) {
                m_HouseIcons[i].ResetAnims();
            } else {
                isDecided = true;
            }
        }
    }
    switch (m_SelectKind) {
    case SELECT_HOUSE:
        m_HouseIcons[m_SelectedIndex].MapIcon::Animate();
        break;
    case SELECT_BUILDING:
        m_BuildingIcons[m_SelectedIndex].MapIcon::Animate();
        break;
    case SELECT_PROJECT:
        m_ProjectIcons[m_SelectedIndex].MapIcon::Animate();
        break;
    case SELECT_HOUSE_LIST:
        m_HouseListIcons[m_SelectedIndex].MapIcon::Animate();
        break;
    case SELECT_MARKER:
        if (m_MarkerIcon.IsVisible()) {
            m_MarkerIcon.MapIcon::Animate();
        }
        break;
    }
    if (m_IsPlayerIconShown) {
        m_PlayerIcon.MapIcon::Animate();
    }
}

// 0x0022323C (name is ours)
void BsMenuMapBase::SetAcreTexture(const char* paneName, u16 acre, bool isSmall)
{
    nw::lyt::Picture* picture = m_pLayout->FindPicture(paneName);
    nw::lyt::Material* material = picture != NULL ? picture->GetMaterial(0) : NULL;
    const char* name = GetBgNameString(acre);
    sead::FixedSafeString<32> file;
    if (isSmall) {
        file.format("%s_s.bclim", name);
    } else {
        file.format("%s.bclim", name);
    }
    const nw::lyt::TextureInfo info =
        m_pArcReader->GetResourceAccessorVRAM()->nw::lyt::ArcResourceAccessor::GetTexture(file.getCString());
    if (info.physicalAddress != 0 && material != NULL) {
        material->GetTexMapAry()[0].Set(info);
        material->SetCacheDirty();
    }
}

// 0x002233B0 (name is ours)
void BsMenuMapBase::HideIcons()
{
    for (s32 i = 0; i < HOUSE_NUM; i++) {
        m_HouseIcons[i].SetVisible(false);
    }
    for (s32 i = 0; i < BUILDING_NUM; i++) {
        m_BuildingIcons[i].SetVisible(false);
    }
    m_BuildingNum = 0;
    for (s32 i = 0; i < PROJECT_NUM; i++) {
        m_ProjectIcons[i].SetVisible(false);
    }
    m_ProjectNum = 0;
}

// 0x00223478 (name is ours)
void BsMenuMapBase::Finalize()
{
    if (m_pLayout != NULL) {
        m_pLayout->UnbindAllAnimation();
    }
    for (s32 i = 0; i < HOUSE_NUM; i++) {
        m_HouseIcons[i].m_Layout.UnbindAllAnimation();
    }
    for (s32 i = 0; i < BUILDING_NUM; i++) {
        m_BuildingIcons[i].m_Layout.UnbindAllAnimation();
    }
    for (s32 i = 0; i < PROJECT_NUM; i++) {
        m_ProjectIcons[i].m_Layout.UnbindAllAnimation();
    }
    for (s32 i = 0; i < HOUSE_LIST_NUM; i++) {
        m_HouseListIcons[i].m_Layout.UnbindAllAnimation();
    }
    for (s32 i = 0; i < TOUR_PLAYER_NUM; i++) {
        m_TourPlayerIcons[i].m_Layout.UnbindAllAnimation();
    }
    if (m_MarkerIcon.IsVisible()) {
        m_MarkerIcon.m_Layout.UnbindAllAnimation();
    }
    m_PlayerIcon.m_Layout.UnbindAllAnimation();
}

// 0x00223580 (name is ours)
void BsMenuMapBase::SetInOutFrame(u32 index, f32 frame)
{
    m_pLayout->BindAnimation(&m_InOutAnims[index], m_pLayout->FindGroup(s_InOutGroups[index]), false);
    m_InOutAnims[index].ssys::ma::lyt::FrameCtrl::SetFrame(frame);
}

// 0x002235EC (name is ours)
void BsMenuMapBase::ResetInOutAnim(u32 index)
{
    m_pLayout->BindAnimation(&m_InOutAnims[index], m_pLayout->FindGroup(s_InOutGroups[index]), false);
    m_InOutAnims[index].ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
    m_pLayout->Animate();
    m_pLayout->UnbindAnimation(&m_InOutAnims[index], m_pLayout->FindGroup(s_InOutGroups[index]), false);
}

// 0x00223694
BsMenuMapBase::BsMenuMapBase()
    : m_pSelected(NULL), m_pLayout(NULL), m_pArcReader(NULL), m_pMapPane(NULL), m_IsUpperScreen(0),
      m_IsPlayerIconShown(0), m_IsUpdateEnabled(0), m_IsIrregular(0), m_SelectKind(SELECT_NONE), m_ProjectNum(0),
      m_BuildingNum(0), m_Unknown0xB3B4(0), m_CursorIndex(0), m_LoadStep(0), m_SelectedIndex(0), m_SortNum(0),
      m_Unknown0xB3C8(0), m_Unknown0xB3CC(0), m_UnitScale(1.0f), m_AcreNum(0.0f, 0.0f), m_AcreSize(1.0f, 1.0f),
      m_MapOffset(1.0f, 1.0f)
{
    for (s32 i = 0; i < SORT_NUM; i++) {
        m_SortList[i] = NULL;
    }
}

// 0x00223848 slot 0x00
// 0x00223838 (deleting dtor)
BsMenuMapBase::~BsMenuMapBase()
{
    // (only the members are destroyed)
}
