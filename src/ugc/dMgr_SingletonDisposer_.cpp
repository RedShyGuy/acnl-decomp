#include "sead/seadIDisposer.h"
#include "ugc/dMgr_SingletonDisposer_.h"

// the destructor of the filter inline, as in the game (the library has its own out of line at 0x003E15CC); it must
// not be a non-inline definition, which would emit the vtable here
inline nn::ngc::CTR::ProfanityFilter::~ProfanityFilter()
{
    ugc::Mgr::FinalizeProfanityFilter(this);
}

// 0x0095D748
ugc::Mgr* ugc::Mgr::s_pInstance;
// 0x0095D74C
ugc::Mgr::SingletonDisposer_* ugc::Mgr::s_pDisposer;

// ctor candidate(s) 0x00524D70 (unverified)
ugc::Mgr::SingletonDisposer_::SingletonDisposer_()
{
}

// 0x00524E64 slot 0x00 | slot vf_0x00 of sead::IDisposer
ugc::Mgr::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pDisposer) {
        s_pDisposer = NULL;
        s_pInstance->~Mgr();
        s_pInstance = NULL;
    }
}

