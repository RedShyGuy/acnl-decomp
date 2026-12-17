#include "Bs/dBsTourBalloonMgr.h"

#include "oml/framework/dProcess.h"

// The parts of BsTourBalloonMgr in the main program (the class itself is in ModuleTour, see the header).

// 0x0094FDD8
BsTourBalloonMgr* BsTourBalloonMgr::s_pInstance;

// 0x00954B0C
u32 BsTourBalloonMgr::s_ReceivedMode;

// 0x002D05C0 (name is ours)
void BsTourBalloonMgr::Packet::Clear()
{
    flags = 0;
    balloons = 0;
    x = 0;
    z = 0;
    s_ReceivedMode = 0;
}

// 0x007F03CC
template oml::framework::Process* oml::framework::Process::Create<BsTourBalloonMgr>();
