#pragma once

#include "decomp.h"
#include "Bs/dBsShadowViewMgr.h"
#include "Bs/dBsShadowMapMgr.h"
#include "g3d/dModel.h"
#include "nn/gr/CTR/gr_Types.h"

namespace nw {
namespace gfx {
namespace res {
struct ResMaterialData;
} // namespace res
} // namespace gfx
} // namespace nw

// Game code and data of the blob shadows outside of BsShadowViewMgr (names after the addresses or ours).

// the direction and length of the shadows for the time of the day (writes the light values below; game code next
// to the shadow lists)
void Func529694(); // 0x00529694
// the light values of the shadows (Func529694): the y angle of the direction away from the light, the length of the
// stretched shadows and the shift of the shadows that point away from the light
extern u16 g_ShadowLightRotateY;
extern f32 g_ShadowLightLength;
extern f32 g_ShadowLightShiftX;
extern f32 g_ShadowLightShiftZ;
// the blending of the shadows without a shadow map (0..3; 0 in the game)
extern const s32 g_ShadowBlendMode;

// --- the shadow map (BsShadowMapMgr): game code next to Func529694 (names after the addresses where the meaning is open)

// whether a material casts a shadow on the shadow map (decided by its name and the kind of the stage)
bool Func5291AC(const nw::gfx::res::ResMaterialData* material); // 0x005291AC
// the PICA type of a vertex attribute of a GL type (GL_BYTE .. GL_FLOAT) and its components
PicaDataVertexAttrType Func529318(u32 glType, u8 dimension); // 0x00529318
// the depth offset of a caster (REG_DEPTHMAP_OFFSET: (bias + units * factor) as a 24-bit float scaled by 1 / 2^24 * 128);
// entry and meshIndex are not read
u32* Func52938C(const void* entry, s32 meshIndex, u32* command, f32 units, f32 factor, f32 bias); // 0x0052938C

// The objects of the CRO modules that make shadow casters, reached through the import thunks of static.crs (the addresses
// are the thunks, the comments name the code in the module; classes from the RTTI of the modules).
// (BsOutdoorViewMgr, ModuleOutdoor) the caster of a field block / (meaning open) whether a block is drawn / whether the
// casters must be made again
void Func150478(void* outdoorViewMgr, BsShadowMapMgr::CasterInfo* info, s32 x, s32 z); // 0x00150478 (ModuleOutdoor +0x03AD68)
bool Func150008(void* outdoorViewMgr, s32 x, s32 z); // 0x00150008 (ModuleOutdoor +0x07E0E0)
bool Func150038(void* outdoorViewMgr); // 0x00150038 (ModuleOutdoor +0x07E160)
// (BsIndoorViewMgr, ModuleIndoor) the caster of a field block
void Func150468(void* indoorViewMgr, BsShadowMapMgr::CasterInfo* info, s32 x, s32 z); // 0x00150468 (ModuleIndoor +0x01DBF4)
// (BsClub444ViewMgr, ModuleClub) the caster of a field block
void Func150470(void* clubViewMgr, BsShadowMapMgr::CasterInfo* info, s32 x, s32 z); // 0x00150470 (ModuleClub +0x00E030)
// (AcRobjTrain, ModuleIndoor) the model of the train
void Func150028(void* train, const nw::gfx::res::ResModelData** model); // 0x00150028 (ModuleIndoor +0x009FB4)
// (esc::EscProjectionShadowModelMgr, ModuleMiniGame0) whether its objects are made / whether an object is there / the model
// and the world matrix of an object
bool Func150030(void* mgr); // 0x00150030 (ModuleMiniGame0 +0x0123AC)
bool Func150010(void* mgr, s32 index); // 0x00150010 (ModuleMiniGame0 +0x01228C)
g3d::Model* Func150018(void* mgr, s32 index); // 0x00150018 (ModuleMiniGame0 +0x012324)
const nn::math::MTX34* Func150020(void* mgr, s32 index); // 0x00150020 (ModuleMiniGame0 +0x0B7330)

// the view managers of the modules of the outdoor stages / of the Club LOL (written by the modules)
extern void* g_pOutdoorViewMgr;
extern void* g_pClubViewMgr;
// the indoor view manager of ModuleIndoor (game code that many indoor functions call)
void* Func285104(); // 0x00285104
// (env, the light changed) a function of the outdoor view manager / of the indoor view manager (names after the thunk
// addresses)
void Func14FE28(void* outdoorViewMgr); // 0x0014FE28 (ModuleOutdoor +0x043D64)
void Func14FE30(void* indoorViewMgr); // 0x0014FE30 (ModuleIndoor +0x0334A4)
// (ModuleMiniGame0 +0x120550; data import, no address in code.bin) the esc::EscProjectionShadowModelMgr
extern void* g_pEscProjectionShadowModelMgr;
// (ModuleMiniGame1 +0x0399BC; data import, no address in code.bin) an object of the second minigame with its shadow casters
// (class unknown; names are ours)
class UnknownMiniGame1399BC
{
public:
    static const s32 MODEL_NUM = 8;

    u8 m_Unknown0x0000[0xDE4];                          // 0x0000
    bool m_IsReady;                                     // 0x0DE4 its models are made
    u8 m_Unknown0x0DE5[0x42C0 - 0xDE5];                 // 0x0DE5
    g3d::Model m_Models[MODEL_NUM];                     // 0x42C0
    u8 m_Unknown0x4320[0x4838 - 0x4320];                // 0x4320
    s32 m_ShownModel;                                   // 0x4838 the model that casts a shadow
};
extern UnknownMiniGame1399BC* g_pUnknownMiniGame1399BC;
