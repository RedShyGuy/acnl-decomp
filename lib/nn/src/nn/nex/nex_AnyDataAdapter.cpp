#include "nn/nex/nex_AnyDataAdapter.h"
#include "nn/nex/_Type_string/_Type_string_Api.h"
#include "nn/nex/nex_Buffer.h"
#include "nn/nex/nex_Message.h"

namespace nn {
namespace nex {
// 0x009712EC (name is ours)
u32 AnyDataAdapter::s_UseCount;
// 0x009712F0 (name is ours)
qList<Data*>* AnyDataAdapter::s_pPrototypes;
// 0x009712F4 (name is ours)
AnyDataAdapter AnyDataAdapter::s_Instance;
// 0x00AE084C (name is ours)
CriticalSection AnyDataAdapter::s_Lock(0x20000000);
// 0x009830A4 (name is ours)
template <> AnyObjectAdapter<Data, String>* AnyObjectAdapter<nn::nex::Data, nn::nex::String>::s_pInstance = NULL;

// 0x00370800 slot 0x00 | fefates:bytes
// 0x003707C8 (deleting dtor)
nn::nex::AnyDataAdapter::~AnyDataAdapter()
{
    if (s_pPrototypes != NULL) {
        UnregisterAllPrototypes();
    }
}

// 0x003706E0 | fefates:callgraph [tier C]
void nn::nex::AnyDataAdapter::Register()
{
    ScopedCS lock(s_Lock);
    if (s_UseCount == 0) {
        s_pPrototypes = new qList<Data*>();
    }
    s_UseCount++;
    s_pInstance = &s_Instance;
}

// 0x00370260 | fefates:callgraph [tier C]
void nn::nex::AnyDataAdapter::Unregister()
{
    ScopedCS lock(s_Lock);
    if (--s_UseCount == 0) {
        delete s_pPrototypes;
        s_pPrototypes = NULL;
        s_pInstance = NULL;
    }
}

namespace {
// (inline; the name is ours) the types as temporaries of the caller
inline bool IsSameCharacters(const nn::nex::String& a, const nn::nex::String& b)
{
    return nn::nex::String::IsEqual(a.m_pString, b.m_pString);
}
} // namespace

// 0x00370380 (name is ours)
bool nn::nex::AnyDataAdapter::RegisterPrototype(nn::nex::Data* pPrototype)
{
    if (FindPrototype(pPrototype->GetDataType()) != NULL) {
        return false;
    }
    // (the type of a clone must be the own one)
    Data* pClone = pPrototype->Clone();
    bool isValid = IsSameCharacters(pClone->GetDataType(), pPrototype->GetDataType());
    if (pClone != NULL) {
        delete pClone;
    }
    if (isValid) {
        s_pPrototypes->push_back(pPrototype);
    }
    return isValid;
}

// 0x00370518 (name is ours)
bool nn::nex::AnyDataAdapter::UnregisterPrototype(const nn::nex::String& type)
{
    for (qList<Data*>::iterator it = s_pPrototypes->begin(); it != s_pPrototypes->end(); ++it) {
        if (String::IsEqual((*it)->GetDataType().m_pString, type.m_pString)) {
            if (*it != NULL) {
                delete *it;
            }
            s_pPrototypes->erase(it);
            return true;
        }
    }
    return false;
}

// 0x003705E8 | fefates:bytes [tier B]
void nn::nex::AnyDataAdapter::UnregisterAllPrototypes()
{
    while (s_pPrototypes->begin() != s_pPrototypes->end()) {
        String type = s_pPrototypes->front()->GetDataType();
        UnregisterPrototype(type);
    }
}

// 0x0072AB70 | fefates:bytes [tier B]
nn::nex::Data* nn::nex::AnyDataAdapter::FindPrototype(const nn::nex::String& type) const
{
    for (qList<Data*>::iterator it = s_pPrototypes->begin(); it != s_pPrototypes->end(); ++it) {
        if (String::IsEqual((*it)->GetDataType().m_pString, type.m_pString)) {
            return *it;
        }
    }
    return NULL;
}

} // namespace nex
} // namespace nn
