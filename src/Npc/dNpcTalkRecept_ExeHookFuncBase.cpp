#include "Npc/dNpcTalkRecept.h"

// (the hooks of the derived classes are written with them)

// 0x007CB7E0 slot 0x00
template bool NpcTalkRecept::ExeHookFunc<NpcTalkRecept>::Execute(NpcTalkRecept* recept);
