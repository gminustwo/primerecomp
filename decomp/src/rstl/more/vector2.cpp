// The game has these wherever they were first used.
#include "Kyoto/CResourceLoaderManager.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "rstl/iterator.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/vector.hpp"

template typename rstl::vector<SLoaderDefinition, rstl::rmemory_allocator>::iterator rstl::vector<SLoaderDefinition, rstl::rmemory_allocator>::emplace<SLoaderDefinition>(rstl::pointer_iterator<SLoaderDefinition, rstl::vector<SLoaderDefinition, rstl::rmemory_allocator>, rstl::rmemory_allocator>, SLoaderDefinition&&);
template void rstl::vector<rstl::weak_ptr<IObjectStore>, rstl::rmemory_allocator>::reserve_back(unsigned long);
