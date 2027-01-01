// An exhibition room of the museum (SvMuseumExhibit; the names are ours).

#include "Sv/dSvMuseum.h"

#include "Item/item_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "event/event_Extern.h"
#include "time/time_Api.h"
#include "script/dWordCPtrSv.h"
#include "script/dWordPtrSv.h"
#include "script/dWordRes.h"
#include "script/dStrMgr.h"
#include "script/dStrCommonLabel.h"
#include <string.h>
#include "Sv/dSvTown.h"
#include "script/dScriptExtern.h"
#include "Sv/dSvPlayer.h"
#include "Other/dAddressBook.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvHouse.h"
#include "script/dIWord.h"
#include "Ac/dAcFtr.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "stage/stage_Api.h"
#include "decomp.h"
#include "hha/dHha.h"
#include "Sv/dSvDayChange.h"

// 0x001B63C4 (name is ours)
SvMyDesign* SvMuseumExhibit::GetPoster()
{
    return &exhibitPoster;
}

// 0x001B63CC (name is ours)
void SvMuseumExhibit::SetPlayerIndex(s8 index)
{
    playerIndex = index;
}

// 0x001B63D4 (name is ours)
SvRoom* SvMuseumExhibit::GetRoom()
{
    return &museumRoom;
}

// 0x001B63DC (name is ours)
void SvMuseumExhibit::SetDefault()
{
    playerIndex = -1;
    museumRoom.Clear();
    exhibitPoster.Clear();
    std::memset(exhibitTitle, 0, sizeof(exhibitTitle));
    {
        const SvFgName wall(static_cast<SvFgName::ID>(SvFgName::NAME_EXHIBIT_ROOM_WALL));
        const SvFgName floor(static_cast<SvFgName::ID>(SvFgName::NAME_EXHIBIT_ROOM_FLOOR));
        museumRoom.SetWallpaper(wall);
        museumRoom.SetFlooring(floor);
    }
    exhibitPoster.ResetToTemplate(19);
    UpdateDesignTexturesEntry(&exhibitPoster);
    {
        script::WordRes word;
        script::StrMgr::s_pInstance->Find(&word, "STR_Common", STR_COMMON_NO_TITLE);
        script::WordPtrSv title(exhibitTitle, TITLE_LENGTH);
        static_cast<script::IWord&>(title).Copy(word);
    }
    const SvFgName wall(static_cast<SvFgName::ID>(SvFgName::NAME_EXHIBIT_ROOM_WALL));
    const SvFgName floor(static_cast<SvFgName::ID>(SvFgName::NAME_EXHIBIT_ROOM_FLOOR));
    museumRoom.SetWallpaper(wall);
    museumRoom.SetFlooring(floor);
    museumRoom.flags.roomSize = 4;
}

// 0x001B6538 (name is ours)
void SvMuseumExhibit::Clear()
{
    playerIndex = -1;
    museumRoom.Clear();
    exhibitPoster.Clear();
    char16* title = exhibitTitle;
    std::memset(title, 0, sizeof(exhibitTitle));
    const SvFgName wall(static_cast<SvFgName::ID>(SvFgName::NAME_EXHIBIT_ROOM_WALL));
    const SvFgName floor(static_cast<SvFgName::ID>(SvFgName::NAME_EXHIBIT_ROOM_FLOOR));
    museumRoom.SetWallpaper(wall);
    museumRoom.SetFlooring(floor);
}

// 0x001B65BC (name is ours)
script::WordPtrSv SvMuseumExhibit::MakeTitleWordPtr(char16* title)
{
    return script::WordPtrSv(title, TITLE_LENGTH);
}

// 0x001B65D8 (name is ours)
char16* SvMuseumExhibit::GetTitle()
{
    return exhibitTitle;
}

// 0x001B65E4 (name is ours)
SvMuseumExhibit::SvMuseumExhibit()
{
    Clear();
}

// 0x0070CCD8 (name is ours)
bool SvMuseumExhibit::HasOwner() const
{
    return playerIndex >= 0;
}

// 0x0070CCE8 (name is ours)
const char16* SvMuseumExhibit::GetTitle() const
{
    return exhibitTitle;
}

// 0x0070CD8C (name is ours)
script::WordCPtrSv SvMuseumExhibit::MakeTitleWordCPtr(const char16* title)
{
    return script::WordCPtrSv(title, TITLE_LENGTH);
}
