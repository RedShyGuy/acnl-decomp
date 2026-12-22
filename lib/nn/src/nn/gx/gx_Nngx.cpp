// The nngx functions: the context, the command lists, the display buffers and the initialization
// (one file in the original: they share its globals; file name is ours)
#include "nn/gx/gx_Api.h"
#include "nn/gxlow/CTR/detail/detail_Api.h"
#include "nn/gr/CTR/gr_Registers.h"
#include "nn/gx/detail/gx_Inline.h"
#include "nn/gxlow/CTR/CTR_Api.h"
#include <string.h>
// nngxInitialize: the context, the GL state (the managers of the GL functions in one memory
// block), a first command list, the interrupt handlers and, at the first initialization of the
// GPU module, the hardware registers (GPU and LCD timings).
using namespace nn::gx::detail;

namespace nn {
namespace gx {
namespace detail {
// the allocator of nngxInitialize and the next free names (names are ours)
// 0x00975AAC
GxAllocateFunction s_pAllocate;
// 0x00975AB0
GxFreeFunction s_pFree;
// 0x00975AB4
GLuint s_NextCmdlistName;
// 0x00975AB8
GLuint s_NextDisplaybufferName;
// 0x00975ABC
u8* s_pStateMemory;
// the size of the commands of the GL state set up by nngxInitialize
// 0x00975AC0 (name is ours)
u32 s_InitialCommandSize;
// 0x00AE08C0 (name is ours)
Context s_Context;
} // namespace detail
} // namespace gx
} // namespace nn

