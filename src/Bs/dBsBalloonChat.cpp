#include "Npc/dNpcNetShareInfo.h"
#include "ssys/ma/dVec3.h"
#include "Player/dPlayerWork.h"
#include "event/event_Extern.h"
#include "Player/dPlayerApi.h"
#include "Bs/dBsBalloonChat.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Ac/dAcNpc.h"
#include "Ac/dAcNpcNmlView.h"
#include "Audio/bgm/dBgmMgr.h"
#include "Bs/dBsBalloonChatExtern.h"
#include "Bs/dBsCamera.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Bs/dBsGrowUpExtern.h"
#include "Bs/dBsMenuCatalog.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsTelopExtern.h"
#include "Bs/dBsTourMgr.h"
#include "Camera/dCameraBase.h"
#include "demo/demo_Api.h"
#include "field/dFdInfo.h"
#include "font/dMgr.h"
#include "g3d/dCamera.h"
#include "g3d/g3d_System.h"
#include "netgame/dGameGlobals.h"
#include "netgame/dNetGameMgr.h"
#include "netgame/dStateId.h"
#include "netgame/netgame_Api.h"
#include "nw/lyt/lyt_Pane.h"
#include "nw/lyt/lyt_Picture.h"
#include "nw/lyt/lyt_TextBox.h"
#include "Other/dFormatBuffer.h"
#include "Other/dMailLoadAdapt.h"
#include "Other/dPaneVisible.h"
#include "Other/dTourData.h"
#include "Other/dWorldCurve.h"
#include "script/dScriptExtern.h"
#include "script/dStrMgr.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordCPtrSv.h"
#include "script/dWordFix.h"
#include "script/dWordRes.h"
#include "sead/seadMathCalcCommon.h"
#include "sead/seadNew.h"
#include "sead/seadSafeStringBase.h"
#include "Sound/dSoundMgr.h"
#include "Sound/sound_Extern.h"
#include "ssys/ma/dAllocator.h"
#include "ssys/ma/dLoadSplit.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "ssys/ma/lyt/lyt_Api.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"
#include "time/time_Extern.h"
#include <math.h>

namespace {

const u32 CMD_CACHE_SIZE = 0x2400;
const u32 ITEM_CMD_CACHE_SIZE = 0x3000;
const u8 BALLOON_LAYER = 5;
const u8 ITEM_LAYER = 4;
const u8 OFF_SIGN_LAYER = 2;
const f32 STEREO_DISTANCE = 10.0f;

// the frames a text is shown
const s16 FRAMES_NPC = 60;
const s16 FRAMES_ITEM = 90;
const s16 FRAMES_CHAT = 110;
const s16 FRAMES_FRIEND = 150;
const s16 FRAMES_REPORT = 300;

// the texts of STR_Tour_GetReport
const u32 REPORT_ITEM = 0;
const u32 REPORT_NPC = 1;

// half of the upper screen
const f32 SCREEN_HALF_WIDTH = 200.0f;
const f32 SCREEN_HALF_HEIGHT = 120.0f;
// the balloons are this far over the position of their speakers
const f32 SPEAKER_HEIGHT = 64.0f;
// the z of the balloons
const f32 BALLOON_Z = -9.2f;
// the largest and the smallest scale
const f32 MAX_SCALE_RATE = 0.90625f;
const f32 MIN_SCALE = 0.59375f;
// the step of a frame
const f32 MOVE_STEP = 6.0f;
// the sound pan for a position of 1
const f32 SOUND_PAN = 0.005f;

// the stages with a curved world: the tours / the island
const u32 OUTDOOR_STAGE_KINDS = stage::KIND_WORLD_CURVE | stage::KIND_OUTDOOR | stage::KIND_KOTOBUKI | stage::KIND_TOUR;
const u32 ISLAND_STAGE_KINDS = stage::KIND_WORLD_CURVE | stage::KIND_OUTDOOR | stage::KIND_KOTOBUKI | stage::KIND_ISLAND;
// NetGameMgr::Mgr8B8::Player::flags: the player is a best friend already
const u8 PLAYER_FLAG_DONE = 1 << 3;

// the states of netgame for the balloons of the players
const u8 s_ChatStateIds[4] = {
    netgame::STATE_CHAT_FIRST + 0,
    netgame::STATE_CHAT_FIRST + 1,
    netgame::STATE_CHAT_FIRST + 2,
    netgame::STATE_CHAT_FIRST + 3,
};

typedef BsBalloonChat::ChatState ChatState;
typedef BsBalloonChat::StoredChatState StoredChatState;

// finds a villager
// (RTTI in the anonymous namespace of the original)
// vtable 0x00847388 (vptr 0x00847390), offset_to_top 0, 1 entries
class SearchNpcCB : public BsNpcMgr::NpcForeachFunction
{
public:
    explicit SearchNpcCB(s32 villager) : m_Villager(villager), m_pNpc(NULL) {}
    void Invoke(AcNpc* npc); // 0x00527060 slot 0x00

    s32 m_Villager;
    AcNpc* m_pNpc;
};

inline const nw::gfx::Camera* GetCameraNode(const BsCamera* camera)
{
    return nw::gfx::DynamicCast<nw::gfx::Camera>(camera->m_MainG3dCamera.m_pNode);
}

// the position of the world on the upper screen (the projection of the turned screen: x from its second row)
inline void Project(ssys::ma::Vec3* out, const nn::math::MTX44& projection)
{
    const f32 x = out->x;
    const f32 y = out->y;
    const f32 z = out->z;
    const f32 w = 1.0f / ((projection.m[3][1] * y + projection.m[3][2] * z) + (projection.m[3][3] + projection.m[3][0] * x));
    const f32 row0 = ((projection.m[0][3] + projection.m[0][0] * x) + (projection.m[0][1] * y + projection.m[0][2] * z)) * w;
    const f32 row1 = ((projection.m[1][3] + projection.m[1][0] * x) + (projection.m[1][1] * y + projection.m[1][2] * z)) * w;
    const f32 row2 = ((projection.m[2][3] + projection.m[2][0] * x) + (projection.m[2][1] * y + projection.m[2][2] * z)) * w;
    out->x = row1 * -SCREEN_HALF_WIDTH;
    out->y = row0 * SCREEN_HALF_HEIGHT;
    out->z = row2;
}

inline void SetPaneX(nw::lyt::Pane* pane, f32 x)
{
    ssys::ma::Vec3 translate = pane->m_Translate;
    translate.x = x;
    pane->SetTranslate(translate);
}

inline f32 Truncate(f32 value)
{
    return static_cast<f32>(static_cast<s32>(value));
}

// the name of a player
inline void SetPlayerName(script::IWord* out, s32 player)
{
    script::WordFix<9> name;
    Func56DE5C(&name, player);
    out->Copy(name);
}

// the height the balloons may use (less while other things are shown at the top)
inline f32 GetTopLimit()
{
    if (BsTimeBelWindow::IsMoneyShown() || (BsTimeBelWindow::s_State.isShown != 0 && BsTimeBelWindow::s_State.mode != 0)) {
        return 80.0f;
    }
    return 120.0f;
}

} // namespace

// 0x00847394
const u32 BsBalloonChat::s_ChatFrames = FRAMES_CHAT;

// the item balloon has another item
// 0x0094FD80 (name is ours)
bool g_BalloonItemChanged;
// the item comes from the pockets (NAME_ISLAND_TREASURE_HUNT)
// 0x0094FD81 (name is ours)
bool g_BalloonItemFromPocket;
// 0x0094FD84
BsBalloonChat* BsBalloonChat::s_pInstance = NULL;
// 0x0094FD88 (name is ours)
SvFgName g_BalloonItem;
// where the sign "Off" is
// 0x0094FD90 (name is ours)
s32 g_OffSignOffset[2] = {12, -8};
// the replies of the villagers by personality
// 0x0094FD98 (name is ours)
const char* g_ReplyFiles[8] = {"STR_Reply_BO", "STR_Reply_HA", "STR_Reply_KO", "STR_Reply_ZK",
                               "STR_Reply_FU", "STR_Reply_GE", "STR_Reply_OT", "STR_Reply_AN"};
// 0x0094FDB8 (name is ours)
const char* g_BalloonPlayerAnims[4] = {"chat_balloon_change_clr_1P.bclan", "chat_balloon_change_clr_2P.bclan",
                                       "chat_balloon_change_clr_3P.bclan", "chat_balloon_change_clr_4P.bclan"};
// 0x0094FDC8 (name is ours)
const char* g_BalloonNpcAnims[3] = {"chat_balloon_change_clr_M.bclan", "chat_balloon_change_clr_F.bclan",
                                    "chat_balloon_change_clr_S.bclan"};
