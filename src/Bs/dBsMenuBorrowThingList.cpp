#include "Bs/dBsMenuBorrowThingList.h"
#include "Player/dPlayerWork.h"

#include "font/dMgr.h"
#include "netgame/netgame_Api.h"
#include "Other/dTourData.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordFix.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvPlayer.h"

namespace {
// the command cache size of the layout
const u32 CMD_CACHE_SIZE = 0x4000;
// the layer of the list
const u8 LAYER = 132;
// the pockets
const u32 POCKET_NUM = 16;
// the frame of event_list_change of a found item
const f32 FRAME_FOUND = 1.0f;
} // namespace

// 0x00950724
BsMenuBorrowThingList* BsMenuBorrowThingList::s_pInstance;
// 0x00950728
const char* BsMenuBorrowThingList::s_ItemTextBoxes[ROW_NUM] = {"T_itm_00", "T_itm_01", "T_itm_02",
                                                               "T_itm_03", "T_itm_04", "T_itm_05"};
// 0x00950740
const char* BsMenuBorrowThingList::s_CheckGroups[ITEM_NUM] = {"G_chk_00", "G_chk_01", "G_chk_02"};

// 0x008497EC
const BsMenuBorrowThingList::Info BsMenuBorrowThingList::s_StateInfos[4] = {
    {"In", &BsMenuBorrowThingList::Trans_In, &BsMenuBorrowThingList::State_In},
    {"Neutral", &BsMenuBorrowThingList::Trans_Neutral, &BsMenuBorrowThingList::State_Neutral},
    {"Out", &BsMenuBorrowThingList::Trans_Out, &BsMenuBorrowThingList::State_Out},
    {"Idle", &BsMenuBorrowThingList::Trans_Idle, &BsMenuBorrowThingList::State_Idle},
};

// 0x00325C90 (name is ours)
void BsMenuBorrowThingList::RequestClose()
{
    ChangeInline(&BsMenuBorrowThingList::State_Out);
}

// 0x00325DA8 (name from the table)
void BsMenuBorrowThingList::State_Idle()
{
    // empty (in the original too)
}

// 0x00325DAC (name from the table)
void BsMenuBorrowThingList::Trans_Idle()
{
    // empty (in the original too)
}

// 0x00325DB0 (name from the table)
void BsMenuBorrowThingList::State_Neutral()
{
    // empty (in the original too)
}

// 0x00325DB4 (name from the table)
void BsMenuBorrowThingList::Trans_Neutral()
{
    // empty (in the original too)
}

// 0x00325DB8 (name from the table)
void BsMenuBorrowThingList::State_In()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout_00"), false);
        ChangeInline(&BsMenuBorrowThingList::State_Neutral);
        return;
    }
    m_InAnim.IncreaseFrame();
    m_Layout.ssys::ma::lyt::Layout::Animate();
}

// 0x00325F2C (name from the table)
void BsMenuBorrowThingList::Trans_In()
{
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout_00"), false);
    m_InAnim.ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
    SetupTexts();
    // the items in the pockets are checked
    const SvPlayerInventory* pockets = &PlayerGetOwnSvPlayer()->inventory;
    for (s32 i = 0; i < ITEM_NUM; i++) {
        const SvFgName item = TourData::Func76FC98(&TourData::s_pInstance->m_Seed, netgame::GetMyPlayerNo(), i);
        for (u32 slot = 0; slot < POCKET_NUM; slot++) {
            const SvFgName pocket(*pockets->GetItem(slot));
            if (Func2FE704(&item, &pocket)) {
                nw::lyt::Group* group = m_Layout.FindGroup(s_CheckGroups[i]);
                m_Layout.BindAnimation(&m_CheckAnim, group, false);
                m_CheckAnim.ssys::ma::lyt::FrameCtrl::SetFrame(FRAME_FOUND);
                m_Layout.ssys::ma::lyt::Layout::Animate();
                m_Layout.UnbindAnimation(&m_CheckAnim, m_Layout.FindGroup(s_CheckGroups[i]), false);
            }
        }
    }
    SoundMgr::PlaySound(SE_SYS_SIGNATURE_OPEN, 0.0f);
}

