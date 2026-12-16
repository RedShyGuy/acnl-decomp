#include "Other/dObjTalkRecept.h"
#include "Other/dPosterTalkRecept.h"
#include "Bs/dBsMenuMgr.h"
#include "libms/FlowNodeBranch.h"
#include "libms/FlowNodeEvent.h"
#include "Bs/dBsNameWindow.h"
#include "Bs/dBsNameWindowExtern.h"
#include "netgame/dGameFunctions.h"
#include "netgame/netgame_Api.h"
#include "script/dScriptExtern.h"
#include "script/dStrCommonLabel.h"
#include "script/dWordCPtrSv.h"
#include "script/dWordPtrSv.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvMuseum.h"
#include "Sv/dSvPlayer.h"

// 0x002BC680
PosterTalkRecept::PosterTalkRecept(DemoActor* actor) : ObjTalkRecept(actor), m_Index(0)
{
}

// 0x0023C204 slot 0x00
// 0x002BC6A8 (deleting dtor)
// 0x00773A80 (thunk)
// 0x00773A6C (deleting thunk)
PosterTalkRecept::~PosterTalkRecept()
{
    // empty (in the original too)
}

// 0x002BC634 slot 0x104
void PosterTalkRecept::SetupTalk()
{
    SetStart("OBJ_Exhibit_Plate", "OBJ_Exhibit_Plate");
    // (the room of the name window)
    g_Unknown94EFB4 = m_Index;
}

// 0x002BC2F0 slot 0x10C
// 0x002BC2E8 (thunk)
s32 PosterTalkRecept::OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    const s32 result = ObjTalkRecept::OnEvent(flow, node);
    if (result == RESULT_NONE) {
        return RESULT_NONE;
    }
    if (result != RESULT_DONE) {
        return result;
    }
    switch (node.GetId()) {
    case EVENT_MENU:
        if (node.GetParam() == EVENT_MENU_ROOM_NAME) {
            // the name that was typed becomes the title of the room
            SvMuseumExhibit* exhibit = GetGardenData()->townData.museum.GetExhibit(static_cast<u8>(m_Index));
            script::WordPtrSv title = SvMuseumExhibit::MakeTitleWordPtr(exhibit->GetTitle());
            const script::WordCPtr name = BsNameWindow::GetName();
            static_cast<script::IWord&>(title).Copy(name);
        }
        break;
    case EVENT_MENU_3:
        if (node.GetParam() == EVENT_MENU_3_POSTER && BsMenuMgr::s_Result != 0) {
            // the chosen design of the player becomes the poster of the room
            SvPlayer* player = SvGetCurrentPlayer();
            if (player != NULL) {
                SvMuseumExhibit* exhibit = GetGardenData()->townData.museum.GetExhibit(static_cast<u8>(m_Index));
                exhibit->exhibitPoster.Assign(
                    static_cast<SvMyDesign*>(Func20C4C8(player->patterns, BsMenuMgr::s_Unknown950DB0)));
            }
        }
        break;
    }
    return result;
}

// 0x002BC440 slot 0x110
// 0x0077396C (thunk)
s32 PosterTalkRecept::OnBranch(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = ObjTalkRecept::OnBranch(index, node);
    if (result != RESULT_NONE) {
        return result;
    }
    if (node.GetId() != BRANCH_POSTER) {
        return result;
    }
    switch (node.GetParam()) {
    case BRANCH_POSTER_HAS_OWNER: {
        const SvMuseum& museum = GetGardenPlus()->data.townData.museum;
        *index = museum.GetExhibit(static_cast<u8>(m_Index))->HasOwner() ? 0 : 1;
        break;
    }
    case BRANCH_POSTER_IS_OWN: {
        const s32 saveNo = SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO);
        const SvMuseum& museum = GetGardenPlus()->data.townData.museum;
        if (museum.GetExhibit(static_cast<u8>(m_Index))->playerIndex == saveNo && !netgame::IsMultiPlayer()) {
            *index = 0;
        } else {
            *index = 1;
        }
        break;
    }
    default:
        return result;
    }
    return RESULT_DONE;
}

// 0x002BC53C slot 0x11C
void PosterTalkRecept::OnStartTalk()
{
    const SvMuseum& museum = GetGardenPlus()->data.townData.museum;
    const SvMuseumExhibit* exhibit = museum.GetExhibit(static_cast<u8>(m_Index));
    // the owner of the room and the title (or "No Title")
    SvPlayer* owner = netgame::Func3038EC(static_cast<u8>(exhibit->playerIndex));
    if (owner != NULL) {
        SetPlayerWord(&owner->playerInfo, 0);
    }
    if (SvMuseumExhibit::MakeTitleWordCPtr(exhibit->GetTitle()).IsEmpty()) {
        SetStringWord("STR_Common", STR_COMMON_NO_TITLE, 5, 0);
    } else {
        SetWord(SvMuseumExhibit::MakeTitleWordCPtr(exhibit->GetTitle()), 5, 0);
    }
}

// 0x002BC674
void PosterTalkRecept::SetIndex(u32 index)
{
    if (index < 4) {
        m_Index = index;
    }
}
