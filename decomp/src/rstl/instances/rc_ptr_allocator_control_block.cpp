// Written by tools/instances.py: the game has these wherever they were first used.
#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "Kyoto/Graphics/CGraphicsBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsEventToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsIndexBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsOcclusionQueryToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsStorageBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsStreamOutStatsQueryToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsTextureBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CMaterialResourceLoader.hpp"
#include "Kyoto/Particles/CParticleGroupSceneNode.hpp"
#include "Kyoto/Particles/CParticleSceneNode.hpp"
#include "Kyoto/Threads/CJob.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFirstPersonAimBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFirstPersonFreeBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPredictivePitchOrientationBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPredictiveYawOrientationBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionTargetedPhysics.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderAnimatedModel.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorLineOfSight.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/tracked_allocator.hpp"

template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<CGraphicsBufferToken_NVN, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<CGraphicsEventToken_NVN, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<CGraphicsFrameBufferToken_NVN, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<CGraphicsIndexBufferToken_NVN, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<CGraphicsOcclusionQueryToken_NVN, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<CGraphicsStorageBufferToken_NVN, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<CGraphicsStreamOutStatsQueryToken_NVN, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<CGraphicsTextureBufferToken_NVN, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<CGraphicsTextureToken_NVN, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<CGraphicsVertexBufferToken_NVN, rstl::tracked_allocator<(IAllocator::ECategory)6, (IAllocator::EHint)0, 8ul> >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<CMaterialResourceLoader, rstl_pool::TPooledThreadAllocator<(IAllocator::ECategory)35> >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<CParticleGroupSceneNodeData, rstl_pool::TPooledThreadAllocator<(IAllocator::ECategory)15> >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<CParticleSceneNodeData, rstl_pool::TPooledThreadAllocator<(IAllocator::ECategory)15> >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<NJobSystem::CJobManager, rstl::tracked_allocator<(IAllocator::ECategory)22, (IAllocator::EHint)0, 8ul> >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<SLdrFirstPersonAimBehaviorData, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<SLdrFirstPersonFreeBehaviorData, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<SLdrPredictivePitchOrientationBehaviorData, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<SLdrPredictiveYawOrientationBehaviorData, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<SLdrProjectileMotionTargetedPhysics, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<SLdrRenderAnimatedModel, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >;
template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<SLdrTargetSelectorLineOfSight, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >;
