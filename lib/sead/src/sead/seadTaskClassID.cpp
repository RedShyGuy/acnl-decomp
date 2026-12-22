#include "sead/seadTaskClassID.h"

namespace sead {
// 0x00982D88
TaskClassID::StringFactoryFunc TaskClassID::s_StringFactory = NULL;
// 0x00982D8C
TaskClassID::IntFactoryFunc TaskClassID::s_IntFactory = NULL;
} // namespace sead
