// The game has these wherever they were first used.
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/custom_logic_iterator.hpp"
#include "rstl/back_insert_iterator.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/vector.hpp"

template rstl::back_insert_iterator<rstl::growable_reserved_vector<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u>, 32, rstl::rmemory_allocator> > const rstl::copy<custom_logic_iterator<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u>, rstl::vector<SScriptLink, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >, NGOCIter::CLinkedObjectRange>, rstl::back_insert_iterator<rstl::growable_reserved_vector<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u>, 32, rstl::rmemory_allocator> > >(custom_logic_iterator<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u>, rstl::vector<SScriptLink, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >, NGOCIter::CLinkedObjectRange>, custom_logic_iterator<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u>, rstl::vector<SScriptLink, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >, NGOCIter::CLinkedObjectRange>, rstl::back_insert_iterator<rstl::growable_reserved_vector<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u>, 32, rstl::rmemory_allocator> >);
