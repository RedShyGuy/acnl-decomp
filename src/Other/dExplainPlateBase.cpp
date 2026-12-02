#include "Other/dExplainPlateBase.h"

#include "nw/lyt/lyt_Material.h"
#include "nw/lyt/lyt_Pane.h"
#include "sead/seadFixedSafeString.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "Sv/dSvFgName.h"

// 0x002B8318 (name is ours)
void ExplainPlateBase::SetIcon(ssys::ma::lyt::ArcResAccReader* reader, const SvFgName* item, bool isFish)
{
    // (the arguments of a removed debug output)
    item->GetIconId();
    item->GetKind();
    const char* icon = item->GetIconName();
    nw::lyt::Material* material;
    if (isFish) {
        material = m_Layout.FindPane("P_Ficn_00")->GetMaterial(0);
    } else {
        material = m_Layout.FindPane("P_Iicn_00")->GetMaterial(0);
    }
    sead::FixedSafeString<32> name;
    name.format("%s.bclim", icon);
    const nw::lyt::TextureInfo info =
        reader->GetResourceAccessorVRAM()->nw::lyt::ArcResourceAccessor::GetTexture(name.getCString());
    if (info.physicalAddress != 0) {
        material->GetTexMapAry()[0].Set(info);
        material->SetCacheDirty();
    }
    m_Layout.Animate();
}

// 0x002B84B0 slot 0x10
void ExplainPlateBase::SetupName(bool)
{
    // empty (in the original too)
}

// 0x002B84B4 slot 0x0C
void ExplainPlateBase::SetupButton(ssys::ma::lyt::ArcResAccReader*, bool)
{
    // empty (in the original too)
}

// 0x002B84B8 slot 0x08
void ExplainPlateBase::Update()
{
    // empty (in the original too)
}

// 0x002B84BC
ExplainPlateBase::ExplainPlateBase() : m_pRootPane(NULL), m_Name(21), m_Index(0)
{
}

// 0x002B851C slot 0x00
// 0x002B84F4 (deleting dtor)
ExplainPlateBase::~ExplainPlateBase()
{
    // (only the members are destroyed)
}
