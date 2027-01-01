#include "Other/dControl3Button.h"

// 0x00268FC4
void Control3Button::SetSeOk(SeID a, SeID b, SeID c)
{
    const SeID values[3] = {a, b, c};
    SetSeOks(values);
}

// 0x00269020
void Control3Button::SetDecide(bool a, bool b, bool c)
{
    const bool values[3] = {a, b, c};
    SetDecides(values);
}

// 0x00269074
void Control3Button::SetInput(u32 a, u32 b, u32 c)
{
    const u32 values[3] = {a, b, c};
    SetInputs(values);
}

// 0x002690C8
void Control3Button::SetText(s32 a, s32 b, s32 c, const char* label)
{
    const s32 values[3] = {a, b, c};
    SetTexts(values, label);
}

// 0x00269124
void Control3Button::SetPanes(nw::lyt::Pane* a, nw::lyt::Pane* b, nw::lyt::Pane* c)
{
    nw::lyt::Pane* const values[3] = {a, b, c};
    SetPanesOfButtons(values);
}
