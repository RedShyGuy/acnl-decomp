#include "libms/libms.h"

namespace libms {

namespace {

// 0x00954350
bool s_IsInitialized;

} // namespace

// 0x005B2274 (name is ours)
void Initialize(LMS_AllocFunc alloc, LMS_FreeFunc free)
{
    if (!s_IsInitialized)
    {
        LMS_SetMemFuncs(alloc, free);
        s_IsInitialized = true;
    }
}

// 0x00133BBC (name is ours)
void Finalize()
{
    if (s_IsInitialized)
    {
        LMS_SetMemFuncs(NULL, NULL);
        s_IsInitialized = false;
    }
}

// 0x005B2264 (name is ours)
libms::Message::Message() : m_pBinary(NULL), m_pData(NULL)
{
}

// 0x005B2248 (name is ours)
void libms::Message::Initialize(const void* data)
{
    m_pData = data;
    m_pBinary = LMS_InitMessage(data);
}

// 0x001397DC (name is ours)
void libms::Message::Finalize()
{
    if (m_pBinary != NULL)
    {
        LMS_CloseMessage(m_pBinary);
        m_pBinary = NULL;
        m_pData = NULL;
    }
}

// 0x005B2328 (name is ours)
libms::Flow::Flow() : m_pBinary(NULL), m_pData(NULL)
{
}

// 0x005B22E4 (name is ours)
void libms::Flow::Initialize(const void* data)
{
    m_pData = data;
    m_pBinary = LMS_InitFlow(data);
}

// 0x005B2300 (name is ours)
void libms::Flow::Finalize()
{
    if (m_pBinary != NULL)
    {
        LMS_CloseFlow(m_pBinary);
        m_pBinary = NULL;
        m_pData = NULL;
    }
}

// 0x005B22B8 (name is ours)
libms::Project::Project() : m_pBinary(NULL), m_pData(NULL)
{
}

// 0x005B229C (name is ours)
void libms::Project::Initialize(const void* data)
{
    m_pData = data;
    m_pBinary = LMS_InitProject(data);
}

// 0x00133BEC (name is ours)
void libms::Project::Finalize()
{
    if (m_pBinary != NULL)
    {
        LMS_CloseProject(m_pBinary);
        m_pBinary = NULL;
        m_pData = NULL;
    }
}

// 0x00139FF8 (name is ours)
bool libms::Message::IsInitialized() const
{
    return m_pBinary != NULL;
}

// 0x00159DD8 (name is ours)
const void* libms::Message::GetTextByLabel(const char* label)
{
    return LMS_GetTextByLabel(m_pBinary, label);
}

// 0x00159A7C (name is ours)
const void* libms::Message::GetAttribute(s32 index)
{
    return LMS_GetAttribute(m_pBinary, index);
}

// 0x00159AA0 (name is ours)
const u16* libms::Flow::GetBranchCases(s32 index)
{
    return LMS_GetBranchCases(m_pBinary, index);
}

// 0x00159B5C (name is ours)
const char* libms::Project::GetName(s32 index)
{
    return LMS_GetName(m_pBinary, index);
}

// 0x00159BA0 (name is ours)
s32 libms::Project::GetNameNum()
{
    return LMS_GetNameNum(m_pBinary);
}

// 0x00159BC4 (name is ours)
s32 libms::Flow::GetEntryIndex(const char* label)
{
    return LMS_GetFlowEntryIndex(m_pBinary, label);
}

// 0x00159CA8 (name is ours)
const void* libms::Flow::GetData(s32 offset)
{
    return LMS_GetFlowData(m_pBinary, offset);
}

// 0x00159CE0 (name is ours)
bool libms::Message::GetLabel(s32 index, char* label)
{
    return LMS_GetLabelByIndex(m_pBinary, index, label);
}

// 0x00159D64 (name is ours)
const LMS_FlowNode* libms::Flow::GetNode(s32 index)
{
    return LMS_GetFlowNode(m_pBinary, index);
}

// 0x00159D94 (name is ours)
const void* libms::Message::GetText(s32 index)
{
    return LMS_GetText(m_pBinary, index);
}

// 0x00159E34 (name is ours)
s32 libms::Message::GetTextIndex(const char* label)
{
    return LMS_GetTextIndexByLabel(m_pBinary, label);
}

// 0x00159F14 (name is ours)
s32 libms::Message::GetTextNum()
{
    return LMS_GetTextNum(m_pBinary);
}

} // namespace libms