// 0x0098B30C (name is ours)
ssys::ma::LoadSplit g_BalloonFile;
// the places of the speakers that are not there
// 0x0098B3F8 (name is ours)
ssys::ma::Vec3 g_BalloonDefaultPositions[4] = {
    ssys::ma::Vec3(0.0f, 0.0f, 0.0f),
    ssys::ma::Vec3(200.0f, -120.0f, 0.0f),
    ssys::ma::Vec3(-200.0f, 120.0f, 0.0f),
    ssys::ma::Vec3(200.0f, 120.0f, 0.0f),
};

// 0x00213E24 (name is ours)
void BsBalloonChat::Balloon::SetTarget(const ssys::ma::Vec3* position)
{
    f32 x = position->x;
    const f32 y = position->y;
    const f32 z = position->z;
    const f32 width = (m_NameWidth + m_MessageWidth - m_NameOffset) * m_Scale;
    if (width > 2.0f * SCREEN_HALF_WIDTH) {
        m_Scale = 2.0f * SCREEN_HALF_WIDTH / width * m_Scale;
        m_pPane->SetScale(nn::math::VEC2(m_Scale, m_Scale));
        x = 0.0f;
    }
    const f32 half = m_HalfWidth * m_Scale;
    if (x + half > SCREEN_HALF_WIDTH) {
        x = SCREEN_HALF_WIDTH - half;
    } else if (x - half < -SCREEN_HALF_WIDTH) {
        x = half + -SCREEN_HALF_WIDTH;
    }
    m_Target.x = x;
    m_Target.y = y;
    m_Target.z = z;
}

// 0x00213EEC (name is ours)
void BsBalloonChat::Balloon::Move()
{
    if (!m_IsPlaced) {
        m_Position.x = m_Target.x;
        m_Position.y = m_Target.y;
        m_Position.z = m_Target.z;
        m_IsPlaced = true;
    } else {
        const f32 dx = m_Position.x - m_Target.x;
        const f32 dy = m_Position.y - m_Target.y;
        const f32 distance = std::sqrt(dx * dx + dy * dy);
        if (distance < MOVE_STEP) {
            m_Position.x = m_Target.x;
            m_Position.y = m_Target.y;
            m_Position.z = m_Target.z;
        } else {
            const f32 rate = MOVE_STEP / distance;
            const ssys::ma::Vec3 step((m_Target.x - m_Position.x) * rate, (m_Target.y - m_Position.y) * rate,
                                      (m_Target.z - m_Position.z) * rate);
            m_Position.x += step.x;
            m_Position.y += step.y;
            m_Position.z += step.z;
        }
    }
    m_pPane->SetTranslate(ssys::ma::Vec3(m_Position.x - Truncate(m_Offset.x * m_Scale),
                                         m_Position.y - Truncate(m_Offset.y * m_Scale),
                                         m_Position.z - Truncate(m_Offset.z * m_Scale)));
}

// 0x00215670 (name is ours)
void BsBalloonChat::UpdateFriend()
{
    if (!netgame::IsConnectedBestFriend()) {
        return;
    }
    Balloon* balloon = &m_Balloons[BALLOON_FRIEND];
    if (balloon->m_IsActive) {
        return;
    }
    netgame::NetGameMgr::BestFriendMgr::Message message;
    if (!netgame::NetGameMgr::s_pInstance->PopBestFriendMessage(&message)) {
        return;
    }
    {
        script::WordFix<9> name;
        MakePlayerName(&name, message.player.playerName, message.player.gender & 1);
        static_cast<script::IWord&>(balloon->m_Name).Copy(name);
    }
    {
        const script::WordCPtrSv text(message.text, 33);
        static_cast<script::IWord&>(balloon->m_Message).Copy(text);
    }
    balloon->Request(message.isNotification ? KIND_TO_FRIENDS : KIND_TO_FRIEND, -1, &m_FriendAnim, FRAMES_FRIEND);
}

