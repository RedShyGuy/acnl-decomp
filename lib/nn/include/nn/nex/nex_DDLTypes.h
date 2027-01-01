#pragma once

#include "decomp.h"
#include "nn/nex/_Type_stationurl/_Type_stationurl_Api.h"
#include "nn/nex/_Type_string/_Type_string_Api.h"
#include "nn/nex/nex_Message.h"
#include "nn/nex/nex_qList.h"
#include "nn/nex/nex_qMap.h"
#include "nn/nex/nex_qVector.h"
#include <algorithm>

namespace nn {
namespace nex {
// The header of the DDL structures (all inline): the version (written as at most the one the client
// knows, 0) and the size of the members, so that a reader skips the members it does not know. It is
// left out when the message has m_IsWithoutStructureHeader. The class and function names are ours.
class DDLStructure
{
public:
    // (inline) std::min of the versions with the highest one first (the address order of the original)
    static const u8& LowerVersion(const u8& highest, const u8& current)
    {
        const u8* pVersion = &current;
        if (current > highest) {
            pVersion = &highest;
        }
        return *pVersion;
    }
    // the version: at most the highest revision of the structure. Every Add writes it, then a size of 0 that it patches
    // behind the members. The members of a revision are only written with the header and when the version is at least
    // the revision (seen in _DDL_MatchmakeSession::Add). The constructors set the version to the highest revision (seen
    // in RVConnectionData, DataStoreSearchParam and MatchmakeSession).
    static void AddVersion(Message* pMessage, const u8& version, u8 maxVersion)
    {
        u8 current;
        u8 highest = maxVersion;
        current = version;
        pMessage->AppendRaw(&LowerVersion(highest, current), sizeof(u8));
    }
    // (inline) the same, but with the select starting from the highest revision (some instances of the original were
    // built this way: "movls" picks the current version)
    static const u8& LowerVersionFromHighest(const u8& highest, const u8& current)
    {
        const u8* pVersion = &highest;
        if (current <= highest) {
            pVersion = &current;
        }
        return *pVersion;
    }
    static void AddVersionFromHighest(Message* pMessage, const u8& version, u8 maxVersion)
    {
        u8 current;
        u8 highest = maxVersion;
        current = version;
        pMessage->AppendRaw(&LowerVersionFromHighest(highest, current), sizeof(u8));
    }
    // (inline) AddVersion in two steps, the version passed on by value and the highest revision by reference. The Add of
    // most structures with only fixed-size members gets its registers this way.
    static void AddCopiedVersion(Message* pMessage, u8 version, const u8& highest)
    {
        u8 current = version;
        pMessage->AppendRaw(&LowerVersion(highest, current), sizeof(u8));
    }
    static void AddVersionInTwoSteps(Message* pMessage, const u8& version, u8 maxVersion)
    {
        u8 highest = maxVersion;
        AddCopiedVersion(pMessage, version, highest);
    }
    // (inline) the same with the select starting from the highest revision
    static void AddCopiedVersionFromHighest(Message* pMessage, u8 version, const u8& highest)
    {
        u8 current = version;
        pMessage->AppendRaw(&LowerVersionFromHighest(highest, current), sizeof(u8));
    }
    static void AddVersionFromHighestInTwoSteps(Message* pMessage, const u8& version, u8 maxVersion)
    {
        u8 highest = maxVersion;
        AddCopiedVersionFromHighest(pMessage, version, highest);
    }
    // the version and the size (false on an error; the byte read out of line or inline)
    // the reader continues after the members of the size (the unknown ones are skipped)
    static void EndExtract(Message* pMessage, u32 start, u32 size)
    {
        u32 end = start + size;
        if (pMessage->m_Position <= end && pMessage->m_pBuffer->m_ContentSize >= end) {
            pMessage->m_Position = end;
            return;
        }
        pMessage->m_IsError = true;
    }
};

// The DDL types of the elements of containers (the class names are from the binary).
class _Type_byte
{
public:
    typedef u8 Type;
    static void Add(Message* pMessage, const u8& value) { pMessage->AppendRaw(&value, sizeof(value)); }
    static void Extract(Message* pMessage, u8* pValue) { pMessage->ExtractPrimitive(pValue); }
};
class _Type_uint16
{
public:
    typedef u16 Type;
    static void Add(Message* pMessage, const u16& value) { pMessage->AppendRaw(reinterpret_cast<const u8*>(&value), sizeof(value)); }
    static void Extract(Message* pMessage, u16* pValue) { pMessage->ExtractPrimitive(pValue); }
};
class _Type_uint64
{
public:
    typedef u64 Type;
    static void Add(Message* pMessage, const u64& value) { pMessage->AppendRaw(reinterpret_cast<const u8*>(&value), sizeof(value)); }
    static void Extract(Message* pMessage, u64* pValue) { pMessage->ExtractPrimitive(pValue); }
};
class _Type_uint32
{
public:
    typedef u32 Type;
    static void Add(Message* pMessage, const u32& value) { pMessage->AppendRaw(reinterpret_cast<const u8*>(&value), sizeof(value)); }
    static void Extract(Message* pMessage, u32* pValue) { pMessage->ExtractPrimitive(pValue); }
};

// A vector: the number of elements and the elements (a failed element empties it).
template <typename E>
class _Type_qvector
{
public:
    typedef qVector<typename E::Type> Type;

