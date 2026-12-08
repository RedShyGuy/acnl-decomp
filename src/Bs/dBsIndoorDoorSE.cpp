#include "Bs/dBsIndoorDoorSE.h"
#include "Bs/dBsStrcMgr.h"
#include "field/dFdInfo.h"

// 0x00950500
BsIndoorDoorSE* BsIndoorDoorSE::s_pInstance;

namespace {

// the frames of the door sequences: with knocking, without, at a special door (tent, automatic door)
const u32 DOOR_FRAMES_KNOCK = 86;
const u32 DOOR_FRAMES_NO_KNOCK = 74;
const u32 DOOR_FRAMES_SPECIAL = 80;
// the frame the sequence starts at without knocking
const s32 START_FRAME_NO_KNOCK = 12;

// the sequence of the door sounds (none: false)
DECOMP_ALWAYS_INLINE bool Play(const nn::math::VEC3* position, bool isKnock, bool isOpen, bool isIgnoreMaster)
{
    if (BsIndoorDoorSE::s_pInstance == NULL) {
        return false;
    }
    return BsIndoorDoorSE::s_pInstance->m_Door.Start(position, isKnock, isOpen, isIgnoreMaster);
}

} // namespace

// 0x00256314
bool BsIndoorDoorSE::EndInitialize()
{
    s_pInstance = this;
    return true;
}

// 0x00256328
oml::framework::Result BsIndoorDoorSE::UpdateInitialize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x00256330
bool BsIndoorDoorSE::StartInitialize()
{
    s_pInstance = this;
    m_Door.m_Position.x = FdInfo::BLOCK_WORLD_SIZE_HALF_ZF;
    m_Door.m_Position.z = FdInfo::BLOCK_WORLD_SIZE_ZF;
    m_Door.m_Position.y = FdInfo::UNIT_WORLD_SIZE_ZF;
    m_Door.m_Sound.Start(&m_Door.m_Position);
    return true;
}

// 0x00256384
bool BsIndoorDoorSE::EndFinalize()
{
    return true;
}

// 0x0025638C
oml::framework::Result BsIndoorDoorSE::UpdateFinalize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x00256394
bool BsIndoorDoorSE::StartFinalize()
{
    s_pInstance = NULL;
    m_Door.m_Sound.Stop();
    return true;
}

// 0x002563B8
bool BsIndoorDoorSE::PlayKnockAndOpen(const nn::math::VEC3* position, bool isKnock, bool isIgnoreMaster)
{
    return Play(position, isKnock, true, isIgnoreMaster);
}

// 0x002563F4
bool BsIndoorDoorSE::PlayOpen(const nn::math::VEC3* position, bool isIgnoreMaster)
{
    return Play(position, false, true, isIgnoreMaster);
}

// 0x0025642C
bool BsIndoorDoorSE::PlayKnock(const nn::math::VEC3* position, bool isIgnoreMaster)
{
    return Play(position, true, false, isIgnoreMaster);
}

// 0x00256464
oml::framework::Result BsIndoorDoorSE::Calc()
{
    m_Door.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00256478
u32 BsIndoorDoorSE::GetDoorFrames(bool isKnock)
{
    u32 knock;
    u32 open;
    u32 close;
    u32 melody;
    bool isSpecialDoor;
    if (!BsStrcMgr::GetDoorSounds(&knock, &open, &close, &melody, &isSpecialDoor)) {
        return 0;
    }
    if (static_cast<s32>(knock) < 0) {
        isKnock = false;
    }
    if (isSpecialDoor) {
        return DOOR_FRAMES_SPECIAL;
    }
    return isKnock ? DOOR_FRAMES_KNOCK : DOOR_FRAMES_NO_KNOCK;
}

// 0x002564D8 (name is ours)
bool AudioDoorSequence::Start(const nn::math::VEC3* position, bool isKnock, bool isOpen, bool isIgnoreMaster)
{
    if (m_IsActive) {
        return false;
    }
    m_IsOpen = false;
    m_IsKnock = false;
    m_Sound.SetIsIgnoreMaster(isIgnoreMaster);
    m_Position.x = position->x;
    m_Position.y = position->y;
    m_Position.z = position->z;
    bool isSpecialDoor = false;
    if (BsStrcMgr::GetDoorSounds(&m_KnockSound, &m_OpenSound, &m_CloseSound, &m_MelodySound, &isSpecialDoor)) {
        m_IsActive = true;
        if (static_cast<s32>(m_KnockSound) < 0) {
            m_IsKnock = false;
        }
        if (isSpecialDoor) {
            // (no knocking at a special door)
            m_IsKnock = false;
            m_IsSpecialDoor = true;
            m_Frame = 0;
            m_IsOpen = isOpen;
        } else {
            m_IsKnock = isKnock;
            m_IsOpen = isOpen;
            m_IsSpecialDoor = false;
            m_Frame = m_IsKnock ? 0 : START_FRAME_NO_KNOCK;
        }
    }
    return m_IsKnock || m_IsOpen;
}

// 0x002565D8
BsIndoorDoorSE::BsIndoorDoorSE()
    : m_Door(FdInfo::BLOCK_WORLD_SIZE_HALF_ZF, FdInfo::BLOCK_WORLD_SIZE_ZF, FdInfo::UNIT_WORLD_SIZE_ZF)
{
}

// 0x00256678
// 0x00256654 (deleting dtor)
BsIndoorDoorSE::~BsIndoorDoorSE()
{
    // (only the members are destroyed)
}
