#include "Other/dBase.h"

// The Can... functions call a function that only returns true, the Handle... functions fall into the ones of Process
// (in the original the calls are replaced by their only instruction or a nop).

// 0x0052A438 slot 0x08 (name after libgarden)
bool Base::CanInitialize() const
{
    if (Process::CanInitialize()) {
        return true;
    }
    return false;
}

// 0x00521610 slot 0x10 (name after libgarden)
void Base::HandleInitializationResult(oml::framework::Result result)
{
    Process::HandleInitializationResult(result);
}

// 0x0052A44C slot 0x14 (name after libgarden)
bool Base::CanFinalize() const
{
    if (Process::CanFinalize()) {
        return true;
    }
    return false;
}

// 0x00521618 slot 0x1C (name after libgarden)
void Base::HandleFinalizationResult(oml::framework::Result result)
{
    Process::HandleFinalizationResult(result);
}

// 0x0052A3A0 slot 0x20 (name after libgarden)
bool Base::CanCalc() const
{
    if (Process::CanCalc()) {
        return true;
    }
    return false;
}

// 0x00521714 slot 0x28 (name after libgarden)
void Base::HandleCalcResult(oml::framework::Result result)
{
    Process::HandleCalcResult(result);
}

// 0x0052A424 slot 0x2C (name after libgarden)
bool Base::CanDraw() const
{
    if (Process::CanDraw()) {
        return true;
    }
    return false;
}

// 0x00748D08 slot 0x3C (name is ours)
u32 Base::GetTypeMask()
{
    return TYPE_MASK_BASE;
}

namespace oml {
namespace framework {
// (the original inlines this in the deleting destructor of Base, in the file with dProcess.cpp)
inline void Process::operator delete(void* p)
{
    ::operator delete[](p);
}
} // namespace framework
} // namespace oml

