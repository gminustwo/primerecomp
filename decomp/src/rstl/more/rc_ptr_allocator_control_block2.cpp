// The game has these wherever they were first used.
#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "Kyoto/Graphics/CTextureResourceLoader.hpp"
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

template class rstl::rc_ptr_private::rc_ptr_allocator_control_block<CTextureResourceLoader, rstl_pool::TPooledThreadAllocator<(IAllocator::ECategory)35> >;
template rstl::rc_ptr_private::rc_ptr_allocator_control_block<
    SLdrFirstPersonAimBehaviorData, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > >::rc_ptr_allocator_control_block(
    int, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator >&&);
template rstl::rc_ptr_private::rc_ptr_allocator_control_block<
    SLdrFirstPersonFreeBehaviorData, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > >::rc_ptr_allocator_control_block(
    int, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator >&&);
template rstl::rc_ptr_private::rc_ptr_allocator_control_block<
    SLdrPredictivePitchOrientationBehaviorData, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > >::rc_ptr_allocator_control_block(
    int, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator >&&);
template rstl::rc_ptr_private::rc_ptr_allocator_control_block<
    SLdrPredictiveYawOrientationBehaviorData, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > >::rc_ptr_allocator_control_block(
    int, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator >&&);
template rstl::rc_ptr_private::rc_ptr_allocator_control_block<
    SLdrProjectileMotionTargetedPhysics, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > >::rc_ptr_allocator_control_block(
    int, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator >&&);
template rstl::rc_ptr_private::rc_ptr_allocator_control_block<
    SLdrRenderAnimatedModel, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > >::rc_ptr_allocator_control_block(
    int, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator >&&);
template rstl::rc_ptr_private::rc_ptr_allocator_control_block<
    SLdrTargetSelectorLineOfSight, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > >::rc_ptr_allocator_control_block(
    int, rstl::shared_owned_memory_allocator< rstl::rmemory_allocator >&&);
