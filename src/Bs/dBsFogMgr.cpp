#include "Bs/dBsFogMgr.h"
#include "Bs/dBsFogMgrHioNode.h"
#include "Bs/dBsLightExtern.h"
#include "g3d/g3d_System.h"
#include "nw/gfx/res/gfx_ResFog.h"
#include "sead/seadColor4f.h"
#include "stage/stage_Api.h"

// 0x009502EC (name is ours)
BsFogMgr* BsFogMgr::s_pInstance = NULL;
// 0x009502F0 (name is ours)
const char* BsFogMgr::s_Name = "通常";

namespace {
// 0x009502F4
BsFogMgrHioNode s_FogMgrHioNode;
} // namespace

// 0x009502F8 (name is ours)
BsFogMgr::Param BsFogMgr::s_Param = {nw::gfx::res::ResFogUpdaterData::FOG_TYPE_LINEAR, 1000.0f, 2000.0f, 10.0f, 0.6f};

// the node
// 0x00786554 (static initializer)

namespace {
// the depth of a fog of the type none
const f32 NO_FOG_DEPTH = 10000.0f;
} // namespace

// 0x006903AC (name is ours)
void BsFogMgr::UpdateFog()
{
    s_Param.start = env::GetFogStart();
    s_Param.end = env::GetFogEnd();
    // (the resource is written in place)
    nw::gfx::res::ResFogData* res = const_cast<nw::gfx::res::ResFogData*>(m_Fogs[0].GetResFog().ptr());
    bool isChanged = false;
    if (env::IsFogColorChanged()) {
        const sead::Color4f fog1 = env::GetColor(env::COLOR_FOG_1);
        const sead::Color4f fog0 = env::GetColor(env::COLOR_FOG_0);
        sead::Color4f color;
        color.setLerp(fog0, fog1, s_Param.colorRatio);
        res->color.r = color.r;
        res->color.g = color.g;
        res->color.b = color.b;
        res->color.a = color.a;
        env::SetFogColorChanged(false);
        isChanged = true;
    }
    nw::gfx::res::ResFogUpdaterData* updater = res->updater.To<nw::gfx::res::ResFogUpdaterData>();
    if (s_Param.type != (updater->fogType & 0xFF)) {
        updater->fogType = s_Param.type & 0xFF;
        isChanged = true;
    }
    if (s_Param.density != updater->density) {
        updater->density = s_Param.density;
        isChanged = true;
    }
    if (s_Param.start != updater->start) {
        updater->start = s_Param.start;
        isChanged = true;
    }
    if (s_Param.end != updater->end) {
        updater->end = s_Param.end;
        isChanged = true;
    }
    if ((updater->fogType & 0xFF) == nw::gfx::res::ResFogUpdaterData::FOG_TYPE_NONE) {
        updater->start = NO_FOG_DEPTH;
        updater->end = NO_FOG_DEPTH;
        updater->density = 0.0f;
    }
    if (isChanged) {
        g3d::SetFogDirty();
    }
    // (a direct call in the original)
    m_Fogs[0].g3d::Fog::Update();
}

// 0x00690518 (name is ours)
BsFogMgr* BsFogMgr::GetInstance()
{
    return s_pInstance;
}

// 0x00690528 (name is ours)
oml::framework::Result BsFogMgr::Draw()
{
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        g3d::Fog* fog = &m_Fogs[0];
        fog->AddToScene(0);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0069055C (name is ours)
oml::framework::Result BsFogMgr::Initialize()
{
    if (!stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        return oml::framework::RESULT_FAIL;
    }
    s_pInstance = this;
    m_Fogs[0].Initialize(NULL);
    UpdateFog();
    g3d::SetFogDirty();
    return oml::framework::RESULT_SUCCESS;
}

// 0x006905AC (name is ours)
oml::framework::Result BsFogMgr::Calc()
{
    if (!stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        return oml::framework::RESULT_SUCCESS;
    }
    UpdateFog();
    return oml::framework::RESULT_SUCCESS;
}

// 0x006905E0 (name is ours)
oml::framework::Result BsFogMgr::Finalize()
{
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        m_Fogs[0].Finalize();
        s_pInstance = NULL;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00690624 (name is ours)
BsFogMgr::BsFogMgr()
{
    // (only the members are constructed)
}

// 0x00690690 slot 0x00
// 0x00690654 (deleting dtor)
BsFogMgr::~BsFogMgr()
{
    // (only the members are destroyed)
}

// 0x00766F68 slot 0x3C (name is ours)
u32 BsFogMgr::GetTypeMask()
{
    return TYPE_MASK_BASE | TYPE_MASK_ENVIRONMENT;
}
