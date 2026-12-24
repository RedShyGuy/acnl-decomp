#include "photo/dMgr.h"
#include "sead/seadIDisposer.h"
#include "photo/dMgr_SingletonDisposer_.h"

namespace photo {
// 0x00954F10
Mgr* Mgr::s_pInstance;

// ctor address unknown
photo::Mgr::SingletonDisposer_::SingletonDisposer_()
{
}

// 0x005B3554 slot 0x00 | slot vf_0x00 of sead::IDisposer
photo::Mgr::SingletonDisposer_::~SingletonDisposer_()
{
}
} // namespace photo
