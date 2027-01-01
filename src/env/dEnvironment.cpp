#include "env/dEnvironment.h"
#include "ssys/ma/dVec3.h"

#include "Bs/dBsCharRoomViewMgr.h"
#include "Bs/dBsLightParam.h"
#include "Bs/dBsShadowExtern.h"
#include "Bs/dBsStrcMgr.h"
#include "Bs/dBsWeatherPaper.h"
#include "Bs/dBsWeatherRain.h"
#include "Bs/dBsWeatherSakura.h"
#include "Bs/dBsWeatherSnow.h"
#include "Ac/dAcNpcSpTourDeskExtern.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "bg/bg_Extern.h"
#include "netgame/dPacketId.h"
#include "netgame/netgame_Api.h"
#include "ssys/ma/ma_Math.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"

extern u8 g_SvIsSaveMemoryLocked;

namespace env {
// 0x009530CC
// (the original's static initializer 0x00795E08 computes the two steps from the frames)
State s_State = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1800, 1800,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    1.0f, 1.0f, 1.0f, 0.05f,
    0, 0,
    1.0f / s_State.islandColorFadeFrames, 1.0f / s_State.islandWeatherFadeFrames,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};

// the kinds of the flash slots (FLASH_KIND_NUM: free; the start values of the original)
// 0x00953144
u8 s_FlashKinds[FLASH_SLOT_NUM] = {12, 0, 0, 0, 0};

// the values of the season parts (time::GetSeasonPart, 23 rows; the columns: fgobj SeasonColumn; never written)
// 0x0095314C
s32 s_SeasonTable[23][10] = {
    {9, 16, 16, 8, 8, 15, 7, 8, 1, 3},
    {9, 17, 17, 9, 9, 16, 7, 9, 1, 3},
    {9, 18, 18, 10, 10, 17, 7, 10, 1, 3},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 0, 0, 1, 0, 0, 0, 0},
    {1, 2, 1, 1, 1, 2, 1, 1, 0, 0},
    {1, 2, 2, 1, 1, 3, 1, 1, 0, 0},
    {1, 3, 3, 1, 1, 4, 1, 1, 0, 0},
    {1, 3, 3, 1, 1, 5, 1, 1, 0, 0},
    {1, 3, 3, 1, 1, 6, 1, 1, 0, 0},
    {1, 3, 3, 1, 1, 7, 1, 1, 0, 0},
    {2, 4, 3, 1, 1, 8, 1, 1, 0, 0},
    {2, 4, 4, 2, 2, 9, 2, 2, 0, 0},
    {3, 6, 5, 3, 3, 10, 3, 3, 0, 1},
    {4, 7, 6, 4, 3, 11, 3, 3, 0, 1},
    {5, 8, 7, 4, 4, 11, 4, 4, 0, 1},
    {5, 9, 8, 4, 4, 11, 4, 4, 0, 1},
    {6, 10, 9, 5, 5, 12, 4, 5, 0, 2},
    {6, 11, 10, 5, 5, 12, 5, 5, 0, 2},
    {7, 12, 11, 5, 5, 12, 5, 5, 0, 2},
    {8, 14, 13, 6, 6, 13, 6, 6, 1, 2},
    {8, 15, 15, 7, 7, 14, 6, 7, 1, 2},
    {9, 16, 16, 8, 8, 15, 7, 8, 1, 3},
};

// the three season colors of each set (column SEASON_COLUMN_GROUND of the season table; the POD vector, so that the
// table is constant data as in the original)
// 0x0085F50C
extern const nn::math::VEC3_ s_SeasonColors[10][3] = {
    {{0.8f, 1.0f, 0.35f}, {0.82f, 0.71f, 0.5f}, {0.34f, 0.13f, 0.0f}},
    {{0.75f, 1.0f, 0.4f}, {0.82f, 0.71f, 0.5f}, {0.34f, 0.13f, 0.0f}},
    {{0.65f, 1.0f, 0.45f}, {0.82f, 0.71f, 0.5f}, {0.34f, 0.13f, 0.0f}},
    {{0.8f, 0.95f, 0.3f}, {0.82f, 0.71f, 0.5f}, {0.34f, 0.13f, 0.0f}},
    {{0.82f, 0.83f, 0.28f}, {0.78f, 0.66f, 0.46f}, {0.23f, 0.06f, 0.0f}},
    {{1.0f, 0.79f, 0.18f}, {0.78f, 0.63f, 0.41f}, {0.2f, 0.0f, 0.0f}},
    {{1.0f, 0.64f, 0.29f}, {0.8f, 0.65f, 0.41f}, {0.1f, 0.0f, 0.0f}},
    {{1.0f, 0.52f, 0.29f}, {0.8f, 0.65f, 0.41f}, {0.05f, 0.0f, 0.0f}},
    {{0.91f, 0.7f, 0.26f}, {0.75f, 0.65f, 0.36f}, {0.04f, 0.0f, 0.0f}},
    {{0.85f, 0.84f, 0.91f}, {0.7f, 0.6f, 0.4f}, {0.0f, 0.05f, 0.15f}},
};

// the flash slots: the frame counter, the frames of the start, of the peak and of the end
// 0x009AC638
s32 s_FlashCounters[FLASH_SLOT_NUM];
// 0x009AC64C
s32 s_FlashStarts[FLASH_SLOT_NUM];
// 0x009AC660
s32 s_FlashPeaks[FLASH_SLOT_NUM];
// 0x009AC674
u32 s_FlashEnds[FLASH_SLOT_NUM];
// the switched-on lamps of the current stage by kind
// 0x009AC688
s32 s_LampCounts[LAMP_NUM];

// the parameters of all entries, copied by Initialize (nothing reads them)
// 0x009AC6B8
sead::Color4u8 s_ParameterColors[COLOR_PARAMETER_NUM][PARAMETER_KIND_NUM][PARAMETER_HOUR_NUM];
// 0x009B10F8
f32 s_ShadowAlphas[PARAMETER_KIND_NUM][PARAMETER_HOUR_NUM];
// 0x009B1458
f32 s_FogStarts[PARAMETER_KIND_NUM][PARAMETER_HOUR_NUM];
// 0x009B17B8
f32 s_FogEnds[PARAMETER_KIND_NUM][PARAMETER_HOUR_NUM];
// 0x009B1B18
f32 s_FogStartsExhibition[PARAMETER_KIND_NUM][PARAMETER_HOUR_NUM];
// 0x009B1E78
f32 s_FogEndsExhibition[PARAMETER_KIND_NUM][PARAMETER_HOUR_NUM];
// 0x009B21D8
f32 s_Parameters1[PARAMETER_KIND_NUM][PARAMETER_HOUR_NUM];
// 0x009B2538
f32 s_Parameters2[PARAMETER_KIND_NUM][PARAMETER_HOUR_NUM];
// 0x009B2898
f32 s_LampStrengths[PARAMETER_KIND_NUM][PARAMETER_HOUR_NUM];
// 0x009B2BF8
f32 s_Parameters5[PARAMETER_KIND_NUM][PARAMETER_HOUR_NUM];
// 0x009B2F58
f32 s_AmbientScales[PARAMETER_KIND_NUM][PARAMETER_HOUR_NUM];
// 0x009B32B8
f32 s_Parameters7[PARAMETER_KIND_NUM][PARAMETER_HOUR_NUM];
// 0x009B3618
f32 s_Parameters8[PARAMETER_KIND_NUM][PARAMETER_HOUR_NUM];

