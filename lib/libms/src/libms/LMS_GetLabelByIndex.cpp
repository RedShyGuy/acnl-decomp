#include "libms/lms_Api.h"
#include "lms_Internal.h"

extern "C" {

// the label of a text (copied with a terminator)
// 0x00159CE8 (name is ours)
bool LMS_GetLabelByIndex(LMS_MessageBinary* message, s32 index, char* label)
{
    const LMS_BinaryBlock* block = &message->common.blocks[message->lbl1];
    const u8* data = block->data;
    // the labels follow the bucket table
    u32 bucketNum = *reinterpret_cast<const u32*>(data);
    u32 offset = 4 + bucketNum * 8;
    for (;;)
    {
        u32 blockSize = block->size;
        if (offset >= blockSize)
        {
            return false;
        }
        // an entry: u8 length, the label, s32 index
        u8 length = data[offset];
        u32 indexOffset = 1;
        indexOffset += length;
        const u8* entry = data + offset;
        if (*reinterpret_cast<const s32*>(entry + indexOffset) == index)
        {
            offset++;
            LMSi_MemCopy(label, reinterpret_cast<const char*>(data + offset), length);
            label[length] = '\0';
            return true;
        }
        offset += length + 5;
    }
}

} // extern "C"
