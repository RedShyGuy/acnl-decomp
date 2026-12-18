#include "Bs/dBsMenuMapVillage.h"

#include "Bs/dBsMenuMap.h"
#include "Bs/dBsMenuTab.h"
#include "Other/dAddressBook.h"
#include "field/field_Extern.h"
#include "nw/lyt/lyt_Pane.h"
#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "stage/stage_Api.h"
#include "Sound/dSoundLabel.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"

namespace {
// the kinds of the entries of the list (BsMenuMapList::Entry::kind)
const u8 ENTRY_HOUSE = 0;
const u8 ENTRY_BUILDING = 2;
const u8 ENTRY_MARKER = 10;
// the icon type of the marker in the list
const u8 TYPE_MARKER = 14;
// the empty rows of the list (an entry past the last one, the text of map name 10)
const u32 ENTRY_EMPTY = 27;
const u32 MAP_NAME_EMPTY = 10;
// the first villager house among the house icons
const s32 VILLAGER_HOUSE_FIRST = 4;
// the acres of the map (the first row has only the acre at the station)
const s32 ACRE_ROWS = 5;
const s32 ACRE_COLUMNS = 5;
// the ocean on the right side (SvTownMap::oceanSide)
const u8 OCEAN_RIGHT = 1;
} // namespace

// 0x0084C31C
const u32 BsMenuMapVillage::s_AcrePanes[5][5] = {
    {20, 21, 22, 23, 24}, {0, 1, 2, 3, 4}, {5, 6, 7, 8, 9}, {10, 11, 12, 13, 14}, {15, 16, 17, 18, 19},
};

// 0x0084C380
const BsMenuMapVillage::Info BsMenuMapVillage::s_StateInfos[6] = {
    {"In", &BsMenuMapVillage::Trans_In, &BsMenuMapVillage::State_In},
    {"Out", &BsMenuMapVillage::Trans_Out, &BsMenuMapVillage::State_Out},
    {"Proc", &BsMenuMapVillage::Trans_Proc, &BsMenuMapVillage::State_Proc},
    {"ListIn", &BsMenuMapVillage::Trans_ListIn, &BsMenuMapVillage::State_ListIn},
    {"ListOut", &BsMenuMapVillage::Trans_ListOut, &BsMenuMapVillage::State_ListOut},
    {"ListProc", &BsMenuMapVillage::Trans_ListProc, &BsMenuMapVillage::State_ListProc},
};

// 0x007F024C
template oml::framework::Process* oml::framework::Process::Create<BsMenuMapVillage>();

// 0x002B246C (name is ours)
void BsMenuMapVillage::UpdateRows()
{
    s32 row = 0;
    s32 i = m_List.m_Page * BsMenuMapList::ROW_NUM;
    s32 end = i + BsMenuMapList::ROW_NUM;
    if (end > m_List.m_EntryNum) {
        end = m_List.m_EntryNum;
    }
    if (i < end) {
        for (; i < end; i++, row++) {
            const BsMenuMapList::Entry& entry = m_List.m_Entries[i];
            if (entry.kind == ENTRY_HOUSE) {
                m_List.SetRow(row, i, m_Map.GetHouseOwnerText(entry.id), true);
            } else if (entry.kind == ENTRY_MARKER) {
                m_List.SetRow(row, i, m_Map.GetTitleText(), true);
            } else {
                m_List.SetRow(row, i, m_Map.GetMapNameText(m_Map.m_BuildingIcons[entry.id].m_Frame), true);
            }
        }
        if (row >= BsMenuMapList::ROW_NUM) {
            return;
        }
    }
    do {
        m_List.SetRow(row, ENTRY_EMPTY, m_Map.GetMapNameText(MAP_NAME_EMPTY), false);
        row++;
    } while (row < BsMenuMapList::ROW_NUM);
}

