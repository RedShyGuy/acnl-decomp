#include "nn/math/math_ARMv6.h"
#include "nn/math/math_Api.h"
#include "nw/math/math_Frustum.h"

namespace nw {
namespace math {
// 0x004D9D10 (name is ours)
void nw::math::Frustum::Set(f32 fovyDeg, f32 aspect, f32 nearClip, f32 farClip, const nn::math::MTX34& camera)
{
    // the angle index of half the angle of view (256 is a full turn)
    f32 sin;
    f32 cos;
    nn::math::SinCosFIdx(&sin, &cos, fovyDeg * 0.5f * (256.0f / 360.0f));
    f32 tan = sin / cos;
    f32 top = tan * nearClip;
    f32 bottom = -(tan * nearClip);
    f32 right = top * aspect;
    f32 left = -right;
    Set(top, bottom, left, right, nearClip, farClip, camera);
}

// 0x004D9D88 (name is ours)
void nw::math::Frustum::Set(f32 top, f32 bottom, f32 left, f32 right, f32 nearClip, f32 farClip, const nn::math::MTX34& camera)
{
    nn::math::MTX34 invCamera;
    nn::math::ARMv6::MTX34InverseAsm(&invCamera, &camera);
    nn::math::ARMv6::MTX34CopyAsm(&m_Camera, &camera);

    // the corners of the near and the far rectangle in camera space
    f32 ratio = farClip / nearClip;
    nn::math::VEC3 corners[8] = {
        nn::math::VEC3(left, top, -nearClip),
        nn::math::VEC3(right, top, -nearClip),
        nn::math::VEC3(right, bottom, -nearClip),
        nn::math::VEC3(left, bottom, -nearClip),
        nn::math::VEC3(left * ratio, top * ratio, -farClip),
        nn::math::VEC3(right * ratio, top * ratio, -farClip),
        nn::math::VEC3(right * ratio, bottom * ratio, -farClip),
        nn::math::VEC3(left * ratio, bottom * ratio, -farClip),
    };
    nn::math::VEC3 origin(0.0f, 0.0f, 0.0f);
    m_Near = -nearClip;
    m_Far = -farClip;
    m_ViewPlanes[VIEW_PLANE_LEFT].Set(&origin, &corners[3], &corners[0]);
    m_ViewPlanes[VIEW_PLANE_RIGHT].Set(&origin, &corners[1], &corners[2]);
    m_ViewPlanes[VIEW_PLANE_TOP].Set(&origin, &corners[0], &corners[1]);
    m_ViewPlanes[VIEW_PLANE_BOTTOM].Set(&origin, &corners[2], &corners[3]);

    // into world space
    for (s32 i = 0; i < 8; i++) {
        nn::math::ARMv6::VEC3TransformAsm(&corners[i], &invCamera, &corners[i]);
    }
    nn::math::ARMv6::VEC3TransformAsm(&origin, &invCamera, &origin);
    m_Box.Set(corners, 8);
    m_WorldPlanes[WORLD_PLANE_LEFT].Set(&origin, &corners[3], &corners[0]);
    m_WorldPlanes[WORLD_PLANE_RIGHT].Set(&origin, &corners[1], &corners[2]);
    m_WorldPlanes[WORLD_PLANE_NEAR].Set(&corners[0], &corners[1], &corners[2]);
    m_WorldPlanes[WORLD_PLANE_FAR].Set(&corners[4], &corners[7], &corners[6]);
    m_WorldPlanes[WORLD_PLANE_TOP].Set(&origin, &corners[0], &corners[1]);
    m_WorldPlanes[WORLD_PLANE_BOTTOM].Set(&origin, &corners[2], &corners[3]);
}

// 0x0074599C
bool nw::math::Frustum::IntersectSphere(const SPHERE& sphere) const
{
    const nn::math::VEC3& c = sphere.center;
    f32 z = m_Camera.m[2][0] * c.x + m_Camera.m[2][1] * c.y + m_Camera.m[2][2] * c.z + m_Camera.m[2][3];
    if (z - sphere.radius > m_Near) {
        return false;
    }
    if (z + sphere.radius < m_Far) {
        return false;
    }
    f32 x = m_Camera.m[0][0] * c.x + m_Camera.m[0][1] * c.y + m_Camera.m[0][2] * c.z + m_Camera.m[0][3];
    if (sphere.radius < x * m_ViewPlanes[VIEW_PLANE_LEFT].m_Normal.x + z * m_ViewPlanes[VIEW_PLANE_LEFT].m_Normal.z) {
        return false;
    }
    if (sphere.radius < x * m_ViewPlanes[VIEW_PLANE_RIGHT].m_Normal.x + z * m_ViewPlanes[VIEW_PLANE_RIGHT].m_Normal.z) {
        return false;
    }
    f32 y = m_Camera.m[1][0] * c.x + m_Camera.m[1][1] * c.y + m_Camera.m[1][2] * c.z + m_Camera.m[1][3];
    if (sphere.radius < y * m_ViewPlanes[VIEW_PLANE_TOP].m_Normal.y + z * m_ViewPlanes[VIEW_PLANE_TOP].m_Normal.z) {
        return false;
    }
    return y * m_ViewPlanes[VIEW_PLANE_BOTTOM].m_Normal.y + z * m_ViewPlanes[VIEW_PLANE_BOTTOM].m_Normal.z <= sphere.radius;
}

} // namespace math
} // namespace nw