// 0x002170D8 slot 0x24
oml::framework::Result BsBalloonChat::Calc()
{
    UpdateFriend();
    if (netgame::IsMultiPlayer()) {
        // the states of the other players
        for (s32 i = 0; i < 4; i++) {
            if (netgame::GetMyPlayerNo() == i) {
                continue;
            }
            const StoredChatState* state = static_cast<const StoredChatState*>(netgame::GetState(s_ChatStateIds[i]));
            if (!time::SvTimeIsValid(&state->time) || Func316C28(&state->time) >= 1) {
                continue;
            }
            const bool isOff = (state->playerFlags & (1 << netgame::GetMyPlayerNo())) != 0;
            const u8 bit = 1 << (i + 4);
            if (isOff) {
                netgame::g_PlayerFlags = bit | netgame::g_PlayerFlags;
            } else {
                netgame::g_PlayerFlags = netgame::g_PlayerFlags & ~bit;
            }
            if (m_pOffSigns != NULL) {
                OffSign* sign = static_cast<u32>(i) < m_OffSignNum ? &m_pOffSigns[i] : m_pOffSigns;
                sign->m_Player = i;
                sign->SetFlag(OffSign::FLAG_OFF_BY_PLAYER, isOff);
            }
            Balloon* balloon = &m_Balloons[i];
            if (state->kind == KIND_CHAT_FLAGS) {
                balloon->m_ReceivedTime.value = state->time.value;
                continue;
            }
            // (only a newer one)
            if (time::SvTimeIsValid(&balloon->m_ReceivedTime) && Func75A62C(&balloon->m_ReceivedTime, &state->time) <= 0) {
                continue;
            }
            char16 text[65];
            script::WordPtrSv word(text, 65);
            state->CopyText(&word);
            if (SvIsAnyPlayerSaveNo(SvGetPlayerSaveNo(static_cast<netgame::PlayerNo>(i))) &&
                Receive(text, i, state->kind, state->value)) {
                balloon->m_ReceivedTime.value = state->time.value;
            }
        }
    }
    if (m_pOffSigns != NULL) {
        for (u32 i = 0; i != m_OffSignNum; i++) {
            OffSign* sign = &m_pOffSigns[i];
            sign->Update();
            if (sign->m_pAnim != NULL && sign->m_pAnim->IsDone()) {
                sign->m_Layout.UnbindAnimation(sign->m_pAnim);
                sign->m_pAnim = NULL;
            }
            if (sign->m_pAnim == NULL) {
                if (sign->m_Flags & OffSign::FLAG_IN_VIEW) {
                    if (!(sign->m_Flags & OffSign::FLAG_IS_IN)) {
                        sign->m_pAnim = &sign->m_InAnim;
                        sign->m_Layout.BindAnimation(&sign->m_InAnim);
                        sign->m_InAnim.SetFrame(0.0f);
                        sign->m_Flags |= OffSign::FLAG_IS_IN;
                    }
                } else if (sign->m_Flags & OffSign::FLAG_IS_IN) {
                    sign->m_pAnim = &sign->m_OutAnim;
                    sign->m_Layout.BindAnimation(&sign->m_OutAnim);
                    sign->m_OutAnim.SetFrame(0.0f);
                    sign->m_Flags &= ~OffSign::FLAG_IS_IN;
                }
            }
            sign->SetFlag(OffSign::FLAG_DRAW, (sign->m_Flags & OffSign::FLAG_IN_VIEW) != 0);
            if (sign->m_pAnim != NULL) {
                sign->m_Flags |= OffSign::FLAG_DRAW;
                sign->m_pAnim->IncreaseFrame();
            }
        }
    }
    UpdateItem();
    if (BsCamera::s_pInstance == NULL) {
        return oml::framework::RESULT_SUCCESS;
    }
    // the item balloon starts when the one of the player is gone
    if (!m_Balloons[0].m_IsActive && m_IsItemShown && m_ItemFunc == NULL) {
        MoveItemBalloon();
        m_ItemFunc = &BsBalloonChat::UpdateItemIn;
    }
    Balloon* first = NULL;
    for (s32 i = 0; i < BALLOON_NUM; i++) {
        if (i == 0 && m_ItemFunc != NULL) {
            (this->*m_ItemFunc)();
            continue;
        }
        Balloon* balloon = &m_Balloons[i];
        balloon->Update();
        if (balloon->m_IsActive) {
            first = first == NULL ? balloon : first->Insert(balloon);
        }
    }
    for (Balloon* balloon = first; balloon != NULL; balloon = balloon->m_pNext) {
        balloon->MakeRoom(NULL);
    }
    for (Balloon* balloon = first; balloon != NULL; balloon = balloon->m_pNext) {
        balloon->Move();
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00217618 (name is ours)
void BsBalloonChat::UpdateItemIn()
{
    if (m_ItemInAnim.IsDone()) {
        m_ItemLayout.UnbindAnimation(&m_ItemInAnim);
        m_ItemFunc = &BsBalloonChat::UpdateItemShow;
    } else {
        m_ItemInAnim.IncreaseFrame();
    }
    MoveItemBalloon();
}

// 0x0021808C (name is ours)
void BsBalloonChat::UpdateItemShow()
{
    if (!m_IsItemShown || g_BalloonItem.IsEmpty()) {
        m_IsItemShown = false;
        m_ItemLayout.BindAnimation(&m_ItemOutAnim);
        m_ItemOutAnim.SetFrame(0.0f);
        m_ItemFunc = &BsBalloonChat::UpdateItemOut;
    }
    MoveItemBalloon();
}

// 0x00217E60 (name is ours)
void BsBalloonChat::UpdateItemOut()
{
    if (m_ItemOutAnim.IsDone()) {
        m_ItemLayout.UnbindAnimation(&m_ItemOutAnim);
        m_ItemFunc = NULL;
    } else {
        m_ItemOutAnim.IncreaseFrame();
    }
    MoveItemBalloon();
}

// 0x00214110 (name is ours)
BsBalloonChat::Balloon* BsBalloonChat::Balloon::Insert(Balloon* balloon)
{
    if (m_Target.y < balloon->m_Target.y) {
        balloon->m_pNext = this;
        if (m_pPrev != NULL) {
            m_pPrev->m_pNext = balloon;
            balloon->m_pPrev = m_pPrev;
        }
        m_pPrev = balloon;
        return balloon;
    }
    if (m_pNext == NULL) {
        m_pNext = balloon;
    } else {
        balloon = m_pNext->Insert(balloon);
        m_pNext = balloon;
    }
    balloon->m_pPrev = this;
    return this;
}

inline void BsBalloonChat::Balloon::SetupText()
{
    m_MessageRender.SetText(&m_ShownMessage);
    m_MessageRender.CommitText();
    SetupMessage();
    m_Offset.x = m_Center.x;
    m_Offset.y = m_Center.y;
    m_Offset.z = m_Center.z;
    const f32 nameWidth = m_NameWidth - m_NameOffset;
    m_HalfWidth = (m_MessageWidth + m_NameWidth - m_NameOffset) * 0.5f;
    m_Offset.x = m_Offset.x - nameWidth + m_HalfWidth;
}

inline void BsBalloonChat::Balloon::PlaySound()
{
    // (the original reads the sounds of the players from 0x00847218 and 0x00847228)
    static const u32 s_ChatSounds[4] = {SE_SYS_BALLOON_PLY_0, SE_SYS_BALLOON_PLY_1, SE_SYS_BALLOON_PLY_2, SE_SYS_BALLOON_PLY_3};
    static const u32 s_TimerSounds[4] = {SE_SYS_BALLOON_TIMER_REPORT_0, SE_SYS_BALLOON_TIMER_REPORT_1,
                                         SE_SYS_BALLOON_TIMER_REPORT_2, SE_SYS_BALLOON_TIMER_REPORT_3};
    u32 sound = 0;
    if (m_Kind == KIND_PLAYER) {
        sound = s_ChatSounds[m_Speaker];
    } else if (m_Kind == KIND_VILLAGER || m_Kind == KIND_SPECIAL_NPC) {
        sound = SE_SYS_BALLOON_NPC;
    } else if (m_Kind == KIND_FRIEND_REGIST || m_Kind == KIND_TO_FRIEND || m_Kind == KIND_TO_FRIENDS) {
        sound = SE_SYS_BALLOON_SHOUT;
    } else if (m_Kind == KIND_ITEM || m_Kind == KIND_NPC_REPORT) {
        sound = SE_SYS_BALLOON_ITEM_GET;
    } else if (m_Kind == KIND_TIMER) {
        sound = s_TimerSounds[m_Speaker];
    } else if (m_Kind == KIND_REPORT) {
        sound = SE_SYS_BALLOON_TASK_DONE;
    }
    SoundMgr::PlaySound(static_cast<SeID>(sound), m_Position.x * SOUND_PAN);
}

// 0x0021418C (name is ours)
void BsBalloonChat::Balloon::StateStart()
{
    m_NameRender.CommitText();
    SetupName();
    m_IsPlaced = false;
    m_Layout.BindAnimation(m_pColorAnim);
    m_pColorAnim->SetFrame(0.0f);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(m_pColorAnim);
    m_IsRequested = false;
    m_Layout.BindAnimation(&m_InAnim);
    m_InAnim.SetFrame(0.0f);
    m_Frames = m_RequestFrames;
    static_cast<script::IWord&>(m_ShownMessage).Copy(m_Message);
    // the texts of unknown players are checked first
    if (netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH && m_Speaker != -1 &&
        netgame::GetMyPlayerNo() != m_Speaker && m_Kind != KIND_ITEM) {
        m_TextCheck.Start(&m_ShownMessage);
        m_StateFunc = &Balloon::StateCheck;
        return;
    }
    SetupText();
    m_WasShown = false;
    if (IsHidden()) {
        m_IsShown = false;
        m_StateFunc = &Balloon::StateShow;
        return;
    }
    PlaySound();
    m_StateFunc = &Balloon::StateIn;
}

// 0x002143D0 (name is ours)
void BsBalloonChat::Balloon::StateCheck()
{
    if (!m_TextCheck.IsDone()) {
        return;
    }
    if (m_IsRequested) {
        m_StateFunc = &Balloon::StateStart;
        return;
    }
    SetupText();
    if (IsHidden()) {
        m_IsShown = false;
        m_StateFunc = &Balloon::StateShow;
        return;
    }
    PlaySound();
    m_StateFunc = &Balloon::StateIn;
}

// 0x00214554 (name is ours)
void BsBalloonChat::Balloon::StateShow()
{
    bool isOut = false;
    if (!m_IsShown && !IsHidden()) {
        if (!m_InAnim.m_IsBound) {
            m_Layout.BindAnimation(&m_InAnim);
            m_InAnim.SetFrame(0.0f);
        }
        m_StateFunc = &Balloon::StateIn;
        return;
    }
    if (m_IsShown && IsHidden()) {
        isOut = true;
    }
    if (!isOut) {
        if (m_Frames > 0) {
            m_Frames--;
        }
        // (a new text replaces the shown one, not those of the best friends)
        if (m_Frames != 0 && (!m_IsRequested || m_Kind == KIND_TO_FRIEND || m_Kind == KIND_TO_FRIENDS)) {
            return;
        }
    }
    if (isOut || m_IsShown) {
        m_Layout.BindAnimation(&m_OutAnim);
        m_OutAnim.SetFrame(0.0f);
        m_StateFunc = &Balloon::StateOut;
        return;
    }
    if ((m_Kind == KIND_TO_FRIEND || m_Kind == KIND_TO_FRIENDS) && !m_WasShown) {
        netgame::NetGameMgr::s_pInstance->m_BestFriendMgr.m_IsHistoryCut = true;
    }
    m_StateFunc = &Balloon::StateStart;
    if (!m_IsRequested) {
        m_IsActive = false;
    }
}

// 0x00214040 (name is ours)
void BsBalloonChat::Balloon::StateIn()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim);
        m_IsShown = true;
        m_StateFunc = &Balloon::StateShow;
        m_WasShown = true;
        return;
    }
    m_InAnim.IncreaseFrame();
}

// 0x00214094 (name is ours)
void BsBalloonChat::Balloon::StateOut()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim);
        m_StateFunc = &Balloon::StateStart;
        if (!m_IsRequested) {
            m_IsActive = false;
        } else if (IsHidden()) {
            m_IsShown = false;
            m_StateFunc = &Balloon::StateShow;
        }
        return;
    }
    m_OutAnim.IncreaseFrame();
}