// 0x002B25BC (name from the table)
void BsMenuMapVillage::State_Proc()
{
    ButtonActionControl& slide = m_List.m_SlideControl;
    if (slide.IsSelectOkDone() || slide.IsSelectOkOngoing()) {
        // the list button
        ClearSelection();
        if (m_Map.m_IsUpdateEnabled == 1) {
            m_Map.m_IsUpdateEnabled = 0;
        }
        if ((BsMenuTab::s_Flags & BsMenuTab::DO_NOT_UPDATE_BUTTONS) == 0) {
            BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
        }
        if (slide.IsSelectOkDone() && slide.GetPressedIndex() == 0) {
            Change(&BsMenuMapVillage::State_ListIn);
        }
    } else {
        ProcessSelection();
        if (m_List.ProcessPageButtons()) {
            ClearSelection();
            UpdateRows();
        } else {
            ButtonActionControl& page = m_List.m_PageControl;
            if (page.IsSelectOkDone() || page.IsSelectOkOngoing()) {
                ClearSelection();
            }
        }
    }
    m_Map.UpdatePlayerIcon();
}

// 0x002B270C (name from the table)
void BsMenuMapVillage::Trans_Proc()
{
    m_List.m_SlideControl.m_Flags &= ~ButtonActionControl::DISABLED;
    m_List.m_RowControl.m_Flags |= ButtonActionControl::DISABLED;
    m_List.m_PageControl.m_Flags |= ButtonActionControl::DISABLED;
    m_Map.m_IsUpdateEnabled = 1;
    BsMenuTab::s_Flags &= ~BsMenuTab::DO_NOT_UPDATE_BUTTONS;
}

// 0x002B2770 (name from the table)
void BsMenuMapVillage::State_In()
{
    if (m_Map.m_InOutAnims[BsMenuMapBase::ANIM_IN].IsDone()) {
        m_Map.UnbindInOutAnim(BsMenuMapBase::ANIM_IN);
        m_List.UnbindAnim(BsMenuMapList::ANIM_IN);
        BsMenuTab::s_Flags = (BsMenuTab::s_Flags & ~BsMenuTab::FLAG_MAP_1) | BsMenuTab::FLAG_MAP_2;
        m_IsReady = true;
        m_IsIn = 1;
        m_IsAnimating = 0;
        // the amiibo camera shows the list at once
        Change(stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA ? &BsMenuMapVillage::State_ListProc
                                                                  : &BsMenuMapVillage::State_Proc);
    } else {
        m_Map.m_InOutAnims[BsMenuMapBase::ANIM_IN].IncreaseFrame();
        m_List.m_Anims[BsMenuMapList::ANIM_IN].IncreaseFrame();
        m_IsAnimating = 1;
    }
}

// 0x002B2824 (name from the table)
void BsMenuMapVillage::Trans_In()
{
    if (m_IsIn != 0) {
        // the map was going out: it comes back from where it is
        f32 frame = m_Map.m_InOutAnims[BsMenuMapBase::ANIM_OUT].m_Frame;
        m_Map.UnbindInOutAnim(BsMenuMapBase::ANIM_OUT);
        m_Map.SetInOutFrame(BsMenuMapBase::ANIM_IN, m_Map.m_InOutAnims[BsMenuMapBase::ANIM_IN].m_FrameCount - frame);
        frame = m_List.m_Anims[BsMenuMapList::ANIM_OUT].m_Frame;
        m_List.UnbindAnim(BsMenuMapList::ANIM_OUT);
        m_List.SetAnimFrame(BsMenuMapList::ANIM_IN, m_List.m_Anims[BsMenuMapList::ANIM_IN].m_FrameCount - frame);
    } else {
        SetFlagVisible(m_Map.m_pMapPane, true);
        m_Map.SetInOutFrame(BsMenuMapBase::ANIM_IN, 0.0f);
        m_List.SetAnimFrame(BsMenuMapList::ANIM_IN, 0.0f);
    }
    if (stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA) {
        // the list is open from the start
        m_MapLayout.BindAnimation(&m_ListInAnim, m_MapLayout.FindGroup("G_inout"), false);
        m_ListInAnim.ssys::ma::lyt::FrameCtrl::SetFrame(m_ListInAnim.m_FrameCount - 1.0f);
        m_MapLayout.ssys::ma::lyt::Layout::Animate();
        m_MapLayout.UnbindAnimation(&m_ListInAnim, m_MapLayout.FindGroup("G_inout"), false);
        m_List.SetListInDone();
        m_List.ResetRows();
        BuildList();
        m_Map.ClearBoundings();
    }
    m_IsIn = 0;
    m_Map.UpdateIconPositions();
    m_List.UpdateIconPositions();
    m_Map.m_IsUpdateEnabled = 0;
    BsMenuTab::s_Flags = (BsMenuTab::s_Flags & ~(BsMenuTab::FLAG_MAP_2 | BsMenuTab::FLAG_MAP_4)) | BsMenuTab::FLAG_MAP_1;
}

