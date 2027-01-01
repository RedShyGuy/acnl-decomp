#include "Other/dControl2Button.h"

// 0x00268D28
void Control2Button::SetSeOk(SeID a, SeID b)
{
    const SeID values[2] = {a, b};
    SetSeOks(values);
}

// 0x00268D84
void Control2Button::SetDecide(bool a, bool b)
{
    const bool values[2] = {a, b};
    SetDecides(values);
}

// 0x00268DD4
void Control2Button::SetSe(SeID a, SeID b)
{
    const SeID values[2] = {a, b};
    SetSes(values);
}

// 0x00268E34
void Control2Button::SetInput(u32 a, u32 b)
{
    const u32 values[2] = {a, b};
    SetInputs(values);
}

// 0x00268E88
void Control2Button::SetText(s32 a, s32 b, const char* label)
{
    const s32 values[2] = {a, b};
    SetTexts(values, label);
}

// 0x00268EE4
void Control2Button::SetPanes(nw::lyt::Pane* a, nw::lyt::Pane* b)
{
    nw::lyt::Pane* const values[2] = {a, b};
    SetPanesOfButtons(values);
}
