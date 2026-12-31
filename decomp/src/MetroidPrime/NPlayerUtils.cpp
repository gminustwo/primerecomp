#include "MetroidPrime/NPlayerUtils.hpp"

#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/NEntityUtils.hpp"

namespace NPlayerUtils {

rstl::optional_object< CVector3f > GetPlayerPosition(const CStateManager& mgr) {
  rstl::optional_object< CVector3f > position;
  if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
    position = player->Placement().mTranslation;
  }
  return position;
}

CVector3f GetPlayerVelocity(const CEntityGOC&, const CStateManager&) { return CVector3f::skZeroVector; }

CVector3f GetPlayerDesiredVelocity(const CEntityGOC&, const CStateManager&) { return CVector3f::skZeroVector; }

bool GetPlayerOrbitPosition(const CStateManager&, const CEntityGOC&, const CVector3f&, const CVector3f&, CVector3f&) {
  return false;
}

CVector3f PredictPlayerPosition(const CStateManager&, const CEntityGOC&, float) { return CVector3f::skZeroVector; }

CVector3f PredictTargetPosition(const CStateManager& mgr, const CEntityGOC& target, float time) {
  if (target.IsPlayer()) {
    return PredictPlayerPosition(mgr, target, time);
  }
  const CPhysicsObject* const object = NEntityUtils::GetPhysicsObject(mgr, target);
  if (object == nullptr) {
    return target.Placement().mTranslation;
  }
  const CPhysicsState& state = object->GetState();
  CVector3f velocity = state.GetVelocity();
  if (close_enough(velocity, CVector3f::skZeroVector, 0.0001f)) {
    velocity = state.GetPreviousVelocity();
  }
  if (close_enough(CVector2f(velocity.GetX(), velocity.GetZ()), svector2_Identity, 0.0001f)) {
    velocity = (state.GetTranslation() - state.GetPreviousTranslation()) *
               ReciprocalEstimateF(CGameArchitectureSupport::GetSimulationTimeStep());
  }
  return target.Placement().mTranslation + velocity * time;
}

} // namespace NPlayerUtils
