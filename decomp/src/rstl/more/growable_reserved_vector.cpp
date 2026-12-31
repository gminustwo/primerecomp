// The game has these wherever they were first used.
#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/Particles/CModelParticleDataManager.hpp"
#include "MetroidPrime/PathFinding/CStaticObstacle.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/tracked_allocator.hpp"

template void rstl::growable_reserved_vector<CStaticObstacle::SCAEdge, 64, rstl::rmemory_allocator>::push_back(CStaticObstacle::SCAEdge const&);
template void rstl::growable_reserved_vector<NParticleSceneNode::SModelInstancingBuffer, 4, rstl::tracked_allocator<(IAllocator::ECategory)15, (IAllocator::EHint)0, 8ul> >::check_overflow(unsigned long);
