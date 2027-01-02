#include "Camera/dCameraBase.h"
#include "math/dAngle16.h"
#include "nn/math/math_Api.h"

// 0x001A164C (name is ours)
void CameraBase::Update()
{
    // empty (in the original too)
}

// 0x001A1648 (name is ours)
void CameraBase::Draw()
{
    // empty (in the original too)
}

// 0x001A1650 (name is ours)
void CameraBase::UpdateEye()
{
    m_Target.z = m_Position.z + m_Offset.z;
    m_Target.x = m_Position.x + m_Offset.x;
    m_Target.y = m_Position.y + m_Offset.y;
    f32 horizontal = math::CosIdx(m_Rotation[0]) * m_Distance;
    m_Eye.x = m_Target.x + horizontal * math::SinIdx(m_Rotation[1]);
    m_Eye.y = m_Target.y + m_Distance * math::SinIdx(m_Rotation[0]);
    m_Eye.z = m_Target.z + horizontal * math::CosIdx(m_Rotation[1]);
}

// 0x001A16F4 (name is ours)
void CameraBase::Set(const Setting& setting)
{
    m_Offset = setting.offset;
    m_Distance = setting.distance;
    m_Rotation[0] = setting.rotation[0];
    m_Rotation[1] = setting.rotation[1];
    UpdateEye();
}
