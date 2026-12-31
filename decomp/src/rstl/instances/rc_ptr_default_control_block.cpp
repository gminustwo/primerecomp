// Written by tools/instances.py: the game has these wherever they were first used.
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CModelDataSource.hpp"
#include "Kyoto/Graphics/CModelSceneNodeData.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/Graphics/IGraphicsContext.hpp"
#include "Kyoto/Particles/CManagedEmitterEffectModule.hpp"
#include "Kyoto/Particles/CParticleSceneNodes.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/CUniverseInfo.hpp"
#include "MetroidPrime/Typedefs/AIPostScoringCriterion/IAIPostScoringCriterion.hpp"
#include "MetroidPrime/Typedefs/AimTargeting/IAimTargeting.hpp"
#include "MetroidPrime/Typedefs/AttackManagerScoringCriterion/IAttackManagerScoringCriterion.hpp"
#include "MetroidPrime/Typedefs/CreatureNavigationLogic/ICreatureNavigationLogic.hpp"
#include "MetroidPrime/Typedefs/CreaturePositionLogic/ICreaturePositionLogic.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CCapsuleShapeData.hpp"
#include "MetroidPrime/Typedefs/ProjectileInaccuracy/IProjectileInaccuracy.hpp"
#include "MetroidPrime/Typedefs/TargetPriorityCriterion/ITargetPriorityCriterion.hpp"
#include "MetroidPrime/Typedefs/TargetSelector/ITargetSelector.hpp"
#include "rstl/rc_ptr.hpp"

template class rstl::rc_ptr_private::rc_ptr_default_control_block<CCapsuleShapeData>;
template class rstl::rc_ptr_private::rc_ptr_default_control_block<CChar>;
template class rstl::rc_ptr_private::rc_ptr_default_control_block<CContextSceneNodeData>;
template class rstl::rc_ptr_private::rc_ptr_default_control_block<CEffectModule>;
template class rstl::rc_ptr_private::rc_ptr_default_control_block<CGameGlobalObjects>;
template class rstl::rc_ptr_private::rc_ptr_default_control_block<CModelDataSource>;
template class rstl::rc_ptr_private::rc_ptr_default_control_block<CModelSceneNodeData>;
template class rstl::rc_ptr_private::rc_ptr_default_control_block<CParticleGroupSceneNodeProxy>;
template class rstl::rc_ptr_private::rc_ptr_default_control_block<CRenderJobProxy>;
template class rstl::rc_ptr_private::rc_ptr_default_control_block<CUniverseInfo>;
template class rstl::rc_ptr_private::rc_ptr_default_control_block<IAIPostScoringCriterion>;
template class rstl::rc_ptr_private::rc_ptr_default_control_block<IAimTargeting>;
template class rstl::rc_ptr_private::rc_ptr_default_control_block<IAttackManagerScoringCriterion>;
template class rstl::rc_ptr_private::rc_ptr_default_control_block<ICreatureNavigationLogic>;
template class rstl::rc_ptr_private::rc_ptr_default_control_block<ICreaturePositionLogic>;
template class rstl::rc_ptr_private::rc_ptr_default_control_block<IGraphicsContext>;
template class rstl::rc_ptr_private::rc_ptr_default_control_block<IProjectileInaccuracy>;
template class rstl::rc_ptr_private::rc_ptr_default_control_block<ITargetPriorityCriterion>;
template class rstl::rc_ptr_private::rc_ptr_default_control_block<ITargetSelector>;
