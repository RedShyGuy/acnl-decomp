#pragma once

#include "decomp.h"
#include "item/dResLoader.h"

namespace ftr {
// RTTI N3ftr15RemakeTexLoaderE @ 0x008D0C64
// vtable 0x00903924 (vptr 0x0090392C), offset_to_top 0, 2 entries
class RemakeTexLoader : public ::item::ResLoader
{
public:
    RemakeTexLoader(); // ctor candidate(s) 0x004E39B4 (unverified)
    virtual ~RemakeTexLoader(); // 0x005378C4 slot 0x00
    // 0x004E39CC (deleting dtor)

    // (not decompiled yet; names are ours) the texture of the body / of the fabric of a remade item, at once or in
    // pieces (flag: AcFtr passes whether the item stands at x >= 10 in NAME_RECYCLE_SHOP; meaning unknown)
    bool LoadBody(const SvFgName* item, sead::Heap* heap); // 0x004E3384
    bool LoadFabric(const SvFgName* item, sead::Heap* heap, bool flag); // 0x004E34DC
    bool LoadBodyAsync(const SvFgName* item, sead::Heap* heap); // 0x004E2D44
    bool LoadFabricAsync(const SvFgName* item, sead::Heap* heap, bool flag); // 0x004E2EA4
};
} // namespace ftr
