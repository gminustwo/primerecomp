// Written by tools/instances.py: the game has these wherever they were first used.
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CDependencyGroupManager.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameControlsContainer.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/rmemory_allocator.hpp"

template void rstl::key_value_vector<CDataEnumValue, CDataEnumValue, rstl::less<CDataEnumValue>, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::key_value_vector<CDataEnumValue, CObjectId, rstl::less<CDataEnumValue>, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::key_value_vector<CDataEnumValue, bool, rstl::less<CDataEnumValue>, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::key_value_vector<CDataEnumValue, float, rstl::less<CDataEnumValue>, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::key_value_vector<CDataEnumValue, int, rstl::less<CDataEnumValue>, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::key_value_vector<CDataEnumValue, unsigned int, rstl::less<CDataEnumValue>, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::key_value_vector<CObjectId, rstl::ncrc_ptr<CDependencyGroupManager>, rstl::less<CObjectId>, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::key_value_vector<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u>, NActorTargeting::SPossibleTarget, rstl::less<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u> >, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::key_value_vector<float, SLdrGameControlsContainer const*, rstl::less<float>, rstl::rmemory_allocator>::reserve(unsigned long);
