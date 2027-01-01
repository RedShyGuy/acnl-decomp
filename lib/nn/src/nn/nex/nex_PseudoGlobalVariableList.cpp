#include "nn/nex/nex_PseudoGlobalVariableList.h"
#include "nn/nex/nex_PseudoGlobalVariableRoot.h"

namespace nn {
namespace nex {
// 0x0096C990 (name is ours)
PseudoGlobalVariableRoot* PseudoGlobalVariableList::s_pFirst = NULL;
// 0x0096C994 (name is ours)
u32 PseudoGlobalVariableList::s_Count = 0;
// 0x0096CAA0 (name is ours)
PseudoGlobalVariableList PseudoGlobalVariableList::s_Instance;

// 0x003B5728 slot 0x00
// 0x003B5710 (deleting dtor)
nn::nex::PseudoGlobalVariableList::~PseudoGlobalVariableList()
{
    // nothing to do: the members and bases are destroyed / constructed by the compiler
}

// 0x003B55C0 | fefates:callgraph [tier C]
void nn::nex::PseudoGlobalVariableList::AddVariable(nn::nex::PseudoGlobalVariableRoot* pVariable)
{
    if (s_pFirst == NULL) {
        s_pFirst = pVariable;
        s_Count = 1;
        return;
    }
    PseudoGlobalVariableRoot* pLast = s_pFirst;
    while (pLast->GetNext() != NULL) {
        pLast = pLast->GetNext();
    }
    pLast->SetNext(pVariable);
    s_Count++;
}

// 0x003B564C (name is ours)
void nn::nex::PseudoGlobalVariableList::RemoveVariable(nn::nex::PseudoGlobalVariableRoot* pVariable)
{
    if (s_pFirst == pVariable) {
        s_pFirst = s_pFirst->GetNext();
        pVariable->SetNext(NULL);
        s_Count--;
        return;
    }
    PseudoGlobalVariableRoot* pPrevious = NULL;
    for (PseudoGlobalVariableRoot* p = s_pFirst; p != NULL; p = p->GetNext()) {
        if (p == pVariable) {
            pPrevious->SetNext(p->GetNext());
            pVariable->SetNext(NULL);
            s_Count--;
            return;
        }
        pPrevious = p;
    }
}

} // namespace nex
} // namespace nn
