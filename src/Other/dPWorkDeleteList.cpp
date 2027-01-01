#include "Other/dPWorkDeleteList.h"
#include "Bs/dBsStrcCatalog.h"
#include "Bs/dBsTimeBelWindow.h"

#include "Other/dAddressBook.h"
#include "Other/dPaneVisible.h"
#include "Other/dFormatBuffer.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "nw/lyt/lyt_Pane.h"
#include "script/dScriptExtern.h"

// the map panes P_mp_NN of the acres (5 x 5, the rows from the top)
// 0x00849AA4
const s32 PWorkDeleteList::s_MapPaneIndices[MAP_SIZE][MAP_SIZE] = {
    {20, 21, 22, 23, 24}, {0, 1, 2, 3, 4}, {5, 6, 7, 8, 9}, {10, 11, 12, 13, 14}, {15, 16, 17, 18, 19},
};

// (inline, names are ours) an in/out animation of the map
inline bool IsMapAnimDone(const BsMenuMapBase& map, u32 index)
{
    return map.m_InOutAnims[index].IsDone();
}
inline void IncreaseMapAnim(BsMenuMapBase& map, u32 index)
{
    map.m_InOutAnims[index].IncreaseFrame();
}

// 0x007F4D50
template CatalogBase* CatalogBase::Create<PWorkDeleteList>();

// 0x0029EEFC slot 0x00
// 0x0029EE90 (deleting dtor)
PWorkDeleteList::~PWorkDeleteList()
{
    // (only the members and the base are destroyed)
}

// (inline) the map marks the structure of an item
inline void PWorkDeleteList::MarkStructure(s32 item)
{
    const SvStrc strc = *GetGardenPlus()->data.strcData.GetStrc(m_StrcIndices[item]);
    m_Map.AddBuildingIcon(strc.xCoord, strc.yCoord, 8, true);
}

// 0x0022344C slot 0x0C (falls into BsMenuMapBase::Finalize)
void PWorkDeleteList::Finalize()
{
    PWorkList::Finalize();
    m_MapLayout.UnbindAllAnimation();
    m_Map.Finalize();
}

// 0x00222E74 slot 0x10 (falls into BsMenuMapBase::Update)
void PWorkDeleteList::Update()
{
    SelectBase::Update();
    m_Map.Update();
}

// 0x00222B20 slot 0x14 (falls into BsMenuMapBase::Draw)
void PWorkDeleteList::Draw()
{
    CatalogBase::Draw();
    m_Map.Draw();
}

// 0x0071CA40 slot 0x2C
u32 PWorkDeleteList::vf_0x2C()
{
    if (GetSelectedId() == -1) {
        return 0;
    }
    SvStrcData* strcData = &GetGardenPlus()->data.strcData;
    return Func5CACA4(strcData->GetStrc(GetSelectedId())->GetId()) / 10;
}

// 0x0029EA84 slot 0x34
bool PWorkDeleteList::SetupItems()
{
    if (!m_MapArcReader.ReadArc("Layout/Menu/map_village.arc")) {
        return false;
    }
    switch (m_SetupStep) {
    case 0: {
        // (the original reads the name from a table at 0x00849B3C)
        BsMenuMapBase::Description description = {&m_MapArcReader, &m_MapLayout, "map_00"};
        m_Map.Setup(&description, true);
        m_Map.SetupScale("P_mp_00");
        break;
    }
    case 1:
        if (!m_Map.Load()) {
            return false;
        }
        break;
    case 2: {
        // the acres of the town on the map
        u8* townMap = &GetGardenPlus()->data.townData.townMap.oceanSide;
        for (s32 y = 0; y < MAP_SIZE; y++) {
            for (s32 x = 0; x < MAP_SIZE; x++) {
                const u16 acre = *Func75EBB4(townMap, x + 1, y);
                g_FormatBuffer.format("%s_%02d", "P_mp", s_MapPaneIndices[y][x]);
                m_Map.SetAcreTexture(g_FormatBuffer.getCString(), acre, 0);
            }
        }
        m_Map.PlaceFieldObjects(ADDRESS_BOOK_VILLAGE, true);
        break;
    }
    case 3: {
        // the projects of the town that can be demolished, sorted by project
        SvStrcData* strcData = &GetGardenPlus()->data.strcData;
        const s32 strcNum = strcData->normalPwPsAmount;
        s32 num = 0;
        s32 found = 0;
        for (s32 i = 0; found < strcNum; i++) {
            SvStrc* strc = strcData->GetStrc(i);
            if (strc->IsEmpty()) {
                continue;
            }
            if (Func6CC848(strc)) {
                m_StrcIndices[num] = i;
                m_Ids[num] = Func5CA270(strc->GetId());
                num++;
            }
            found++;
        }
        m_ItemNum = num;
        for (u32 i = 0; i < static_cast<u32>(m_ItemNum - 1); i++) {
            for (u32 j = i + 1; j < static_cast<u32>(m_ItemNum); j++) {
                if (m_Ids[i] > m_Ids[j]) {
                    const u8 id = m_Ids[i];
                    m_Ids[i] = m_Ids[j];
                    m_Ids[j] = id;
                    const s32 index = m_StrcIndices[i];
                    m_StrcIndices[i] = m_StrcIndices[j];
                    m_StrcIndices[j] = index;
                }
            }
            Func56E4B4(&m_Names[i], Func5CAE10(m_Ids[i]));
        }
        Func56E4B4(&m_Names[m_ItemNum - 1], Func5CAE10(m_Ids[m_ItemNum - 1]));
        BsTimeBelWindow::ShowMoney(1);
        return true;
    }
    default:
        break;
    }
    m_SetupStep++;
    return false;
}

