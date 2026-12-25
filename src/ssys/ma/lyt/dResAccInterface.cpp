#include "ssys/ma/lyt/dResAccInterface.h"

// (ResAccInterface has no out-of-line functions)

// 0x00568A08
void* ssys::ma::lyt::ResAccInterface::GetResource(u32 type, const char* name) const
{
    return m_pResourceAccessor->GetResource(type, name, NULL);
}