// 0x003260C8 (name from the table)
void BsMenuBorrowThingList::State_Out()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout_00"), false);
        StopSelf();
        ChangeInline(&BsMenuBorrowThingList::State_Idle);
        return;
    }
    m_OutAnim.IncreaseFrame();
    m_Layout.ssys::ma::lyt::Layout::Animate();
}

// 0x0032624C (name from the table)
void BsMenuBorrowThingList::Trans_Out()
{
    m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout_00"), false);
    m_OutAnim.ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
    SoundMgr::PlaySound(SE_SYS_SIGNATURE_CLOSE, 0.0f);
}

// 0x003262BC (name after the RTTI)
oml::framework::Result BsMenuBorrowThingList::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, false);
    return oml::framework::RESULT_SUCCESS;
}

// 0x003262DC (name after the RTTI)
oml::framework::Result BsMenuBorrowThingList::Initialize()
{
    if (!m_Reader.ReadArc("Layout/event/event.arc")) {
        return oml::framework::RESULT_RETRY;
    }
    font::Mgr* fonts = font::Mgr::s_pInstance;
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                   fonts->GetFont(font::GARDEN_MSG_16));
    m_Layout.m_pArcReader = &m_Reader;
    m_Layout.Build("event_list.bclyt", NULL, CMD_CACHE_SIZE);
    m_Layout.m_Layer = LAYER;
    m_InAnim.Initialize("event_list_in.bclan", &m_Reader);
    m_OutAnim.Initialize("event_list_out.bclan", &m_Reader);
    m_CheckAnim.Initialize("event_list_change.bclan", &m_Reader);
    for (s32 i = 0; i < ROW_NUM; i++) {
        m_Items[i].SetTextBoxes(m_Layout.FindTextBox(s_ItemTextBoxes[i]), NULL);
    }
    m_Title.SetTextBoxes(m_Layout.FindTextBox("T_title_00"), NULL);
    Start("BsMenuBorrowThingList", s_StateInfos, 4);
    s_pInstance = this;
    return oml::framework::RESULT_SUCCESS;
}

// 0x0032651C (name after the RTTI)
oml::framework::Result BsMenuBorrowThingList::Calc()
{
    Call();
    return oml::framework::RESULT_SUCCESS;
}

// 0x003265AC (name after the RTTI)
oml::framework::Result BsMenuBorrowThingList::Finalize()
{
    m_Reader.Clear();
    m_Layout.UnbindAllAnimation();
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x003265DC (name is ours)
void BsMenuBorrowThingList::SetupTexts()
{
    script::WordFix<30> title;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&title, "SYS_2D_UI", SYS_2D_UI_SCAVENGER_HUNT_LIST, 0);
    script::UiMgr::s_pInstance->End(NULL);
    m_Title.SetText(&title);
    m_Title.CommitText();
    for (s32 i = 0; i < ITEM_NUM; i++) {
        const SvFgName item = TourData::Func76FC98(&TourData::s_pInstance->m_Seed, netgame::GetMyPlayerNo(), i);
        const script::WordFix<33> name = item.GetName(NULL);
        m_Items[i].SetText(&name);
        m_Items[i].CommitText();
    }
}

// 0x003267A0 (name is ours)
bool BsMenuBorrowThingList::IsOpen()
{
    return s_pInstance != NULL;
}

// 0x003267B8 (name after the RTTI)
BsMenuBorrowThingList::BsMenuBorrowThingList() : m_Title(30)
{
}

// 0x003268D4 (name after the RTTI)
// 0x00326858 (deleting dtor)
// 0x00777B1C (thunk)
// 0x00777AA8 (deleting thunk)
BsMenuBorrowThingList::~BsMenuBorrowThingList()
{
    // (only the members are destroyed)
}
