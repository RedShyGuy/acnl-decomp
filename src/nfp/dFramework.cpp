#include "state/dMode.h"
#include "nfp/dFramework.h"

namespace nfp {
// ctor candidate(s) 0x0051CB24 (unverified)
nfp::Framework::Framework()
{
}

// 0x0051CCB4 slot 0x00
// 0x0051CC94 slot 0x04 (deleting dtor)
nfp::Framework::~Framework()
{
}

} // namespace nfp
