#include "nn/nex/nex_AnyGatheringAdapter.h"
#include "nn/nex/_Type_string/_Type_string_Api.h"
#include "nn/nex/nex_Buffer.h"
#include "nn/nex/nex_DynamicGathering.h"
#include "nn/nex/nex_Message.h"

namespace nn {
namespace nex {
// 0x00976CB4 (name is ours)
qList<Gathering*>* AnyGatheringAdapter::s_pPrototypes;
// 0x00976CB8 (name is ours)
AnyGatheringAdapter AnyGatheringAdapter::s_Instance;
// 0x00AE6B18 (name is ours)
CriticalSection AnyGatheringAdapter::s_Lock(0x20000000);
// 0x009830A8 (name is ours)
template <> AnyObjectAdapter<Gathering, String>* AnyObjectAdapter<nn::nex::Gathering, nn::nex::String>::s_pInstance = NULL;

// 0x00391560 slot 0x00
// 0x0039155C (deleting dtor)
nn::nex::AnyGatheringAdapter::~AnyGatheringAdapter()
{
    // nothing to do: the prototypes go with the last use
}

// 0x00390FC0 | fefates:callseq [tier C]
u32 nn::nex::AnyGatheringAdapter::RegisterUse()
{
    ScopedCS lock(s_Lock);
    if (s_Instance.m_UseCount == 0) {
        s_pPrototypes = new qList<Gathering*>();
    }
    s_pInstance = &s_Instance;
    return ++s_Instance.m_UseCount;
}

// 0x003910AC | fefates:callgraph [tier C]
u32 nn::nex::AnyGatheringAdapter::UnregisterUse()
{
    ScopedCS lock(s_Lock);
    if (--s_Instance.m_UseCount == 0) {
        s_Instance.UnregisterAllPrototypes();
        s_pInstance = NULL;
        delete s_pPrototypes;
        s_pPrototypes = NULL;
    }
    return s_Instance.m_UseCount;
}

// 0x003911E0 | fefates:callseq [tier C]
bool nn::nex::AnyGatheringAdapter::RegisterPrototype(nn::nex::Gathering* pPrototype)
{
    ScopedCS lock(s_Lock);
    bool isRegistered = FindPrototype(pPrototype->GetGatheringType()) != NULL;
    if (isRegistered) {
        return false;
    }
    // (the type of a clone must be the own one)
    Gathering* pClone = pPrototype->Clone();
    bool isValid;
    {
        String cloneType = pClone->GetGatheringType();
        String type = pPrototype->GetGatheringType();
        isValid = String::IsEqual(cloneType.m_pString, type.m_pString);
    }
    if (pClone != NULL) {
        delete pClone;
    }
    if (isValid) {
        s_pPrototypes->push_back(pPrototype);
    }
    return isValid;
}

// 0x003913C4 (name is ours)
bool nn::nex::AnyGatheringAdapter::UnregisterPrototype(const nn::nex::String& type)
{
    ScopedCS lock(s_Lock);
    qList<Gathering*>::iterator it = s_pPrototypes->begin();
    while (it != s_pPrototypes->end()) {
        if (String::IsEqual((*it)->GetGatheringType().m_pString, type.m_pString)) {
            if (*it != NULL) {
                delete *it;
            }
            s_pPrototypes->erase(it);
            return true;
        }
        ++it;
    }
    return false;
}

// 0x003914CC (name is ours)
void nn::nex::AnyGatheringAdapter::UnregisterAllPrototypes()
{
    ScopedCS lock(s_Lock);
    while (s_pPrototypes->begin() != s_pPrototypes->end()) {
        String type = s_pPrototypes->front()->GetGatheringType();
        UnregisterPrototype(type);
    }
}

// 0x0072C7D4 | fefates:callgraph [tier C]
nn::nex::Gathering* nn::nex::AnyGatheringAdapter::FindPrototype(const nn::nex::String& type) const
{
    ScopedCS lock(s_Lock);
    qList<Gathering*>::iterator it = s_pPrototypes->begin();
    while (it != s_pPrototypes->end()) {
        if (String::IsEqual((*it)->GetGatheringType().m_pString, type.m_pString)) {
            return *it;
        }
        ++it;
    }
    return NULL;
}

} // namespace nex
} // namespace nn
