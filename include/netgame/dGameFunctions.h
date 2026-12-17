#pragma once

#include "Sv/dSvPersonalId.h"
#include "decomp.h"
#include "math/dAngle16.h"
#include "netgame/dMachineBitTable.h"
#include "netgame/netgame_Api.h"
#include "nn/math/math_Vector3.h"
#include "stage/stage_Api.h"

struct SvPlayer;
struct SvGardenData;
namespace applet {
class ErrEulaMgr;
} // namespace applet
namespace sead {
class Heap;
} // namespace sead

namespace netgame {
// Functions that netgame calls: game code that is not decompiled yet and helpers of netgame without their
// own header (names are ours; FuncXXXXXX = named after the address while its purpose is unknown).
void Func10DEA0(void* data); // 0x0010DEA0 (Thumb)
void Func114828(); // 0x00114828 (Thumb)
void Func1148DC(); // 0x001148DC (Thumb)
void Func1AD28C(void* object, u32 param); // 0x001AD28C
void BuildSaveBlocks(NetGameMgr* mgr); // 0x001AE4AC
void AssignPersonalId(SvPersonalId* id, const SvPersonalId* other); // 0x001B5048
void MakePersonalId(SvPersonalId* id, const char16* name, u16 playerId, u32 gender, const SvTownId* town); // 0x001B5050
bool Func23C4CC(); // 0x0023C4CC
bool Func23C4DC(); // 0x0023C4DC
bool Func23CB00(); // 0x0023CB00
bool Func23CBC0(); // 0x0023CBC0
bool Func23CBE0(); // 0x0023CBE0
bool Func23CBF0(); // 0x0023CBF0
bool Func23CC18(); // 0x0023CC18
// (the negation of Func48A83C)
bool Func23CC7C(); // 0x0023CC7C
bool GetStructurePosition(nn::math::VEC3_* position, u32 structure); // 0x00240574
void AssignPlayerId(SvPlayerId* id, const SvPlayerId* other); // 0x0027A9E8
void ClearPlayerId(SvPlayerId* id); // 0x0027AA48
void PrepareSendGarden(SvGardenData* garden); // 0x0027AA74
void FinishSendGarden(SvGardenData* garden); // 0x0027AB14
// (not decompiled yet) the 24 bytes of NpcNetShareInfo::unk_0x6C/unk_0x82/unk_0x83 of the own town
void Func342FA8(u8* values); // 0x00342FA8
// (not decompiled yet) the 24 bytes of Func342FA8 to target as sub-packet 20 of PACKET_UNKNOWN_65 (in a multiplayer
// game)
void Func7D22A4(s32 target, const u8* values); // 0x007D22A4
void Func2D5DC0(); // 0x002D5DC0
u32 Func2FF63C(u32 max); // 0x002FF63C
void Func30048C(u32 a, u32 b); // 0x0030048C
SvPlayer* Func3038EC(u32 saveNo); // 0x003038EC
void Func3043F4(void* object); // 0x003043F4
void ClearPersonalId(SvPersonalId* id); // 0x003053D4
void Func30804C(); // 0x0030804C
void OnPlayerAssigned(); // 0x003080CC
void Func32D4E0(); // 0x0032D4E0
bool Func350BA8(); // 0x00350BA8
bool Func350D40(); // 0x00350D40
bool Func7100A4(); // 0x007100A4
void Func51DD6C(void* info, u32 no); // 0x0051DD6C
void OnPlayerLeft(PlayerNo player); // 0x0051DE9C
void CloseSession(); // 0x0051E178
f32 Func56671C(f32 range); // 0x0056671C
u64 GetClock(); // 0x0056C010
s64 GetCurrentTime(); // 0x0056C448
void ResetStageData(); // 0x0056C7EC
void UpdateClock(); // 0x0056D2B0
void Func582F4C(); // 0x00582F4C
SvPlayer* GetSvPlayer(PlayerNo player); // 0x005C592C
void ShowError(u32 code, bool unknown); // 0x005CEEA0
void Func61E708(); // 0x0061E708
void Func61F5F8(); // 0x0061F5F8
void ResetMgr8(); // 0x00625514
s8 GetMgr8Flag(); // 0x0062552C
bool IsLeaveConfirmed(); // 0x00626270
bool IsLeaveSaved(); // 0x00626C90
void SetJoinFinished(); // 0x00626D44
void SetLockUnlocked(); // 0x00626DC8
bool IsJoinDone(); // 0x00626DE0
bool CanSendToAll(PlayerNo player); // 0x00626E00
void ClearLockSource(); // 0x00626E84
void StartEntry(); // 0x00627564
bool AreJoinFlagsSet(); // 0x0062766C
bool IsJoinStarted(); // 0x00627680
void LoadEntry(); // 0x006276A0
void SetJoinAck(); // 0x0062777C
void Func6A7498(void* tour); // 0x006A7498
void Func6A7620(); // 0x006A7620
void Func6A76AC(); // 0x006A76AC
void Func6A7C4C(); // 0x006A7C4C
void Func6A7CC4(); // 0x006A7CC4
bool Func6A7EE8(); // 0x006A7EE8
bool Func6A7F04(u32 time); // 0x006A7F04
stage::Name Func6C4514(s8 kind); // 0x006C4514
void Func6C45A8(nn::math::VEC3_* center); // 0x006C45A8
stage::Name Func6C4734(s8 kind); // 0x006C4734
void Func6C4750(nn::math::VEC3_* position, u32 no); // 0x006C4750
void Func6C499C(void* tour); // 0x006C499C
void Func6C4A60(void* tour); // 0x006C4A60
void Func6C4D50(void* tour); // 0x006C4D50
s8 Func6C4DD0(s32 tour); // 0x006C4DD0
void Func6C53FC(void* data); // 0x006C53FC
void Func6C547C(void* data, s32 tourName); // 0x006C547C
math::Angle16 Func6DB524(); // 0x006DB524
void CloseCurrentMenu(); // 0x006DD7E4
bool Func710100(); // 0x00710100
bool IsErrorReady(applet::ErrEulaMgr* mgr); // 0x0075A918
// (the handler of PACKET_UNKNOWN_65) the sub-packets of the NPCs: a switch over the first byte (NpcPacketKind, 37 kinds),
// the rest goes to the receiver of the kind with the arguments of the packet handler
void ReceiveNpcSubPacket(u32 sender, const u8* data, u32 size, u32 target, u32 stage); // 0x002CFEAC
// (the handler of PACKET_UNKNOWN_66; also called by 0x005638AC and 0x00563F5C) a switch over the first argument (values
// like stage names: 43..62, 63..68, 85, 103, 159, 160) into game code with the other arguments
void Func564674(u32 kind, u32 arg1, u32 arg2, u32 arg3, u32 arg4, const SvFgName* item, u32 arg6, u32 arg7); // 0x00564674
// (the handlers of PACKET_UNKNOWN_122..125; a file between BsDemoCancelMgr and BsLightFixParam, not decompiled yet) an item
// as u16 into a table per stage (0x00999214 / 0x00999360, stage < 165) or into a global (0x00951814 / 0x00951816)
void Func2856D8(const SvFgName* item, u32 stage); // 0x002856D8
void Func28550C(const SvFgName* item, u32 stage); // 0x0028550C
void Func285700(const SvFgName* item, u32 stage); // 0x00285700
void Func285534(const SvFgName* item, u32 stage); // 0x00285534
} // namespace netgame
