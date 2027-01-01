// Written by tools/instances.py: the game has these wherever they were first used.
#include "rstl/iterator.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/pair.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/vector.hpp"

// Only their names matter here.
class CComponentSpatialLookup;

template rstl::vector<rstl::pair<float, int>, rstl::rmemory_allocator>& rstl::vector<rstl::pair<float, int>, rstl::rmemory_allocator>::operator=(rstl::vector<rstl::pair<float, int>, rstl::rmemory_allocator> const&);
template typename rstl::vector<rstl::ncrc_ptr<CComponentSpatialLookup>, rstl::rmemory_allocator>::iterator rstl::vector<rstl::ncrc_ptr<CComponentSpatialLookup>, rstl::rmemory_allocator>::emplace<rstl::ncrc_ptr<CComponentSpatialLookup> >(rstl::pointer_iterator<rstl::ncrc_ptr<CComponentSpatialLookup>, rstl::vector<rstl::ncrc_ptr<CComponentSpatialLookup>, rstl::rmemory_allocator>, rstl::rmemory_allocator>, rstl::ncrc_ptr<CComponentSpatialLookup>&&);
template void rstl::vector<rstl::ncrc_ptr<unsigned char>, rstl::rmemory_allocator>::resize(unsigned long);
