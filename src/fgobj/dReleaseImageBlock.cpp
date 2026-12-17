#include "fgobj/fgobj_Extern.h"
#include "g3d/dResourceLoader.h"
#include "nw/ut/ut_Api.h"
#include "sead/seadExpHeap.h"

namespace {
// the kind of the block of a graphics file with the texture images (after nw::gfx: the images are read into the memory
// of nngx by ResourceLoader::Read)
const u32 BLOCK_KIND_IMAGE = 0x47414D49; // "IMAG"

// the size of the data of the IMAG block of the file (0: none)
inline u32 GetImageDataSize(nw::ut::BinaryFileHeader* header)
{
    nw::ut::BinaryBlockHeader* block = reinterpret_cast<nw::ut::BinaryBlockHeader*>(header + 1);
    for (s32 i = 0; i < header->dataBlocks; i++) {
        if (block->kind == BLOCK_KIND_IMAGE) {
            return block->size - sizeof(nw::ut::BinaryBlockHeader);
        }
        block = nw::ut::GetNextBinaryBlockHeader(header, block);
    }
    return 0;
}
} // namespace

// 0x00179330 (name is ours)
void ReleaseImageBlock(g3d::ResourceLoader* loader, sead::Heap* heap)
{
    sead::ExpHeap* expHeap = sead::DynamicCast<sead::ExpHeap>(heap);
    void* buffer = loader->m_pBuffer;
    const u32 size = loader->m_LoadSplit.m_Size;
    nw::ut::BinaryFileHeader* header =
        reinterpret_cast<nw::ut::BinaryFileHeader*>(const_cast<nw::gfx::res::ResGraphicsFileData*>(loader->m_GraphicsFile.ptr()));
    static_cast<sead::Heap*>(expHeap)->resizeBack(buffer, size - GetImageDataSize(header));
}
