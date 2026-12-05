#pragma once

#include "decomp.h"
#include "Camera/dCameraBase.h"

// The second camera of BsCamera (a member of it): placed by its owner, with a fixed projection; while it is active
// (BsCamera::m_pSubCamera) the scene is drawn with the second g3d camera. Member and function names are ours.
// RTTI 13CameraCatalog @ 0x008CB9A0
// vtable 0x008EF20C (vptr 0x008EF214), offset_to_top 0, 6 entries
class CameraCatalog : public ::CameraBase
{
public:
    CameraCatalog(); // 0x0022C010
    ~CameraCatalog() override; // 0x0022C07C slot 0x00
    // 0x0022C078 (deleting dtor)
    // (both slots: the fixed projection)
    const g3d::Camera::PerspectiveParam* InitPerspectiveParam() override; // 0x0071430C slot 0x08
    const g3d::Camera::PerspectiveParam* GetPerspectiveParam() const override; // 0x00714318 slot 0x0C
    void Update() override; // 0x0022C00C slot 0x10

    // the placement after the construction and the projection
    static const Setting s_DefaultSetting;
    static const g3d::Camera::PerspectiveParam s_PerspectiveParam;
};
ASSERT_SIZE(CameraCatalog, 0x3C);
