#pragma once

#include "decomp.h"
#include "nn/gr/CTR/detail/gr_Command.h"
#include "nn/gr/CTR/detail/gr_CommandHeader.h"

namespace nn {
namespace gr {
namespace CTR {
// The six texture combiner stages and the combiner buffer (member names are ours; values are the
// PICA register fields on 3dbrew, source 14 = constant color, 15 = previous stage).
class Combiner
{
public:
    // the RGB or alpha half of a stage (name is ours)
    struct Combine
    {
        explicit Combine(u8 stageIndex)
            : m_Combine(0), m_Scale(0), m_BufferInput(0)
        {
            m_Operand[0] = 0;
            m_Operand[1] = 0;
            m_Operand[2] = 0;
            // the first stage starts from the constant color, the others from the previous stage
            m_Source[0] = (stageIndex == 0) ? 14 : 15;
            m_Source[1] = (stageIndex == 0) ? 14 : 15;
            m_Source[2] = (stageIndex == 0) ? 14 : 15;
        }

        Combine() {}

        u8 m_Combine;       // 0x0
        u8 m_Operand[3];    // 0x1
        u8 m_Source[3];     // 0x4
        u8 m_Scale;         // 0x7
        u8 m_BufferInput;   // 0x8, the previous buffer instead of the previous stage
    };

    class Stage
    {
    public:
        Stage(); // 0x0034B4E4 | fefates:bytes [tier B]
        explicit Stage(int index); // 0x0034B398 | fefates:bytes-fuzzy [tier B]

        // presets of RGB and alpha (the names are ours, after the PICA fields): the stage passes
        // texture 0 on, or multiplies the primary color with texture 0
        void SetReplaceTexture0(); // 0x0034B2CC (name is ours)
        void SetModulatePrimaryColorTexture0(); // 0x0034B328 (name is ours)

        // 0x00728A80 | fefates:bytes [tier B]
        u32* MakeCommand(u32* command) const
        {
            *command++ = m_Rgb.m_Source[0] | (m_Rgb.m_Source[1] << 4) | (m_Rgb.m_Source[2] << 8) | (m_Alpha.m_Source[0] << 16)
                | (m_Alpha.m_Source[1] << 20) | (m_Alpha.m_Source[2] << 24);
            *command++ = PICA_COMMAND_HEADER_SEQUENCE(m_Register, 0xF, 4);
            *command++ = m_Rgb.m_Operand[0] | (m_Rgb.m_Operand[1] << 4) | (m_Rgb.m_Operand[2] << 8) | (m_Alpha.m_Operand[0] << 12)
                | (m_Alpha.m_Operand[1] << 16) | (m_Alpha.m_Operand[2] << 20);
            *command++ = m_Rgb.m_Combine | (m_Alpha.m_Combine << 16);
            *command++ = detail::PackColor(m_ColorR, m_ColorG, m_ColorB, m_ColorA);
            *command++ = m_Rgb.m_Scale | (m_Alpha.m_Scale << 16);
            return command;
        }

        Combine m_Rgb;      // 0x00
        Combine m_Alpha;    // 0x09
        u8 m_ColorR;        // 0x12, constant color
        u8 m_ColorG;        // 0x13
        u8 m_ColorB;        // 0x14
        u8 m_ColorA;        // 0x15
        u16 m_Register;     // 0x16, first register of the stage
    };

    static const s32 STAGE_COUNT = 6;

    Combiner(); // 0x0034B548 | fefates:bytes-fuzzy [tier B]

    // 0x0072893C | fefates:bytes [tier B]
    u32* MakeCommand(u32* command) const
    {
        for (int i = 0; i < STAGE_COUNT; ++i) {
            command = m_Stages[i].MakeCommand(command);
        }
        // which of stages 1 to 4 write their result into the combiner buffer
        *command++ = (m_Stages[1].m_Rgb.m_BufferInput << 8) | (m_Stages[1].m_Alpha.m_BufferInput << 12)
            | ((m_Stages[2].m_Rgb.m_BufferInput << 9) | (m_Stages[2].m_Alpha.m_BufferInput << 13))
            | ((m_Stages[3].m_Rgb.m_BufferInput << 10) | (m_Stages[3].m_Alpha.m_BufferInput << 14))
            | ((m_Stages[4].m_Rgb.m_BufferInput << 11) | (m_Stages[4].m_Alpha.m_BufferInput << 15));
        *command++ = PICA_COMMAND_HEADER_MASK(0xE0, 0x2);
        *command++ = detail::PackColor(m_BufferColorR, m_BufferColorG, m_BufferColorB, m_BufferColorA);
        *command++ = PICA_COMMAND_HEADER(0xFD);
        return command;
    }

    Stage m_Stages[STAGE_COUNT];    // 0x00
    u8 m_BufferColorR;              // 0x90
    u8 m_BufferColorG;              // 0x91
    u8 m_BufferColorB;              // 0x92
    u8 m_BufferColorA;              // 0x93
};
ASSERT_SIZE(Combiner::Combine, 0x9);
ASSERT_SIZE(Combiner::Stage, 0x18);
ASSERT_SIZE(Combiner, 0x94);
} // namespace CTR
} // namespace gr
} // namespace nn
