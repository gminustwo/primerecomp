// The game has these wherever they were first used.
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IResourceCollection.hpp"
#include "Kyoto/NNameTagEntry.hpp"
#include "MetroidPrime/CHUDRenderJob.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/iterator.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/vector.hpp"

template rstl::const_pointer_iterator<IResourceCollection::CNameTagEntry, rstl::vector<IResourceCollection::CNameTagEntry, rstl::rmemory_allocator>, rstl::rmemory_allocator> const rstl::binary_find<rstl::const_pointer_iterator<IResourceCollection::CNameTagEntry, rstl::vector<IResourceCollection::CNameTagEntry, rstl::rmemory_allocator>, rstl::rmemory_allocator>, char const*, NNameTagEntry::SNameTagCompare>(rstl::const_pointer_iterator<IResourceCollection::CNameTagEntry, rstl::vector<IResourceCollection::CNameTagEntry, rstl::rmemory_allocator>, rstl::rmemory_allocator>, rstl::const_pointer_iterator<IResourceCollection::CNameTagEntry, rstl::vector<IResourceCollection::CNameTagEntry, rstl::rmemory_allocator>, rstl::rmemory_allocator>, char const* const&, NNameTagEntry::SNameTagCompare);
template rstl::pointer_iterator<CHUDRenderJobContext::SCachedTextureEntry, rstl::vector<CHUDRenderJobContext::SCachedTextureEntry, rstl::rmemory_allocator>, rstl::rmemory_allocator> const rstl::binary_find<rstl::pointer_iterator<CHUDRenderJobContext::SCachedTextureEntry, rstl::vector<CHUDRenderJobContext::SCachedTextureEntry, rstl::rmemory_allocator>, rstl::rmemory_allocator>, CObjectTag, CHUDRenderJobContext::SCompareCachedTextureEntryId>(rstl::pointer_iterator<CHUDRenderJobContext::SCachedTextureEntry, rstl::vector<CHUDRenderJobContext::SCachedTextureEntry, rstl::rmemory_allocator>, rstl::rmemory_allocator>, rstl::pointer_iterator<CHUDRenderJobContext::SCachedTextureEntry, rstl::vector<CHUDRenderJobContext::SCachedTextureEntry, rstl::rmemory_allocator>, rstl::rmemory_allocator>, CObjectTag const&, CHUDRenderJobContext::SCompareCachedTextureEntryId);
