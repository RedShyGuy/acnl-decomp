#include "Bs/dBsFtrMgr.h"
#include "ssys/ma/dVec3.h"
#include "Sound/sound_Extern.h"

// 0x002AA6D0
BsFtrMgr::ThereminSound::ThereminSound() : m_IsStarted(false)
{
}

// 0x002AA658
void BsFtrMgr::ThereminSound::Start()
{
    SoundObjTheremin::Start();
    m_IsStarted = true;
}

// 0x002AA670
void BsFtrMgr::ThereminSound::Update(const ssys::ma::Vec3* position, f32 distance)
{
    // (the position relative to the camera)
    ssys::ma::Vec3 relative;
    ToCameraSpace(&relative, position);
    SoundObjTheremin::Update(&relative, distance);
}

// 0x002AA6A8
void BsFtrMgr::ThereminSound::Stop()
{
    if (m_IsStarted) {
        SoundObjTheremin::Stop();
        m_IsStarted = false;
    }
}

// 0x002477FC
void BsFtrMgr::ThereminSound::StopSound()
{
    SoundObjTheremin::StopSound();
}

// 0x0024786C
BsFtrMgr::ThereminSound::~ThereminSound()
{
    // (only the base is destroyed)
}
