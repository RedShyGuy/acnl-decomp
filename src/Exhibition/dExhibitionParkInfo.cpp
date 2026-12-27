#include "Exhibition/dExhibitionParkInfo.h"

#include "Exhibition/dExhibitionParkInfo_SingletonDisposer_.h"

// 0x00953630
ExhibitionParkInfo* ExhibitionParkInfo::s_pInstance;
// 0x00953634
ExhibitionParkInfo::SingletonDisposer_* ExhibitionParkInfo::s_pSingletonDisposer;

// 0x002E129C slot 0x00 | slot vf_0x00 of sead::IDisposer
// 0x002E1258 (deleting dtor)
ExhibitionParkInfo::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == ExhibitionParkInfo::s_pSingletonDisposer) {
        ExhibitionParkInfo::s_pSingletonDisposer = NULL;
        ExhibitionParkInfo::s_pInstance = NULL;
    }
}

