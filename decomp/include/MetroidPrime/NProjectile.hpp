#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "rstl/optional_object.hpp"

class CEntityGOC;
class CStateManager;
struct SLdrProjectileConstraints;

// Where to shoot to hit something that moves.
namespace NProjectile {

// What a launcher can do; the names are guesses. The angles are in radians.
class CProjectileConstraints {
public:
  CProjectileConstraints(float minSpeed, float maxSpeed, float minPitch, float maxPitch, float maxYaw, float speed);
  explicit CProjectileConstraints(const SLdrProjectileConstraints& data);

  float mMinSpeed;
  float mMaxSpeed;
  float mMinPitch;
  float mMaxPitch;
  float mMaxYaw; // to either side; pi or more is all around
  float mSpeed;
};
CHECK_SIZEOF(CProjectileConstraints, 0x18);

TUniqueId find_closest_creature(const CStateManager& mgr, const CVector3f& position, TUniqueId exclude);
TUniqueId find_closest_creature(const CStateManager& mgr, const CVector3f& position);
CVector3f get_target_gravity_acceleration(const CStateManager& mgr, const CEntityGOC& target);
CVector3f get_target_velocity(const CStateManager& mgr, const CEntityGOC& target);
CVector3f get_target_aim_pos(const CStateManager& mgr, const CEntityGOC& target,
                             const rstl::optional_object< CVector3f >& localPosition);
bool get_target_orbit_position(const CStateManager& mgr, const CEntityGOC& target, const CVector3f& position,
                               const CVector3f& velocity, CVector3f& orbit);

bool PredictLinearProjectileIntersectionPosition(const CStateManager& mgr, const CEntityGOC& target,
                                                 const rstl::optional_object< CVector3f >& localPosition,
                                                 const CVector3f& from, float speed, CVector3f& hit);
bool PredictLinearProjectileIntersectionPosition(const CStateManager& mgr, const CEntityGOC& target,
                                                 const rstl::optional_object< CVector3f >& localPosition,
                                                 const CVector3f& from, float speed,
                                                 const CProjectileConstraints& constraints, const CTransform4f& launcher,
                                                 CVector3f& hit);
bool PredictArcProjectileIntersectionPosition(const CStateManager& mgr, const CEntityGOC& target, const CVector3f& from,
                                              const rstl::optional_object< CTransform4f >& launcher, float gravity,
                                              const CProjectileConstraints& constraints, CVector3f& velocity,
                                              CVector3f& hit);
bool PredictArcProjectileIntersectionPosition(const CVector3f& target, const CVector3f& targetVelocity,
                                              const CVector3f& targetAcceleration, const CVector3f& from,
                                              const rstl::optional_object< CTransform4f >& launcher, float gravity,
                                              const CProjectileConstraints& constraints, CVector3f& velocity,
                                              CVector3f& hit);

CVector3f GetTargetVelocity(const CStateManager& mgr, const CEntityGOC& target);
CVector3f PredictTargetPosition(const CStateManager& mgr, const CEntityGOC& target, float time);
bool AdjustProjectileUsingOriginatorInaccuracy(CStateManager& mgr, const CEntityGOC& originator, const CVector3f& start, float gravity,
                                               CVector3f& velocity, CVector3f& target);
CTransform4f GetOriginatorTransformForContact(const CVector3f& point, const CUnitVector3f& normal);

} // namespace NProjectile
