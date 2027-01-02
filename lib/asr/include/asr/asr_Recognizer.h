#pragma once

#include "asr/asr_Internal.h"

// The recognizer behind the interface for the application (see asr_Api.h).
namespace asr {
namespace detail {
u32 GetWorkSize(); // 0x00151F04
s32 Initialize(u8 language, File* files, s32 fileNum, void* workArea); // 0x00151F14
s32 Finalize(void* out); // 0x00142BC4
s32 GetConfig(Config* config); // 0x00151E68
s32 SetConfig(Config* config); // 0x0015260C
s32 SetWords(const char* data, s16 size); // 0x00152478
s32 Start(); // 0x001523C8
s32 Process(const s16* samples, u32 count); // 0x00142D00
s16 GetResult(s16 index); // 0x00151E10
} // namespace detail
} // namespace asr
