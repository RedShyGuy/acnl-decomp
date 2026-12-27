#pragma once

// The C++ side of LibMessageStudio: the memory functions of the C library and handles of its three binaries.
// All names except the namespace are ours. The one-line methods that the game calls are out of line (they fall
// into the C function, armlink replaced the tail call by a nop); the ones it inlines are inline.

#include "decomp.h"
#include "libms/lms_Api.h"

namespace libms {

void Initialize(LMS_AllocFunc alloc, LMS_FreeFunc free);
void Finalize();

// a text binary ("MsgStdBn")
class Message
{
public:
    Message();

    void Initialize(const void* data);
    void Finalize();

    bool IsInitialized() const;                              // 0x00139FF8 (name is ours)
    const void* GetAttribute(s32 index);                     // 0x00159A7C (name is ours)
    bool GetLabel(s32 index, char* label);                   // 0x00159CE0 (name is ours)
    const void* GetText(s32 index);                          // 0x00159D94 (name is ours)
    const void* GetTextByLabel(const char* label);           // 0x00159DD8 (name is ours)
    s32 GetTextIndex(const char* label);                     // 0x00159E34 (name is ours)
    s32 GetTextNum();                                        // 0x00159F14 (name is ours)

private:
    LMS_MessageBinary* m_pBinary;  // +0x00
    const void* m_pData;           // +0x04
};
ASSERT_SIZE(Message, 0x8);

// a flow chart binary ("MsgFlwBn")
class Flow
{
public:
    Flow();

    void Initialize(const void* data);
    void Finalize();

    const u16* GetBranchCases(s32 index);                    // 0x00159AA0 (name is ours)
    s32 GetEntryIndex(const char* label);                    // 0x00159BC4 (name is ours)
    const void* GetData(s32 offset);                         // 0x00159CA8 (name is ours)
    const LMS_FlowNode* GetNode(s32 index);                  // 0x00159D64 (name is ours)

private:
    LMS_FlowBinary* m_pBinary;  // +0x00
    const void* m_pData;        // +0x04
};
ASSERT_SIZE(Flow, 0x8);

// a project binary ("MsgPrjBn")
class Project
{
public:
    Project();

    void Initialize(const void* data);
    void Finalize();

    bool IsInitialized() const { return m_pBinary != NULL; } // 0x00756A4C (name is ours)
    const char* GetName(s32 index);                          // 0x00159B5C (name is ours)
    s32 GetNameNum();                                        // 0x00159BA0 (name is ours)
    // the color of the index as RGBA; true: found
    bool GetColor(u8* rgba, s32 index) { return LMS_GetColor(m_pBinary, index, rgba) == 0; } // 0x00756A5C (name is ours)

private:
    LMS_ProjectBinary* m_pBinary;  // +0x00
    const void* m_pData;           // +0x04
};
ASSERT_SIZE(Project, 0x8);

} // namespace libms
