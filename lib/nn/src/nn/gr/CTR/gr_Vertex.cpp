#include "nn/gr/CTR/gr_Vertex.h"
#include <string.h>
#include "nn/gr/CTR/CTR_Api.h"
#include "nn/gr/CTR/detail/gr_Command.h"
#include "nn/gr/CTR/detail/gr_CommandHeader.h"
#include "nn/gr/CTR/gr_BindSymbol.h"

namespace nn {
namespace gr {
namespace CTR {

namespace detail {
// 0x00975F44
u32 s_VertexBufferBase;
} // namespace detail

namespace {
// x, y, z, w of a fixed attribute with fewer components
// 0x0089E9E4
const f32 DEFAULT_CONST_ATTR[4] = { 0.0f, 0.0f, 0.0f, 1.0f };

inline u32 GetAttrByteSize(PicaDataVertexAttrType type)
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
} // namespace

// 0x0034AC30 | nintendogs:bytes [confirmed by fefates] [tier A]
void nn::gr::CTR::Vertex::DisableAttr_(u32 index)
{
    if (!m_IsEnabled[index]) {
        return;
    }
    m_CommandCacheSize = 0;
    if (m_ConstAttrs[index].m_Dimension != 0) {
        m_ConstAttrs[index].m_Dimension = 0;
        m_IsEnabled[index] = false;
        return;
    }

    for (s32 i = 0; i < ATTRIBUTE_COUNT; ++i) {
        LoadArray& array = m_LoadArrays[i];
        if (array.m_PhysicalAddr == 0) {
            continue;
        }
        for (s32 j = 0; j < ATTRIBUTE_COUNT; ++j) {
            if (array.m_AttrIndex[j] != static_cast<s32>(index)) {
                continue;
            }
            array.m_AttrIndex[j] = -1;
            m_IsEnabled[index] = false;

            // release the array once it has no attribute left
            if (array.m_PhysicalAddr == 0) {
                return;
            }
            for (s32 k = 0; k < ATTRIBUTE_COUNT; ++k) {
                if (array.m_AttrIndex[k] != -1) {
                    return;
                }
            }
            array.m_PhysicalAddr = 0;
            for (s32 k = 0; k < ATTRIBUTE_COUNT; ++k) {
                array.m_ByteSizes[k] = 0;
            }
            return;
        }
    }
}

// 0x0034AD70 | tier C
void nn::gr::CTR::Vertex::EnableAttrAsArray(const BindSymbolVSInput& symbol, u32 physicalAddr, PicaDataVertexAttrType type)
{
    const u32 index = symbol.m_Start;
    const u32 size = GetAttrByteSize(type);
    DisableAttr_(index);

    LoadArray* array = NULL;
    for (s32 i = 0; i < ATTRIBUTE_COUNT; ++i) {
        if (m_LoadArrays[i].m_PhysicalAddr == 0) {
            array = &m_LoadArrays[i];
            break;
        }
    }
    m_IsEnabled[index] = true;
    array->m_PhysicalAddr = physicalAddr;
    array->m_Types[0] = type;
    array->m_AttrIndex[0] = index;
    array->m_ByteSizes[0] = size;
    for (s32 i = 1; i < ATTRIBUTE_COUNT; ++i) {
        array->m_ByteSizes[i] = 0;
        array->m_AttrIndex[i] = -1;
    }
    m_CommandCacheSize = 0;
}

// 0x0034AEA0 | nintendogs:bytes [confirmed by fefates] [tier A]
void nn::gr::CTR::Vertex::EnableAttrAsConst(const BindSymbolVSInput& symbol, u8 dimension, const f32* values)
{
    const u32 index = symbol.m_Start;
    DisableAttr_(index);
    m_IsEnabled[index] = true;
    ConstAttr& attr = m_ConstAttrs[index];
    attr.m_Dimension = dimension;
    attr.m_Value[0] = (dimension > 0) ? values[0] : DEFAULT_CONST_ATTR[0];
    attr.m_Value[1] = (dimension > 1) ? values[1] : DEFAULT_CONST_ATTR[1];
    attr.m_Value[2] = (dimension > 2) ? values[2] : DEFAULT_CONST_ATTR[2];
    attr.m_Value[3] = (dimension > 3) ? values[3] : DEFAULT_CONST_ATTR[3];
    m_CommandCacheSize = 0;
}

// 0x0034AF38 (name is ours)
void nn::gr::CTR::Vertex::EnableInterleavedArray(const InterleaveInfo& info, u32 physicalAddr)
{
    LoadArray* array = NULL;
    for (s32 i = 0; i < ATTRIBUTE_COUNT; ++i) {
        if (m_LoadArrays[i].m_PhysicalAddr == 0) {
            array = &m_LoadArrays[i];
            break;
        }
    }

    for (s32 i = 0; i < ATTRIBUTE_COUNT; ++i) {
        if (info.m_Symbols[i] == NULL) {
            array->m_AttrIndex[i] = -1;
        } else {
            DisableAttr_(info.m_Symbols[i]->m_Start);
            m_IsEnabled[info.m_Symbols[i]->m_Start] = true;
            array->m_AttrIndex[i] = info.m_Symbols[i]->m_Start;
            array->m_PhysicalAddr = physicalAddr;
        }
        const PicaDataVertexAttrType type = info.m_Types[i];
        array->m_Types[i] = type;
        array->m_ByteSizes[i] = (i < info.m_Count) ? GetAttrByteSize(type) : 0;
    }
    m_CommandCacheSize = 0;
}

// 0x0034B0A0 (name is ours)
nn::gr::CTR::Vertex::ConstAttr::ConstAttr() : m_Dimension(0)
{
}

// 0x0034AC1C (not in the symbols)
nn::gr::CTR::Vertex::IndexStream::IndexStream() : m_PhysicalAddr(0), m_DrawVertexCount(0), m_IsUnsignedByte(false)
{
}

// 0x0034B110 (not in the symbols)
nn::gr::CTR::Vertex::Vertex()
{
    m_CommandCacheSize = 0;
    memset(m_CommandCache, 0, sizeof(m_CommandCache));
    for (s32 i = 0; i < ATTRIBUTE_COUNT; ++i) {
        m_IsEnabled[i] = false;
        m_LoadArrays[i].DisableAll();
        m_ConstAttrs[i].m_Dimension = 0;
        m_ConstAttrs[i].m_Value[0] = 0.0f;
        m_ConstAttrs[i].m_Value[1] = 0.0f;
        m_ConstAttrs[i].m_Value[2] = 0.0f;
        m_ConstAttrs[i].m_Value[3] = 0.0f;
    }
}

} // namespace CTR
} // namespace gr
} // namespace nn

// ARMCC's static initializer of the file: the constructors of the globals above
// 0x00788578 (static initializer)
