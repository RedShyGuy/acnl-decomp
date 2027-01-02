#include "nw/lyt/lyt_GroupContainer.h"

#include "nw/lyt/internal/internal_Api.h"
#include "nw/lyt/lyt_Layout.h"

namespace nw {
namespace lyt {
// 0x004B56A0 | nintendogs:bytes [tier A]
nw::lyt::GroupContainer::~GroupContainer()
{
    GroupList& groupList = m_GroupList;
    for (GroupList::iterator it = groupList.begin(); it != groupList.end();) {
        GroupList::iterator currIt = it;
        ++it;
        groupList.erase(currIt);
        if (!currIt->IsUserAllocated()) {
            Layout::DeleteObj(&*currIt);
        }
    }
}

// 0x0013EEEC | libgarden [tier A]
void nw::lyt::GroupContainer::AppendGroup(Group* pGroup)
{
    m_GroupList.PushBack(pGroup);
}

// 0x004B5650 | nintendogs:bytes [tier A]
Group* nw::lyt::GroupContainer::FindGroupByName(const char* findName)
{
    for (GroupList::iterator it = m_GroupList.begin(); it != m_GroupList.end(); ++it) {
        if (internal::EqualsResName(it->GetName(), findName)) {
            return &*it;
        }
    }
    return NULL;
}

} // namespace lyt
} // namespace nw