// the colors (ColorId below COLOR_ARRAY_NUM)
// 0x009B3978
sead::Color4f s_Colors[COLOR_ARRAY_NUM];
// the lamp colors while they are fixed (State::isLampColorFixed; order: lamp 0, 1, 2)
// 0x009B3B38
sead::Color4f s_FixedLampColors[3];
// the fading of the lamp colors (night: the lamps are on)
// 0x009B3B68
StrcDayNight s_LampFader;
// the lamp colors before the last switch / now
// 0x009B3B84
sead::Color4f s_PrevLampColors[3];
// 0x009B3BB4
sead::Color4f s_LampColors[3];

// 0x00795E08 (static initializer)

namespace {
inline f32 Lerp(f32 a, f32 b, f32 t)
{
    return a + (b - a) * t;
}

inline const ParameterEntry& GetEntry(s32 index)
{
    return GetParameterFile()->entries[index];
}

inline u8 ToAlpha8(f32 alpha)
{
    s32 value = static_cast<s32>(alpha * 255.0f);
    if (value < 0) {
        value = 0;
    } else if (value > 255) {
        value = 255;
    }
    return value;
}

// the lamps of a kind on a stage: of the current stage from the counts, else from the room in the save data
inline s32 GetLampCount(u8 kind, stage::Name stage)
{
    if (stage::GetCurrent() == stage) {
        return s_LampCounts[kind];
    }
    if (stage::IsKind(stage::KIND_PLAYER_HOUSE, stage)) {
        SvRoom* room = Func6FA758(stage);
        if (room != NULL) {
            return room->GetLampCount(kind);
        }
    }
    return 0;
}

inline void SavePrevLampColors()
{
    for (s32 i = 0; i < 3; i++) {
        s_PrevLampColors[i] = s_LampColors[i];
    }
}

inline void SendLamp(u8 kind, stage::Name stage, bool isOn)
{
    if (netgame::IsMultiPlayer() && netgame::GetPlayerCount() > 1) {
        LampPacket packet;
        packet.stage = stage;
        packet.kind = kind;
        packet.isOn = isOn;
        netgame::EnqueuePacket(netgame::PACKET_LAMP, netgame::PLAYER_NO_TARGET_ALL, &packet, sizeof(packet));
    }
}

// a lamp color: the faded one between the previous and the current color, then towards black by the lamp strength
inline void GetLampColor(sead::Color4f* out, s32 index, f32 t)
{
    const sead::Color4f lamp = s_LampColors[index];
    sead::Color4f color;
    color = sead::Color4f::lerp(lamp, s_PrevLampColors[index], t);
    *out = sead::Color4f::lerp(color, sead::Color4f::black, 1.0f - s_State.lampStrength);
}

inline void AddFlashColor(sead::Color4f* color, const ssys::ma::Vec3& add, f32 t)
{
    const sead::Color4f flash =
        sead::Color4f::lerp(sead::Color4f(0.0f, 0.0f, 0.0f, 1.0f), sead::Color4f(add.x, add.y, add.z, 1.0f), t);
    color->r += flash.r;
    color->g += flash.g;
    color->b += flash.b;
}

inline ssys::ma::Vec3* AsVec3(sead::Color4f* color)
{
    return reinterpret_cast<ssys::ma::Vec3*>(color);
}

inline sead::Color4f ToColor4f(const nn::math::VEC3_& color)
{
    return sead::Color4f(color.x, color.y, color.z, 1.0f);
}

inline void ToColor4u8(sead::Color4u8* out, const sead::Color4f& color)
{
    sead::Color4u8 bytes;
    bytes.setColor4f(color);
    *out = bytes;
}
} // namespace

// 0x001E5EB8 (name is ours)
sead::Color4f GetColor(u32 id)
{
    if (id < COLOR_ARRAY_NUM) {
        return s_Colors[id];
    }
    if (id == COLOR_PARTICLE_LIGHT) {
        const f32 scale = s_State.parameter1;
        sead::Color4f color((s_Colors[COLOR_UNKNOWN_0].r + s_Colors[COLOR_AMBIENT].r) * scale,
                            (s_Colors[COLOR_UNKNOWN_0].g + s_Colors[COLOR_AMBIENT].g) * scale,
                            (s_Colors[COLOR_UNKNOWN_0].b + s_Colors[COLOR_AMBIENT].b) * scale, 1.0f);
        color.adjustOverflow_();
        return color;
    }
    sead::Color4f color;
    const f32 t = s_LampFader.m_IsNight ? 1.0f - s_LampFader.m_Value : s_LampFader.m_Value;
    if (id == COLOR_LAMP_1) {
        if (s_State.isLampColorFixed) {
            return s_FixedLampColors[1];
        }
        GetLampColor(&color, 1, t);
    } else if (id == COLOR_LAMP_2) {
        if (s_State.isLampColorFixed) {
            return s_FixedLampColors[2];
        }
        GetLampColor(&color, 2, t);
    } else if (id == COLOR_LAMP_0) {
        if (s_State.isLampColorFixed) {
            return s_FixedLampColors[0];
        }
        GetLampColor(&color, 0, t);
    } else {
        color = sead::Color4f::black;
    }
    return color;
}

