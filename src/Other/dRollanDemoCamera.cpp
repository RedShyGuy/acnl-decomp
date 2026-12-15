#include "Other/dRollanDemoCamera.h"
#include "Player/dPlayerApi.h"
#include "Camera/camera_Api.h"
#include "Sound/sound_Extern.h"

// 0x008436FC
const RollanDemoCamera::Impulse RollanDemoCamera::s_Impulses[6] = {
    {-1.0f, -2.0f, 15}, {1.0f, -2.0f, 15}, {0.0f, 4.0f, 30}, {-1.0f, -2.0f, 15}, {1.0f, -2.0f, 15}, {0.0f, 8.0f, 30},
};

// 0x002BC6B8 (name is ours)
void RollanDemoCamera::Shake(CameraGame::Placement* placement)
{
    const nn::math::VEC3* player = PlayerGetActorPosition(4, true);
    if (player == NULL) {
        return;
    }
    const CameraBase::Setting* setting = camera::GetSetting(9);
    placement->position = *player;
    placement->position.y += 32.0f;
    placement->position.x += m_Offset.x;
    placement->position.y += m_Offset.y;
    placement->position.z += m_Offset.z;
    placement->offset = setting->offset;
    placement->rotation[0] = setting->rotation[0];
    placement->rotation[1] = setting->rotation[1];
    placement->distance = setting->distance;

    // a spring: the offset follows the velocity, which is damped and pulled back
    m_Offset.x += m_Velocity.x;
    m_Offset.y += m_Velocity.y;
    m_Offset.z += m_Velocity.z;
    m_Velocity.x *= 0.5f;
    m_Velocity.y *= 0.5f;
    m_Velocity.z *= 0.5f;
    m_Velocity.x -= m_Offset.x * 0.7f;
    m_Velocity.y -= m_Offset.y * 0.7f;
    m_Velocity.z -= m_Offset.z * 0.7f;

    if (m_IsShaking && --m_Timer <= 0) {
        s32 index = m_Index;
        if (static_cast<u32>(index) >= 6) {
            m_IsDone = true;
        } else {
            const Impulse& impulse = s_Impulses[index];
            m_Velocity.x = impulse.x;
            m_Velocity.y = impulse.y;
            m_Velocity.z = 0.0f;
            m_Timer = static_cast<s16>(impulse.frames);
            m_Index = static_cast<s16>(index + 1);
        }
    }
}

// 0x002BC864 slot 0x00 (name is ours)
void RollanDemoCamera::Update(CameraGame::Placement* placement)
{
    if (m_pUpdate != NULL) {
        (this->*m_pUpdate)(placement);
    }
}
