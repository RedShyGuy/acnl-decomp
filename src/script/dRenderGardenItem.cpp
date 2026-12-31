#include "script/dRenderGarden.h"

#include "nw/lyt/lyt_TextBox.h"
#include "script/dChip.h"
#include "script/dIWord.h"

namespace script {

// 0x005E3984 (name is ours)
void RenderGardenFit::SetTextFit(const IWord* word)
{
    nw::lyt::TextBox* textBox = m_pTextBox;
    textBox->SetFontSize(m_FontSize);
    f32 scale = Chip::CalcFitScale(textBox, word);
    textBox->SetFontSize(nw::lyt::Size(m_FontSize.width * scale, m_FontSize.height));
    SetText(word);
    CommitText();
}

// 0x005E3BF0 (name is ours)
RenderGardenItem::RenderGardenItem() : RenderGarden(21)
{
}

// 0x00283DBC (name is ours)
RenderGardenItem::~RenderGardenItem()
{
    // (only the base is destroyed)
}

// 0x006B26C4 (name is ours)
RenderGardenName::RenderGardenName() : RenderGarden(8)
{
}

// 0x006B26CC (name is ours)
RenderGardenName::~RenderGardenName()
{
    // (only the base is destroyed)
}

// 0x0068F584 (name is ours)
RenderGardenFit::RenderGardenFit() : RenderGarden(41), m_FontSize(0.0f, 0.0f)
{
}

// 0x0068F5A4 (name is ours)
RenderGardenFit::~RenderGardenFit()
{
    // (only the base is destroyed)
}
} // namespace script
