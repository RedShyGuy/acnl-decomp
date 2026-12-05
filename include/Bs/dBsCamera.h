#pragma once

#include "decomp.h"
#include "Camera/dCameraCatalog.h"
#include "g3d/dCamera.h"
#include "nn/math/math_MTX34.h"
#include "nw/math/math_Frustum.h"
#include "Other/dBase.h"

class CameraGame;

// The camera process of the stages: it owns the game camera (CameraGame) and a second camera (CameraCatalog, used while
// m_pSubCamera is set), turns the current CameraBase into the g3d camera of the scene every frame and keeps the view
// volume for the culling of the field. On the title screen the cameras are made later (InitializeOnTitle, when BsNpcMgr
// has placed the NPCs); in the rooms it waits for BsCharRoomViewMgr. Class name from the RTTI, all other names are ours.
// RTTI 8BsCamera @ 0x008CD454
// vtable 0x008F9874 (vptr 0x008F987C), offset_to_top 0, 16 entries
class BsCamera : public ::Base
{
public:
    BsCamera(); // 0x006902E4
    ~BsCamera() override; // 0x0069037C slot 0x00
    // 0x00690348 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x0068FFC0 slot 0x0C
    oml::framework::Result Finalize() override; // 0x00690288 slot 0x18
    oml::framework::Result Calc() override; // 0x006901A0 slot 0x24
    oml::framework::Result Draw() override; // 0x0068FF6C slot 0x30
    u32 GetTypeMask() override; // 0x00766EAC slot 0x3C (name is ours)

    // (title screen) the cameras are made now (BsNpcMgr, once the NPCs of the title are placed)
    static void InitializeOnTitle(); // 0x0068FCFC
    // the g3d camera of the scene (the second one while the second camera is active)
    g3d::Camera* GetG3dCamera(); // 0x0068F650

private:
    // the view matrix and the g3d camera from a camera; with isMain the eye and the target lie on the curve of the
    // world (stage::HasWorldCurve stages) and the up vector follows its turn
    void UpdateView(g3d::Camera* g3dCamera, nn::math::MTX34* viewMtx, const CameraBase* camera, bool isMain); // 0x0068F7B0

public:
    // set when the process starts on the title screen (the cameras are made later), else with s_pInstance
    static BsCamera* s_pTitleInstance;
    // the camera process (NULL: none, or not made yet)
    static BsCamera* s_pInstance;

    g3d::Camera m_MainG3dCamera;         // 0x014
    g3d::Camera m_SubG3dCamera;          // 0x0DC
    CameraBase* m_pCamera;               // 0x1A4 the current camera (the game camera)
    CameraBase* m_pSubCamera;            // 0x1A8 the second camera while it is active, else NULL
    nw::math::Frustum m_Frustum;         // 0x1AC the view volume of the last camera (the field culls against it)
    nn::math::MTX34 m_ViewMtx;           // 0x29C of m_pCamera
    nn::math::MTX34 m_SubViewMtx;        // 0x2CC of m_pSubCamera
    CameraGame* m_pGameCamera;           // 0x2FC made in Initialize
    CameraCatalog m_CatalogCamera;       // 0x300
    bool m_KeepGameCamera;               // 0x33C Finalize does not delete m_pGameCamera (cleared in Initialize)
};
ASSERT_OFFSET(BsCamera, m_MainG3dCamera, 0x14);
ASSERT_OFFSET(BsCamera, m_SubG3dCamera, 0xDC);
ASSERT_OFFSET(BsCamera, m_pCamera, 0x1A4);
ASSERT_OFFSET(BsCamera, m_Frustum, 0x1AC);
ASSERT_OFFSET(BsCamera, m_ViewMtx, 0x29C);
ASSERT_OFFSET(BsCamera, m_pGameCamera, 0x2FC);
ASSERT_OFFSET(BsCamera, m_CatalogCamera, 0x300);
ASSERT_SIZE(BsCamera, 0x340);
