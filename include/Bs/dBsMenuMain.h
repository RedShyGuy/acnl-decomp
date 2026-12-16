#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "state/dMode.h"

// The process that opens the menus behind the tab bar (created by BsMenuMgr): the sub menus the item and design tabs ask
// for (letters, wrapping, the My Design editor), the room menu (secret storage and house editor of
// BsMenuRoomLightSwitch), the filter while a demo runs and the save with START. Class name from the RTTI, the state names
// from the table (the Japanese ones in the comments), all other names are ours.
// RTTI 10BsMenuMain @ 0x008CB00C
// vtable 0x008EC0C4 (vptr 0x008EC0CC), offset_to_top 0, 16 entries
// vtable 0x008EC10C (vptr 0x008EC114), offset_to_top -20, 3 entries
class BsMenuMain : public ::Base, public ::state::Mode<BsMenuMain>
{
public:
    BsMenuMain(); // 0x001A15BC (name after the RTTI)
    // 0x001A1638 (deleting dtor; the destructor of the members is the empty one of Process)
    virtual ~BsMenuMain(); // 0x00522188 slot 0x00
    oml::framework::Result Initialize() override; // 0x001A1450 slot 0x0C
    oml::framework::Result Finalize() override; // 0x001A15B4 slot 0x18
    oml::framework::Result Calc() override; // 0x001A1514 slot 0x24
    oml::framework::Result Draw() override; // 0x001A1448 slot 0x30

    // the flags are cleared and the menu waits for a selection (called by BsMenuMgr::Reset)
    void Reset(); // 0x001A0E74
    // (inline) no menu is open (the state Wait; ObjTalkRecept::Update)
    bool IsWaiting() const { return state::Mode<BsMenuMain>::GetState() == &BsMenuMain::State_Wait; }

private:
    // the filter of a demo (in while a demo runs or BsMenuMgr wants it, out afterwards) and the top tabs of the tab bar
    // that follow whether a menu may be opened
    void UpdateFilter(); // 0x001A0514
    // the sub menus that the tabs ask for (BsMenuMgr::s_Unknown950D26 / s_Unknown950D27) and the room menu
    void UpdateRequests(); // 0x001A0A38

    // the states (names from the table)
    void State_SelectWait(); // 0x001A0950 SelectWait
    void Trans_SelectWait(); // 0x001A0A2C SelectWait
    void State_RequestSaveDemo(); // 0x001A12FC RequestSaveDemo
    void Trans_RequestSaveDemo(); // 0x001A13B0 RequestSaveDemo
    void State_FilterIn(); // 0x001A0C3C Filter In
    void Trans_FilterIn(); // 0x001A0D04 Filter In
    void State_FilterOut(); // 0x001A0DE8 Filter Out
    void Trans_FilterOut(); // 0x001A0E0C Filter Out
    void State_Save(); // 0x001A0818 Save
    void Trans_Save(); // 0x001A0864 Save
    void State_Wait(); // 0x001A0814 待機 (waiting)
    void Trans_Wait(); // 0x001A0860 待機
    void State_WaitObject(); // 0x001A11BC 待機 (waiting for g_pUnknown950D9C)
    void Trans_WaitObject(); // 0x001A12BC 待機
    void State_EditOpen(); // 0x001A126C EditOpen
    void Trans_EditOpen(); // 0x001A12D8 EditOpen
    void State_DesignOpen(); // 0x001A0EF8 design Open
    void Trans_DesignOpen(); // 0x001A0F70 design Open
    void State_LetterOpen(); // 0x001A0908 letter Open
    void Trans_LetterOpen(); // 0x001A0A28 letter Open
    void State_WrappingOpen(); // 0x001A13E0 wrapping Open
    void Trans_WrappingOpen(); // 0x001A1444 wrapping Open
    void State_LetterAddress(); // 0x001A10FC letter Address
    void Trans_LetterAddress(); // 0x001A11B8 letter Address
    void State_LetterWrite(); // 0x001A0EB0 letter Write
    void Trans_LetterWrite(); // 0x001A0F6C letter Write
    void State_BackItem(); // 0x001A0CAC back item
    void Trans_BackItem(); // 0x001A0DD4 back item
    void State_BackItemAndLetter(); // 0x001A11EC back item & letter
    void Trans_BackItemAndLetter(); // 0x001A12C0 back item & letter
    void State_StorageIn(); // 0x001A0FC8 倉庫IN (storage in)
    void Trans_StorageIn(); // 0x001A1020 倉庫IN
    void State_Storage(); // 0x001A0F40 倉庫 (storage)
    void Trans_Storage(); // 0x001A0F94 倉庫
    void State_FurnitureArrangeIn(); // 0x001A0868 家具配置IN (furniture arrangement in)
    void Trans_FurnitureArrangeIn(); // 0x001A0998 家具配置IN
    void State_FurnitureArrange(); // 0x001A07B4 家具配置 (furniture arrangement)
    void Trans_FurnitureArrange(); // 0x001A0854 家具配置
    void State_FurnitureArrangeMessageIn(); // 0x001A10D0 家具配置メッセージIN (furniture arrangement message in)
    void Trans_FurnitureArrangeMessageIn(); // 0x001A1100 家具配置メッセージIN
    void State_FurnitureArrangeMessage(); // 0x001A0F98 家具配置メッセージ (furniture arrangement message)
    void Trans_FurnitureArrangeMessage(); // 0x001A0FC4 家具配置メッセージ

    static const Info s_StateInfos[21]; // 0x0084C118

public:
    bool m_IsBusy;              // 0x38 a sub menu or the filter runs (no save with START)
    bool m_IsSaving;            // 0x39 the save demo was ordered
    bool m_IsDemo;              // 0x3A a demo runs
    bool m_IsDemoEnded;         // 0x3B
    bool m_IsFiltered;          // 0x3C the filter is in
    bool m_IsTopTabOut;         // 0x3D the top tabs are out (no menu may be opened)
    bool m_IsSubMenuStarted;    // 0x3E the sub menu (or the house editor of ModuleIndoor) has started
    bool m_IsEditorNg;          // 0x3F the house editor cannot be used now (only a message)
    bool m_IsFurnitureArrange;  // 0x40 the house editor is open
    bool m_IsBgChangeWanted;    // 0x41 the background of the menu changes with the filter
    u8 _padding42[2];           // 0x42
    s32 m_SaveRetries;          // 0x44 the save orders that are tried
};
ASSERT_OFFSET(BsMenuMain, m_IsBusy, 0x38);
ASSERT_OFFSET(BsMenuMain, m_IsFurnitureArrange, 0x40);
ASSERT_OFFSET(BsMenuMain, m_SaveRetries, 0x44);
ASSERT_SIZE(BsMenuMain, 0x48);
