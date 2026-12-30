#pragma once

#include "decomp.h"
#include "g3d/dCamera.h"
#include "nn/math/math_Vector3.h"

// The base of the cameras of the game (libgarden: CameraBase with the Info of position, a second vector, rotation and
// distance). The camera looks at a target (position + offset) from an eye on a sphere around it: the rotation about x
// lifts the eye, the rotation about y turns it around the target. BsCamera turns the current camera into the g3d camera
// of the scene every frame. Member names after libgarden where it has them, else ours.
// RTTI 10CameraBase @ 0x008CB02C
// vtable 0x008EC120 (vptr 0x008EC128), offset_to_top 0, 6 entries
class CameraBase
{
public:
    // the placement of a camera relative to its position (Set; name is ours)
    struct Setting
    {
        nn::math::VEC3_ offset; // 0x00
        f32 distance;           // 0x0C
        u16 rotation[2];        // 0x10 about x and about y
    };

    CameraBase() : m_Distance(1.0f)
    {
        m_Position.x = 0.0f;
        m_Position.y = 0.0f;
        m_Position.z = 0.0f;
        m_Offset.x = 0.0f;
        m_Offset.y = 0.0f;
        m_Offset.z = 0.0f;
        m_Rotation[0] = 0;
        m_Rotation[1] = 0;
    }
    // (inline: the original never calls it, the destructors of the derived classes inline it)
    // 0x001A17B4 (deleting dtor)
    virtual ~CameraBase() // 0x001A17B8 slot 0x00
    {
        // empty (in the original too)
    }
    // the projection of the g3d camera (BsCamera::Initialize; the game camera resets it from its defaults first)
    virtual const g3d::Camera::PerspectiveParam* InitPerspectiveParam() = 0; // slot 0x08 (name is ours)
    virtual const g3d::Camera::PerspectiveParam* GetPerspectiveParam() const = 0; // slot 0x0C (name is ours)
    // every frame before BsCamera updates the view
    virtual void Update(); // 0x001A164C slot 0x10 (name is ours)
    virtual void Draw(); // 0x001A1648 slot 0x14 (name is ours)

    // the target from position and offset, the eye from the target, the rotation and the distance (names are ours)
    void UpdateEye(); // 0x001A1650
    // the offset, distance and rotation of setting, then UpdateEye
    void Set(const Setting& setting); // 0x001A16F4

    nn::math::VEC3 m_Position;  // 0x04
    nn::math::VEC3 m_Offset;    // 0x10 the target relative to the position (libgarden: unknown)
    u16 m_Rotation[2];          // 0x1C about x (the eye is lifted) and about y (the eye turns around the target)
    f32 m_Distance;             // 0x20 from the target to the eye
    nn::math::VEC3 m_Target;    // 0x24 (UpdateEye)
    nn::math::VEC3 m_Eye;       // 0x30 (UpdateEye)
};
ASSERT_OFFSET(CameraBase, m_Rotation, 0x1C);
ASSERT_OFFSET(CameraBase, m_Target, 0x24);
ASSERT_SIZE(CameraBase, 0x3C);
