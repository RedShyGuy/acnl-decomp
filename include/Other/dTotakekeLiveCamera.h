#pragma once

#include "decomp.h"
#include "Other/dICameraUpdater.h"
#include "Sound/dSoundRing.h"
#include "nn/math/math_Vector3.h"
#include "ssys/ma/dLoadSplit.h"

// The camera of K.K. Slider's live show in Club LOL (ModuleClub; it is the ICameraUpdater of the game camera,
// CameraGame::STATE_TARGET). At every mark of the song (SoundMgr::SGetLiveMark) it changes to a random shot of the file
// "Other/tkk_live_cam.bin" (12 shots, not one of the last four), at mark 2 (the end) it shows setting 65 and after 30
// frames it gives the camera back (setting 66). All names except the class are ours.
// RTTI 18TotakekeLiveCamera @ 0x008CC91C
// vtable 0x008F4BE8 (vptr 0x008F4BF0), offset_to_top 0, 1 entries
class TotakekeLiveCamera : public ::ICameraUpdater
{
public:
    // a shot of the file (52 bytes)
    struct Shot
    {
        enum Kind : s16
        {
            KIND_TURN = 0,  // a fixed placement that turns about a pivot every frame
            KIND_MOVE = 1,  // eases from one placement to another
        };

        s16 kind;                   // 0x00
        u8 _pad2[2];
        nn::math::VEC3_ offset;     // 0x04 (KIND_MOVE: at the start)
        union {
            struct
            {
                f32 pivotX;         // 0x10
                f32 pivotZ;         // 0x14
                f32 distance;       // 0x18
                f32 distanceSpeed;  // 0x1C (only while the distance is above 20)
                u16 rotation[2];    // 0x20
                u16 turnSpeed;      // 0x24 the turn about y per frame
            } turn;
            struct
            {
                nn::math::VEC3_ offsetEnd; // 0x10
                f32 distance;       // 0x1C
                f32 distanceEnd;    // 0x20
                s16 rotation[2];    // 0x24 about x: start and end
                s16 rotationY[2];   // 0x28 about y: start and end
                s16 frames;         // 0x2C
                s16 accel;          // 0x2E
                s16 decel;          // 0x30
            } move;
        };
    };

    TotakekeLiveCamera(); // 0x002ECBB8
    ~TotakekeLiveCamera(); // 0x002ECC2C

    // (m_pUpdate)
    void Update(CameraGame::Placement* placement) override; // 0x002ECA50 slot 0x00

    // the shots are read from the file (true when the read is done; the pointer g_pTotakekeLiveShots is set)
    bool LoadShots(); // 0x002ECB14
    bool UnloadShots(); // 0x002EC3F0
    // the game camera follows this camera
    void Start(); // 0x002EC67C
    // a new random shot
    void StartShot(CameraGame::Placement* placement); // 0x002EC404

    // (m_pUpdate) the first frame / the shots / the end
    void UpdateFirst(CameraGame::Placement* placement); // 0x002EC988
    void UpdateLive(CameraGame::Placement* placement); // 0x002EC6B4
    void UpdateEnd(CameraGame::Placement* placement); // 0x002ECA04

    void (TotakekeLiveCamera::*m_pUpdate)(CameraGame::Placement* placement); // 0x04
    u16 m_TurnAngle;            // 0x0C (KIND_TURN)
    s16 m_Mark;                 // 0x0E the mark of the song (-1: none)
    s16 m_Frame;                // 0x10
    s16 m_Shot;                 // 0x12
    SoundRing<s16, 4> m_RecentShots; // 0x14
    Shot* m_pShots;             // 0x2C
    Shot* m_pShotsEnd;          // 0x30
    s32 m_ShotNum;              // 0x34
    ssys::ma::LoadSplit m_Loader; // 0x38
};
ASSERT_OFFSET(TotakekeLiveCamera, m_RecentShots, 0x14);
ASSERT_OFFSET(TotakekeLiveCamera, m_Loader, 0x38);
ASSERT_SIZE(TotakekeLiveCamera::Shot, 0x34);

// the shots of the live camera (for the host I/O; name is ours)
extern TotakekeLiveCamera::Shot** g_pTotakekeLiveShots;
