#include "Other/dTourList.h"
#include "sead/seadIDisposer.h"
#include "Other/dTourList_SingletonDisposer_.h"

// 0x0095D734
TourList* TourList::s_pInstance;
// 0x0095D738
TourList::SingletonDisposer_* TourList::s_pSingletonDisposer;

// (inline in TourList::createInstance)
TourList::SingletonDisposer_::SingletonDisposer_()
{
}

// 0x006C5DE4 slot 0x00 | slot vf_0x00 of sead::IDisposer
// 0x006C5DA0 (deleting dtor)
TourList::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == TourList::s_pSingletonDisposer) {
        TourList::s_pSingletonDisposer = NULL;
        TourList::s_pInstance = NULL;
    }
}

