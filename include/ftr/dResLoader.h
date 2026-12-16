#pragma once

#include "decomp.h"
#include "g3d/dResourceLoader.h"

class SvFgName;
namespace sead {
template <typename T>
class BufferedSafeStringBase;
} // namespace sead

namespace ftr {
// the model file of an item of the furniture (names except the class are ours)
// RTTI N3ftr9ResLoaderE @ 0x008D0C70
// vtable 0x00903934 (vptr 0x0090393C), offset_to_top 0, 2 entries
class ResLoader : public ::g3d::ResourceLoader
{
public:
    ResLoader(); // 0x004EAB00
    virtual ~ResLoader(); // 0x00318010 slot 0x00
    // 0x004EAB18 (deleting dtor)

    // the path of the model file of the item: "Item/Model/<name>.bcres" (a remake of metal "<name>_mtl", of gems
    // "<name>_jwl"), the pedestal of the mannequins (false: the item has no model)
    static bool MakePath(sead::BufferedSafeStringBase<char>* path, const SvFgName* item); // 0x004EA6DC
    // the model of the item loaded at once / asynchronously (true without a model; without isPreview only the items
    // for which Func30B658 is true, meaning unknown); then SetupColor
    bool Load(const SvFgName* item, sead::Heap* heap, bool isPreview); // 0x004EAA48
    bool LoadAsync(const SvFgName* item, sead::Heap* heap, bool isPreview); // 0x004EA88C
    // the balloons: the color of the item into the constant color 0 of the material "m_main0"
    void SetupColor(const SvFgName* item); // 0x004EA950
};
} // namespace ftr
