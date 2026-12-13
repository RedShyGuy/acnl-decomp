#pragma once

#include "decomp.h"

struct ResetsanPlSelectNpc;

// The functions of the game that Resetti (AcNpcSpResetsan) calls (not decompiled yet; names after the addresses).

// the bit 4 of g_Byte0xAAEAD4 is set / cleared (only Resetti; meaning unknown)
void Func5C1EB0(); // 0x005C1EB0
void Func5C31E8(); // 0x005C31E8

// (ModulePlSelect, called through the import thunks of static.crs; names after the thunks) an object of the module
// (g_pModulePlSelectObject): called when Resetti starts to leave / when he comes up / with the alpha of his fade-in
void Func150040(void* object); // 0x00150040 (ModulePlSelect.cro +0x0045F8)
void Func150058(void* object); // 0x00150058 (ModulePlSelect.cro +0x004280)
void Func150060(void* object, u8 alpha); // 0x00150060 (ModulePlSelect.cro +0x004694)
// the NPC of the module: before Resetti comes up / after he has left (true: the step is done)
bool Func150048(ResetsanPlSelectNpc* npc); // 0x00150048 (ModulePlSelect.cro +0x0049A8)
bool Func150050(ResetsanPlSelectNpc* npc); // 0x00150050 (ModulePlSelect.cro +0x004974)
// a pointer of ModulePlSelect (static.crs patches the address of the variable; NULL off the stage PlayerSelect)
extern void* g_pModulePlSelectObject; // ModulePlSelect +0xA448
