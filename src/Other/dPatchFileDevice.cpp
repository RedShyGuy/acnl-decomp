#include "sead/seadCtrFileStreamFileDevice.h"
#include "Other/dPatchFileDevice.h"

// ctor address unknown
PatchFileDevice::PatchFileDevice(const sead::SafeStringBase<char>& driveName) : CtrFileStreamFileDevice(driveName)
{
}

// 0x0053F018 slot 0x00 | slot vf_0x00 of sead::IDisposer
PatchFileDevice::~PatchFileDevice()
{
}

// 0x0071CAA8 slot 0x74 (name is ours)
const char* PatchFileDevice::getMountName() const
{
    return "patch";
}