namespace {
// the displays (nngxActiveDisplay; names are ours)
const GLenum DISPLAY_0 = 0x400;
const GLenum DISPLAY_1 = 0x401;
const GLenum DISPLAY_BOTH = 0x410;
// the parameters of nngxGetDisplaybufferParameteri (names are ours)
const GLenum DISPLAYBUFFER_ADDRESS = 0x600;
const GLenum DISPLAYBUFFER_FORMAT = 0x601;
const GLenum DISPLAYBUFFER_WIDTH = 0x602;
const GLenum DISPLAYBUFFER_HEIGHT = 0x603;
// the display modes of nngxSetDisplayMode (names are ours)
const GLenum DISPLAY_MODE_0 = 0x700;
const GLenum DISPLAY_MODE_1 = 0x701;
const GLenum DISPLAY_MODE_2 = 0x702;
// the addresses of the VRAM areas (the start moves in applet mode)
const uptr VRAM_A_START = 0x1F000000;
const uptr VRAM_A_START_APPLET = 0x1F180000;
const uptr VRAM_A_END = 0x1F2FFFFF;
const uptr VRAM_B_START = 0x1F300000;
const uptr VRAM_B_START_APPLET = 0x1F380000;
const uptr VRAM_B_END = 0x1F5FFFFF;
// the 3D slider and the 3D LED in the shared page (3dbrew: 3D_SLIDERSTATE, 3D_LEDSTATE)
const uptr SHARED_PAGE_3D_SLIDER = 0x1FF81080;
const uptr SHARED_PAGE_3D_LED = 0x1FF81084;

// a new display buffer with the name in the hash table (sorted); false if the name is taken
inline bool InsertDisplaybuffer(Displaybuffer* pBuffer, GLuint name)
{
    Displaybuffer** ppBucket = &s_Context.m_pDisplaybuffers[name % nn::gx::detail::BUCKET_COUNT];
    Displaybuffer* pHead = *ppBucket;
    if (pHead == NULL) {
        pBuffer->m_Name = name;
        pBuffer->m_pNext = NULL;
        *ppBucket = pBuffer;
        return true;
    }
    if (pHead->m_Name == name) {
        return false;
    }
    if (pHead->m_Name > name) {
        pBuffer->m_Name = name;
        pBuffer->m_pNext = pHead;
        *ppBucket = pBuffer;
        return true;
    }
    Displaybuffer* pPrev = pHead;
    for (Displaybuffer* p = pHead->m_pNext; p != NULL; p = p->m_pNext) {
        if (p->m_Name == name) {
            return false;
        }
        if (p->m_Name > name) {
            pBuffer->m_Name = name;
            pPrev->m_pNext = pBuffer;
            pBuffer->m_pNext = p;
            return true;
        }
        pPrev = p;
    }
    pPrev->m_pNext = pBuffer;
    pBuffer->m_Name = name;
    pBuffer->m_pNext = NULL;
    return true;
}

// a new display buffer object (not in the hash table yet)
inline Displaybuffer* CreateDisplaybuffer()
{
    GxAllocateFunction pAllocate = s_pAllocate;
    Displaybuffer* p = pAllocate != NULL
                           ? static_cast<Displaybuffer*>(pAllocate(nn::gx::detail::MEMORY_AREA_MAIN, nn::gx::detail::MEMORY_PURPOSE_OBJECT, 0, sizeof(Displaybuffer)))
                           : NULL;
    p->m_Name = 0;
    p->m_Address = 0;
    p->m_Format = 0;
    p->m_Width = 0;
    p->m_Height = 0;
    p->m_Area = 0;
    p->m_pNext = NULL;
    return p;
}

// the parameters of nngxGetCmdlistParameteri / nngxSetCmdlistParameteri (names are ours)
const GLenum CMDLIST_RUN_MODE = 0x200;
const GLenum CMDLIST_IS_RUNNING = 0x201;
const GLenum CMDLIST_USED_SIZE = 0x202;
const GLenum CMDLIST_REQUEST_COUNT = 0x203;
const GLenum CMDLIST_BUFFER_SIZE = 0x204;
const GLenum CMDLIST_MAX_REQUEST_COUNT = 0x205;
const GLenum CMDLIST_BUFFER_ADDRESS = 0x206;
const GLenum CMDLIST_NAME = 0x207;
const GLenum CMDLIST_CURRENT_ADDRESS = 0x208;
const GLenum CMDLIST_EXECUTED_SIZE = 0x209;
const GLenum CMDLIST_CURRENT_REQUEST = 0x20A;
const GLenum CMDLIST_REQUEST_ADDRESS = 0x20B;
const GLenum CMDLIST_CURRENT_REQUEST_TYPE = 0x20C;
const GLenum CMDLIST_CURRENT_3D_COMMANDS = 0x20D;
const GLenum CMDLIST_GPU_STATUS = 0x20E;
const GLenum CMDLIST_REQUEST_FLAG = 0x20F;
// the types of the requests as nngxGetCmdlistParameteri returns them (the request types 0-4 in the
// order of the gxlow commands: DMA, 3D commands, memory fill, display transfer, texture copy)
const GLint REQUEST_TYPE_DMA = 0x310;
const GLint REQUEST_TYPE_3D_COMMANDS = 0x311;
const GLint REQUEST_TYPE_MEMORY_FILL = 0x312;
const GLint REQUEST_TYPE_DISPLAY_TRANSFER = 0x313;
const GLint REQUEST_TYPE_TEXTURE_COPY = 0x314;
// the request types (3dbrew GX commands) and flags
const u8 REQUEST_DMA = 0;
const u8 REQUEST_3D_COMMANDS = 1;
const u32 REQUEST_FLAG_SET = 1 << 0;            // 3D commands: nngxSetCmdlistParameteri 0x20F
const u32 REQUEST_FLAG_EXTERNAL = 1 << 1;       // 3D commands: outside the command buffer
const u32 REQUEST_FLAG_NO_CACHE_FLUSH = 1 << 0; // DMA
// the displays of nngxCheckVSync and the largest count (names are ours)
const GLenum VSYNC_DISPLAY_0 = 0x400;
const GLenum VSYNC_DISPLAY_1 = 0x401;
const GLenum VSYNC_DISPLAY_BOTH = 0x402;
const s32 VSYNC_COUNT_MAX = 0x7FFFFFFE;
// a command that does nothing (it aligns the buffer to 16 bytes); the end of the 3D commands
const u32 DUMMY_COMMAND_HEADER = 0x8025E;
const u32 SPLIT_COMMAND_HEADER_0 = 0xF0111;
const u32 SPLIT_COMMAND_HEADER_1 = 0xF0110;
const u32 SPLIT_COMMAND_HEADER_2 = 0xF0010;
const u32 SPLIT_COMMAND_VALUE = 0x12345678;
// the register of the GPU status (nngxGetCmdlistParameteri 0x20E)
const u32 GPU_STATUS_REGISTER = 0x400058;

// the list of the hash table with the name
inline Cmdlist* FindCmdlist(GLuint name)
{
    Cmdlist* p = s_Context.m_pCmdlists[name % nn::gx::detail::BUCKET_COUNT];
    while (p != NULL && p->m_Name != name) {
        p = p->m_pNext;
    }
    return p;
}

// a new list with the name in the hash table (sorted); false if the name is taken
inline bool InsertCmdlist(Cmdlist* pCmdlist, GLuint name)
{
    Cmdlist** ppBucket = &s_Context.m_pCmdlists[name % nn::gx::detail::BUCKET_COUNT];
    Cmdlist* pHead = *ppBucket;
    if (pHead == NULL) {
        pCmdlist->m_Name = name;
        pCmdlist->m_pNext = NULL;
        *ppBucket = pCmdlist;
        return true;
    }
    if (pHead->m_Name == name) {
        return false;
    }
    if (pHead->m_Name > name) {
        pCmdlist->m_Name = name;
        pCmdlist->m_pNext = pHead;
        *ppBucket = pCmdlist;
        return true;
    }
    Cmdlist* pPrev = pHead;
    for (Cmdlist* p = pHead->m_pNext; p != NULL; p = p->m_pNext) {
        if (p->m_Name == name) {
            return false;
        }
        if (p->m_Name > name) {
            pCmdlist->m_Name = name;
            pPrev->m_pNext = pCmdlist;
            pCmdlist->m_pNext = p;
            return true;
        }
        pPrev = p;
    }
    pPrev->m_pNext = pCmdlist;
    pCmdlist->m_Name = name;
    pCmdlist->m_pNext = NULL;
    return true;
}

// a new list object (not in the hash table yet)
inline Cmdlist* CreateCmdlist()
{
    GxAllocateFunction pAllocate = s_pAllocate;
    Cmdlist* p = pAllocate != NULL ? static_cast<Cmdlist*>(pAllocate(nn::gx::detail::MEMORY_AREA_MAIN, nn::gx::detail::MEMORY_PURPOSE_OBJECT, 0, sizeof(Cmdlist)))
                                      : NULL;
    memset(p, 0, sizeof(Cmdlist));
    p->m_RunMode = nn::gx::detail::RUN_MODE_AUTO;
    return p;
}

// writes the used size of the bound list and pads its buffer to 16 bytes
inline void AlignCommandBuffer()
{
    Cmdlist* pCmdlist = s_Context.m_pBoundCmdlist;
    u32* pCurrent = s_pCommandBufferCurrent;
    u32 used = reinterpret_cast<u8*>(pCurrent) - pCmdlist->m_pBuffer;
    pCmdlist->m_UsedSize = used;
    if ((used & 8) != 0 && pCurrent < s_pCommandBufferEnd) {
        pCurrent[0] = 0;
        pCurrent[1] = DUMMY_COMMAND_HEADER;
        s_pCommandBufferCurrent = pCurrent + 2;
    }
}

// the end of the 3D commands of a request: three commands, before them a dummy command that
// keeps the size a multiple of 16 (m_UsedSize is the size without them)
inline void FinishCommandsInline(Cmdlist* pCmdlist)
{
    u32* pCurrent = s_pCommandBufferCurrent;
    u32 used = pCmdlist->m_UsedSize;
    if ((used & 8) != 0) {
        pCmdlist->m_UsedSize = used + 3 * 8;
    } else {
        pCmdlist->m_UsedSize = used + 4 * 8;
        if (pCurrent < s_pCommandBufferEnd) {
            pCurrent[0] = 0;
            pCurrent[1] = DUMMY_COMMAND_HEADER;
            s_pCommandBufferCurrent = pCurrent + 2;
        }
    }
    PutCommand(1, SPLIT_COMMAND_HEADER_0);
    PutCommand(1, SPLIT_COMMAND_HEADER_1);
    PutCommand(SPLIT_COMMAND_VALUE, SPLIT_COMMAND_HEADER_2);
}

// the commands since the last request as a request
inline void FlushCommandsInline(Cmdlist* pCmdlist)
{
    FinishCommandsInline(pCmdlist);
    CmdlistRequest* pRequest = &pCmdlist->m_pRequests[pCmdlist->m_RequestCount];
    pRequest->m_Type = REQUEST_3D_COMMANDS;
    pRequest->m_Commands.m_Address = reinterpret_cast<u32>(pCmdlist->m_pBuffer + pCmdlist->m_FlushedSize);
    pRequest->m_Commands.m_Size = pCmdlist->m_UsedSize - pCmdlist->m_FlushedSize;
    if (pCmdlist->m_pSubroutine != NULL) {
        nn::gx::detail::FinishSubroutine(pCmdlist, pRequest);
    }
    pRequest->m_Commands.m_Flags &= ~REQUEST_FLAG_EXTERNAL;
    if (pCmdlist->m_IsRequestFlagSet) {
        pRequest->m_Commands.m_Flags |= REQUEST_FLAG_SET;
    }
    pCmdlist->m_FlushedSize = pCmdlist->m_UsedSize;
    AddRequestInline(pCmdlist);
}

// the anti-aliasing modes of a display transfer (names are ours)
const GLenum AA_MODE_NONE = 0x500;
const GLenum AA_MODE_2X1 = 0x501;
const GLenum AA_MODE_2X2 = 0x502;
const GLenum FORMAT_RGBA8 = 0x8058;
// the memory of the GL state and the places of its parts
const GLsizei STATE_MEMORY_SIZE = 0x30FC;
const u32 FB_MANAGER_OFFSET = 0x868;
const u32 VB_MANAGER_OFFSET = 0x878;
const u32 SHADER_MANAGER_OFFSET = 0x10CC;
const u32 TEXTURE_MANAGER_OFFSET = 0x2840;
const u32 STATE_VALIDATOR_OFFSET = 0x30EC;
// the first command list of nngxInitialize (deleted again at the end)
const GLsizei INITIAL_BUFFER_SIZE = 0x10000;
const GLsizei INITIAL_REQUEST_COUNT = 16;
// the first display transfer: 128 x 128 from the end of VRAM B into a buffer of the process
const GLsizei FIRST_TRANSFER_SIZE = 0x8010;
const u32 FIRST_TRANSFER_SOURCE_OFFSET = 0x7FFF;
const u32 FIRST_TRANSFER_EDGE = 128;

inline void WriteRegister(u32 address, u32 value)
{
    u32 data = value;
    GSPGPU_WriteHWRegs(address, &data, sizeof(data));
}

inline void WriteRegisterWithMask(u32 address, u32 value, u32 mask)
{
    u32 data[2] = {value, mask};
    nngxlowWriteHWRegsWithMask(address, &data[0], &data[1], sizeof(u32));
}

// the registers of the GPU and the timings of the LCDs (the addresses of the GPU module: 0x400400
// and 0x400500 are the two LCD controllers of 3dbrew "GPU/External Registers")
inline void InitializeHardware()
{
    WriteRegister(0x401000, 0);
    WriteRegister(0x401080, 0x12345678);
    WriteRegister(0x4010C0, 0xFFFFFFF0);
    WriteRegister(0x4010D0, 1);
    // the upper screen
    WriteRegister(0x400400, 0x1C2);
    WriteRegister(0x400404, 0xD1);
    WriteRegister(0x400408, 0x1C1);
    WriteRegister(0x40040C, 0x1C1);
    WriteRegister(0x400410, 0);
    WriteRegister(0x400414, 0xCF);
    WriteRegister(0x400418, 0xD1);
    WriteRegister(0x40041C, 0x1C501C1);
    WriteRegister(0x400420, 0x10000);
    WriteRegister(0x400424, 0x19D);
    WriteRegister(0x400428, 2);
    WriteRegister(0x40042C, 0x192);
    WriteRegister(0x400430, 0x192);
    WriteRegister(0x400434, 0x192);
    WriteRegister(0x400438, 1);
    WriteRegister(0x40043C, 2);
    WriteRegister(0x400440, 0x1960192);
    WriteRegister(0x400444, 0);
    WriteRegister(0x400448, 0);
    WriteRegister(0x40045C, 0x19000F0);
    WriteRegister(0x400460, 0x1C100D1);
    WriteRegister(0x400464, 0x1920002);
    WriteRegister(0x400470, 0x80340);
    WriteRegister(0x40049C, 0);
    // the lower screen
    WriteRegister(0x400500, 0x1C2);
    WriteRegister(0x400504, 0xD1);
    WriteRegister(0x400508, 0x1C1);
    WriteRegister(0x40050C, 0x1C1);
    WriteRegister(0x400510, 0xCD);
    WriteRegister(0x400514, 0xCF);
    WriteRegister(0x400518, 0xD1);
    WriteRegister(0x40051C, 0x1C501C1);
    WriteRegister(0x400520, 0x10000);
    WriteRegister(0x400524, 0x19D);
    WriteRegister(0x400528, 0x52);
    WriteRegister(0x40052C, 0x192);
    WriteRegister(0x400530, 0x192);
    WriteRegister(0x400534, 0x4F);
    WriteRegister(0x400538, 0x50);
    WriteRegister(0x40053C, 0x52);
    WriteRegister(0x400540, 0x1980194);
    WriteRegister(0x400544, 0);
    WriteRegister(0x400548, 0x11);
    WriteRegister(0x40055C, 0x14000F0);
    WriteRegister(0x400560, 0x1C100D1);
    WriteRegister(0x400564, 0x1920052);
    WriteRegister(0x400570, 0x80300);
    WriteRegister(0x40059C, 0);
    // the framebuffer addresses of both screens
    WriteRegister(0x400468, 0x18300000);
    WriteRegister(0x40046C, 0x18300000);
    WriteRegister(0x400568, 0x18300000);
    WriteRegister(0x40056C, 0x18300000);
    WriteRegister(0x400494, 0x18300000);
    WriteRegister(0x400498, 0x18300000);
    WriteRegister(0x400478, 1);
    WriteRegister(0x400578, 1);
    WriteRegisterWithMask(0x400C18, 0, 0xFF00);
    WriteRegister(0x400004, 0x70100);
    WriteRegisterWithMask(0x40001C, 0, 0xFF);
    WriteRegisterWithMask(0x40002C, 0, 0xFF);
    WriteRegister(0x400050, 0x22221200);
    WriteRegisterWithMask(0x400054, 0xFF2, 0xFFFF);
    WriteRegister(0x400474, 0x10501);
    WriteRegister(0x400574, 0x10501);
}
} // namespace

