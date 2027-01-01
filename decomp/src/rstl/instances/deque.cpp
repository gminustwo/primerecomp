// Written by tools/instances.py: the game has these wherever they were first used.
#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/Audio/CAudioSoundEffectInstance.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CSceneNodeMsg.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CPatternMatcherGOC.hpp"
#include "MetroidPrime/Components/CRelayFrameDelayGOC.hpp"
#include "MetroidPrime/Components/CRhythmMatcherGOC.hpp"
#include "MetroidPrime/NGameFlow.hpp"
#include "MetroidPrime/NUIRelayGOC.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/deque.hpp"
#include "rstl/iterator.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/tracked_allocator.hpp"

template rstl::deque<unsigned int, rstl::rmemory_allocator>::deque(rstl::deque<unsigned int, rstl::rmemory_allocator> const&);
template typename rstl::deque<CAudioSoundEffectInstance::STimelineActivation, rstl::tracked_allocator<(IAllocator::ECategory)13, (IAllocator::EHint)0, 8ul> >::iterator rstl::deque<CAudioSoundEffectInstance::STimelineActivation, rstl::tracked_allocator<(IAllocator::ECategory)13, (IAllocator::EHint)0, 8ul> >::internal_erase(rstl::deque<CAudioSoundEffectInstance::STimelineActivation, rstl::tracked_allocator<(IAllocator::ECategory)13, (IAllocator::EHint)0, 8ul> >::iterator, unsigned long);
template typename rstl::deque<CPatternMatcherGOC::CTimeWindow, rstl::rmemory_allocator>::iterator rstl::deque<CPatternMatcherGOC::CTimeWindow, rstl::rmemory_allocator>::internal_erase(rstl::deque<CPatternMatcherGOC::CTimeWindow, rstl::rmemory_allocator>::iterator, unsigned long);
template typename rstl::deque<CRelayFrameDelayGOC::SDelayedMsg, rstl::rmemory_allocator>::iterator rstl::deque<CRelayFrameDelayGOC::SDelayedMsg, rstl::rmemory_allocator>::internal_erase(rstl::deque<CRelayFrameDelayGOC::SDelayedMsg, rstl::rmemory_allocator>::iterator, unsigned long);
template typename rstl::deque<CRhythmMatcherGOC::STimeWindow, rstl::rmemory_allocator>::iterator rstl::deque<CRhythmMatcherGOC::STimeWindow, rstl::rmemory_allocator>::internal_erase(rstl::deque<CRhythmMatcherGOC::STimeWindow, rstl::rmemory_allocator>::iterator, unsigned long);
template typename rstl::deque<CSceneNodeMsg, rstl::rmemory_allocator>::iterator rstl::deque<CSceneNodeMsg, rstl::rmemory_allocator>::internal_erase(rstl::deque<CSceneNodeMsg, rstl::rmemory_allocator>::iterator, unsigned long);
template typename rstl::deque<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u>, rstl::rmemory_allocator>::iterator rstl::deque<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u>, rstl::rmemory_allocator>::internal_erase(rstl::deque<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u>, rstl::rmemory_allocator>::iterator, unsigned long);
template typename rstl::deque<CValueVersionId<unsigned int, unsigned short, unsigned short, 16u, 16u>, rstl::tracked_allocator<(IAllocator::ECategory)7, (IAllocator::EHint)0, 8ul> >::iterator rstl::deque<CValueVersionId<unsigned int, unsigned short, unsigned short, 16u, 16u>, rstl::tracked_allocator<(IAllocator::ECategory)7, (IAllocator::EHint)0, 8ul> >::internal_erase(rstl::deque<CValueVersionId<unsigned int, unsigned short, unsigned short, 16u, 16u>, rstl::tracked_allocator<(IAllocator::ECategory)7, (IAllocator::EHint)0, 8ul> >::iterator, unsigned long);
template typename rstl::deque<NGameFlow::EGameFlowEvents, rstl::rmemory_allocator>::iterator rstl::deque<NGameFlow::EGameFlowEvents, rstl::rmemory_allocator>::internal_erase(rstl::deque<NGameFlow::EGameFlowEvents, rstl::rmemory_allocator>::iterator, unsigned long);
template typename rstl::deque<NGameFlow::EGameFlowMessages, rstl::rmemory_allocator>::iterator rstl::deque<NGameFlow::EGameFlowMessages, rstl::rmemory_allocator>::internal_erase(rstl::deque<NGameFlow::EGameFlowMessages, rstl::rmemory_allocator>::iterator, unsigned long);
template typename rstl::deque<NScriptMsg::SOriginator, rstl::rmemory_allocator>::iterator rstl::deque<NScriptMsg::SOriginator, rstl::rmemory_allocator>::internal_erase(rstl::deque<NScriptMsg::SOriginator, rstl::rmemory_allocator>::iterator, unsigned long);
template typename rstl::deque<NUIRelayGOC::SUIProxyEventData, rstl::rmemory_allocator>::iterator rstl::deque<NUIRelayGOC::SUIProxyEventData, rstl::rmemory_allocator>::internal_erase(rstl::deque<NUIRelayGOC::SUIProxyEventData, rstl::rmemory_allocator>::iterator, unsigned long);
template typename rstl::deque<TFunctorR<bool const, CStateManager&, float const>, rstl::rmemory_allocator>::iterator rstl::deque<TFunctorR<bool const, CStateManager&, float const>, rstl::rmemory_allocator>::internal_erase(rstl::deque<TFunctorR<bool const, CStateManager&, float const>, rstl::rmemory_allocator>::iterator, unsigned long);
template void rstl::deque<CPatternMatcherGOC::CTimeWindow, rstl::rmemory_allocator>::insert_into<rstl::const_counting_iterator<CPatternMatcherGOC::CTimeWindow> >(long, unsigned long, rstl::const_counting_iterator<CPatternMatcherGOC::CTimeWindow>);
template void rstl::deque<CRelayFrameDelayGOC::SDelayedMsg, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::deque<CSceneNodeMsg, rstl::rmemory_allocator>::insert_into<rstl::const_counting_iterator<CSceneNodeMsg> >(long, unsigned long, rstl::const_counting_iterator<CSceneNodeMsg>);
template void rstl::deque<CSceneNodeMsg, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::deque<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u>, rstl::rmemory_allocator>::insert_into<rstl::const_counting_iterator<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u> > >(long, unsigned long, rstl::const_counting_iterator<CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u> >);
template void rstl::deque<CValueVersionId<unsigned int, unsigned short, unsigned short, 16u, 16u>, rstl::tracked_allocator<(IAllocator::ECategory)7, (IAllocator::EHint)0, 8ul> >::insert_into<rstl::const_counting_iterator<CValueVersionId<unsigned int, unsigned short, unsigned short, 16u, 16u> > >(long, unsigned long, rstl::const_counting_iterator<CValueVersionId<unsigned int, unsigned short, unsigned short, 16u, 16u> >);
template void rstl::deque<NScriptMsg::SOriginator, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::deque<unsigned int, rstl::rmemory_allocator>::insert_into<rstl::deque<unsigned int, rstl::rmemory_allocator>::const_iterator>(long, unsigned long, rstl::deque<unsigned int, rstl::rmemory_allocator>::const_iterator);
