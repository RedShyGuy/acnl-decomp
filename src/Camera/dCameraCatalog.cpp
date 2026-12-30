#include "Camera/dCameraCatalog.h"

// 0x008582B0 (name is ours)
const CameraBase::Setting CameraCatalog::s_DefaultSetting = {{0.0f, 0.0f, 0.0f}, 200.0f, {0x1111, 0}};
// 0x008582C4 (name is ours)
const g3d::Camera::PerspectiveParam CameraCatalog::s_PerspectiveParam = {50.0f, 1750.0f, 22.0f, 5.0f / 3.0f};

// 0x0022C010
CameraCatalog::CameraCatalog()
{
    Set(s_DefaultSetting);
}

// (out of line: BsCamera calls it)
// 0x0022C07C slot 0x00
// 0x0022C078 (deleting dtor)
CameraCatalog::~CameraCatalog()
{
    // empty (in the original too)
}

// 0x0071430C (name is ours)
const g3d::Camera::PerspectiveParam* CameraCatalog::InitPerspectiveParam()
{
    return &s_PerspectiveParam;
}

// 0x00714318 (name is ours)
const g3d::Camera::PerspectiveParam* CameraCatalog::GetPerspectiveParam() const
{
    return &s_PerspectiveParam;
}

// 0x0022C00C (name is ours)
void CameraCatalog::Update()
{
    // empty (in the original too)
}
