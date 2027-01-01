#pragma once

#include "decomp.h"
#include "nn/nstd/nstd_String.h"
#include "nn/gr/CTR/CTR_Api.h"
#include "nn/gr/CTR/detail/gr_Command.h"
#include "nn/gr/CTR/detail/gr_CommandHeader.h"
#include "nn/gr/CTR/gr_Registers.h"
#include "nn/gr/CTR/gr_Types.h"

#include <string.h>

namespace nn {
namespace gr {
namespace CTR {
class BindSymbolVSInput;

namespace detail {
// vertex buffer base address (in units of 8 bytes) that array addresses are relative to (name is ours)
extern u32 s_VertexBufferBase;
} // namespace detail

// The vertex attribute setup: up to 12 attributes, each either read from an array or fixed.
// Member names are ours.
class Vertex
{
public:
    static const s32 ATTRIBUTE_COUNT = 12;

    // the type of an attribute in the arrays below (ARMCC calls its empty constructor for each element; name is ours)
    struct AttrType
    {
        AttrType(); // 0x007E5570 (name is ours)
        AttrType(PicaDataVertexAttrType type) : m_Value(type) {}
        operator PicaDataVertexAttrType() const { return m_Value; }

        // the size in bytes of an attribute with the type (inline in Vertex::EnableInterleavedArray; name is ours)
        static u32 GetByteSize(PicaDataVertexAttrType type)
        {
            switch (type) {
            case 0:  // s8
            case 1:  // u8
                return 1;
            case 2:  // s16
            case 4:  // s8 x2
            case 5:  // u8 x2
                return 2;
            case 3:  // f32
            case 6:  // s16 x2
            case 12: // s8 x4
            case 13: // u8 x4
                return 4;
            case 7:  // f32 x2
            case 14: // s16 x4
                return 8;
            case 8:  // s8 x3
            case 9:  // u8 x3
                return 3;
            case 10: // s16 x3
                return 6;
            case 11: // f32 x3
                return 12;
            case 15: // f32 x4
                return 16;
            default:
                return 0;
            }
        }

        PicaDataVertexAttrType m_Value; // 0x0
    };

    // one vertex array (load array) with up to 12 interleaved components
    class LoadArray
    {
    public:
        LoadArray(); // 0x0034B0E8 | fefates:bytes [tier B]
        void DisableAll(); // 0x0034B0AC | mk7dlp:callgraph [confirmed by fefates] [tier A]

        u32 m_PhysicalAddr;                                 // 0x00, 0 = unused
        AttrType m_Types[ATTRIBUTE_COUNT];                  // 0x04
        u32 m_ByteSizes[ATTRIBUTE_COUNT];                   // 0x10, 0 ends the array
        s32 m_AttrIndex[ATTRIBUTE_COUNT];                   // 0x40, -1 = padding
    };

    struct IndexStream
    {
        // 0x0034AC1C (the copy for arrays; inline elsewhere, e.g. in BalloonString::Create)
        IndexStream() : m_PhysicalAddr(0), m_DrawVertexCount(0), m_IsUnsignedByte(false) {}

        u32 m_PhysicalAddr;     // 0x00
        u32 m_DrawVertexCount;  // 0x04
        bool m_IsUnsignedByte;  // 0x08, else 16 bit indices
    };

    // a fixed attribute (name is ours)
    struct ConstAttr
    {
        ConstAttr(); // 0x0034B0A0 (name is ours)
        // not fixed, the value is 0 (inline; name is ours)
        void Disable()
        {
            m_Dimension = 0;
            m_Value[0] = 0.0f;
            m_Value[1] = 0.0f;
            m_Value[2] = 0.0f;
            m_Value[3] = 0.0f;
        }

        u8 m_Dimension; // 0x00, 0 = not fixed
        f32 m_Value[4]; // 0x04
    };

