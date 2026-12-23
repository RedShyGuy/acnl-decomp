#include "nn/nwm/nwm_BeaconDescriptionReader.h"

namespace nn {
namespace nwm {
// 0x003E22F4 | fefates:bytes [tier B]
nn::nwm::BeaconDescriptionReader::BeaconDescriptionReader(const nn::nwm::BssDescription* bss) : BssDescriptionReaderBase(bss)
{
    if (bss != NULL) {
        m_Reader.SetData(reinterpret_cast<const u8*>(bss) + bss->ieOffset, bss->ieSize);
    }
}

// 0x003E238C slot 0x00 | fefates:bytes
// 0x003E2358 (deleting dtor)
nn::nwm::BeaconDescriptionReader::~BeaconDescriptionReader()
{
    m_Reader.SetData(NULL, 0);
}

} // namespace nwm
} // namespace nn
