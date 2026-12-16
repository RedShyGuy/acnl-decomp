#include "Ac/dAcAutoCampEntrySignboard.h"
#include "demo/demo_Api.h"
#include "script/dNpcObjCommonLabel.h"
#include "stage/stage_Extern.h"

// (ARMCC builds it with the static initializer 0x0079F9B8; GCC initializes it constantly)
// 0x009851E0
nn::math::VEC3 AcAutoCampEntrySignboard::s_Offset(0.0f, 126.0f, -96.0f);
// 0x0079F9B8 (static initializer)

// 0x0094E67C
s32 AcAutoCampEntrySignboard::s_MessageNumber = NPC_OBJ_COMMON_CAMPGROUND_SIGN;

// 0x00335E70 slot 0x80
bool AcAutoCampEntrySignboard::EndInitialize()
{
    SetIndexOnly(0);
    const nn::math::VEC3_* campground = GetAutoCampPosition();
    const f32 x = campground->x + s_Offset.x;
    const f32 y = campground->y + s_Offset.y;
    const f32 z = campground->z + s_Offset.z;
    m_Position.x = x;
    m_Position.y = y;
    m_Position.z = z;
    m_BackupPosition.x = x;
    m_BackupPosition.y = y;
    m_BackupPosition.z = z;
    m_ReachDistanceSq = 1600.0f;
    m_ReachHeight = 32.0f;
    ChangeState(STATE_WAIT);
    return true;
}

// 0x00335EEC slot 0x7C
oml::framework::Result AcAutoCampEntrySignboard::UpdateInitialize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x00335EF4 slot 0x78
bool AcAutoCampEntrySignboard::StartInitialize()
{
    return true;
}

// 0x00335EFC slot 0x8C
bool AcAutoCampEntrySignboard::EndFinalize()
{
    return true;
}

// 0x00335F04 slot 0x88
oml::framework::Result AcAutoCampEntrySignboard::UpdateFinalize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x00335F0C slot 0x84
bool AcAutoCampEntrySignboard::StartFinalize()
{
    return true;
}

// 0x00335F14 slot 0x90
// 0x00771DEC (thunk 104)
void AcAutoCampEntrySignboard::SetupTalk()
{
    SetFile("NPC_Obj_Common");
    SetNumberText(s_MessageNumber);
}

// 0x00335F44
void AcAutoCampEntrySignboard::ChangeState(u8 state)
{
    if (m_State < STATE_NUM) {
        (this->*s_StateFuncs[m_State].end)();
    }
    if (state < STATE_NUM) {
        m_State = state;
        (this->*s_StateFuncs[state].begin)();
    }
}

// 0x00335FD4
void AcAutoCampEntrySignboard::CalcWait()
{
    // empty (in the original too)
}

// 0x00335FD8
void AcAutoCampEntrySignboard::CalcStateTalk()
{
    if (IsTalking()) {
        return;
    }
    ReleaseTalk();
    if (demo::EndTalk(this)) {
        ChangeState(STATE_WAIT);
    }
}

// 0x00336024
void AcAutoCampEntrySignboard::EndWait()
{
    // empty (in the original too)
}

// 0x00336028
void AcAutoCampEntrySignboard::EndStateTalk()
{
    // empty (in the original too)
}

// 0x0033602C
void AcAutoCampEntrySignboard::BeginWait()
{
    // empty (in the original too)
}

// 0x00336030 slot 0x30
oml::framework::Result AcAutoCampEntrySignboard::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x00336038 slot 0x24
oml::framework::Result AcAutoCampEntrySignboard::Calc()
{
    if (m_State < STATE_NUM) {
        (this->*s_StateFuncs[m_State].calc)();
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00336088 slot 0x50
void AcAutoCampEntrySignboard::vf_0x50(u8 message, netgame::PlayerNo)
{
    if (message == 2 || message == 4) {
        ChangeState(STATE_TALK);
    }
}

// 0x003360A0
AcAutoCampEntrySignboard::AcAutoCampEntrySignboard() : ObjTalkRecept(this)
{
}

// 0x00336104 slot 0x00
// 0x003360E8 slot 0x04 (deleting dtor)
// 0x00771E30 (thunk 104)
// 0x00771E18 (deleting thunk 104)
// 0x007760C8 (thunk 228)
// 0x007760AC (deleting thunk 228)
AcAutoCampEntrySignboard::~AcAutoCampEntrySignboard()
{
    // (only the bases are destroyed)
}

// 0x007F281C
template oml::framework::Process* oml::framework::Process::Create<AcAutoCampEntrySignboard>();
