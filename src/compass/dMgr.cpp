#include "compass/dMgr.h"

#include "compass/dMgr_SingletonDisposer_.h"

namespace compass {
// 0x00952678
Mgr* Mgr::s_pInstance;
// 0x0095267C
Mgr::SingletonDisposer_* Mgr::s_pSingletonDisposer;

// 0x00615F50 slot 0x00 | slot vf_0x00 of sead::IDisposer
// 0x00615F0C (deleting dtor)
compass::Mgr::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == Mgr::s_pSingletonDisposer) {
        Mgr::s_pSingletonDisposer = NULL;
        Mgr::s_pInstance = NULL;
    }
}
} // namespace compass
