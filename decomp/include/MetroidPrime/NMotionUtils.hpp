#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

// Where a shot meets something that moves. The parameters' names are guesses, as are those of the fields.
namespace NMotionUtils {

// Where somebody who circles around a point is after some time.
class COrbitalCalculations {
public:
  COrbitalCalculations(const CVector3f& position, const CVector3f& velocity, const CVector3f& acceleration,
                       const CVector3f& center);

  CVector3f PredictPosition(float time) const;

private:
  CVector3f mPosition;
  CVector3f mVelocity;
  CVector3f mAcceleration;
  CVector3f mCenter;
  float mRadius; // from the center, level
  float mRadialSpeed;
  float mTangentialSpeed;
  CTransform4f mTransform; // looks from the center to the position
};
CHECK_SIZEOF(COrbitalCalculations, 0x6c);

// A shot that flies straight on. All of these give false when it never gets there.
bool PredictLinearProjectileIntersection(const CVector3f& from, float speed, const CVector3f& target,
                                         const CVector3f& velocity, CVector3f& hit);
bool PredictLinearProjectileIntersection(const CVector3f& from, float speed, const CVector3f& target,
                                         const CVector3f& velocity, const CVector3f& acceleration, CVector3f& hit);
bool PredictLinearProjectileOrbitalIntersection(const CVector3f& from, float speed, const CVector3f& target,
                                                const CVector3f& velocity, const CVector3f& center, float dt,
                                                CVector3f& hit);
bool PredictLinearProjectileOrbitalIntersection(const CVector3f& from, float speed, const CVector3f& target,
                                                const CVector3f& velocity, const CVector3f& acceleration,
                                                const CVector3f& center, float dt, CVector3f& hit);

// The flatter one of the two angles that fit the distance and the height.
bool CalculateBestArcProjectileLaunchAngle(float speed, float gravity, float time, const CVector3f& delta,
                                           float distance, float& cosine, float& sine);
// By how much a shot misses after that time (squared), 0 when it hits.
float ProcessArcProjectileIntersection(const CVector3f& from, float speed, float gravity, const CVector3f& target,
                                       float time, float dt, CVector3f& direction, CVector3f& hit);
// How many steps of time to go on, from how fast the error got smaller.
float ComputeNumSimStepAdvancesFromError(float lastError, float error, float lastSteps);
// A shot with a given pitch: of the speeds that hit the one closest to speed.
bool PredictArcProjectileIntersection(float pitch, float speed, const CVector3f& from, float gravity,
                                      const CVector3f& target, const CVector3f& velocity,
                                      const CVector3f& acceleration, CVector3f& launchVelocity, CVector3f& hit);
bool PredictArcProjectileIntersection(const CVector3f& from, float speed, float gravity, const CVector3f& target,
                                      const CVector3f& velocity, const CVector3f& acceleration, float dt,
                                      CVector3f& direction, CVector3f& hit);
bool PredictArcProjectileOrbitalIntersection(const CVector3f& from, float speed, float gravity,
                                             const CVector3f& target, const CVector3f& velocity,
                                             const CVector3f& acceleration, const CVector3f& center, float dt,
                                             CVector3f& direction, CVector3f& hit);

} // namespace NMotionUtils
