#include "Change/dChangeStockLetter.h"

#include "Other/dFormatBuffer.h"
#include "sead/seadSafeStringBase.h"
#include "Sv/dSvHolder.h"
#include "Sv/dSvSave.h"

// 0x002CC730 (name is ours)
nw::lyt::Pane* ChangeStockLetter::GetParentPane(s32 index)
{
    return m_Icons[GetSlot(index)].GetParentPane();
}

// 0x002CC77C (name is ours)
void ChangeStockLetter::UpdateIcon(s32 index)
{
    m_Icons[GetSlot(index)].Update();
}

// 0x002CC7C0 (name is ours)
bool ChangeStockLetter::Setup(s32 firstIndex, ssys::ma::lyt::ArcResAccReader* reader)
{
    m_FirstIndex = firstIndex;
    m_FirstIconIndex = firstIndex + NODE_NUM;
    if (m_IsSetUp) {
        return true;
    }
    if (!ChangeListBase::Initialize()) {
        return false;
    }
    g_FormatBuffer.format("%s_%s.bclan", "ltr_icon", "letr_icon");
    m_IconAnim.Initialize(g_FormatBuffer.getCString(), reader);
    LetterDragIconGroup::SetupArg arg = {&m_Reader, &m_SubLayout, NULL, NULL, "cng_ltr_on_itm_hole.bclan", NULL};
    arg.marker = m_SubLayout.FindPane("N_ltr_crsl");
    arg.markerGroup = m_SubLayout.FindGroup("G_page_00");
    arg.resAcc = reader;
    m_IconGroup.Setup(arg);
    for (u32 i = 0; i < ICON_NUM; i++) {
        LetterDragIconNode* icon = &m_Icons[i];
        icon->Setup(m_FirstIndex + NODE_NUM + i, &m_IconAnim, reader);
        icon->m_IsAlwaysDropTarget = true;
        g_FormatBuffer.format("%s_%02d", "B_ltr", i);
        m_IconGroup.AddNode(icon, m_SubLayout.FindPane(g_FormatBuffer.getCString()));
    }
    UpdateList();
    m_IsSetUp = true;
    return true;
}

// 0x002CC9BC (name is ours)
SvMail* ChangeStockLetter::GetLetter(s32 index)
{
    if (m_FirstIconIndex <= index && index < m_FirstIconIndex + ICON_NUM) {
        return m_Icons[index - m_FirstIconIndex].m_pMail;
    }
    return NULL;
}

// 0x002CCA08 slot 0x20
void ChangeStockLetter::UpdateList()
{
    ChangeListBase::UpdateList();
    svholder::Mail* storage = SvGetMail();
    for (u32 i = 0; i < ICON_NUM; i++) {
        LetterDragIconNode* icon = &m_Icons[i];
        icon->m_pMail = storage->GetLetter(m_Holder, m_Pages[m_Holder] - 1, i);
        icon->Update();
    }
}

// 0x002CCA88 (name after the RTTI)
ChangeStockLetter::ChangeStockLetter() : m_IsSetUp(false), m_FirstIconIndex(0)
{
    m_pLayoutName = "cng_base";
    m_pSubLayoutName = "cng_ltr";
    m_ppGroupNames = s_HolderGroups3;
    m_pPaneName = "N_desgn_pos_00";
}

// 0x002CCB90 slot 0x00
// 0x002CCB80 (deleting dtor)
// 0x007787A8 (thunk 6280)
// 0x0077622C (thunk 2624)
// 0x00776218 (deleting thunk 2624)
// 0x00778790 (deleting thunk 6280)
ChangeStockLetter::~ChangeStockLetter()
{
    // (only the members are destroyed)
}

// 0x0071FA1C
bool ChangeStockLetter::IsIconIndex(s32 index) const
{
    return m_FirstIconIndex <= index && index < m_FirstIconIndex + ICON_NUM;
}
