#pragma once

#include "decomp.h"
#include "nw/gfx/res/gfx_ResCommon.h"
#include "nw/os/os_IAllocator.h"

namespace nw {
namespace gfx {
namespace res {
// A graphics file (3dbrew "CGFX"): the header, then the DATA block with a dictionary per kind of
// object (field names after the 3dbrew page).
struct ResGraphicsFileData
{
    u32 signature;           // 0x00 "CGFX"
    u16 byteOrder;           // 0x04
    u16 headerSize;          // 0x06
    u32 revision;            // 0x08
    u32 fileSize;            // 0x0C
    u32 blockCount;          // 0x10
    u32 dataSignature;       // 0x14 "DATA"
    u32 dataSize;            // 0x18
    ResDicInfo models;       // 0x1C
    ResDicInfo textures;     // 0x24
    ResDicInfo luts;         // 0x2C
    ResDicInfo materials;    // 0x34
    ResDicInfo shaders;      // 0x3C
    ResDicInfo cameras;      // 0x44
    ResDicInfo lights;       // 0x4C
    ResDicInfo fogs;         // 0x54
    ResDicInfo environments; // 0x5C
    ResDicInfo skeletalAnims; // 0x64
    ResDicInfo textureAnims; // 0x6C
    ResDicInfo visibilityAnims; // 0x74
    ResDicInfo cameraAnims;  // 0x7C
    ResDicInfo lightAnims;   // 0x84
    ResDicInfo emitters;     // 0x8C
};
ASSERT_OFFSET(ResGraphicsFileData, emitters, 0x8C);

// the binary resource of a graphics file (the wrapper of its data; the class name and Setup /
// Cleanup are from the reference symbols)
class ResGraphicsFile
{
public:
    // (inline)
    explicit ResGraphicsFile(const void* pData = NULL) : m_pData(static_cast<const ResGraphicsFileData*>(pData)) {}
    const ResGraphicsFileData* ptr() const { return m_pData; }
    bool IsValid() const { return m_pData != NULL; }
    // the texture at index of the dictionary (for the game; name is ours, after GetModels of the
    // reference symbols)
    void* GetTextures(int index) const; // 0x004A6CEC (name is ours)
    // (inline; a copy for the game; name is ours) the model at index
    void* GetModels(int index) const { return m_pData->models.dic.GetData(index); } // 0x00317EB0
    // (inline; name is ours) the model of the name (NULL: none)
    void* GetModels(const char* name) const { return m_pData->models.dic.GetData(name); }
    // (inline; name is ours) the texture animation of the name (NULL: none)
    void* GetTextureAnims(const char* name) const { return m_pData->textureAnims.dic.GetData(name); }
    // the skeletal animation of the name (for the game; NULL: none; name is ours)
    void* GetSkeletalAnims(const char* name) const; // 0x004A6D24 (name is ours)
    // (inline; names are ours, after GetModels) the counts and the objects at index / of the name of the animation
    // dictionaries (the game builds its models from the first entries)
    s32 GetModelsCount() const { return m_pData->models.count; }
    s32 GetSkeletalAnimsCount() const { return m_pData->skeletalAnims.count; }
    void* GetSkeletalAnims(int index) const { return m_pData->skeletalAnims.dic.GetData(index); }
    s32 GetTextureAnimsCount() const { return m_pData->textureAnims.count; }
    void* GetTextureAnims(int index) const { return m_pData->textureAnims.dic.GetData(index); }
    s32 GetVisibilityAnimsCount() const { return m_pData->visibilityAnims.count; }
    void* GetVisibilityAnims(int index) const { return m_pData->visibilityAnims.dic.GetData(index); }
    void* GetVisibilityAnims(const char* name) const { return m_pData->visibilityAnims.dic.GetData(name); }

    void Cleanup(); // 0x00131E5C | nintendogs:bytes [tier A]
    // the objects of the file: lookup tables, lights, fogs, shaders, textures, animations, models
    u32 Setup(os::IAllocator* pAllocator, ResGraphicsFile graphicsFile); // 0x004A6D94 | nintendogs:callseq [tier A]

    const ResGraphicsFileData* m_pData; // 0x0
};
ASSERT_SIZE(ResGraphicsFile, 0x4);
} // namespace res
} // namespace gfx
} // namespace nw