// 0x002146B8 (name is ours)
void BsBalloonChat::Balloon::Update()
{
    if (!m_IsActive) {
        return;
    }
    (this->*m_StateFunc)();
    m_pNext = NULL;
    m_pPrev = NULL;

    // the speaker (NULL: position is already on the screen)
    const ssys::ma::Vec3* speaker = NULL;
    ssys::ma::Vec3 position;
    f32 z = 0.0f;
    f32 distance = 0.0f;
    switch (m_Kind) {
    case KIND_VILLAGER: {
        if (BsNpcMgr::s_pInstance != NULL) {
            SearchNpcCB search(m_Speaker);
            BsNpcMgr::s_pInstance->ForeachImpl(search);
            if (search.m_pNpc != NULL) {
                speaker = static_cast<const ssys::ma::Vec3*>(&search.m_pNpc->m_Position);
            }
        }
        if (speaker == NULL) {
            position = g_BalloonDefaultPositions[1];
        }
        z = BALLOON_Z;
        distance = 200.0f;
        break;
    }
    case KIND_SPECIAL_NPC: {
        if (BsNpcMgr::s_pInstance != NULL) {
            const u16 index = static_cast<u16>(m_Speaker);
            if (g_UnknownA8513C.entries != NULL && index < 72) {
                UnknownA8513C::Entry* entry = &g_UnknownA8513C.entries[index];
                // (the model has three characters)
                entry->model[3] = 0;
                AcNpc* npc = BsNpcMgr::s_pInstance->FindNpcByModel(entry->model);
                if (npc != NULL) {
                    speaker = static_cast<const ssys::ma::Vec3*>(&npc->m_Position);
                }
            }
        }
        if (speaker == NULL) {
            position = g_BalloonDefaultPositions[1];
        }
        z = BALLOON_Z;
        distance = 200.0f;
        break;
    }
    case KIND_TO_FRIEND:
    case KIND_TO_FRIENDS:
        position.x = 0.0f;
        position.y = 80.0f;
        position.z = BALLOON_Z;
        m_Scale = MAX_SCALE_RATE;
        m_pPane->SetScale(nn::math::VEC2(MAX_SCALE_RATE, MAX_SCALE_RATE));
        break;
    default:
        if (PlayerIsShown(m_Speaker & 0xFF)) {
            speaker = PlayerGetMapPosition(static_cast<netgame::PlayerNo>(m_Speaker & 0xFF), true);
        } else {
            s32 player = m_Speaker;
            if (player == 0) {
                player = netgame::GetMyPlayerNo();
            }
            distance = 200.0f;
            position = g_BalloonDefaultPositions[player];
        }
        z = BALLOON_Z;
        break;
    }

    const BsCamera* camera = BsCamera::s_pInstance;
    if (speaker != NULL) {
        const nn::math::MTX34 view = GetCameraNode(camera)->m_ViewMatrix;
        const nn::math::MTX44& projection = GetCameraNode(camera)->m_ProjectionMatrix;
        ssys::ma::Vec3 place;
        if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) ||
            stage::IsKind(static_cast<stage::Kind>(OUTDOOR_STAGE_KINDS), stage::GetCurrent())) {
            // a speaker behind the edge of the curved world counts as standing there
            ssys::ma::Vec3 eye = camera->m_pCamera->m_Eye;
            eye.x = speaker->x;
            Func52E6E4(&place, &eye);
            if (eye.z < place.z) {
                place.z = speaker->z;
            } else if (speaker->z >= place.z) {
                place.z = speaker->z;
            }
            place.y = FdInfo::GetHeightOrBgHeight(place, FIELD_NAME_CURRENT) + SPEAKER_HEIGHT;
        } else {
            place.x = speaker->x;
            place.y = speaker->y;
            place.z = speaker->z;
            place.y += SPEAKER_HEIGHT;
        }
        const ssys::ma::Vec3& target = camera->m_pCamera->m_Target;
        const f32 dx = target.x - place.x;
        const f32 dz = target.z - place.z;
        distance = std::sqrt(dx * dx + dz * dz);
        GetWorldCurvePositionFromCamera(&position, place);
        sead::Vector3CalcCtr<f32>::mul(position, view, position);
        position.z = position.z <= 0.0f ? position.z : 0.0f;
        Project(&position, projection);
    }
    if (m_Kind != KIND_TO_FRIEND && m_Kind != KIND_TO_FRIENDS) {
        // a far speaker has a smaller balloon
        f32 rate = 1.0f + (100.0f - distance) * (1.0f / 300.0f);
        if (rate < 0.0f) {
            rate = 0.0f;
        } else if (rate > MAX_SCALE_RATE) {
            rate = MAX_SCALE_RATE;
        }
        m_Scale = MIN_SCALE + rate * (1.0f - MIN_SCALE);
        m_pPane->SetScale(nn::math::VEC2(m_Scale, m_Scale));
        position.z = z;
    }
    SetTarget(&position);
}

// 0x00214C3C (name is ours)
void BsBalloonChat::Balloon::SetupMessage()
{
    const f32 width = m_MessageRender.MeasureWidth();
    m_pMessageBox->m_Size = nw::lyt::Size(width, m_pMessageBox->m_Size.height);
    SetFlagVisible(m_pFriendIcon, m_Kind == KIND_TO_FRIEND);
    SetFlagVisible(m_pFriendsIcon, m_Kind == KIND_TO_FRIENDS);
    ssys::ma::Vec3 translate = m_pMessageBox->m_Translate;
    translate.x = m_MessageX;
    f32 middle;
    if (m_Kind == KIND_TO_FRIEND || m_Kind == KIND_TO_FRIENDS) {
        // (room for the icon)
        translate.x += 32.0f;
        middle = width + -6.0f + 32.0f;
    } else if (m_Kind == KIND_FRIEND_REGIST) {
        middle = width + -6.0f;
    } else {
        middle = width + -11.0f;
    }
    if (middle < 0.0f) {
        middle = 0.0f;
    }
    middle = Truncate(middle);
    m_pMessageBox->SetTranslate(translate);
    m_pMessageMiddle->m_Size.width = middle;
    SetPaneX(m_pMessageRight, middle);
    m_MessageWidth = middle + 32.0f;
    m_MessageHeight = 16.0f;
}

// 0x00214DB8 (name is ours)
bool BsBalloonChat::Balloon::MakeRoom(Balloon* lower)
{
    const f32 half = m_HalfWidth * m_Scale;
    const f32 top = m_NameHeight * m_Scale;
    const f32 bottom = m_MessageHeight * m_Scale;
    const f32 width = half + half;
    if (lower != NULL) {
        m_Target.y = lower->m_Target.y + bottom + lower->m_NameHeight * lower->m_Scale;
        if (m_pPrev != NULL) {
            if (m_Target.y + top > m_pPrev->m_Target.y - m_pPrev->m_MessageHeight * m_pPrev->m_Scale &&
                !m_pPrev->MakeRoom(this)) {
                m_Target.y = m_pPrev->m_Target.y - m_pPrev->m_MessageHeight * m_pPrev->m_Scale - top;
                return false;
            }
            return true;
        }
        const f32 limit = GetTopLimit() - top;
        if (m_Target.y > limit) {
            m_Target.y = limit;
            return false;
        }
        return true;
    }

    // the part at the lower left that the others need
    f32 usedWidth = 0.0f;
    f32 usedHeight = 0.0f;
    if (BsTimeBelWindow::s_State.isShown != 0 && BsTimeBelWindow::s_State.mode == 0) {
        usedWidth = 120.0f;
        usedHeight = 64.0f;
    }
    if (m_Target.y > 0.0f) {
        const f32 limit = GetTopLimit() - top;
        m_Target.y = m_Target.y < limit ? m_Target.y : limit;
    } else {
        f32 min = -SCREEN_HALF_HEIGHT;
        if (2.0f * SCREEN_HALF_WIDTH - usedWidth < width) {
            min = usedHeight + min;
        }
        min = bottom + min;
        m_Target.y = m_Target.y <= min ? min : m_Target.y;
        if (usedWidth != 0.0f && usedHeight - SCREEN_HALF_HEIGHT > m_Target.y - bottom) {
            const f32 minX = usedWidth + (half - SCREEN_HALF_WIDTH);
            m_Target.x = m_Target.x <= minX ? minX : m_Target.x;
        }
    }
    if (m_pPrev != NULL) {
        f32 min = -SCREEN_HALF_HEIGHT;
        if (width > 2.0f * SCREEN_HALF_WIDTH - usedWidth) {
            min = usedHeight + min;
        }
        min = min + bottom;
        const f32 above = m_pPrev->m_Target.y - m_pPrev->m_MessageHeight * m_pPrev->m_Scale;
        if (above < m_Target.y + top) {
            // both give way
            const f32 y = m_Target.y - (m_Target.y + top - above) * 0.5f;
            m_Target.y = y < min ? min : y;
            if (!m_pPrev->MakeRoom(this)) {
                m_Target.y = m_pPrev->m_Target.y - m_pPrev->m_MessageHeight * m_pPrev->m_Scale - top;
            }
        }
    }
    return true;
}

