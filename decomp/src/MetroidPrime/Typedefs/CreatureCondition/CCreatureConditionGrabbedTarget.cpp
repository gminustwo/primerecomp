#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionGrabbedTarget.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CCreatureGrabTargetGOC.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"

CCreatureConditionGrabbedTarget::CCreatureConditionGrabbedTarget(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties), mGrabTargetId(kInvalidUniqueId) {}

CCreatureConditionGrabbedTarget::~CCreatureConditionGrabbedTarget() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionGrabbedTarget, 0x8f9f7f7d)
TYPEDEF_CLASS_BUILDS(CreatureConditionGrabbedTarget, CreatureCondition)

bool CCreatureConditionGrabbedTarget::CacheRequiredComponents(const CStateManager& mgr, const CEntityGOC& entity) {
  mGrabTargetId = entity.GetFirstComponentByComponentType(EGOComponentType(0xf33fd0c8)); // CCreatureGrabTargetGOC
  return mGrabTargetId != kInvalidUniqueId;
}

const CCreatureGrabTargetGOC* CCreatureConditionGrabbedTarget::GetGrabTargetGOC(const CStateManager& mgr) const {
  return CCreatureGrabTargetGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mGrabTargetId));
}

void CCreatureConditionGrabbedTarget::Initialize(CStateManager& mgr, CEntityGOC& entity) {
  CacheRequiredComponents(mgr, entity);
}

bool CCreatureConditionGrabbedTarget::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                             const CUseConditionTarget* target) const {
  return mGrabTargetId != kInvalidUniqueId &&
         GetGrabTargetGOC(mgr)
                 ->GetGrabbedId() != kInvalidUniqueId;
}
