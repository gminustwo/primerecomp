// The game has these wherever they were first used.
#include "GuiSys/NGuiMapFormat.hpp"
#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CMapAreaMP1.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/tracked_allocator.hpp"

template bool& rstl::key_value_vector<CGuid, bool, rstl::less<CGuid>, rstl::rmemory_allocator>::insert_sorted(CGuid const&, bool&&);
template bool& rstl::key_value_vector<unsigned int, bool, rstl::less<unsigned int>, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >::insert_sorted(unsigned int&&, bool&&);
template rstl::ncrc_ptr<CMapAreaMP1>& rstl::key_value_vector<CObjectId, rstl::ncrc_ptr<CMapAreaMP1>, rstl::less<CObjectId>, rstl::rmemory_allocator>::insert_sorted(CObjectId const&, rstl::ncrc_ptr<CMapAreaMP1>&&);
template rstl::reserved_vector<NGuiMapFormat::SObjectRenderRange, 3>& rstl::key_value_vector<int, rstl::reserved_vector<NGuiMapFormat::SObjectRenderRange, 3>, rstl::less<int>, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >::insert_sorted(int&&, rstl::reserved_vector<NGuiMapFormat::SObjectRenderRange, 3>&&);
