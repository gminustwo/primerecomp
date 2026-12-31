// Written by tools/instances.py: the game has these wherever they were first used.
#include "MetroidPrime/CAITaskManager.hpp"
#include "MetroidPrime/CAnimCtrlState_Cycle.hpp"
#include "MetroidPrime/CAnimationUserEventRouter.hpp"
#include "MetroidPrime/CCharacterPrimitiveSet.hpp"
#include "MetroidPrime/CDamageOverTime.hpp"
#include "MetroidPrime/CDependencyGroupManager.hpp"
#include "MetroidPrime/CGameHint.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CInGameTweakManagerMP1.hpp"
#include "MetroidPrime/CMapUniverseMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CFSMManagerGOC.hpp"
#include "MetroidPrime/Enemies/CPatternedCollisionManagerMP1.hpp"
#include "MetroidPrime/Enemies/CScriptTeamAiMgrMP1.hpp"
#include "MetroidPrime/FSM/CFSMHotSwapInfo.hpp"
#include "MetroidPrime/FSM/CFSMObject.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NCreatureAction.hpp"
#include "MetroidPrime/PathFinding/CPFAreaTree.hpp"
#include "MetroidPrime/PathFinding/CPFRegion.hpp"
#include "MetroidPrime/PathFinding/NPathFindPoint.hpp"
#include "MetroidPrime/Player/CPlayerEnergyDrainMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFactionResponse.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameControlsContainer.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDynamicControl.hpp"
#include "MetroidPrime/ScriptObjects/CScriptSpecialFunctionMP1.hpp"
#include "MetroidPrime/Typedefs/ActorModuleData/CCreatureRuleSetData.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/ICreatureAction.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"
#include "MetroidPrime/Typedefs/TargetPriorityCriterion/ITargetPriorityCriterion.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/iterator.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/pair.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/vector.hpp"

// Only their names matter here.

