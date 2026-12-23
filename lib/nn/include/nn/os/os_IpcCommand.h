#pragma once

// The parts of an IPC request that all service classes of the library write in the same way (the
// names are ours; the formats are after 3dbrew "IPC").

#include "nn/Handle.h"
#include "nn/os/os_ThreadLocalRegion.h"

namespace nn {
namespace os {
namespace detail {

// a parameter smaller or larger than a word (it starts at the low byte of its word)
template <typename T>
inline void SetIpcParameter(bit32* word, const T& value)
{
    *reinterpret_cast<T*>(word) = value;
}

// a returned value that is not a single word
template <typename T>
inline const T& GetIpcParameter(const bit32* word)
{
    return *reinterpret_cast<const T*>(word);
}

// the translation descriptors: a buffer that is copied into the static buffer `index` of the
// other process, ...
inline bit32 GetIpcStaticBufferDescriptor(size_t size, s32 index)
{
    return 2 | (index << 10) | (size << 14);
}

// ... and buffers that are mapped into the service: it reads, writes or does both
inline bit32 GetIpcReadBufferDescriptor(size_t size)
{
    return 0xA | (size << 4);
}

inline bit32 GetIpcWriteBufferDescriptor(size_t size)
{
    return 0xC | (size << 4);
}

inline bit32 GetIpcReadWriteBufferDescriptor(size_t size)
{
    return 0xE | (size << 4);
}

// The index of a static buffer or a handle of a request, starting with the first one. (The receive
// buffers all have the first index: only their place in the thread local region counts.)
struct IpcIndex {
    IpcIndex() : value(0) {}

    s32 value;
};

// the kernel replaces the word behind the descriptor with the id of the calling process
inline void SetIpcProcessId(bit32* words)
{
    words[0] = 0x20;
}

// handles that the kernel copies into the other process (the descriptor has the index of the last one)
inline void SetIpcCopyHandle(bit32* words, const nn::Handle& handle, const IpcIndex& lastIndex)
{
    words[0] = lastIndex.value << 26;
    words[1] = handle.GetPrintableBits();
}

// a descriptor and the address of its buffer: two words of a command or one of the receive buffers
inline void SetIpcStaticBuffer(bit32* words, const void* buffer, size_t size, s32 index)
{
    words[0] = GetIpcStaticBufferDescriptor(size, index);
    words[1] = reinterpret_cast<uptr>(buffer);
}

inline void SetIpcReadBuffer(bit32* words, const void* buffer, size_t size)
{
    words[0] = GetIpcReadBufferDescriptor(size);
    words[1] = reinterpret_cast<uptr>(buffer);
}

inline void SetIpcWriteBuffer(bit32* words, void* buffer, size_t size)
{
    words[0] = GetIpcWriteBufferDescriptor(size);
    words[1] = reinterpret_cast<uptr>(buffer);
}

// The receive buffers of the thread for the static buffers of a reply: the first NUM are set for
// one request and get their old values back afterwards.
template <s32 NUM>
class IpcReceiveBuffers {
public:
    IpcReceiveBuffers()
    {
        m_pEntries = reinterpret_cast<Entries*>(GetIpcStaticBuffers());
        m_Saved = *m_pEntries;
    }
    ~IpcReceiveBuffers() { *m_pEntries = m_Saved; }

    void Set(s32 no, void* buffer, size_t size, const IpcIndex& index)
    {
        SetIpcStaticBuffer(m_pEntries->words[no], buffer, size, index.value);
    }

private:
    struct Entries {
        bit32 words[NUM][2];
    };

    Entries* m_pEntries;
    Entries m_Saved;
};

} // namespace detail
} // namespace os
} // namespace nn
