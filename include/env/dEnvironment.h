#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"
#include "sead/seadColor4f.h"
#include "stage/stage_Api.h"
#include "weather/weather_Api.h"

// The environment of the stages: the colors and values of the light for the time of the day, the weather and the season,
// the lamps of the houses and the flashes of the fireworks and the thunder (game code 0x001E5EB8..0x001E8E0C; the
// namespace and all names are ours, after the romfs folder "Environment/").
//
// The parameters come from three files that the data loader 0x0061602C holds (another file):
// - EnvironmentParameter.bin: 9 kinds (ParameterKind, by the weather and the daily pattern) x 24 hours, each with 22
//   colors and 13 values (Value). Each update (every 300 frames or on request) takes the entries of this and of the next
//   hour and blends them by the minutes (UpdateTime). The island demo (stage::KIND_ISLAND_DEMO) fades from the colors of
//   the town to the colors of the island weather (UpdateIslandDemo).
// - LampColor.bin: three colors for each of the 12 lamp kinds (LampKind). The switched-on lamps of the stage sum up into
//   the three lamp colors (UpdateLampColors), which fade in and out with s_LampFader.
// - FireworksColor.bin: six colors and a shadow value for each of the 10 kinds of flashes (StartFlash; the fireworks and
//   BsThunderMgr). A flash rises from its start to its peak and falls to its end (UpdateFlashes).
namespace env {
// the colors (GetColor; 0..21 are the colors of EnvironmentParameter.bin, the names only where the users show them)
enum ColorId : u32
{
    COLOR_UNKNOWN_0 = 0,
    COLOR_UNKNOWN_1 = 1, // also the base of the third lamp color (half of it)
    COLOR_UNKNOWN_2 = 2,
    COLOR_UNKNOWN_3 = 3,
    COLOR_AMBIENT = 4, // BsLightAmbient (scaled by the ambient scale while it is below one)
    COLOR_FOG_0 = 5, // BsFogMgr blends the two
    COLOR_FOG_1 = 6,
    COLOR_UNKNOWN_7 = 7,
    COLOR_UNKNOWN_8 = 8,
    COLOR_UNKNOWN_9 = 9,
    COLOR_UNKNOWN_10 = 10,
    COLOR_UNKNOWN_11 = 11,
    COLOR_WINDOW_0 = 12, // the windows of the rooms (BsCharRoomViewMgr)
    COLOR_WINDOW_1 = 13,
    COLOR_FLUORESCENT_LIGHT_2 = 14, // the fluorescent room light: the third lamp color
    COLOR_UNKNOWN_15 = 15,
    COLOR_FLUORESCENT_LIGHT_0 = 16, // the fluorescent room light: the first lamp color
    COLOR_INCANDESCENT_LIGHT_2 = 17, // the incandescent room light: the third lamp color
    COLOR_UNKNOWN_18 = 18,
    COLOR_INCANDESCENT_LIGHT_0 = 19, // the incandescent room light: the first lamp color
    COLOR_NPC_HOUSE = 20, // the walls of the villager houses (hobj::NpcHouse)
    COLOR_UNKNOWN_21 = 21,
    COLOR_PARAMETER_NUM = 22,
    COLOR_WEATHER_0 = 22, // weather::GetColor89619C of the weather of this and of the next hour
    COLOR_WEATHER_1 = 23, // weather::GetColor89620C
    COLOR_WEATHER_2 = 24, // weather::GetColor89627C
    COLOR_SEASON_0 = 25, // s_SeasonColors of the current season part
    COLOR_SEASON_1 = 26,
    COLOR_SEASON_2 = 27,
    COLOR_ARRAY_NUM = 28,
    COLOR_PARTICLE_LIGHT = 28, // the effects (SeadParticleHandle): COLOR_UNKNOWN_0 + COLOR_AMBIENT, times the parameter
                               // 1, alpha 1, clamped
    COLOR_LAMP_1 = 29, // the lamp colors (faded; the fixed colors while they are fixed)
    COLOR_LAMP_2 = 30,
    COLOR_LAMP_0 = 31,
    COLOR_NUM = 32, // and above: black
};

// the kinds of lamps of a room (SvRoomState::lampCounts, LampColor.bin)
enum LampKind : u8
{
    LAMP_FURNITURE_NUM = 10, // 0..9: the lamps of the furniture (the index of the item, Func769540)
    LAMP_FLUORESCENT = 10,   // the room light of the basements (IsFluorescentRoom)
    LAMP_INCANDESCENT = 11,  // the room light of the other rooms
    LAMP_NUM = 12,
};

// the kinds of the parameters by the weather and the daily pattern (GetParameterKind)
enum ParameterKind : s32
{
    PARAMETER_CLEAR = 0,            // clear, light clouds
    PARAMETER_CLOUDY_OR_RAIN = 1,   // cloudy, rain, snow
    PARAMETER_HEAVY_RAIN = 2,       // heavy rain, heavy snow
    PARAMETER_UNKNOWN_3 = 3,        // clear with the patterns 32..34
    PARAMETER_UNKNOWN_4 = 4,        // cloudy with the patterns 35..37
    PARAMETER_UNKNOWN_5 = 5,        // clear with the patterns 38..43
    PARAMETER_UNKNOWN_6 = 6,        // clear with the patterns 44..49
    PARAMETER_SUMMER_SOLSTICE = 7,  // weather::PATTERN_SUMMER_SOLSTICE
    PARAMETER_WINTER_SOLSTICE = 8,  // weather::PATTERN_WINTER_SOLSTICE
    PARAMETER_KIND_NUM = 9,
};
const s32 PARAMETER_HOUR_NUM = 24;
// the entry of the stages with constant light (LIGHT_KIND_PLAYER_BASEMENT, MUSEUM_SHOWROOM, CHIP_TUTORIAL): 22:00 of the
// clear weather
const s32 PARAMETER_CONSTANT_ENTRY = 22;

// the values of an entry of EnvironmentParameter.bin
enum Value
{
    VALUE_SHADOW_ALPHA = 0,
    VALUE_PARAMETER_1 = 1,
    VALUE_PARAMETER_2 = 2, // times weather::GetValue896164
    VALUE_PARAMETER_3 = 3, // not blended
    VALUE_LAMP_STRENGTH = 4,
    VALUE_PARAMETER_5 = 5, // outdoor only
    VALUE_AMBIENT_SCALE = 6,
    VALUE_PARAMETER_7 = 7,
    VALUE_PARAMETER_8 = 8,
    VALUE_FOG_START = 9,
    VALUE_FOG_END = 10,
    VALUE_FOG_START_EXHIBITION = 11, // the stages of stage::KIND_EXHIBITION
    VALUE_FOG_END_EXHIBITION = 12,
    VALUE_NUM = 13,
};

// EnvironmentParameter.bin (30256 bytes; the header is {3000, 1000, 0, 0})
struct ParameterEntry
{
    u8 colors[COLOR_PARAMETER_NUM][4]; // r, g, b, a (a is not read)
    f32 values[VALUE_NUM];
};
ASSERT_SIZE(ParameterEntry, 0x8C);
struct ParameterFile
{
    u32 header[4];
    ParameterEntry entries[PARAMETER_KIND_NUM * PARAMETER_HOUR_NUM]; // hour + kind * 24
};
ASSERT_SIZE(ParameterFile, 0x7630);

// LampColor.bin (448 bytes)
struct LampColorEntry
{
    nn::math::VEC3 colors[3];
};
struct LampColorFile
{
    u32 header[4];
    LampColorEntry entries[LAMP_NUM];
};
ASSERT_SIZE(LampColorFile, 0x1C0);

// FireworksColor.bin (776 bytes): the colors that a flash adds to COLOR_UNKNOWN_0, 1, AMBIENT, 2, WINDOW_0 and WINDOW_1
// and the value that it adds to the shadow alpha
const s32 FLASH_KIND_NUM = 10;
struct FlashColorEntry
{
    nn::math::VEC3 colors[6];
    f32 shadowAlpha;
};
ASSERT_SIZE(FlashColorEntry, 0x4C);
struct FlashColorFile
{
    u32 header[4];
    FlashColorEntry entries[FLASH_KIND_NUM];
};
ASSERT_SIZE(FlashColorFile, 0x308);

// the packet of a lamp that a player switches (netgame::PACKET_LAMP)
struct LampPacket
{
    u16 stage : 8;
    u16 kind : 7;
    u16 isOn : 1;
};
ASSERT_SIZE(LampPacket, 0x2);

// the state (0x009530CC)
struct State
{
    u8 isInitialized;           // 0x00 (set by Reset)
    bool isLightColorChanged;   // 0x01 SeadParticleHandle takes the new colors and clears it
    bool isFogColorChanged;     // 0x02 BsFogMgr takes the new colors and clears it
    u8 isShadowAlphaFixed;      // 0x03 SetShadowAlpha
    u8 shadowAlpha8;            // 0x04 shadowAlpha * 255
    bool isParameter5Changed;   // 0x05
    u8 unk_0x6;                 // 0x06 (set by Reset, never read)
    bool isPaused;              // 0x07
    u8 isAmbientScaleSet;       // 0x08 StartAmbientScale: the ambient scale follows the parameter
    u8 isLampColorFixed;        // 0x09 (only cleared)
    u8 isUpdateRequested;       // 0x0A RequestUpdate (never cleared)
    u8 _0B;
    s32 islandColorFadeFrames;  // 0x0C
    s32 islandWeatherFadeFrames; // 0x10
    f32 islandColorFade;        // 0x14 0..1 from the colors of the town to the colors of the island (UpdateIslandDemo)
    f32 islandWeatherFade;      // 0x18
    f32 shadowAlpha;            // 0x1C
    f32 fogStart;               // 0x20
    f32 fogEnd;                 // 0x24
    f32 parameter1;             // 0x28 (scales COLOR_SUM_0_4)
    f32 parameter2;             // 0x2C
    f32 parameter3;             // 0x30
    f32 lampStrength;           // 0x34 the lamp colors blend towards black by one minus this
    f32 parameter5;             // 0x38
    f32 parameter7;             // 0x3C
    f32 parameter8;             // 0x40
    f32 ambientScale;           // 0x44
    f32 ambientScaleStep;       // 0x48 per update after EndAmbientScale
    s32 lightFurnitureCount;    // 0x4C CountLightFurniture
    s32 timer;                  // 0x50 the frames to the next update
    f32 islandColorFadeStep;    // 0x54 1 / islandColorFadeFrames
    f32 islandWeatherFadeStep;  // 0x58 1 / islandWeatherFadeFrames
    // the weather values of this and the next hour, blended
    f32 weatherValue8960BC;     // 0x5C
    f32 weatherValue8960D8;     // 0x60
    f32 weatherValue8960F4;     // 0x64
    f32 weatherValue896110;     // 0x68
    f32 weatherValue89612C;     // 0x6C
    f32 weatherValue896148;     // 0x70
    f32 weatherValue896180;     // 0x74
};
ASSERT_SIZE(State, 0x78);

// the frames between two updates
const s32 UPDATE_INTERVAL = 300;
// the flash slots (StartFlash takes the first free one; kind FLASH_KIND_NUM: free)
const s32 FLASH_SLOT_NUM = 5;

// --- the colors
// a color (ColorId)
sead::Color4f GetColor(u32 id); // 0x001E5EB8
// a color as bytes
void GetColor4u8(sead::Color4u8* out, u32 id); // 0x001E63B0
// a color of s_SeasonColors (id: COLOR_SEASON_0..2, the set from GetCurrentSeasonValue(0))
void GetSeasonColor4u8(sead::Color4u8* out, u32 id, s32 set); // 0x001E89A0
// the three lamp colors from the switched-on lamps of the current stage
void UpdateLampColors(); // 0x001E7574

// --- the season table (time::GetSeasonPart; the columns: fgobj SeasonColumn)
s32 GetSeasonValue(u8 part, s32 column); // 0x001E642C
s32 GetCurrentSeasonValue(s32 column); // 0x001E6444

// --- the light set of the stage (3: the museum stages, else 0; the second address is a nop entry)
DECOMP_NOINLINE s32 GetLightSetIndex(); // 0x001E8920
s32 GetLightSetIndexEntry(); // 0x001E891C

// --- the update
ParameterKind GetParameterKind(u8 weather, u8 pattern); // 0x001E8874
// once a frame (ScStage)
void Update(); // 0x001E6488
// the colors and values for the current time
DECOMP_NOINLINE void UpdateTime(); // 0x001E6970
// the colors and values of the island demo
DECOMP_NOINLINE void UpdateIslandDemo(); // 0x001E7BAC
// the flashes
DECOMP_NOINLINE void UpdateFlashes(); // 0x001E842C
// a flash of a kind of FireworksColor.bin, from the frame start over peak to end
void StartFlash(u8 kind, s32 start, s32 peak, s32 end); // 0x001E6898
// for a new stage (ScStage)
void Reset(); // 0x001E8AAC
// loads the shaders of the weather effects and fills the tables of the parameters (no caller in code.bin)
void Initialize(); // 0x001E615C
// the next frame updates (BsTourMgr) / in frames (npc)
void RequestUpdate(); // 0x001E6384
void RequestUpdateIn(s32 frames); // 0x001E639C

// --- the lamps of the houses
// a lamp of the stage is switched on / off. isRestore: the lamp was on before (the room is built): it does not fade and
// the count of the room stays; a room light switches the other room light off. send: to the other players (when it is
// not a restore). isDelayed: the fade starts later (the fluorescent lights)
void TurnOnLamp(u8 kind, bool isRestore, stage::Name stage, bool send, bool isDelayed); // 0x001E65D8
void TurnOffLamp(u8 kind, bool isRestore, stage::Name stage, bool send); // 0x001E73B0
// the room light of a stage (fluorescent or incandescent by the stage)
void SetRoomLightOn(bool isRestore, stage::Name stage); // 0x001E6844
void SetRoomLightOff(bool isRestore, stage::Name stage); // 0x001E7514
void TurnOnFluorescentLight(bool isRestore, stage::Name stage); // 0x001E7554
void TurnOnIncandescentLight(bool isRestore, stage::Name stage); // 0x001E7A6C
bool IsRoomLightOn(stage::Name stage); // 0x001E7AC0
// the basements have fluorescent lights
bool IsFluorescentRoom(stage::Name stage); // 0x001E8400
// a furniture with a light is set up on the stage (AcFtr)
void CountLightFurniture(stage::Name stage); // 0x001E7244

// --- the values
f32 GetFogStart(); // 0x001E641C
f32 GetFogEnd(); // 0x001E8A9C
// (the argument is not read)
f32 GetShadowAlpha(bool isIndoor); // 0x001E83BC
u8 GetShadowAlpha8(); // 0x001E839C
// fixes the shadow alpha (BsLightFixBase)
void SetShadowAlpha(u8 alpha); // 0x001E7A90
f32 GetParameter2(); // 0x001E83AC
f32 GetParameter3(); // 0x001E7B88
f32 GetParameter5(); // 0x001E7A5C
bool IsParameter5Changed(); // 0x001E8844
f32 GetParameter7(); // 0x001E65C8
f32 GetParameter8(); // 0x001E72C4
f32 GetWeatherValue8960BC(); // 0x001E8854
f32 GetWeatherValue8960D8(); // 0x001E8864
f32 GetWeatherValue8960F4(); // 0x001E838C
f32 GetWeatherValue896110(); // 0x001E72B4
f32 GetWeatherValue89612C(); // 0x001E7B78
f32 GetWeatherValue896148(); // 0x001E72A4
f32 GetWeatherValue896180(); // 0x001E65B8
f32 GetIslandWeatherFade(); // 0x001E83F0

// --- the flags
void Pause(); // 0x001E7B98
bool IsPaused(); // 0x001E83CC
void Resume(); // 0x001E83DC
bool IsLightColorChanged(); // 0x001E8A64
void SetLightColorChanged(bool value); // 0x001E8A74
bool IsFogColorChanged(); // 0x001E890C
void SetFogColorChanged(bool value); // 0x001E8A34
// the ambient scale follows the parameter / rises back to one
void StartAmbientScale(); // 0x001E8A84
void EndAmbientScale(); // 0x001E8A48
// empty (in the original too; ModuleEventDemo)
void Func1E8A44(); // 0x001E8A44

extern State s_State;
} // namespace env

// (names are ours; the getters of the parameter files in src/Other/dDayHelpers2.cpp, LoadParameterFiles 0x0061602C)
// the parameter files of env
const env::LampColorFile* GetLampColorFile(); // 0x006163CC
const env::ParameterFile* GetParameterFile(); // 0x006163DC
const env::FlashColorFile* GetFlashColorFile(); // 0x006163FC
