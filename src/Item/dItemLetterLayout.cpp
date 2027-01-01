#include "Item/dItemLetterLayout.h"
#include "ssys/ma/dVec3.h"

#include "nw/lyt/lyt_Pane.h"
#include "Other/dFormatBuffer.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"

namespace {
// the command cache size of the layout
const u32 CMD_CACHE_SIZE = 4;
} // namespace

// 0x0012654C (name is ours)
ItemLetterLayout::ItemLetterLayout()
{
    // (only the base is constructed)
}

// 0x002CE30C (name is ours)
void ItemLetterLayout::Attach(nw::lyt::Pane* pane)
{
    pane->AppendChild(GetRootPane());
}

// 0x002CE31C (name is ours)
void ItemLetterLayout::Setup(ssys::ma::lyt::ArcResAccReader* reader)
{
    m_pArcReader = reader;
    g_FormatBuffer.format("%s.bclyt", "item_scrn_ltr");
    Build(g_FormatBuffer.getCString(), NULL, CMD_CACHE_SIZE);
    ssys::ma::lyt::Animation anim;
    g_FormatBuffer.format("%s_%s.bclan", "item_scrn_ltr", "in");
    anim.Initialize(g_FormatBuffer.getCString(), reader);
    nw::lyt::Pane* all = FindPane("N_All");
    if (all != NULL) {
        all->SetTranslate(ssys::ma::Vec3(0.0f, 0.0f, 0.0f));
    }
    BindAnimation(&anim);
    anim.SetFrame(0.0f);
    ssys::ma::lyt::Layout::Animate();
    UnbindAnimation(&anim);
}

// 0x004B7444 (name is ours)
void ItemLetterLayout::Detach()
{
    nw::lyt::Pane* root = GetRootPane();
    root->m_pParent->RemoveChild(root);
}