// 0x00215094 (name is ours)
void BsBalloonChat::Balloon::SetupName()
{
    const f32 width = m_NameRender.MeasureWidth();
    m_pNameBox->m_Size = nw::lyt::Size(width, m_pNameBox->m_Size.height);
    const f32 middle = Truncate(width + -8.0f);
    const f32 left = Truncate(-7.0f - middle - 16.0f);
    m_NameWidth = 8.0f - left;
    m_NameHeight = 22.0f;
    ssys::ma::Vec3 translate = m_pNameLeft->m_Translate;
    translate.x = left;
    m_pNameLeft->SetTranslate(translate);
    translate.x += 6.0f;
    m_pNameBox->SetTranslate(translate);
    m_pNameMiddle->m_Size.width = middle;
    SetPaneX(m_pNameRight, middle - 1.0f);
}

// 0x003082A4
BsBalloonChat::Balloon::~Balloon()
{
    // (only the members are destroyed)
}

// 0x002151A0
BsBalloonChat::Balloon::Balloon()
    : m_Message(m_MessageBuffer, 65), m_ShownMessage(m_ShownMessageBuffer, 65), m_Name(m_NameBuffer, 9),
      m_MessageRender(65), m_NameRender(9), m_StateFunc(&Balloon::StateStart)
{
}

inline void BsBalloonChat::SendState(u32 player, const script::IWord* text, u8 kind, u32 value)
{
    if (netgame::IsMultiPlayer()) {
        ChatState state;
        state.text = text;
        state.kind = kind;
        state.value = value;
        netgame::UpdateState(s_ChatStateIds[player], &state, true);
    }
}

// 0x00215248 (name is ours)
void BsBalloonChat::ShowFriendChat(const script::IWord* text, bool isToFriend)
{
    Balloon* balloon = &m_Balloons[BALLOON_FRIEND];
    if (balloon->m_IsActive) {
        balloon->m_Frames = 0;
        balloon->m_IsRequested = false;
    }
    SetPlayerName(&balloon->m_Name, netgame::PLAYER_NO_MY_NO);
    static_cast<script::IWord&>(balloon->m_Message).Copy(*text);
    balloon->Request(isToFriend ? KIND_TO_FRIEND : KIND_TO_FRIENDS, -1, &m_FriendAnim, FRAMES_FRIEND);
}

// 0x00215330 (name is ours)
bool BsBalloonChat::ShowTimer(const script::IWord* text)
{
    const s32 player = netgame::GetMyPlayerNo();
    Balloon* balloon = &m_Balloons[0];
    if (balloon->m_IsActive) {
        balloon->m_Frames = 0;
        balloon->m_IsRequested = false;
    }
    SetPlayerName(&balloon->m_Name, netgame::PLAYER_NO_MY_NO);
    static_cast<script::IWord&>(balloon->m_Message).Copy(*text);
    balloon->Request(KIND_TIMER, player, &m_PlayerAnims[player], FRAMES_REPORT);
    // (the value is not set in the original)
    SendState(player, text, KIND_TIMER, 0);
    return true;
}

// 0x00215444 (name is ours)
bool BsBalloonChat::IsHidden()
{
    if (stage::IsKind(stage::KIND_SCREEN, stage::GetCurrent()) || g_pUnknown951068 != NULL ||
        BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_QR_ENCODER) || audio::bgm::IsSubActive() || NpcNetShareInfo::GetInstance()->IsOwnPlayerUnk34Set() ||
        g3d::IsRendering() == true) {
        return true;
    }
    return BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_AUDIO_PLAYER) || BsMenuMgr::IsMenuOpen(BsMenuMgr::MENU_EDIT) ||
           BsMenuCatalog::s_Param.isBgChanged || stage::GetCurrent() == stage::NAME_PHOTO_BOX || g_Unknown950D90 != 0;
}

// 0x00215508 (name is ours)
bool BsBalloonChat::ShowFriendRegist(s32 other)
{
    const s32 player = netgame::GetMyPlayerNo();
    Balloon* balloon = &m_Balloons[0];
    script::UiMgr::s_pInstance->Begin(NULL);
    {
        script::WordFix<9> name;
        Func56DE5C(&name, other);
        script::UiMgr::s_pInstance->GetPhrase()->SetWord2B4(name, 0);
    }
    script::UiMgr::s_pInstance->ReadWord(&balloon->m_Message, "SYS_2D_UI", SYS_2D_UI_BALLOON_FRIEND_REGIST, 0);
    script::UiMgr::s_pInstance->End(NULL);
    SetPlayerName(&balloon->m_Name, player);
    balloon->Request(KIND_FRIEND_REGIST, player, &m_FriendRegistAnim, FRAMES_CHAT);
    SendState(player, NULL, KIND_FRIEND_REGIST, other);
    m_IsItemShown = false;
    return true;
}

// 0x002157A8 (name is ours)
bool BsBalloonChat::ShowItemReport(const SvFgName* item)
{
    const s32 player = netgame::GetMyPlayerNo();
    Balloon* balloon = &m_Balloons[0];
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->GetPhrase()->SetWord2C0(item->GetName(NULL), 0);
    script::UiMgr::s_pInstance->ReadWord(&balloon->m_Message, "STR_Tour_GetReport", REPORT_ITEM, 0);
    script::UiMgr::s_pInstance->End(NULL);
    SetPlayerName(&balloon->m_Name, player);
    balloon->Request(KIND_ITEM, player, &m_PlayerAnims[player], FRAMES_ITEM);
    SendState(player, NULL, KIND_ITEM, *reinterpret_cast<const u32*>(item));
    m_IsItemShown = false;
    return true;
}

// 0x00215928 (name is ours)
bool BsBalloonChat::Receive(const char16* text, u8 player, u8 kind, u32 value)
{
    if (netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH && !(netgame::g_PlayerFlags & (1 << player))) {
        return true;
    }
    Balloon* balloon = &m_Balloons[player];
    if (player == 0) {
        // (the first balloon is the one of the own player)
        balloon = &m_Balloons[netgame::GetMyPlayerNo()];
    }
    switch (kind) {
    case KIND_ITEM: {
        const SvFgName item(value);
        script::UiMgr::s_pInstance->Begin(NULL);
        script::UiMgr::s_pInstance->GetPhrase()->SetWord2C0(item.GetName(NULL), 0);
        script::UiMgr::s_pInstance->ReadWord(&balloon->m_Message, "STR_Tour_GetReport", REPORT_ITEM, 0);
        script::UiMgr::s_pInstance->End(NULL);
        break;
    }
    case KIND_NPC_REPORT: {
        const u16 npcId = value;
        script::UiMgr::s_pInstance->Begin(NULL);
        {
            script::WordFix<9> name;
            Func56E35C(&name, &npcId);
            script::UiMgr::s_pInstance->GetPhrase()->SetWord2B8(name, 0);
        }
        script::UiMgr::s_pInstance->ReadWord(&balloon->m_Message, "STR_Tour_GetReport", REPORT_NPC, 0);
        script::UiMgr::s_pInstance->End(NULL);
        break;
    }
    case KIND_FRIEND_REGIST: {
        const s32 myPlayer = netgame::GetMyPlayerNo();
        const netgame::NetGameMgr* mgr = netgame::NetGameMgr::s_pInstance;
        if (mgr == NULL) {
            return false;
        }
        // (only for the player that is the new best friend, when the profile is there)
        if (myPlayer != static_cast<u8>(value) ||
            (mgr->m_Mgr8B8.m_Players[player].flags & PLAYER_FLAG_DONE) != 0) {
            return false;
        }
        script::UiMgr::s_pInstance->Begin(NULL);
        {
            script::WordFix<9> name;
            Func56DE5C(&name, myPlayer);
            script::UiMgr::s_pInstance->GetPhrase()->SetWord2B4(name, 0);
        }
        script::UiMgr::s_pInstance->ReadWord(&balloon->m_Message, "SYS_2D_UI", SYS_2D_UI_BALLOON_FRIEND_REGIST, 0);
        script::UiMgr::s_pInstance->End(NULL);
        break;
    }
    case KIND_REPORT:
        script::StrMgr::s_pInstance->GetString(&balloon->m_Message, "STR_Tour_GetReport", value);
        break;
    default: {
        const script::WordCPtr word(text, 65);
        static_cast<script::IWord&>(balloon->m_Message).Copy(word);
        break;
    }
    }
    SetPlayerName(&balloon->m_Name, player);
    if (kind == KIND_FRIEND_REGIST) {
        balloon->Request(KIND_FRIEND_REGIST, player, &m_FriendRegistAnim, FRAMES_CHAT);
        return true;
    }
    s16 frames;
    if (kind == KIND_ITEM || kind == KIND_NPC_REPORT) {
        frames = FRAMES_ITEM;
    } else if (kind == KIND_TIMER) {
        frames = FRAMES_REPORT;
    } else {
        frames = FRAMES_CHAT;
    }
    balloon->Request(kind, player, &m_PlayerAnims[player], frames);
    return true;
}