// 0x001E615C (name is ours)
void Initialize()
{
    BsWeatherRain::LoadShader();
    BsWeatherSnow::LoadShader();
    BsWeatherPaper::LoadShader();
    BsWeatherSakura::LoadShader();
    LoadCatalogLightParams();
    if (GetParameterFile() == NULL) {
        return;
    }
    for (s32 hour = 0; hour < PARAMETER_HOUR_NUM; hour++) {
        for (s32 kind = 0; kind < PARAMETER_KIND_NUM; kind++) {
            const s32 index = hour + kind * PARAMETER_HOUR_NUM;
            for (s32 i = 0; i < static_cast<s32>(COLOR_PARAMETER_NUM); i++) {
                sead::Color4u8& color = s_ParameterColors[i][kind][hour];
                color.r = GetEntry(index).colors[i][0];
                color.g = GetEntry(index).colors[i][1];
                color.b = GetEntry(index).colors[i][2];
                color.a = GetEntry(index).colors[i][3];
            }
            s_ShadowAlphas[kind][hour] = GetEntry(index).values[VALUE_SHADOW_ALPHA];
            s_FogStarts[kind][hour] = GetEntry(index).values[VALUE_FOG_START];
            s_FogEnds[kind][hour] = GetEntry(index).values[VALUE_FOG_END];
            s_FogStartsExhibition[kind][hour] = GetEntry(index).values[VALUE_FOG_START_EXHIBITION];
            s_FogEndsExhibition[kind][hour] = GetEntry(index).values[VALUE_FOG_END_EXHIBITION];
            s_Parameters1[kind][hour] = GetEntry(index).values[VALUE_PARAMETER_1];
            s_Parameters2[kind][hour] = GetEntry(index).values[VALUE_PARAMETER_2];
            s_LampStrengths[kind][hour] = GetEntry(index).values[VALUE_LAMP_STRENGTH];
            s_Parameters5[kind][hour] = GetEntry(index).values[VALUE_PARAMETER_5];
            s_AmbientScales[kind][hour] = GetEntry(index).values[VALUE_AMBIENT_SCALE];
            s_Parameters7[kind][hour] = GetEntry(index).values[VALUE_PARAMETER_7];
            s_Parameters8[kind][hour] = GetEntry(index).values[VALUE_PARAMETER_8];
        }
    }
}

// 0x001E6384 (name is ours)
void RequestUpdate()
{
    s_State.timer = 1;
    s_State.isUpdateRequested = 1;
}

// 0x001E639C (name is ours)
void RequestUpdateIn(s32 frames)
{
    s_State.timer = frames + 1;
}

// 0x001E63B0 (name is ours)
void GetColor4u8(sead::Color4u8* out, u32 id)
{
    ToColor4u8(out, GetColor(id));
}

// 0x001E641C (name is ours)
f32 GetFogStart()
{
    return s_State.fogStart;
}

// 0x001E642C (name is ours)
s32 GetSeasonValue(u8 part, s32 column)
{
    return s_SeasonTable[part][column];
}

// 0x001E6444 (name is ours)
s32 GetCurrentSeasonValue(s32 column)
{
    nn::fnd::DateTimeParameters date;
    time::Func3004A8(&date);
    return s_SeasonTable[time::GetSeasonPart(date)][column];
}

// 0x001E6488 (name is ours)
void Update()
{
    if (g_SvIsSaveMemoryLocked) {
        return;
    }
    if (time::IsFrozen()) {
        return;
    }
    if (time::IsFlagBit3()) {
        return;
    }
    if (s_State.isPaused) {
        return;
    }
    const bool isFading = s_LampFader.Update();
    if (--s_State.timer <= 0 || s_State.isUpdateRequested) {
        s_State.timer = UPDATE_INTERVAL;
        UpdateTime();
        if (stage::IsKind(stage::KIND_ISLAND_DEMO, stage::GetCurrent())) {
            UpdateIslandDemo();
        }
        UpdateFlashes();
        UpdateLampColors();
    } else {
        UpdateFlashes();
        if (isFading) {
            UpdateLampColors();
        }
    }
    if (s_State.isUpdateRequested) {
        if (g_pOutdoorViewMgr != NULL) {
            Func14FE28(g_pOutdoorViewMgr);
        }
        void* indoorViewMgr = Func285104();
        if (indoorViewMgr != NULL) {
            Func14FE30(indoorViewMgr);
        }
        if (BsCharRoomViewMgr::s_pInstance != NULL) {
            BsCharRoomViewMgr::s_pInstance->UpdateLights();
        }
    }
}

// 0x001E65B8 (name is ours)
f32 GetWeatherValue896180()
{
    return s_State.weatherValue896180;
}

// 0x001E65C8 (name is ours)
f32 GetParameter7()
{
    return s_State.parameter7;
}

// 0x001E65D8 (name is ours)
void TurnOnLamp(u8 kind, bool isRestore, stage::Name stage, bool send, bool isDelayed)
{
    if (stage::GetCurrent() == stage) {
        SavePrevLampColors();
        s_LampCounts[kind]++;
        s_LampFader.FadeToNight(!isRestore, isDelayed);
        UpdateLampColors();
    }
    if (isRestore) {
        // a room light switches the other one off
        if (stage::IsKind(stage::KIND_NPC_HOUSE, stage) || stage::IsKind(stage::KIND_RV_CAR_ENVIRONMENT, stage)) {
            if (kind != LAMP_FLUORESCENT) {
                if (GetLampCount(LAMP_FLUORESCENT, stage) > 0) {
                    TurnOffLamp(LAMP_FLUORESCENT, isRestore, stage, true);
                }
                if (kind == LAMP_INCANDESCENT) {
                    return;
                }
            }
            if (GetLampCount(LAMP_INCANDESCENT, stage) > 0) {
                TurnOffLamp(LAMP_INCANDESCENT, isRestore, stage, true);
            }
        }
    } else {
        if (stage::IsKind(stage::KIND_PLAYER_HOUSE, stage)) {
            SvRoom* room = Func6FA758(stage);
            if (room != NULL) {
                room->TurnOnLamp(kind);
            }
        }
        if (send) {
            SendLamp(kind, stage, true);
        }
    }
}

// 0x001E6844 (name is ours)
void SetRoomLightOn(bool isRestore, stage::Name stage)
{
    if (IsFluorescentRoom(stage)) {
        TurnOnLamp(LAMP_FLUORESCENT, isRestore, stage, true, true);
    } else {
        TurnOnLamp(LAMP_INCANDESCENT, isRestore, stage, true, false);
    }
}

// 0x001E6898 (name is ours)
void StartFlash(u8 kind, s32 start, s32 peak, s32 end)
{
    for (s32 i = 0; i < FLASH_SLOT_NUM; i++) {
        if (s_FlashCounters[i] == 0) {
            s_FlashKinds[i] = kind;
            s_FlashStarts[i] = start;
            s_FlashPeaks[i] = peak;
            s_FlashEnds[i] = end;
            break;
        }
    }
    s_State.timer = 1;
}

