#include "Change/dChangeStockMyDesign.h"

#include "nw/gfx/res/gfx_ResTexture.h"
#include "Other/dFormatBuffer.h"
#include "Other/dHeapInit.h"
#include "sead/seadExpHeap.h"
#include "sead/seadSafeStringBase.h"
#include "Sv/dSvHolder.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvSave.h"

namespace {
// the heap and the textures of the icons (32x32, RGBA4)
const u32 ICON_HEAP_SIZE = 0x3000;
const s32 ICON_TEXTURE_SIZE = 32;
} // namespace

// 0x00267D40 slot 0x0C
void ChangeStockMyDesign::Finalize()
{
    for (u32 i = 0; i < ICON_NUM; i++) {
        m_Icons[i].m_Texture.DestroyDynamic();
    }
    m_Allocator.DestroyHeap();
    // (falls into ChangeListBase::Finalize)
    ChangeListBase::Finalize();
}

// 0x002F81BC (name is ours)
void ChangeStockMyDesign::ClearDesign(s32 index)
{
    const s32 slot = GetSlot(index);
    SvGetMyDesign()->ClearDesign(m_Holder, m_Pages[m_Holder] - 1, slot);
}

// 0x002F8270 (name is ours)
void ChangeStockMyDesign::UpdateIcon(s32 index)
{
    MyDesignDragIconNode* icon = &m_Icons[GetSlot(index)];
    if (SvGetMyDesignAlways()->IsEmpty(m_Holder, m_Pages[m_Holder] - 1, GetSlot(index)) == true) {
        icon->SetVisible(false);
        icon->m_IsActive = false;
        return;
    }
    icon->SetVisible(true);
    icon->m_IsActive = true;
    SvMyDesign* design = SvGetMyDesignAlways()->GetDesign(m_Holder, m_Pages[m_Holder] - 1, GetSlot(index));
    design->DrawToTextureByPairs(icon->m_Texture.ptr(), true);
    icon->SetWearableMarkVisible(design->IsWearable());
    icon->UpdatePicture();
}

// 0x002F866C (name is ours)
bool ChangeStockMyDesign::Setup(s32 firstIndex, ssys::ma::lyt::ArcResAccReader* reader)
{
    if (m_IsSetUp) {
        return true;
    }
    m_FirstIndex = firstIndex;
    m_FirstIconIndex = firstIndex + NODE_NUM;
    if (!ChangeListBase::Initialize()) {
        return false;
    }
    DragIconGroup::SetupArg arg = {
        &m_Reader,
        &m_SubLayout,
        m_SubLayout.FindPane("N_dsgn_crsl"),
        NULL,
        "cng_dsgn_on_itm_hole.bclan",
        reader,
        "m_design_icon_touch.bclan",
        "m_design_icon_select.bclan",
        "m_design_icon_touch_ok.bclan",
        "m_design_icon_select_ok.bclan",
        "m_design_icon_catch.bclan",
    };
    m_IconGroup.Setup(arg);
    m_IconGroup.m_IsTapEnabled = false;
    const sead::SafeStringBase<char> name("MenuChangeStockMyDesign");
    m_Allocator.CreateExpHeap(ICON_HEAP_SIZE, HeapInit::s_pStageHeap, name, sead::Heap::HEAP_DIRECTION_FORWARD, false);
    nw::gfx::res::ResImageTexture::DynamicDescription description;
    description.height = ICON_TEXTURE_SIZE;
    description.width = ICON_TEXTURE_SIZE;
    description.mipmapLevels = 1;
    description.locationFlag = nw::gfx::res::ResTexture::LOCATION_VRAM_A;
    description.pLocationAddress = NULL;
    description.format = nw::gfx::res::ResTexture::FORMAT_RGBA4;
    description.isCleared = false;
    description.isAllocated = true;
    for (u32 i = 0; i < ICON_NUM; i++) {
        MyDesignDragIconNode* icon = &m_Icons[i];
        icon->Setup(m_FirstIconIndex + i, reader);
        icon->m_Texture = nw::gfx::res::ResImageTexture::CreateDynamic(description, &m_Allocator);
        icon->MyDesignDragIconNode::SetSounds(true);
        g_FormatBuffer.format("%s_%02d", "B_dsgn", i);
        m_IconGroup.AddNode(static_cast<DragIconNode*>(icon), m_SubLayout.FindPane(g_FormatBuffer.getCString()));
    }
    UpdateList();
    m_IsSetUp = true;
    return true;
}

// 0x002F89F4 (name is ours)
nw::lyt::Pane* ChangeStockMyDesign::GetParentPane(s32 index)
{
    return m_Icons[GetSlot(index)].GetParentPane();
}

// 0x002F8B44 slot 0x20
void ChangeStockMyDesign::UpdateList()
{
    for (u32 i = 0; i < ICON_NUM; i++) {
        const s32 index = m_FirstIconIndex + i;
        MyDesignDragIconNode* icon = &m_Icons[GetSlot(index)];
        if (SvGetMyDesignAlways()->IsEmpty(m_Holder, m_Pages[m_Holder] - 1, GetSlot(index)) == true) {
            icon->SetVisible(false);
            icon->m_IsActive = false;
        } else {
            icon->SetVisible(true);
            icon->m_IsActive = true;
            SvMyDesign* design = SvGetMyDesignAlways()->GetDesign(m_Holder, m_Pages[m_Holder] - 1, GetSlot(index));
            design->DrawToTextureByPairs(icon->m_Texture.ptr(), true);
            icon->SetWearableMarkVisible(design->IsWearable());
            icon->UpdatePicture();
        }
    }
}

// 0x002F91BC (name is ours)
void ChangeStockMyDesign::SetDesign(s32 index, const SvMyDesign* design)
{
    const s32 slot = GetSlot(index);
    SvGetMyDesign()->SetDesign(m_Holder, m_Pages[m_Holder] - 1, slot, design);
}

// 0x002F93C0 (name after the RTTI)
ChangeStockMyDesign::ChangeStockMyDesign() : m_FirstIconIndex(0), m_IsSetUp(false)
{
    m_pLayoutName = "cng_base";
    m_pSubLayoutName = "cng_dsgn";
    m_ppGroupNames = s_HolderGroups3;
    m_pPaneName = "N_desgn_pos_00";
}

// 0x002F94E0 slot 0x00
// 0x002F94B8 (deleting dtor)
// 0x007787D4 (thunk 6280)
// 0x00776250 (thunk 2624)
// 0x0077623C (deleting thunk 2624)
// 0x007787BC (deleting thunk 6280)
ChangeStockMyDesign::~ChangeStockMyDesign()
{
    // (only the members are destroyed)
}

// 0x00724510 (name is ours)
bool ChangeStockMyDesign::HasDesign(s32 index)
{
    const s32 slot = GetSlot(index);
    return SvGetMyDesignAlways()->IsEmpty(m_Holder, m_Pages[m_Holder] - 1, slot) ^ 1;
}

// 0x0072457C (name is ours)
SvMyDesign* ChangeStockMyDesign::GetDesign(s32 index)
{
    const s32 slot = GetSlot(index);
    return SvGetMyDesignAlways()->GetDesign(m_Holder, m_Pages[m_Holder] - 1, slot);
}

// 0x007244E4
bool ChangeStockMyDesign::IsIconIndex(s32 index) const
{
    return m_FirstIconIndex <= index && index < m_FirstIconIndex + ICON_NUM;
}