// 0x0011F35C | nintendogs:bytes [tier B]
extern "C" void nngxEnableCmdlistCallback(GLint request)
{
    Cmdlist* pCmdlist = s_Context.m_pBoundCmdlist;
    if (pCmdlist == NULL) {
        return;
    }
    if (request == -1) {
        pCmdlist->m_IsCallbackEnabledAll = true;
    } else {
        pCmdlist->m_pRequests[request - 1].m_IsCallbackEnabled = true;
    }
}

// 0x0011F398 | nintendogs:bytes [tier B]
extern "C" void nngxSetCmdlistCallback(void (*pCallback)(GLint))
{
    Cmdlist* pCmdlist = s_Context.m_pBoundCmdlist;
    if (pCmdlist != NULL) {
        pCmdlist->m_pCallback = pCallback;
    }
}

// 0x001216A0 | nintendogs:bytes [tier A]
extern "C" void nngxActiveDisplay(GLenum display)
{
    if (display == DISPLAY_0) {
        s_Context.m_ActiveDisplay = 0;
    } else if (display == DISPLAY_1) {
        s_Context.m_ActiveDisplay = 1;
    } else if (display == DISPLAY_BOTH) {
        s_Context.m_ActiveDisplay = 2;
    }
}

// 0x001216D0 | nintendogs:bytes [tier A]
extern "C" void nngxBindCmdlist(GLuint name)
{
    Cmdlist* pCmdlist = FindCmdlist(name);
    if (pCmdlist == NULL && name != 0) {
        pCmdlist = CreateCmdlist();
        InsertCmdlist(pCmdlist, name);
    }
    Cmdlist* pOld = s_Context.m_pBoundCmdlist;
    if (pOld != NULL) {
        pOld->m_UsedSize = reinterpret_cast<u8*>(s_pCommandBufferCurrent) - pOld->m_pBuffer;
    }
    s_Context.m_pBoundCmdlist = pCmdlist;
    if (pCmdlist != NULL && pCmdlist->m_pBuffer != NULL) {
        s_pCommandBufferCurrent = reinterpret_cast<u32*>(pCmdlist->m_pBuffer + pCmdlist->m_UsedSize);
        s_pCommandBufferEnd = reinterpret_cast<u32*>(pCmdlist->m_pBuffer + pCmdlist->m_BufferSize);
    } else {
        s_pCommandBufferEnd = NULL;
        s_pCommandBufferCurrent = NULL;
    }
}

// 0x00121894 | nintendogs:bytes [tier A]
extern "C" void nngxBindDisplaybuffer(GLuint name)
{
    Displaybuffer* pBuffer = s_Context.m_pDisplaybuffers[name % nn::gx::detail::BUCKET_COUNT];
    while (pBuffer != NULL && pBuffer->m_Name != name) {
        pBuffer = pBuffer->m_pNext;
    }
    if (name != 0 && pBuffer == NULL) {
        pBuffer = CreateDisplaybuffer();
        InsertDisplaybuffer(pBuffer, name);
    }
    s_Context.m_pBoundDisplaybuffers[s_Context.m_ActiveDisplay] = pBuffer;
}

// 0x0012199C | nintendogs:callgraph [tier A]
extern "C" void nngxCmdlistStorage(GLsizei bufferSize, GLsizei requestCount)
{
    nn::gx::detail::CmdlistStorageInline(bufferSize, requestCount);
}

// 0x00121A84 | nintendogs:callgraph [tier A]
extern "C" void nngxDisplaybufferStorage(GLenum format, GLsizei width, GLsizei height, GLenum area)
{
    Displaybuffer* pBuffer = s_Context.m_pBoundDisplaybuffers[s_Context.m_ActiveDisplay];
    u32 bytesPerPixel;
    if (format == FORMAT_RGB8) {
        bytesPerPixel = 3;
    } else if (format == FORMAT_RGBA4 || format == FORMAT_RGB5_A1 || format == FORMAT_RGB565) {
        bytesPerPixel = 2;
    } else {
        return;
    }
    if (area != nn::gx::detail::MEMORY_AREA_MAIN && area != nn::gx::detail::MEMORY_AREA_VRAM_A && area != nn::gx::detail::MEMORY_AREA_VRAM_B) {
        return;
    }
    if (pBuffer->m_Address != 0 && s_pFree != NULL) {
        s_pFree(pBuffer->m_Area, nn::gx::detail::MEMORY_PURPOSE_DISPLAYBUFFER, pBuffer->m_Name, reinterpret_cast<void*>(pBuffer->m_Address));
    }
    void* pAddress = s_pAllocate != NULL
                         ? s_pAllocate(area, nn::gx::detail::MEMORY_PURPOSE_DISPLAYBUFFER, pBuffer->m_Name, bytesPerPixel * width * height)
                         : NULL;
    pBuffer->m_Area = area;
    pBuffer->m_Address = reinterpret_cast<u32>(pAddress);
    pBuffer->m_Format = format;
    pBuffer->m_Width = width;
    pBuffer->m_Height = height;
}

// 0x00121B48 | nintendogs:bytes [tier A]
extern "C" void nngxGenCmdlists(GLsizei n, GLuint* pNames)
{
    for (GLsizei i = 0; i < n; i++) {
        Cmdlist* pCmdlist = CreateCmdlist();
        GLuint name = s_NextCmdlistName;
        while (!InsertCmdlist(pCmdlist, name)) {
            name++;
        }
        pNames[i] = name;
        s_NextCmdlistName = name + 1;
    }
}

// 0x00121C7C | nintendogs:bytes [tier A]
extern "C" void nngxGenDisplaybuffers(GLsizei n, GLuint* pNames)
{
    for (GLsizei i = 0; i < n; i++) {
        Displaybuffer* pBuffer = CreateDisplaybuffer();
        GLuint name = s_NextDisplaybufferName;
        while (!InsertDisplaybuffer(pBuffer, name)) {
            name++;
        }
        pNames[i] = name;
        s_NextDisplaybufferName = name + 1;
    }
}

// 0x00121DB4 | nintendogs:bytes [tier A]
extern "C" uptr nngxGetVramEndAddr(GLenum area)
{
    // (the end is the same in applet mode; the original asks anyway)
    if (area == nn::gx::detail::MEMORY_AREA_VRAM_A) {
        nn::gxlow::CTR::detail::IsAppletMode();
        return VRAM_A_END;
    }
    if (area == nn::gx::detail::MEMORY_AREA_VRAM_B) {
        nn::gxlow::CTR::detail::IsAppletMode();
        return VRAM_B_END;
    }
    return 0;
}

