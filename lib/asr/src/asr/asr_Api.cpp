#include "asr/asr_Api.h"
#include "asr/asr_Recognizer.h"

// The interface for the application: each function passes its arguments on to the recognizer. The linker put each one
// directly in front of its target (the jump became a nop).
namespace asr {
// 0x00151F00
u32 GetWorkSize()
{
    return detail::GetWorkSize();
}

// 0x00151F10
s32 Initialize(u8 language, File* files, s32 fileNum, void* workArea)
{
    return detail::Initialize(language, files, fileNum, workArea);
}

// 0x00142BC0
s32 Finalize(void* out)
{
    return detail::Finalize(out);
}

// 0x00151E64
s32 GetConfig(Config* config)
{
    return detail::GetConfig(config);
}

// 0x00152608
s32 SetConfig(Config* config)
{
    return detail::SetConfig(config);
}

// 0x00152474
s32 SetWords(const char* data, s16 size)
{
    return detail::SetWords(data, size);
}

// 0x001523C4
s32 Start()
{
    return detail::Start();
}

// 0x00142CFC
s32 Process(const s16* samples, u32 count)
{
    return detail::Process(samples, count);
}

// 0x00151E0C
s16 GetResult(s16 index)
{
    return detail::GetResult(index);
}
} // namespace asr