// 0x001E6970 (name is ours)
void UpdateTime()
{
    if (GetParameterFile() == NULL) {
        return;
    }
    if (s_State.isPaused) {
        return;
    }
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    nn::fnd::DateTimeParameters next = date;
    Func312848(&next, 0, 1, 0, 0);
    const weather::Weather weather = weather::GetWeather(date);
    const weather::Weather nextWeather = weather::GetWeather(next);
    const s32 kind = GetParameterKind(weather::GetCurrentWeather(), weather::GetPattern(date));
    const s32 nextKind = GetParameterKind(nextWeather, weather::GetPattern(next));
    const f32 t = (date.minute * 60 + date.second) * (1.0f / 3600);

    s32 index;
    s32 nextIndex;
    if (stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_PLAYER_BASEMENT ||
        stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_CHIP_TUTORIAL ||
        stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_MUSEUM_SHOWROOM) {
        index = PARAMETER_CONSTANT_ENTRY;
        nextIndex = PARAMETER_CONSTANT_ENTRY;
    } else {
        index = date.hour + kind * PARAMETER_HOUR_NUM;
        nextIndex = next.hour + nextKind * PARAMETER_HOUR_NUM;
    }

    for (s32 i = 0; i < static_cast<s32>(COLOR_PARAMETER_NUM); i++) {
        const u8* color = GetEntry(index).colors[i];
        const u8* nextColor = GetEntry(nextIndex).colors[i];
        s_Colors[i].r = ((1.0f - t) * color[0] + t * nextColor[0]) * (1.0f / 255);
        s_Colors[i].g = ((1.0f - t) * color[1] + t * nextColor[1]) * (1.0f / 255);
        s_Colors[i].b = ((1.0f - t) * color[2] + t * nextColor[2]) * (1.0f / 255);
        s_Colors[i].a = 1.0f;
    }
    {
        const sead::Color4f color = weather::GetColor89619C(weather);
        const sead::Color4f nextColor = weather::GetColor89619C(nextWeather);
        s_Colors[COLOR_WEATHER_0] = sead::Color4f::lerp(color, nextColor, t);
    }
    {
        const sead::Color4f color = weather::GetColor89620C(weather);
        const sead::Color4f nextColor = weather::GetColor89620C(nextWeather);
        s_Colors[COLOR_WEATHER_1] = sead::Color4f::lerp(color, nextColor, t);
    }
    {
        const sead::Color4f color = weather::GetColor89627C(weather);
        const sead::Color4f nextColor = weather::GetColor89627C(nextWeather);
        s_Colors[COLOR_WEATHER_2] = sead::Color4f::lerp(color, nextColor, t);
    }
    {
        nn::fnd::DateTimeParameters today;
        time::Func3004A8(&today);
        const nn::math::VEC3_* season = s_SeasonColors[s_SeasonTable[time::GetSeasonPart(today)][0]];
        s_Colors[COLOR_SEASON_0] = ToColor4f(season[0]);
        s_Colors[COLOR_SEASON_1] = ToColor4f(season[1]);
        s_Colors[COLOR_SEASON_2] = ToColor4f(season[2]);
    }

    if (!s_State.isShadowAlphaFixed) {
        s_State.shadowAlpha =
            Lerp(GetEntry(index).values[VALUE_SHADOW_ALPHA], GetEntry(nextIndex).values[VALUE_SHADOW_ALPHA], t);
        s_State.shadowAlpha8 = ToAlpha8(s_State.shadowAlpha);
    }
    if (stage::IsKind(stage::KIND_EXHIBITION, stage::GetCurrent())) {
        s_State.fogStart = Lerp(GetEntry(index).values[VALUE_FOG_START_EXHIBITION],
                                GetEntry(nextIndex).values[VALUE_FOG_START_EXHIBITION], t);
    } else {
        s_State.fogStart = Lerp(GetEntry(index).values[VALUE_FOG_START], GetEntry(nextIndex).values[VALUE_FOG_START], t);
    }
    if (stage::IsKind(stage::KIND_EXHIBITION, stage::GetCurrent())) {
        s_State.fogEnd = Lerp(GetEntry(index).values[VALUE_FOG_END_EXHIBITION],
                              GetEntry(nextIndex).values[VALUE_FOG_END_EXHIBITION], t);
    } else {
        s_State.fogEnd = Lerp(GetEntry(index).values[VALUE_FOG_END], GetEntry(nextIndex).values[VALUE_FOG_END], t);
    }
    s_State.parameter1 =
        Lerp(GetEntry(index).values[VALUE_PARAMETER_1], GetEntry(nextIndex).values[VALUE_PARAMETER_1], t);
    {
        const f32 scale = Lerp(weather::GetValue896164(weather), weather::GetValue896164(nextWeather), t);
        const f32 value = GetEntry(index).values[VALUE_PARAMETER_2] * scale;
        s_State.parameter2 = Lerp(value, GetEntry(nextIndex).values[VALUE_PARAMETER_2] * scale, t);
    }
    s_State.parameter3 = GetEntry(index).values[VALUE_PARAMETER_3];
    if (stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_PLAYER_HOUSE ||
        stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_NPC_HOUSE ||
        stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_CAMPING_CAR ||
        stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_CHIP_TUTORIAL) {
        s_State.lampStrength =
            Lerp(GetEntry(index).values[VALUE_LAMP_STRENGTH], GetEntry(nextIndex).values[VALUE_LAMP_STRENGTH], t);
    } else {
        s_State.lampStrength = GetEntry(PARAMETER_CONSTANT_ENTRY).values[VALUE_LAMP_STRENGTH];
    }
    {
        const f32 prev = s_State.parameter5;
        if (!stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
            s_State.parameter5 = 0.0f;
        } else {
            s_State.parameter5 =
                Lerp(GetEntry(index).values[VALUE_PARAMETER_5], GetEntry(nextIndex).values[VALUE_PARAMETER_5], t);
        }
        s_State.isParameter5Changed = prev != s_State.parameter5;
    }
    if (s_State.isAmbientScaleSet) {
        s_State.ambientScale =
            Lerp(GetEntry(index).values[VALUE_AMBIENT_SCALE], GetEntry(nextIndex).values[VALUE_AMBIENT_SCALE], t);
        s_State.timer = 1;
    } else if (s_State.ambientScale < 1.0f) {
        s_State.ambientScale += s_State.ambientScaleStep;
        if (s_State.ambientScale > 1.0f) {
            s_State.ambientScale = 1.0f;
        }
        s_State.timer = 1;
    }
    if (s_State.ambientScale < 1.0f) {
        s_Colors[COLOR_AMBIENT].r *= s_State.ambientScale;
        s_Colors[COLOR_AMBIENT].g *= s_State.ambientScale;
        s_Colors[COLOR_AMBIENT].b *= s_State.ambientScale;
    }
    s_State.parameter7 =
        Lerp(GetEntry(index).values[VALUE_PARAMETER_7], GetEntry(nextIndex).values[VALUE_PARAMETER_7], t);
    s_State.parameter8 =
        Lerp(GetEntry(index).values[VALUE_PARAMETER_8], GetEntry(nextIndex).values[VALUE_PARAMETER_8], t);
    s_State.weatherValue8960BC = Lerp(weather::GetValue8960BC(weather), weather::GetValue8960BC(nextWeather), t);
    s_State.weatherValue8960D8 = Lerp(weather::GetValue8960D8(weather), weather::GetValue8960D8(nextWeather), t);
    s_State.weatherValue8960F4 = Lerp(weather::GetValue8960F4(weather), weather::GetValue8960F4(nextWeather), t);
    s_State.weatherValue896110 = Lerp(weather::GetValue896110(weather), weather::GetValue896110(nextWeather), t);
    s_State.weatherValue89612C = Lerp(weather::GetValue89612C(weather), weather::GetValue89612C(nextWeather), t);
    s_State.weatherValue896148 = Lerp(weather::GetValue896148(weather), weather::GetValue896148(nextWeather), t);
    s_State.weatherValue896180 = Lerp(weather::GetValue896180(weather), weather::GetValue896180(nextWeather), t);
    s_State.isLightColorChanged = true;
    s_State.isFogColorChanged = true;
}

