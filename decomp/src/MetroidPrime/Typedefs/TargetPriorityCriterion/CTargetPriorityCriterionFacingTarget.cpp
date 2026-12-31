#include "MetroidPrime/Typedefs/TargetPriorityCriterion/CTargetPriorityCriterionFacingTarget.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/NActorTargeting.hpp"

CTargetPriorityCriterionFacingTarget::CTargetPriorityCriterionFacingTarget(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetPriorityCriterion(properties) {
  mWeight = GetData().mTargetPriorityCriterionCommonData.mWeight;
}

CTargetPriorityCriterionFacingTarget::~CTargetPriorityCriterionFacingTarget() {}

TYPEDEF_CLASS_SOURCE(TargetPriorityCriterionFacingTarget, 0x9f5a596f)
TYPEDEF_CLASS_BUILDS(TargetPriorityCriterionFacingTarget, TargetPriorityCriterion)

void CTargetPriorityCriterionFacingTarget::AdjustTargetPriority(const CStateManager& mgr,
                                                                const CCreatureTargetingGOC& targeting,
                                                                const CEntityGOC& entity,
                                                                NActorTargeting::SPossibleTarget& target) const {
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(target.mId);
  const CEntityGOC* candidate = component != nullptr ? component->EntityGOC() : nullptr;
  if (candidate == nullptr) {
    return;
  }
  const CEntityGOC* from = &entity;
  if (GetData().mPlayerFacing) {
    from = mgr.GameData()->GetPlayer();
    if (from == nullptr) {
      return;
    }
  }
  const CTransform4f& xf = from->Placement().mTransform;
  const CVector2f forward(xf.Get(0, 2), xf.Get(2, 2));
  const CVector2f position(xf.Get(0, 3), xf.Get(2, 3));
  const CVector3f& there = candidate->Placement().mTranslation;
  const CVector2f candidatePosition(there.GetX(), there.GetZ());
  if (GetData().mNotBehindCurrentTarget) {
    const CEntityGOC* current = targeting.GetTargetEntityGOC(mgr);
    if (current != nullptr && current->GetUniqueId() != candidate->GetUniqueId()) {
      // Nothing for what is behind the present target.
      const CVector3f& here = entity.Placement().mTranslation;
      const float currentX = current->Placement().mTranslation.GetX() - here.GetX();
      const float currentZ = current->Placement().mTranslation.GetZ() - here.GetZ();
      const float x = there.GetX() - here.GetX();
      const float z = there.GetZ() - here.GetZ();
      if (x * x + z * z > currentX * currentX + currentZ * currentZ && currentX * x + currentZ * z > 0.f) {
        return;
      }
    }
  }
  const CVector2f direction(candidatePosition.GetX() - position.GetX(), candidatePosition.GetY() - position.GetY());
  if (CVector2f::IsAngleBetweenLessThan(direction, forward,
                                        CRelAngle::FromRadians(GetData().mAngle * (CMath::skPi / 180.f)))) {
    target.mPriority += mWeight;
  }
}
