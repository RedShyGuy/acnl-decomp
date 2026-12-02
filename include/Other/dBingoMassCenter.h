#pragma once

#include "decomp.h"
#include "Other/dBingoMassBase.h"
#include "ssys/ma/lyt/dArcResAccReader.h"

// The field in the center of the bingo card (event_bng_flshC, without a number; class name from the RTTI, all other
// names are ours).
// RTTI 15BingoMassCenter @ 0x008CBEB4
// vtable 0x008F11DC (vptr 0x008F11E4), offset_to_top 0, 6 entries
class BingoMassCenter : public ::BingoMassBase
{
public:
    // the command cache size of the layout
    static const u32 CMD_CACHE_SIZE = 0x1500;

    // (inline in the constructor of BsMenuBingoCard)
    BingoMassCenter() {}
    ~BingoMassCenter() override; // 0x00283AD0 slot 0x00
    // 0x00283A64 slot 0x04 (deleting dtor)
    // (inline: BsMenuBingoCard::Initialize has it embedded)
    void Setup(ssys::ma::lyt::ArcResAccReader* reader) override // 0x002839C4 slot 0x08
    {
        m_Layout.m_pArcReader = reader;
        m_Layout.m_Layer = LAYER;
        m_Layout.Build("event_bng_flshC.bclyt", NULL, CMD_CACHE_SIZE);
        m_LoopAnim.Initialize("event_bng_flshC_roop.bclan", reader);
        m_TouchOkAnim.Initialize("event_bng_flshC_touch_ok.bclan", reader);
        m_SelectOkAnim.Initialize("event_bng_flshC_select_ok.bclan", reader);
        SetupButton(reader);
    }
    void SetNumber(u32 number) override; // 0x00283A48 slot 0x0C
    void SetupButton(ssys::ma::lyt::ArcResAccReader* reader) override; // 0x00283880 slot 0x10
    void Punch() override; // 0x0028375C slot 0x14
};