// 0x001E7244 (name is ours)
void CountLightFurniture(stage::Name stage)
{
    if (stage::GetCurrent() == stage) {
        s_State.lightFurnitureCount++;
    }
    if (stage::IsKind(stage::KIND_PLAYER_HOUSE, stage)) {
        SvRoom* room = Func6FA758(stage);
        if (room != NULL) {
            room->CountLightFurniture();
        }
    }
}

// 0x001E72A4 (name is ours)
f32 GetWeatherValue896148()
{
    return s_State.weatherValue896148;
}

// 0x001E72B4 (name is ours)
f32 GetWeatherValue896110()
{
    return s_State.weatherValue896110;
}

// 0x001E72C4 (name is ours)
f32 GetParameter8()
{
    return s_State.parameter8;
}

// 0x001E73B0 (name is ours)
void TurnOffLamp(u8 kind, bool isRestore, stage::Name stage, bool send)
{
    if (stage::GetCurrent() == stage && s_LampCounts[kind] > 0) {
        SavePrevLampColors();
        s_LampCounts[kind]--;
        s_LampFader.FadeToDay(!isRestore);
        UpdateLampColors();
    }
    if (isRestore) {
        return;
    }
    if (stage::IsKind(stage::KIND_PLAYER_HOUSE, stage)) {
        SvRoom* room = Func6FA758(stage);
        if (room != NULL) {
            room->TurnOffLamp(kind);
        }
    }
    if (send) {
        SendLamp(kind, stage, false);
    }
}

// 0x001E7514 (name is ours)
void SetRoomLightOff(bool isRestore, stage::Name stage)
{
    TurnOffLamp(IsFluorescentRoom(stage) ? LAMP_FLUORESCENT : LAMP_INCANDESCENT, isRestore, stage, true);
}

// 0x001E7554 (name is ours)
void TurnOnFluorescentLight(bool isRestore, stage::Name stage)
{
    TurnOnLamp(LAMP_FLUORESCENT, isRestore, stage, true, true);
}

// 0x001E7574 (name is ours)
void UpdateLampColors()
{
    ssys::ma::Vec3 sum(0.0f, 0.0f, 0.0f);
    for (s32 i = 0; i < LAMP_FURNITURE_NUM; i++) {
        sum.x += GetLampColorFile()->entries[i].colors[0].x * s_LampCounts[i];
        sum.y += GetLampColorFile()->entries[i].colors[0].y * s_LampCounts[i];
        sum.z += GetLampColorFile()->entries[i].colors[0].z * s_LampCounts[i];
    }
    if (GetLampCount(LAMP_FLUORESCENT, stage::GetCurrent()) > 0) {
        sum.x += GetColor(COLOR_FLUORESCENT_LIGHT_0).r;
        sum.y += GetColor(COLOR_FLUORESCENT_LIGHT_0).g;
        sum.z += GetColor(COLOR_FLUORESCENT_LIGHT_0).b;
    }
    if (GetLampCount(LAMP_INCANDESCENT, stage::GetCurrent()) > 0) {
        sum.x += GetColor(COLOR_INCANDESCENT_LIGHT_0).r;
        sum.y += GetColor(COLOR_INCANDESCENT_LIGHT_0).g;
        sum.z += GetColor(COLOR_INCANDESCENT_LIGHT_0).b;
    }
    s_LampColors[0] = sead::Color4f(sum.x, sum.y, sum.z, 1.0f);
    ssys::ma::LimitToOne(AsVec3(&s_LampColors[0]));

    sum = ssys::ma::Vec3(0.0f, 0.0f, 0.0f);
    for (s32 i = 0; i < LAMP_FURNITURE_NUM; i++) {
        sum.x += GetLampColorFile()->entries[i].colors[1].x * s_LampCounts[i];
        sum.y += GetLampColorFile()->entries[i].colors[1].y * s_LampCounts[i];
        sum.z += GetLampColorFile()->entries[i].colors[1].z * s_LampCounts[i];
    }
    s_LampColors[1] = sead::Color4f(sum.x, sum.y, sum.z, 1.0f);
    ssys::ma::LimitToOne(AsVec3(&s_LampColors[1]));

    sead::Color4f base = GetColor(COLOR_UNKNOWN_1);
    base.r *= 0.5f;
    base.g *= 0.5f;
    base.b *= 0.5f;
    sum = ssys::ma::Vec3(base.r, base.g, base.b);
    for (s32 i = 0; i < LAMP_FURNITURE_NUM; i++) {
        sum.x += GetLampColorFile()->entries[i].colors[2].x * s_LampCounts[i];
        sum.y += GetLampColorFile()->entries[i].colors[2].y * s_LampCounts[i];
        sum.z += GetLampColorFile()->entries[i].colors[2].z * s_LampCounts[i];
    }
    if (GetLampCount(LAMP_FLUORESCENT, stage::GetCurrent()) > 0) {
        sum.x += GetColor(COLOR_FLUORESCENT_LIGHT_2).r;
        sum.y += GetColor(COLOR_FLUORESCENT_LIGHT_2).g;
        sum.z += GetColor(COLOR_FLUORESCENT_LIGHT_2).b;
    }
    if (GetLampCount(LAMP_INCANDESCENT, stage::GetCurrent()) > 0) {
        sum.x += GetColor(COLOR_INCANDESCENT_LIGHT_2).r;
        sum.y += GetColor(COLOR_INCANDESCENT_LIGHT_2).g;
        sum.z += GetColor(COLOR_INCANDESCENT_LIGHT_2).b;
    }
    base.r = sum.x;
    base.g = sum.y;
    base.b = sum.z;
    base.a = 1.0f;
    ssys::ma::LimitToOne(AsVec3(&base));
    s_LampColors[2] = base;
}

