#pragma once

#include "decomp.h"
#include "sead/seadSafeStringBase.h"

#include <cstdarg>
#include <cstring>

namespace sead {
// Instantiations found in the binary:
//   sead::BufferedSafeStringBase<char>  typeinfo 0x008D1EFC  vtable 0x009066B0
//   sead::BufferedSafeStringBase<wchar_t>  typeinfo 0x008D1F08  vtable 0x009066C4
//
// A string in a buffer of mBufferSize characters whose last one is always the null character.
// format/appendWithFormat are the names of the reference symbols, the others are ours.
template <typename T>
class BufferedSafeStringBase : public SafeStringBase<T>
{
public:
    BufferedSafeStringBase(T* buffer, s32 size) : SafeStringBase<T>(buffer), mBufferSize(size)
    {
        assureTerminationImpl_();
    }
    virtual ~BufferedSafeStringBase() {}
    virtual void assureTerminationImpl_() const
    {
        getMutableStringTop()[mBufferSize - 1] = SafeStringBase<T>::s_NullChar;
    }

    // replaces the string by the formatted one (cut at the end of the buffer); the length or the
    // cut length
    s32 format(const T* fmt, ...);
    // format with the arguments of a va_list (name is ours)
    s32 formatV(const T* fmt, std::va_list args);
    // appends the formatted string; the new length
    s32 appendWithFormat(const T* fmt, ...);

    T* getMutableStringTop() const { return const_cast<T*>(this->mStringTop); }
    // the size of the buffer (name is ours)
    s32 getBufferSize() const { return mBufferSize; }
    // the character at index of the buffer; the null character outside the buffer
    const T& at(s32 index) const
    {
        if (index < 0 || index > mBufferSize - 1) {
            return SafeStringBase<T>::s_NullChar;
        }
        return this->mStringTop[index];
    }
    // appends the character c if there is room for it
    void append(T c)
    {
        s32 length = this->getLength();
        if (length < mBufferSize - 1) {
            getMutableStringTop()[length] = c;
            getMutableStringTop()[length + 1] = SafeStringBase<T>::s_NullChar;
        }
    }
    // the string src (cut at the end of the buffer); its length
    s32 copy(const SafeStringBase<T>& src)
    {
        T* dst = getMutableStringTop();
        const T* srcTop = src.getCString();
        if (dst == srcTop) {
            return 0;
        }
        s32 length = src.getLength();
        if (length >= mBufferSize) {
            length = mBufferSize - 1;
        }
        std::memcpy(dst, srcTop, length * sizeof(T));
        dst[length] = SafeStringBase<T>::s_NullChar;
        return length;
    }
    // the characters of a wide string, each cut to a T (cut at the end of the buffer); its length (inline, used by the
    // game; name is ours)
    s32 copyFromWideChar(const SafeStringBase<wchar_t>& src)
    {
        s32 length = src.getLength();
        if (length >= mBufferSize) {
            length = mBufferSize - 1;
        }
        T* dst = getMutableStringTop();
        const wchar_t* srcTop = src.getCString();
        for (s32 i = 0; i < length; i++) {
            dst[i] = static_cast<T>(srcTop[i]);
        }
        dst[length] = SafeStringBase<T>::s_NullChar;
        return length;
    }
    // copies length characters of src (length < 0: all; cut at the end of the buffer); the number
    // of copied characters (the version that is called, the one above is inlined)
    DECOMP_NOINLINE s32 copy(const SafeStringBase<T>& src, s32 length)
    {
        T* dst = getMutableStringTop();
        const T* srcTop = src.getCString();
        if (dst == srcTop) {
            return 0;
        }
        if (length < 0) {
            length = src.getLength();
        }
        if (length >= mBufferSize) {
            length = mBufferSize - 1;
        }
        std::memcpy(dst, srcTop, length * sizeof(T));
        dst[length] = SafeStringBase<T>::s_NullChar;
        return length;
    }
    // writes length characters of src over the string from at on (at < 0: counted from the end);
    // terminated only where the string gets longer
    DECOMP_NOINLINE s32 overwriteAt(s32 at, const SafeStringBase<T>& src, s32 length)
    {
        return overwriteAtImpl(at, src, length);
    }
    // appends length characters of src (length < 0: all; cut at the end of the buffer); the number appended
    DECOMP_NOINLINE s32 append(const SafeStringBase<T>& src, s32 length) { return overwriteAtImpl(-1, src, length); }
    // every oldStr in src (srcLength characters) is replaced by newStr, the result goes to dst (dstSize characters with
    // the null character; length: its length, optional; truncated: the result was cut); the number of replacements (the
    // game calls it on the same buffer; name is ours)
    static s32 replaceStringImpl(T* dst, s32* length, s32 dstSize, const T* src, s32 srcLength, const SafeStringBase<T>& oldStr,
                                 const SafeStringBase<T>& newStr, bool* truncated);
    DECOMP_ALWAYS_INLINE s32 overwriteAtImpl(s32 at, const SafeStringBase<T>& src, s32 length)
    {
        s32 oldLength = this->getLength();
        if (length < 0) {
            length = src.getLength();
        }
        if (at < 0) {
            at = at + oldLength + 1;
            if (at < 0) {
                at = 0;
            }
        }
        if (mBufferSize - at <= length) {
            length = mBufferSize - at - 1;
        }
        if (length <= 0) {
            return 0;
        }
        std::memcpy(getMutableStringTop() + at, src.getCString(), length * sizeof(T));
        if (at + length > oldLength) {
            getMutableStringTop()[at + length] = SafeStringBase<T>::s_NullChar;
        }
        return length;
    }
    // the empty string
    void clear() { getMutableStringTop()[0] = SafeStringBase<T>::s_NullChar; }
    // appends num times the character c (cut at the end of the buffer); the number appended
    // (name is ours)
    DECOMP_NOINLINE s32 append(T c, s32 num)
    {
        if (num <= 0) {
            return 0;
        }
        s32 length = this->getLength();
        if (mBufferSize - length <= num) {
            num = mBufferSize - length - 1;
        }
        T* top = getMutableStringTop();
        for (s32 i = 0; i < num; i++) {
            top[length + i] = c;
        }
        top[length + num] = SafeStringBase<T>::s_NullChar;
        return num;
    }
    // the terminated buffer
    T* getBuffer()
    {
        this->assureTerminationImpl_();
        return getMutableStringTop();
    }
    // cuts the string after length characters; the new length (the length of the string if length
    // lies beyond the buffer)
    s32 trim(s32 length)
    {
        if (length >= mBufferSize) {
            return this->getLength();
        }
        if (length < 0) {
            length = 0;
        }
        getMutableStringTop()[length] = SafeStringBase<T>::s_NullChar;
        return length;
    }

