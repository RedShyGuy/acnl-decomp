#include "ftr/dRemakeTexLoader.h"
#include "Ac/dAcFtrExtern.h"
#include "Bank/bank_Extern.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Item/item_Api.h"
#include "Other/dOrderList.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvPlayer.h"
#include "ftr/dFtrApi.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "sead/seadStringFormatter.h"
#include "stage/stage_Api.h"

namespace ftr {
namespace {

// the format of the texture paths (the model name and the metal / the fabric index)
const char* const BODY_PATH_FORMAT = "Ftr/Remake/Texture/%s_base_%02d.bcres";
const char* const FABRIC_PATH_FORMAT = "Ftr/Remake/Texture/%s_fabric_%02d.bcres";
// the alignment of the texture files
const u32 TEXTURE_ALIGNMENT = 128;
// the height the first texture of a tops / dress fabric gets (meaning unknown)
const u32 CLOTHES_TEXTURE_HEIGHT = 32;

// (inline) the first texture of the loaded file (pixel-based; the original writes even without one)
DECOMP_ALWAYS_INLINE nw::gfx::res::ResPixelBasedTextureData* GetFirstTexture(RemakeTexLoader* loader)
{
    return const_cast<nw::gfx::res::ResPixelBasedTextureData*>(
        nw::gfx::res::DynamicCastData<nw::gfx::res::ResPixelBasedTextureData>(
            loader->m_GraphicsFile.ptr()->textures.GetData(0), nw::gfx::res::ResTexture::TYPE_PIXEL_BASED));
}

} // namespace

// 0x00745FA0 (name is ours; a copy of an inline function)
u32 RemakeParam::GetFabricValue(u32 index) const
{
    u32 value;
    switch (index) {
    case 0:
        value = fabric0.value;
        break;
    case 1:
        value = fabric1.value;
        break;
    case 2:
        value = fabric2.value;
        break;
    case 3:
        value = fabric3.value;
        break;
    case 4:
        value = fabric4.value;
        break;
    case 5:
        value = fabric5.value;
        break;
    case 6:
        value = fabric6.value;
        break;
    case 7:
        value = fabric7.value;
        break;
    default:
        return 0;
    }
    if (value >= 15) {
        return 0;
    }
    return value;
}

// 0x004E39B4 (name after the RTTI)
RemakeTexLoader::RemakeTexLoader()
{
    // empty (in the original too)
}

// 0x005378C4 slot 0x00
// 0x004E39CC (deleting dtor)
RemakeTexLoader::~RemakeTexLoader()
{
    // (only the bases are destroyed)
}

// 0x004E2D44 (name is ours)
bool RemakeTexLoader::LoadBody(const SvFgName* item, sead::Heap* heap)
{
    if (!item->Func76D664() || Func53670C(item) == NULL) {
        return false;
    }
    const char* name = Func53670C(item);
    sead::FixedSafeString<64> path;
    if (!Func769B88(item)) {
        return true;
    }
    {
        sead::StringFormatter formatter(&path);
        formatter.append(BODY_PATH_FORMAT).append(name).appendValue(Func76CF84(item)).flush();
    }
    return g3d::ResourceLoader::Load(path, heap, TEXTURE_ALIGNMENT);
}

// 0x004E2EA4 (name is ours)
bool RemakeTexLoader::LoadFabric(const SvFgName* item, sead::Heap* heap, bool flag)
{
    (void)flag;
    if (!item->Func76D664() || Func53670C(item) == NULL) {
        return false;
    }
    const char* name = Func53670C(item);
    sead::FixedSafeString<64> path;
    if (!Func76A4E0(item)) {
        return true;
    }
    bool result;
    switch (item->Func76CB50()) {
    case FABRIC_KIND_UNKNOWN_1: {
        u32 index = item->GetFabricIndex();
        const RemakeParam* param = FindRemakeParam(item);
        if (param == NULL || param->GetFabricValue(index) == 0) {
            return false;
        }
        {
            sead::StringFormatter formatter(&path);
            formatter.append(FABRIC_PATH_FORMAT).append(name).appendValue(index).flush();
        }
        result = g3d::ResourceLoader::Load(path, heap, TEXTURE_ALIGNMENT);
        break;
    }
    case FABRIC_KIND_TOPS: {
        SvFgName tops = SvFgName::MakeOfKind(item::KIND_TOPS, item->GetFabricIndex());
        result = item::ResLoader::Load(&tops, heap, 6, 0, NULL, true, 0);
        GetFirstTexture(this)->height = CLOTHES_TEXTURE_HEIGHT;
        break;
    }
    case FABRIC_KIND_DRESS: {
        SvFgName dress = SvFgName::MakeOfKind(item::KIND_ONE_PIECE_OUTFIT, item->GetFabricIndex());
        result = item::ResLoader::Load(&dress, heap, 6, 0, NULL, true, 0);
        GetFirstTexture(this)->height = CLOTHES_TEXTURE_HEIGHT;
        break;
    }
    case FABRIC_KIND_DESIGN: {
        SvFgName shirt(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_SHIRT));
        u8 isPlayer = 0;
        u32 player = 0;
        u32 slot = 0;
        item->Func76D2A4(&isPlayer, &player, &slot);
        stage::Name stage = stage::GetCurrent();
        if (stage::IsOwnHouseRoom(stage::GetCurrent()) || stage::IsOwnShowroom(stage)) {
            Func304E74(&shirt, slot);
        } else if (stage::IsKind(stage::KIND_PLAYER_HOUSE, stage) || stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, stage)) {
            Func304EA0(&shirt, 0, player, slot);
        } else if (stage == stage::NAME_RECYCLE_SHOP) {
            if (isPlayer) {
                Func304EA0(&shirt, 0, player, slot);
            } else {
                Func304EA0(&shirt, 3, 0, slot);
            }
        } else if (stage::IsKind(stage::KIND_MODEL_HOUSE, stage)) {
            SvPlayer* owner = Func6FB8CC();
            if (owner == NULL) {
                return true;
            }
            const SvMyDesign* design = Func7133B4(owner->patterns, slot);
            if (design == NULL) {
                return true;
            }
            result = item::ResLoader::Load(&shirt, heap, 6, 1, design, true, 0);
            break;
        }
        result = item::ResLoader::Load(&shirt, heap, 6, 1, NULL, true, 0);
        break;
    }
    default:
        return false;
    }
    return result;
}

