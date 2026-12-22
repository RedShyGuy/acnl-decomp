#pragma once

#include "decomp.h"
#include "nn/nex/nex_AnyObjectAdapter.h"
#include "nn/nex/nex_CriticalSection.h"
#include "nn/nex/nex_Data.h"
#include "nn/nex/nex_String.h"
#include "nn/nex/nex_qList.h"

namespace nn {
namespace nex {
// A Data of a type that the client does not know: the type name and the header flag of the message
// are kept. (There is no such class in this binary; the two members are from
// AnyDataAdapter::StreamOut, the names are ours.)
class DynamicData : public ::nn::nex::Data
{
public:
    u8 m_Unknown0x08[0x20];         // 0x08
    String m_DataType;              // 0x28
    bool m_IsWithoutStructureHeader; // 0x30
};
ASSERT_OFFSET(DynamicData, m_DataType, 0x28);
ASSERT_OFFSET(DynamicData, m_IsWithoutStructureHeader, 0x30);

// The adapter of any<Data,string>: a prototype per type name; a read object is a clone of the
// prototype of its type (or of "DynamicData", which keeps the type name). The clients register
// the use (Register / Unregister). The names of the functions without a reference name and of the
// statics are ours.
// RTTI N2nn3nex14AnyDataAdapterE @ 0x008CE2CC
// vtable 0x008FCA3C (vptr 0x008FCA44), offset_to_top 0, 4 entries
class AnyDataAdapter : public ::nn::nex::AnyObjectAdapter<nn::nex::Data, nn::nex::String>
{
public:
    // (inline)
    AnyDataAdapter() {}
    virtual ~AnyDataAdapter(); // 0x00370800 slot 0x00 | fefates:bytes
    // 0x003707C8 slot 0x04 (deleting dtor)
    // 0x0072ABF0 slot 0x08 | fefates:bytes
    virtual void StreamIn(nn::nex::Message* pMessage, const nn::nex::Data& data) const
    {
        _Type_string::Add(pMessage, data.GetDataType());
        // the data is written into an own message first: its size goes in front of it
        Message message;
        message.m_IsWithoutStructureHeader = pMessage->m_IsWithoutStructureHeader;
        data.StreamIn(&message);
        Buffer* pBuffer = message.GetBuffer();
        u32 size = pBuffer->m_ContentSize;
        pMessage->AppendRaw(reinterpret_cast<const u8*>(&size), sizeof(size));
        pMessage->AppendRaw(pBuffer->m_pData + pBuffer->m_HeaderSize, pBuffer->m_ContentSize);
    }
    // 0x0072AC9C slot 0x0C | fefates:bytes
    virtual void StreamOut(nn::nex::Message* pMessage, nn::nex::Data** ppData) const
    {
        String type;
        _Type_string::Extract(pMessage, &type);
        bool isWithoutHeader = pMessage->m_IsWithoutStructureHeader;
        Data* pPrototype = FindPrototype(type);
        Data* pData;
        if (pPrototype != NULL) {
            pData = pPrototype->Clone();
        } else {
            Data* pDynamicPrototype = FindPrototype(String(L"DynamicData"));
            pData = NULL;
            if (pDynamicPrototype != NULL) {
                DynamicData* pDynamic = static_cast<DynamicData*>(pDynamicPrototype->Clone());
                pDynamic->m_DataType = type;
                pDynamic->m_IsWithoutStructureHeader = isWithoutHeader;
                pData = pDynamic;
            }
        }
        *ppData = pData;
        // the data of the size in front of it is read from an own message
        Buffer buffer;
        u32 size = 0;
        if (pMessage->ExtractPrimitive(&size)) {
            if (size > pMessage->m_pBuffer->m_ContentSize - pMessage->m_Position) {
                pMessage->m_IsError = true;
            } else {
                Buffer* pSource = pMessage->GetBuffer();
                buffer.AppendData(pSource->m_pData + pSource->m_HeaderSize + pMessage->m_Position, size, static_cast<unsigned>(-1));
                u32 end = pMessage->m_Position + size;
                if (pMessage->m_pBuffer->m_ContentSize >= end) {
                    pMessage->m_Position = end;
                }
            }
        }
        Message message(&buffer);
        message.m_IsWithoutStructureHeader = pMessage->m_IsWithoutStructureHeader;
        (*ppData)->StreamOut(&message);
    }

    // a use of the adapter (the first one creates the prototype list)
    static void Register(); // 0x003706E0 | fefates:callgraph [tier C]
    // the last use deletes the prototype list (not the prototypes)
    static void Unregister(); // 0x00370260 | fefates:callgraph [tier C]
    // false if there is a prototype of the type or the clone of the prototype has another type
    bool RegisterPrototype(nn::nex::Data* pPrototype); // 0x00370380
    // the prototype of the type is deleted; false if there is none
    bool UnregisterPrototype(const nn::nex::String& type); // 0x00370518
    void UnregisterAllPrototypes(); // 0x003705E8 | fefates:bytes [tier B]
    nn::nex::Data* FindPrototype(const nn::nex::String& type) const; // 0x0072AB70 | fefates:bytes [tier B]

    static u32 s_UseCount;
    static qList<Data*>* s_pPrototypes;
    static AnyDataAdapter s_Instance;
    static CriticalSection s_Lock;
};
} // namespace nex
} // namespace nn