// 0x00215D14 (name is ours)
void BsBalloonChat::ShowVillager(s32 villager, s32 reply)
{
    SvGardenPlus* plus = GetGardenPlus();
    const void* npc = event::Func300928(plus->data.npcData.villagers.npcs, villager);
    if (npc == NULL) {
        return;
    }
    if (reply == -1) {
        reply = GetRandom(3);
    }
    Balloon* balloon = &m_Balloons[BALLOON_NPC];
    const s32 personality = Func2FE510(npc);
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&balloon->m_Message, g_ReplyFiles[personality], reply, 0);
    script::UiMgr::s_pInstance->End(NULL);
    {
        script::WordFix<9> name;
        Func56E310(&name, npc);
        static_cast<script::IWord&>(balloon->m_Name).Copy(name);
    }
    // (the first four personalities are those of the male villagers)
    balloon->Request(KIND_VILLAGER, villager, personality < 4 ? &m_NpcAnims[0] : &m_NpcAnims[1], FRAMES_NPC);
}

inline bool BsBalloonChat::ShowReport(u32 index)
{
    const s32 player = netgame::GetMyPlayerNo();
    Balloon* balloon = &m_Balloons[0];
    SetPlayerName(&balloon->m_Name, netgame::PLAYER_NO_MY_NO);
    script::StrMgr::s_pInstance->GetString(&balloon->m_Message, "STR_Tour_GetReport", index);
    balloon->Request(KIND_REPORT, player, &m_PlayerAnims[player], FRAMES_REPORT);
    SendState(player, NULL, KIND_REPORT, index);
    return true;
}

// 0x00215E4C (name is ours)
bool BsBalloonChat::ShowReport2()
{
    return ShowReport(2);
}

// 0x00215F64 (name is ours)
void BsBalloonChat::UpdateItem()
{
    if (g_BalloonItemFromPocket) {
        // the first item of the pockets
        if (PlayerGetOwnSvPlayer() == NULL) {
            return;
        }
        const SvFgName item(*PlayerGetOwnSvPlayer()->inventory.GetItem(0, NULL));
        if (m_ItemFunc != NULL) {
            if (g_BalloonItem.IsEmpty() || m_Balloons[0].m_IsActive ||
                demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false)) {
                m_IsItemShown = false;
                return;
            }
        } else {
            if (item.IsEmpty() || m_Balloons[0].m_IsActive || demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false)) {
                m_IsItemShown = false;
                return;
            }
            if (g_BalloonItem.GetFgNameId() == item.GetFgNameId()) {
                m_IsItemShown = true;
            } else {
                m_IsItemShown = false;
                g_BalloonItem = item;
                g_BalloonItemChanged = true;
            }
        }
    }
    if (g_BalloonItemChanged) {
        m_ItemRender.SetText(&static_cast<const script::IWord&>(script::WordFix<33>(g_BalloonItem, NULL)));
        m_ItemRender.CommitText();
        f32 width = m_ItemRender.MeasureWidth() - 28.0f;
        if (width < 15.2f) {
            width = 15.2f;
        }
        m_pItemMiddle->m_Size.width = width;
        SetPaneX(m_pItemLeft, -(width * 0.5f));
        SetPaneX(m_pItemRight, width * 0.5f);
        if (!m_IsItemShown) {
            m_IsItemShown = true;
            m_ItemLayout.BindAnimation(&m_ItemInAnim);
            m_ItemInAnim.SetFrame(0.0f);
            // (the item goes before the text of the player)
            if (m_Balloons[0].m_IsActive) {
                m_Balloons[0].m_Frames = 0;
                m_Balloons[0].m_IsRequested = false;
            }
        }
        g_BalloonItemChanged = false;
        return;
    }
    if (g_BalloonItem.IsEmpty()) {
        m_IsItemShown = false;
        return;
    }
    if (m_Balloons[0].m_IsActive || m_ItemFunc != NULL) {
        return;
    }
    m_IsItemShown = true;
    m_ItemLayout.BindAnimation(&m_ItemInAnim);
    m_ItemInAnim.SetFrame(0.0f);
}

// 0x0021626C (name is ours)
void BsBalloonChat::SetupItemBalloon()
{
    m_ItemLayout.SetArcResAccReader(&m_Reader);
    g_FormatBuffer.format("%s.bclyt", "itm_balloon");
    m_ItemLayout.Build(g_FormatBuffer.getCString(), NULL, ITEM_CMD_CACHE_SIZE);
    m_ItemLayout.SetLayer(ITEM_LAYER);
    m_ItemLayout.m_StereoDistance = STEREO_DISTANCE;
    m_ItemLayout.m_IsStereo = true;
    g_FormatBuffer.format("%s_%s.bclan", "itm_balloon", "in");
    m_ItemInAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "itm_balloon", "out");
    m_ItemOutAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    nw::lyt::TextBox* shadow = m_ItemLayout.FindTextBox("S_itm_name");
    m_ItemRender.SetTextBoxes(m_ItemLayout.FindTextBox("T_itm_name"), shadow);
    m_pItemMiddle = m_ItemLayout.FindPane("P_bln_C");
    m_pItemLeft = m_ItemLayout.FindPane("P_bln_L");
    m_pItemRight = m_ItemLayout.FindPane("P_bln_R");
}

// 0x002163E4 (name is ours)
bool BsBalloonChat::ShowReport4()
{
    return ShowReport(4);
}

// 0x002164FC (name is ours)
bool BsBalloonChat::ShowReport3()
{
    return ShowReport(3);
}

// 0x00216614 (name is ours)
bool BsBalloonChat::ShowSpecialNpc(const char* model)
{
    Balloon* balloon = &m_Balloons[BALLOON_NPC];
    const u16 found = Func724650(&g_UnknownA8513C, model);
    if (found == 0xFFFF || g_UnknownA8513C.entries == NULL || found >= 72) {
        return false;
    }
    const UnknownA8513C::Entry* entry = &g_UnknownA8513C.entries[found];
    const u16 index = Func724650(&g_UnknownA8513C, model);
    const u8 number = entry->replyNumber;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWordNumbered(&balloon->m_Message, "STR_Reply_SPnpc", number, 0);
    script::UiMgr::s_pInstance->End(NULL);
    {
        script::WordFix<9> name;
        Func56E5BC(&name, model);
        static_cast<script::IWord&>(balloon->m_Name).Copy(name);
    }
    balloon->Request(KIND_SPECIAL_NPC, index, &m_NpcAnims[2], FRAMES_NPC);
    return true;
}

// 0x00216760 (name is ours)
void BsBalloonChat::UpdateChatFlags()
{
    if (netgame::GetNetgameType() != netgame::TYPE_RANDOM_MATCH) {
        return;
    }
    // (the value is not set in the original)
    ChatState state;
    state.text = NULL;
    state.kind = KIND_CHAT_FLAGS;
    netgame::UpdateState(s_ChatStateIds[netgame::GetMyPlayerNo()], &state, true);
    if (m_pOffSigns == NULL) {
        return;
    }
    for (u32 i = 0; i < 4; i++) {
        OffSign* sign = i < m_OffSignNum ? &m_pOffSigns[i] : m_pOffSigns;
        sign->m_Player = i;
        sign->SetFlag(OffSign::FLAG_OFF, (netgame::g_PlayerFlags & (1 << i)) == 0);
    }
}

