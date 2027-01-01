#pragma once

#include "decomp.h"
#include "nn/nex/nex_Buffer.h"
#include "nn/nex/nex_RootObject.h"
#include "nn/nex/nex_Time.h"

namespace nn {
namespace nex {
// Reads and writes values little endian in a Buffer (written at its end, read from m_Position).
// A read behind the end sets m_IsError. The member names are ours.
// RTTI N2nn3nex10ByteStreamE @ 0x008CDF30
// vtable 0x008FC130 (vptr 0x008FC138), offset_to_top 0, 2 entries
class ByteStream : public ::nn::nex::RootObject
{
public:
    // (inline)
    ByteStream() : m_IsError(false), m_pBuffer(new Buffer()), m_Position(0) {}
    // (inline) with a new buffer of the size
    explicit ByteStream(u32 size) : m_IsError(false), m_pBuffer(new Buffer(size)), m_Position(0) {}
    // (inline) the stream takes a reference to the buffer
    explicit ByteStream(Buffer* pBuffer) : m_pBuffer(pBuffer)
    {
        pBuffer->AcquireRef();
        m_IsError = false;
        m_Position = 0;
    }
    virtual ~ByteStream(); // 0x00354DF0 slot 0x00 | fefates:callgraph
    // 0x00354DC0 slot 0x04 | fefates:callseq (deleting dtor)

    bool ExtractRaw(unsigned char* pData, unsigned int size); // 0x00354C70 | fefates:bytes-fuzzy [tier B]
    bool Append(const nn::nex::Time* pTime); // 0x00354D20 | fefates:bytes [tier B]
    // sets the size of the content (at most the room of the buffer)
    bool SetLength(unsigned int length); // 0x00354DA0 | fefates:bytes [tier B]
    // (inline) skips size bytes; false if there are not that many
    bool Skip(u32 size)
    {
        u32 position = m_Position + size;
        if (position > m_pBuffer->m_ContentSize) {
            return false;
        }
        m_Position = position;
        return true;
    }
    // (only a nop in the original that falls into Buffer::AppendData)
    bool AppendRaw(const unsigned char* pData, unsigned size); // 0x003CF8EC | mk7dlp:callgraph [tier A]
    nn::nex::ByteStream& operator<<(const bool& value); // 0x00354E58 | mk7dlp:bytes [tier A]
    nn::nex::ByteStream& operator>>(bool& value); // 0x00354E8C | fefates:bytes [tier B]

    // a value as its bytes (the name is ours)
    template <typename T>
    bool AppendPrimitive(const T& value)
    {
        T copy = value;
        return AppendRaw(reinterpret_cast<const u8*>(&copy), sizeof(copy));
    }
    // a value (little endian); behind the end the value is 0
    template <typename T>
    bool ExtractPrimitive(T* pValue)
    {
        if (!CheckReadable(sizeof(T))) {
            *pValue = 0;
            return false;
        }
        ReadValue(m_pBuffer->m_pData + m_pBuffer->m_HeaderSize + m_Position, pValue);
        m_Position += sizeof(T);
        return true;
    }

private:
    // whether size bytes are left, an error if not (the names of the helpers are ours)
    bool CheckReadable(u32 size)
    {
        u32 remaining = m_pBuffer->m_ContentSize - m_Position;
        if (remaining >= size) {
            return true;
        }
        m_IsError = true;
        return false;
    }
    // a value from its bytes
    static void ReadValue(const u8* p, u8* pValue) { *pValue = p[0]; }
    static void ReadValue(const u8* p, s8* pValue) { *pValue = static_cast<s8>(p[0]); }
    static void ReadValue(const u8* p, u16* pValue) { *pValue = p[0] | (p[1] << 8); }
    static void ReadValue(const u8* p, u32* pValue) { *pValue = p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24); }
    static void ReadValue(const u8* p, u64* pValue)
    {
        *pValue = static_cast<u64>(p[0]) | (static_cast<u64>(p[1]) << 8) | (static_cast<u64>(p[2]) << 16) |
            (static_cast<u64>(p[3]) << 24) | (static_cast<u64>(p[4]) << 32) | (static_cast<u64>(p[5]) << 40) |
            (static_cast<u64>(p[6]) << 48) | (static_cast<u64>(p[7]) << 56);
    }
    static void ReadValue(const u8* p, s32* pValue)
    {
        u32 value;
        ReadValue(p, &value);
        *pValue = static_cast<s32>(value);
    }
    static void ReadValue(const u8* p, s64* pValue)
    {
        u64 value;
        ReadValue(p, &value);
        *pValue = static_cast<s64>(value);
    }
    static void ReadValue(const u8* p, f64* pValue)
    {
        u64 value;
        ReadValue(p, &value);
        memcpy(pValue, &value, sizeof(value));
    }

public:
    bool m_IsError;      // 0x04
    Buffer* m_pBuffer;   // 0x08
    u32 m_Position;      // 0x0C
};
ASSERT_SIZE(ByteStream, 0x10);
} // namespace nex
} // namespace nn
