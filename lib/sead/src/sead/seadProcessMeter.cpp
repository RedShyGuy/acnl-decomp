#include "sead/seadProcessMeter.h"
#include "sead/seadNew.h"
#include "sead/seadProcessMeter_SingletonDisposer_.h"

#include <new>

namespace sead {
// 0x0097F86C
ProcessMeter* ProcessMeter::s_pInstance = NULL;
// 0x0097F870
ProcessMeter::SingletonDisposer_* ProcessMeter::s_pSingletonDisposer = NULL;

// 0x0054103C (name is ours)
sead::ProcessMeter* sead::ProcessMeter::createInstance(Heap* heap)
{
    if (s_pInstance == NULL) {
        u8* buffer = new (heap, 4) u8[sizeof(ProcessMeter)];
        s_pSingletonDisposer = new (buffer) SingletonDisposer_(heap);
        s_pInstance = new (buffer) ProcessMeter;
    }
    return s_pInstance;
}

// 0x005410DC slot 0x00 | slot vf_0x00 of sead::IDisposer
// 0x00541098 (deleting dtor)
sead::ProcessMeter::SingletonDisposer_::~SingletonDisposer_()
{
    if (this != ProcessMeter::s_pSingletonDisposer) {
        return;
    }
    ProcessMeter::s_pSingletonDisposer = NULL;
    ProcessMeter::s_pInstance->~ProcessMeter();
    ProcessMeter::s_pInstance = NULL;
}
} // namespace sead
