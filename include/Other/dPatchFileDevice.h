#pragma once

#include "decomp.h"
#include "sead/RuntimeTypeInfo/seadDerive.h"
#include "sead/seadCtrFileStreamFileDevice.h"

// RTTI 15PatchFileDevice @ 0x008CC110
// vtable 0x008F1E4C (vptr 0x008F1E54), offset_to_top 0, 30 entries
class PatchFileDevice : public ::sead::CtrFileStreamFileDevice
{
public:
    explicit PatchFileDevice(const sead::SafeStringBase<char>& driveName); // ctor address unknown
    virtual ~PatchFileDevice(); // 0x0053F018 slot 0x00 | slot vf_0x00 of sead::IDisposer
    // 0x0029EF9C slot 0x04 | slot vf_0x04 of sead::IDisposer (deleting dtor)
    // whether the class is the one of typeInfo or derives from it
    virtual bool isKindOf(const sead::RuntimeTypeInfo::Interface* typeInfo) const // 0x0071CB04 (name is ours)
    {
        return typeInfo == getTypeInfoStatic() ? true : CtrFileStreamFileDevice::isKindOf(typeInfo);
    }
    virtual const sead::RuntimeTypeInfo::Interface* getTypeInfo() const // 0x0071CAB8 (name is ours)
    {
        return getTypeInfoStatic();
    }
    // the type information of the class (inline everywhere; name is ours)
    static const sead::RuntimeTypeInfo::Interface* getTypeInfoStatic()
    {
        // 0x00983298 (guard 0x00983294)
        static const sead::RuntimeTypeInfo::Derive<sead::CtrFileStreamFileDevice> s_TypeInfo;
        return &s_TypeInfo;
    }
    virtual const char* getMountName() const; // 0x0071CAA8 slot 0x74
};
