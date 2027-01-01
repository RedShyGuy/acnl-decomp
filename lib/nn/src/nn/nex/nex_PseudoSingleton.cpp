#include "nn/nex/nex_PseudoSingleton.h"

namespace nn {
namespace nex {
// 0x0096C916 (name is ours)
bool PseudoSingleton::s_IsContextUsed = false;
// 0x0096C970 (name is ours)
ThreadVariable<u32>* PseudoSingleton::s_pCurrentContext = NULL;
// 0x0096C917 (name is ours)
bool PseudoSingleton::s_Unknown0x96C917 = false;
// 0x0096C918 (name is ours)
bool PseudoSingleton::s_Unknown0x96C918 = false;

// (the original has more statics that only functions use that the linker removed; name is ours)
void nn::nex::PseudoSingleton::ResetUnknownStatics()
{
    s_Unknown0x96C917 = false;
    s_Unknown0x96C918 = false;
}

// 0x0037AEA8 | fefates:callseq [tier B]
bool nn::nex::PseudoSingleton::SetContext(unsigned int context)
{
    if (!s_IsContextUsed) {
        return false;
    }
    *s_pCurrentContext = context;
    return true;
}

// 0x0037AF48
nn::nex::PseudoSingleton::PseudoSingleton(u32 kind) : InstanceControl(kind, GetCurrentContext())
{
    // nothing to do: the members and bases are destroyed / constructed by the compiler
}

} // namespace nex
} // namespace nn
