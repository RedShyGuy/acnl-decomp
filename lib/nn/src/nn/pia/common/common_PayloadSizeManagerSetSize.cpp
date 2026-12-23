// common_PayloadSizeManagerSetSize.cpp (file name is ours): SetSize was a file of its own. The
// original calls it from SetSignatureSize and SetMtuSize (armlink placed it right behind them and
// made the tail call of SetMtuSize a nop); in their file ARMCC would inline it.

#include "nn/pia/common/common_PayloadSizeManager.h"
#include "nn/pia/common/common_ChunkOld.h"
#include "nn/pia/common/common_PacketOld.h"
#include "nn/pia/common/common_Result.h"

namespace nn {
namespace pia {
namespace common {
namespace {
// the IP and UDP headers in the MTU, the header of a chunk in the packet
const unsigned int IP_UDP_HEADER_SIZE = 24;
const unsigned int CHUNK_HEADER_SIZE = 14;
} // namespace

// 0x00428094 (name is ours)
nn::Result nn::pia::common::PayloadSizeManager::SetSize(unsigned int mtuSize, unsigned int signatureSize)
{
    if (mtuSize < MTU_SIZE_MIN) {
        return RESULT_INVALID_ARGUMENT;
    }
    if (MTU_SIZE_MAX < mtuSize) {
        return RESULT_INVALID_ARGUMENT;
    }
    unsigned int packetSize = mtuSize - IP_UDP_HEADER_SIZE;
    if (!PacketOld::IsValidDefaultPayloadSize(packetSize)) {
        return RESULT_INVALID_ARGUMENT;
    }
    if (!PacketOld::IsValidSignatureSize(signatureSize)) {
        return RESULT_INVALID_ARGUMENT;
    }
    unsigned int chunkDataSize = packetSize - signatureSize - CHUNK_HEADER_SIZE;
    if (!ChunkOld::IsValidDataSizeLimit(chunkDataSize)) {
        return RESULT_INVALID_ARGUMENT;
    }
    PacketOld::SetDefaultPayloadSize(packetSize);
    PacketOld::SetSignatureSize(signatureSize);
    ChunkOld::SetDataSizeLimit(chunkDataSize);
    m_MtuSize = mtuSize;
    m_SignatureSize = signatureSize;
    return nn::Result();
}

} // namespace common
} // namespace pia
} // namespace nn
