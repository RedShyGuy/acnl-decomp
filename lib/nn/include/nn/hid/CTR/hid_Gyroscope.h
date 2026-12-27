#pragma once

#include "decomp.h"
#include "nn/hid/CTR/hid_HidBase.h"

namespace nn {
namespace hidlow {
namespace CTR {
class GyroscopeLowLifoRing;
} // namespace CTR
} // namespace hidlow

namespace hid {
namespace CTR {
// RTTI N2nn3hid3CTR9GyroscopeE @ 0x008CDF18
// vtable 0x008FC120 (vptr 0x008FC128), offset_to_top 0, 2 entries
class Gyroscope : public ::nn::hid::CTR::HidBase
{
public:
    Gyroscope() {}
    // 0x00354698 (deleting dtor)
    virtual ~Gyroscope() {} // 0x003546C8 slot 0x00

    nn::hidlow::CTR::GyroscopeLowLifoRing* m_pRing; // 0x8 (name is ours)
};
ASSERT_SIZE(Gyroscope, 0xC);
} // namespace CTR
} // namespace hid
} // namespace nn
