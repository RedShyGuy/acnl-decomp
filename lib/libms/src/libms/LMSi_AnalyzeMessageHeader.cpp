#include "libms/lms_Api.h"

extern "C" {

// the file header (0x20 bytes) and the block headers (0x10 bytes each, blocks aligned to 16 bytes)
// 0x0015A204 (name is ours)
void LMSi_AnalyzeMessageHeader(LMS_Binary* binary, const char* magic)
{
    s32 pos;
    // (the magic is not checked: the loop over it has no body)
    for (pos = 0; pos < 8; pos++)
    {
    }
    pos += 4; // byte order mark and two bytes
    binary->encoding = binary->data[pos];
    pos += 2; // and the version
    binary->blockNum = *reinterpret_cast<const u16*>(binary->data + pos);
    pos += 2;
    binary->blocks = binary->blockNum != 0
                         ? static_cast<LMS_BinaryBlock*>(LMSi_Allocate(binary->blockNum * sizeof(LMS_BinaryBlock)))
                         : NULL;
    pos += 2;
    binary->fileSize = *reinterpret_cast<const u32*>(binary->data + pos);

    pos = 0x20;
    for (s32 i = 0; i < binary->blockNum; i++)
    {
        s32 data = pos + 0x10;
        LMS_BinaryBlock* block = &binary->blocks[i];
        block->data = binary->data + data;
        block->tag[0] = binary->data[pos++];
        block->tag[1] = binary->data[pos++];
        block->tag[2] = binary->data[pos++];
        block->tag[3] = binary->data[pos++];
        u32 size = *reinterpret_cast<const u32*>(binary->data + pos);
        block->size = size;
        pos += 4;
        block->_0C = *reinterpret_cast<const u16*>(binary->data + pos);
        pos = (size + data + 15) & ~15;
    }
}

} // extern "C"