// 0x002B29FC (name from the table)
void BsMenuMapVillage::State_ListIn()
{
    if (m_ListInAnim.IsDone() && m_List.m_Anims[BsMenuMapList::ANIM_IN_LIST].IsDone()) {
        m_MapLayout.UnbindAnimation(&m_ListInAnim, m_MapLayout.FindGroup("G_inout"), false);
        m_List.UnbindAnim(BsMenuMapList::ANIM_IN_LIST);
        m_List.m_SlideNode.m_SeOk = SE_SYS_MAP_LIST_CLOSE;
        m_List.m_SlideNode.m_OkSoundEnabled = true;
        BsMenuTab::s_Flags &= ~BsMenuTab::DO_NOT_UPDATE_BUTTONS;
        m_IsAnimating = 0;
        Change(&BsMenuMapVillage::State_ListProc);
    } else {
        m_ListInAnim.IncreaseFrame();
        m_List.m_Anims[BsMenuMapList::ANIM_IN_LIST].IncreaseFrame();
        m_IsAnimating = 1;
    }
}

// 0x002B2AE4 (name from the table)
void BsMenuMapVillage::State_Out()
{
    if (m_Map.m_InOutAnims[BsMenuMapBase::ANIM_OUT].IsDone()) {
        m_Map.UnbindInOutAnim(BsMenuMapBase::ANIM_OUT);
        SetFlagVisible(m_Map.m_pMapPane, false);
        m_List.UnbindAnim(BsMenuMapList::ANIM_OUT);
        m_IsIn = 0;
        m_IsAnimating = 0;
        StopSelf();
    } else {
        m_Map.m_InOutAnims[BsMenuMapBase::ANIM_OUT].IncreaseFrame();
        m_List.m_Anims[BsMenuMapList::ANIM_OUT].IncreaseFrame();
        m_IsAnimating = 1;
    }
}

// 0x002B2B7C (name from the table)
void BsMenuMapVillage::Trans_ListIn()
{
    m_List.m_PageControl.UnselectActive();
    m_List.m_PageControl.Reset();
    m_MapLayout.BindAnimation(&m_ListInAnim, m_MapLayout.FindGroup("G_inout"), false);
    m_ListInAnim.ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
    m_List.SetAnimFrame(BsMenuMapList::ANIM_IN_LIST, 0.0f);
    m_Map.m_IsUpdateEnabled = 0;
    m_List.ResetRows();
    BuildList();
}

