#include "Other/dBingoMassNormal.h"

#include "ssys/ma/lyt/dArcResAccReader.h"

namespace {
// the command cache size of the layout
const u32 CMD_CACHE_SIZE = 0x1000;
} // namespace

// 0x00283B38 (name is ours)
void BingoMassNormal::Setup(ssys::ma::lyt::ArcResAccReader* reader)
{
    m_Layout.m_pArcReader = reader;
    m_Layout.m_Layer = LAYER;
    m_Layout.Build("event_bng_flsh.bclyt", NULL, CMD_CACHE_SIZE);
    m_LoopAnim.Initialize("event_bng_flsh_roop.bclan", reader);
    m_TouchOkAnim.Initialize("event_bng_flsh_touch_ok.bclan", reader);
    m_SelectOkAnim.Initialize("event_bng_flsh_select_ok.bclan", reader);
    m_Text.SetTextBoxes(m_Layout.FindTextBox("T_nmbr_00"), NULL);
    SetupButton(reader);
}

// 0x00283C4C (name after the RTTI)
BingoMassNormal::BingoMassNormal()
{
    // (only the base is constructed)
}

// 0x00283D24 (name after the RTTI)
// 0x00283CB8 (deleting dtor)
BingoMassNormal::~BingoMassNormal()
{
    // (only the members are destroyed)
}
