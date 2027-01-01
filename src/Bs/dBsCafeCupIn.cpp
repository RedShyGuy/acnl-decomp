#include "Bs/dBsCafeCupIn.h"
#include "nw/gfx/res/gfx_ResGraphicsFile.h"
#include "Other/dProcMgr.h"

// 0x001C268C
bool BsCafeCupIn::EndInitialize()
{
    if (m_Param.sharedLoader != NULL) {
        m_Resource.InitializeCgfx(&m_Alloc, m_Param.sharedLoader, true);
    }
    m_Resource.InitializeCgfx(&m_Alloc, NULL, true);
    void* model = m_Resource.GetGraphicsFile().GetModels(0);
    if (!m_Model.Create(nw::gfx::res::ResSceneObject(model), &m_Alloc, &m_Alloc, m_Param.bufferOption, true, 1)) {
        return false;
    }
    // (the last skeletal animation of the file; the file has one)
    void* anim =
        m_Resource.GetGraphicsFile().GetSkeletalAnims(m_Resource.GetGraphicsFile().GetSkeletalAnimsCount() - 1);
    if (!m_Anim.Build(&m_Model, nw::anim::res::ResAnim(anim), &m_Alloc, 0)) {
        return false;
    }
    m_HasAnim = true;
    void* materialAnim = m_Resource.GetGraphicsFile().GetTextureAnims("milk_round");
    m_MaterialAnim.Build(&m_Model, nw::anim::res::ResAnim(materialAnim), &m_Alloc, false);
    m_Model.SetMaterialAnim(&m_MaterialAnim, 0);
    m_MaterialAnim.SetSpeed(1.0f);
    m_IsAnimating = true;
    return true;
}

// 0x001C283C
bool BsCafeCupIn::StartFinalize()
{
    ClearGeneralObjId(GetArg());
    m_MaterialAnim.Finalize();
    return true;
}

// 0x001C285C
oml::framework::Process* BsCafeCupIn::Create(oml::framework::Process* parent, const Param* param,
                                             const nn::math::VEC3* position, const math::Angle16Vec3* rotation)
{
    s_CreateArg.pPosition = position;
    s_CreateArg.pRotation = rotation;
    s_CreateArg.pParam = param;
    oml::framework::Process* process = ProcMgr::Create(PROC_BS_CAFE_CUP_IN, parent, param->id, PROC_TYPE_BASE);
    if (process != NULL) {
        SetGeneralObjId(param->id);
    }
    return process;
}

// 0x001C28A0
BsCafeCupIn::BsCafeCupIn()
{
    // (only the members are constructed)
}

// 0x001C2918
// 0x001C28C0 (deleting dtor)
BsCafeCupIn::~BsCafeCupIn()
{
    // (only the members are destroyed)
}
