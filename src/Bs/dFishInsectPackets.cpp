#include "Bs/dBsFishFieldMgr.h"
#include "Bs/dBsShowMgr.h"
#include "netgame/netgame_Api.h"

// The packets of two bytes of the fish and insect managers (file name is ours): their functions lie together in a
// place of their own, and BsFishFieldMgr and BsShowMgr call them (armlink folded the two equal constructors).

// (other packets of two bytes call this constructor too)
// 0x002BBA6C (name is ours)
BsFishFieldMgr::OwnershipPacket::OwnershipPacket()
{
    index = 0;
    byte0x1 = 0;
}

// 0x002BBA6C (folded)
BsShowMgr::InsectPacket::InsectPacket()
{
    serial = 0;
    byte0x1 = 0;
}

// 0x002BBA5C (name is ours)
void BsShowMgr::InsectPacket::Clear()
{
    step = STEP_NONE;
}

// 0x002BBA20 (name is ours)
void BsShowMgr::InsectPacket::SetRequest(u32 unused, u8 serialNo)
{
    serial = serialNo;
    step = STEP_REQUEST;
    player = netgame::GetMyPlayerNo();
}
