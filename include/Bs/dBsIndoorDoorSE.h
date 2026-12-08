#pragma once

#include "decomp.h"
#include "Audio/dAudioObjDoor.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// The door sounds of a room (class name after the RTTI, the rest is ours): one door sequence that the player code starts
// at a door (knocking and/or opening; the sounds of the stage from BsStrcMgr::GetDoorSounds).
// RTTI 14BsIndoorDoorSE @ 0x008CBB80
// vtable 0x008EFC14 (vptr 0x008EFC1C), offset_to_top 0, 22 entries
class BsIndoorDoorSE : public ::UtlBase<Base>
{
public:
    BsIndoorDoorSE(); // 0x002565D8
    virtual ~BsIndoorDoorSE(); // slot 0x00 (deleting: slot 0x04)
    oml::framework::Result Calc() override; // 0x00256464 slot 0x24
    bool StartInitialize() override; // 0x00256330 slot 0x40
    oml::framework::Result UpdateInitialize() override; // 0x00256328 slot 0x44
    bool EndInitialize() override; // 0x00256314 slot 0x48
    bool StartFinalize() override; // 0x00256394 slot 0x4C
    oml::framework::Result UpdateFinalize() override; // 0x0025638C slot 0x50
    bool EndFinalize() override; // 0x00256384 slot 0x54

    // the door sequence at position: knocking (if isKnock) and opening / only opening / only knocking (false: not started)
    static bool PlayKnockAndOpen(const nn::math::VEC3* position, bool isKnock, bool isIgnoreMaster); // 0x002563B8
    static bool PlayOpen(const nn::math::VEC3* position, bool isIgnoreMaster); // 0x002563F4
    static bool PlayKnock(const nn::math::VEC3* position, bool isIgnoreMaster); // 0x0025642C
    // the frames of the door sequence of the stage (with or without knocking; 0: no door)
    static u32 GetDoorFrames(bool isKnock); // 0x00256478

    static BsIndoorDoorSE* s_pInstance;

    AudioDoorSequence m_Door; // 0x014
};
ASSERT_SIZE(BsIndoorDoorSE, 0x11C);
