#include "Npc/dNpcNetShareInfo_SingletonDisposer_.h"

// 0x0029D5E8 slot 0x00
// 0x0029D5A4 (deleting dtor)
NpcNetShareInfo::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pSingletonDisposer) {
        s_pSingletonDisposer = NULL;
        s_pInstance = NULL;
    }
}