// 0x00121DF0 | nintendogs:bytes [tier A]
extern "C" uptr nngxGetVramStartAddr(GLenum area)
{
    if (area == nn::gx::detail::MEMORY_AREA_VRAM_A) {
        return nn::gxlow::CTR::detail::IsAppletMode() ? VRAM_A_START_APPLET : VRAM_A_START;
    }
    if (area == nn::gx::detail::MEMORY_AREA_VRAM_B) {
        return nn::gxlow::CTR::detail::IsAppletMode() ? VRAM_B_START_APPLET : VRAM_B_START;
    }
    return 0;
}

// 0x00121E40 | nintendogs:callgraph [tier A]
extern "C" GLboolean nngxInitialize(GxAllocateFunction pAllocate, GxFreeFunction pFree)
{
    GLuint name = 1;
    if (pAllocate == NULL || pFree == NULL || s_Context.m_IsInitialized) {
        return 0;
    }
    memset(&s_Context, 0, 0x180);
    s_Context.m_DisplayHeights[0] = 240;
    s_Context.m_DisplayHeights[1] = 240;
    s_Context.m_DisplayWidths[0] = 400;
    s_Context.m_DisplayWidths[1] = 320;
    s_NextDisplaybufferName = 1;
    s_NextCmdlistName = 1;
    s_pAllocate = pAllocate;
    s_pFree = pFree;
    s_Context.m_DisplayMode = DISPLAY_MODE_0;

    u8* pTemporary;
    bool isFirst;
    u8* pState = static_cast<u8*>(pAllocate(MEMORY_AREA_MAIN, MEMORY_PURPOSE_OBJECT, 0, STATE_MEMORY_SIZE));
    s_pStateMemory = pState;
    if (pState == NULL) {
        goto failed;
    }
    if (__sta_initializeState(pState, pState + STATE_VALIDATOR_OFFSET) < 0) {
        goto failed;
    }
    if (__fb_initializeFBManager(pState + FB_MANAGER_OFFSET) < 0) {
        goto failed;
    }
    if (__vb_initializeVBManager(pState + VB_MANAGER_OFFSET) < 0) {
        goto failed;
    }
    if (__shm_initializeShaderManager(pState + SHADER_MANAGER_OFFSET) < 0) {
        goto failed;
    }
    if (__tx_initializeTexManager(pState + TEXTURE_MANAGER_OFFSET) < 0) {
        goto failed;
    }
    glGetError();

    // a command list for the commands of the GL state and the first requests
    nngxBindCmdlist(name);
    CmdlistStorageInline(INITIAL_BUFFER_SIZE, INITIAL_REQUEST_COUNT);
    if (s_Context.m_pBoundCmdlist != NULL) {
        s_Context.m_pBoundCmdlist->m_RunMode = RUN_MODE_AUTO;
    }
    if (glGetError() != 0) {
        goto failed;
    }
    if (__vldtr_initializeStateValidator(reinterpret_cast<StateValidator*>(pState + STATE_VALIDATOR_OFFSET)) < 0) {
        goto failed;
    }
    {
        Cmdlist* pCmdlist = s_Context.m_pBoundCmdlist;
        u32 used = reinterpret_cast<u8*>(s_pCommandBufferCurrent) - pCmdlist->m_pBuffer;
        pCmdlist->m_UsedSize = used;
        s_InitialCommandSize = used;
    }

    nn::gxlow::CTR::Initialize();
    isFirst = nngxlowIsFirstInitialization();
    s_Context.m_MaxSpeculativeRequests = nngxlowGetNumSpeculativeRequests();
    nngxlowRegisterInterruptHandler(OnPsc0Interrupt, NN_GXLOW_INTERRUPT_PSC0);
    nngxlowRegisterInterruptHandler(OnPsc1Interrupt, NN_GXLOW_INTERRUPT_PSC1);
    nngxlowRegisterInterruptHandler(OnVBlankTopInterrupt, NN_GXLOW_INTERRUPT_VBLANK_TOP);
    nngxlowRegisterInterruptHandler(OnVBlankBottomInterrupt, NN_GXLOW_INTERRUPT_VBLANK_BOTTOM);
    nngxlowRegisterInterruptHandler(OnPpfInterrupt, NN_GXLOW_INTERRUPT_PPF);
    nngxlowRegisterInterruptHandler(OnP3dInterrupt, NN_GXLOW_INTERRUPT_P3D);
    nngxlowRegisterInterruptHandler(OnDmaInterrupt, NN_GXLOW_INTERRUPT_DMA);

    if (isFirst) {
        InitializeHardware();
        nngxSplitDrawCmdlist();
        // a display transfer from the end of VRAM B into a buffer of the process
        Cmdlist* pCmdlist = s_Context.m_pBoundCmdlist;
        CmdlistRequest* pRequest = &pCmdlist->m_pRequests[pCmdlist->m_RequestCount];
        pRequest->m_Type = 3;
        pRequest->m_Transfer.m_InputFormat = 4;
        pRequest->m_Transfer.m_Source = nngxGetVramEndAddr(MEMORY_AREA_VRAM_B) - FIRST_TRANSFER_SOURCE_OFFSET;
        if (s_pAllocate == NULL) {
            goto failed;
        }
        pTemporary = static_cast<u8*>(s_pAllocate(MEMORY_AREA_MAIN, MEMORY_PURPOSE_OBJECT, 0, FIRST_TRANSFER_SIZE));
        if (pTemporary == NULL) {
            goto failed;
        }
        pRequest->m_Transfer.m_Destination = reinterpret_cast<u32>(pTemporary);
        if ((reinterpret_cast<u32>(pTemporary) & 15) != 0) {
            pRequest->m_Transfer.m_Destination = reinterpret_cast<u32>(pTemporary) + 16 - (reinterpret_cast<u32>(pTemporary) & 15);
        }
        pRequest->m_Transfer.m_SourceWidth = FIRST_TRANSFER_EDGE;
        pRequest->m_Transfer.m_SourceHeight = FIRST_TRANSFER_EDGE;
        pRequest->m_Transfer.m_DestinationWidth = FIRST_TRANSFER_EDGE;
        pRequest->m_Transfer.m_DestinationHeight = FIRST_TRANSFER_EDGE;
        pRequest->m_Transfer.m_IsLinearOutput = false;
        pRequest->m_Transfer.m_IsTiledOutput = false;
        pRequest->m_Transfer.m_OutputFormat = 4;
        pRequest->m_Transfer.m_IsFlipped = false;
        pRequest->m_Transfer.m_Scaling = 0;
        pRequest->m_Transfer.m_IsBlock32 = false;
        pCmdlist->m_RequestCount++;
    } else {
        nngxSplitDrawCmdlist();
    }

    // the commands run, then the list is deleted again
    RunCmdlistInline();
    WaitCmdlistDoneInline();
    if (isFirst && s_pFree != NULL) {
        s_pFree(MEMORY_AREA_MAIN, MEMORY_PURPOSE_OBJECT, 0, pTemporary);
    }
    StopCmdlistInline();
    nngxBindCmdlist(0);
    nngxDeleteCmdlists(1, &name);
    s_Context.m_IsInitialized = true;
    return 1;

failed:
    nngxDeleteCmdlists(1, &name);
    return 0;
}

// 0x00122AE4 | nintendogs:bytes [tier A]
extern "C" void nngxSetDisplayMode(GLenum mode)
{
    if (s_Context.m_DisplayMode == mode) {
        return;
    }
    if (mode == DISPLAY_MODE_0) {
        s_Context.m_DisplayWidths[0] = 400;
    } else if (mode == DISPLAY_MODE_1) {
        s_Context.m_DisplayWidths[0] = 800;
    } else if (mode == DISPLAY_MODE_2) {
        s_Context.m_DisplayWidths[0] = 400;
    } else {
        return;
    }
    s_Context.m_DisplayMode = mode;
}