// 0x001E7A5C (name is ours)
f32 GetParameter5()
{
    return s_State.parameter5;
}

// 0x001E7A6C (name is ours)
void TurnOnIncandescentLight(bool isRestore, stage::Name stage)
{
    TurnOnLamp(LAMP_INCANDESCENT, isRestore, stage, true, false);
}

// 0x001E7A90 (name is ours)
void SetShadowAlpha(u8 alpha)
{
    s_State.isShadowAlphaFixed = 1;
    s_State.shadowAlpha8 = alpha;
    s_State.shadowAlpha = alpha * (1.0f / 255);
}

// 0x001E7AC0 (name is ours)
bool IsRoomLightOn(stage::Name stage)
{
    return GetLampCount(LAMP_FLUORESCENT, stage) > 0 || GetLampCount(LAMP_INCANDESCENT, stage) > 0;
}

// 0x001E7B78 (name is ours)
f32 GetWeatherValue89612C()
{
    return s_State.weatherValue89612C;
}

// 0x001E7B88 (name is ours)
f32 GetParameter3()
{
    return s_State.parameter3;
}

// 0x001E7B98 (name is ours)
void Pause()
{
    s_State.isPaused = true;
}

// 0x001E7BAC (name is ours)
void UpdateIslandDemo()
{
    if (GetParameterFile() == NULL) {
        return;
    }
    s_State.timer = 1;
    if (netgame::GetNetgameType() != netgame::TYPE_RANDOM_MATCH && s_State.isInitialized) {
        // leaving the island the colors fade back to the town
        if (stage::GetCurrent() == stage::NAME_SEA_RETURN) {
            s_State.islandColorFade -= s_State.islandColorFadeStep;
            if (s_State.islandColorFade < 0.0f) {
                s_State.islandColorFade = 0.0f;
            }
        } else {
            s_State.islandColorFade += s_State.islandColorFadeStep;
            if (s_State.islandColorFade > 1.0f) {
                s_State.islandColorFade = 1.0f;
            }
        }
        if (stage::GetCurrent() == stage::NAME_SEA_RETURN) {
            s_State.islandWeatherFade -= s_State.islandWeatherFadeStep;
            if (s_State.islandWeatherFade < 0.0f) {
                s_State.islandWeatherFade = 0.0f;
            }
        } else {
            s_State.islandWeatherFade += s_State.islandWeatherFadeStep;
            if (s_State.islandWeatherFade > 1.0f) {
                s_State.islandWeatherFade = 1.0f;
            }
        }
    }
    nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
    nn::fnd::DateTimeParameters next = date;
    Func312848(&next, 0, 1, 0, 0);
    const weather::Weather weather = weather::GetIslandWeather(date);
    const weather::Weather nextWeather = weather::GetIslandWeather(next);
    const s32 kind = GetParameterKind(weather, weather::GetIslandPattern(date));
    const s32 nextKind = GetParameterKind(nextWeather, weather::GetIslandPattern(next));
    const f32 t = (date.minute * 60 + date.second) * (1.0f / 3600);

    s32 index;
    s32 nextIndex;
    if (stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_PLAYER_BASEMENT ||
        stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_CHIP_TUTORIAL ||
        stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_MUSEUM_SHOWROOM) {
        index = PARAMETER_CONSTANT_ENTRY;
        nextIndex = PARAMETER_CONSTANT_ENTRY;
    } else {
        index = date.hour + kind * PARAMETER_HOUR_NUM;
        nextIndex = next.hour + nextKind * PARAMETER_HOUR_NUM;
    }

    for (s32 i = 0; i < static_cast<s32>(COLOR_PARAMETER_NUM); i++) {
        sead::Color4u8 bytes;
        bytes.r = GetEntry(index).colors[i][0];
        bytes.g = GetEntry(index).colors[i][1];
        bytes.b = GetEntry(index).colors[i][2];
        const sead::Color4f color(bytes.getR() * (1.0f / 255), bytes.getG() * (1.0f / 255),
                                  bytes.getB() * (1.0f / 255), 1.0f);
        bytes.r = GetEntry(nextIndex).colors[i][0];
        bytes.g = GetEntry(nextIndex).colors[i][1];
        bytes.b = GetEntry(nextIndex).colors[i][2];
        const sead::Color4f nextColor(bytes.getR() * (1.0f / 255), bytes.getG() * (1.0f / 255),
                                      bytes.getB() * (1.0f / 255), 1.0f);
        const sead::Color4f island = sead::Color4f::lerp(color, nextColor, t);
        s_Colors[i] = sead::Color4f::lerp(s_Colors[i], island, s_State.islandColorFade);
    }
    {
        const sead::Color4f color = weather::GetColor89619C(weather);
        const sead::Color4f nextColor = weather::GetColor89619C(nextWeather);
        const sead::Color4f island = sead::Color4f::lerp(color, nextColor, t);
        s_Colors[COLOR_WEATHER_0] = sead::Color4f::lerp(s_Colors[COLOR_WEATHER_0], island, s_State.islandColorFade);
    }
    {
        const sead::Color4f color = weather::GetColor89620C(weather);
        const sead::Color4f nextColor = weather::GetColor89620C(nextWeather);
        const sead::Color4f island = sead::Color4f::lerp(color, nextColor, t);
        s_Colors[COLOR_WEATHER_1] = sead::Color4f::lerp(s_Colors[COLOR_WEATHER_1], island, s_State.islandColorFade);
    }
    {
        const sead::Color4f color = weather::GetColor89627C(weather);
        const sead::Color4f nextColor = weather::GetColor89627C(nextWeather);
        const sead::Color4f island = sead::Color4f::lerp(color, nextColor, t);
        s_Colors[COLOR_WEATHER_2] = sead::Color4f::lerp(s_Colors[COLOR_WEATHER_2], island, s_State.islandColorFade);
    }

    s_State.shadowAlpha = Lerp(s_State.shadowAlpha,
                               Lerp(GetEntry(index).values[VALUE_SHADOW_ALPHA],
                                    GetEntry(nextIndex).values[VALUE_SHADOW_ALPHA], t),
                               s_State.islandColorFade);
    s_State.shadowAlpha8 = ToAlpha8(s_State.shadowAlpha);
    s_State.fogStart = Lerp(s_State.fogStart,
                            Lerp(GetEntry(index).values[VALUE_FOG_START], GetEntry(nextIndex).values[VALUE_FOG_START], t),
                            s_State.islandColorFade);
    s_State.fogEnd = Lerp(s_State.fogEnd,
                          Lerp(GetEntry(index).values[VALUE_FOG_END], GetEntry(nextIndex).values[VALUE_FOG_END], t),
                          s_State.islandColorFade);
    s_State.parameter1 = Lerp(
        s_State.parameter1,
        Lerp(GetEntry(index).values[VALUE_PARAMETER_1], GetEntry(nextIndex).values[VALUE_PARAMETER_1], t),
        s_State.islandColorFade);
    {
        const f32 scale = Lerp(weather::GetValue896164(weather), weather::GetValue896164(nextWeather), t);
        const f32 value = GetEntry(index).values[VALUE_PARAMETER_2] * scale;
        s_State.parameter2 = Lerp(s_State.parameter2,
                                  Lerp(value, GetEntry(nextIndex).values[VALUE_PARAMETER_2] * scale, t),
                                  s_State.islandColorFade);
    }
    s_State.weatherValue8960BC =
        Lerp(s_State.weatherValue8960BC,
             Lerp(weather::GetValue8960BC(weather), weather::GetValue8960BC(nextWeather), t), s_State.islandColorFade);
    s_State.weatherValue8960D8 =
        Lerp(s_State.weatherValue8960D8,
             Lerp(weather::GetValue8960D8(weather), weather::GetValue8960D8(nextWeather), t), s_State.islandColorFade);
    s_State.weatherValue8960F4 =
        Lerp(s_State.weatherValue8960F4,
             Lerp(weather::GetValue8960F4(weather), weather::GetValue8960F4(nextWeather), t), s_State.islandColorFade);
    s_State.weatherValue896110 =
        Lerp(s_State.weatherValue896110,
             Lerp(weather::GetValue896110(weather), weather::GetValue896110(nextWeather), t), s_State.islandColorFade);
    s_State.weatherValue89612C =
        Lerp(s_State.weatherValue89612C,
             Lerp(weather::GetValue89612C(weather), weather::GetValue89612C(nextWeather), t), s_State.islandColorFade);
    s_State.weatherValue896148 =
        Lerp(s_State.weatherValue896148,
             Lerp(weather::GetValue896148(weather), weather::GetValue896148(nextWeather), t), s_State.islandColorFade);
    s_State.weatherValue896180 =
        Lerp(s_State.weatherValue896180,
             Lerp(weather::GetValue896180(weather), weather::GetValue896180(nextWeather), t), s_State.islandColorFade);
}

