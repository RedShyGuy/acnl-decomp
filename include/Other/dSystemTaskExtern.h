#pragma once

#include "decomp.h"

namespace sead {
class Heap;
} // namespace sead
struct UnknownAC2930;

// (game code that SystemTask calls and that is not decompiled yet; names are ours, FuncXXXXXX while the purpose is unknown)

// the applet state of the game (0x0094F3BC): byte 1 is set when the system orders the game to close or wakes it up by
// cancel (0x005CF708, after nn::applet::CTR::detail::GetOrderToCloseState / IsReceivedWakeupByCancel)
bool IsAppletCloseRequested(); // 0x005CF6A4
// byte 2 of the applet state (meaning unknown)
bool Func5CF6D8(); // 0x005CF6D8
// byte 3 of the applet state (0x005CF6C4 sets it; meaning unknown)
bool Func5CF6F8(); // 0x005CF6F8
// byte 0 of the applet state (meaning unknown; UlcdFramework::swapBuffer_ draws its own command list then)
bool Func5CF874(); // 0x005CF874
// (called by UlcdFramework::swapBuffer_ between two frames; purpose not checked)
void Func5CF954(); // 0x005CF954
// (on g_UnknownAC2930 with a reason 0..2; the first call records the system tick and counts under a lock)
void Func11F1F4(UnknownAC2930* object, u32 reason); // 0x0011F1F4

// (with the current heap: g3d::Initialize(heap, 1024, 1), then more of the graphics; purpose not checked)
void Func617968(sead::Heap* heap); // 0x00617968
void Func5D102C(); // 0x005D102C
// (allocates in the fader heap; the object 0x00953650)
void Func6A6400(); // 0x006A6400
// (the object 0x00953650 and the objects 0x00976400)
void Func6A6708(); // 0x006A6708
// (slot 0x1C of the two objects 0x00976400)
void Func566C3C(); // 0x00566C3C
// (the object of g_pUnknown94F4C8: set up with a layout path / its calculation)
void Func6CFADC(u8* object); // 0x006CFADC
void Func6CFC20(u8* object); // 0x006CFC20
// (the state of 0x009581BC; drawn before the layouts of the upper screen, left / right image)
void Func6CAE04(); // 0x006CAE04
void Func6CB22C(); // 0x006CB22C
// (the state of 0x0095389C; at the end of the drawing of the upper screen, left / right image)
void Func5A3E90(); // 0x005A3E90
void Func5A3F5C(); // 0x005A3F5C

// an object whose state function SystemTask::calc calls (Func51C86C: the member function pointer at +0xC; size unknown)
struct UnknownA837E8
{
    u32 _unknown[5];
};
extern UnknownA837E8 g_UnknownA837E8;
void Func51C86C(UnknownA837E8* object); // 0x0051C86C
