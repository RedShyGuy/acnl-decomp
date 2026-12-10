#include "Npc/dNpcLockPlayerPermitBit_SingletonDisposer_.h"

// 0x00331FA0 slot 0x00
// 0x00331F5C (deleting dtor)
NpcLockPlayerPermitBit::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pSingletonDisposer) {
        s_pSingletonDisposer = NULL;
        s_pInstance = NULL;
    }
}
