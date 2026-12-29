#pragma once

#include "decomp.h"
#include "sead/seadSafeStringBase.h"
#include "ssys/ma/dLoadSplit.h"

namespace mutil {
// RTTI N5mutil13LoaderWrapperE @ 0x008D2CF8
// vtable 0x00909174 (vptr 0x0090917C), offset_to_top 0, 4 entries
// A file of a BaseResourceMgr (the data files of the structures, see strcdata): a LoadSplit read in one piece.
class LoaderWrapper : public ::ssys::ma::LoadSplit
{
public:
    // (inline: the nodes of the managers construct it)
    LoaderWrapper() {}
    // (inline: the destructors of the manager nodes call the LoadSplit destructor directly)
    // 0x005B2460 slot 0x04 | slot vf_0x04 of ssys::st::ListNode (deleting dtor)
    virtual ~LoaderWrapper() {} // 0x005B2470 slot 0x00 | slot vf_0x00 of ssys::st::ListNode

    // the file is freed (for BaseResourceMgr; name is ours)
    void Unload() { Reset(); }
};

// a file of a BaseResourceMgr starts / goes on loading (true: it is loaded); the files are read without alignment
// (overload of StartResourceLoad in dBaseResourceMgr.h)
inline bool StartResourceLoad(LoaderWrapper& resource, const char* name, sead::Heap* heap, u32)
{
    return resource.Read(sead::SafeStringBase<char>(name), heap, 0);
}
} // namespace mutil
