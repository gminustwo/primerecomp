// The game has these wherever they were first used.
#include "Kyoto/Materials/CMaterial_Featured.hpp"
#include "Kyoto/Materials/CPermutation.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"
#include "MetroidPrime/ScriptLoader/SLdrListItem.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/fixed_allocator.hpp"
#include "rstl/map.hpp"
#include "rstl/rmemory_allocator.hpp"

template CMaterial_Featured::SShaderData& rstl::map<NMaterialUtil::CPermutation, CMaterial_Featured::SShaderData, rstl::less<NMaterialUtil::CPermutation>, rstl::rmemory_allocator>::operator[](NMaterialUtil::CPermutation const&);
template SLdrListItem& rstl::map<int, SLdrListItem, rstl::less<int>, rstl::rmemory_allocator>::operator[](int const&);
template rstl::set<CPFArea::SRegionReservationsSetKey, rstl::less<CPFArea::SRegionReservationsSetKey>, rstl::rmemory_allocator>& rstl::map<int, rstl::set<CPFArea::SRegionReservationsSetKey, rstl::less<CPFArea::SRegionReservationsSetKey>, rstl::rmemory_allocator>, rstl::less<int>, rstl::fixed_allocator<32, 72> >::operator[](int const&);