// 0x00127DAC | nintendogs:bytes [tier A]
extern "C" void nngxDeleteCmdlists(GLsizei n, const GLuint* pNames)
{
    for (GLsizei i = 0; i < n; i++) {
        GLuint name = pNames[i];
        if (name == 0) {
            continue;
        }
        Cmdlist* pPrev = NULL;
        Cmdlist* pCmdlist = s_Context.m_pCmdlists[name % nn::gx::detail::BUCKET_COUNT];
        while (pCmdlist != NULL && name > pCmdlist->m_Name) {
            pPrev = pCmdlist;
            pCmdlist = pCmdlist->m_pNext;
        }
        if (pCmdlist == NULL || pCmdlist->m_Name != name) {
            continue;
        }
        if (s_Context.m_pRunningCmdlist == pCmdlist) {
            s_Context.m_pRunningCmdlist = NULL;
            s_Context.m_IsRunRequested = false;
        }
        if (s_Context.m_pBoundCmdlist == pCmdlist) {
            s_pCommandBufferEnd = NULL;
            s_pCommandBufferCurrent = NULL;
            s_Context.m_pBoundCmdlist = NULL;
        }
        if (pCmdlist->m_pBuffer != NULL && s_pFree != NULL) {
            s_pFree(nn::gx::detail::MEMORY_AREA_MAIN, nn::gx::detail::MEMORY_PURPOSE_CMDLIST, pCmdlist->m_Name, pCmdlist->m_pBuffer);
        }
        // the name can be given again
        if (pNames[i] < s_NextCmdlistName) {
            s_NextCmdlistName = pNames[i];
        }
        if (pPrev != NULL) {
            pPrev->m_pNext = pCmdlist->m_pNext;
        } else {
            s_Context.m_pCmdlists[pNames[i] % nn::gx::detail::BUCKET_COUNT] = s_Context.m_pCmdlists[pNames[i] % nn::gx::detail::BUCKET_COUNT]->m_pNext;
        }
        if (s_pFree != NULL) {
            s_pFree(nn::gx::detail::MEMORY_AREA_MAIN, nn::gx::detail::MEMORY_PURPOSE_OBJECT, 0, pCmdlist);
        }
    }
}

// 0x00127EF0 | libgarden [tier A]
extern "C" void nngxGetCmdlistParameteri(GLenum name, GLint* pParameter)
{
    Cmdlist* pCmdlist = s_Context.m_pBoundCmdlist;
    switch (name) {
    case CMDLIST_RUN_MODE:
        *pParameter = pCmdlist->m_RunMode;
        break;
    case CMDLIST_IS_RUNNING:
        *pParameter = s_Context.m_pRunningCmdlist == pCmdlist && s_Context.m_IsRunning ? 1 : 0;
        break;
    case CMDLIST_USED_SIZE: {
        u32 used = reinterpret_cast<u8*>(s_pCommandBufferCurrent) - pCmdlist->m_pBuffer;
        pCmdlist->m_UsedSize = used;
        *pParameter = used;
        break;
    }
    case CMDLIST_REQUEST_COUNT:
        *pParameter = pCmdlist->m_RequestCount;
        break;
    case CMDLIST_BUFFER_SIZE:
        *pParameter = pCmdlist->m_BufferSize;
        break;
    case CMDLIST_MAX_REQUEST_COUNT:
        *pParameter = pCmdlist->m_MaxRequestCount;
        break;
    case CMDLIST_BUFFER_ADDRESS:
        *pParameter = reinterpret_cast<GLint>(pCmdlist->m_pBuffer);
        break;
    case CMDLIST_NAME:
        *pParameter = pCmdlist != NULL ? pCmdlist->m_Name : 0;
        break;
    case CMDLIST_CURRENT_ADDRESS:
        *pParameter = reinterpret_cast<GLint>(s_pCommandBufferCurrent);
        break;
    case CMDLIST_EXECUTED_SIZE:
        *pParameter = pCmdlist->m_ExecutedSize;
        break;
    case CMDLIST_CURRENT_REQUEST:
        *pParameter = pCmdlist->m_CurrentRequest;
        break;
    case CMDLIST_REQUEST_ADDRESS:
        *pParameter = reinterpret_cast<GLint>(pCmdlist->m_pRequests);
        break;
    case CMDLIST_CURRENT_REQUEST_TYPE:
        if (pCmdlist->m_RequestCount > pCmdlist->m_CurrentRequest) {
            switch (pCmdlist->m_pRequests[pCmdlist->m_CurrentRequest].m_Type) {
            case 0:
                *pParameter = REQUEST_TYPE_DMA;
                break;
            case 1:
                *pParameter = REQUEST_TYPE_3D_COMMANDS;
                break;
            case 2:
                *pParameter = REQUEST_TYPE_MEMORY_FILL;
                break;
            case 3:
                *pParameter = REQUEST_TYPE_DISPLAY_TRANSFER;
                break;
            case 4:
                *pParameter = REQUEST_TYPE_TEXTURE_COPY;
                break;
            default:
                break;
            }
        }
        break;
    case CMDLIST_CURRENT_3D_COMMANDS:
        if (pCmdlist->m_RequestCount > pCmdlist->m_CurrentRequest && pCmdlist->m_pRequests[pCmdlist->m_CurrentRequest].m_Type == 1) {
            pParameter[0] = pCmdlist->m_pRequests[pCmdlist->m_CurrentRequest].m_Commands.m_Address;
            pParameter[1] = pCmdlist->m_pRequests[pCmdlist->m_CurrentRequest].m_Commands.m_Size;
        }
        break;
    case CMDLIST_GPU_STATUS:
        GSPGPU_ReadHWRegs(GPU_STATUS_REGISTER, pParameter, sizeof(GLint));
        break;
    default:
        break;
    }
}

// 0x001280C8 | nintendogs:bytes [tier A]
extern "C" void nngxMoveCommandbufferPointer(GLint offset)
{
    s_pCommandBufferCurrent = reinterpret_cast<u32*>(reinterpret_cast<u8*>(s_pCommandBufferCurrent) + offset);
}

// 0x001280E0 | nintendogs:bytes [tier A]
extern "C" void nngxSplitDrawCmdlist()
{
    Cmdlist* pCmdlist = s_Context.m_pBoundCmdlist;
    pCmdlist->m_UsedSize = reinterpret_cast<u8*>(s_pCommandBufferCurrent) - pCmdlist->m_pBuffer;
    FlushCommandsInline(pCmdlist);
}

// 3D commands outside the command buffer: copied into it, or a request of their own
// 0x007B1630 | nintendogs:bytes [tier B]
extern "C" void nngxAdd3DCommand(const GLvoid* pCommands, GLsizei size, GLboolean copy)
{
    Cmdlist* pCmdlist = s_Context.m_pBoundCmdlist;
    u32 used = reinterpret_cast<u8*>(s_pCommandBufferCurrent) - pCmdlist->m_pBuffer;
    pCmdlist->m_UsedSize = used;
    if (copy) {
        memcpy(s_pCommandBufferCurrent, pCommands, size);
        s_pCommandBufferCurrent = reinterpret_cast<u32*>(reinterpret_cast<u8*>(s_pCommandBufferCurrent) + (size & ~3));
        return;
    }
    if (pCmdlist->m_FlushedSize != used) {
        nngxSplitDrawCmdlist();
    }
    if (pCmdlist->m_FlushedSize != pCmdlist->m_UsedSize) {
        return;
    }
    CmdlistRequest* pRequest = &pCmdlist->m_pRequests[pCmdlist->m_RequestCount];
    pRequest->m_Type = REQUEST_3D_COMMANDS;
    pRequest->m_Commands.m_Size = size;
    pRequest->m_Commands.m_Address = reinterpret_cast<u32>(pCommands);
    pRequest->m_Commands.m_Flags |= REQUEST_FLAG_EXTERNAL;
    AddRequestInline(pCmdlist);
}

// 0x007B1710 | nintendogs:callseq-callee [tier A]
extern "C" void nngxAddB2LTransferCommand(const GLvoid* pSource, GLsizei sourceWidth, GLsizei sourceHeight, GLenum sourceFormat, GLvoid* pDestination,
                                          GLsizei destinationWidth, GLsizei destinationHeight, GLenum destinationFormat, GLenum aaMode, GLboolean isFlipped,
                                          GLsizei blockSize)
{
    nn::gx::detail::AddDisplayTransferRequest(s_Context.m_pBoundCmdlist, reinterpret_cast<u32>(pSource), sourceWidth, sourceHeight, sourceFormat,
                                              reinterpret_cast<u32>(pDestination), destinationWidth, destinationHeight, destinationFormat, aaMode,
                                              isFlipped, blockSize);
}

// 0x007B175C | fefates:bytes [tier B]
extern "C" void nngxAddMemoryFillCommand(unsigned int address0, unsigned int size0, unsigned int value0, unsigned int width0,
                                         unsigned int address1, unsigned int size1, unsigned int value1, unsigned int width1)
{
    nn::gx::detail::AddMemoryFillRequest(s_Context.m_pBoundCmdlist, address0, size0, value0, width0, address1, size1, value1, width1);
}