// 0x001E838C (name is ours)
f32 GetWeatherValue8960F4()
{
    return s_State.weatherValue8960F4;
}

// 0x001E839C (name is ours)
u8 GetShadowAlpha8()
{
    return s_State.shadowAlpha8;
}

// 0x001E83AC (name is ours)
f32 GetParameter2()
{
    return s_State.parameter2;
}

// 0x001E83BC (name is ours)
f32 GetShadowAlpha(bool)
{
    return s_State.shadowAlpha;
}

// 0x001E83CC (name is ours)
bool IsPaused()
{
    return s_State.isPaused;
}

// 0x001E83DC (name is ours)
void Resume()
{
    s_State.isPaused = false;
}

// 0x001E83F0 (name is ours)
f32 GetIslandWeatherFade()
{
    return s_State.islandWeatherFade;
}

// 0x001E8400 (name is ours)
bool IsFluorescentRoom(stage::Name stage)
{
    return stage == stage::NAME_PLAYER_HOUSE_0_BF || stage == stage::NAME_PLAYER_HOUSE_1_BF ||
           stage == stage::NAME_PLAYER_HOUSE_2_BF || stage == stage::NAME_PLAYER_HOUSE_3_BF ||
           stage == stage::NAME_MODEL_HOUSE_BF;
}

// 0x001E842C (name is ours)
void UpdateFlashes()
{
    if (GetFlashColorFile() == NULL) {
        return;
    }
    for (s32 i = 0; i < FLASH_SLOT_NUM; i++) {
        if (s_FlashKinds[i] >= FLASH_KIND_NUM) {
            continue;
        }
        const s32 counter = ++s_FlashCounters[i];
        if (static_cast<u32>(counter) >= s_FlashEnds[i]) {
            s_FlashCounters[i] = 0;
            s_FlashKinds[i] = FLASH_KIND_NUM;
            s_FlashStarts[i] = 0;
            s_FlashPeaks[i] = 0;
            s_FlashEnds[i] = 0;
            continue;
        }
        if (counter < s_FlashStarts[i]) {
            continue;
        }
        f32 t;
        if (s_FlashPeaks[i] <= counter) {
            t = 1.0f - static_cast<f32>(counter - s_FlashPeaks[i]) /
                           static_cast<f32>(static_cast<s32>(s_FlashEnds[i]) - s_FlashPeaks[i]);
        } else {
            t = 1.0f - static_cast<f32>(s_FlashPeaks[i] - counter) / static_cast<f32>(s_FlashPeaks[i] - s_FlashStarts[i]);
        }
        const FlashColorEntry& entry = GetFlashColorFile()->entries[s_FlashKinds[i]];
        AddFlashColor(&s_Colors[COLOR_UNKNOWN_0], entry.colors[0], t);
        AddFlashColor(&s_Colors[COLOR_UNKNOWN_1], entry.colors[1], t);
        AddFlashColor(&s_Colors[COLOR_AMBIENT], entry.colors[2], t);
        AddFlashColor(&s_Colors[COLOR_UNKNOWN_2], entry.colors[3], t);
        AddFlashColor(&s_Colors[COLOR_WINDOW_0], entry.colors[4], t);
        AddFlashColor(&s_Colors[COLOR_WINDOW_1], entry.colors[5], t);
        if (!s_State.isShadowAlphaFixed) {
            s_State.shadowAlpha += Lerp(0.0f, entry.shadowAlpha, t);
            s_State.shadowAlpha8 = ToAlpha8(s_State.shadowAlpha);
        }
        s_State.timer = 1;
    }
    ssys::ma::LimitToOne(AsVec3(&s_Colors[COLOR_UNKNOWN_0]));
    ssys::ma::LimitToOne(AsVec3(&s_Colors[COLOR_UNKNOWN_1]));
    ssys::ma::LimitToOne(AsVec3(&s_Colors[COLOR_AMBIENT]));
    ssys::ma::LimitToOne(AsVec3(&s_Colors[COLOR_UNKNOWN_2]));
    ssys::ma::LimitToOne(AsVec3(&s_Colors[COLOR_WINDOW_0]));
    ssys::ma::LimitToOne(AsVec3(&s_Colors[COLOR_WINDOW_1]));
}

// 0x001E8844 (name is ours)
bool IsParameter5Changed()
{
    return s_State.isParameter5Changed;
}

// 0x001E8854 (name is ours)
f32 GetWeatherValue8960BC()
{
    return s_State.weatherValue8960BC;
}

// 0x001E8864 (name is ours)
f32 GetWeatherValue8960D8()
{
    return s_State.weatherValue8960D8;
}

