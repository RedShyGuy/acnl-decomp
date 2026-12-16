#pragma once

#include "decomp.h"
#include "Item/dResLoader.h"

namespace ftr {
// the kind of the fabric of an item (SvFgName::Func76CB50 by the low ten bits; names are ours after the items of the
// textures in RemakeTexLoader::LoadFabric)
enum FabricKind
{
    FABRIC_KIND_NONE = 0,
    FABRIC_KIND_UNKNOWN_1 = 1, // 1..7: a texture "Ftr/Remake/Texture/<model>_fabric_<index>.bcres" (RemakeParam::GetFabricValue)
    FABRIC_KIND_TOPS = 2,      // 8..700: the texture of the tops (item::KIND_TOPS) of the index
    FABRIC_KIND_DRESS = 4,     // 701..975: the texture of the one-piece outfit (item::KIND_ONE_PIECE_OUTFIT) of the index
    FABRIC_KIND_DESIGN = 8,    // 976..1023: a design (SvFgName::Func76D2A4), shown as NAME_CUSTOM_SHIRT
};

// the textures of a remade item (body and fabric; the class name after the RTTI, the rest is ours). No members of its
// own: the textures are the resources of item::ResLoader.
// RTTI N3ftr15RemakeTexLoaderE @ 0x008D0C64
// vtable 0x00903924 (vptr 0x0090392C), offset_to_top 0, 2 entries
class RemakeTexLoader : public ::item::ResLoader
{
public:
    RemakeTexLoader(); // 0x004E39B4 (name after the RTTI)
    virtual ~RemakeTexLoader(); // 0x005378C4 slot 0x00
    // 0x004E39CC (deleting dtor)

    // (names are ours) the texture of the body "Ftr/Remake/Texture/<model>_base_<metal>.bcres" / of the fabric of a
    // remade item, at once or in pieces (ResourceLoader::Load / LoadAsync). The loaders give false when the item has
    // nothing to load (no remake parameters or no model; the async ones give true then); true when it has no
    // remake / no fabric. flag: AcFtr passes whether the item stands at x >= 10 in NAME_RECYCLE_SHOP (not read).
    bool LoadBody(const SvFgName* item, sead::Heap* heap); // 0x004E2D44
    bool LoadFabric(const SvFgName* item, sead::Heap* heap, bool flag); // 0x004E2EA4
    bool LoadBodyAsync(const SvFgName* item, sead::Heap* heap); // 0x004E3384
    bool LoadFabricAsync(const SvFgName* item, sead::Heap* heap, bool flag); // 0x004E34DC
};
} // namespace ftr
