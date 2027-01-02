#include "Other/dSantaBagIcon.h"

#include "nw/lyt/lyt_Material.h"
#include "nw/lyt/lyt_Pane.h"
#include "nw/lyt/lyt_Picture.h"
#include "Other/dPaneVisible.h"
#include "sead/seadFixedSafeString.h"
#include "Sound/dSoundLabel.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "Sv/dSvFgName.h"

namespace {
// the cursor timer of the button
const s32 ICON_CURSOR_TIMER = 7;
// the offset of the hand cursor from the button
const f32 CURSOR_OFFSET_Y = -60.0f;
} // namespace

// 0x0020734C (name is ours)
void SantaBagIcon::SetItem(ssys::ma::lyt::ArcResAccReader* reader, const SvFgName* item)
{
    // (the arguments of a removed debug output)
    item->GetIconId();
    item->GetKind();
    const char* icon = item->GetIconName();
    nw::lyt::Material* material = m_Layout.FindPicture("P_itemIcon")->GetMaterial(0);
    sead::FixedSafeString<32> name;
    name.format("%s.bclim", icon);
    const nw::lyt::TextureInfo info =
        reader->GetResourceAccessorVRAM()->nw::lyt::ArcResourceAccessor::GetTexture(name.getCString());
    if (info.physicalAddress != 0) {
        material->GetTexMapAry()[0].Set(info);
        material->SetCacheDirty();
    } else {
        const nw::lyt::TextureInfo noIcon =
            reader->GetResourceAccessorVRAM()->nw::lyt::ArcResourceAccessor::GetTexture("icn_000.bclim");
        material->GetTexMapAry()[0].Set(noIcon);
        material->SetCacheDirty();
    }
    SetFlagVisible(m_pRootPane, true);
    m_Layout.Animate();
}

// 0x00207538 (name is ours)
void SantaBagIcon::SetupButton(ssys::ma::lyt::ResAccInterface* resAcc)
{
    ButtonActionControl::Description desc = {
        NULL,
        NULL,
        NULL,
        "item_icon_touch.bclan",
        "item_icon_select.bclan",
        "item_icon_touch_ok.bclan",
        "item_icon_select_ok.bclan",
        ICON_CURSOR_TIMER,
        NULL,
    };
    desc.resAcc = resAcc;
    desc.layout = &m_Layout;
    m_Control.Initialize(desc, NULL);
    m_Control.SetFlags(ButtonActionControl::ENABLE_BUTTON_SHORTCUT, true);
    ButtonActionNode::Info info = {NULL, NULL, nn::math::VEC2(0.0f, CURSOR_OFFSET_Y), 0, 0, NULL};
    info.pane = m_Layout.FindPane("B_itm_00");
    info.group = m_pGroup;
    info.index = 0;
    info.cursorCallback = NULL;
    m_Node.Initialize(info);
    m_Control.AddNode(&m_Node, true);
    m_Control.SetCursor(false);
    m_Node.m_Se = SE_SYS_ITEM_ICON_ACTIVE;
    m_Node.m_SoundEnabled = true;
    m_Node.m_SoundMode = true;
    m_Node.m_SeOk = SE_SYS_ITEM_ICON_MARKING_ON;
    m_Node.m_OkSoundEnabled = true;
    m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;
}

// 0x00207648 (name after the RTTI)
SantaBagIcon::SantaBagIcon() : m_pRootPane(NULL), m_pGroup(NULL), m_IsEmpty(false)
{
}

// 0x002076C8 slot 0x00
// 0x00207690 (deleting dtor)
SantaBagIcon::~SantaBagIcon()
{
    // (only the members are destroyed)
}
