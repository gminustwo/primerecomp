// Written by tools/instances.py: the game has these wherever they were first used.
#include "GuiSys/CGuiMap.hpp"
#include "GuiSys/NGuiMapFormat.hpp"
#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "rstl/construct.hpp"
#include "rstl/iterator.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"

template typename rstl::vector<rstl::reserved_vector<NGuiMapFormat::SObjectRenderRange, 3>, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::iterator rstl::vector<rstl::reserved_vector<NGuiMapFormat::SObjectRenderRange, 3>, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::emplace<rstl::reserved_vector<NGuiMapFormat::SObjectRenderRange, 3> >(rstl::pointer_iterator<rstl::reserved_vector<NGuiMapFormat::SObjectRenderRange, 3>, rstl::vector<rstl::reserved_vector<NGuiMapFormat::SObjectRenderRange, 3>, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >, rstl::reserved_vector<NGuiMapFormat::SObjectRenderRange, 3>&&);
template void rstl::vector<CGuiMap::SAreaMapData, rstl::rmemory_allocator>::insert_into<rstl::const_counting_iterator<CGuiMap::SAreaMapData> >(rstl::pointer_iterator<CGuiMap::SAreaMapData, rstl::vector<CGuiMap::SAreaMapData, rstl::rmemory_allocator>, rstl::rmemory_allocator>, unsigned long, rstl::const_counting_iterator<CGuiMap::SAreaMapData>);
template void rstl::vector<CGuiMap::SAreaMapData, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<NGuiMapFormat::CAreaRenderData, rstl::rmemory_allocator>::push_back(CInputStream&, std::__1::integral_constant<bool, false>);
template void rstl::vector<NGuiMapFormat::CAreaRenderData, rstl::rmemory_allocator>::push_back(NGuiMapFormat::CAreaRenderData&&);
template void rstl::vector<NGuiMapFormat::CAreaRenderData, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<rstl::single_ptr<NGuiMapFormat::CUniverseWorldResourceData, rstl::single_ptr_details::default_traits>, rstl::rmemory_allocator>::reserve(unsigned long);