// 0x001E8874 (name is ours)
ParameterKind GetParameterKind(u8 weather, u8 pattern)
{
    if (pattern == weather::PATTERN_SUMMER_SOLSTICE) {
        return PARAMETER_SUMMER_SOLSTICE;
    }
    if (pattern == weather::PATTERN_WINTER_SOLSTICE) {
        return PARAMETER_WINTER_SOLSTICE;
    }
    switch (weather) {
    case weather::WEATHER_CLEAR:
    case weather::WEATHER_LIGHT_CLOUDS:
        if (pattern >= 32 && pattern < 35) {
            return PARAMETER_UNKNOWN_3;
        }
        if (pattern >= 38 && pattern < 44) {
            return PARAMETER_UNKNOWN_5;
        }
        if (pattern >= 44 && pattern < 50) {
            return PARAMETER_UNKNOWN_6;
        }
        return PARAMETER_CLEAR;
    case weather::WEATHER_CLOUDY:
        if (pattern >= 35 && pattern < 38) {
            return PARAMETER_UNKNOWN_4;
        }
        return PARAMETER_CLOUDY_OR_RAIN;
    case weather::WEATHER_RAIN:
    case weather::WEATHER_SNOW:
        return PARAMETER_CLOUDY_OR_RAIN;
    case weather::WEATHER_HEAVY_RAIN:
    case weather::WEATHER_HEAVY_SNOW:
        return PARAMETER_HEAVY_RAIN;
    }
    return PARAMETER_CLEAR;
}

// 0x001E890C (name is ours)
bool IsFogColorChanged()
{
    return s_State.isFogColorChanged;
}

// 0x001E891C (name is ours)
s32 GetLightSetIndexEntry()
{
    return GetLightSetIndex();
}

// 0x001E8920 (name is ours)
s32 GetLightSetIndex()
{
    // the museum stages
    if (stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_MUSEUM_ENTRANCE ||
        stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_MUSEUM_FISH ||
        stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_MUSEUM_INSECT ||
        stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_MUSEUM_FOSSIL ||
        stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_MUSEUM_PICTURE ||
        stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_MUSEUM_SHOP ||
        stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_MUSEUM_SHOWROOM) {
        return 3;
    }
    return 0;
}

// 0x001E89A0 (name is ours)
void GetSeasonColor4u8(sead::Color4u8* out, u32 id, s32 set)
{
    const sead::Color4f color = ToColor4f(s_SeasonColors[set][id - COLOR_SEASON_0]);
    ToColor4u8(out, color);
}

// 0x001E8A34 (name is ours)
void SetFogColorChanged(bool value)
{
    s_State.isFogColorChanged = value;
}

// 0x001E8A44 (name is ours)
void Func1E8A44()
{
    // empty (in the original too)
}

// 0x001E8A48 (name is ours)
void EndAmbientScale()
{
    s_State.isAmbientScaleSet = 0;
    s_State.timer = 1;
}

// 0x001E8A64 (name is ours)
bool IsLightColorChanged()
{
    return s_State.isLightColorChanged;
}

// 0x001E8A74 (name is ours)
void SetLightColorChanged(bool value)
{
    s_State.isLightColorChanged = value;
}

// 0x001E8A84 (name is ours)
void StartAmbientScale()
{
    s_State.isAmbientScaleSet = 1;
    s_State.timer = 1;
}

// 0x001E8A9C (name is ours)
f32 GetFogEnd()
{
    return s_State.fogEnd;
}

// 0x001E8AAC (name is ours)
void Reset()
{
    const bool wasPaused = s_State.isPaused;
    s_State.isPaused = false;
    s_State.isShadowAlphaFixed = 0;
    s_State.isLightColorChanged = false;
    s_State.isFogColorChanged = false;
    s_LampFader.Reset(false);
    for (s32 i = 0; i < LAMP_NUM; i++) {
        s_LampCounts[i] = 0;
    }
    s_State.lightFurnitureCount = 0;
    s_State.isLampColorFixed = 0;
    if (stage::IsKind(stage::KIND_PLAYER_HOUSE, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_MODEL_HOUSE, stage::GetCurrent())) {
        SvRoom* room = Func6FA758(stage::GetCurrent());
        if (room != NULL) {
            if (room->flags.lampCounts[LAMP_FLUORESCENT] != 0) {
                TurnOnLamp(LAMP_FLUORESCENT, true, stage::GetCurrent(), false, false);
            }
            if (room->flags.lampCounts[LAMP_INCANDESCENT] != 0) {
                TurnOnLamp(LAMP_INCANDESCENT, true, stage::GetCurrent(), false, false);
            }
        }
    }
    for (s32 i = 0; i < FLASH_SLOT_NUM; i++) {
        s_FlashCounters[i] = 0;
        s_FlashKinds[i] = FLASH_KIND_NUM;
        s_FlashStarts[i] = 0;
        s_FlashPeaks[i] = 0;
        s_FlashEnds[i] = 0;
    }
    // the colors of the island (Func32D4C0: the second answer of the return from the tour desk)
    if (stage::GetCurrent() == stage::NAME_SEA_RETURN) {
        if (netgame::GetNetgameType() != netgame::TYPE_RANDOM_MATCH && Func32D4C0()) {
            s_State.islandColorFade = 0.0f;
            s_State.islandWeatherFade = 0.0f;
        } else {
            s_State.islandColorFade = 1.0f;
            s_State.islandWeatherFade = 1.0f;
        }
    } else {
        if (netgame::GetNetgameType() != netgame::TYPE_RANDOM_MATCH && Func32D4C0()) {
            s_State.islandColorFade = 1.0f;
            s_State.islandWeatherFade = 1.0f;
        } else {
            s_State.islandColorFade = 0.0f;
            s_State.islandWeatherFade = 0.0f;
        }
    }
    s_State.islandColorFadeStep = 1.0f / s_State.islandColorFadeFrames;
    s_State.islandWeatherFadeStep = 1.0f / s_State.islandWeatherFadeFrames;
    s_State.isInitialized = 1;
    if (stage::IsKind(stage::KIND_NPC_HOUSE, stage::GetCurrent()) ||
        stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_CAMPING_CAR) {
        TurnOnLamp(LAMP_INCANDESCENT, true, stage::GetCurrent(), true, false);
    }
    UpdateTime();
    if (stage::IsKind(stage::KIND_ISLAND_DEMO, stage::GetCurrent())) {
        UpdateIslandDemo();
    }
    s_State.unk_0x6 = 1;
    s_State.isParameter5Changed = false;
    UpdateLampColors();
    SavePrevLampColors();
    s_State.timer = 1;
    if (wasPaused) {
        s_State.isPaused = true;
    }
}
} // namespace env
