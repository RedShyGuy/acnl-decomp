// A set of 32 bits with a random pick (BitSet32; names are ours).

#include "Bs/dBsNpcMgrExtern.h"
#include "Npc/dNpcFeeling.h"
#include "Other/dHelpers30.h"
#include "Sv/dSvInsectConventionExtern.h"

// 0x00308870 (name is ours)
void BitSet32::Clear()
{
    bits = 0;
    count = 0;
}
