#include "Ac/dAcInsectFishPlate.h"
#include "Bs/dBsFishFieldMgrExtern.h"
#include "Bs/dBsInsectFieldMgrExtern.h"
#include "Bs/dBsMenuMgr.h"
#include "Item/item_Api.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvMuseum.h"
#include "Sv/dSvPlayer.h"
#include "demo/demo_Api.h"
#include "script/dMgr.h"
#include "script/dNpcObjCommonLabel.h"
#include "script/dTalkSystem.h"

namespace {
// the message of DemoActor::vf_0x50 when the plate is talked to (the values have no names yet, see AcFtr)
const u8 MESSAGE_TALK = 2;

// the room list of the current plate
inline const MuseumRoom* GetCurrentRoom()
{
    const MuseumRoomList* list = AcInsectFishPlate::s_State.isInsect
                                     ? GetInsectMuseumRoomList(AcInsectFishPlate::s_State.part)
                                     : GetFishMuseumRoomList(AcInsectFishPlate::s_State.part);
    return list->rooms[AcInsectFishPlate::s_State.pCurrent->m_Room];
}
} // namespace

// 0x0094E77C
AcInsectFishPlate::State AcInsectFishPlate::s_State = {false, NULL, -1};

// 0x007F0568
template oml::framework::Process* oml::framework::Process::Create<AcInsectFishPlate>();

// 0x002C4A8C
u32 AcInsectFishPlate::MakeArg(bool isInsect, u32 part, u32 room)
{
    return (isInsect & 1) | ((part & 7) << 1) | ((room & 0xF) << 4);
}

// 0x002C4AA4
s32 AcInsectFishPlate::GetItemNum()
{
    if (s_State.pCurrent == NULL) {
        return -1;
    }
    return GetCurrentRoom()->num;
}

// 0x002C4B10
SvFgName AcInsectFishPlate::GetItem(s32 index)
{
    if (s_State.pCurrent != NULL) {
        if (s_State.isInsect) {
            const u8 insect = GetInsectMuseumRoomList(s_State.part)->rooms[s_State.pCurrent->m_Room]->ids[index];
            if (GetGardenPlus()->data.townData.museum.IsDonated(item::KIND_INSECT, insect)) {
                return MakeInsectItem(insect, 0);
            }
        } else {
            const u8 fish = GetFishMuseumRoomList(s_State.part)->rooms[s_State.pCurrent->m_Room]->ids[index];
            s32 fishIndex = 0;
            item::Kind kind = item::KIND_FISH;
            Func617740(&fishIndex, &kind, fish);
            if (GetGardenPlus()->data.townData.museum.IsDonated(kind, fishIndex)) {
                return Func616DB8(fish, 0);
            }
        }
    }
    return SvFgName::s_Empty;
}

// 0x002C4C44
oml::framework::Result AcInsectFishPlate::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C4C4C
oml::framework::Result AcInsectFishPlate::Initialize()
{
    m_Room = static_cast<u8>((m_Arg >> 4) & 0xF);
    if (s_State.part == -1) {
        s_State.part = (m_Arg >> 1) & 7;
    }
    s_State.isInsect = m_Arg & 1;
    SetIndexOnly(m_Arg);
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C4CB8
oml::framework::Result AcInsectFishPlate::Calc()
{
    switch (m_Step) {
    case STEP_OPEN_MENU:
        if (BsMenuMgr::Func6D40AC(s_State.isInsect ? BsMenuMgr::MENU_EXPLAIN_PLATE_INSECT
                                                   : BsMenuMgr::MENU_EXPLAIN_PLATE_FISH)) {
            SoundMgr::PlaySound(SE_SYS_PLATE_CALL);
            m_Step = STEP_MENU;
        }
        break;
    case STEP_MENU:
        if (BsMenuMgr::s_Unknown950D2C) {
            demo::EndTalk(this);
            m_Step = STEP_NONE;
            s_State.pCurrent = NULL;
        }
        break;
    case STEP_MESSAGE:
    case STEP_MESSAGE_END:
        if (script::Mgr::s_pInstance != NULL) {
            script::TalkSystem* talk = script::Mgr::s_pInstance->m_pTalk;
            if (talk != NULL) {
                if (m_Step == STEP_MESSAGE) {
                    if (talk->IsPageWait()) {
                        m_Step = STEP_MESSAGE_END;
                    }
                } else if (talk->IsFinished()) {
                    talk->ReleaseRecept();
                    demo::EndTalk(this);
                    m_Step = STEP_NONE;
                    s_State.pCurrent = NULL;
                }
            }
        }
        break;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C4DCC
oml::framework::Result AcInsectFishPlate::Finalize()
{
    s_State.pCurrent = NULL;
    s_State.part = -1;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C4DE8
void AcInsectFishPlate::vf_0x50(u8 message, netgame::PlayerNo)
{
    if (message != MESSAGE_TALK) {
        return;
    }
    s_State.pCurrent = this;
    const s32 num = GetItemNum();
    if (num == -1) {
        return;
    }
    for (s32 i = 0; i < num; i++) {
        if (!GetItem(i).IsEmpty()) {
            m_Step = STEP_OPEN_MENU;
            return;
        }
    }
    // nothing of the room is donated
    m_Step = STEP_MESSAGE;
    if (script::Mgr::s_pInstance == NULL) {
        return;
    }
    script::TalkSystem* talk = script::Mgr::s_pInstance->m_pTalk;
    if (talk == NULL) {
        return;
    }
    talk->SetRecept(this);
    SetFile("NPC_Obj_Common");
    SetNumberText(NPC_OBJ_COMMON_MUSEUM_PLATE_NO_DONATION);
    talk->Next(true);
}

// 0x002C5034 (deleting dtor)
// 0x00771DD8 (thunk)
// 0x00771DC0 (deleting thunk)
// 0x002C5050
AcInsectFishPlate::~AcInsectFishPlate()
{
    // (only the bases are destroyed)
}

// 0x0071F8F8
bool AcInsectFishPlate::vf_0x48(DemoActor*)
{
    return true;
}
