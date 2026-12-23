// the intrusive lists of fnd (file name is ours; InitList and GetNextListObject are called from the heap
// files, so this was a file of its own)
#include "nn/fnd/detail/detail_Api.h"

namespace nn {
namespace fnd {
namespace detail {
namespace {
inline ListLink* GetLink(const NNSFndList* list, const void* object)
{
    return reinterpret_cast<ListLink*>(reinterpret_cast<uptr>(object) + list->offset);
}
} // namespace

// 0x00130E04 | nintendogs:bytes [tier A]
void AppendListObject(nn::fnd::detail::NNSFndList* list, void* object)
{
    if (list->headObject == 0) {
        ListLink* link = GetLink(list, object);
        link->nextObject = 0;
        link->prevObject = 0;
        list->headObject = object;
        list->tailObject = object;
        list->numObjects++;
    } else {
        ListLink* link = GetLink(list, object);
        link->prevObject = list->tailObject;
        link->nextObject = 0;
        GetLink(list, list->tailObject)->nextObject = object;
        list->tailObject = object;
        list->numObjects++;
    }
}

// 0x00130EAC | nintendogs:bytes [tier A]
void InitList(nn::fnd::detail::NNSFndList* list, unsigned short offset)
{
    list->offset = offset;
    list->headObject = 0;
    list->tailObject = 0;
    list->numObjects = 0;
}

// 0x0013B4AC | nintendogs:bytes [tier A]
void* GetNextListObject(const nn::fnd::detail::NNSFndList* list, const void* object)
{
    if (object == 0) {
        return list->headObject;
    }
    return GetLink(list, object)->nextObject;
}

// 0x00140A28 | nintendogs:bytes [tier A]
void RemoveListObject(nn::fnd::detail::NNSFndList* list, void* object)
{
    ListLink* link = GetLink(list, object);
    if (link->prevObject == 0) {
        list->headObject = link->nextObject;
    } else {
        GetLink(list, link->prevObject)->nextObject = link->nextObject;
    }
    if (link->nextObject == 0) {
        list->tailObject = link->prevObject;
    } else {
        GetLink(list, link->nextObject)->prevObject = link->prevObject;
    }
    link->prevObject = 0;
    link->nextObject = 0;
    list->numObjects--;
}

} // namespace detail
} // namespace fnd
} // namespace nn
