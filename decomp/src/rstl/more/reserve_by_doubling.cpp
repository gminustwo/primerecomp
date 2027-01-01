// The game has these wherever they were first used.
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CGuid.hpp"
#include "MetroidPrime/CComponentSpatialLookup.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicControl.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserve_by_doubling.hpp"
#include "rstl/rmemory_allocator.hpp"

template void rstl::reserve_by_doubling<rstl::key_value_vector<CDataEnumValue, rstl::rc_ptr<SLdrIDynamicControl>, rstl::less<CDataEnumValue>, rstl::rmemory_allocator> >(rstl::key_value_vector<CDataEnumValue, rstl::rc_ptr<SLdrIDynamicControl>, rstl::less<CDataEnumValue>, rstl::rmemory_allocator>&, rstl::key_value_vector<CDataEnumValue, rstl::rc_ptr<SLdrIDynamicControl>, rstl::less<CDataEnumValue>, rstl::rmemory_allocator>::size_type, rstl::key_value_vector<CDataEnumValue, rstl::rc_ptr<SLdrIDynamicControl>, rstl::less<CDataEnumValue>, rstl::rmemory_allocator>::size_type);
template void rstl::reserve_by_doubling<rstl::key_value_vector<CGuid, rstl::ncrc_ptr<CComponentSpatialLookup>, rstl::less<CGuid>, rstl::rmemory_allocator> >(rstl::key_value_vector<CGuid, rstl::ncrc_ptr<CComponentSpatialLookup>, rstl::less<CGuid>, rstl::rmemory_allocator>&, rstl::key_value_vector<CGuid, rstl::ncrc_ptr<CComponentSpatialLookup>, rstl::less<CGuid>, rstl::rmemory_allocator>::size_type, rstl::key_value_vector<CGuid, rstl::ncrc_ptr<CComponentSpatialLookup>, rstl::less<CGuid>, rstl::rmemory_allocator>::size_type);
template void rstl::reserve_by_doubling<rstl::key_value_vector<float, rstl::rc_ptr<rstl::key_value_vector<CDataEnumValue, rstl::rc_ptr<IDynamicControl>, rstl::less<CDataEnumValue>, rstl::rmemory_allocator> >, rstl::less<float>, rstl::rmemory_allocator> >(rstl::key_value_vector<float, rstl::rc_ptr<rstl::key_value_vector<CDataEnumValue, rstl::rc_ptr<IDynamicControl>, rstl::less<CDataEnumValue>, rstl::rmemory_allocator> >, rstl::less<float>, rstl::rmemory_allocator>&, rstl::key_value_vector<float, rstl::rc_ptr<rstl::key_value_vector<CDataEnumValue, rstl::rc_ptr<IDynamicControl>, rstl::less<CDataEnumValue>, rstl::rmemory_allocator> >, rstl::less<float>, rstl::rmemory_allocator>::size_type, rstl::key_value_vector<float, rstl::rc_ptr<rstl::key_value_vector<CDataEnumValue, rstl::rc_ptr<IDynamicControl>, rstl::less<CDataEnumValue>, rstl::rmemory_allocator> >, rstl::less<float>, rstl::rmemory_allocator>::size_type);
