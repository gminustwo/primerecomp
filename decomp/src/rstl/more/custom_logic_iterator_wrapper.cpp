// The game has these wherever they were first used.
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/custom_logic_iterator.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/vector.hpp"

template void custom_logic_iterator_wrapper<custom_logic_iterator<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u>, rstl::vector<SScriptLink, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >, NGOCIter::CLinkedComponentRange>, rstl::vector<SScriptLink, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> > >::UpdateValue();
template void custom_logic_iterator_wrapper<custom_logic_iterator<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u>, rstl::vector<SScriptLink, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >, NGOCIter::CLinkedObjectRange>, rstl::vector<SScriptLink, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> > >::UpdateValue();
