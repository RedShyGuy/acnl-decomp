// The position of a sound source relative to the camera (used by the audio objects for the pan and the distance).
#include "Bs/dBsCamera.h"
#include "Sound/sound_Extern.h"
#include "nn/math/math_ARMv6.h"

// 0x001E5E50 (name is ours)
void ToCameraSpace(nn::math::VEC3* out, const nn::math::VEC3* world)
{
    BsCamera* camera = BsCamera::s_pInstance;
    if (camera != NULL)
    {
        nn::math::ARMv6::VEC3TransformAsm(out, &camera->m_ViewMtx, world);
        return;
    }
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
}