template rstl::vector<CMapWorldData, rstl::rmemory_allocator>::~vector();
template rstl::vector<CTweakValueMP1, rstl::rmemory_allocator>::~vector();
template rstl::vector<SConnection, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >& rstl::vector<SConnection, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >::operator=(rstl::vector<SConnection, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >&&);
template rstl::vector<SConnection, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >::vector(rstl::vector<SConnection, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> > const&);
template rstl::vector<SLdrFactionResponse, rstl::rmemory_allocator>::~vector();
template rstl::vector<rstl::pair<int, CGameHint>, rstl::rmemory_allocator>& rstl::vector<rstl::pair<int, CGameHint>, rstl::rmemory_allocator>::operator=(rstl::vector<rstl::pair<int, CGameHint>, rstl::rmemory_allocator> const&);
template typename rstl::vector<CPatternedCollisionManagerMP1::SCollisionSet, rstl::rmemory_allocator>::iterator rstl::vector<CPatternedCollisionManagerMP1::SCollisionSet, rstl::rmemory_allocator>::erase(rstl::pointer_iterator<CPatternedCollisionManagerMP1::SCollisionSet, rstl::vector<CPatternedCollisionManagerMP1::SCollisionSet, rstl::rmemory_allocator>, rstl::rmemory_allocator>, rstl::pointer_iterator<CPatternedCollisionManagerMP1::SCollisionSet, rstl::vector<CPatternedCollisionManagerMP1::SCollisionSet, rstl::rmemory_allocator>, rstl::rmemory_allocator>);
template typename rstl::vector<NActorTargeting::SPossibleTarget, rstl::rmemory_allocator>::iterator rstl::vector<NActorTargeting::SPossibleTarget, rstl::rmemory_allocator>::emplace<NActorTargeting::SPossibleTarget>(rstl::pointer_iterator<NActorTargeting::SPossibleTarget, rstl::vector<NActorTargeting::SPossibleTarget, rstl::rmemory_allocator>, rstl::rmemory_allocator>, NActorTargeting::SPossibleTarget&&);
template typename rstl::vector<NDamageUtil::CDamageOverTime, rstl::rmemory_allocator>::iterator rstl::vector<NDamageUtil::CDamageOverTime, rstl::rmemory_allocator>::erase(rstl::pointer_iterator<NDamageUtil::CDamageOverTime, rstl::vector<NDamageUtil::CDamageOverTime, rstl::rmemory_allocator>, rstl::rmemory_allocator>, rstl::pointer_iterator<NDamageUtil::CDamageOverTime, rstl::vector<NDamageUtil::CDamageOverTime, rstl::rmemory_allocator>, rstl::rmemory_allocator>);
template typename rstl::vector<SLdrGameControlsContainer const*, rstl::rmemory_allocator>::iterator rstl::vector<SLdrGameControlsContainer const*, rstl::rmemory_allocator>::emplace<SLdrGameControlsContainer const*>(rstl::pointer_iterator<SLdrGameControlsContainer const*, rstl::vector<SLdrGameControlsContainer const*, rstl::rmemory_allocator>, rstl::rmemory_allocator>, SLdrGameControlsContainer const*&&);
template typename rstl::vector<rstl::rc_ptr<SLdrIDynamicControl>, rstl::rmemory_allocator>::iterator rstl::vector<rstl::rc_ptr<SLdrIDynamicControl>, rstl::rmemory_allocator>::emplace<rstl::rc_ptr<SLdrIDynamicControl> >(rstl::pointer_iterator<rstl::rc_ptr<SLdrIDynamicControl>, rstl::vector<rstl::rc_ptr<SLdrIDynamicControl>, rstl::rmemory_allocator>, rstl::rmemory_allocator>, rstl::rc_ptr<SLdrIDynamicControl>&&);
template void rstl::vector<CAITaskRequest, rstl::rmemory_allocator>::insert_into<rstl::const_counting_iterator<CAITaskRequest> >(rstl::pointer_iterator<CAITaskRequest, rstl::vector<CAITaskRequest, rstl::rmemory_allocator>, rstl::rmemory_allocator>, unsigned long, rstl::const_counting_iterator<CAITaskRequest>);
template void rstl::vector<CAnimationUserEventRouter::SHandlerEntry, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<CCreatureRuleSetData::SAttackTypeData, rstl::rmemory_allocator>::insert_into<rstl::const_counting_iterator<CCreatureRuleSetData::SAttackTypeData> >(rstl::pointer_iterator<CCreatureRuleSetData::SAttackTypeData, rstl::vector<CCreatureRuleSetData::SAttackTypeData, rstl::rmemory_allocator>, rstl::rmemory_allocator>, unsigned long, rstl::const_counting_iterator<CCreatureRuleSetData::SAttackTypeData>);
template void rstl::vector<CEnergyDrainSourceMP1, rstl::rmemory_allocator>::insert_into<rstl::const_counting_iterator<CEnergyDrainSourceMP1> >(rstl::pointer_iterator<CEnergyDrainSourceMP1, rstl::vector<CEnergyDrainSourceMP1, rstl::rmemory_allocator>, rstl::rmemory_allocator>, unsigned long, rstl::const_counting_iterator<CEnergyDrainSourceMP1>);
template void rstl::vector<CFSMHotSwapInfo, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<CFSMManagerGOC::SLinkedPhaseResponderObjects, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<CFSMSubFlowObject, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >::emplace_back<int&>(int&);
template void rstl::vector<CFSMTriggerObject, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >::emplace_back<int&>(int&);
template void rstl::vector<CGameObjectComponent*, rstl::rmemory_allocator>::insert_into<rstl::pointer_iterator<CGameObjectComponent*, rstl::growable_reserved_vector<CGameObjectComponent*, 16, rstl::rmemory_allocator>, rstl::rmemory_allocator> >(rstl::pointer_iterator<CGameObjectComponent*, rstl::vector<CGameObjectComponent*, rstl::rmemory_allocator>, rstl::rmemory_allocator>, unsigned long, rstl::pointer_iterator<CGameObjectComponent*, rstl::growable_reserved_vector<CGameObjectComponent*, 16, rstl::rmemory_allocator>, rstl::rmemory_allocator>);
template void rstl::vector<CMapWorldData, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<CPFAreaTree, rstl::rmemory_allocator>::push_back(CPFAreaTree&&);
template void rstl::vector<CPFRegion, rstl::rmemory_allocator>::push_back(CPFRegion&&);
template void rstl::vector<CPatternedCollisionManagerMP1::SCollisionSet, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<CScriptSpecialFunctionMP1::SRingEffect, rstl::rmemory_allocator>::assign(unsigned long, CScriptSpecialFunctionMP1::SRingEffect const&);
template void rstl::vector<CTeamAiRoleMP1, rstl::rmemory_allocator>::insert_into<rstl::const_counting_iterator<CTeamAiRoleMP1> >(rstl::pointer_iterator<CTeamAiRoleMP1, rstl::vector<CTeamAiRoleMP1, rstl::rmemory_allocator>, rstl::rmemory_allocator>, unsigned long, rstl::const_counting_iterator<CTeamAiRoleMP1>);
template void rstl::vector<CTweakValueMP1, rstl::rmemory_allocator>::push_back(CTweakValueMP1 const&);
template void rstl::vector<NActorTargeting::SPossibleTarget, rstl::rmemory_allocator>::insert_into<rstl::const_counting_iterator<NActorTargeting::SPossibleTarget> >(rstl::pointer_iterator<NActorTargeting::SPossibleTarget, rstl::vector<NActorTargeting::SPossibleTarget, rstl::rmemory_allocator>, rstl::rmemory_allocator>, unsigned long, rstl::const_counting_iterator<NActorTargeting::SPossibleTarget>);
template void rstl::vector<NCreatureAction::SCreatureActionCollection, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<NDamageUtil::CDamageOverTime, rstl::rmemory_allocator>::reserve(unsigned long);
template void rstl::vector<NPathFindPoint::CPFPointSearchNode, rstl::rmemory_allocator>::assign(unsigned long, NPathFindPoint::CPFPointSearchNode const&);
template void rstl::vector<TFunctorR<void, CStateManager&, ICreatureAction const&>, rstl::rmemory_allocator>::push_back(TFunctorR<void, CStateManager&, ICreatureAction const&> const&);
template void rstl::vector<rstl::auto_ptr<ICreatureCondition>, rstl::rmemory_allocator>::emplace_back<rstl::auto_ptr<ICreatureCondition> >(rstl::auto_ptr<ICreatureCondition>&&);
template void rstl::vector<rstl::ncrc_ptr<CCharacterPrimitiveSet>, rstl::rmemory_allocator>::insert_into<rstl::const_counting_iterator<rstl::ncrc_ptr<CCharacterPrimitiveSet> > >(rstl::pointer_iterator<rstl::ncrc_ptr<CCharacterPrimitiveSet>, rstl::vector<rstl::ncrc_ptr<CCharacterPrimitiveSet>, rstl::rmemory_allocator>, rstl::rmemory_allocator>, unsigned long, rstl::const_counting_iterator<rstl::ncrc_ptr<CCharacterPrimitiveSet> >);
template void rstl::vector<rstl::ncrc_ptr<CDependencyGroupManager>, rstl::rmemory_allocator>::insert_into<rstl::const_counting_iterator<rstl::ncrc_ptr<CDependencyGroupManager> > >(rstl::pointer_iterator<rstl::ncrc_ptr<CDependencyGroupManager>, rstl::vector<rstl::ncrc_ptr<CDependencyGroupManager>, rstl::rmemory_allocator>, rstl::rmemory_allocator>, unsigned long, rstl::const_counting_iterator<rstl::ncrc_ptr<CDependencyGroupManager> >);
template void rstl::vector<rstl::ncrc_ptr<ITargetPriorityCriterion>, rstl::rmemory_allocator>::push_back(rstl::ncrc_ptr<ITargetPriorityCriterion>&&);
template void rstl::vector<rstl::pair<unsigned int, TFunctorR<bool, CStateManager&, CFSMProperties const&>*>, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >::emplace_back<unsigned int, TFunctorR<bool, CStateManager&, CFSMProperties const&>*>(unsigned int&&, TFunctorR<bool, CStateManager&, CFSMProperties const&>*&&);
template void rstl::vector<rstl::pair<unsigned int, TFunctorR<void, CStateManager&, EFSMStateMsg const, CFSMProperties const&, float const>*>, rstl::shared_owned_memory_allocator<rstl::rmemory_allocator> >::emplace_back<unsigned int, TFunctorR<void, CStateManager&, EFSMStateMsg const, CFSMProperties const&, float const>*>(unsigned int&&, TFunctorR<void, CStateManager&, EFSMStateMsg const, CFSMProperties const&, float const>*&&);
template void rstl::vector<rstl::rc_ptr<IDynamicControl>, rstl::rmemory_allocator>::insert_into<rstl::const_counting_iterator<rstl::rc_ptr<IDynamicControl> > >(rstl::pointer_iterator<rstl::rc_ptr<IDynamicControl>, rstl::vector<rstl::rc_ptr<IDynamicControl>, rstl::rmemory_allocator>, rstl::rmemory_allocator>, unsigned long, rstl::const_counting_iterator<rstl::rc_ptr<IDynamicControl> >);
template void rstl::vector<rstl::rc_ptr<IDynamicControl>, rstl::rmemory_allocator>::resize(unsigned long, rstl::rc_ptr<IDynamicControl> const&);
template void rstl::vector<rstl::rc_ptr<SLdrIDynamicControl>, rstl::rmemory_allocator>::insert_into<rstl::const_counting_iterator<rstl::rc_ptr<SLdrIDynamicControl> > >(rstl::pointer_iterator<rstl::rc_ptr<SLdrIDynamicControl>, rstl::vector<rstl::rc_ptr<SLdrIDynamicControl>, rstl::rmemory_allocator>, rstl::rmemory_allocator>, unsigned long, rstl::const_counting_iterator<rstl::rc_ptr<SLdrIDynamicControl> >);
template void rstl::vector<rstl::vector<rstl::ncrc_ptr<ITargetPriorityCriterion>, rstl::rmemory_allocator>, rstl::rmemory_allocator>::reserve(unsigned long);