// 0x0029E7D0 slot 0x3C
void PWorkDeleteList::OnScroll()
{
    SelectBase::OnScroll();
    if (GetSelectedId() != -1) {
        MarkStructure(m_Selected);
    }
}

// 0x0029E754 slot 0x40
void PWorkDeleteList::OnSelect(s32 selected, s32 prev)
{
    SelectBase::OnSelect(selected, prev);
    MarkStructure(m_Selected);
}

// 0x0029E918 slot 0x4C
void PWorkDeleteList::OnEnterIn()
{
    SetFlagVisible(m_Map.m_pMapPane, true);
    m_Map.SetInOutFrame(BsMenuMapBase::ANIM_IN, 0.0f);
    m_Map.m_pLayout->Animate();
    m_Map.UpdateIconPositions();
}

// 0x0029E864 slot 0x50
void PWorkDeleteList::UpdateIn()
{
    if (m_InAnim.IsDone() && IsMapAnimDone(m_Map, BsMenuMapBase::ANIM_IN)) {
        m_Layout.UnbindAnimation(&m_InAnim);
        m_Map.UnbindInOutAnim(BsMenuMapBase::ANIM_IN);
        m_IsAnimating = false;
        m_IsScrollBarStopped = false;
        m_Map.m_IsUpdateEnabled = true;
        Change(&CatalogBase::State_Wait);
        return;
    }
    m_InAnim.IncreaseFrame();
    IncreaseMapAnim(m_Map, BsMenuMapBase::ANIM_IN);
    m_Map.m_pLayout->Animate();
    m_Map.UpdateIconPositions();
    m_Layout.Animate();
}

// 0x0029EA28 slot 0x54
void PWorkDeleteList::OnEnterOut()
{
    BsStrcCatalog::s_pInstance->Clear();
    m_Map.SetInOutFrame(BsMenuMapBase::ANIM_OUT, 0.0f);
    m_Map.m_pLayout->Animate();
    m_Map.UpdateIconPositions();
    m_Map.m_IsUpdateEnabled = false;
}

// 0x0029E96C slot 0x58
void PWorkDeleteList::UpdateOut()
{
    if (m_OutAnim.IsDone() && IsMapAnimDone(m_Map, BsMenuMapBase::ANIM_OUT)) {
        m_Layout.UnbindAnimation(&m_OutAnim);
        m_Map.UnbindInOutAnim(BsMenuMapBase::ANIM_OUT);
        SetFlagVisible(m_Map.m_pMapPane, false);
        m_IsAnimating = false;
        Change(&CatalogBase::State_None);
        return;
    }
    m_OutAnim.IncreaseFrame();
    IncreaseMapAnim(m_Map, BsMenuMapBase::ANIM_OUT);
    m_Map.m_pLayout->Animate();
    m_Map.UpdateIconPositions();
    m_Layout.Animate();
}

// 0x0029EDFC slot 0x60
void PWorkDeleteList::UpdateWait()
{
    const s32 prev = m_Selected;
    SelectBase::UpdateWait();
    if (m_Selected != prev) {
        MarkStructure(m_Selected);
    }
}
