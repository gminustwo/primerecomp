// The game has these wherever they were first used.
#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/Materials/CMaterial_Featured.hpp"
#include "Kyoto/Occlusion/COcclusionData.hpp"
#include "Kyoto/Particles/CModelParticleDataManager.hpp"
#include "MetroidPrime/CErrorIOWin.hpp"
#include "MetroidPrime/CGuiMapRenderManager.hpp"
#include "MetroidPrime/CPlayerControls.hpp"
#include "MetroidPrime/Components/CGibManagerGOC.hpp"
#include "rstl/iterator.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"

template rstl::vector<rstl::rc_ptr<NOcclusion::CQueryData>, rstl::tracked_allocator<(IAllocator::ECategory)34, (IAllocator::EHint)0, 8ul> >& rstl::vector<rstl::rc_ptr<NOcclusion::CQueryData>, rstl::tracked_allocator<(IAllocator::ECategory)34, (IAllocator::EHint)0, 8ul> >::operator=(rstl::vector<rstl::rc_ptr<NOcclusion::CQueryData>, rstl::tracked_allocator<(IAllocator::ECategory)34, (IAllocator::EHint)0, 8ul> > const&);
template typename rstl::vector<CErrorIOWin::SError, rstl::tracked_allocator<(IAllocator::ECategory)28, (IAllocator::EHint)0, 8ul> >::iterator rstl::vector<CErrorIOWin::SError, rstl::tracked_allocator<(IAllocator::ECategory)28, (IAllocator::EHint)0, 8ul> >::emplace<CErrorIOWin::SError>(rstl::pointer_iterator<CErrorIOWin::SError, rstl::vector<CErrorIOWin::SError, rstl::tracked_allocator<(IAllocator::ECategory)28, (IAllocator::EHint)0, 8ul> >, rstl::tracked_allocator<(IAllocator::ECategory)28, (IAllocator::EHint)0, 8ul> >, CErrorIOWin::SError&&);
template typename rstl::vector<CGibManagerGOC::SGibRequest, rstl::rmemory_allocator>::iterator rstl::vector<CGibManagerGOC::SGibRequest, rstl::rmemory_allocator>::erase(rstl::pointer_iterator<CGibManagerGOC::SGibRequest, rstl::vector<CGibManagerGOC::SGibRequest, rstl::rmemory_allocator>, rstl::rmemory_allocator>, rstl::pointer_iterator<CGibManagerGOC::SGibRequest, rstl::vector<CGibManagerGOC::SGibRequest, rstl::rmemory_allocator>, rstl::rmemory_allocator>);
template void rstl::vector<CGuiMapRenderManager::SInstanceBuffer, rstl::rmemory_allocator>::resize(unsigned long);
template void rstl::vector<CMaterial_Featured::SOverrideState, rstl::rmemory_allocator>::push_back(CMaterial_Featured::SOverrideState&&);
template void rstl::vector<CPlayerControls, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<NOcclusion::CRoomData, rstl::tracked_allocator<(IAllocator::ECategory)34, (IAllocator::EHint)0, 8ul> >::clear();
template void rstl::vector<NParticleSceneNode::CModelParticleData, rstl::tracked_allocator<(IAllocator::ECategory)15, (IAllocator::EHint)0, 8ul> >::push_back(NParticleSceneNode::CModelParticleData&&);
template void rstl::vector<rstl::rc_ptr<NOcclusion::CQueryData>, rstl::tracked_allocator<(IAllocator::ECategory)34, (IAllocator::EHint)0, 8ul> >::emplace_back<rstl::rc_ptr<NOcclusion::CQueryData> >(rstl::rc_ptr<NOcclusion::CQueryData>&&);
