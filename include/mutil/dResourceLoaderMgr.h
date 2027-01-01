#pragma once

#include "decomp.h"
#include "g3d/dResourceLoader.h"
#include "mutil/dBaseResourceMgr.h"
#include "mutil/dLoaderWrapper.h"

// the managers of graphics files and the instances whose functions are out of line in the original (their copies lie
// in the template area; the other instances are inline everywhere)
namespace mutil {
template <>
bool BaseResourceMgr<g3d::ResourceLoader, 2>::Initialize(sead::Heap* parent, u32 size);
template <>
ResourceKey BaseResourceMgr<g3d::ResourceLoader, 2>::Load(const char* name);
template <>
ResourceKey BaseResourceMgr<g3d::ResourceLoader, 3>::Load(const char* name);
template <>
ResourceKey BaseResourceMgr<g3d::ResourceLoader, 4>::Load(const char* name);
// (the house files of strcdata::HobjMgr)
template <>
ResourceKey BaseResourceMgr<LoaderWrapper, 20>::Load(const char* name);
} // namespace mutil