// saved commands as a subroutine of the bound list: the GPU jumps to them through command buffer channel 0 and comes
// back through channel 1 (the commands must end with a kick of channel 1, see nn::gr::CTR::MakeChannelKickCommand); the
// return address is behind the five register writes, 16 byte aligned (registers 0x238-0x23C after 3dbrew "GPU/Internal
// Registers"; the size of the way back is filled in by the next subroutine or FinishSubroutine; name is ours)
// 0x007B17A8 (name is ours)
extern "C" void nngxAddSubroutineCall(const GLvoid* pCommands, GLsizei size)
{
    Cmdlist* pCmdlist = s_Context.m_pBoundCmdlist;
    u32* pCurrent = s_pCommandBufferCurrent;
    u32 used = reinterpret_cast<u8*>(pCurrent) - pCmdlist->m_pBuffer;
    pCmdlist->m_UsedSize = used;
    if ((used & 8) != 0) {
        pCmdlist->m_UsedSize = used + 3 * 8;
    } else {
        pCmdlist->m_UsedSize = used + 4 * 8;
        if (pCurrent < s_pCommandBufferEnd) {
            pCurrent[0] = 0;
            pCurrent[1] = DUMMY_COMMAND_HEADER;
            s_pCommandBufferCurrent = pCurrent + 2;
        }
    }
    u32 values[5];
    values[0] = size >> 3;
    values[1] = 0;
    values[2] = nngxlowGetPhysicalAddr(reinterpret_cast<uptr>(pCommands)) >> 3;
    values[3] = nngxlowGetPhysicalAddr(reinterpret_cast<uptr>(pCmdlist->m_pBuffer + pCmdlist->m_UsedSize)) >> 3;
    values[4] = 1;
    if (pCmdlist->m_SubroutineSize == 0) {
        pCmdlist->m_SubroutineSize = pCmdlist->m_UsedSize - pCmdlist->m_FlushedSize;
    }
    if (pCmdlist->m_pSubroutine != NULL) {
        pCmdlist->m_pSubroutine[2] =
            static_cast<u32>(reinterpret_cast<u8*>(s_pCommandBufferCurrent) - reinterpret_cast<u8*>(pCmdlist->m_pSubroutine)) >> 3;
    }
    pCmdlist->m_pSubroutine = s_pCommandBufferCurrent;
    __cb_writeRegs(REG_CMDBUF_SIZE0, 5, values);
}

// 0x007B18A4 | nintendogs:callgraph [tier A]
extern "C" void nngxAddVramDmaCommand(const GLvoid* pSource, GLvoid* pDestination, GLsizei size)
{
    Cmdlist* pCmdlist = s_Context.m_pBoundCmdlist;
    CmdlistRequest* pRequest = &pCmdlist->m_pRequests[pCmdlist->m_RequestCount];
    pRequest->m_Type = REQUEST_DMA;
    pRequest->m_Dma.m_Source = reinterpret_cast<u32>(pSource);
    pRequest->m_Dma.m_Destination = reinterpret_cast<u32>(pDestination);
    pRequest->m_Dma.m_Size = size;
    AddRequestInline(pCmdlist);
}

// 0x007B1918 | fefates:bytes [tier B]
extern "C" void nngxAddVramDmaCommandNoCacheFlush(const GLvoid* pSource, GLvoid* pDestination, GLsizei size)
{
    Cmdlist* pCmdlist = s_Context.m_pBoundCmdlist;
    CmdlistRequest* pRequest = &pCmdlist->m_pRequests[pCmdlist->m_RequestCount];
    pRequest->m_Type = REQUEST_DMA;
    pRequest->m_Dma.m_Source = reinterpret_cast<u32>(pSource);
    pRequest->m_Dma.m_Destination = reinterpret_cast<u32>(pDestination);
    pRequest->m_Dma.m_Size = size;
    pRequest->m_Dma.m_Flags |= REQUEST_FLAG_NO_CACHE_FLUSH;
    AddRequestInline(pCmdlist);
}

// the number of VSyncs of a display (of both: the smaller one; the counters run up to
// 0x7FFFFFFE, then start at 0 again)
// 0x007B199C | fefates:bytes [tier B]
extern "C" GLint nngxCheckVSync(GLenum display)
{
    if (display == VSYNC_DISPLAY_0) {
        return s_Context.m_VSyncCounts[0];
    }
    if (display == VSYNC_DISPLAY_1) {
        return s_Context.m_VSyncCounts[1];
    }
    if (display != VSYNC_DISPLAY_BOTH) {
        return 0;
    }
    if (s_Context.m_VSyncCounts[0] == s_Context.m_VSyncCounts[1]) {
        return s_Context.m_VSyncCounts[0];
    }
    if (s_Context.m_VSyncCounts[0] == VSYNC_COUNT_MAX && s_Context.m_VSyncCounts[1] == 0) {
        return VSYNC_COUNT_MAX + 1;
    }
    if (s_Context.m_VSyncCounts[1] == VSYNC_COUNT_MAX && s_Context.m_VSyncCounts[0] == 0) {
        return VSYNC_COUNT_MAX + 1;
    }
    if (s_Context.m_VSyncCounts[1] <= s_Context.m_VSyncCounts[0]) {
        return s_Context.m_VSyncCounts[1];
    }
    return s_Context.m_VSyncCounts[0];
}

// the requests and the commands of the bound list are dropped (the buffers stay)
// 0x007B1A2C | nintendogs:bytes [tier A]
extern "C" void nngxClearCmdlist()
{
    Cmdlist* pCmdlist = s_Context.m_pBoundCmdlist;
    if (pCmdlist == NULL) {
        return;
    }
    if (pCmdlist->m_pBuffer == NULL && pCmdlist->m_pRequests == NULL) {
        return;
    }
    memset(pCmdlist->m_pRequests, 0, pCmdlist->m_RequestCount * sizeof(CmdlistRequest));
    pCmdlist->m_UsedSize = 0;
    pCmdlist->m_ExecutedSize = 0;
    pCmdlist->m_RequestCount = 0;
    pCmdlist->m_CurrentRequest = 0;
    pCmdlist->m_FlushedSize = 0;
    pCmdlist->m_IssuedRequestCount = 0;
    pCmdlist->m_pSubroutine = NULL;
    pCmdlist->m_SubroutineSize = 0;
    s_pCommandBufferCurrent = reinterpret_cast<u32*>(pCmdlist->m_pBuffer);
    s_pCommandBufferEnd = reinterpret_cast<u32*>(pCmdlist->m_pBuffer + pCmdlist->m_BufferSize);
}

// the commands since the last request as a request (if there are any)
// 0x007B1ABC | nintendogs:bytes [tier A]
extern "C" void nngxFlush3DCommand()
{
    Cmdlist* pCmdlist = s_Context.m_pBoundCmdlist;
    pCmdlist->m_UsedSize = reinterpret_cast<u8*>(s_pCommandBufferCurrent) - pCmdlist->m_pBuffer;
    if (pCmdlist->m_FlushedSize == pCmdlist->m_UsedSize) {
        return;
    }
    FlushCommandsInline(pCmdlist);
}

// 0x007B1C64 | nintendogs:bytes [tier A]
extern "C" void nngxGetAllocator(GxAllocateFunction* pAllocate, GxFreeFunction* pFree)
{
    if (pAllocate != NULL) {
        *pAllocate = s_pAllocate;
    }
    if (pFree != NULL) {
        *pFree = s_pFree;
    }
}

// 0x007B1C88 | nintendogs:bytes [tier A]
extern "C" void nngxGetCommandGenerationMode(GLenum* pMode)
{
    *pMode = nn::gx::detail::s_pGlState->m_IsCommandGenerationDeferred ? 0x801 : 0x800;
}

// 0x007B1CB0 | nintendogs:bytes [tier A]
extern "C" void nngxGetDisplaybufferParameteri(GLenum name, GLint* pParameter)
{
    Displaybuffer* pBuffer = s_Context.m_pBoundDisplaybuffers[s_Context.m_ActiveDisplay];
    if (pBuffer == NULL) {
        return;
    }
    if (name == DISPLAYBUFFER_ADDRESS) {
        *pParameter = pBuffer->m_Address;
    } else if (name == DISPLAYBUFFER_FORMAT) {
        *pParameter = pBuffer->m_Format;
    } else if (name == DISPLAYBUFFER_WIDTH) {
        *pParameter = pBuffer->m_Width;
    } else if (name == DISPLAYBUFFER_HEIGHT) {
        *pParameter = pBuffer->m_Height;
    }
}

