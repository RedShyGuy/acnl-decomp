#include "nn/nex/nex__DDL_DataStorePersistenceInitParam.h"
#include "nn/nex/nex_DataStorePersistenceInitParam.h"

namespace nn {
namespace nex {

// 0x003CB92C
_DDL_DataStorePersistenceInitParam& nn::nex::_DDL_DataStorePersistenceInitParam::operator=(const _DDL_DataStorePersistenceInitParam& other)
{
    m_StructureVersion = other.m_StructureVersion;
    m_PersistenceSlotId = other.m_PersistenceSlotId;
    m_DeleteLastObject = other.m_DeleteLastObject;
    return *this;
}
} // namespace nex
} // namespace nn