    // the layout of an interleaved array (name is ours)
    struct InterleaveInfo
    {
        InterleaveInfo()
        {
            m_Count = 0;
            for (u32 i = 0; i < ATTRIBUTE_COUNT; i++) {
                m_Types[i] = PICA_DATA_VERTEX_ATTR_BYTE_1;
            }
            for (u32 i = 0; i < ATTRIBUTE_COUNT; i++) {
                m_Symbols[i] = NULL;
            }
        }

        u8 m_Count;                                         // 0x00
        u8 m_Unknown01[3];                                  // 0x01 (not set)
        AttrType m_Types[ATTRIBUTE_COUNT];                  // 0x04
        const BindSymbolVSInput* m_Symbols[ATTRIBUTE_COUNT]; // 0x10, NULL = padding
    };

    // 0x0034B110 (the copy for arrays; inline elsewhere, e.g. in the constructors of the weather effects)
    Vertex() { Reset(); }

    void EnableAttrAsArray(const BindSymbolVSInput& symbol, u32 physicalAddr, PicaDataVertexAttrType type); // 0x0034AD70 | tier C
    void EnableAttrAsConst(const BindSymbolVSInput& symbol, u8 dimension, const f32* values); // 0x0034AEA0 | nintendogs:bytes [confirmed by fefates] [tier A]
    void EnableInterleavedArray(const InterleaveInfo& info, u32 physicalAddr); // 0x0034AF38 (name is ours)
    // 0x00727B4C | nintendogs:bytes [confirmed by fefates, mk7dlp] [tier A]
    u32* MakeDrawCommand(u32* command, const IndexStream& stream) const
    {
        *command++ = 1;
        *command++ = PICA_COMMAND_HEADER(0x25F);
        *command++ = (stream.m_IsUnsignedByte ? 0 : 0x80000000) | (stream.m_PhysicalAddr - (detail::s_VertexBufferBase << 3));
        *command++ = PICA_COMMAND_HEADER(0x227);
        *command++ = stream.m_DrawVertexCount;
        *command++ = PICA_COMMAND_HEADER(0x228);
        *command++ = 0;
        *command++ = PICA_COMMAND_HEADER_MASK(0x245, 0x1);
        *command++ = 1;
        *command++ = PICA_COMMAND_HEADER(0x22F);
        *command++ = 1;
        *command++ = PICA_COMMAND_HEADER_MASK(0x245, 0x1);
        *command++ = 1;
        *command++ = PICA_COMMAND_HEADER(0x231);
        *command++ = 0;
        *command++ = PICA_COMMAND_HEADER_MASK(0x25E, 0x8);
        *command++ = 0;
        *command++ = PICA_COMMAND_HEADER_MASK(0x25E, 0x8);
        return command;
    }
    // (inline; the same block in sead::ptcl and the weather effects of the game; name is ours) all attributes off: no
    // attribute arrays (registers 0x201-0x226) and the twelve fixed attributes set to 0
    static u32* MakeDisableAttrCommand(u32* command)
    {
        *command++ = 0;
        *command++ = PICA_COMMAND_HEADER(REG_ATTRIBBUFFERS_FORMAT_LOW);
        *command++ = 0;
        *command++ = PICA_COMMAND_HEADER(REG_ATTRIBBUFFERS_FORMAT_HIGH);
        memset(command, 0, 38 * sizeof(u32));
        command[1] = PICA_COMMAND_HEADER_SEQUENCE(REG_ATTRIBBUFFER0_OFFSET, 0xF, 35);
        command += 38;
        for (u32 i = 0; i < ATTRIBUTE_COUNT; i++) {
            command[0] = i;
            command[1] = PICA_COMMAND_HEADER_SEQUENCE(REG_FIXEDATTRIB_INDEX, 0xF, 3);
            command[2] = 0;
            command[3] = 0;
            command[4] = 0;
            command[5] = 0;
            command += 6;
        }
        return command;
    }
    // the commands of the enabled attributes, from the cache (made the first time; inline, e.g. in
    // sead::ptcl::GpuPtcle::Draw; the name is ours)
    u32* MakeEnableAttrCommand(u32* command) const
    {
        if (m_CommandCacheSize == 0) {
            m_CommandCacheSize = MakeEnableAttrCommand_(m_CommandCache) - m_CommandCache;
        }
        nnnstdMemCpy(command, m_CommandCache, m_CommandCacheSize * sizeof(u32));
        return command + m_CommandCacheSize;
    }
    // no attribute enabled, like a new one (inline, e.g. in sead::ptcl::PtclRenderer::beginStripeCalc; the
    // name is ours)
    void Reset()
    {
        m_CommandCacheSize = 0;
        memset(m_CommandCache, 0, sizeof(m_CommandCache));
        for (u32 i = 0; i < ATTRIBUTE_COUNT; i++) {
            m_IsEnabled[i] = false;
            m_LoadArrays[i].DisableAll();
            m_ConstAttrs[i].Disable();
        }
    }
    // (inline; in the shadow renderer of the game; the name is ours) the enabled attributes off again: the arrays (offset
    // and both config words, or only the second config word of an array without an address) and the fixed attributes
    u32* MakeDisableEnabledAttrCommand(u32* command) const
    {
        for (u32 i = 0; i < ATTRIBUTE_COUNT; i++) {
            if (m_LoadArrays[i].m_PhysicalAddr != 0) {
                command[0] = 0;
                command[1] = PICA_COMMAND_HEADER_SEQUENCE(REG_ATTRIBBUFFER0_OFFSET + i * 3, 0xF, 2);
                command[2] = 0;
                command[3] = 0;
                command += 4;
            } else {
                command[0] = 0;
                command[1] = PICA_COMMAND_HEADER(REG_ATTRIBBUFFER0_CONFIG2 + i * 3);
                command += 2;
            }
            if (m_ConstAttrs[i].m_Dimension != 0) {
                command[0] = i;
                command[1] = PICA_COMMAND_HEADER_SEQUENCE(REG_FIXEDATTRIB_INDEX, 0xF, 3);
                command[2] = 0;
                command[3] = 0;
                command[4] = 0;
                command[5] = 0;
                command += 6;
            }
        }
        return command;
    }
    // 0x00727BEC | mk7dlp:callgraph [confirmed by fefates] [tier A]
    u32* MakeEnableAttrCommand_(u32* command) const
    {
        u32* const attributeCount = &command[0];
        command[1] = PICA_COMMAND_HEADER_MASK(0x2B9, 0xB);
        u32* const inputCount = &command[2];
        command[3] = PICA_COMMAND_HEADER_MASK(0x242, 0x1);
        // the input permutation, low word at [4] and high word at [6]
        u32* const permutation = &command[4];
        command[4] = 0;
        command[5] = PICA_COMMAND_HEADER(0x2BB);
        command[6] = 0;
        command[7] = PICA_COMMAND_HEADER(0x2BC);
        const u32 base = detail::s_VertexBufferBase;
        command[8] = base;
        u32* const arrayHeader = &command[9];
        // the attribute formats; the upper word is only updated (original behavior)
        u32* const format = &command[10];
        command[10] = 0;
        command += 12;

        s32 arrayCount = 0;
        s32 attrCount = 0;
        for (s32 i = 0; i < ATTRIBUTE_COUNT; ++i) {
            const LoadArray& array = m_LoadArrays[i];
            if (array.m_PhysicalAddr == 0) {
                continue;
            }
            ++arrayCount;
            u32 components[2] = { 0, 0 };
            u32 offset = 0;
            u32 alignment = 1;
            u32 componentCount = 0;
            for (s32 j = 0; j < ATTRIBUTE_COUNT; ++j) {
                switch (array.m_Types[j]) {
                case 2:
                case 6:
                case 10:
                case 14: // s16
                    offset = (offset + 1) & ~1;
                    if (alignment < 2) {
                        alignment = 2;
                    }
                    break;
                case 3:
                case 7:
                case 11:
                case 15: // f32
                    offset = (offset + 3) & ~3;
                    if (alignment < 4) {
                        alignment = 4;
                    }
                    break;
                default:
                    break;
                }
                const u32 size = array.m_ByteSizes[j];
                if (size == 0) {
                    break;
                }
                offset += size;
                if (array.m_AttrIndex[j] >= 0) {
                    components[j / 8] |= attrCount << ((j % 8) * 4);
                    format[attrCount / 8] |= array.m_Types[j] << ((attrCount % 8) * 4);
                    u32& value = permutation[(attrCount / 8) * 2];
                    value = (value & ~(0xF << ((attrCount % 8) * 4))) | (array.m_AttrIndex[j] << ((attrCount % 8) * 4));
                    ++attrCount;
                } else {
                    // padding of 4, 8, 12 or 16 bytes
                    components[j / 8] |= (11 + (size >> 2)) << ((j % 8) * 4);
                }
                ++componentCount;
            }
            *command++ = array.m_PhysicalAddr - (base << 3);
            *command++ = components[0];
            *command++ = (((offset + alignment - 1) & ~(alignment - 1)) << 16) | (componentCount << 28) | components[1];
        }
        *arrayHeader = PICA_COMMAND_HEADER_SEQUENCE(0x200, 0xF, arrayCount * 3 + 2);
        if (arrayCount & 1) {
            *command++ = 0;
        }

        for (s32 i = ATTRIBUTE_COUNT - 1; i >= 0; --i) {
            const ConstAttr& attr = m_ConstAttrs[i];
            if (attr.m_Dimension == 0) {
                continue;
            }
            *command++ = attrCount;
            *command++ = PICA_COMMAND_HEADER_SEQUENCE(0x232, 0xF, 3);
            // four float24 values in three words, w first
            *command++ = ((Float32ToFloat24(attr.m_Value[2]) >> 16) & 0xFF) | (Float32ToFloat24(attr.m_Value[3]) << 8);
            *command++ = (Float32ToFloat24(attr.m_Value[2]) << 16) | ((Float32ToFloat24(attr.m_Value[1]) >> 8) & 0xFFFF);
            *command++ = (Float32ToFloat24(attr.m_Value[0]) & 0xFFFFFF) | (Float32ToFloat24(attr.m_Value[1]) << 24);
            *command++ = 0;
            u32& value = permutation[(attrCount / 8) * 2];
            value = (value & ~(0xF << ((attrCount % 8) * 4))) | (i << ((attrCount % 8) * 4));
            format[1] |= 1 << (16 + attrCount);
            ++attrCount;
        }

        *attributeCount = (attrCount - 1) | 0xA0000000;
        *inputCount = attrCount - 1;
        format[1] = (format[1] & 0x0FFFFFFF) | ((attrCount - 1) << 28);
        return command;
    }
    void DisableAttr_(u32 index); // 0x0034AC30 | nintendogs:bytes [confirmed by fefates] [tier A]

    mutable u32 m_CommandCacheSize;             // 0x000, 0 when the cache must be rebuilt
    mutable u32 m_CommandCache[84];             // 0x004
    bool m_IsEnabled[ATTRIBUTE_COUNT];          // 0x154
    LoadArray m_LoadArrays[ATTRIBUTE_COUNT];    // 0x160
    ConstAttr m_ConstAttrs[ATTRIBUTE_COUNT];    // 0x6A0
};
ASSERT_SIZE(Vertex::LoadArray, 0x70);
ASSERT_SIZE(Vertex::IndexStream, 0xC);
ASSERT_SIZE(Vertex::ConstAttr, 0x14);
ASSERT_SIZE(Vertex::InterleaveInfo, 0x40);
ASSERT_SIZE(Vertex, 0x790);
} // namespace CTR
} // namespace gr
} // namespace nn
