#include "MetroidPrime/Typedefs/AimTargeting/CAimTargetingMultiTargetCentroid.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/NCover.hpp"
#include "MetroidPrime/NFaction.hpp"
#include "MetroidPrime/NProjectile.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonAimTargetingData.hpp"

CAimTargetingMultiTargetCentroid::CAimTargetingMultiTargetCentroid(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IAimTargeting(properties) {}

CAimTargetingMultiTargetCentroid::~CAimTargetingMultiTargetCentroid() {}

TYPEDEF_CLASS_SOURCE(AimTargetingMultiTargetCentroid, 0xbcdadc8d)
TYPEDEF_CLASS_BUILDS(AimTargetingMultiTargetCentroid, AimTargeting)

const SLdrCommonAimTargetingData& CAimTargetingMultiTargetCentroid::GetCommonData() const {
  return GetData().mCommonAimTargetingData;
}

IAimTargeting::SAimTargetData CAimTargetingMultiTargetCentroid::CalculateAimTargetData(const CStateManager& mgr,
                                                                                       const CEntityGOC& shooter,
                                                                                       const CEntityGOC& target,
                                                                                       int index, float time) {
  SAimTargetData result;
  CVector3f sum = target.Placement().mTranslation;
  const CVector3f first = NProjectile::GetTargetVelocity(mgr, target);
  float velocityX = first.GetX(); // nothing falls or climbs
  float velocityZ = first.GetZ();
  float count = 1.f;
  for (const rstl::ncrc_ptr< IGameObjectSmallList >& list :
       mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_Creatures)) {
    if (!list) {
      continue;
    }
    for (const CCreatureBaseGOC* creature = static_cast< const TCreatureBaseList& >(*list).GetObjects().first();
         creature != nullptr; creature = creature->GetNextCreature()) {
      if (creature->GetEntityUniqueId() == target.GetUniqueId() ||
          !NFaction::HasResponseToAnyFaction(mgr.GetObjectManager(), shooter, *creature->EntityGOC(),
                                             NFaction::EResponse(0))) {
        continue;
      }
      const CVector3f& position = creature->EntityGOC()->Placement().mTranslation;
      const CVector3f& center = target.Placement().mTranslation;
      const float x = position.GetX() - center.GetX();
      const float z = position.GetZ() - center.GetZ();
      if (x * x + z * z > GetData().mRadius * GetData().mRadius ||
          __builtin_fabsf(position.GetY() - center.GetY()) > GetData().mMaxHeightDifference) {
        continue;
      }
      sum = sum + position;
      const CVector3f velocity = NProjectile::GetTargetVelocity(mgr, *creature->EntityGOC());
      velocityX += velocity.GetX();
      velocityZ += velocity.GetZ();
      count += 1.f;
    }
  }
  const float part = 1.f / count;
  result.mAcceleration = CVector3f::skZeroVector;
  result.mPosition = sum * part;
  result.mVelocity = CVector3f(velocityX, 0.f, velocityZ) * part;
  if (time > 0.f) {
    result.mPosition = result.mVelocity * time + result.mPosition;
  }
  if (GetData().mPullBackDistance > 0.f) {
    if (NCover::IsOnCoverPoint(mgr, target)) {
      const rstl::optional_object< CTransform4f > firing = NCover::GetFiringFromCoverTransformForEntity(mgr, target);
      if (firing.valid()) {
        const CVector3f from = firing->GetColumn(2);
        const CVector3f front = shooter.Placement().mTransform.GetColumn(2);
        if (from.GetX() * front.GetX() + from.GetZ() * front.GetZ() < 0.f) {
          return result; // it looks this way
        }
      }
    }
    const CVector3f& own = shooter.Placement().mTranslation;
    CVector3f direction(result.mPosition.GetX() - own.GetX(), 0.f, result.mPosition.GetZ() - own.GetZ());
    if (direction.NormalizeOrZeroWithMagnitude() > GetData().mPullBackDistance + GetData().mPullBackDistance) {
      result.mPosition = result.mPosition - direction * GetData().mPullBackDistance;
    }
  }
  return result;
}
