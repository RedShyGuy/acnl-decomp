#include "nn/nex/nex_DataStoreChangeMetaParam.h"

namespace nn {
namespace nex {

// 0x003B2084
nn::nex::DataStoreChangeMetaParam::DataStoreChangeMetaParam()
{
    m_DataId = 0;
    m_ModifiesFlag = 0;
    m_Name = L"";
    m_Permission = DataStorePermission(DataStoreConstants::PERMISSION_DEFAULT, qVector<u32>());
    m_DelPermission = DataStorePermission(DataStoreConstants::PERMISSION_DEFAULT, qVector<u32>());
    m_Period = DataStoreChangeMetaCompareParam::DEFAULT_PERIOD;
    m_Tags = qVector<String>();
    m_MetaBinary.clear();
    m_UpdatePassword = 0;
    m_ReferredCnt = 0;
    m_DataType = 0;
    m_Status = 0;
    m_CompareParam = DataStoreChangeMetaCompareParam();
    m_PersistenceTarget = DataStorePersistenceTarget();
}

} // namespace nex
} // namespace nn
