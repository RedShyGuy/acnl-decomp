#include "Ac/dAcVersatilePlate.h"
#include "field/dFdInfo.h"

// 0x002AA2A4
void AcVersatilePlate::SetMessage(const char* file, s32 number)
{
    VersatilePlateTalkRecept* recept = static_cast<VersatilePlateTalkRecept*>(m_pRecept);
    recept->m_File.format("%s", file);
    recept->m_Number = number;
}

// 0x002AA304 slot 0x00
// 0x002AA2CC (deleting dtor)
AcVersatilePlate::~AcVersatilePlate()
{
    // (only the bases are destroyed)
}

// 0x0071D820 slot 0x90
u16 AcVersatilePlate::GetActorIndex()
{
    s32 x = 0;
    s32 z = 0;
    FdInfo::ToUnit(x, z, static_cast<const nn::math::VEC3&>(m_Position));
    return z + (x << 8);
}

// 0x007F0064
template oml::framework::Process* oml::framework::Process::Create<AcVersatilePlate>();