// 0x007B1D08 | nintendogs:bytes [tier A]
extern "C" GLboolean nngxIsStereoVisionAllowed()
{
    // the 3D LED is off (no parental restriction) and the slider is up
    if (*reinterpret_cast<volatile u8*>(SHARED_PAGE_3D_LED) != 0 || *reinterpret_cast<volatile float*>(SHARED_PAGE_3D_SLIDER) <= 0.0f) {
        return 0;
    }
    return 1;
}

// 0x007B1D40 | nintendogs:bytes [tier A]
extern "C" void nngxRunCmdlist()
{
    nn::gx::detail::RunCmdlistInline();
}

// 0x007B1DA0 | fefates:bytes [tier B]
extern "C" void nngxSetCmdlistParameteri(GLenum name, GLint parameter)
{
    Cmdlist* pCmdlist = s_Context.m_pBoundCmdlist;
    if (pCmdlist == NULL) {
        return;
    }
    if (name == CMDLIST_RUN_MODE) {
        pCmdlist->m_RunMode = parameter;
    } else if (name == CMDLIST_REQUEST_FLAG) {
        pCmdlist->m_IsRequestFlagSet = parameter != 0;
    }
}

// 0x007B1DE0 | libgarden [tier A]
extern "C" void nngxSetCommandGenerationMode(GLenum mode)
{
    if (mode == 0x800) {
        nn::gx::detail::s_pGlState->m_IsCommandGenerationDeferred = false;
    } else if (mode == 0x801) {
        nn::gx::detail::s_pGlState->m_IsCommandGenerationDeferred = true;
    }
}

// 0x007B1E10 | nintendogs:bytes [tier B]
extern "C" void nngxStartCmdlistSave()
{
    AlignCommandBuffer();
    s_Context.m_IsSaving = true;
    Cmdlist* pCmdlist = s_Context.m_pBoundCmdlist;
    s_Context.m_SaveOffset = reinterpret_cast<u8*>(s_pCommandBufferCurrent) - pCmdlist->m_pBuffer;
    s_Context.m_SaveRequestCount = pCmdlist->m_RequestCount;
}

// 0x007B1E9C | nintendogs:bytes [tier A]
extern "C" void nngxStopCmdlist()
{
    nn::gx::detail::StopCmdlistInline();
}

// 0x007B1EF4 | nintendogs:bytes [tier B]
extern "C" void nngxStopCmdlistSave(GLuint* pOffset, GLsizei* pSize, GLsizei* pRequestOffset, GLsizei* pRequestCount)
{
    s_Context.m_IsSaving = false;
    AlignCommandBuffer();
    *pOffset = s_Context.m_SaveOffset;
    *pSize = reinterpret_cast<u8*>(s_pCommandBufferCurrent) - s_Context.m_pBoundCmdlist->m_pBuffer - s_Context.m_SaveOffset;
    *pRequestOffset = s_Context.m_SaveRequestCount;
    *pRequestCount = s_Context.m_pBoundCmdlist->m_RequestCount - s_Context.m_SaveRequestCount;
}

// a part of a saved list (nngxStartCmdlistSave / nngxStopCmdlistSave) is added to the bound list:
// with copy the commands and requests are copied (the requests are moved to the copies), else the
// requests run the commands of the saved list; the states are updated like nngxUpdateState
// 0x007B2288 | nintendogs:bytes [tier A]
extern "C" void nngxUseSavedCmdlist(GLuint name, GLuint offset, GLsizei size, GLuint requestOffset, GLsizei requestCount, GLbitfield states,
                                    GLboolean copy)
{
    using namespace nn::gx::detail;
    Cmdlist* pCmdlist = s_Context.m_pBoundCmdlist;
    GlState* pState = s_pGlState;
    Cmdlist* pSaved = FindCmdlist(name);
    CmdlistRequest* pRequest = NULL;
    bool isFirst = true;

    // the commands so far end in a request of their own, or the copied 3D commands continue them
    u32 used = reinterpret_cast<u8*>(s_pCommandBufferCurrent) - pCmdlist->m_pBuffer;
    pCmdlist->m_UsedSize = used;
    if (pCmdlist->m_FlushedSize != used) {
        if (!copy) {
            nngxSplitDrawCmdlist();
        } else if (requestCount != 0) {
            if (pSaved->m_pRequests[requestOffset].m_Type != REQUEST_3D_COMMANDS) {
                nngxSplitDrawCmdlist();
            } else if ((used & 8) != 0) {
                u32* pCurrent = s_pCommandBufferCurrent;
                if (pCurrent < s_pCommandBufferEnd) {
                    pCurrent[0] = 0;
                    pCurrent[1] = DUMMY_COMMAND_HEADER;
                    s_pCommandBufferCurrent = pCurrent + 2;
                }
                pCmdlist->m_UsedSize += 8;
            }
        }
    }

    GLbitfield update = states & ~pState->m_IgnoredStates;
    if ((update & STATE_0) != 0) {
        pState->m_DirtyFlags |= DIRTY_0;
    }
    if ((update & STATE_1) != 0) {
        pState->m_DirtyFlags |= DIRTY_1;
    }
    if ((update & STATE_2) != 0) {
        pState->m_DirtyFlags |= DIRTY_2;
    }
    if ((update & STATE_3) != 0) {
        pState->m_DirtyFlags |= DIRTY_3;
    }
    if ((update & STATE_4) != 0) {
        pState->m_DirtyFlags |= DIRTY_4;
    }
    if ((update & STATE_5) != 0) {
        pState->m_DirtyFlags |= DIRTY_5;
    }
    if ((update & STATE_6) != 0) {
        pState->m_DirtyFlags |= DIRTY_6;
        for (s32 i = 0; i < 33; i++) {
            pState->m_UsedLutNames[i] = 0;
            pState->m_LutUpdateCounts[i] = 0;
        }
    }
    if ((update & STATE_TEXTURE) != 0) {
        pState->m_DirtyFlags |= DIRTY_TEXTURE;
    }
    if ((update & STATE_FRAMEBUFFER) != 0) {
        pState->m_DirtyFlags |= DIRTY_FRAMEBUFFER;
    }
    if ((update & STATE_VERTEX) != 0) {
        pState->m_DirtyFlags |= DIRTY_VERTEX;
    }
    if ((update & STATE_10) != 0) {
        pState->m_DirtyFlags |= DIRTY_10;
    }
    if ((update & STATE_11) != 0) {
        pState->m_DirtyFlags |= DIRTY_11;
    }
    if ((update & STATE_12) != 0) {
        pState->m_DirtyFlags |= DIRTY_12;
    }
    pState->m_UpdatedStates |= update;

    if (requestCount != 0) {
        memcpy(&pCmdlist->m_pRequests[pCmdlist->m_RequestCount], &pSaved->m_pRequests[requestOffset], requestCount * sizeof(CmdlistRequest));
        pRequest = &pCmdlist->m_pRequests[pCmdlist->m_RequestCount];
    }
    if (copy) {
        u32 copied = 0;
        u32 copySize = 0;
        u32 previousAddress = 0;
        for (s32 i = 0; i < requestCount; i++, pRequest++) {
            if (pRequest->m_Type == REQUEST_3D_COMMANDS) {
                u32 source;
                if (isFirst) {
                    isFirst = false;
                    // the first request starts at the offset
                    if ((pRequest->m_Commands.m_Flags & REQUEST_FLAG_EXTERNAL) == 0) {
                        pRequest->m_Commands.m_Size -= offset + reinterpret_cast<u32>(pSaved->m_pBuffer) - pRequest->m_Commands.m_Address;
                        pRequest->m_Commands.m_Address = offset + reinterpret_cast<u32>(pSaved->m_pBuffer);
                    }
                    source = pRequest->m_Commands.m_Address;
                    copySize = pRequest->m_Commands.m_Size;
                    pRequest->m_Commands.m_Size = pCmdlist->m_UsedSize - pCmdlist->m_FlushedSize + copySize;
                    pRequest->m_Commands.m_Address = reinterpret_cast<u32>(pCmdlist->m_pBuffer) + pCmdlist->m_FlushedSize;
                } else {
                    source = pRequest->m_Commands.m_Address;
                    pRequest->m_Commands.m_Address = previousAddress + copySize;
                    copySize = pRequest->m_Commands.m_Size;
                }
                memcpy(s_pCommandBufferCurrent, reinterpret_cast<const void*>(source), copySize);
                s_pCommandBufferCurrent = reinterpret_cast<u32*>(reinterpret_cast<u8*>(s_pCommandBufferCurrent) + (copySize & ~3));
                u32 flags = pRequest->m_Commands.m_Flags;
                pRequest->m_Commands.m_Flags = flags & ~REQUEST_FLAG_EXTERNAL;
                if ((flags & REQUEST_FLAG_EXTERNAL) == 0) {
                    copied += copySize;
                }
                copySize = pRequest->m_Commands.m_Size;
                pCmdlist->m_FlushedSize += copySize;
                previousAddress = pRequest->m_Commands.m_Address;
                if (pCmdlist->m_pSubroutine != NULL) {
                    FinishSubroutineInline(pCmdlist, pRequest);
                }
            }
            pRequest->m_IsCallbackEnabled = false;
            pRequest->m_IsStopPoint = false;
        }
        // the commands behind the last request
        if (static_cast<u32>(size) > copied) {
            u32 rest = size - copied;
            memcpy(s_pCommandBufferCurrent, pSaved->m_pBuffer + offset + copied, rest);
            s_pCommandBufferCurrent = reinterpret_cast<u32*>(reinterpret_cast<u8*>(s_pCommandBufferCurrent) + (rest & ~3));
        }
        pCmdlist->m_UsedSize = reinterpret_cast<u8*>(s_pCommandBufferCurrent) - pCmdlist->m_pBuffer;
    } else {
        for (s32 i = 0; i < requestCount; i++, pRequest++) {
            if (pRequest->m_Type == REQUEST_3D_COMMANDS && (pRequest->m_Commands.m_Flags & REQUEST_FLAG_EXTERNAL) == 0) {
                if (isFirst) {
                    isFirst = false;
                    pRequest->m_Commands.m_Size -= offset + reinterpret_cast<u32>(pSaved->m_pBuffer) - pRequest->m_Commands.m_Address;
                    pRequest->m_Commands.m_Address = offset + reinterpret_cast<u32>(pSaved->m_pBuffer);
                }
                pRequest->m_Commands.m_Flags |= REQUEST_FLAG_EXTERNAL;
            }
            pRequest->m_IsCallbackEnabled = false;
            pRequest->m_IsStopPoint = false;
        }
    }
    if (requestCount != 0) {
        AddRequestInline(pCmdlist, requestCount);
    }
}

