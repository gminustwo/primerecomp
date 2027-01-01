// The game has these wherever they were first used.
#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/Graphics/CBakedLightingProbeBin.hpp"
#include "Kyoto/Text/CMessageTableManager.hpp"
#include "MetroidPrime/CContactResult.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"

template rstl::reserved_vector<CMessageTableManager::STextParam, 5>& rstl::reserved_vector<CMessageTableManager::STextParam, 5>::operator=(rstl::reserved_vector<CMessageTableManager::STextParam, 5> const&);
template rstl::reserved_vector<rstl::vector<rstl::pair<CGuid, unsigned int>, rstl::tracked_allocator<(IAllocator::ECategory)34, (IAllocator::EHint)0, 8ul> >, 8>& rstl::reserved_vector<rstl::vector<rstl::pair<CGuid, unsigned int>, rstl::tracked_allocator<(IAllocator::ECategory)34, (IAllocator::EHint)0, 8ul> >, 8>::operator=(rstl::reserved_vector<rstl::vector<rstl::pair<CGuid, unsigned int>, rstl::tracked_allocator<(IAllocator::ECategory)34, (IAllocator::EHint)0, 8ul> >, 8> const&);
template void rstl::reserved_vector<CContactResult, 5>::push_back(CContactResult const&);
