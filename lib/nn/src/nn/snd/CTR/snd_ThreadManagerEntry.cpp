// snd_ThreadManagerEntry.cpp (file name is ours): the thread function was a file of its own (in the
// file of SoundThreadFuncImpl ARMCC would inline it)

#include "nn/snd/CTR/snd_ThreadManager.h"

namespace nn {
namespace snd {
namespace CTR {
// 0x004622D8 (name is ours)
void nn::snd::CTR::ThreadManager::SoundThreadFunc(uptr arg)
{
    GetInstance()->SoundThreadFuncImpl(arg);
}
} // namespace CTR
} // namespace snd
} // namespace nn