// 0x004E3384 (name is ours)
bool RemakeTexLoader::LoadBodyAsync(const SvFgName* item, sead::Heap* heap)
{
    if (!item->Func76D664() || Func53670C(item) == NULL) {
        return true;
    }
    const char* name = Func53670C(item);
    sead::FixedSafeString<64> path;
    bool result = true;
    if (Func769B88(item)) {
        {
            sead::StringFormatter formatter(&path);
            formatter.append(BODY_PATH_FORMAT).append(name).appendValue(Func76CF84(item)).flush();
        }
        result = LoadAsync(path, heap, TEXTURE_ALIGNMENT);
    }
    return result;
}

// 0x004E34DC (name is ours)
bool RemakeTexLoader::LoadFabricAsync(const SvFgName* item, sead::Heap* heap, bool flag)
{
    (void)flag;
    if (!item->Func76D664() || Func53670C(item) == NULL) {
        return true;
    }
    const char* name = Func53670C(item);
    sead::FixedSafeString<64> path;
    bool result = true;
    if (!Func76A4E0(item)) {
        return result;
    }
    switch (item->Func76CB50()) {
    case FABRIC_KIND_UNKNOWN_1: {
        u32 index = item->GetFabricIndex();
        const RemakeParam* param = FindRemakeParam(item);
        if (param == NULL || param->GetFabricValue(index) == 0) {
            return true;
        }
        {
            sead::StringFormatter formatter(&path);
            formatter.append(FABRIC_PATH_FORMAT).append(name).appendValue(index).flush();
        }
        result = LoadAsync(path, heap, TEXTURE_ALIGNMENT);
        break;
    }
    case FABRIC_KIND_TOPS: {
        SvFgName tops = SvFgName::MakeOfKind(item::KIND_TOPS, item->GetFabricIndex());
        result = Func536B74(&tops, heap, 6, 0, NULL, true, 0);
        if (result) {
            GetFirstTexture(this)->height = CLOTHES_TEXTURE_HEIGHT;
        }
        break;
    }
    case FABRIC_KIND_DRESS: {
        SvFgName dress = SvFgName::MakeOfKind(item::KIND_ONE_PIECE_OUTFIT, item->GetFabricIndex());
        result = Func536B74(&dress, heap, 6, 0, NULL, true, 0);
        if (result) {
            GetFirstTexture(this)->height = CLOTHES_TEXTURE_HEIGHT;
        }
        break;
    }
    case FABRIC_KIND_DESIGN: {
        SvFgName shirt(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_SHIRT));
        u8 isPlayer = 0;
        u32 player = 0;
        u32 slot = 0;
        item->Func76D2A4(&isPlayer, &player, &slot);
        stage::Name stage = stage::GetCurrent();
        if (stage::IsOwnHouseRoom(stage) || stage::IsOwnShowroom(stage)) {
            Func304E74(&shirt, slot);
        } else if (stage::IsKind(stage::KIND_PLAYER_HOUSE, stage) || stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, stage)) {
            Func304EA0(&shirt, 0, player, slot);
        } else if (stage == stage::NAME_RECYCLE_SHOP) {
            if (isPlayer) {
                Func304EA0(&shirt, 0, player, slot);
            } else {
                Func304EA0(&shirt, 3, 0, slot);
            }
        } else if (stage::IsKind(stage::KIND_MODEL_HOUSE, stage)) {
            SvPlayer* owner = Func6FB8CC();
            if (owner != NULL) {
                const SvMyDesign* design = Func7133B4(owner->patterns, slot);
                if (design != NULL) {
                    result = Func536B74(&shirt, heap, 6, 1, design, true, 0);
                }
            }
            break;
        }
        result = Func536B74(&shirt, heap, 6, 1, NULL, true, 0);
        break;
    }
    default:
        break;
    }
    return result;
}

} // namespace ftr
