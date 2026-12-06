#include "Bs/dBsShadowExtern.h"
#include "Bs/dBsShadowMapMgr.h"

// the camera of the shadow map per mode (in a file of their own: GCC would fold the tables into BsShadowMapMgr)
// 0x00855120 (name is ours)
const f32 BsShadowMapMgr::s_TargetDistances[BsShadowMapMgr::MODE_NUM] = {-132.0f, -167.0f, -86.0f, -81.0f, -85.0f};
// 0x00855134 (name is ours)
const f32 BsShadowMapMgr::s_ViewHeights[BsShadowMapMgr::MODE_NUM] = {500.0f, 500.0f, 340.0f, 350.0f, 450.0f};
// 0x00855148 (name is ours)
const f32 BsShadowMapMgr::s_ViewWidths[BsShadowMapMgr::MODE_NUM] = {390.0f, 400.0f, 570.0f, 535.0f, 550.0f};
// the column of the IrScale matrix per vertex attribute usage (GrShader::Input; -1: none)
// 0x0085515C (name is ours)
const s32 BsShadowMapMgr::s_ScaleIndices[BsShadowMapMgr::ATTRIBUTE_NUM] = {0, 1, 2, 3, 4, 5, 6, -1, 7, -1, -1, -1};

// (in a file of its own: GCC would fold the value into BsShadowViewMgr::SetupCombiner)
// 0x0085518C (name is ours)
extern const s32 g_ShadowBlendMode = 0;
// the color of the casters on the shadow map (RGB)
// 0x00855190 (name is ours)
const u8 BsShadowMapMgr::s_ShadowColor[3] = {0x00, 0x00, 0x26};
