#pragma once

#include "decomp.h"
#include "Camera/dCameraShutter.h"
#include "Other/dBase.h"

namespace photo {
// RTTI N5photo8BsInvokeE @ 0x008D2DB8
// vtable 0x0090927C (vptr 0x00909284), offset_to_top 0, 16 entries
class BsInvoke : public ::Base
{
public:
    BsInvoke(); // 0x005B47C4
    virtual ~BsInvoke(); // 0x005B4894 slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x005B4854 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Initialize(); // 0x005B46BC slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Finalize(); // 0x005B477C slot 0x18 | slot vf_0x18 of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x005B46EC slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x005B46A8 slot 0x30 | slot vf_0x30 of oml::framework::Process
    void Func5B3DE4(); // 0x005B3DE4
    void Func5B42C8(); // 0x005B42C8
    CameraShutter m_Shutter; // 0x14 the shutter when the player takes a photo
    void (BsInvoke::*m_Callback)(); // 0x3F4
    u8 m_Unknown3FC[0xC]; // 0x3FC the members of the module class behind it (not decompiled yet)
    s32 m_Timer; // 0x408
};
ASSERT_OFFSET(BsInvoke, m_Shutter, 0x14);
ASSERT_OFFSET(BsInvoke, m_Callback, 0x3F4);
ASSERT_OFFSET(BsInvoke, m_Timer, 0x408);
ASSERT_SIZE(BsInvoke, 0x40C);
} // namespace photo