// 0x00216830 slot 0x30
oml::framework::Result BsBalloonChat::Draw()
{
    for (s32 i = BALLOON_NUM - 1; i >= 0; i--) {
        Balloon* balloon = &m_Balloons[i];
        if (balloon->m_IsActive) {
            balloon->m_Layout.Animate();
            ssys::ma::lyt::LayoutMgr::Get()->Register(&balloon->m_Layout, false);
        }
    }
    if (m_ItemFunc != NULL) {
        m_ItemLayout.Animate();
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_ItemLayout, false);
    }
    // the signs by their depth
    if (m_pOffSigns != NULL) {
        for (;;) {
            s32 nearest = -1;
            for (u32 i = 0; i != m_OffSignNum; i++) {
                if ((m_pOffSigns[i].m_Flags & OffSign::FLAG_DRAW) == 0) {
                    continue;
                }
                if (nearest >= 0) {
                    const OffSign* other = static_cast<u32>(nearest) < m_OffSignNum ? &m_pOffSigns[nearest] : m_pOffSigns;
                    if (!(m_pOffSigns[i].m_Depth < other->m_Depth)) {
                        continue;
                    }
                }
                nearest = i;
            }
            if (nearest < 0) {
                break;
            }
            OffSign* sign = static_cast<u32>(nearest) < m_OffSignNum ? &m_pOffSigns[nearest] : m_pOffSigns;
            if (sign->m_Flags & OffSign::FLAG_DRAW) {
                sign->m_Layout.Animate();
                ssys::ma::lyt::LayoutMgr::Get()->Register(&sign->m_Layout, false);
            }
            sign = static_cast<u32>(nearest) < m_OffSignNum ? &m_pOffSigns[nearest] : m_pOffSigns;
            sign->m_Flags &= ~OffSign::FLAG_DRAW;
        }
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002169DC (name is ours)
void BsBalloonChat::SetItem(const SvFgName* item)
{
    if (!g_BalloonItemFromPocket && !item->IsEmpty()) {
        g_BalloonItemChanged = true;
        g_BalloonItem = *item;
    }
}

// 0x00216A24 (name is ours)
void BsBalloonChat::ClearItem()
{
    if (!g_BalloonItemFromPocket) {
        g_BalloonItem = SvFgName::s_Empty;
        g_BalloonItemChanged = false;
    }
}

// 0x00216A58 slot 0x0C
oml::framework::Result BsBalloonChat::Initialize()
{
    m_Reader.SetData(g_BalloonFile.m_pData, ".");
    const font::Mgr* fonts = font::Mgr::s_pInstance;
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                   fonts->GetFont(font::GARDEN_MSG_16));
    if (netgame::GetNetgameType() == netgame::TYPE_RANDOM_MATCH) {
        OffSign* signs = new (ssys::ma::lyt::GetAllocator()->m_pHeap, 4, std::nothrow) OffSign[4];
        if (signs != NULL) {
            m_pOffSigns = signs;
            m_OffSignNum = 4;
        }
        for (u32 i = 0; i != m_OffSignNum; i++) {
            // (the result is not used)
            ssys::ma::lyt::GetAllocator();
            OffSign* sign = &m_pOffSigns[i];
            sign->m_Layout.SetArcResAccReader(&m_Reader);
            sign->m_Layout.Build("chat_balloon.bclyt", NULL, CMD_CACHE_SIZE);
            sign->m_Layout.m_StereoDistance = STEREO_DISTANCE;
            sign->m_Layout.m_IsStereo = true;
            sign->Setup();
            sign->m_pPane = sign->m_Layout.FindPane("N_chatbln");
            SetFlagVisible(sign->m_Layout.FindPane("N_chat_baloon"), false);
            sign->m_ColorAnim.Initialize(g_BalloonPlayerAnims[i], &m_Reader);
            sign->m_Layout.BindAnimation(&sign->m_ColorAnim);
            sign->m_ColorAnim.SetFrame(0.0f);
            sign->m_InAnim.Initialize("chat_balloon_in.bclan", &m_Reader);
            sign->m_OutAnim.Initialize("chat_balloon_out.bclan", &m_Reader);
            sign->m_Layout.SetLayer(OFF_SIGN_LAYER);
        }
        for (u32 i = 0; i < 4; i++) {
            OffSign* sign = i < m_OffSignNum ? &m_pOffSigns[i] : m_pOffSigns;
            sign->m_Player = i;
            sign->SetFlag(OffSign::FLAG_OFF, (netgame::g_PlayerFlags & (1 << i)) == 0);
            sign = i < m_OffSignNum ? &m_pOffSigns[i] : m_pOffSigns;
            sign->m_Player = i;
            sign->SetFlag(OffSign::FLAG_OFF_BY_PLAYER, (netgame::g_PlayerFlags & (1 << (i + 4))) != 0);
        }
    }
    for (s32 i = 0; i < BALLOON_NUM; i++) {
        Balloon* balloon = &m_Balloons[i];
        Layout* layout = &balloon->m_Layout;
        layout->SetArcResAccReader(&m_Reader);
        layout->Build("chat_balloon.bclyt", NULL, CMD_CACHE_SIZE);
        layout->m_StereoDistance = STEREO_DISTANCE;
        layout->m_IsStereo = true;
        balloon->m_pMessageBox = layout->FindTextBox("T_msg_00");
        balloon->m_pNameBox = layout->FindTextBox("T_nam_00");
        balloon->m_MessageX = balloon->m_pMessageBox->m_Translate.x;
        balloon->m_pMessageMiddle = layout->FindPicture("P_hokan_00");
        balloon->m_pMessageRight = layout->FindPicture("P_bln_R");
        balloon->m_pNameRight = layout->FindPicture("P_bln_R_00");
        balloon->m_pNameMiddle = layout->FindPicture("P_hokan");
        balloon->m_pNameLeft = layout->FindPicture("P_bln_L_00");
        balloon->m_pPane = layout->FindPane("N_chatbln");
        const nw::lyt::Pane* center = layout->FindPane("N_center");
        balloon->m_Center.x = center->m_Translate.x;
        balloon->m_Center.y = center->m_Translate.y;
        balloon->m_Center.z = center->m_Translate.z;
        balloon->m_pFriendIcon = layout->FindPane("P_icon_00");
        balloon->m_pFriendsIcon = layout->FindPane("P_icon_01");
        balloon->m_InAnim.Initialize("chat_balloon_in.bclan", &m_Reader);
        balloon->m_OutAnim.Initialize("chat_balloon_out.bclan", &m_Reader);
        layout->BindAnimation(&balloon->m_InAnim);
        balloon->m_InAnim.SetFrame(0.0f);
        layout->Animate();
        layout->UnbindAnimation(&balloon->m_InAnim);
        const f32 nameX = layout->FindPane("N_chat_Name")->m_Translate.x;
        balloon->m_NameOffset = nameX - layout->FindPane("N_chat_baloon")->m_Translate.x;
        balloon->m_MessageRender.SetTextBoxes(balloon->m_pMessageBox, NULL);
        balloon->m_NameRender.SetTextBoxes(balloon->m_pNameBox, NULL);
        layout->SetLayer(BALLOON_LAYER);
        balloon->m_IsActive = false;
        m_Unknown1E54[i] = 0;
    }
    m_InAnim.Initialize("chat_balloon_in.bclan", &m_Reader);
    m_OutAnim.Initialize("chat_balloon_out.bclan", &m_Reader);
    for (s32 i = 0; i < 4; i++) {
        m_PlayerAnims[i].Initialize(g_BalloonPlayerAnims[i], &m_Reader);
    }
    for (s32 i = 0; i < 3; i++) {
        m_NpcAnims[i].Initialize(g_BalloonNpcAnims[i], &m_Reader);
    }
    g_FormatBuffer.format("%s_%s.bclan", "chat_balloon", "change_clr_fri");
    m_FriendAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    g_FormatBuffer.format("%s_%s.bclan", "chat_balloon", "change_clr_fri");
    m_FriendRegistAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
    SetupItemBalloon();
    g_BalloonItemFromPocket = stage::GetCurrent() == stage::NAME_ISLAND_TREASURE_HUNT;
    s_pInstance = this;
    if (netgame::IsMultiPlayer() && stage::IsKind(stage::KIND_TOUR, stage::GetCurrent()) &&
        BsTourMgr::GetState() != BsTourMgr::STATE_PLAY) {
        for (s32 i = 0; i < 4; i++) {
            netgame::UpdateState(s_ChatStateIds[i], NULL, false);
        }
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00217678 (name is ours)
bool BsBalloonChat::LoadArchive()
{
    return g_BalloonFile.Read(sead::SafeStringBase<char>("Layout/Balloon/chat_balloon.arc"),
                              ssys::ma::lyt::GetDeviceAllocator()->m_pHeap, 128);
}

// 0x002176D8 (name is ours)
void BsBalloonChat::OffSign::Setup()
{
    m_pNameBox = m_Layout.FindTextBox("T_nam_00");
    m_Render.SetTextBoxes(m_pNameBox, NULL);
    script::WordRes text;
    script::StrMgr::s_pInstance->Find(&text, "SYS_2D_UI", SYS_2D_UI_OFF);
    m_Render.SetText(&text);
    m_Render.CommitText();
    const f32 width = m_Render.MeasureWidth();
    m_pNameBox->m_Size = nw::lyt::Size(width, m_pNameBox->m_Size.height);
    const f32 middle = Truncate(width + -8.0f);
    m_Layout.FindPane("P_hokan")->m_Size.width = middle;
    SetPaneX(m_Layout.FindPane("P_bln_R_00"), middle);
    nw::lyt::Pane* left = m_Layout.FindPane("P_bln_L_00");
    ssys::ma::Vec3 translate = left->m_Translate;
    translate.x = 0.0f;
    left->SetTranslate(translate);
    translate.x = 4.0f;
    m_pNameBox->SetTranslate(translate);
    SetPaneX(m_Layout.FindPane("N_center"), 0.0f);
    SetPaneX(m_Layout.FindPane("N_chat_Name"), -middle);
}

// 0x00217864 (name is ours)
void BsBalloonChat::OffSign::Update()
{
    m_Flags &= ~FLAG_IN_VIEW;
    if (!(m_Flags & FLAG_OFF) || IsHidden() || !PlayerIsShown(m_Player)) {
        return;
    }
    const ssys::ma::Vec3* player = PlayerGetMapPosition(static_cast<netgame::PlayerNo>(m_Player), true);
    m_Flags |= FLAG_IN_VIEW;
    // (the result is not used)
    netgame::GetMyPlayerNo();
    const BsCamera* camera = BsCamera::s_pInstance;
    const nn::math::MTX34 view = GetCameraNode(camera)->m_ViewMatrix;
    const nn::math::MTX44& projection = GetCameraNode(camera)->m_ProjectionMatrix;
    if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) ||
        stage::IsKind(static_cast<stage::Kind>(OUTDOOR_STAGE_KINDS), stage::GetCurrent()) ||
        stage::IsKind(static_cast<stage::Kind>(ISLAND_STAGE_KINDS), stage::GetCurrent())) {
        // a player too far behind is not seen
        f32 limit = 480.0f;
        const f32 eye = camera->m_pCamera->m_Eye.z;
        if (stage::IsKind(static_cast<stage::Kind>(ISLAND_STAGE_KINDS), stage::GetCurrent())) {
            limit = 510.0f;
        } else if (TourData::s_pInstance != NULL && GetTourType(TourData::s_pInstance->m_Tour) >= isfactory::TOUR_TYPE_HIDE_AND_SEEK &&
                   GetTourType(TourData::s_pInstance->m_Tour) < isfactory::TOUR_TYPE_NUM &&
                   GetTourType(TourData::s_pInstance->m_Tour) == isfactory::TOUR_TYPE_DIVING) {
            limit = 510.0f;
        }
        if (player->z + limit < eye) {
            m_Flags &= ~FLAG_IN_VIEW;
            return;
        }
    }
    ssys::ma::Vec3 place(player->x, player->y, player->z);
    place.y += SPEAKER_HEIGHT;
    ssys::ma::Vec3 position;
    GetWorldCurvePositionFromCamera(&position, place);
    sead::Vector3CalcCtr<f32>::mul(position, view, position);
    position.z = position.z <= 0.0f ? position.z : 0.0f;
    Project(&position, projection);
    m_Depth = position.z;
    position.z = -9.25f;
    position.x = static_cast<f32>(g_OffSignOffset[0]) + position.x;
    position.y = static_cast<f32>(g_OffSignOffset[1]) + position.y;
    m_pPane->SetTranslate(position);
    m_pPane->SetScale(nn::math::VEC2(0.7f, 0.7f));
}