    // (inline in most users; the instances out of line in the original specialize them with the
    // bodies of AddInline / ExtractInline)
    static inline void Add(Message* pMessage, const Type& vector) { AddInline(pMessage, vector); }
    static inline void Extract(Message* pMessage, Type* pVector) { ExtractInline(pMessage, pVector); }
    static inline void AddInline(Message* pMessage, const Type& vector)
    {
        u32 count = vector.size();
        pMessage->AppendRaw(reinterpret_cast<const u8*>(&count), sizeof(count));
        // (the end first, as in the original)
        for (const typename E::Type *pEnd = vector.end(), *p = vector.begin(); p != pEnd; p++) {
            E::Add(pMessage, *p);
        }
    }
    // (inline) AddInline with the loop reading the vector through a reference of its own, as the code of
    // _DDL_DataStoreChangeMetaParamV1::Add does
    static inline void AddThroughReference(Message* pMessage, const Type& vector)
    {
        const Type& elements = vector;
        u32 count = vector.size();
        pMessage->AppendRaw(reinterpret_cast<const u8*>(&count), sizeof(count));
        for (const typename E::Type *pEnd = elements.end(), *p = elements.begin(); p != pEnd; p++) {
            E::Add(pMessage, *p);
        }
    }
    static inline void ExtractInline(Message* pMessage, Type* pVector)
    {
        pVector->clear();
        u32 count;
        if (!pMessage->ExtractPrimitive(&count)) {
            return;
        }
        pVector->reserve(count);
        for (u32 i = 0; i < count && !pMessage->m_IsError; i++) {
            typename E::Type value;
            E::Extract(pMessage, &value);
            if (pMessage->m_IsError) {
                pVector->clear();
                return;
            }
            pVector->push_back(value);
        }
    }
};

// A list: the number of elements and the elements (_Type_std_list is the same for qList).
template <typename E>
class _Type_qlist
{
public:
    typedef qList<typename E::Type> Type;

    // (out of line in some instances: they are specialized with the body of AddInline)
    static void Add(Message* pMessage, const Type& list) { AddInline(pMessage, list); }
    static void AddInline(Message* pMessage, const Type& list)
    {
        u32 count = list.size();
        pMessage->AppendRaw(reinterpret_cast<const u8*>(&count), sizeof(count));
        for (typename Type::const_iterator it = list.begin(); it != list.end(); ++it) {
            E::Add(pMessage, *it);
        }
    }
    // a failed element empties the list
    static void Extract(Message* pMessage, Type* pList)
    {
        pList->clear();
        u32 count;
        if (!pMessage->ExtractPrimitive(&count)) {
            return;
        }
        for (u32 i = 0; i < count && !pMessage->m_IsError; i++) {
            typename E::Type value;
            E::Extract(pMessage, &value);
            if (pMessage->m_IsError) {
                pList->clear();
                return;
            }
            pList->push_back(value);
        }
    }
};
template <typename E>
class _Type_std_list
{
public:
    typedef qList<typename E::Type> Type;

    // (out of line in some instances: they are specialized with the body of AddInline)
    static void Add(Message* pMessage, const Type& list) { AddInline(pMessage, list); }
    static void AddInline(Message* pMessage, const Type& list)
    {
        u32 count = list.size();
        pMessage->AppendRaw(reinterpret_cast<const u8*>(&count), sizeof(count));
        for (typename Type::const_iterator it = list.begin(); it != list.end(); ++it) {
            E::Add(pMessage, *it);
        }
    }
    static void Extract(Message* pMessage, Type* pList)
    {
        pList->clear();
        u32 count = 0;
        pMessage->ExtractPrimitive(&count);
        for (u32 i = 0; i < count; i++) {
            typename E::Type value;
            E::Extract(pMessage, &value);
            pList->push_back(value);
        }
    }
};

// A map: the number of pairs, then key and value of each (inline; the pairs are put in with
// operator[]).
template <typename K, typename V>
class _Type_map
{
public:
    typedef qMap<typename K::Type, typename V::Type> Type;

    static inline void Add(Message* pMessage, const Type& map)
    {
        u32 count = map.size();
        pMessage->AppendRaw(reinterpret_cast<const u8*>(&count), sizeof(count));
        for (typename Type::iterator it = map.begin(); it != map.end(); ++it) {
            K::Add(pMessage, it->first);
            V::Add(pMessage, it->second);
        }
    }
    static inline void Extract(Message* pMessage, Type* pMap)
    {
        pMap->clear();
        u32 count = 0;
        pMessage->ExtractPrimitive(&count);
        for (u32 i = 0; i < count; i++) {
            typename K::Type key;
            typename V::Type value;
            K::Extract(pMessage, &key);
            V::Extract(pMessage, &value);
            (*pMap)[key] = value;
        }
    }
};

// (out of line)
template <>
void _Type_qvector<_Type_byte>::Extract(Message* pMessage, Type* pVector);
template <>
void _Type_qvector<_Type_uint32>::Extract(Message* pMessage, Type* pVector);
template <>
void _Type_qvector<_Type_string>::Extract(Message* pMessage, Type* pVector);

// A DDL structure as a member or element: the Add/Extract of the structure (inline; the instances
// out of line in the original are specialized).
template <typename T>
class DDLClassMetaType
{
public:
    typedef T Type;
    static void Add(Message* pMessage, const T& value) { T::Add(pMessage, value); }
    static void Extract(Message* pMessage, T* pValue) { T::Extract(pMessage, pValue); }
};
// (out of line in the original; nex_DDLTypes.cpp)
template <>
void _Type_std_list<_Type_stationurl>::Add(Message* pMessage, const Type& list);
template <>
void _Type_qlist<_Type_uint32>::Add(Message* pMessage, const Type& list);
} // namespace nex
} // namespace nn
