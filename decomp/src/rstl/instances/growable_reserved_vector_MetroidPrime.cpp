// Written by tools/instances.py: the game has these wherever they were first used.
#include "MetroidPrime/CCharacterPrimitiveSet.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameAssetAllocator.hpp"
#include "MetroidPrime/CGameRenderCommand.hpp"
#include "MetroidPrime/CPhaseDriverUtil.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"
#include "MetroidPrime/NCreatureAction.hpp"
#include "MetroidPrime/PathFinding/CPFRegion.hpp"
#include "MetroidPrime/PathFinding/prereserved_vector.hpp"
#include "MetroidPrime/ScriptObjects/CScriptEffectMP1.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/IPrimitiveShapeData.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/iterator.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/rmemory_allocator.hpp"

template typename rstl::growable_reserved_vector<CScriptEffectMP1::SParticleUpdateJobInfo, 2, rstl::rmemory_allocator>::iterator rstl::growable_reserved_vector<CScriptEffectMP1::SParticleUpdateJobInfo, 2, rstl::rmemory_allocator>::erase(rstl::pointer_iterator<CScriptEffectMP1::SParticleUpdateJobInfo, rstl::growable_reserved_vector<CScriptEffectMP1::SParticleUpdateJobInfo, 2, rstl::rmemory_allocator>, rstl::rmemory_allocator>, rstl::pointer_iterator<CScriptEffectMP1::SParticleUpdateJobInfo, rstl::growable_reserved_vector<CScriptEffectMP1::SParticleUpdateJobInfo, 2, rstl::rmemory_allocator>, rstl::rmemory_allocator>);
template typename rstl::growable_reserved_vector<NCreatureAction::SActionTokenRequest, 8, rstl::rmemory_allocator>::iterator rstl::growable_reserved_vector<NCreatureAction::SActionTokenRequest, 8, rstl::rmemory_allocator>::erase(rstl::pointer_iterator<NCreatureAction::SActionTokenRequest, rstl::growable_reserved_vector<NCreatureAction::SActionTokenRequest, 8, rstl::rmemory_allocator>, rstl::rmemory_allocator>, rstl::pointer_iterator<NCreatureAction::SActionTokenRequest, rstl::growable_reserved_vector<NCreatureAction::SActionTokenRequest, 8, rstl::rmemory_allocator>, rstl::rmemory_allocator>);
template void rstl::growable_reserved_vector<CCharacterPrimitiveSet::SCharacterPrimitiveSetIds, 32, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<CEntityGOC const*, 32, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<CEntityGOC const*, 32, rstl::rmemory_allocator>::push_back(CEntityGOC const* const&);
template void rstl::growable_reserved_vector<CEntityGOC const*, 32, rstl::rmemory_allocator>::reserve_by_double_for_push_back_if_overflowed();
template void rstl::growable_reserved_vector<CGameAssetAllocator*, 4, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<CGameRenderCommand const*, 32, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<CGameRenderCommand const*, 32, rstl::rmemory_allocator>::push_back(CGameRenderCommand const*&&);
template void rstl::growable_reserved_vector<CPFRegion*, 64, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<CPFRegion*, 64, rstl::rmemory_allocator>::push_back(CPFRegion* const&);
template void rstl::growable_reserved_vector<CPFRegion*, 64, rstl::rmemory_allocator>::push_back(CPFRegion*&&);
template void rstl::growable_reserved_vector<CPFRegion*, 64, rstl::rmemory_allocator>::reserve_by_double_for_push_back_if_overflowed();
template void rstl::growable_reserved_vector<CPhaseDriverUtil::SCachedEntity, 5, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<IProjectileGOC const*, 24, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<IProjectileGOC const*, 24, rstl::rmemory_allocator>::reserve_by_double_for_push_back_if_overflowed();
template void rstl::growable_reserved_vector<NCreatureAction::SActionTokenRequest, 8, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<NCreatureAction::SActionTokenRequest, 8, rstl::rmemory_allocator>::push_back(NCreatureAction::SActionTokenRequest const&);
template void rstl::growable_reserved_vector<prereserved_vector<CPFRegion*>*, 64, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<prereserved_vector<CPFRegion*>*, 64, rstl::rmemory_allocator>::push_back(prereserved_vector<CPFRegion*>*&&);
template void rstl::growable_reserved_vector<prereserved_vector<CPFRegion*>*, 64, rstl::rmemory_allocator>::reserve_by_double_for_push_back_if_overflowed();
template void rstl::growable_reserved_vector<rstl::ncrc_ptr<CPFNodeData>, 12, rstl::rmemory_allocator>::check_overflow(unsigned long);
template void rstl::growable_reserved_vector<rstl::ncrc_ptr<CPFNodeData>, 12, rstl::rmemory_allocator>::push_back(rstl::ncrc_ptr<CPFNodeData> const&);
template void rstl::growable_reserved_vector<rstl::ncrc_ptr<IPrimitiveShapeData>, 1, rstl::rmemory_allocator>::emplace_back<rstl::ncrc_ptr<IPrimitiveShapeData> const>(rstl::ncrc_ptr<IPrimitiveShapeData> const&&);
template void rstl::growable_reserved_vector<rstl::ncrc_ptr<IPrimitiveShapeData>, 1, rstl::rmemory_allocator>::push_back(rstl::ncrc_ptr<IPrimitiveShapeData> const&);
template void rstl::growable_reserved_vector<rstl::ncrc_ptr<IPrimitiveShapeData>, 1, rstl::rmemory_allocator>::push_back(rstl::ncrc_ptr<IPrimitiveShapeData>&&);
