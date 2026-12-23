#pragma once

#include "decomp.h"
#include "nn/nex/nex_qVector.h"

namespace nn {
namespace nex {
// The receiver of the data of a DataStore object (from the file server or the meta binary). Only
// the RTTI is in the binary (no vtable of its own); the names of BeginInternal and Begin are from the
// reference symbols of the adaptor, the name of ProcessData is ours.
// Instantiations found in the binary:
//   nn::nex::DataStoreGetObjectEventListenerTemplate<unsigned int>  typeinfo 0x008CF43C
//   nn::nex::DataStoreGetObjectEventListenerTemplate<unsigned long long>  typeinfo 0x008CF444
template <typename TDataId>
class DataStoreGetObjectEventListenerTemplate
{
public:
    virtual ~DataStoreGetObjectEventListenerTemplate() {}
    // the start of the data with its meta information (from the file server, or the meta binary)
    virtual void BeginInternal(TDataId dataId, unsigned int size, unsigned int ownerId, unsigned short dataType, unsigned short version,
                               bool isFromFileServer) = 0; // slot 0x08
    // the start of the data
    virtual void Begin(TDataId dataId, unsigned int size) = 0; // slot 0x0C
    // the next part of the data; false: the job waits and tries again
    virtual bool ProcessData(const unsigned char* pData, unsigned int size) = 0; // slot 0x10
};

} // namespace nex
} // namespace nn

