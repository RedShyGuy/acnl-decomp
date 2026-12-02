#pragma once

#include "decomp.h"
#include "nn/fnd/fnd_DateTime.h"

class SvFgName;
struct SvNpc;

// (game code, not decompiled yet; names after the addresses) what BsMenuMgr calls and reads

// in the code of the fades (Func566B2C, Func566AD0): a fade runs (true: the map and room are not updated)
bool Func566E5C(); // 0x00566E5C
// the two objects of that code (pointers 0x00976400/0x00976404) with a state slot (2/3 while busy)
struct Unknown976400
{
    virtual void vf_0x00();
    virtual void vf_0x04();
    virtual void vf_0x08();
    virtual u32 GetState(); // slot 0x0C
};
extern Unknown976400* g_pUnknown976400;
extern Unknown976400* g_pUnknown976404;

// (a data import of static.crs: a pointer variable of ModuleIndoor.cro at +0x08E30C, patched into the literal words of
// the readers when the module is loaded; non-NULL while the module is in the house editor; name is ours)
extern void* g_pModuleIndoor8E30C;
// (a data import of static.crs: a pointer variable of ModuleIndoor.cro at +0x08E300, read by BsMenuRoomMgr::State_Wait:
// NULL when the menu of the RV is gone; name is ours)
extern void* g_pModuleIndoor8E300;

// the archives of the lasting menus are loaded (BsMenuMgr::AreArchivesLoaded)
bool Func6E7090(); // 0x006E7090
bool Func209D2C(); // 0x00209D2C
bool Func294D68(); // 0x00294D68
bool Func217678(); // 0x00217678
bool Func60C8A8(); // 0x0060C8A8
// (area select / QR encoder; values are the arguments)
void Func2AE4B4(u32 value); // 0x002AE4B4
void Func1503E0(u32 value); // 0x001503E0 (a static.crs import thunk)
// (on an object at +0x1EC0 of the open BsMenuItem)
void Func26D8E4(void* object); // 0x0026D8E4
// the item is a plant that the census counts when planted
u32 Func76D5AC(const SvFgName* item); // 0x0076D5AC (a one-bit flag of the item parameters)
// (CloseMenus asks it first)
bool Func1FE500(); // 0x001FE500
// a group (0..2, 3: none) of the structures 18..65 and the index in it (model house)
u8 Func6CC9F8(u8 structure); // 0x006CC9F8
u32 Func6CCA38(u8 structure); // 0x006CCA38

// a table of 118 entries of 24 bytes (BsMenuMgr::Func6D4824 searches the id)
struct Unknown851F14
{
    u8 _unknown0[4];  // 0x00
    u16 id;           // 0x04
    u8 type;          // 0x06
    u8 _unknown7[17]; // 0x07
};
extern const Unknown851F14 g_Unknown851F14[118];

// (read by the keyboard and two other menus: set, the buttons of the keyboard take the shortcut keys; starts with 1)
extern u8 g_Unknown95F320;

// (game code that BsMenuTab calls; names after the addresses)
// an object that takes a press on the tab bar instead of a menu (AcNpcSpResetsan sets its parts at +0x2564/+0x2554 into
// the two pointers while it talks; BsMenuTab calls slot 0x00 and waits until the pointer is NULL again)
struct Unknown950D98
{
    virtual void OnTabPressed(); // slot 0x00 (name is ours)
};
extern Unknown950D98* g_pUnknown950D98;
// (a second object of the same kind; BsMenuMain calls slot 0x00 before the save and waits until it is NULL again)
extern Unknown950D98* g_pUnknown950D9C;
// (two player flags of the save data are clear)
bool Func5C382C(); // 0x005C382C
// (a check of the player, 0x005C5B4C with 7; the house editor of the room menu may be used)
bool Func5C3820(); // 0x005C3820
// (on the player actor after the return dialog of the random match)
void Func5C7A70(); // 0x005C7A70
// in a random match: the bit of this player in g_TourStatus.unk_0x4 is set / cleared and the tour desk is told so
// (AcNpcSpTourDesk::SendAssistPacket)
void Func283260(); // 0x00283260
void Func2831A0(); // 0x002831A0
// (on a villager: its id is below 399, its personality below 8 and both town ids of its SvNpcRef are set)
bool Func2FE4C0(const SvNpc* npc); // 0x002FE4C0
// (BsMenuSetupTime, kind FUTURE_DATE) the chosen date is kept (copied to 0x00AB06A4)
void Func1BB8C0(const nn::fnd::DateTimeParameters* date); // 0x001BB8C0
// (BsMenuSetupTime, the clock set on the stage PlayerSelect) the new date goes to ModulePlSelect
void Func150068(const nn::fnd::DateTimeParameters* date); // 0x00150068 (ModulePlSelect.cro +0x003614)
