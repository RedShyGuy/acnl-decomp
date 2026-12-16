#pragma once

#include "decomp.h"
#include "Camera/dCameraShutter.h"
#include "netgame/netgame_Api.h"
#include "Other/dDemoActor.h"
#include "Photo/dPhotoBoxFrame.h"
#include "script/dITalkRecept.h"

// The Photo Booth (class name after the RTTI, all other names are ours): the talk "Ready... cheese!" of
// NPC_Obj_Common, the countdown of PhotoBoxFrame with its sounds, the photo of the top screen as the picture of the
// passport (photo::Mgr::CaptureTpcPicture into SvPlayer::hasTpcPic) with the shutter of CameraShutter, then the
// passport menu (BsMenuMgr::OpenPassportForPhoto); "retake" starts again at the talk, otherwise the player gets
// SvPlayerFlags::hasTpcPicture and leaves the stage by its entrance 0. The reaction menu stays open during the talk
// when the player has any emoticon.
// RTTI 10AcPhotoMgr @ 0x008CAF34
// vtable 0x008EBB44 (vptr 0x008EBB4C), offset_to_top 0, 32 entries
// vtable 0x008EBBCC (vptr 0x008EBBD4), offset_to_top -104, 63 entries
class AcPhotoMgr : public ::DemoActor, public ::script::ITalkRecept
{
public:
    // the states (m_State, m_NextState; the functions in s_BeginFuncs / s_UpdateFuncs)
    enum State : u8
    {
        STATE_ORDER = 0,     // the demo talk is ordered until DemoActor message 4 starts it
        STATE_START = 1,     // the talk takes this recept (20 frames)
        STATE_TALK = 2,      // "Ready... cheese!" (the reaction menu is locked while the talk runs)
        STATE_COUNT = 3,     // the countdown 3, 2, 1 (30 frames each)
        STATE_SHUTTER = 4,   // the photo is taken, the shutter animation
        STATE_OPEN_PASSPORT = 5,
        STATE_WAIT_PASSPORT = 6, // until the passport menu is open
        STATE_PASSPORT = 7,  // until the passport menu is closed
        STATE_CLOSE = 8,     // the reaction menu is closed, until no menu is open
        STATE_END = 9,       // the talk is released and the player leaves by the entrance 0
        STATE_NUM = 10,
        STATE_NONE = STATE_NUM, // (m_NextState: no change)
    };

    AcPhotoMgr(); // 0x0018E2D4
    virtual ~AcPhotoMgr(); // 0x0018E45C slot 0x00
    // 0x0018E3E4 slot 0x04 (deleting dtor)
    // 0x00771D50 (thunk)
    // 0x00771CDC (deleting thunk)
    oml::framework::Result Initialize() override; // 0x0018E188 slot 0x0C
    oml::framework::Result Finalize() override; // 0x0018E2A0 slot 0x18
    oml::framework::Result Calc() override; // 0x0018E1E8 slot 0x24
    oml::framework::Result Draw() override; // 0x0018E15C slot 0x30
    // message 4 starts the talk (STATE_START)
    void vf_0x50(u8 message, netgame::PlayerNo player) override; // 0x0018E2C4 slot 0x50
    // the number of the message of the talk: NPC_OBJ_COMMON_PHOTO_BOOTH_READY in STATE_TALK,
    // NPC_OBJ_COMMON_UNKNOWN_45 in STATE_WAIT_PASSPORT (dead: no talk is started there, the talk of STATE_TALK is closed
    // before STATE_COUNT, and the file has no message 45; a leftover)
    void OnMessage(script::TalkLabel* message) override; // 0x0018E128 slot 0x78 (ITalkRecept slot 0x98, thunk 0x00771CAC)
    // in STATE_TALK the talk ends after its page
    void OnPageEnd(u8 value) override; // 0x0018DC40 slot 0x7C (ITalkRecept slot 0xA4, thunk 0x00771C78)

    // the begin / update functions of the states
    void BeginOrder(); // 0x0018DF54
    void UpdateOrder(); // 0x0052CB80 (folded)
    void BeginStart(); // 0x0018E07C
    void UpdateStart(); // 0x0018DF58
    void BeginTalk(); // 0x0018DD3C
    void UpdateTalk(); // 0x0018DC70
    void BeginCount(); // 0x0018E0BC
    void UpdateCount(); // 0x0018DF6C
    void BeginShutter(); // 0x0018DEF0
    void UpdateShutter(); // 0x0018DE14
    void BeginOpenPassport(); // 0x0018E104
    void UpdateOpenPassport(); // 0x0018E028
    void BeginWaitPassport(); // 0x0018E124
    void UpdateWaitPassport(); // 0x0018E108
    void BeginPassport(); // 0x0018DEC0
    void UpdatePassport(); // 0x0018DDAC
    void BeginClose(); // 0x0018DEC4
    void UpdateClose(); // 0x0018DDF8
    void BeginEnd(); // 0x0018E0C0
    void UpdateEnd(); // 0x0018E024
    // (m_pShutterFunc of STATE_SHUTTER) the shutter animation until it is done
    void CalcShutter(); // 0x0018DBEC

    typedef void (AcPhotoMgr::*StateFunc)();
    static const StateFunc s_BeginFuncs[STATE_NUM];
    static const StateFunc s_UpdateFuncs[STATE_NUM];

    // (the members start in the tail padding of ITalkRecept)
    u8 m_State;              // 0x0E1
    u8 m_NextState;          // 0x0E2 (STATE_NONE: no change)
    s32 m_Timer;             // 0x0E4 the frames in the state
    u8 m_UnknownE8;          // 0x0E8 (only cleared)
    // (u8 flags: the original reads them with ldrb)
    u8 m_IsReactionOpen;     // 0x0E9 the reaction menu was opened for the talk
    u8 m_IsReactionLocked;   // 0x0EA the reaction menu is locked while the talk runs
    CameraShutter m_Shutter; // 0x0EC
    void (AcPhotoMgr::*m_pShutterFunc)(); // 0x4CC (NULL: none)
    PhotoBoxFrame m_Frame;   // 0x4D4
};
ASSERT_OFFSET(AcPhotoMgr, m_State, 0xE1);
ASSERT_OFFSET(AcPhotoMgr, m_Timer, 0xE4);
ASSERT_OFFSET(AcPhotoMgr, m_IsReactionLocked, 0xEA);
ASSERT_OFFSET(AcPhotoMgr, m_Shutter, 0xEC);
ASSERT_OFFSET(AcPhotoMgr, m_pShutterFunc, 0x4CC);
ASSERT_OFFSET(AcPhotoMgr, m_Frame, 0x4D4);
ASSERT_SIZE(AcPhotoMgr, 0x8B8);
