#include "Sv/dSvTown.h"

// The empty destructor of a message of the bulletin board. It is not in the file of its users: the destructor of
// BsMenuBbsEditer calls it in the original (armlink replaced the call by a nop and removed the body, so it has no
// address).
SvBulletinBoardMessage::~SvBulletinBoardMessage()
{
    // empty (in the original too)
}
