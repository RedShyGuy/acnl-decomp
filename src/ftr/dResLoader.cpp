#include "ftr/dResLoader.h"
#include "Ac/dAcFtr.h"
#include "Ac/dAcFtrExtern.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "g3d/g3d_System.h"
#include "item/item_Api.h"
#include "nw/gfx/res/gfx_ResModel.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadStringFormatter.h"

namespace ftr {

// 0x004EA6DC
bool ftr::ResLoader::MakePath(sead::BufferedSafeStringBase<char>* path, const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry != NULL && entry->ftr < AcFtr::FTR_KIND_NUM && entry->ftr == AcFtr::FTR_KIND_MANNEQUIN) {
        sead::StringFormatter formatter(path);
        formatter.append("Ftr/TotalMannequin/mnqn_pedestal.bcres").flush();
        return true;
    }
    const char* name = Func53670C(item);
    if (name == NULL) {
        return false;
    }
    {
        sead::StringFormatter formatter(path);
        formatter.append("Item/Model/%s.bcres").append(name).flush();
    }
    if (item->Func76D664()) {
        switch (Func76C5F8(item)) {
        case REMAKE_KIND_METAL: {
            sead::StringFormatter formatter(path);
            formatter.append("Item/Model/%s_mtl.bcres").append(name).flush();
            break;
        }
        case REMAKE_KIND_GEM: {
            sead::StringFormatter formatter(path);
            formatter.append("Item/Model/%s_jwl.bcres").append(name).flush();
            break;
        }
        }
    }
    return true;
}

// 0x004EA88C
bool ftr::ResLoader::LoadAsync(const SvFgName* item, sead::Heap* heap, bool isPreview)
{
    if (!isPreview && !item->Func30B658()) {
        return true;
    }
    sead::FixedSafeString<64> path;
    if (!MakePath(&path, item)) {
        return true;
    }
    const bool result = g3d::ResourceLoader::LoadAsync(path, heap, CGFX_ALIGNMENT);
    if (result) {
        SetupColor(item);
    }
    return result;
}

// 0x004EA950
void ftr::ResLoader::SetupColor(const SvFgName* item)
{
    if (item->GetKind() != item::KIND_BALLOON) {
        return;
    }
    nw::gfx::res::ResModel model(static_cast<nw::gfx::res::ResModelData*>(m_GraphicsFile.GetModels(0)));
    if (!model.IsValid()) {
        return;
    }
    nw::gfx::res::ResMaterial material = model.FindMaterial("m_main0");
    if (!material.IsValid()) {
        return;
    }
    g3d::SetConstantColor(material.ptr(), *Func536CFC(item), 0);
}

// 0x004EAA48
bool ftr::ResLoader::Load(const SvFgName* item, sead::Heap* heap, bool isPreview)
{
    if (!isPreview && !item->Func30B658()) {
        return true;
    }
    sead::FixedSafeString<64> path;
    if (!MakePath(&path, item)) {
        return true;
    }
    const bool result = g3d::ResourceLoader::Load(path, heap, CGFX_ALIGNMENT);
    if (result) {
        SetupColor(item);
    }
    return result;
}

// 0x004EAB00
ftr::ResLoader::ResLoader()
{
    // (only the bases are constructed)
}

// 0x00318010 slot 0x00
// 0x004EAB18 (deleting dtor)
ftr::ResLoader::~ResLoader()
{
    // (only the bases are destroyed)
}

} // namespace ftr