    // cuts num characters off the end (at most the whole string; inline, used by the game; name is ours)
    void trimEnd(s32 num)
    {
        if (num < 0) {
            return;
        }
        s32 length = this->getLength();
        if (num > length) {
            num = length;
        }
        getMutableStringTop()[length - num] = SafeStringBase<T>::s_NullChar;
    }

    // copies length characters of src (length < 0: all) to the position at (cut at the end of the
    // buffer, terminated); the number of copied characters
    s32 copyAt(s32 at, const SafeStringBase<T>& src, s32 length)
    {
        this->assureTerminationImpl_();
        T* dst = nullptr;
        s32 rest = 0;
        if (at < mBufferSize && at >= 0) {
            dst = getMutableStringTop() + at;
            rest = mBufferSize - at;
            dst[rest - 1] = SafeStringBase<T>::s_NullChar;
        }
        const T* srcTop = src.getCString();
        if (dst == srcTop) {
            return 0;
        }
        if (length < 0) {
            length = src.getLength();
        }
        if (length >= rest) {
            length = rest - 1;
        }
        std::memcpy(dst, srcTop, length * sizeof(T));
        dst[length] = SafeStringBase<T>::s_NullChar;
        return length;
    }

    s32 mBufferSize; // 0x08
};

template <>
s32 BufferedSafeStringBase<char>::format(const char* fmt, ...);
template <>
s32 BufferedSafeStringBase<char>::appendWithFormat(const char* fmt, ...);
template <>
s32 BufferedSafeStringBase<char>::formatV(const char* fmt, std::va_list args);
template <>
s32 BufferedSafeStringBase<wchar_t>::format(const wchar_t* fmt, ...);
} // namespace sead