namespace nn {
namespace gx {
namespace detail {
// a display transfer request (formats: the OpenGL ES values; AA: the destination size is scaled;
// flipped: the destination starts at its last line, moved by the cut of a smaller destination)
// 0x007C3748 (name is ours)
void AddDisplayTransferRequest(Cmdlist* pCmdlist, u32 source, GLsizei sourceWidth, GLsizei sourceHeight, GLenum sourceFormat, u32 destination,
                               GLsizei destinationWidth, GLsizei destinationHeight, GLenum destinationFormat, GLenum aaMode, GLboolean isFlipped,
                               GLsizei blockSize)
{
    u32 scaling;
    s32 scaleX;
    s32 scaleY;
    if (aaMode == AA_MODE_NONE) {
        scaling = 0;
        scaleX = 1;
        scaleY = 1;
    } else if (aaMode == AA_MODE_2X1) {
        scaling = 1;
        scaleX = 2;
        scaleY = 1;
    } else if (aaMode == AA_MODE_2X2) {
        scaling = 2;
        scaleX = 2;
        scaleY = 2;
    } else {
        return;
    }
    u32 inputFormat;
    switch (sourceFormat) {
    case FORMAT_RGB5_A1:
        inputFormat = 3;
        break;
    case FORMAT_RGB8:
        inputFormat = 1;
        break;
    case FORMAT_RGBA4:
        inputFormat = 4;
        break;
    case FORMAT_RGBA8:
        inputFormat = 0;
        break;
    case FORMAT_RGB565:
        inputFormat = 2;
        break;
    default:
        return;
    }
    s32 bytesPerPixel;
    u32 outputFormat;
    switch (destinationFormat) {
    case FORMAT_RGB5_A1:
        bytesPerPixel = 2;
        outputFormat = 3;
        break;
    case FORMAT_RGB8:
        bytesPerPixel = 3;
        outputFormat = 1;
        break;
    case FORMAT_RGBA4:
        bytesPerPixel = 2;
        outputFormat = 4;
        break;
    case FORMAT_RGBA8:
        bytesPerPixel = 4;
        outputFormat = 0;
        break;
    case FORMAT_RGB565:
        bytesPerPixel = 2;
        outputFormat = 2;
        break;
    default:
        return;
    }
    if (sourceWidth == 0 || sourceHeight == 0) {
        return;
    }
    if (destinationWidth == 0 || destinationHeight == 0) {
        return;
    }
    CmdlistRequest* pRequest = &pCmdlist->m_pRequests[pCmdlist->m_RequestCount];
    pRequest->m_Type = 3;
    pRequest->m_Transfer.m_Source = source;
    pRequest->m_Transfer.m_Destination = destination;
    pRequest->m_Transfer.m_InputFormat = inputFormat;
    pRequest->m_Transfer.m_OutputFormat = outputFormat;
    pRequest->m_Transfer.m_SourceWidth = sourceWidth;
    pRequest->m_Transfer.m_SourceHeight = sourceHeight;
    pRequest->m_Transfer.m_DestinationWidth = destinationWidth * scaleX;
    pRequest->m_Transfer.m_DestinationHeight = destinationHeight * scaleY;
    if (!isFlipped) {
        pRequest->m_Transfer.m_IsFlipped = false;
    } else {
        if (!(pRequest->m_Transfer.m_DestinationWidth >= pRequest->m_Transfer.m_SourceWidth &&
              pRequest->m_Transfer.m_DestinationHeight >= pRequest->m_Transfer.m_SourceHeight)) {
            if (scaleX != 2) {
                s32 cut = pRequest->m_Transfer.m_SourceWidth - pRequest->m_Transfer.m_DestinationWidth;
                pRequest->m_Transfer.m_Destination = destination - cut * (pRequest->m_Transfer.m_DestinationHeight - 1) * bytesPerPixel;
            } else {
                s32 align = bytesPerPixel == 3 ? 16 : 8;
                s32 cut = pRequest->m_Transfer.m_SourceWidth - pRequest->m_Transfer.m_DestinationWidth;
                if ((cut & align) != 0) {
                    cut -= align;
                }
                pRequest->m_Transfer.m_Destination = destination - cut * (destinationHeight - 1) * bytesPerPixel / 2;
            }
        }
        pRequest->m_Transfer.m_IsFlipped = true;
    }
    pRequest->m_Transfer.m_Scaling = scaling;
    pRequest->m_Transfer.m_IsBlock32 = blockSize == 32;
    pRequest->m_Transfer.m_IsLinearOutput = false;
    pRequest->m_Transfer.m_IsTiledOutput = false;
    AddRequestInline(pCmdlist);
}

// a memory fill request: two ranges (size in bytes, fill width 16, 24 or 32 bits)
// 0x007C39F0 (name is ours)
void AddMemoryFillRequest(Cmdlist* pCmdlist, u32 address0, u32 size0, u32 value0, u32 width0, u32 address1, u32 size1, u32 value1, u32 width1)
{
    CmdlistRequest* pRequest = &pCmdlist->m_pRequests[pCmdlist->m_RequestCount];
    pRequest->m_Type = 2;
    pRequest->m_Fill.m_Start0 = address0;
    pRequest->m_Fill.m_Value0 = value0;
    pRequest->m_Fill.m_Size0 = size0;
    if (width0 == 16) {
        pRequest->m_Fill.m_Width0 = 0;
    } else if (width0 == 24) {
        pRequest->m_Fill.m_Width0 = 1;
    } else if (width0 == 32) {
        pRequest->m_Fill.m_Width0 = 2;
    }
    pRequest->m_Fill.m_Size1 = size1;
    pRequest->m_Fill.m_Value1 = value1;
    pRequest->m_Fill.m_Start1 = address1;
    if (width1 == 16) {
        pRequest->m_Fill.m_Width1 = 0;
    } else if (width1 == 24) {
        pRequest->m_Fill.m_Width1 = 1;
    } else if (width1 == 32) {
        pRequest->m_Fill.m_Width1 = 2;
    }
    AddRequestInline(pCmdlist);
}
} // namespace detail
} // namespace gx
} // namespace nn