// 0x002B2C28 (name from the table)
void BsMenuMapVillage::Trans_Out()
{
    m_List.m_SlideControl.m_Flags |= ButtonActionControl::DISABLED;
    m_List.m_PageControl.m_Flags |= ButtonActionControl::DISABLED;
    if (m_IsIn == 1) {
        m_Map.SetInOutFrame(BsMenuMapBase::ANIM_OUT, 0.0f);
        m_List.SetAnimFrame(BsMenuMapList::ANIM_OUT, 0.0f);
        if (m_NameWindow.m_IsShown == 1) {
            m_NameWindow.Hide();
        }
    } else {
        // the map was coming in: it goes back from where it is
        f32 frame = m_Map.m_InOutAnims[BsMenuMapBase::ANIM_IN].m_Frame;
        m_Map.UnbindInOutAnim(BsMenuMapBase::ANIM_IN);
        m_Map.SetInOutFrame(BsMenuMapBase::ANIM_OUT, m_Map.m_InOutAnims[BsMenuMapBase::ANIM_OUT].m_FrameCount - frame);
        frame = m_List.m_Anims[BsMenuMapList::ANIM_IN].m_Frame;
        m_List.UnbindAnim(BsMenuMapList::ANIM_IN);
        m_List.SetAnimFrame(BsMenuMapList::ANIM_OUT, m_List.m_Anims[BsMenuMapList::ANIM_OUT].m_FrameCount - frame);
    }
    m_IsIn = 1;
    m_Map.m_IsUpdateEnabled = 0;
    m_IsReady = false;
}

// 0x002B2D38 (name from the table)
void BsMenuMapVillage::State_ListOut()
{
    if (m_ListOutAnim.IsDone() && m_List.m_Anims[BsMenuMapList::ANIM_OUT_LIST].IsDone()) {
        m_MapLayout.UnbindAnimation(&m_ListOutAnim, m_MapLayout.FindGroup("G_inout"), false);
        m_List.UnbindAnim(BsMenuMapList::ANIM_OUT_LIST);
        m_List.m_SlideControl.UnselectActive();
        m_List.m_SlideControl.Reset();
        m_IsListOpen = 0;
        if (m_IsCloseRequested == 1) {
            Change(&BsMenuMapVillage::State_Out);
            m_IsCloseRequested = 0;
        } else {
            m_List.m_SlideNode.m_SeOk = SE_SYS_MAP_LIST_OPEN;
            m_List.m_SlideNode.m_OkSoundEnabled = true;
            Change(&BsMenuMapVillage::State_Proc);
        }
        m_List.HideIcons();
        m_IsAnimating = 0;
    } else {
        m_ListOutAnim.IncreaseFrame();
        m_List.m_Anims[BsMenuMapList::ANIM_OUT_LIST].IncreaseFrame();
        m_IsAnimating = 1;
    }
}

// 0x002B2E54 (name from the table)
void BsMenuMapVillage::Trans_ListOut()
{
    m_List.m_PageControl.UnselectActive();
    m_List.m_PageControl.Reset();
    m_NameWindow.Close();
    m_MapLayout.BindAnimation(&m_ListOutAnim, m_MapLayout.FindGroup("G_inout"), false);
    m_ListOutAnim.ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
    m_List.SetAnimFrame(BsMenuMapList::ANIM_OUT_LIST, 0.0f);
    m_Map.m_IsUpdateEnabled = 0;
}

// 0x002B2EF0 (name is ours)
void BsMenuMapVillage::BuildList()
{
    m_List.m_EntryNum = 0;
    SetFlagVisible(m_List.m_Names[0].m_pPane, true);
    s32 num = 0;
    for (s32 i = 0; i < BsMenuMapBase::HOUSE_NUM; i++) {
        if (m_Map.m_HouseIcons[i].IsVisible() && num < BsMenuMapList::ENTRY_NUM) {
            m_List.AddEntry(num, i, ENTRY_HOUSE, m_Map.m_HouseIcons[i].m_Frame);
            num++;
        }
    }
    if (stage::GetCurrent() != stage::NAME_AMIIBO_CAMERA) {
        for (s32 i = 0; i < BsMenuMapBase::BUILDING_NUM; i++) {
            if (m_Map.m_BuildingIcons[i].IsVisible() && num < BsMenuMapList::ENTRY_NUM) {
                m_List.AddEntry(num, i, ENTRY_BUILDING, m_Map.m_BuildingIcons[i].m_Frame);
                num++;
            }
        }
        if (m_Map.m_MarkerIcon.IsVisible() && num < BsMenuMapList::ENTRY_NUM) {
            m_List.AddEntry(num, 0, ENTRY_MARKER, TYPE_MARKER);
        }
    }
    m_List.UpdatePageArrows();
    UpdateRows();
}

