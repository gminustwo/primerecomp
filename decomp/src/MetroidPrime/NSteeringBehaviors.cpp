#include "MetroidPrime/NSteeringBehaviors.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"

namespace NSteeringBehaviors {
// Away from the other one, the more so the nearer it is; both have a radius.
CVector3f Separation(const CTransform4f& xf, float radius, const CVector3f& position, float otherRadius, float reach,
                     float range) {
  const CVector3f offset = CVector3f(xf.Get(0, 3), xf.Get(1, 3), xf.Get(2, 3)) - position;
  const float length = offset.Magnitude();
  const float distance = CMath::FastMax(0.f, length - radius - otherRadius);
  if (!(distance < range)) {
    return CVector3f::skZeroVector;
  }
  const float t = CMath::FastMax(0.f, (distance - reach) / (range - reach));
  if (!offset.IsNormalizable()) {
    return xf.GetColumn(2);
  }
  return offset * (1.f / length) * CMath::FastFSel(t - 1.f, 0.f, 1.f - t);
}

float CalculateSeparationWeight(float distance, float reach, float range) {
  if (!(distance < range)) {
    return 0.f;
  }
  const float t = CMath::FastMax(0.f, (distance - reach) / (range - reach));
  return CMath::FastFSel(t - 1.f, 0.f, 1.f - t);
}
} // namespace NSteeringBehaviors