// 0x00217C04
BsBalloonChat::OffSign::OffSign() : m_pPane(NULL), m_pNameBox(NULL), m_Render(10), m_pAnim(NULL), m_Flags(0)
{
}

// 0x00217C54
BsBalloonChat::OffSign::~OffSign()
{
    // (only the members are destroyed)
}

// 0x00217C84 slot 0x18
oml::framework::Result BsBalloonChat::Finalize()
{
    if (netgame::IsMultiPlayer() &&
        ((stage::IsKind(stage::KIND_TOUR, stage::GetCurrent()) && BsTourMgr::GetState() != BsTourMgr::STATE_PLAY) ||
         stage::IsKind(stage::KIND_SCREEN, stage::GetNext()))) {
        for (s32 i = 0; i < 4; i++) {
            netgame::UpdateState(s_ChatStateIds[i], NULL, false);
        }
    }
    if (m_pOffSigns != NULL) {
        for (u32 i = 0; i != m_OffSignNum; i++) {
            OffSign* sign = &m_pOffSigns[i];
            sign->m_Render.Clear();
            sign->m_Layout.UnbindAllAnimation();
            sign->m_InAnim.Finalize();
            sign->m_OutAnim.Finalize();
        }
        delete[] m_pOffSigns;
        m_pOffSigns = NULL;
        m_OffSignNum = 0;
    }
    s_pInstance = NULL;
    for (s32 i = 0; i < BALLOON_NUM; i++) {
        Balloon* balloon = &m_Balloons[i];
        balloon->m_Layout.UnbindAllAnimation();
        if (balloon->m_StateFunc == &Balloon::StateShow &&
            (balloon->m_Kind == KIND_TO_FRIEND || balloon->m_Kind == KIND_TO_FRIENDS) && !balloon->m_WasShown) {
            netgame::NetGameMgr::s_pInstance->m_BestFriendMgr.m_IsHistoryCut = true;
        }
        balloon->m_MessageRender.Clear();
        balloon->m_NameRender.Clear();
    }
    m_InAnim.Finalize();
    m_OutAnim.Finalize();
    m_ItemRender.Clear();
    m_Reader.Clear();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00217EC0 (name is ours)
void BsBalloonChat::MoveItemBalloon()
{
    const ssys::ma::Vec3* player = PlayerGetMapPosition(netgame::PLAYER_NO_MY_NO, true);
    const BsCamera* camera = BsCamera::s_pInstance;
    if (player == NULL || camera == NULL) {
        return;
    }
    const nn::math::MTX34 view = GetCameraNode(camera)->m_ViewMatrix;
    const nn::math::MTX44& projection = GetCameraNode(camera)->m_ProjectionMatrix;
    const ssys::ma::Vec3 place(player->x, player->y + SPEAKER_HEIGHT, player->z);
    ssys::ma::Vec3 position;
    GetWorldCurvePositionFromCamera(&position, place);
    sead::Vector3CalcCtr<f32>::mul(position, view, position);
    Project(&position, projection);
    position.y = position.y + -62.0f;
    position.z = BALLOON_Z;
    m_ItemLayout.GetRootPane()->SetTranslate(position);
}

// 0x00218104 (name is ours)
bool BsBalloonChat::ShowChat(const script::IWord& text)
{
    const s32 player = netgame::GetMyPlayerNo();
    Balloon* balloon = &m_Balloons[0];
    static_cast<script::IWord&>(balloon->m_Message).Copy(text);
    SetPlayerName(&balloon->m_Name, player);
    balloon->Request(KIND_PLAYER, player, &m_PlayerAnims[player], FRAMES_CHAT);
    // (the value is not set in the original)
    SendState(player, &text, KIND_PLAYER, 0);
    m_IsItemShown = false;
    return true;
}

// 0x00218204 (name is ours)
bool BsBalloonChat::ShowNpcReport(u16 npcId)
{
    const s32 player = netgame::GetMyPlayerNo();
    Balloon* balloon = &m_Balloons[0];
    script::UiMgr::s_pInstance->Begin(NULL);
    {
        script::WordFix<9> name;
        Func56E35C(&name, &npcId);
        script::UiMgr::s_pInstance->GetPhrase()->SetWord2B8(name, 0);
    }
    script::UiMgr::s_pInstance->ReadWord(&balloon->m_Message, "STR_Tour_GetReport", REPORT_NPC, 0);
    script::UiMgr::s_pInstance->End(NULL);
    SetPlayerName(&balloon->m_Name, player);
    balloon->Request(KIND_NPC_REPORT, player, &m_PlayerAnims[player], FRAMES_ITEM);
    SendState(player, NULL, KIND_NPC_REPORT, npcId);
    m_IsItemShown = false;
    return true;
}

// 0x0070BD08 (name is ours)
void BsBalloonChat::StoredChatState::CopyText(script::IWord* out) const
{
    out->Copy(script::WordCPtrSv(text, 65));
}

// 0x0021837C
BsBalloonChat::BsBalloonChat()
    : m_ItemRender(21), m_IsItemShown(false), m_ItemFunc(NULL), m_pItemMiddle(NULL), m_pItemLeft(NULL), m_pItemRight(NULL),
      m_OffSignNum(0), m_pOffSigns(NULL)
{
    if (!g_BalloonItemChanged) {
        g_BalloonItem = SvFgName::s_Empty;
    }
}

// 0x00218578 slot 0x00
// 0x002184AC (deleting dtor)
BsBalloonChat::~BsBalloonChat()
{
    // (only the members are destroyed)
}

// 0x00527060
void SearchNpcCB::Invoke(AcNpc* npc)
{
    if (npc->m_Info.kind == 0 && npc->m_Info.model[3] == 0 && static_cast<s32>(static_cast<const AcNpcNmlView*>(npc)->m_Unknown1030) == m_Villager) {
        m_pNpc = npc;
    }
}
