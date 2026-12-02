#pragma once

#include "decomp.h"
#include "Other/dCensusBG.h"
#include "Other/dCensusContentList.h"
#include "Other/dSoPaCaWindowBase.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

// The census window of BsMenuPassport (Layout/passWin/m_pcensus.arc): the background (CensusBG) and the list of the census
// values (CensusContentList). The census menu is unused in the game (see docs/census.md). Class name from the RTTI, the
// state names from the table, all other names are ours.
// RTTI 12CensusWindow @ 0x008CB5C4
// vtable 0x008EE310 (vptr 0x008EE318), offset_to_top 0, 11 entries
// vtable 0x008EE344 (vptr 0x008EE34C), offset_to_top -36, 10 entries
class CensusWindow : public ::state::Mode<CensusWindow>, public ::SoPaCaWindowBase
{
public:
    CensusWindow(); // 0x001FF560 (name after the RTTI)
    // 0x001FF68C (deleting dtor)
    ~CensusWindow() override; // 0x001FF6E0 slot 0x00

    void StartIn() override; // 0x001FF218 slot 0x0C
    // 0x00776B10 (thunk)
    bool IsInDone() const override; // 0x00712E74 slot 0x10
    void StartOut() override; // 0x001FF230 slot 0x14
    // 0x00776B68 (thunk)
    bool IsOutDone() const override; // 0x00712EC8 slot 0x18
    // 0x001FF248 (thunk)
    bool Setup() override; // 0x001FF250 slot 0x1C
    void Update() override; // 0x001FF430 slot 0x20
    void Draw() override; // 0x001CBC30 slot 0x24
    bool Finalize() override; // 0x001FF4B8 slot 0x28

    // the states (names from the table)
    void State_Idle(); // 0x001FEFBC Idle
    void Trans_Idle(); // 0x001FEFC0 Idle
    void State_In(); // 0x001FF040 In
    void Trans_In(); // 0x001FF0D4 In
    void State_Neutral(); // 0x001FEFC4 Neutral
    void Trans_Neutral(); // 0x001FF030 Neutral
    void State_Out(); // 0x001FF12C Out
    void Trans_Out(); // 0x001FF1C0 Out

    static const Info s_StateInfos[4]; // 0x0087ADE4

    ssys::ma::lyt::ArcResAccReader m_Reader;   // 0x002C m_pcensus.arc
    CensusBG m_BG;                             // 0x0274 pcensus_00
    CensusContentList m_List;                  // 0x0480 pcensus_cntnt_00
};
ASSERT_OFFSET(CensusWindow, m_Reader, 0x2C);
ASSERT_OFFSET(CensusWindow, m_BG, 0x274);
ASSERT_OFFSET(CensusWindow, m_List, 0x480);
ASSERT_SIZE(CensusWindow, 0x1B2C);
