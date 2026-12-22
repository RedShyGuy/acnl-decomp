#pragma once

#include "decomp.h"
#include "Sv/dSvFgName.h"

#include <string.h>

// the data of PlayerAction::ANNOUNCEMENT: the player says one or two messages of a file of AcPlayer::AnnouncementFile
// with an animation each (AcPlayer::StartAnnouncement; a pending announcement of the game lies at the start of
// PlayerOwnWork; names are ours)
#pragma pack(push, 1)
struct PlayerAnnouncement
{
    // a message with its animation
    struct Line
    {
        Line() : message(0), anim(0) {}

        u8 message;      // 0x0 the number of the message in the file (0: none)
        u16 anim;        // 0x1 HumanAnimName (from 0x276 on: no animation for the second line)
        u8 unknown3;     // 0x3
        u16 isLoop : 1;  // 0x4 the animation loops
        u16 : 15;
    };

    PlayerAnnouncement() : file(0), isSecondStarted(0), waitFrames(0), extraFrames(0)
    {
        memcpy(&item, &SvFgName::s_Empty, sizeof(item));
        isTurnToCamera = 0;
        cameraState = 0;
        isAnimDone = 0;
    }
    // an announcement of two lines (game code in the ActionPosition block; isSecondStarted and isAnimDone are 0)
    PlayerAnnouncement(u8 file, u8 message1, u16 anim1, u8 isLoop1, const SvFgName* item, u8 message2, u16 anim2,
                       u8 isLoop2, u8 extraFrames, u8 isTurnToCamera, u8 cameraState, u8 waitFrames); // 0x005D4D10

    u8 file;               // 0x00 AcPlayer::AnnouncementFile
    u8 unknown1;           // 0x01
    Line lines[2];         // 0x02
    u8 isSecondStarted;    // 0x0E the animation of the second line was started (for the copies of the other players)
    u32 item;              // 0x0F SvFgName (copied as a word; the item of the messages)
    u8 waitFrames;         // 0x13 the frames until the camera state starts (0: 1)
    u8 extraFrames;        // 0x14 added to 80 % of the first animation: the frames until the first message
    u8 unknown15;          // 0x15
    u16 isTurnToCamera : 1; // 0x16 the player turns towards the camera
    u16 cameraState : 3;    // 0x16 0: none, 1: AcPlayer::StartCameraState3, else StartCameraState2 (ended at the end)
    u16 isAnimDone : 1;     // 0x16 the animation of the first line is finished
    u16 : 11;
};
#pragma pack(pop)
ASSERT_SIZE(PlayerAnnouncement::Line, 0x6);
ASSERT_SIZE(PlayerAnnouncement, 0x18);
