#pragma once

#include "decomp.h"
#include "nn/nstd/nstd_String.h"
#include "nn/gr/CTR/detail/gr_CommandHeader.h"
#include "nn/gr/CTR/gr_Registers.h"
#include "nn/gr/CTR/detail/gr_Command.h"

#include <string.h>

namespace nn {
namespace gr {
namespace CTR {
// The fog of the fragment pipeline: the mode of TEXENV_UPDATE_BUFFER, the fog color and the commands of the fog lookup
// table (registers after 3dbrew "GPU/Internal Registers"). The class has no out-of-line function in the binary (ARMCC
// expanded it in the weather effects of the game); class and member names are ours.
class Fog
{
public:
    static const s32 LUT_COMMAND_COUNT = 132; // the index command and the 128 values with their headers

    Fog() : m_IsEnable(false), m_IsZFlip(false), m_ColorR(0xFF), m_ColorG(0xFF), m_ColorB(0xFF)
    {
        memset(m_LutCommands, 0, sizeof(m_LutCommands));
    }

    // the mode (5: fog) and the color, then the table when the fog is enabled
    u32* MakeCommand(u32* command) const
    {
        *command++ = (m_IsEnable ? 5 : 0) | ((m_IsZFlip ? 1 : 0) << 16);
        *command++ = PICA_COMMAND_HEADER_MASK(REG_TEXENV_UPDATE_BUFFER, 0x5);
        // (ARMCC reads the three bytes with one unaligned word load)
        *command++ = m_ColorR | (m_ColorG << 8) | (m_ColorB << 16);
        *command++ = PICA_COMMAND_HEADER(REG_FOG_COLOR);
        if (m_IsEnable) {
            nnnstdMemCpy(command, m_LutCommands, sizeof(m_LutCommands));
            command += LUT_COMMAND_COUNT;
        }
        return command;
    }

    bool m_IsEnable;                      // 0x000
    bool m_IsZFlip;                       // 0x001 the depth of the fog runs the other way
    u8 m_ColorR;                          // 0x002
    u8 m_ColorG;                          // 0x003
    u8 m_ColorB;                          // 0x004
    u32 m_LutCommands[LUT_COMMAND_COUNT]; // 0x008
};
ASSERT_SIZE(Fog, 0x218);
} // namespace CTR
} // namespace gr
} // namespace nn