// 0x002B3050 (name from the table)
void BsMenuMapVillage::State_ListProc()
{
    ButtonActionControl& slide = m_List.m_SlideControl;
    if (slide.IsSelectOkDone() || slide.IsSelectOkOngoing()) {
        // the list button
        ClearSelection();
        if (m_Map.m_IsUpdateEnabled == 1) {
            m_Map.m_IsUpdateEnabled = 0;
        }
        if ((BsMenuTab::s_Flags & BsMenuTab::DO_NOT_UPDATE_BUTTONS) == 0) {
            BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
        }
        if (slide.IsSelectOkDone() && slide.GetPressedIndex() == 0) {
            ClearSelection();
            Change(&BsMenuMapVillage::State_ListOut);
            return;
        }
    } else {
        ProcessSelection();
        if (m_List.ProcessPageButtons()) {
            ClearSelection();
            UpdateRows();
        } else {
            ButtonActionControl& page = m_List.m_PageControl;
            if (page.IsSelectOkDone() || page.IsSelectOkOngoing()) {
                ClearSelection();
            }
        }
    }
    m_Map.UpdatePlayerIcon();
}

// 0x002B31A0 (name from the table)
void BsMenuMapVillage::Trans_ListProc()
{
    ButtonActionControl& slide = m_List.m_SlideControl;
    slide.UnselectActive();
    slide.Reset();
    m_IsListOpen = 1;
    // the list of the amiibo camera cannot be closed
    if (stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA) {
        slide.m_Flags |= ButtonActionControl::DISABLED;
    } else {
        slide.m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_List.m_RowControl.m_Flags &= ~ButtonActionControl::DISABLED;
    m_List.m_PageControl.m_Flags &= ~ButtonActionControl::DISABLED;
    m_Map.m_IsUpdateEnabled = 1;
}

// 0x002B3218 (name is ours)
void BsMenuMapVillage::ProcessSelection()
{
    ButtonActionControl* rows = &m_List.m_RowControl;
    bool isChosen = false;
    if (!rows->IsSelectOkDone() && !rows->IsSelectOkOngoing()) {
        // an icon touched on the map
        for (s32 i = 0; i < BsMenuMapBase::HOUSE_NUM; i++) {
            MapIcon& icon = m_Map.m_HouseIcons[i];
            if (!icon.IsVisible()) {
                continue;
            }
            if (icon.m_IsDecided) {
                nn::math::VEC3 offset(0.0f, 0.0f, 0.0f);
                if (m_IsRowChosen == 0) {
                    if (m_IsListOpen != 0) {
                        if (m_List.Select(ENTRY_HOUSE, i)) {
                            UpdateRows();
                        }
                    } else {
                        m_NameWindow.SetName(m_Map.GetHouseOwnerText(i), icon.m_pIconPane, &offset);
                    }
                }
                m_Map.SelectHouseIcon(i);
                const s32 row = m_List.FindRow(i);
                if (row != -1) {
                    m_SelectedRow = row;
                }
                if (m_Map.m_HouseIcons[i].m_IsVillager == 1) {
                    m_SelectedHouse = i - VILLAGER_HOUSE_FIRST;
                    m_IsPlayerHouse = 0;
                } else {
                    m_SelectedHouse = i;
                    m_IsPlayerHouse = 1;
                }
                isChosen = true;
                goto chosen;
            }
            if (stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA && icon.m_IsTouched && m_SelectedHouse > -1) {
                isChosen = true;
                goto chosen;
            }
        }
        for (s32 i = 0; i < BsMenuMapBase::BUILDING_NUM; i++) {
            MapIcon& icon = m_Map.m_BuildingIcons[i];
            if (!icon.IsVisible() || !icon.m_IsDecided) {
                continue;
            }
            nn::math::VEC3 offset(0.0f, 0.0f, 0.0f);
            if (m_IsRowChosen == 0) {
                if (m_IsListOpen != 0) {
                    if (m_List.Select(ENTRY_BUILDING, i)) {
                        UpdateRows();
                    }
                } else {
                    m_NameWindow.SetName(m_Map.GetMapNameText(icon.m_Frame), icon.m_pIconPane, &offset);
                }
            }
            m_Map.SelectBuildingIcon(i);
            const s32 row = m_List.FindRow(i);
            if (row != -1) {
                m_SelectedRow = row;
            }
            m_SelectedHouse = -1;
            isChosen = true;
            m_IsPlayerHouse = 0;
            goto chosen;
        }
        if (m_Map.m_MarkerIcon.IsVisible() && m_Map.m_MarkerIcon.m_IsDecided != 0) {
            nn::math::VEC3 offset(0.0f, 0.0f, 0.0f);
            if (m_IsRowChosen == 0) {
                if (m_IsListOpen != 0) {
                    if (m_List.Select(ENTRY_MARKER, 0)) {
                        UpdateRows();
                    }
                } else {
                    m_NameWindow.SetName(m_Map.GetTitleText(), m_Map.m_MarkerIcon.m_pIconPane, &offset);
                }
            }
            m_Map.SelectMarkerIcon();
            const s32 row = m_List.FindRow(0);
            if (row != -1) {
                m_SelectedRow = row;
            }
            m_SelectedHouse = -1;
            isChosen = true;
            m_IsPlayerHouse = 0;
        }
    }
chosen:
    if (m_IsListOpen == 1) {
        if (isChosen) {
            return;
        }
        // a row of the list
        if (rows->IsSelectOkDone()) {
            const s32 index = rows->GetPressedIndex();
            if (index >= 0) {
                const BsMenuMapList::Entry& entry = m_List.m_Entries[m_List.m_Page * BsMenuMapList::ROW_NUM + index];
                if (entry.kind == ENTRY_HOUSE) {
                    const u32 id = entry.id;
                    m_Map.SelectHouseIcon(id);
                    if (m_Map.m_HouseIcons[id].m_IsVillager == 1) {
                        m_SelectedHouse = id - VILLAGER_HOUSE_FIRST;
                        m_IsPlayerHouse = 0;
                    } else {
                        m_SelectedHouse = id;
                        m_IsPlayerHouse = 1;
                    }
                } else if (entry.kind == ENTRY_MARKER) {
                    m_Map.SelectMarkerIcon();
                    m_SelectedHouse = -1;
                    m_IsPlayerHouse = 0;
                } else {
                    m_Map.SelectBuildingIcon(entry.id);
                    m_SelectedHouse = -1;
                    m_IsPlayerHouse = 0;
                }
                if (m_SelectedRow > -1) {
                    m_List.SetSelectedRow(m_SelectedRow, false);
                }
                m_Map.m_pSelected->m_IsDecided = true;
                m_SelectedRow = index;
                rows->m_Flags &= ~ButtonActionControl::DISABLED;
                rows->Reset();
                m_List.SetSelectedRow(m_SelectedRow, true);
                if (stage::GetCurrent() != stage::NAME_AMIIBO_CAMERA) {
                    m_IsRowChosen = 1;
                }
                return;
            }
        }
    } else if (isChosen) {
        return;
    }
    if (stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA) {
        return;
    }
    ClearSelection();
}

// 0x002B3728 (name is ours)
bool BsMenuMapVillage::SelectByCursor(s32 group, bool isDecided)
{
    const bool isSelected = m_Map.SelectByCursor(group, isDecided);
    if (isSelected) {
        m_IsCursorDecided = isDecided;
        if (isDecided) {
            nn::math::VEC3 offset(0.0f, 0.0f, 0.0f);
            const s32 index = m_Map.m_CursorIndex;
            if (group < 4) {
                MapIcon& icon = m_Map.m_BuildingIcons[index];
                m_NameWindow.SetName(m_Map.GetMapNameText(icon.m_Frame), icon.m_pIconPane, &offset);
            } else if (group == 5) {
                m_NameWindow.SetName(m_Map.GetTitleText(), m_Map.m_MarkerIcon.m_pIconPane, &offset);
            } else if (group < 6) {
                MapIcon& icon = m_Map.m_ProjectIcons[index];
                m_NameWindow.SetName(m_Map.GetBuildingText(icon.m_Frame), icon.m_pIconPane, &offset);
            }
        } else if (group < 6) {
            m_NameWindow.Close();
        }
    }
    return isSelected;
}

// 0x002B3878 (name after the RTTI)
oml::framework::Result BsMenuMapVillage::Draw()
{
    if (m_IsShown == 0) {
        return oml::framework::RESULT_SUCCESS;
    }
    m_List.Draw();
    m_Map.Draw();
    m_NameWindow.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002B38BC (name after the RTTI)
oml::framework::Result BsMenuMapVillage::Initialize()
{
    for (;;) {
        switch (m_Step) {
        case 0:
            // the save data is loaded
            if (g_SvIsSaveMemoryValid == 0) {
                return oml::framework::RESULT_RETRY;
            }
            break;
        case 1: {
            const bool isRead = m_Reader.ReadArc("Layout/Menu/map_village.arc");
            if (!(m_NameWindow.ReadArchive() & isRead)) {
                return oml::framework::RESULT_RETRY;
            }
            break;
        }
        case 2: {
            if (stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA) {
                m_Map.m_IsIrregular = 1;
            }
            const BsMenuMapBase::Description description = {&m_Reader, &m_MapLayout, "map_00"};
            m_Map.Setup(&description, false);
            m_ListInAnim.Initialize("map_00_in_list.bclan", &m_Reader);
            m_ListOutAnim.Initialize("map_00_out_list.bclan", &m_Reader);
            break;
        }
        case 3:
            while (!m_Map.Load()) {
            }
            break;
        case 4:
            m_List.Setup(&m_ListLayout, &m_Reader, MapIcon::LAYOUT_ICON_00);
            break;
        case 5:
            m_List.SetupIcons();
            break;
        case 6:
            m_List.SetupControls();
            break;
        case 7:
            m_NameWindow.Setup(NULL);
            break;
        case 8:
            SetupAcres();
            break;
        case 9:
            m_Map.PlaceFieldObjects(ADDRESS_BOOK_VILLAGE, true);
            break;
        case 10:
            Start("BsMenuMapVillage", s_StateInfos, 6);
            BsMenuMap::s_IsLoaded = 1;
            m_Step = 0;
            return oml::framework::RESULT_SUCCESS;
        }
        m_Step++;
    }
}

// 0x002B3B9C (name is ours)
void BsMenuMapVillage::Close()
{
    if (state::Mode<BsMenuMapVillage>::GetState() != &BsMenuMapVillage::State_In) {
        if (state::Mode<BsMenuMapVillage>::GetState() == &BsMenuMapVillage::State_Out) {
            return;
        }
        if (state::Mode<BsMenuMapVillage>::GetState() == &BsMenuMapVillage::State_ListProc) {
            // the list goes out first
            m_IsCloseRequested = 1;
        }
    }
    Change(&BsMenuMapVillage::State_Out);
}

// 0x002B3C68 (name after the RTTI)
oml::framework::Result BsMenuMapVillage::Calc()
{
    if (m_IsShown == 0) {
        return oml::framework::RESULT_SUCCESS;
    }
    m_Map.Update();
    m_NameWindow.Update();
    m_List.Update();
    Call();
    m_MapLayout.ssys::ma::lyt::Layout::Animate();
    m_ListLayout.ssys::ma::lyt::Layout::Animate();
    if (m_IsAnimating == 1) {
        m_Map.UpdatePlayerIcon();
        m_Map.UpdateIconPositions();
        m_List.UpdateIconPositions();
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002B3D68 (name after the RTTI)
oml::framework::Result BsMenuMapVillage::Finalize()
{
    if (m_Step == 0) {
        m_NameWindow.Finalize();
        m_Step++;
        return oml::framework::RESULT_RETRY;
    }
    if (m_Step == 1) {
        m_List.Finalize();
        m_Step++;
        return oml::framework::RESULT_RETRY;
    }
    if (m_Step == 2) {
        m_Map.Finalize();
        m_Step++;
        return oml::framework::RESULT_RETRY;
    }
    if (m_Step == 3) {
        m_Reader.Clear();
    }
    BsMenuMap::s_pVillage = NULL;
    BsMenuMap::s_IsLoaded = 0;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002B3E24 (name is ours)
void BsMenuMapVillage::SetupAcres()
{
    m_Map.SetupScale("P_mp_00");
    u8* townMap = &GetGardenPlus()->data.townData.townMap.oceanSide;
    for (s32 y = 0; y < ACRE_ROWS; y++) {
        // the first row: the acre with the station (on the side of the ocean)
        s32 x = 0;
        if (y == 0) {
            x = GetGardenPlus()->data.townData.townMap.oceanSide == OCEAN_RIGHT ? 4 : 0;
        }
        for (; x < ACRE_COLUMNS; x++) {
            const u16 acre = *Func75EBB4(townMap, x + 1, y);
            g_FormatBuffer.format("%s_%02d", "P_mp", s_AcrePanes[y][x]);
            m_Map.SetAcreTexture(g_FormatBuffer.getCString(), acre, false);
            if (y == 0) {
                break;
            }
        }
    }
    m_SelectedHouse = -1;
    m_IsCloseRequested = 0;
    m_IsIn = 0;
    m_IsReady = false;
    m_MapLayout.ssys::ma::lyt::Layout::Animate();
    m_Map.ResetInOutAnim(BsMenuMapBase::ANIM_IN);
    m_List.SetAnimFrameOnce(BsMenuMapList::ANIM_IN, 0.0f);
}

// 0x002B3F74 (name is ours)
void BsMenuMapVillage::StartIn()
{
    if (m_IsIn != 1) {
        return;
    }
    Change(&BsMenuMapVillage::State_In);
}

// 0x002B3F9C (name is ours)
void BsMenuMapVillage::ClearSelection()
{
    m_Map.ClearSelection();
    m_IsRowChosen = 0;
    if (m_SelectedRow != -1) {
        m_List.SetSelectedRow(m_SelectedRow, false);
        m_SelectedRow = -1;
    }
    if (m_IsCursorDecided == 0 && m_NameWindow.m_IsShown == 1) {
        m_NameWindow.Close();
    }
    m_SelectedHouse = -1;
}

BsMenuMapVillage::BsMenuMapVillage()
    : m_IsShown(0), m_Unknown0x56C(0), m_Unknown0x570(0), m_SelectedRow(0), m_Step(0),
      m_SelectedHouse(-1), m_IsListOpen(0), m_IsCloseRequested(0), m_IsIn(0), m_IsRowChosen(0), m_Unknown0x584(0),
      m_IsReady(false), m_IsCursorDecided(0), m_IsAnimating(0), m_IsPlayerHouse(0)
{
    m_Step = 0;
}

// 0x002B401C (name after the RTTI)
// 0x002B400C (deleting dtor)
// 0x007757E8 (thunk)
// 0x007757D4 (deleting thunk)
BsMenuMapVillage::~BsMenuMapVillage()
{
    // (only the members are destroyed)
}
