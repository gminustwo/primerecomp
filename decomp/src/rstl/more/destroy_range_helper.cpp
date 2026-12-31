// The game has these wherever they were first used.
#include "Kyoto/Graphics/CGraphicsCommand.hpp"
#include "MetroidPrime/NUIRelayGOC.hpp"
#include "rstl/construct.hpp"
#include "rstl/deque.hpp"
#include "rstl/rmemory_allocator.hpp"

template void rstl::destroy_range_helper<rstl::deque<CGraphicsProcessMaterialArchiveCommand::SInfo, rstl::rmemory_allocator>::iterator>(rstl::deque<CGraphicsProcessMaterialArchiveCommand::SInfo, rstl::rmemory_allocator>::iterator, rstl::deque<CGraphicsProcessMaterialArchiveCommand::SInfo, rstl::rmemory_allocator>::iterator, std::__1::integral_constant<bool, false>);
template void rstl::destroy_range_helper<rstl::deque<NUIRelayGOC::SUIProxyEventData, rstl::rmemory_allocator>::iterator>(rstl::deque<NUIRelayGOC::SUIProxyEventData, rstl::rmemory_allocator>::iterator, rstl::deque<NUIRelayGOC::SUIProxyEventData, rstl::rmemory_allocator>::iterator, std::__1::integral_constant<bool, false>);
